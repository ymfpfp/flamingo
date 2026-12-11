/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION common_0b04 | CPU 0x0b04 | body 0x00b04 | file 0x00b08
 */

undefined1 common_0b04(undefined1 param_1,undefined1 param_2,byte param_3)

{
  char cVar1;
  byte bVar2;
  
  DPX = param_3;
  cVar1 = DPX;
  DPX = cVar1 + -1;
  bVar2 = DPX;
  DPX = bVar2 & 0x7f;
  if (param_3 < 0x80) {
    DPX = 0;
    return *(undefined1 *)CONCAT11(param_2,param_1);
  }
  DPX = 0;
  return *(undefined1 *)CONCAT11(param_2,param_1);
}



/* FUNCTION common_0b1f | CPU 0x0b1f | body 0x00b1f | file 0x00b23
 */

void common_0b1f(undefined1 param_1,undefined1 param_2,undefined1 param_3,byte param_4)

{
  char cVar1;
  byte bVar2;
  
  DPX = param_4;
  cVar1 = DPX;
  DPX = cVar1 + -1;
  bVar2 = DPX;
  DPX = bVar2 & 0x7f;
  if (param_4 < 0x80) {
    *(undefined1 *)CONCAT11(param_3,param_2) = param_1;
  }
  DPX = 0;
  return;
}



/* FUNCTION common_0b58 | CPU 0x0b58 | body 0x00b58 | file 0x00b5c
 */

void common_0b58(undefined1 param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,
                byte param_5)

{
  char cVar1;
  byte bVar2;
  
  DPX = param_5;
  cVar1 = DPX;
  DPX = cVar1 + -1;
  bVar2 = DPX;
  DPX = bVar2 & 0x7f;
  if (param_5 < 0x80) {
    *(undefined1 *)CONCAT11(param_4,param_3) = param_1;
    ((undefined1 *)CONCAT11(param_4,param_3))[1] = param_2;
  }
  DPX = 0;
  return;
}



/* FUNCTION common_0c0b | CPU 0x0c0b | body 0x00c0b | file 0x00c0f
 */

undefined1 common_0c0b(undefined1 *param_1,undefined1 param_2,byte param_3)

{
  undefined1 uVar1;
  
  if (param_3 == 1) {
    return *(undefined1 *)CONCAT11(param_2,param_1);
  }
  if (param_3 == 0) {
    return *param_1;
  }
  if (param_3 == 0xfe) {
    return *(undefined1 *)ZEXT12(param_1);
  }
  if (param_3 < 0xfe) {
    uVar1 = common_0b04();
    return uVar1;
  }
  return *(undefined1 *)CONCAT11(param_2,param_1);
}



/* FUNCTION common_0c29 | CPU 0x0c29 | body 0x00c29 | file 0x00c2d
 */

void common_0c29(undefined1 param_1,undefined1 *param_2,undefined1 param_3,byte param_4)

{
  if (param_4 == 1) {
    *(undefined1 *)CONCAT11(param_3,param_2) = param_1;
    return;
  }
  if (param_4 == 0) {
    *param_2 = param_1;
    return;
  }
  if (param_4 == 0xfe) {
    *(undefined1 *)ZEXT12(param_2) = param_1;
  }
  else if (param_4 < 0xfe) {
    common_0b1f();
    return;
  }
  return;
}



/* FUNCTION common_0c40 | CPU 0x0c40 | body 0x00c40 | file 0x00c44
 */

char common_0c40(char param_1,byte param_2,char param_3,byte param_4)

{
  return param_3 * param_2 + param_4 * param_1 + (char)((ushort)param_4 * (ushort)param_2 >> 8);
}



/* FUNCTION common_0c52 | CPU 0x0c52 | body 0x00c52 | file 0x00c56
 */

