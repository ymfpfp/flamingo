// Bank-aware ADT 8051 analysis and traceable C export.
// @category ADT
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.app.cmd.function.CreateFunctionCmd;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.mem.*;
import ghidra.program.model.symbol.*;
import com.google.gson.*;
import java.nio.file.*;
import java.nio.charset.StandardCharsets;
import java.util.*;
import java.io.*;
import java.security.MessageDigest;

public class RecoverAdt extends GhidraScript {
    private String view;
    private int bodyOffset(int cpu) { return view.equals("bank1") && cpu >= 0x8000 ? cpu + 0x7f6b : cpu; }
    private String hex(byte[] bytes) {
        StringBuilder s = new StringBuilder();
        for (byte b : bytes) s.append(String.format("%02x", b & 255));
        return s.toString();
    }
    private void writeJson(Path path, Object value) throws Exception {
        Files.writeString(path, new GsonBuilder().setPrettyPrinting().create().toJson(value) + "\n");
    }
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Path out = Paths.get(args[0]);
        view = args[1];
        JsonObject layout = JsonParser.parseString(Files.readString(Paths.get(args[2]))).getAsJsonObject();
        Files.createDirectories(out);
        // The generic 8051 pointer helpers have conditional RET paths. The
        // generic no-return heuristic wrongly truncates callers in these images.
        setAnalysisOption(currentProgram, "Non-Returning Functions - Discovered", "false");
        Memory memory = currentProgram.getMemory();
        for (MemoryBlock b : memory.getBlocks()) {
            if (b.getStart().getAddressSpace().equals(currentProgram.getAddressFactory().getDefaultAddressSpace())) {
                b.setRead(true); b.setWrite(false); b.setExecute(true);
            }
        }
        // Preserve register polling. Low XDATA also holds ordinary firmware RAM.
        for (String spaceName : new String[]{"EXTMEM", "INTMEM", "SFR", "BITS"}) {
            AddressSpace space = currentProgram.getAddressFactory().getAddressSpace(spaceName);
            if (space == null) continue;
            int size = spaceName.equals("EXTMEM") ? 0x10000 : 0x100;
            boolean exists = false;
            for (MemoryBlock existing : memory.getBlocks()) {
                if (existing.getStart().getAddressSpace().equals(space)) {
                    exists = true;
                    if (spaceName.equals("SFR") || spaceName.equals("BITS")) existing.setVolatile(true);
                }
            }
            if (!exists) {
                MemoryBlock b = memory.createUninitializedBlock(spaceName, space.getAddress(0), size, false);
                b.setRead(true); b.setWrite(true); b.setExecute(false);
                b.setVolatile(spaceName.equals("SFR") || spaceName.equals("BITS"));
                if (spaceName.equals("EXTMEM")) {
                    memory.split(b, space.getAddress(0x8000));
                    memory.getBlock(space.getAddress(0x8000)).setVolatile(true);
                }
            }
        }
        AddressSpace code = currentProgram.getAddressFactory().getDefaultAddressSpace();
        AddressSpace xdata = currentProgram.getAddressFactory().getAddressSpace("EXTMEM");
        if (xdata != null) {
            int[] addresses = {0xc8aa, 0xc8a1, 0xc8a2, 0xc8ab, 0xc8a9, 0x0ad8, 0x0ad9};
            String[] names = {"SPI_OPCODE", "SPI_ADDRESS_LOW", "SPI_ADDRESS_MID", "SPI_ADDRESS_HIGH",
                "SPI_START_STATUS", "PROGRAM_REMAINING_HIGH", "PROGRAM_REMAINING_LOW"};
            for (int i = 0; i < addresses.length; i++) createLabel(xdata.getAddress(addresses[i]), names[i], true);
        }
        for (JsonElement item : layout.getAsJsonArray("case_dispatch_helpers")) {
            Address a = code.getAddress(item.getAsJsonObject().get("cpu_address").getAsInt());
            disassemble(a);
            Function helper = getFunctionAt(a);
            if (helper == null) helper = createFunction(a, null);
            helper.setNoReturn(true);
        }
        JsonArray seeds = layout.getAsJsonObject("seeds_by_view").getAsJsonArray(view);
        for (JsonElement seed : seeds) {
            Address a = code.getAddress(seed.getAsInt());
            disassemble(a);
            if (getFunctionAt(a) == null && getInstructionAt(a) != null) createFunction(a, null);
        }
        analyzeAll(currentProgram);
        // Validate LCALL instructions before interpreting inline switch tables.
        // The helper consumes its return address and jumps to a selected block.
        // Model those successors directly and retain all table bytes as data.
        List<JsonObject> confirmedSwitches = new ArrayList<>();
        Set<Integer> appliedSwitches = new HashSet<>();
        for (int pass = 0; pass < 8; pass++) {
            boolean changed = false;
            for (JsonElement item : layout.getAsJsonArray("switch_tables")) {
                JsonObject table = item.getAsJsonObject();
                if (!table.get("view").getAsString().equals(view)) continue;
                int site = table.get("call_cpu_address").getAsInt();
                if (appliedSwitches.contains(site)) continue;
                Instruction call = getInstructionAt(code.getAddress(site));
                if (call == null || !call.getMnemonicString().equalsIgnoreCase("LCALL")) continue;
                int start = table.get("table_cpu_start").getAsInt();
                int length = table.get("table_length").getAsInt();
                clearListing(code.getAddress(start), code.getAddress(start + length - 1));
                createData(code.getAddress(start), new ghidra.program.model.data.ArrayDataType(
                    ghidra.program.model.data.ByteDataType.dataType, length, 1));
                call.setFlowOverride(FlowOverride.BRANCH);
                for (Reference ref : call.getReferencesFrom()) {
                    if (ref.getReferenceType().isFlow()) currentProgram.getReferenceManager().delete(ref);
                }
                for (JsonElement target : table.getAsJsonArray("targets")) {
                    Address a = code.getAddress(target.getAsInt());
                    currentProgram.getReferenceManager().addMemoryReference(call.getAddress(), a,
                        RefType.COMPUTED_JUMP, SourceType.USER_DEFINED, 0);
                    disassemble(a);
                }
                appliedSwitches.add(site); confirmedSwitches.add(table); changed = true;
            }
            if (!changed) break;
            analyzeChanges(currentProgram);
        }
        analyzeChanges(currentProgram);
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (f.getEntryPoint().getAddressSpace().equals(code)) CreateFunctionCmd.fixupFunctionBody(currentProgram, f, monitor);
        }
        writeJson(out.resolve("switch_tables.json"), confirmedSwitches);

        Map<Integer, JsonObject> stubs = new HashMap<>();
        for (JsonElement item : layout.getAsJsonArray("stubs")) {
            JsonObject stub = item.getAsJsonObject();
            stubs.put(stub.get("cpu_address").getAsInt(), stub);
        }
        Map<Integer,String> known = new HashMap<>();
        known.put(0x5196, "gpio_initialize_5196");
        if (view.equals("bank0")) {
            known.put(0xbcb7, "set_xdata_bit5_bcb7");
            known.put(0xbcbe, "set_xdata_bit2_bcbe");
            known.put(0xe02e, "gpio_enable_e02e");
            known.put(0xe725, "enable_e725");
            known.put(0xe4fb, "disable_e4fb");
            known.put(0x8fff, "recovery_counter_8fff");
            known.put(0xb168, "spi_program_driver_b168");
            known.put(0xdb6a, "program_image_offset_db6a");
            known.put(0xe6b6, "program_length_forwarder_e6b6");
            known.put(0xd3a1, "config_program_d3a1");
        } else {
            known.put(0xdd5f, "gpio_argument_control_dd5f");
            known.put(0xdbc8, "update_selector_handler_dbc8");
        }
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            int cpu = (int)f.getEntryPoint().getOffset();
            if (!f.getEntryPoint().getAddressSpace().equals(code)) continue;
            String prefix = cpu < 0x8000 ? "common" : view;
            String name = String.format("%s_%04x", prefix, cpu);
            if (cpu == 0) name = "reset_vector";
            if (cpu == 0x300) name = "bank0_call_dispatch";
            if (cpu == 0x311) name = "bank1_call_dispatch";
            if (known.containsKey(cpu)) name = prefix + "_" + known.get(cpu);
            if (stubs.containsKey(cpu)) {
                JsonObject s = stubs.get(cpu);
                name = String.format("call_bank%d_%04x", s.get("target_bank").getAsInt(), s.get("target_cpu_address").getAsInt());
            }
            // Multiple jump stubs can point to the same target.
            if (currentProgram.getSymbolTable().getGlobalSymbols(name).size() > 0) name += String.format("_at_%04x", cpu);
            f.setName(name, SourceType.USER_DEFINED);
        }

        DecompInterface decompiler = new DecompInterface();
        DecompileOptions options = new DecompileOptions();
        decompiler.setOptions(options);
        decompiler.toggleCCode(true);
        decompiler.toggleSyntaxTree(true);
        if (!decompiler.openProgram(currentProgram)) throw new IOException(decompiler.getLastMessage());
        List<Map<String, Object>> functions = new ArrayList<>();
        Map<String, StringBuilder> modules = new TreeMap<>();
        StringBuilder assembly = new StringBuilder("; ADT 8051 " + view + "\n; CPU | body offset | original file offset | bytes | instruction\n");
        AddressSet decoded = new AddressSet();
        for (Instruction ins : currentProgram.getListing().getInstructions(true)) {
            Address a = ins.getAddress();
            if (!a.getAddressSpace().equals(code)) continue;
            int cpu = (int)a.getOffset();
            if (view.equals("bank1") && cpu < 0x8000) continue;
            decoded.add(ins.getMinAddress(), ins.getMaxAddress());
            assembly.append(String.format("%04x %05x %05x %-7s %s\n", cpu, bodyOffset(cpu), bodyOffset(cpu) + 4, hex(ins.getBytes()), ins));
        }
        Files.writeString(out.resolve("instructions.asm"), assembly.toString());
        int completed = 0;
        int warningCount = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            Address entry = f.getEntryPoint();
            if (!entry.getAddressSpace().equals(code)) continue;
            int cpu = (int)entry.getOffset();
            if (view.equals("bank1") && cpu < 0x8000) continue;
            String module = cpu < 0x300 ? "startup_and_vectors.c" : cpu < 0x700 ? "bank_calls.c" :
                String.format("code_%04x.c", cpu & 0xf000);
            StringBuilder source = modules.computeIfAbsent(module, x -> new StringBuilder(
                "/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.\n" +
                " * This is analysis pseudocode, not a buildable replacement firmware.\n" +
                " * See functions.json and instructions.asm for original bytes and ranges. */\n" +
                "#include \"../../../decompiler_types.h\"\n\n"));
            DecompileResults result = decompiler.decompileFunction(f, 30, monitor);
            boolean ok = result.decompileCompleted() && result.getDecompiledFunction() != null;
            Map<String,Object> record = new LinkedHashMap<>();
            record.put("name", f.getName()); record.put("entry_cpu_address", cpu);
            record.put("body_offset", bodyOffset(cpu)); record.put("file_offset", bodyOffset(cpu) + 4);
            record.put("code_path", module); record.put("decompile_completed", ok);
            record.put("warning", result.getErrorMessage());
            List<String> warnings = new ArrayList<>();
            if (ok) {
                java.util.regex.Matcher m = java.util.regex.Pattern.compile("/\\* WARNING: (.*?)\\*/", java.util.regex.Pattern.DOTALL)
                    .matcher(result.getDecompiledFunction().getC());
                while (m.find()) warnings.add(m.group(1).trim());
            }
            record.put("analysis_warnings", warnings); warningCount += warnings.size();
            List<Map<String,Object>> ranges = new ArrayList<>();
            for (AddressRange range : f.getBody().getAddressRanges()) {
                int start = (int)range.getMinAddress().getOffset();
                int length = (int)range.getLength();
                byte[] bytes = new byte[length];
                memory.getBytes(range.getMinAddress(), bytes);
                Map<String,Object> r = new LinkedHashMap<>();
                r.put("cpu_start", start); r.put("body_start", bodyOffset(start)); r.put("length", length);
                r.put("sha256", hex(MessageDigest.getInstance("SHA-256").digest(bytes)));
                ranges.add(r);
            }
            record.put("ranges", ranges);
            record.put("calls", f.getCalledFunctions(monitor).stream().map(Function::getName).sorted().toArray());
            List<String> refs = new ArrayList<>();
            for (Instruction ins : currentProgram.getListing().getInstructions(f.getBody(), true)) {
                for (Reference ref : ins.getReferencesFrom()) {
                    if (!ref.getToAddress().getAddressSpace().equals(code)) refs.add(ref.getToAddress().toString());
                }
            }
            record.put("data_references", new TreeSet<>(refs));
            if (stubs.containsKey(cpu)) record.put("bank_call", stubs.get(cpu));
            source.append(String.format("/* FUNCTION %s | CPU 0x%04x | body 0x%05x | file 0x%05x\n", f.getName(), cpu, bodyOffset(cpu), bodyOffset(cpu) + 4));
            if (stubs.containsKey(cpu)) {
                JsonObject s = stubs.get(cpu);
                source.append(String.format(" * Bank trampoline: call bank%d CPU 0x%04x through synthetic RET.\n", s.get("target_bank").getAsInt(), s.get("target_cpu_address").getAsInt()));
            }
            source.append(" */\n");
            if (ok) { source.append(result.getDecompiledFunction().getC()); completed++; }
            else source.append("/* DECOMPILATION FAILED: " + result.getErrorMessage().replace("*/", "* /") + " */\n");
            source.append("\n\n");
            functions.add(record);
        }
        decompiler.dispose();
        for (Map.Entry<String,StringBuilder> module : modules.entrySet()) Files.writeString(out.resolve(module.getKey()), module.getValue().toString());
        List<Map<String,Object>> coverage = new ArrayList<>();
        for (AddressRange range : decoded.getAddressRanges()) {
            Map<String,Object> r = new LinkedHashMap<>();
            int start = (int)range.getMinAddress().getOffset();
            r.put("cpu_start", start); r.put("body_start", bodyOffset(start)); r.put("length", range.getLength());
            coverage.add(r);
        }
        writeJson(out.resolve("functions.json"), functions);
        writeJson(out.resolve("coverage.json"), coverage);
        Map<String,Object> done = new LinkedHashMap<>();
        done.put("ghidra_version", ghidra.framework.Application.getApplicationVersion());
        done.put("functions", functions.size()); done.put("decompiled", completed);
        done.put("analysis_warning_count", warningCount);
        writeJson(out.resolve("export_complete.json"), done);
        println("ADT_EXPORT " + view + " functions=" + functions.size() + " decompiled=" + completed + " instruction_bytes=" + decoded.getNumAddresses());
    }
}
