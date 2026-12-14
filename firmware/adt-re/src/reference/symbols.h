#ifndef PDX_REFERENCE_SYMBOLS_H
#define PDX_REFERENCE_SYMBOLS_H
/* Address-space names for the navigable decompiler reference.
 * A named role can apply only within the routine that uses this scratch byte.
 * This byte model does not emulate SFR93 paging. Use ../memory.c for reviewed helpers.
 * RAM_/REG_ macros here are byte lvalues, unlike the address enums in platform.h. */
#include "../../decompiler_types.h"
extern volatile uint8_t reference_xdata[65536];
extern volatile uint8_t reference_idata[256];
extern volatile uint8_t reference_sfr[256];
#define REFERENCE_XDATA_BYTE(address) (reference_xdata[(uint16_t)(address)])
#define REFERENCE_IDATA_BYTE(address) (reference_idata[(uint8_t)(address)])
#define REFERENCE_SFR_BYTE(address) (reference_sfr[(uint8_t)(address)])

/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_21 REFERENCE_IDATA_BYTE(0x0021)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_22 REFERENCE_IDATA_BYTE(0x0022)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_23 REFERENCE_IDATA_BYTE(0x0023)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_24 REFERENCE_IDATA_BYTE(0x0024)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_25 REFERENCE_IDATA_BYTE(0x0025)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_26 REFERENCE_IDATA_BYTE(0x0026)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_27 REFERENCE_IDATA_BYTE(0x0027)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_28 REFERENCE_IDATA_BYTE(0x0028)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_29 REFERENCE_IDATA_BYTE(0x0029)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_37 REFERENCE_IDATA_BYTE(0x0037)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_38 REFERENCE_IDATA_BYTE(0x0038)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_39 REFERENCE_IDATA_BYTE(0x0039)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_3A REFERENCE_IDATA_BYTE(0x003a)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_3B REFERENCE_IDATA_BYTE(0x003b)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_3C REFERENCE_IDATA_BYTE(0x003c)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_3D REFERENCE_IDATA_BYTE(0x003d)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_3E REFERENCE_IDATA_BYTE(0x003e)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_3F REFERENCE_IDATA_BYTE(0x003f)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_40 REFERENCE_IDATA_BYTE(0x0040)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_41 REFERENCE_IDATA_BYTE(0x0041)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_42 REFERENCE_IDATA_BYTE(0x0042)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_43 REFERENCE_IDATA_BYTE(0x0043)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_44 REFERENCE_IDATA_BYTE(0x0044)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_45 REFERENCE_IDATA_BYTE(0x0045)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_46 REFERENCE_IDATA_BYTE(0x0046)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_47 REFERENCE_IDATA_BYTE(0x0047)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_4D REFERENCE_IDATA_BYTE(0x004d)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_4E REFERENCE_IDATA_BYTE(0x004e)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_4F REFERENCE_IDATA_BYTE(0x004f)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_50 REFERENCE_IDATA_BYTE(0x0050)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_51 REFERENCE_IDATA_BYTE(0x0051)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_52 REFERENCE_IDATA_BYTE(0x0052)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_53 REFERENCE_IDATA_BYTE(0x0053)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_54 REFERENCE_IDATA_BYTE(0x0054)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_55 REFERENCE_IDATA_BYTE(0x0055)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_56 REFERENCE_IDATA_BYTE(0x0056)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_57 REFERENCE_IDATA_BYTE(0x0057)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_58 REFERENCE_IDATA_BYTE(0x0058)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_59 REFERENCE_IDATA_BYTE(0x0059)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_5A REFERENCE_IDATA_BYTE(0x005a)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_5B REFERENCE_IDATA_BYTE(0x005b)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_5C REFERENCE_IDATA_BYTE(0x005c)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_5D REFERENCE_IDATA_BYTE(0x005d)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_5E REFERENCE_IDATA_BYTE(0x005e)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_5F REFERENCE_IDATA_BYTE(0x005f)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_60 REFERENCE_IDATA_BYTE(0x0060)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_61 REFERENCE_IDATA_BYTE(0x0061)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_62 REFERENCE_IDATA_BYTE(0x0062)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_63 REFERENCE_IDATA_BYTE(0x0063)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_64 REFERENCE_IDATA_BYTE(0x0064)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_65 REFERENCE_IDATA_BYTE(0x0065)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_6A REFERENCE_IDATA_BYTE(0x006a)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_6B REFERENCE_IDATA_BYTE(0x006b)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_6C REFERENCE_IDATA_BYTE(0x006c)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_6D REFERENCE_IDATA_BYTE(0x006d)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_6E REFERENCE_IDATA_BYTE(0x006e)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_6F REFERENCE_IDATA_BYTE(0x006f)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_70 REFERENCE_IDATA_BYTE(0x0070)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_71 REFERENCE_IDATA_BYTE(0x0071)
/* Compiler scratch byte; purpose depends on the current caller. */
#define IDATA_72 REFERENCE_IDATA_BYTE(0x0072)
/* Code bank selector. */
#define SFR_CODE_BANK REFERENCE_SFR_BYTE(0x0096)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0000 REFERENCE_XDATA_BYTE(0x0000)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0001 REFERENCE_XDATA_BYTE(0x0001)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_ENABLE_COMMAND_RESULT REFERENCE_XDATA_BYTE(0x0002)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0003 REFERENCE_XDATA_BYTE(0x0003)
/* Updater image selector; zero selects the primary region. */
#define RAM_FLASH_IMAGE_REGION REFERENCE_XDATA_BYTE(0x0004)
/* Updater segment selector; nonzero selects the second segment. */
#define RAM_FLASH_PAYLOAD_SEGMENT REFERENCE_XDATA_BYTE(0x0005)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0006 REFERENCE_XDATA_BYTE(0x0006)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0007 REFERENCE_XDATA_BYTE(0x0007)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_000A REFERENCE_XDATA_BYTE(0x000a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_000B REFERENCE_XDATA_BYTE(0x000b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_002D REFERENCE_XDATA_BYTE(0x002d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_002E REFERENCE_XDATA_BYTE(0x002e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0050 REFERENCE_XDATA_BYTE(0x0050)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0051 REFERENCE_XDATA_BYTE(0x0051)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0052 REFERENCE_XDATA_BYTE(0x0052)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0053 REFERENCE_XDATA_BYTE(0x0053)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0054 REFERENCE_XDATA_BYTE(0x0054)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0055 REFERENCE_XDATA_BYTE(0x0055)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0056 REFERENCE_XDATA_BYTE(0x0056)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0057 REFERENCE_XDATA_BYTE(0x0057)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_009F REFERENCE_XDATA_BYTE(0x009f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_00BF REFERENCE_XDATA_BYTE(0x00bf)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_00C2 REFERENCE_XDATA_BYTE(0x00c2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_00E2 REFERENCE_XDATA_BYTE(0x00e2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_00E5 REFERENCE_XDATA_BYTE(0x00e5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0105 REFERENCE_XDATA_BYTE(0x0105)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0108 REFERENCE_XDATA_BYTE(0x0108)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0128 REFERENCE_XDATA_BYTE(0x0128)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_012B REFERENCE_XDATA_BYTE(0x012b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_014E REFERENCE_XDATA_BYTE(0x014e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0171 REFERENCE_XDATA_BYTE(0x0171)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_01B4 REFERENCE_XDATA_BYTE(0x01b4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_01B6 REFERENCE_XDATA_BYTE(0x01b6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0203 REFERENCE_XDATA_BYTE(0x0203)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_020D REFERENCE_XDATA_BYTE(0x020d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_020E REFERENCE_XDATA_BYTE(0x020e)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONFIGURATION_TABLE_INDEX REFERENCE_XDATA_BYTE(0x0213)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0214 REFERENCE_XDATA_BYTE(0x0214)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0215 REFERENCE_XDATA_BYTE(0x0215)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0216 REFERENCE_XDATA_BYTE(0x0216)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0217 REFERENCE_XDATA_BYTE(0x0217)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0218 REFERENCE_XDATA_BYTE(0x0218)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0219 REFERENCE_XDATA_BYTE(0x0219)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_021A REFERENCE_XDATA_BYTE(0x021a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_021B REFERENCE_XDATA_BYTE(0x021b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_023F REFERENCE_XDATA_BYTE(0x023f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0240 REFERENCE_XDATA_BYTE(0x0240)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0247 REFERENCE_XDATA_BYTE(0x0247)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0248 REFERENCE_XDATA_BYTE(0x0248)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0249 REFERENCE_XDATA_BYTE(0x0249)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_024A REFERENCE_XDATA_BYTE(0x024a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_024B REFERENCE_XDATA_BYTE(0x024b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_024C REFERENCE_XDATA_BYTE(0x024c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_024D REFERENCE_XDATA_BYTE(0x024d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_024E REFERENCE_XDATA_BYTE(0x024e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_024F REFERENCE_XDATA_BYTE(0x024f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0250 REFERENCE_XDATA_BYTE(0x0250)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0251 REFERENCE_XDATA_BYTE(0x0251)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0252 REFERENCE_XDATA_BYTE(0x0252)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0253 REFERENCE_XDATA_BYTE(0x0253)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0254 REFERENCE_XDATA_BYTE(0x0254)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0255 REFERENCE_XDATA_BYTE(0x0255)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0256 REFERENCE_XDATA_BYTE(0x0256)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0257 REFERENCE_XDATA_BYTE(0x0257)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0273 REFERENCE_XDATA_BYTE(0x0273)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0274 REFERENCE_XDATA_BYTE(0x0274)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0440 REFERENCE_XDATA_BYTE(0x0440)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0441 REFERENCE_XDATA_BYTE(0x0441)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0443 REFERENCE_XDATA_BYTE(0x0443)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0444 REFERENCE_XDATA_BYTE(0x0444)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0445 REFERENCE_XDATA_BYTE(0x0445)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0446 REFERENCE_XDATA_BYTE(0x0446)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0447 REFERENCE_XDATA_BYTE(0x0447)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0448 REFERENCE_XDATA_BYTE(0x0448)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0449 REFERENCE_XDATA_BYTE(0x0449)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_044A REFERENCE_XDATA_BYTE(0x044a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0453 REFERENCE_XDATA_BYTE(0x0453)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0454 REFERENCE_XDATA_BYTE(0x0454)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0455 REFERENCE_XDATA_BYTE(0x0455)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0456 REFERENCE_XDATA_BYTE(0x0456)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0457 REFERENCE_XDATA_BYTE(0x0457)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0458 REFERENCE_XDATA_BYTE(0x0458)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_RECOVERY_INPUT_PRESENT REFERENCE_XDATA_BYTE(0x05b5)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_RECOVERY_INPUT_CHANGED REFERENCE_XDATA_BYTE(0x05b6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05B7 REFERENCE_XDATA_BYTE(0x05b7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05C0 REFERENCE_XDATA_BYTE(0x05c0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05CE REFERENCE_XDATA_BYTE(0x05ce)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05CF REFERENCE_XDATA_BYTE(0x05cf)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_DEFERRED_SERVICE_PENDING REFERENCE_XDATA_BYTE(0x05d8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05DB REFERENCE_XDATA_BYTE(0x05db)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05DD REFERENCE_XDATA_BYTE(0x05dd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05DE REFERENCE_XDATA_BYTE(0x05de)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05DF REFERENCE_XDATA_BYTE(0x05df)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05E0 REFERENCE_XDATA_BYTE(0x05e0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_05E1 REFERENCE_XDATA_BYTE(0x05e1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0642 REFERENCE_XDATA_BYTE(0x0642)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0662 REFERENCE_XDATA_BYTE(0x0662)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0682 REFERENCE_XDATA_BYTE(0x0682)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06A5 REFERENCE_XDATA_BYTE(0x06a5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06A6 REFERENCE_XDATA_BYTE(0x06a6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06A7 REFERENCE_XDATA_BYTE(0x06a7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06A8 REFERENCE_XDATA_BYTE(0x06a8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06A9 REFERENCE_XDATA_BYTE(0x06a9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06AA REFERENCE_XDATA_BYTE(0x06aa)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06AB REFERENCE_XDATA_BYTE(0x06ab)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06AC REFERENCE_XDATA_BYTE(0x06ac)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06AF REFERENCE_XDATA_BYTE(0x06af)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06B0 REFERENCE_XDATA_BYTE(0x06b0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06B1 REFERENCE_XDATA_BYTE(0x06b1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06B2 REFERENCE_XDATA_BYTE(0x06b2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06B4 REFERENCE_XDATA_BYTE(0x06b4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06B5 REFERENCE_XDATA_BYTE(0x06b5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06B7 REFERENCE_XDATA_BYTE(0x06b7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06B9 REFERENCE_XDATA_BYTE(0x06b9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06BA REFERENCE_XDATA_BYTE(0x06ba)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06BC REFERENCE_XDATA_BYTE(0x06bc)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06BD REFERENCE_XDATA_BYTE(0x06bd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06C6 REFERENCE_XDATA_BYTE(0x06c6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06C8 REFERENCE_XDATA_BYTE(0x06c8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06C9 REFERENCE_XDATA_BYTE(0x06c9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06CE REFERENCE_XDATA_BYTE(0x06ce)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06CF REFERENCE_XDATA_BYTE(0x06cf)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D0 REFERENCE_XDATA_BYTE(0x06d0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D1 REFERENCE_XDATA_BYTE(0x06d1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D2 REFERENCE_XDATA_BYTE(0x06d2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D3 REFERENCE_XDATA_BYTE(0x06d3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D4 REFERENCE_XDATA_BYTE(0x06d4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D5 REFERENCE_XDATA_BYTE(0x06d5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D6 REFERENCE_XDATA_BYTE(0x06d6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D7 REFERENCE_XDATA_BYTE(0x06d7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D8 REFERENCE_XDATA_BYTE(0x06d8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06D9 REFERENCE_XDATA_BYTE(0x06d9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06DA REFERENCE_XDATA_BYTE(0x06da)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06DB REFERENCE_XDATA_BYTE(0x06db)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06DC REFERENCE_XDATA_BYTE(0x06dc)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06DD REFERENCE_XDATA_BYTE(0x06dd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06DE REFERENCE_XDATA_BYTE(0x06de)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06DF REFERENCE_XDATA_BYTE(0x06df)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06E0 REFERENCE_XDATA_BYTE(0x06e0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06E3 REFERENCE_XDATA_BYTE(0x06e3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06E4 REFERENCE_XDATA_BYTE(0x06e4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_06E5 REFERENCE_XDATA_BYTE(0x06e5)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_AUXILIARY_WORK_PENDING REFERENCE_XDATA_BYTE(0x070d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_070E REFERENCE_XDATA_BYTE(0x070e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_070F REFERENCE_XDATA_BYTE(0x070f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0710 REFERENCE_XDATA_BYTE(0x0710)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0711 REFERENCE_XDATA_BYTE(0x0711)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0712 REFERENCE_XDATA_BYTE(0x0712)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0739 REFERENCE_XDATA_BYTE(0x0739)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_073A REFERENCE_XDATA_BYTE(0x073a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_074B REFERENCE_XDATA_BYTE(0x074b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_074C REFERENCE_XDATA_BYTE(0x074c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_074D REFERENCE_XDATA_BYTE(0x074d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_074E REFERENCE_XDATA_BYTE(0x074e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_075A REFERENCE_XDATA_BYTE(0x075a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_076A REFERENCE_XDATA_BYTE(0x076a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_076F REFERENCE_XDATA_BYTE(0x076f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0770 REFERENCE_XDATA_BYTE(0x0770)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0771 REFERENCE_XDATA_BYTE(0x0771)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0772 REFERENCE_XDATA_BYTE(0x0772)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0773 REFERENCE_XDATA_BYTE(0x0773)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0774 REFERENCE_XDATA_BYTE(0x0774)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0775 REFERENCE_XDATA_BYTE(0x0775)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0779 REFERENCE_XDATA_BYTE(0x0779)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_077A REFERENCE_XDATA_BYTE(0x077a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_077B REFERENCE_XDATA_BYTE(0x077b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_077C REFERENCE_XDATA_BYTE(0x077c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_077D REFERENCE_XDATA_BYTE(0x077d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_077E REFERENCE_XDATA_BYTE(0x077e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_077F REFERENCE_XDATA_BYTE(0x077f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0784 REFERENCE_XDATA_BYTE(0x0784)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0785 REFERENCE_XDATA_BYTE(0x0785)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0786 REFERENCE_XDATA_BYTE(0x0786)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0787 REFERENCE_XDATA_BYTE(0x0787)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0788 REFERENCE_XDATA_BYTE(0x0788)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0789 REFERENCE_XDATA_BYTE(0x0789)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_078A REFERENCE_XDATA_BYTE(0x078a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_078B REFERENCE_XDATA_BYTE(0x078b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_078C REFERENCE_XDATA_BYTE(0x078c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0795 REFERENCE_XDATA_BYTE(0x0795)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0796 REFERENCE_XDATA_BYTE(0x0796)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0797 REFERENCE_XDATA_BYTE(0x0797)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0798 REFERENCE_XDATA_BYTE(0x0798)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0799 REFERENCE_XDATA_BYTE(0x0799)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_079A REFERENCE_XDATA_BYTE(0x079a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_079B REFERENCE_XDATA_BYTE(0x079b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07D8 REFERENCE_XDATA_BYTE(0x07d8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07D9 REFERENCE_XDATA_BYTE(0x07d9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07DA REFERENCE_XDATA_BYTE(0x07da)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_AUXILIARY_FOLLOWUP_PENDING REFERENCE_XDATA_BYTE(0x07db)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F0 REFERENCE_XDATA_BYTE(0x07f0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F1 REFERENCE_XDATA_BYTE(0x07f1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F2 REFERENCE_XDATA_BYTE(0x07f2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F3 REFERENCE_XDATA_BYTE(0x07f3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F4 REFERENCE_XDATA_BYTE(0x07f4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F5 REFERENCE_XDATA_BYTE(0x07f5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F6 REFERENCE_XDATA_BYTE(0x07f6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07F7 REFERENCE_XDATA_BYTE(0x07f7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_07FF REFERENCE_XDATA_BYTE(0x07ff)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0804 REFERENCE_XDATA_BYTE(0x0804)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0805 REFERENCE_XDATA_BYTE(0x0805)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0815 REFERENCE_XDATA_BYTE(0x0815)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0819 REFERENCE_XDATA_BYTE(0x0819)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_081A REFERENCE_XDATA_BYTE(0x081a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_081B REFERENCE_XDATA_BYTE(0x081b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_081E REFERENCE_XDATA_BYTE(0x081e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_081F REFERENCE_XDATA_BYTE(0x081f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0828 REFERENCE_XDATA_BYTE(0x0828)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_082A REFERENCE_XDATA_BYTE(0x082a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0864 REFERENCE_XDATA_BYTE(0x0864)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0865 REFERENCE_XDATA_BYTE(0x0865)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONNECTION_COUNTER_HIGH REFERENCE_XDATA_BYTE(0x0866)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONNECTION_COUNTER_LOW REFERENCE_XDATA_BYTE(0x0867)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_086A REFERENCE_XDATA_BYTE(0x086a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_086B REFERENCE_XDATA_BYTE(0x086b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_086C REFERENCE_XDATA_BYTE(0x086c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0871 REFERENCE_XDATA_BYTE(0x0871)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0872 REFERENCE_XDATA_BYTE(0x0872)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0873 REFERENCE_XDATA_BYTE(0x0873)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0877 REFERENCE_XDATA_BYTE(0x0877)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0878 REFERENCE_XDATA_BYTE(0x0878)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0879 REFERENCE_XDATA_BYTE(0x0879)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_087A REFERENCE_XDATA_BYTE(0x087a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_087B REFERENCE_XDATA_BYTE(0x087b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_087C REFERENCE_XDATA_BYTE(0x087c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_087E REFERENCE_XDATA_BYTE(0x087e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0882 REFERENCE_XDATA_BYTE(0x0882)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0883 REFERENCE_XDATA_BYTE(0x0883)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0884 REFERENCE_XDATA_BYTE(0x0884)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_088D REFERENCE_XDATA_BYTE(0x088d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0890 REFERENCE_XDATA_BYTE(0x0890)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0891 REFERENCE_XDATA_BYTE(0x0891)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0892 REFERENCE_XDATA_BYTE(0x0892)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09A3 REFERENCE_XDATA_BYTE(0x09a3)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONNECTION_DIRTY REFERENCE_XDATA_BYTE(0x09a4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09A5 REFERENCE_XDATA_BYTE(0x09a5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09A6 REFERENCE_XDATA_BYTE(0x09a6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09A7 REFERENCE_XDATA_BYTE(0x09a7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09A8 REFERENCE_XDATA_BYTE(0x09a8)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONNECTION_EVENT_FLAGS REFERENCE_XDATA_BYTE(0x09a9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09AA REFERENCE_XDATA_BYTE(0x09aa)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09AE REFERENCE_XDATA_BYTE(0x09ae)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09B7 REFERENCE_XDATA_BYTE(0x09b7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09B8 REFERENCE_XDATA_BYTE(0x09b8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09B9 REFERENCE_XDATA_BYTE(0x09b9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09BA REFERENCE_XDATA_BYTE(0x09ba)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09BE REFERENCE_XDATA_BYTE(0x09be)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09BF REFERENCE_XDATA_BYTE(0x09bf)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09C0 REFERENCE_XDATA_BYTE(0x09c0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09C1 REFERENCE_XDATA_BYTE(0x09c1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09C2 REFERENCE_XDATA_BYTE(0x09c2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09C3 REFERENCE_XDATA_BYTE(0x09c3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09C5 REFERENCE_XDATA_BYTE(0x09c5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09C8 REFERENCE_XDATA_BYTE(0x09c8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09C9 REFERENCE_XDATA_BYTE(0x09c9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09CA REFERENCE_XDATA_BYTE(0x09ca)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_09CB REFERENCE_XDATA_BYTE(0x09cb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A0C REFERENCE_XDATA_BYTE(0x0a0c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A0D REFERENCE_XDATA_BYTE(0x0a0d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A10 REFERENCE_XDATA_BYTE(0x0a10)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A12 REFERENCE_XDATA_BYTE(0x0a12)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A14 REFERENCE_XDATA_BYTE(0x0a14)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A1F REFERENCE_XDATA_BYTE(0x0a1f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A20 REFERENCE_XDATA_BYTE(0x0a20)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A21 REFERENCE_XDATA_BYTE(0x0a21)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A22 REFERENCE_XDATA_BYTE(0x0a22)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A23 REFERENCE_XDATA_BYTE(0x0a23)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A24 REFERENCE_XDATA_BYTE(0x0a24)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A25 REFERENCE_XDATA_BYTE(0x0a25)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A26 REFERENCE_XDATA_BYTE(0x0a26)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A27 REFERENCE_XDATA_BYTE(0x0a27)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A28 REFERENCE_XDATA_BYTE(0x0a28)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_RUNTIME_MODE_FLAGS REFERENCE_XDATA_BYTE(0x0a29)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONFIGURATION_MODE REFERENCE_XDATA_BYTE(0x0a2a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A2B REFERENCE_XDATA_BYTE(0x0a2b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A71 REFERENCE_XDATA_BYTE(0x0a71)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A72 REFERENCE_XDATA_BYTE(0x0a72)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A73 REFERENCE_XDATA_BYTE(0x0a73)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A74 REFERENCE_XDATA_BYTE(0x0a74)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A75 REFERENCE_XDATA_BYTE(0x0a75)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A76 REFERENCE_XDATA_BYTE(0x0a76)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A77 REFERENCE_XDATA_BYTE(0x0a77)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A78 REFERENCE_XDATA_BYTE(0x0a78)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A79 REFERENCE_XDATA_BYTE(0x0a79)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A7A REFERENCE_XDATA_BYTE(0x0a7a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A7B REFERENCE_XDATA_BYTE(0x0a7b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A7C REFERENCE_XDATA_BYTE(0x0a7c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A7D REFERENCE_XDATA_BYTE(0x0a7d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A7E REFERENCE_XDATA_BYTE(0x0a7e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A7F REFERENCE_XDATA_BYTE(0x0a7f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A80 REFERENCE_XDATA_BYTE(0x0a80)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A81 REFERENCE_XDATA_BYTE(0x0a81)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A82 REFERENCE_XDATA_BYTE(0x0a82)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A83 REFERENCE_XDATA_BYTE(0x0a83)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A84 REFERENCE_XDATA_BYTE(0x0a84)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A85 REFERENCE_XDATA_BYTE(0x0a85)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A86 REFERENCE_XDATA_BYTE(0x0a86)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A87 REFERENCE_XDATA_BYTE(0x0a87)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A88 REFERENCE_XDATA_BYTE(0x0a88)
/* Main enable path state: 0 unprocessed, 1 first path, 2 second path. */
#define RAM_ENABLE_PHASE REFERENCE_XDATA_BYTE(0x0a89)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_DISPATCH_PERIODIC_EVENT REFERENCE_XDATA_BYTE(0x0a8a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A8B REFERENCE_XDATA_BYTE(0x0a8b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A8C REFERENCE_XDATA_BYTE(0x0a8c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A8D REFERENCE_XDATA_BYTE(0x0a8d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A8E REFERENCE_XDATA_BYTE(0x0a8e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A8F REFERENCE_XDATA_BYTE(0x0a8f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A90 REFERENCE_XDATA_BYTE(0x0a90)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A91 REFERENCE_XDATA_BYTE(0x0a91)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0A92 REFERENCE_XDATA_BYTE(0x0a92)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AAB REFERENCE_XDATA_BYTE(0x0aab)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AAC REFERENCE_XDATA_BYTE(0x0aac)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AAD REFERENCE_XDATA_BYTE(0x0aad)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AAE REFERENCE_XDATA_BYTE(0x0aae)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_FLASH_TRANSFER_LENGTH_HIGH REFERENCE_XDATA_BYTE(0x0ab1)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_FLASH_TRANSFER_LENGTH_LOW REFERENCE_XDATA_BYTE(0x0ab2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AB3 REFERENCE_XDATA_BYTE(0x0ab3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AB4 REFERENCE_XDATA_BYTE(0x0ab4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AB5 REFERENCE_XDATA_BYTE(0x0ab5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AB6 REFERENCE_XDATA_BYTE(0x0ab6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0ABD REFERENCE_XDATA_BYTE(0x0abd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0ABE REFERENCE_XDATA_BYTE(0x0abe)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0ABF REFERENCE_XDATA_BYTE(0x0abf)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AC0 REFERENCE_XDATA_BYTE(0x0ac0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AC1 REFERENCE_XDATA_BYTE(0x0ac1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AC2 REFERENCE_XDATA_BYTE(0x0ac2)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_FLASH_ARGUMENT_ADDRESS REFERENCE_XDATA_BYTE(0x0acd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0ACE REFERENCE_XDATA_BYTE(0x0ace)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0ACF REFERENCE_XDATA_BYTE(0x0acf)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AD0 REFERENCE_XDATA_BYTE(0x0ad0)
/* High byte of the update length forwarded to the page driver. */
#define RAM_COMMAND_ARGUMENT0 REFERENCE_XDATA_BYTE(0x0ad1)
/* Low byte of that update length; this scratch byte has other callers. */
#define RAM_COMMAND_ARGUMENT1 REFERENCE_XDATA_BYTE(0x0ad2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AD3 REFERENCE_XDATA_BYTE(0x0ad3)
/* Most significant byte of page-driver address scratch. */
#define RAM_PROGRAM_ADDRESS REFERENCE_XDATA_BYTE(0x0ad4)
/* Page-driver address scratch, bits 16..23. */
#define PROGRAM_ADDRESS_BYTE2 REFERENCE_XDATA_BYTE(0x0ad5)
/* Page-driver address scratch, bits 8..15. */
#define PROGRAM_ADDRESS_BYTE1 REFERENCE_XDATA_BYTE(0x0ad6)
/* Least significant byte of page-driver address scratch. */
#define PROGRAM_ADDRESS_BYTE0 REFERENCE_XDATA_BYTE(0x0ad7)
/* High byte of the page-driver remaining length. */
#define RAM_PROGRAM_REMAINING REFERENCE_XDATA_BYTE(0x0ad8)
/* Low byte of the page-driver remaining length. */
#define PROGRAM_REMAINING_LOW REFERENCE_XDATA_BYTE(0x0ad9)
/* Maximum chunk byte count used by the page driver. */
#define RAM_PROGRAM_CHUNK_LIMIT REFERENCE_XDATA_BYTE(0x0ada)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0ADB REFERENCE_XDATA_BYTE(0x0adb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0ADC REFERENCE_XDATA_BYTE(0x0adc)
/* Most significant byte of generic SPI command address scratch. */
#define RAM_SPI_COMMAND_ADDRESS REFERENCE_XDATA_BYTE(0x0add)
/* Generic SPI command address scratch, bits 16..23. */
#define SPI_COMMAND_ADDRESS_BYTE2 REFERENCE_XDATA_BYTE(0x0ade)
/* Generic SPI command address scratch, bits 8..15. */
#define SPI_COMMAND_ADDRESS_BYTE1 REFERENCE_XDATA_BYTE(0x0adf)
/* High byte of generic SPI command transfer count. */
#define RAM_SPI_COMMAND_COUNT REFERENCE_XDATA_BYTE(0x0ae1)
/* Low byte of generic SPI command transfer count. */
#define SPI_COMMAND_COUNT_LOW REFERENCE_XDATA_BYTE(0x0ae2)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_HOST_TRANSFER_PENDING REFERENCE_XDATA_BYTE(0x0ae3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AE4 REFERENCE_XDATA_BYTE(0x0ae4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AE5 REFERENCE_XDATA_BYTE(0x0ae5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AE6 REFERENCE_XDATA_BYTE(0x0ae6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AE7 REFERENCE_XDATA_BYTE(0x0ae7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AE8 REFERENCE_XDATA_BYTE(0x0ae8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AE9 REFERENCE_XDATA_BYTE(0x0ae9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AEA REFERENCE_XDATA_BYTE(0x0aea)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AEB REFERENCE_XDATA_BYTE(0x0aeb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AEC REFERENCE_XDATA_BYTE(0x0aec)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AED REFERENCE_XDATA_BYTE(0x0aed)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AEE REFERENCE_XDATA_BYTE(0x0aee)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AEF REFERENCE_XDATA_BYTE(0x0aef)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF0 REFERENCE_XDATA_BYTE(0x0af0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF1 REFERENCE_XDATA_BYTE(0x0af1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF2 REFERENCE_XDATA_BYTE(0x0af2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF3 REFERENCE_XDATA_BYTE(0x0af3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF4 REFERENCE_XDATA_BYTE(0x0af4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF6 REFERENCE_XDATA_BYTE(0x0af6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF7 REFERENCE_XDATA_BYTE(0x0af7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF8 REFERENCE_XDATA_BYTE(0x0af8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AF9 REFERENCE_XDATA_BYTE(0x0af9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AFA REFERENCE_XDATA_BYTE(0x0afa)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AFB REFERENCE_XDATA_BYTE(0x0afb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AFD REFERENCE_XDATA_BYTE(0x0afd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AFE REFERENCE_XDATA_BYTE(0x0afe)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0AFF REFERENCE_XDATA_BYTE(0x0aff)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B00 REFERENCE_XDATA_BYTE(0x0b00)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B01 REFERENCE_XDATA_BYTE(0x0b01)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B02 REFERENCE_XDATA_BYTE(0x0b02)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B03 REFERENCE_XDATA_BYTE(0x0b03)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B04 REFERENCE_XDATA_BYTE(0x0b04)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B05 REFERENCE_XDATA_BYTE(0x0b05)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B06 REFERENCE_XDATA_BYTE(0x0b06)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B07 REFERENCE_XDATA_BYTE(0x0b07)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B08 REFERENCE_XDATA_BYTE(0x0b08)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B09 REFERENCE_XDATA_BYTE(0x0b09)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B0A REFERENCE_XDATA_BYTE(0x0b0a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B0B REFERENCE_XDATA_BYTE(0x0b0b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B0C REFERENCE_XDATA_BYTE(0x0b0c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B0D REFERENCE_XDATA_BYTE(0x0b0d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B0E REFERENCE_XDATA_BYTE(0x0b0e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B0F REFERENCE_XDATA_BYTE(0x0b0f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B10 REFERENCE_XDATA_BYTE(0x0b10)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B11 REFERENCE_XDATA_BYTE(0x0b11)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_LINK_WORK_FLAGS REFERENCE_XDATA_BYTE(0x0b12)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_LINK_WORK_KIND REFERENCE_XDATA_BYTE(0x0b13)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B14 REFERENCE_XDATA_BYTE(0x0b14)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B15 REFERENCE_XDATA_BYTE(0x0b15)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B16 REFERENCE_XDATA_BYTE(0x0b16)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B17 REFERENCE_XDATA_BYTE(0x0b17)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B18 REFERENCE_XDATA_BYTE(0x0b18)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B19 REFERENCE_XDATA_BYTE(0x0b19)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B1A REFERENCE_XDATA_BYTE(0x0b1a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B1B REFERENCE_XDATA_BYTE(0x0b1b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B1C REFERENCE_XDATA_BYTE(0x0b1c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B1D REFERENCE_XDATA_BYTE(0x0b1d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B1E REFERENCE_XDATA_BYTE(0x0b1e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B1F REFERENCE_XDATA_BYTE(0x0b1f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B20 REFERENCE_XDATA_BYTE(0x0b20)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B21 REFERENCE_XDATA_BYTE(0x0b21)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B22 REFERENCE_XDATA_BYTE(0x0b22)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B23 REFERENCE_XDATA_BYTE(0x0b23)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B24 REFERENCE_XDATA_BYTE(0x0b24)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B25 REFERENCE_XDATA_BYTE(0x0b25)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B26 REFERENCE_XDATA_BYTE(0x0b26)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_ENABLE_SEQUENCE_REQUESTED REFERENCE_XDATA_BYTE(0x0b27)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B28 REFERENCE_XDATA_BYTE(0x0b28)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B29 REFERENCE_XDATA_BYTE(0x0b29)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_RESUME_INHIBITED REFERENCE_XDATA_BYTE(0x0b2a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B2B REFERENCE_XDATA_BYTE(0x0b2b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B2C REFERENCE_XDATA_BYTE(0x0b2c)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONFIGURATION_ENABLE_OVERRIDE REFERENCE_XDATA_BYTE(0x0b2d)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONNECTION_SERVICE_STATE REFERENCE_XDATA_BYTE(0x0b2e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B2F REFERENCE_XDATA_BYTE(0x0b2f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B30 REFERENCE_XDATA_BYTE(0x0b30)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B31 REFERENCE_XDATA_BYTE(0x0b31)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B32 REFERENCE_XDATA_BYTE(0x0b32)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B33 REFERENCE_XDATA_BYTE(0x0b33)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B34 REFERENCE_XDATA_BYTE(0x0b34)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B35 REFERENCE_XDATA_BYTE(0x0b35)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONNECTION_POLICY_FLAGS REFERENCE_XDATA_BYTE(0x0b36)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B37 REFERENCE_XDATA_BYTE(0x0b37)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B38 REFERENCE_XDATA_BYTE(0x0b38)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B39 REFERENCE_XDATA_BYTE(0x0b39)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B3A REFERENCE_XDATA_BYTE(0x0b3a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B3B REFERENCE_XDATA_BYTE(0x0b3b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B3C REFERENCE_XDATA_BYTE(0x0b3c)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_PERIODIC_EVENT_PENDING REFERENCE_XDATA_BYTE(0x0b3d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B3E REFERENCE_XDATA_BYTE(0x0b3e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B3F REFERENCE_XDATA_BYTE(0x0b3f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B40 REFERENCE_XDATA_BYTE(0x0b40)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B41 REFERENCE_XDATA_BYTE(0x0b41)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B42 REFERENCE_XDATA_BYTE(0x0b42)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B43 REFERENCE_XDATA_BYTE(0x0b43)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B44 REFERENCE_XDATA_BYTE(0x0b44)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B45 REFERENCE_XDATA_BYTE(0x0b45)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B46 REFERENCE_XDATA_BYTE(0x0b46)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B47 REFERENCE_XDATA_BYTE(0x0b47)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B48 REFERENCE_XDATA_BYTE(0x0b48)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B4D REFERENCE_XDATA_BYTE(0x0b4d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B4E REFERENCE_XDATA_BYTE(0x0b4e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B57 REFERENCE_XDATA_BYTE(0x0b57)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B58 REFERENCE_XDATA_BYTE(0x0b58)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B59 REFERENCE_XDATA_BYTE(0x0b59)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B5A REFERENCE_XDATA_BYTE(0x0b5a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B5B REFERENCE_XDATA_BYTE(0x0b5b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B5C REFERENCE_XDATA_BYTE(0x0b5c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B5D REFERENCE_XDATA_BYTE(0x0b5d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B5E REFERENCE_XDATA_BYTE(0x0b5e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B5F REFERENCE_XDATA_BYTE(0x0b5f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B60 REFERENCE_XDATA_BYTE(0x0b60)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B61 REFERENCE_XDATA_BYTE(0x0b61)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_LINK_WORK_PENDING REFERENCE_XDATA_BYTE(0x0b62)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B63 REFERENCE_XDATA_BYTE(0x0b63)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B64 REFERENCE_XDATA_BYTE(0x0b64)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B65 REFERENCE_XDATA_BYTE(0x0b65)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B66 REFERENCE_XDATA_BYTE(0x0b66)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B67 REFERENCE_XDATA_BYTE(0x0b67)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B68 REFERENCE_XDATA_BYTE(0x0b68)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B69 REFERENCE_XDATA_BYTE(0x0b69)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B6A REFERENCE_XDATA_BYTE(0x0b6a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B6B REFERENCE_XDATA_BYTE(0x0b6b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B6C REFERENCE_XDATA_BYTE(0x0b6c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B6D REFERENCE_XDATA_BYTE(0x0b6d)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_SPI_DEFAULT_CHUNK_LIMIT REFERENCE_XDATA_BYTE(0x0b72)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B73 REFERENCE_XDATA_BYTE(0x0b73)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B74 REFERENCE_XDATA_BYTE(0x0b74)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B75 REFERENCE_XDATA_BYTE(0x0b75)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B76 REFERENCE_XDATA_BYTE(0x0b76)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B7F REFERENCE_XDATA_BYTE(0x0b7f)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_CONNECTION_POLL_HOLD REFERENCE_XDATA_BYTE(0x0b80)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B81 REFERENCE_XDATA_BYTE(0x0b81)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B82 REFERENCE_XDATA_BYTE(0x0b82)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B83 REFERENCE_XDATA_BYTE(0x0b83)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B84 REFERENCE_XDATA_BYTE(0x0b84)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B85 REFERENCE_XDATA_BYTE(0x0b85)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B86 REFERENCE_XDATA_BYTE(0x0b86)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B87 REFERENCE_XDATA_BYTE(0x0b87)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B88 REFERENCE_XDATA_BYTE(0x0b88)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B89 REFERENCE_XDATA_BYTE(0x0b89)
/* Eight-bit counter used by the GPIO recovery path. */
#define RAM_RECOVERY_TICKS REFERENCE_XDATA_BYTE(0x0b8a)
/* Flag tested by the recovery counter path. */
#define RAM_RECOVERY_CYCLE_ACTIVE REFERENCE_XDATA_BYTE(0x0b8b)
/* Pending request consumed before GPIO disable in the recovery path. */
#define RAM_RECOVERY_CYCLE_REQUESTED REFERENCE_XDATA_BYTE(0x0b8c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B8D REFERENCE_XDATA_BYTE(0x0b8d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B8E REFERENCE_XDATA_BYTE(0x0b8e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B8F REFERENCE_XDATA_BYTE(0x0b8f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B90 REFERENCE_XDATA_BYTE(0x0b90)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B91 REFERENCE_XDATA_BYTE(0x0b91)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define RAM_PERIODIC_TIMER_ENABLED REFERENCE_XDATA_BYTE(0x0b92)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B93 REFERENCE_XDATA_BYTE(0x0b93)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B94 REFERENCE_XDATA_BYTE(0x0b94)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_0B95 REFERENCE_XDATA_BYTE(0x0b95)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_23C0 REFERENCE_XDATA_BYTE(0x23c0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_2447 REFERENCE_XDATA_BYTE(0x2447)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_2457 REFERENCE_XDATA_BYTE(0x2457)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_5E3B REFERENCE_XDATA_BYTE(0x5e3b)
/* Transfer buffer byte; also holds the received SPI status byte. */
#define RAM_FLASH_RECEIVE_BUFFER REFERENCE_XDATA_BYTE(0x7000)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7002 REFERENCE_XDATA_BYTE(0x7002)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7003 REFERENCE_XDATA_BYTE(0x7003)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7004 REFERENCE_XDATA_BYTE(0x7004)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_702C REFERENCE_XDATA_BYTE(0x702c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_703C REFERENCE_XDATA_BYTE(0x703c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7059 REFERENCE_XDATA_BYTE(0x7059)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_705A REFERENCE_XDATA_BYTE(0x705a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_705C REFERENCE_XDATA_BYTE(0x705c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_705D REFERENCE_XDATA_BYTE(0x705d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_705E REFERENCE_XDATA_BYTE(0x705e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_705F REFERENCE_XDATA_BYTE(0x705f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7064 REFERENCE_XDATA_BYTE(0x7064)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7066 REFERENCE_XDATA_BYTE(0x7066)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_706C REFERENCE_XDATA_BYTE(0x706c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_706D REFERENCE_XDATA_BYTE(0x706d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_706E REFERENCE_XDATA_BYTE(0x706e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_706F REFERENCE_XDATA_BYTE(0x706f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7070 REFERENCE_XDATA_BYTE(0x7070)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7074 REFERENCE_XDATA_BYTE(0x7074)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7075 REFERENCE_XDATA_BYTE(0x7075)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7076 REFERENCE_XDATA_BYTE(0x7076)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7077 REFERENCE_XDATA_BYTE(0x7077)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7078 REFERENCE_XDATA_BYTE(0x7078)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_7079 REFERENCE_XDATA_BYTE(0x7079)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_707A REFERENCE_XDATA_BYTE(0x707a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_707B REFERENCE_XDATA_BYTE(0x707b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_707D REFERENCE_XDATA_BYTE(0x707d)
/* Configuration validation requires this byte to equal 0x5a. */
#define CONFIG_MARKER_BYTE REFERENCE_XDATA_BYTE(0x707e)
/* Configuration checksum byte compared with sum of 0x7004..0x707e. */
#define CONFIG_ADDITIVE_CHECKSUM REFERENCE_XDATA_BYTE(0x707f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8000 REFERENCE_XDATA_BYTE(0x8000)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8001 REFERENCE_XDATA_BYTE(0x8001)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8002 REFERENCE_XDATA_BYTE(0x8002)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8003 REFERENCE_XDATA_BYTE(0x8003)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8005 REFERENCE_XDATA_BYTE(0x8005)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8006 REFERENCE_XDATA_BYTE(0x8006)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8007 REFERENCE_XDATA_BYTE(0x8007)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8008 REFERENCE_XDATA_BYTE(0x8008)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8009 REFERENCE_XDATA_BYTE(0x8009)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_800A REFERENCE_XDATA_BYTE(0x800a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_800B REFERENCE_XDATA_BYTE(0x800b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_800D REFERENCE_XDATA_BYTE(0x800d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_800E REFERENCE_XDATA_BYTE(0x800e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_800F REFERENCE_XDATA_BYTE(0x800f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8014 REFERENCE_XDATA_BYTE(0x8014)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8015 REFERENCE_XDATA_BYTE(0x8015)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8016 REFERENCE_XDATA_BYTE(0x8016)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8017 REFERENCE_XDATA_BYTE(0x8017)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_801B REFERENCE_XDATA_BYTE(0x801b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8024 REFERENCE_XDATA_BYTE(0x8024)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8025 REFERENCE_XDATA_BYTE(0x8025)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8026 REFERENCE_XDATA_BYTE(0x8026)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8027 REFERENCE_XDATA_BYTE(0x8027)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_8037 REFERENCE_XDATA_BYTE(0x8037)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_CONTROLLER_MODE REFERENCE_XDATA_BYTE(0x9000)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9002 REFERENCE_XDATA_BYTE(0x9002)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9003 REFERENCE_XDATA_BYTE(0x9003)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9004 REFERENCE_XDATA_BYTE(0x9004)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9005 REFERENCE_XDATA_BYTE(0x9005)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9006 REFERENCE_XDATA_BYTE(0x9006)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9007 REFERENCE_XDATA_BYTE(0x9007)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9008 REFERENCE_XDATA_BYTE(0x9008)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_900B REFERENCE_XDATA_BYTE(0x900b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_900C REFERENCE_XDATA_BYTE(0x900c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_900D REFERENCE_XDATA_BYTE(0x900d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_900E REFERENCE_XDATA_BYTE(0x900e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_900F REFERENCE_XDATA_BYTE(0x900f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9010 REFERENCE_XDATA_BYTE(0x9010)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9018 REFERENCE_XDATA_BYTE(0x9018)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_901A REFERENCE_XDATA_BYTE(0x901a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_905A REFERENCE_XDATA_BYTE(0x905a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_905B REFERENCE_XDATA_BYTE(0x905b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_905C REFERENCE_XDATA_BYTE(0x905c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_905D REFERENCE_XDATA_BYTE(0x905d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_905E REFERENCE_XDATA_BYTE(0x905e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_905F REFERENCE_XDATA_BYTE(0x905f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9090 REFERENCE_XDATA_BYTE(0x9090)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_CONTROLLER_EVENTS REFERENCE_XDATA_BYTE(0x9091)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9092 REFERENCE_XDATA_BYTE(0x9092)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9093 REFERENCE_XDATA_BYTE(0x9093)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9094 REFERENCE_XDATA_BYTE(0x9094)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9096 REFERENCE_XDATA_BYTE(0x9096)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_909E REFERENCE_XDATA_BYTE(0x909e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_90A0 REFERENCE_XDATA_BYTE(0x90a0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_90A1 REFERENCE_XDATA_BYTE(0x90a1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_90E1 REFERENCE_XDATA_BYTE(0x90e1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_90E2 REFERENCE_XDATA_BYTE(0x90e2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_90E3 REFERENCE_XDATA_BYTE(0x90e3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9100 REFERENCE_XDATA_BYTE(0x9100)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_CONTROLLER_SECONDARY_STATUS REFERENCE_XDATA_BYTE(0x9101)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9105 REFERENCE_XDATA_BYTE(0x9105)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_910D REFERENCE_XDATA_BYTE(0x910d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_910E REFERENCE_XDATA_BYTE(0x910e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9118 REFERENCE_XDATA_BYTE(0x9118)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9119 REFERENCE_XDATA_BYTE(0x9119)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_911A REFERENCE_XDATA_BYTE(0x911a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_911B REFERENCE_XDATA_BYTE(0x911b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_911C REFERENCE_XDATA_BYTE(0x911c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_911D REFERENCE_XDATA_BYTE(0x911d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_911E REFERENCE_XDATA_BYTE(0x911e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_911F REFERENCE_XDATA_BYTE(0x911f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9120 REFERENCE_XDATA_BYTE(0x9120)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9121 REFERENCE_XDATA_BYTE(0x9121)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9122 REFERENCE_XDATA_BYTE(0x9122)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9123 REFERENCE_XDATA_BYTE(0x9123)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9124 REFERENCE_XDATA_BYTE(0x9124)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9125 REFERENCE_XDATA_BYTE(0x9125)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9126 REFERENCE_XDATA_BYTE(0x9126)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9127 REFERENCE_XDATA_BYTE(0x9127)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9128 REFERENCE_XDATA_BYTE(0x9128)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_LINK_EVENT REFERENCE_XDATA_BYTE(0x91c0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_91C1 REFERENCE_XDATA_BYTE(0x91c1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_91C3 REFERENCE_XDATA_BYTE(0x91c3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_91C4 REFERENCE_XDATA_BYTE(0x91c4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_91C5 REFERENCE_XDATA_BYTE(0x91c5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_91C6 REFERENCE_XDATA_BYTE(0x91c6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_91D0 REFERENCE_XDATA_BYTE(0x91d0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_91D1 REFERENCE_XDATA_BYTE(0x91d1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9200 REFERENCE_XDATA_BYTE(0x9200)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9201 REFERENCE_XDATA_BYTE(0x9201)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9202 REFERENCE_XDATA_BYTE(0x9202)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9206 REFERENCE_XDATA_BYTE(0x9206)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9207 REFERENCE_XDATA_BYTE(0x9207)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9208 REFERENCE_XDATA_BYTE(0x9208)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9209 REFERENCE_XDATA_BYTE(0x9209)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_920A REFERENCE_XDATA_BYTE(0x920a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_920B REFERENCE_XDATA_BYTE(0x920b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_920C REFERENCE_XDATA_BYTE(0x920c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_920F REFERENCE_XDATA_BYTE(0x920f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9220 REFERENCE_XDATA_BYTE(0x9220)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9241 REFERENCE_XDATA_BYTE(0x9241)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_924C REFERENCE_XDATA_BYTE(0x924c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92C0 REFERENCE_XDATA_BYTE(0x92c0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92C1 REFERENCE_XDATA_BYTE(0x92c1)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_LINK_CONTROL REFERENCE_XDATA_BYTE(0x92c2)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_LINK_RESUME REFERENCE_XDATA_BYTE(0x92c4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92C5 REFERENCE_XDATA_BYTE(0x92c5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92C6 REFERENCE_XDATA_BYTE(0x92c6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92C7 REFERENCE_XDATA_BYTE(0x92c7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92C8 REFERENCE_XDATA_BYTE(0x92c8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92CF REFERENCE_XDATA_BYTE(0x92cf)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92E0 REFERENCE_XDATA_BYTE(0x92e0)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_LINK_COMMAND REFERENCE_XDATA_BYTE(0x92e1)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_LINK_STATE REFERENCE_XDATA_BYTE(0x92f7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92F8 REFERENCE_XDATA_BYTE(0x92f8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_92FB REFERENCE_XDATA_BYTE(0x92fb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9300 REFERENCE_XDATA_BYTE(0x9300)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9301 REFERENCE_XDATA_BYTE(0x9301)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9302 REFERENCE_XDATA_BYTE(0x9302)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9303 REFERENCE_XDATA_BYTE(0x9303)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9304 REFERENCE_XDATA_BYTE(0x9304)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9305 REFERENCE_XDATA_BYTE(0x9305)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9310 REFERENCE_XDATA_BYTE(0x9310)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9316 REFERENCE_XDATA_BYTE(0x9316)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9317 REFERENCE_XDATA_BYTE(0x9317)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9318 REFERENCE_XDATA_BYTE(0x9318)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9319 REFERENCE_XDATA_BYTE(0x9319)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_931A REFERENCE_XDATA_BYTE(0x931a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_931B REFERENCE_XDATA_BYTE(0x931b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_931C REFERENCE_XDATA_BYTE(0x931c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9322 REFERENCE_XDATA_BYTE(0x9322)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9323 REFERENCE_XDATA_BYTE(0x9323)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E00 REFERENCE_XDATA_BYTE(0x9e00)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E01 REFERENCE_XDATA_BYTE(0x9e01)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E02 REFERENCE_XDATA_BYTE(0x9e02)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E03 REFERENCE_XDATA_BYTE(0x9e03)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E07 REFERENCE_XDATA_BYTE(0x9e07)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E16 REFERENCE_XDATA_BYTE(0x9e16)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E17 REFERENCE_XDATA_BYTE(0x9e17)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E1D REFERENCE_XDATA_BYTE(0x9e1d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_9E1E REFERENCE_XDATA_BYTE(0x9e1e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B210 REFERENCE_XDATA_BYTE(0xb210)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B213 REFERENCE_XDATA_BYTE(0xb213)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B216 REFERENCE_XDATA_BYTE(0xb216)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B217 REFERENCE_XDATA_BYTE(0xb217)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B218 REFERENCE_XDATA_BYTE(0xb218)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B219 REFERENCE_XDATA_BYTE(0xb219)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B21A REFERENCE_XDATA_BYTE(0xb21a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B21B REFERENCE_XDATA_BYTE(0xb21b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B220 REFERENCE_XDATA_BYTE(0xb220)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B221 REFERENCE_XDATA_BYTE(0xb221)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B222 REFERENCE_XDATA_BYTE(0xb222)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B223 REFERENCE_XDATA_BYTE(0xb223)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B22A REFERENCE_XDATA_BYTE(0xb22a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B22B REFERENCE_XDATA_BYTE(0xb22b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B22C REFERENCE_XDATA_BYTE(0xb22c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B236 REFERENCE_XDATA_BYTE(0xb236)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B242 REFERENCE_XDATA_BYTE(0xb242)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B246 REFERENCE_XDATA_BYTE(0xb246)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B250 REFERENCE_XDATA_BYTE(0xb250)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B251 REFERENCE_XDATA_BYTE(0xb251)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B254 REFERENCE_XDATA_BYTE(0xb254)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B260 REFERENCE_XDATA_BYTE(0xb260)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B264 REFERENCE_XDATA_BYTE(0xb264)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B265 REFERENCE_XDATA_BYTE(0xb265)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B266 REFERENCE_XDATA_BYTE(0xb266)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B267 REFERENCE_XDATA_BYTE(0xb267)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B26C REFERENCE_XDATA_BYTE(0xb26c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B26D REFERENCE_XDATA_BYTE(0xb26d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B26E REFERENCE_XDATA_BYTE(0xb26e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B26F REFERENCE_XDATA_BYTE(0xb26f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B275 REFERENCE_XDATA_BYTE(0xb275)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B276 REFERENCE_XDATA_BYTE(0xb276)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B278 REFERENCE_XDATA_BYTE(0xb278)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B279 REFERENCE_XDATA_BYTE(0xb279)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B27A REFERENCE_XDATA_BYTE(0xb27a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B27B REFERENCE_XDATA_BYTE(0xb27b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B281 REFERENCE_XDATA_BYTE(0xb281)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B284 REFERENCE_XDATA_BYTE(0xb284)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B294 REFERENCE_XDATA_BYTE(0xb294)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B296 REFERENCE_XDATA_BYTE(0xb296)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B298 REFERENCE_XDATA_BYTE(0xb298)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B2D5 REFERENCE_XDATA_BYTE(0xb2d5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B401 REFERENCE_XDATA_BYTE(0xb401)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B402 REFERENCE_XDATA_BYTE(0xb402)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B403 REFERENCE_XDATA_BYTE(0xb403)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B404 REFERENCE_XDATA_BYTE(0xb404)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B410 REFERENCE_XDATA_BYTE(0xb410)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B411 REFERENCE_XDATA_BYTE(0xb411)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B412 REFERENCE_XDATA_BYTE(0xb412)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B413 REFERENCE_XDATA_BYTE(0xb413)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B418 REFERENCE_XDATA_BYTE(0xb418)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B419 REFERENCE_XDATA_BYTE(0xb419)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B41A REFERENCE_XDATA_BYTE(0xb41a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B41B REFERENCE_XDATA_BYTE(0xb41b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B422 REFERENCE_XDATA_BYTE(0xb422)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B423 REFERENCE_XDATA_BYTE(0xb423)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B428 REFERENCE_XDATA_BYTE(0xb428)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B429 REFERENCE_XDATA_BYTE(0xb429)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B430 REFERENCE_XDATA_BYTE(0xb430)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B431 REFERENCE_XDATA_BYTE(0xb431)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B432 REFERENCE_XDATA_BYTE(0xb432)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B434 REFERENCE_XDATA_BYTE(0xb434)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B436 REFERENCE_XDATA_BYTE(0xb436)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B455 REFERENCE_XDATA_BYTE(0xb455)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_CONNECTION_EVENT REFERENCE_XDATA_BYTE(0xb480)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B481 REFERENCE_XDATA_BYTE(0xb481)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B482 REFERENCE_XDATA_BYTE(0xb482)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B80C REFERENCE_XDATA_BYTE(0xb80c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B80D REFERENCE_XDATA_BYTE(0xb80d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B80E REFERENCE_XDATA_BYTE(0xb80e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_B80F REFERENCE_XDATA_BYTE(0xb80f)
/* UART transmit data; the string and hexadecimal writers store bytes here. */
#define REG_UART_TX_DATA REFERENCE_XDATA_BYTE(0xc001)
/* UART initializer sets bit 1; other FIFO control meanings remain unresolved. */
#define REG_UART_FIFO_CONTROL REFERENCE_XDATA_BYTE(0xc004)
/* Transmit-idle helper waits for the low five bits to equal 0x10. */
#define REG_UART_FIFO_FREE REFERENCE_XDATA_BYTE(0xc006)
/* UART initializer clears bit 3; other line control meanings remain unresolved. */
#define REG_UART_LINE_CONTROL REFERENCE_XDATA_BYTE(0xc007)
/* Transmit-idle helper waits for the low three bits to become zero. */
#define REG_UART_TRANSMIT_STATUS REFERENCE_XDATA_BYTE(0xc00e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C202 REFERENCE_XDATA_BYTE(0xc202)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C208 REFERENCE_XDATA_BYTE(0xc208)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C20B REFERENCE_XDATA_BYTE(0xc20b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C20C REFERENCE_XDATA_BYTE(0xc20c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C20E REFERENCE_XDATA_BYTE(0xc20e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C20F REFERENCE_XDATA_BYTE(0xc20f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C210 REFERENCE_XDATA_BYTE(0xc210)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C211 REFERENCE_XDATA_BYTE(0xc211)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C212 REFERENCE_XDATA_BYTE(0xc212)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C214 REFERENCE_XDATA_BYTE(0xc214)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C215 REFERENCE_XDATA_BYTE(0xc215)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C216 REFERENCE_XDATA_BYTE(0xc216)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C217 REFERENCE_XDATA_BYTE(0xc217)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C21B REFERENCE_XDATA_BYTE(0xc21b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C21D REFERENCE_XDATA_BYTE(0xc21d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C22F REFERENCE_XDATA_BYTE(0xc22f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C233 REFERENCE_XDATA_BYTE(0xc233)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C282 REFERENCE_XDATA_BYTE(0xc282)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C283 REFERENCE_XDATA_BYTE(0xc283)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C284 REFERENCE_XDATA_BYTE(0xc284)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C287 REFERENCE_XDATA_BYTE(0xc287)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C289 REFERENCE_XDATA_BYTE(0xc289)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C28B REFERENCE_XDATA_BYTE(0xc28b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C28C REFERENCE_XDATA_BYTE(0xc28c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C290 REFERENCE_XDATA_BYTE(0xc290)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C292 REFERENCE_XDATA_BYTE(0xc292)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C293 REFERENCE_XDATA_BYTE(0xc293)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C294 REFERENCE_XDATA_BYTE(0xc294)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C295 REFERENCE_XDATA_BYTE(0xc295)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C296 REFERENCE_XDATA_BYTE(0xc296)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C297 REFERENCE_XDATA_BYTE(0xc297)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C29A REFERENCE_XDATA_BYTE(0xc29a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C29B REFERENCE_XDATA_BYTE(0xc29b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2A0 REFERENCE_XDATA_BYTE(0xc2a0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2A1 REFERENCE_XDATA_BYTE(0xc2a1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2A4 REFERENCE_XDATA_BYTE(0xc2a4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2A7 REFERENCE_XDATA_BYTE(0xc2a7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2A8 REFERENCE_XDATA_BYTE(0xc2a8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2AB REFERENCE_XDATA_BYTE(0xc2ab)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2BC REFERENCE_XDATA_BYTE(0xc2bc)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2C3 REFERENCE_XDATA_BYTE(0xc2c3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2C4 REFERENCE_XDATA_BYTE(0xc2c4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2C9 REFERENCE_XDATA_BYTE(0xc2c9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2CB REFERENCE_XDATA_BYTE(0xc2cb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2CE REFERENCE_XDATA_BYTE(0xc2ce)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2D0 REFERENCE_XDATA_BYTE(0xc2d0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2D2 REFERENCE_XDATA_BYTE(0xc2d2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2D9 REFERENCE_XDATA_BYTE(0xc2d9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2DA REFERENCE_XDATA_BYTE(0xc2da)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2DB REFERENCE_XDATA_BYTE(0xc2db)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2DC REFERENCE_XDATA_BYTE(0xc2dc)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2DD REFERENCE_XDATA_BYTE(0xc2dd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C2EC REFERENCE_XDATA_BYTE(0xc2ec)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C302 REFERENCE_XDATA_BYTE(0xc302)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C303 REFERENCE_XDATA_BYTE(0xc303)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C304 REFERENCE_XDATA_BYTE(0xc304)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C307 REFERENCE_XDATA_BYTE(0xc307)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C309 REFERENCE_XDATA_BYTE(0xc309)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C30B REFERENCE_XDATA_BYTE(0xc30b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C30C REFERENCE_XDATA_BYTE(0xc30c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C310 REFERENCE_XDATA_BYTE(0xc310)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C312 REFERENCE_XDATA_BYTE(0xc312)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C313 REFERENCE_XDATA_BYTE(0xc313)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C314 REFERENCE_XDATA_BYTE(0xc314)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C315 REFERENCE_XDATA_BYTE(0xc315)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C317 REFERENCE_XDATA_BYTE(0xc317)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C31A REFERENCE_XDATA_BYTE(0xc31a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C31B REFERENCE_XDATA_BYTE(0xc31b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C320 REFERENCE_XDATA_BYTE(0xc320)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C321 REFERENCE_XDATA_BYTE(0xc321)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C324 REFERENCE_XDATA_BYTE(0xc324)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C328 REFERENCE_XDATA_BYTE(0xc328)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C32B REFERENCE_XDATA_BYTE(0xc32b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C33C REFERENCE_XDATA_BYTE(0xc33c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C343 REFERENCE_XDATA_BYTE(0xc343)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C344 REFERENCE_XDATA_BYTE(0xc344)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C349 REFERENCE_XDATA_BYTE(0xc349)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C34B REFERENCE_XDATA_BYTE(0xc34b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C34E REFERENCE_XDATA_BYTE(0xc34e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C350 REFERENCE_XDATA_BYTE(0xc350)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C352 REFERENCE_XDATA_BYTE(0xc352)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C359 REFERENCE_XDATA_BYTE(0xc359)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C35A REFERENCE_XDATA_BYTE(0xc35a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C35B REFERENCE_XDATA_BYTE(0xc35b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C35C REFERENCE_XDATA_BYTE(0xc35c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C35D REFERENCE_XDATA_BYTE(0xc35d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C36C REFERENCE_XDATA_BYTE(0xc36c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C401 REFERENCE_XDATA_BYTE(0xc401)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C404 REFERENCE_XDATA_BYTE(0xc404)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C405 REFERENCE_XDATA_BYTE(0xc405)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C412 REFERENCE_XDATA_BYTE(0xc412)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C413 REFERENCE_XDATA_BYTE(0xc413)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C414 REFERENCE_XDATA_BYTE(0xc414)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C415 REFERENCE_XDATA_BYTE(0xc415)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C420 REFERENCE_XDATA_BYTE(0xc420)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C421 REFERENCE_XDATA_BYTE(0xc421)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C422 REFERENCE_XDATA_BYTE(0xc422)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C423 REFERENCE_XDATA_BYTE(0xc423)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C424 REFERENCE_XDATA_BYTE(0xc424)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C425 REFERENCE_XDATA_BYTE(0xc425)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C426 REFERENCE_XDATA_BYTE(0xc426)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C427 REFERENCE_XDATA_BYTE(0xc427)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C428 REFERENCE_XDATA_BYTE(0xc428)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C429 REFERENCE_XDATA_BYTE(0xc429)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C42A REFERENCE_XDATA_BYTE(0xc42a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C42C REFERENCE_XDATA_BYTE(0xc42c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C42D REFERENCE_XDATA_BYTE(0xc42d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C450 REFERENCE_XDATA_BYTE(0xc450)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C451 REFERENCE_XDATA_BYTE(0xc451)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C462 REFERENCE_XDATA_BYTE(0xc462)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C470 REFERENCE_XDATA_BYTE(0xc470)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C471 REFERENCE_XDATA_BYTE(0xc471)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C472 REFERENCE_XDATA_BYTE(0xc472)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C473 REFERENCE_XDATA_BYTE(0xc473)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C47A REFERENCE_XDATA_BYTE(0xc47a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C47B REFERENCE_XDATA_BYTE(0xc47b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C488 REFERENCE_XDATA_BYTE(0xc488)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4C8 REFERENCE_XDATA_BYTE(0xc4c8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4C9 REFERENCE_XDATA_BYTE(0xc4c9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4E8 REFERENCE_XDATA_BYTE(0xc4e8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4E9 REFERENCE_XDATA_BYTE(0xc4e9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4EA REFERENCE_XDATA_BYTE(0xc4ea)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4EB REFERENCE_XDATA_BYTE(0xc4eb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4EC REFERENCE_XDATA_BYTE(0xc4ec)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4ED REFERENCE_XDATA_BYTE(0xc4ed)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4EE REFERENCE_XDATA_BYTE(0xc4ee)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C4EF REFERENCE_XDATA_BYTE(0xc4ef)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C508 REFERENCE_XDATA_BYTE(0xc508)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C509 REFERENCE_XDATA_BYTE(0xc509)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C512 REFERENCE_XDATA_BYTE(0xc512)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C516 REFERENCE_XDATA_BYTE(0xc516)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C51A REFERENCE_XDATA_BYTE(0xc51a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C51E REFERENCE_XDATA_BYTE(0xc51e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C520 REFERENCE_XDATA_BYTE(0xc520)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C610 REFERENCE_XDATA_BYTE(0xc610)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C620 REFERENCE_XDATA_BYTE(0xc620)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C623 REFERENCE_XDATA_BYTE(0xc623)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_GPIO_MODE0 REFERENCE_XDATA_BYTE(0xc62d)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_GPIO_MODE1 REFERENCE_XDATA_BYTE(0xc632)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C636 REFERENCE_XDATA_BYTE(0xc636)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C655 REFERENCE_XDATA_BYTE(0xc655)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_GPIO_OUTPUT0 REFERENCE_XDATA_BYTE(0xc656)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_GPIO_OUTPUT1 REFERENCE_XDATA_BYTE(0xc657)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C659 REFERENCE_XDATA_BYTE(0xc659)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C65A REFERENCE_XDATA_BYTE(0xc65a)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_GPIO_CONTROL0 REFERENCE_XDATA_BYTE(0xc65b)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_GPIO_CONTROL1 REFERENCE_XDATA_BYTE(0xc65c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C698 REFERENCE_XDATA_BYTE(0xc698)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C6A8 REFERENCE_XDATA_BYTE(0xc6a8)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_BOARD_READY REFERENCE_XDATA_BYTE(0xc6b3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C6BD REFERENCE_XDATA_BYTE(0xc6bd)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C6DB REFERENCE_XDATA_BYTE(0xc6db)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C800 REFERENCE_XDATA_BYTE(0xc800)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_BUS_FEATURE_CONTROL REFERENCE_XDATA_BYTE(0xc801)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C802 REFERENCE_XDATA_BYTE(0xc802)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C805 REFERENCE_XDATA_BYTE(0xc805)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C806 REFERENCE_XDATA_BYTE(0xc806)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C807 REFERENCE_XDATA_BYTE(0xc807)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C809 REFERENCE_XDATA_BYTE(0xc809)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C80A REFERENCE_XDATA_BYTE(0xc80a)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_SPI_RECEIVE_MODE REFERENCE_XDATA_BYTE(0xc89f)
/* Controller flash-address bits 0..7. */
#define REG_SPI_ADDRESS_LOW REFERENCE_XDATA_BYTE(0xc8a1)
/* Controller flash-address bits 8..15. */
#define REG_SPI_ADDRESS_MID REFERENCE_XDATA_BYTE(0xc8a2)
/* Controller transfer count, high byte. */
#define REG_SPI_COUNT_HIGH REFERENCE_XDATA_BYTE(0xc8a3)
/* Controller transfer count, low byte. */
#define REG_SPI_COUNT_LOW REFERENCE_XDATA_BYTE(0xc8a4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8A6 REFERENCE_XDATA_BYTE(0xc8a6)
/* Write 1 to start; the driver waits for bit 0 to clear. */
#define REG_SPI_START_STATUS REFERENCE_XDATA_BYTE(0xc8a9)
/* Controller SPI command byte. */
#define REG_SPI_OPCODE REFERENCE_XDATA_BYTE(0xc8aa)
/* Controller flash-address bits 16..23. */
#define REG_SPI_ADDRESS_HIGH REFERENCE_XDATA_BYTE(0xc8ab)
/* Low two bits select command addressing mode in the reviewed driver. */
#define REG_SPI_ADDRESS_MODE REFERENCE_XDATA_BYTE(0xc8ac)
/* Controller transfer options; individual bit meanings remain incomplete. */
#define REG_SPI_TRANSFER_FLAGS REFERENCE_XDATA_BYTE(0xc8ad)
/* Controller transfer-buffer offset, high byte. */
#define REG_SPI_BUFFER_OFFSET_HIGH REFERENCE_XDATA_BYTE(0xc8ae)
/* Controller transfer-buffer offset, low byte. */
#define REG_SPI_BUFFER_OFFSET_LOW REFERENCE_XDATA_BYTE(0xc8af)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B0 REFERENCE_XDATA_BYTE(0xc8b0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B1 REFERENCE_XDATA_BYTE(0xc8b1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B2 REFERENCE_XDATA_BYTE(0xc8b2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B3 REFERENCE_XDATA_BYTE(0xc8b3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B4 REFERENCE_XDATA_BYTE(0xc8b4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B5 REFERENCE_XDATA_BYTE(0xc8b5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B6 REFERENCE_XDATA_BYTE(0xc8b6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B7 REFERENCE_XDATA_BYTE(0xc8b7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8B8 REFERENCE_XDATA_BYTE(0xc8b8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8D4 REFERENCE_XDATA_BYTE(0xc8d4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8D5 REFERENCE_XDATA_BYTE(0xc8d5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8D6 REFERENCE_XDATA_BYTE(0xc8d6)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8D7 REFERENCE_XDATA_BYTE(0xc8d7)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8D8 REFERENCE_XDATA_BYTE(0xc8d8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8D9 REFERENCE_XDATA_BYTE(0xc8d9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_C8FF REFERENCE_XDATA_BYTE(0xc8ff)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA00 REFERENCE_XDATA_BYTE(0xca00)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA06 REFERENCE_XDATA_BYTE(0xca06)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA0A REFERENCE_XDATA_BYTE(0xca0a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA0D REFERENCE_XDATA_BYTE(0xca0d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA0E REFERENCE_XDATA_BYTE(0xca0e)
/* UART initializer sets bit 0; this register's physical function remains unresolved. */
#define REG_UART_SETUP_CA2E REFERENCE_XDATA_BYTE(0xca2e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA60 REFERENCE_XDATA_BYTE(0xca60)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA69 REFERENCE_XDATA_BYTE(0xca69)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA6A REFERENCE_XDATA_BYTE(0xca6a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA6B REFERENCE_XDATA_BYTE(0xca6b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA6C REFERENCE_XDATA_BYTE(0xca6c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA70 REFERENCE_XDATA_BYTE(0xca70)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CA81 REFERENCE_XDATA_BYTE(0xca81)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CAC4 REFERENCE_XDATA_BYTE(0xcac4)
/* Reviewed timer helper updates the low three selector bits. */
#define REG_FLASH_TIMER_MODE REFERENCE_XDATA_BYTE(0xcc10)
/* Reviewed timer helper uses command values 4, 2, 1; bit 1 signals expiry. */
#define REG_FLASH_TIMER_CONTROL REFERENCE_XDATA_BYTE(0xcc11)
/* Timer reload, high byte; physical timer units remain unknown. */
#define REG_FLASH_TIMER_RELOAD_HIGH REFERENCE_XDATA_BYTE(0xcc12)
/* Timer reload, low byte. */
#define REG_FLASH_TIMER_RELOAD_LOW REFERENCE_XDATA_BYTE(0xcc13)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC16 REFERENCE_XDATA_BYTE(0xcc16)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_PERIODIC_TIMER_CONTROL REFERENCE_XDATA_BYTE(0xcc17)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC18 REFERENCE_XDATA_BYTE(0xcc18)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC19 REFERENCE_XDATA_BYTE(0xcc19)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC1C REFERENCE_XDATA_BYTE(0xcc1c)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_RECOVERY_TIMER_CONTROL REFERENCE_XDATA_BYTE(0xcc1d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC1E REFERENCE_XDATA_BYTE(0xcc1e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC1F REFERENCE_XDATA_BYTE(0xcc1f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC22 REFERENCE_XDATA_BYTE(0xcc22)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC23 REFERENCE_XDATA_BYTE(0xcc23)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC24 REFERENCE_XDATA_BYTE(0xcc24)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC25 REFERENCE_XDATA_BYTE(0xcc25)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC2A REFERENCE_XDATA_BYTE(0xcc2a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC2C REFERENCE_XDATA_BYTE(0xcc2c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC2D REFERENCE_XDATA_BYTE(0xcc2d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC30 REFERENCE_XDATA_BYTE(0xcc30)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC31 REFERENCE_XDATA_BYTE(0xcc31)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_SYSTEM_ENABLE REFERENCE_XDATA_BYTE(0xcc32)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_BOARD_TIMER_CONTROL REFERENCE_XDATA_BYTE(0xcc33)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_BOARD_STATUS REFERENCE_XDATA_BYTE(0xcc34)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC35 REFERENCE_XDATA_BYTE(0xcc35)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC36 REFERENCE_XDATA_BYTE(0xcc36)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC37 REFERENCE_XDATA_BYTE(0xcc37)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC38 REFERENCE_XDATA_BYTE(0xcc38)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC3A REFERENCE_XDATA_BYTE(0xcc3a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC3B REFERENCE_XDATA_BYTE(0xcc3b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC3D REFERENCE_XDATA_BYTE(0xcc3d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC3E REFERENCE_XDATA_BYTE(0xcc3e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC3F REFERENCE_XDATA_BYTE(0xcc3f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC43 REFERENCE_XDATA_BYTE(0xcc43)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC5C REFERENCE_XDATA_BYTE(0xcc5c)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_ENABLE_TIMER_CONTROL REFERENCE_XDATA_BYTE(0xcc5d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC5E REFERENCE_XDATA_BYTE(0xcc5e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC5F REFERENCE_XDATA_BYTE(0xcc5f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC80 REFERENCE_XDATA_BYTE(0xcc80)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC81 REFERENCE_XDATA_BYTE(0xcc81)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC82 REFERENCE_XDATA_BYTE(0xcc82)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC83 REFERENCE_XDATA_BYTE(0xcc83)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC88 REFERENCE_XDATA_BYTE(0xcc88)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC89 REFERENCE_XDATA_BYTE(0xcc89)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC8A REFERENCE_XDATA_BYTE(0xcc8a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC90 REFERENCE_XDATA_BYTE(0xcc90)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC91 REFERENCE_XDATA_BYTE(0xcc91)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC92 REFERENCE_XDATA_BYTE(0xcc92)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC93 REFERENCE_XDATA_BYTE(0xcc93)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC98 REFERENCE_XDATA_BYTE(0xcc98)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC99 REFERENCE_XDATA_BYTE(0xcc99)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC9A REFERENCE_XDATA_BYTE(0xcc9a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CC9B REFERENCE_XDATA_BYTE(0xcc9b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCB0 REFERENCE_XDATA_BYTE(0xccb0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCB2 REFERENCE_XDATA_BYTE(0xccb2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCB3 REFERENCE_XDATA_BYTE(0xccb3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCD8 REFERENCE_XDATA_BYTE(0xccd8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCD9 REFERENCE_XDATA_BYTE(0xccd9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCDA REFERENCE_XDATA_BYTE(0xccda)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCDB REFERENCE_XDATA_BYTE(0xccdb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCE0 REFERENCE_XDATA_BYTE(0xcce0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCE1 REFERENCE_XDATA_BYTE(0xcce1)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCE2 REFERENCE_XDATA_BYTE(0xcce2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCE3 REFERENCE_XDATA_BYTE(0xcce3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCE4 REFERENCE_XDATA_BYTE(0xcce4)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCE5 REFERENCE_XDATA_BYTE(0xcce5)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCF8 REFERENCE_XDATA_BYTE(0xccf8)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCF9 REFERENCE_XDATA_BYTE(0xccf9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCFA REFERENCE_XDATA_BYTE(0xccfa)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CCFB REFERENCE_XDATA_BYTE(0xccfb)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CD30 REFERENCE_XDATA_BYTE(0xcd30)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CD31 REFERENCE_XDATA_BYTE(0xcd31)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CD32 REFERENCE_XDATA_BYTE(0xcd32)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CD33 REFERENCE_XDATA_BYTE(0xcd33)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CD4E REFERENCE_XDATA_BYTE(0xcd4e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE00 REFERENCE_XDATA_BYTE(0xce00)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE01 REFERENCE_XDATA_BYTE(0xce01)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE36 REFERENCE_XDATA_BYTE(0xce36)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE3A REFERENCE_XDATA_BYTE(0xce3a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE40 REFERENCE_XDATA_BYTE(0xce40)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE41 REFERENCE_XDATA_BYTE(0xce41)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE42 REFERENCE_XDATA_BYTE(0xce42)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE43 REFERENCE_XDATA_BYTE(0xce43)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE44 REFERENCE_XDATA_BYTE(0xce44)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE45 REFERENCE_XDATA_BYTE(0xce45)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE46 REFERENCE_XDATA_BYTE(0xce46)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE51 REFERENCE_XDATA_BYTE(0xce51)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE55 REFERENCE_XDATA_BYTE(0xce55)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE5C REFERENCE_XDATA_BYTE(0xce5c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE5D REFERENCE_XDATA_BYTE(0xce5d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE5F REFERENCE_XDATA_BYTE(0xce5f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE60 REFERENCE_XDATA_BYTE(0xce60)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE65 REFERENCE_XDATA_BYTE(0xce65)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE66 REFERENCE_XDATA_BYTE(0xce66)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE67 REFERENCE_XDATA_BYTE(0xce67)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE6C REFERENCE_XDATA_BYTE(0xce6c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE6E REFERENCE_XDATA_BYTE(0xce6e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE6F REFERENCE_XDATA_BYTE(0xce6f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE70 REFERENCE_XDATA_BYTE(0xce70)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE71 REFERENCE_XDATA_BYTE(0xce71)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE72 REFERENCE_XDATA_BYTE(0xce72)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE73 REFERENCE_XDATA_BYTE(0xce73)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE74 REFERENCE_XDATA_BYTE(0xce74)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE75 REFERENCE_XDATA_BYTE(0xce75)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE7A REFERENCE_XDATA_BYTE(0xce7a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE80 REFERENCE_XDATA_BYTE(0xce80)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE81 REFERENCE_XDATA_BYTE(0xce81)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE82 REFERENCE_XDATA_BYTE(0xce82)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE83 REFERENCE_XDATA_BYTE(0xce83)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE86 REFERENCE_XDATA_BYTE(0xce86)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE88 REFERENCE_XDATA_BYTE(0xce88)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE89 REFERENCE_XDATA_BYTE(0xce89)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE8A REFERENCE_XDATA_BYTE(0xce8a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE95 REFERENCE_XDATA_BYTE(0xce95)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE96 REFERENCE_XDATA_BYTE(0xce96)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CE97 REFERENCE_XDATA_BYTE(0xce97)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEB0 REFERENCE_XDATA_BYTE(0xceb0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEB2 REFERENCE_XDATA_BYTE(0xceb2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEB3 REFERENCE_XDATA_BYTE(0xceb3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEEF REFERENCE_XDATA_BYTE(0xceef)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEF0 REFERENCE_XDATA_BYTE(0xcef0)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEF2 REFERENCE_XDATA_BYTE(0xcef2)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEF3 REFERENCE_XDATA_BYTE(0xcef3)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_CEF9 REFERENCE_XDATA_BYTE(0xcef9)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D800 REFERENCE_XDATA_BYTE(0xd800)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D802 REFERENCE_XDATA_BYTE(0xd802)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D803 REFERENCE_XDATA_BYTE(0xd803)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D804 REFERENCE_XDATA_BYTE(0xd804)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D805 REFERENCE_XDATA_BYTE(0xd805)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D806 REFERENCE_XDATA_BYTE(0xd806)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D807 REFERENCE_XDATA_BYTE(0xd807)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D808 REFERENCE_XDATA_BYTE(0xd808)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D809 REFERENCE_XDATA_BYTE(0xd809)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D80A REFERENCE_XDATA_BYTE(0xd80a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D80B REFERENCE_XDATA_BYTE(0xd80b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D80C REFERENCE_XDATA_BYTE(0xd80c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_D80F REFERENCE_XDATA_BYTE(0xd80f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_DE30 REFERENCE_XDATA_BYTE(0xde30)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_DE36 REFERENCE_XDATA_BYTE(0xde36)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E302 REFERENCE_XDATA_BYTE(0xe302)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E313 REFERENCE_XDATA_BYTE(0xe313)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E314 REFERENCE_XDATA_BYTE(0xe314)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E318 REFERENCE_XDATA_BYTE(0xe318)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E324 REFERENCE_XDATA_BYTE(0xe324)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E400 REFERENCE_XDATA_BYTE(0xe400)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E401 REFERENCE_XDATA_BYTE(0xe401)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E402 REFERENCE_XDATA_BYTE(0xe402)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E403 REFERENCE_XDATA_BYTE(0xe403)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E404 REFERENCE_XDATA_BYTE(0xe404)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E405 REFERENCE_XDATA_BYTE(0xe405)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E406 REFERENCE_XDATA_BYTE(0xe406)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E407 REFERENCE_XDATA_BYTE(0xe407)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E408 REFERENCE_XDATA_BYTE(0xe408)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E409 REFERENCE_XDATA_BYTE(0xe409)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E40A REFERENCE_XDATA_BYTE(0xe40a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E40B REFERENCE_XDATA_BYTE(0xe40b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E40D REFERENCE_XDATA_BYTE(0xe40d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E40E REFERENCE_XDATA_BYTE(0xe40e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E40F REFERENCE_XDATA_BYTE(0xe40f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E410 REFERENCE_XDATA_BYTE(0xe410)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E411 REFERENCE_XDATA_BYTE(0xe411)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E412 REFERENCE_XDATA_BYTE(0xe412)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E413 REFERENCE_XDATA_BYTE(0xe413)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E41C REFERENCE_XDATA_BYTE(0xe41c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E420 REFERENCE_XDATA_BYTE(0xe420)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E421 REFERENCE_XDATA_BYTE(0xe421)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E422 REFERENCE_XDATA_BYTE(0xe422)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E423 REFERENCE_XDATA_BYTE(0xe423)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E424 REFERENCE_XDATA_BYTE(0xe424)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E425 REFERENCE_XDATA_BYTE(0xe425)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E426 REFERENCE_XDATA_BYTE(0xe426)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E427 REFERENCE_XDATA_BYTE(0xe427)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E428 REFERENCE_XDATA_BYTE(0xe428)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E429 REFERENCE_XDATA_BYTE(0xe429)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E42A REFERENCE_XDATA_BYTE(0xe42a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E430 REFERENCE_XDATA_BYTE(0xe430)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E431 REFERENCE_XDATA_BYTE(0xe431)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E432 REFERENCE_XDATA_BYTE(0xe432)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E433 REFERENCE_XDATA_BYTE(0xe433)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E434 REFERENCE_XDATA_BYTE(0xe434)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E435 REFERENCE_XDATA_BYTE(0xe435)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E661 REFERENCE_XDATA_BYTE(0xe661)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E66A REFERENCE_XDATA_BYTE(0xe66a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E710 REFERENCE_XDATA_BYTE(0xe710)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E712 REFERENCE_XDATA_BYTE(0xe712)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E716 REFERENCE_XDATA_BYTE(0xe716)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E717 REFERENCE_XDATA_BYTE(0xe717)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E741 REFERENCE_XDATA_BYTE(0xe741)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E742 REFERENCE_XDATA_BYTE(0xe742)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E74B REFERENCE_XDATA_BYTE(0xe74b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E750 REFERENCE_XDATA_BYTE(0xe750)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E751 REFERENCE_XDATA_BYTE(0xe751)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E760 REFERENCE_XDATA_BYTE(0xe760)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E761 REFERENCE_XDATA_BYTE(0xe761)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E762 REFERENCE_XDATA_BYTE(0xe762)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E763 REFERENCE_XDATA_BYTE(0xe763)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E764 REFERENCE_XDATA_BYTE(0xe764)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E765 REFERENCE_XDATA_BYTE(0xe765)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E77C REFERENCE_XDATA_BYTE(0xe77c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E780 REFERENCE_XDATA_BYTE(0xe780)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_BOOT_STATUS REFERENCE_XDATA_BYTE(0xe795)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E7E3 REFERENCE_XDATA_BYTE(0xe7e3)
/* Observed role named in the reviewed platform.h; physical register documentation remains incomplete. */
#define REG_STARTUP_OUTPUT_MASK REFERENCE_XDATA_BYTE(0xe7fa)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_E7FC REFERENCE_XDATA_BYTE(0xe7fc)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EA80 REFERENCE_XDATA_BYTE(0xea80)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EA81 REFERENCE_XDATA_BYTE(0xea81)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EA82 REFERENCE_XDATA_BYTE(0xea82)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EA88 REFERENCE_XDATA_BYTE(0xea88)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EA89 REFERENCE_XDATA_BYTE(0xea89)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EA90 REFERENCE_XDATA_BYTE(0xea90)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EC00 REFERENCE_XDATA_BYTE(0xec00)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EC04 REFERENCE_XDATA_BYTE(0xec04)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EC05 REFERENCE_XDATA_BYTE(0xec05)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_EC06 REFERENCE_XDATA_BYTE(0xec06)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F008 REFERENCE_XDATA_BYTE(0xf008)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F009 REFERENCE_XDATA_BYTE(0xf009)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F00A REFERENCE_XDATA_BYTE(0xf00a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F00B REFERENCE_XDATA_BYTE(0xf00b)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F00C REFERENCE_XDATA_BYTE(0xf00c)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F00D REFERENCE_XDATA_BYTE(0xf00d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F00E REFERENCE_XDATA_BYTE(0xf00e)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F00F REFERENCE_XDATA_BYTE(0xf00f)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F01A REFERENCE_XDATA_BYTE(0xf01a)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F04D REFERENCE_XDATA_BYTE(0xf04d)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F204 REFERENCE_XDATA_BYTE(0xf204)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F208 REFERENCE_XDATA_BYTE(0xf208)
/* Unresolved byte; physical semantics are not established. */
#define XDATA_F20D REFERENCE_XDATA_BYTE(0xf20d)

#endif