byte common_0c52(char param_1,byte param_2,byte param_3,byte param_4)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  
  if (param_1 != '\0') {
    bVar2 = 0;
    cVar3 = '\b';
    do {
      bVar1 = CARRY1(param_4,param_4);
      param_4 = param_4 * '\x02';
      bVar4 = param_3 << 1 | bVar1;
      bVar6 = bVar2 << 1 | param_3 >> 7;
      bVar5 = param_1 - (((bVar4 < param_2 - ((char)bVar2 >> 7)) << 7) >> 7);
      bVar2 = bVar6;
      if (bVar6 >= bVar5) {
        bVar4 = bVar4 - (param_2 - (((bVar6 < bVar5) << 7) >> 7));
        param_4 = param_4 + 1;
        bVar2 = bVar6 - bVar5;
      }
      cVar3 = cVar3 + -1;
      param_3 = bVar4;
    } while (cVar3 != '\0');
    return bVar4;
  }
  if (param_3 == 0) {
    if (param_2 != 0) {
      param_4 = param_4 / param_2;
    }
    return param_4;
  }
  bVar2 = 0;
  bVar5 = param_3;
  if (param_2 != 0) {
    bVar5 = param_3 / param_2;
    bVar2 = param_3 % param_2;
  }
  cVar3 = OV;
  if (cVar3 != '\x01') {
    cVar3 = '\b';
    bVar5 = bVar2;
LAB_CODE_0c90:
    do {
      bVar1 = CARRY1(param_4,param_4);
      param_4 = param_4 * '\x02';
      bVar2 = bVar5 << 1 | bVar1;
      if ((char)bVar5 < '\0') {
        bVar5 = bVar2 - param_2;
      }
      else {
        bVar4 = param_2 - ((char)bVar5 >> 7);
        bVar6 = bVar2 - bVar4;
        bVar5 = bVar6;
        if (bVar2 < bVar4) {
          cVar3 = cVar3 + -1;
          bVar5 = bVar2;
          if (cVar3 == '\0') {
            return bVar6;
          }
          goto LAB_CODE_0c90;
        }
      }
      param_4 = param_4 + 1;
      cVar3 = cVar3 + -1;
    } while (cVar3 != '\0');
  }
  return bVar5;
}



/* FUNCTION common_0ca7 | CPU 0x0ca7 | body 0x00ca7 | file 0x00cab
 */

void common_0ca7(char param_1,short param_2,byte param_3)

{
  byte bVar1;
  char cVar2;
  byte *pbVar3;
  char *pcVar4;
  
  pbVar3 = (byte *)(param_2 + 1);
  bVar1 = *pbVar3;
  *pbVar3 = bVar1 + param_3;
  cVar2 = (char)((ushort)pbVar3 >> 8);
  if ((char)pbVar3 == '\0') {
    cVar2 = cVar2 + -1;
  }
  pcVar4 = (char *)CONCAT11(cVar2,(char)pbVar3 + -1);
  *pcVar4 = *pcVar4 + (param_1 - ((CARRY1(bVar1,param_3) << 7) >> 7));
  return;
}



/* FUNCTION common_0cbd | CPU 0x0cbd | body 0x00cbd | file 0x00cc1
 */

void common_0cbd(undefined1 param_1,undefined1 param_2,undefined1 *param_3,undefined1 param_4,
                byte param_5)

{
  if (param_5 == 1) {
    *(undefined1 *)CONCAT11(param_4,param_3) = param_1;
    ((undefined1 *)CONCAT11(param_4,param_3))[1] = param_2;
    return;
  }
  if (param_5 == 0) {
    *param_3 = param_1;
    param_3['\x01'] = param_2;
    return;
  }
  if (param_5 == 0xfe) {
    *(undefined1 *)ZEXT12(param_3) = param_1;
    *(undefined1 *)ZEXT12(param_3 + '\x01') = param_2;
  }
  else if (param_5 < 0xfe) {
    common_0b58();
    return;
  }
  return;
}



/* FUNCTION common_0ce1 | CPU 0x0ce1 | body 0x00ce1 | file 0x00ce5
 */

char common_0ce1(char param_1,char param_2,char param_3,byte param_4,char param_5,byte param_6,
                byte param_7,byte param_8)

{
  return param_5 + (param_1 -
                   ((CARRY1(param_6,param_2 - ((CARRY1(param_7,param_3 - ((CARRY1(param_8,param_4)
                                                                          << 7) >> 7)) << 7) >> 7))
                    << 7) >> 7));
}



/* FUNCTION common_0cee | CPU 0x0cee | body 0x00cee | file 0x00cf2
 */

char common_0cee(char param_1,char param_2,char param_3,byte param_4,char param_5,byte param_6,
                byte param_7,byte param_8)

{
  return param_5 - (param_1 -
                   (((param_6 <
                     (byte)(param_2 -
                           (((param_7 < (byte)(param_3 - (((param_8 < param_4) << 7) >> 7))) << 7)
                           >> 7))) << 7) >> 7));
}



/* FUNCTION common_0cfc | CPU 0x0cfc | body 0x00cfc | file 0x00d00
 */

char common_0cfc(char param_1,byte param_2,byte param_3,byte param_4,char param_5,byte param_6,
                byte param_7,byte param_8)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  byte bVar7;
  byte bVar8;
  
  bVar3 = (byte)((ushort)param_3 * (ushort)param_7);
  bVar4 = (byte)((ushort)param_6 * (ushort)param_4);
  bVar5 = bVar4 + bVar3;
  bVar6 = (byte)((ushort)param_2 * (ushort)param_8);
  bVar7 = bVar6 + bVar5;
  bVar8 = (byte)((ushort)param_4 * (ushort)param_7);
  bVar2 = (byte)((ushort)param_4 * (ushort)param_8 >> 8);
  bVar1 = (char)((ushort)param_4 * (ushort)param_7 >> 8) - ((CARRY1(bVar2,bVar8) << 7) >> 7);
  return ((param_6 * param_3 + param_2 * param_7 + param_5 * param_4 + param_1 * param_8 +
           ((char)((ushort)param_3 * (ushort)param_7 >> 8) - ((CARRY1(bVar4,bVar3) << 7) >> 7)) +
           (char)((ushort)param_6 * (ushort)param_4 >> 8) +
          ((char)((ushort)param_2 * (ushort)param_8 >> 8) - ((CARRY1(bVar6,bVar5) << 7) >> 7))) -
         ((CARRY1(bVar7,bVar1) << 7) >> 7)) -
         ((CARRY1(bVar7 + bVar1,
                  (char)((ushort)param_3 * (ushort)param_8 >> 8) -
                  ((CARRY1((byte)((ushort)param_3 * (ushort)param_8),bVar2 + bVar8) << 7) >> 7)) <<
          7) >> 7);
}



/* FUNCTION common_0d4b | CPU 0x0d4b | body 0x00d4b | file 0x00d4f
 */

byte common_0d4b(byte param_1,byte param_2)

{
  return param_2 | param_1;
}



/* FUNCTION common_0d65 | CPU 0x0d65 | body 0x00d65 | file 0x00d69
 */

byte common_0d65(char param_1,byte param_2,byte param_3,byte param_4,char param_5,char param_6,
                char param_7,char param_8)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  char in_PSW;
  
  bVar1 = param_8 - (in_PSW >> 7);
  bVar2 = param_7 - (((param_4 < bVar1) << 7) >> 7);
  bVar3 = param_6 - (((param_3 < bVar2) << 7) >> 7);
  return param_1 - (param_5 - (((param_2 < bVar3) << 7) >> 7)) |
         param_4 - bVar1 | param_3 - bVar2 | param_2 - bVar3;
}



/* FUNCTION common_0d76 | CPU 0x0d76 | body 0x00d76 | file 0x00d7a
 */

byte common_0d76(byte param_1,byte param_2,byte param_3,byte param_4,byte param_5)

{
  byte bVar1;
  
  for (bVar1 = param_1; bVar1 != 0; bVar1 = bVar1 - 1) {
    param_1 = param_5 >> 1 | param_4 << 7;
    param_5 = param_1;
    param_4 = param_4 >> 1 | param_3 << 7;
    param_3 = param_3 >> 1 | param_2 << 7;
    param_2 = param_2 >> 1;
  }
  return param_1;
}



/* FUNCTION common_0d89 | CPU 0x0d89 | body 0x00d89 | file 0x00d8d
 */

byte common_0d89(byte param_1,byte param_2,byte param_3,byte param_4,byte param_5)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  for (bVar3 = param_1; bVar3 != 0; bVar3 = bVar3 - 1) {
    bVar1 = param_5 >> 7;
    bVar2 = param_4 >> 7;
    param_1 = param_2 << 1 | param_3 >> 7;
    param_5 = param_5 << 1;
    param_4 = param_4 << 1 | bVar1;
    param_3 = param_3 << 1 | bVar2;
    param_2 = param_1;
  }
  return param_1;
}



/* FUNCTION common_0dbb | CPU 0x0dbb | body 0x00dbb | file 0x00dbf
 */

undefined1 common_0dbb(char param_1)

{
  return *(undefined1 *)(param_1 + '\x03');
}



/* FUNCTION common_0dc7 | CPU 0x0dc7 | body 0x00dc7 | file 0x00dcb
 */

undefined1 common_0dc7(short param_1)

{
  return *(undefined1 *)(param_1 + 3);
}



/* FUNCTION common_0dd3 | CPU 0x0dd3 | body 0x00dd3 | file 0x00dd7
 */

undefined1 common_0dd3(undefined1 *param_1)

{
  return *param_1;
}



/* FUNCTION common_0de0 | CPU 0x0de0 | body 0x00de0 | file 0x00de4
 */

undefined1 common_0de0(short param_1)

{
  return *(undefined1 *)(param_1 + 3);
}



/* FUNCTION common_0dfc | CPU 0x0dfc | body 0x00dfc | file 0x00e00
 */

void common_0dfc(undefined1 *param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,
                undefined1 param_5)

{
  *param_1 = param_2;
  param_1['\x01'] = param_3;
  param_1['\x02'] = param_4;
  param_1['\x03'] = param_5;
  return;
}



/* FUNCTION common_0e08 | CPU 0x0e08 | body 0x00e08 | file 0x00e0c
 */

void common_0e08(undefined1 *param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4,
                undefined1 param_5)

{
  *param_1 = param_2;
  param_1[1] = param_3;
  param_1[2] = param_4;
  param_1[3] = param_5;
  return;
}



/* FUNCTION common_0e14 | CPU 0x0e14 | body 0x00e14 | file 0x00e18
 */

char common_0e14(byte param_1,undefined2 param_2,byte param_3)

{
  return (char)((ushort)param_1 * (ushort)param_3 >> 8) +
         ((char)((ushort)param_2 >> 8) -
         ((CARRY1((byte)((ushort)param_1 * (ushort)param_3),(byte)param_2) << 7) >> 7));
}



/* FUNCTION common_0e20 | CPU 0x0e20 | body 0x00e20 | file 0x00e24
 */

undefined1 common_0e20(short param_1)

{
  return *(undefined1 *)(param_1 + 2);
}



/* FUNCTION common_0e29 | CPU 0x0e29 | body 0x00e29 | file 0x00e2d
 */

void common_0e29(undefined1 *param_1,undefined1 param_2,undefined1 param_3,undefined1 param_4)

{
  *param_1 = param_4;
  param_1[1] = param_3;
  param_1[2] = param_2;
  return;
}



/* FUNCTION common_0e32 | CPU 0x0e32 | body 0x00e32 | file 0x00e36
 */

void common_0e32(char param_1)

{
  char *pcVar1;
  undefined1 uStackX_0;
  undefined1 in_stack_000000ff;
  
  for (pcVar1 = (char *)CONCAT11(uStackX_0,in_stack_000000ff);
      (*pcVar1 != '\0' || (pcVar1[1] != '\0')); pcVar1 = pcVar1 + 3) {
    if (pcVar1[2] == param_1) goto LAB_CODE_0e42;
  }
  pcVar1 = pcVar1 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pcVar1)();
  return;
}



/* FUNCTION common_0e58 | CPU 0x0e58 | body 0x00e58 | file 0x00e5c
 */

void common_0e58(char param_1,char param_2,char param_3,char param_4)

{
  char *pcVar1;
  undefined1 uStackX_0;
  undefined1 in_stack_000000ff;
  
  for (pcVar1 = (char *)CONCAT11(uStackX_0,in_stack_000000ff);
      (*pcVar1 != '\0' || (pcVar1[1] != '\0')); pcVar1 = pcVar1 + 6) {
    if ((pcVar1[2] == param_1) &&
       (((pcVar1[3] == param_2 && (pcVar1[4] == param_3)) && (pcVar1[5] == param_4))))
    goto LAB_CODE_0e67;
  }
  pcVar1 = pcVar1 + 2;
LAB_CODE_0e67:
                    /* WARNING: Could not recover jumptable at 0x0e71. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pcVar1)();
  return;
}



/* FUNCTION common_0e9e | CPU 0x0e9e | body 0x00e9e | file 0x00ea2
 */

undefined1 common_0e9e(undefined1 param_1)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 *puVar11;
  
  uVar10 = BANK0_R7;
  uVar9 = BANK0_R6;
  uVar8 = BANK0_R5;
  uVar7 = BANK0_R4;
  uVar6 = BANK0_R3;
  uVar5 = BANK0_R2;
  uVar4 = BANK0_R1;
  uVar3 = BANK0_R0;
  bVar1 = DAT_EXTMEM_c802;
  if ((bVar1 & 1) != 1) goto LAB_CODE_1123;
  bVar1 = DAT_EXTMEM_9101;
  if ((bVar1 >> 5 & 1) == 1) {
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) == 1) {
      DAT_INTMEM_37 = 0;
      do {
        bVar1 = DAT_EXTMEM_9118;
        DAT_EXTMEM_0aab = (&DAT_CODE_5bb8)[bVar1];
        if ((7 < DAT_EXTMEM_0aab) ||
           (DAT_EXTMEM_0aac =
                 (&DAT_CODE_5bb8)
                 [*(byte *)CONCAT11(-0x70 - (((0x69 < DAT_EXTMEM_0aab) << 7) >> 7),
                                    DAT_EXTMEM_0aab + 0x96)], 7 < DAT_EXTMEM_0aac)) break;
        DAT_EXTMEM_0b3a = DAT_EXTMEM_0aac + (&DAT_CODE_5cc0)[DAT_EXTMEM_0aab];
        common_5590();
        *(undefined1 *)
         CONCAT11(-0x70 - (((0x69 < DAT_EXTMEM_0aab) << 7) >> 7),DAT_EXTMEM_0aab + 0x96) =
             (&DAT_CODE_5cb8)[DAT_EXTMEM_0aac];
        DAT_INTMEM_37 = DAT_INTMEM_37 + 1;
      } while ((DAT_INTMEM_37 < 0x20) << 7 < '\0');
      bVar1 = DAT_EXTMEM_909e;
      if ((bVar1 & 1) == 1) {
        DAT_EXTMEM_0b3a = '@';
        common_5590();
        DAT_EXTMEM_909e = 1;
        DAT_EXTMEM_90e3 = 2;
      }
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_9096;
    if ((bVar1 & 1) != 1) goto LAB_CODE_1123;
    common_5422();
    puVar11 = &DAT_EXTMEM_9096;
    goto LAB_CODE_1078;
  }
  bVar1 = DAT_EXTMEM_9101;
  if ((bVar1 >> 3 & 1) != 0) {
    bVar1 = DAT_EXTMEM_9301;
    if ((bVar1 >> 6 & 1) == 0) {
      cVar2 = DAT_EXTMEM_9301;
      if (cVar2 < '\0') {
        DAT_EXTMEM_9301 = 0x80;
        bVar1 = DAT_EXTMEM_92e0;
        DAT_EXTMEM_92e0 = bVar1 & 0xfd | 2;
        call_bank0_e89a();
      }
      else {
        cVar2 = DAT_EXTMEM_9302;
        if (cVar2 < '\0') {
          DAT_EXTMEM_9302 = 0x80;
        }
      }
    }
    else {
      call_bank0_e5ed();
      DAT_EXTMEM_9301 = 0x40;
    }
    goto LAB_CODE_1123;
  }
  bVar1 = DAT_EXTMEM_9101;
  if ((bVar1 & 1) == 0) {
    bVar1 = DAT_EXTMEM_9101;
    if ((bVar1 >> 1 & 1) != 0) {
      call_bank0_ce86();
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_9101;
    if ((bVar1 >> 2 & 1) == 0) {
      bVar1 = DAT_EXTMEM_9101;
      if ((bVar1 >> 6 & 1) != 0) {
        bVar1 = DAT_EXTMEM_90e2;
        if ((bVar1 & 1) != 1) goto LAB_CODE_1123;
        bVar1 = DAT_EXTMEM_9000;
        if ((bVar1 & 1) == 0) {
          DAT_EXTMEM_90e2 = 1;
          common_34f2();
          goto LAB_CODE_1123;
        }
        cVar2 = DAT_EXTMEM_c47b;
        if (cVar2 != '\0') {
          bVar1 = DAT_EXTMEM_c471;
          if ((bVar1 & 1) == 1) {
            common_11d9();
          }
          goto LAB_CODE_1123;
        }
        common_1846(2);
        puVar11 = &DAT_EXTMEM_90e2;
LAB_CODE_1078:
        *puVar11 = 1;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9101;
      if ((bVar1 >> 4 & 1) != 1) goto LAB_CODE_1123;
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 3 & 1) != 0) {
        call_bank0_e872();
        puVar11 = &DAT_EXTMEM_9302;
        goto LAB_CODE_10b1;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 4 & 1) != 0) {
        call_bank0_e878();
        DAT_EXTMEM_9302 = 0x10;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 5 & 1) != 0) {
        call_bank0_e81a();
        DAT_EXTMEM_9302 = 0x20;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 & 1) != 0) {
        DAT_EXTMEM_9302 = 1;
        call_bank0_e8a0();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 1 & 1) != 0) {
        DAT_EXTMEM_9302 = 2;
        call_bank0_e8a1();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 2 & 1) != 0) {
        DAT_EXTMEM_9302 = 4;
        call_bank0_e883();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9300;
      if ((bVar1 >> 2 & 1) == 0) {
        bVar1 = DAT_EXTMEM_9300;
        if ((bVar1 >> 3 & 1) != 0) {
          call_bank0_d88a();
        }
        goto LAB_CODE_1123;
      }
      call_bank0_dcb7();
      puVar11 = &DAT_EXTMEM_9300;
    }
    else {
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 >> 1 & 1) != 0) {
        DAT_EXTMEM_9093 = 2;
        common_337e();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 >> 3 & 1) != 0) {
        common_4e6f();
        puVar11 = &DAT_EXTMEM_9093;
LAB_CODE_10b1:
        *puVar11 = 8;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 & 1) != 0) {
        common_55a3();
        puVar11 = &DAT_EXTMEM_9093;
        goto LAB_CODE_1078;
      }
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 >> 2 & 1) != 1) goto LAB_CODE_1123;
      common_55a3();
      puVar11 = &DAT_EXTMEM_9093;
    }
  }
  else {
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 >> 3 & 1) != 0) {
      DAT_EXTMEM_91d1 = 8;
      call_bank0_9a9c();
    }
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 & 1) != 0) {
      DAT_EXTMEM_91d1 = 1;
      call_bank0_c4fd();
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 >> 1 & 1) != 0) {
      DAT_EXTMEM_91d1 = 2;
      call_bank0_e87e();
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 >> 2 & 1) != 1) goto LAB_CODE_1123;
    call_bank0_e810();
    puVar11 = &DAT_EXTMEM_91d1;
  }
  *puVar11 = 4;
LAB_CODE_1123:
  bVar1 = DAT_EXTMEM_c806;
  if ((bVar1 >> 5 & 1) != 0) {
    bVar1 = DAT_EXTMEM_cef3;
    if ((bVar1 >> 3 & 1) == 0) {
      cVar2 = DAT_EXTMEM_cef2;
      if (cVar2 < '\0') {
        DAT_EXTMEM_cef2 = 0x80;
        common_3ba2(0);
      }
    }
    else {
      DAT_EXTMEM_05ce = 0;
      DAT_EXTMEM_cef3 = 8;
      common_288b();
    }
  }
  bVar1 = DAT_EXTMEM_c802;
  if ((bVar1 >> 2 & 1) != 0) {
    DAT_INTMEM_37 = 0;
    do {
      bVar1 = DAT_EXTMEM_c471;
      if ((bVar1 & 1) == 0) break;
      if ((DAT_EXTMEM_0055 == '\0') && (bVar1 = DAT_EXTMEM_c520, (bVar1 >> 1 & 1) != 0)) {
        common_494e();
      }
      common_11d9();
      DAT_INTMEM_37 = DAT_INTMEM_37 + 1;
    } while ((DAT_INTMEM_37 < 0x20) << 7 < '\0');
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) == 0) {
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 >> 1 & 1) != 0) {
        common_484b();
      }
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 & 1) != 0) {
        common_4aa8();
      }
    }
    else {
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 & 1) != 0) {
        common_3f48();
      }
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 >> 1 & 1) != 0) {
        common_494e();
      }
    }
    bVar1 = DAT_EXTMEM_c42c;
    if ((bVar1 & 1) != 0) {
      common_484b();
      DAT_EXTMEM_c42c = 1;
    }
  }
  BANK0_R7 = uVar10;
  BANK0_R6 = uVar9;
  BANK0_R5 = uVar8;
  BANK0_R4 = uVar7;
  BANK0_R3 = uVar6;
  BANK0_R2 = uVar5;
  BANK0_R1 = uVar4;
  BANK0_R0 = uVar3;
  return param_1;
}



