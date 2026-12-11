/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank1_8000 | CPU 0x8000 | body 0x0ff6b | file 0x0ff6f
 */

char bank1_8000(char param_1,byte param_2,byte param_3,byte param_4)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  byte *pbVar6;
  byte *pbVar7;
  
  DAT_INTMEM_21 = 0;
  do {
    pbVar7 = &DAT_CODE_2430;
    bank1_96c3(0x19);
    bVar4 = bank1_9a2b();
    while (param_1 = param_1 + -1, param_1 != '\0') {
      param_4 = param_4 << 1 | bVar4 >> 7;
      bVar4 = bVar4 << 1;
    }
    param_4 = param_4 & param_2;
    if ((bVar4 & param_3) != 0 || param_4 != 0) {
      bank1_96f3();
      pbVar6 = BYTE_ARRAY_CODE_802a;
      goto LAB_CODE_0e37;
    }
    DAT_INTMEM_21 = DAT_INTMEM_21 + 1;
  } while (DAT_INTMEM_21 < 2);
  DAT_INTMEM_21 = 0;
  cVar2 = '\0';
  do {
    pbVar7 = &DAT_CODE_2430;
    bank1_96c3(0x19);
    bVar4 = bank1_9a2b();
    while (cVar2 = cVar2 + -1, cVar2 != '\0') {
      param_4 = param_4 << 1 | bVar4 >> 7;
      bVar4 = bVar4 << 1;
    }
    param_4 = param_4 & param_2;
    if ((bVar4 & param_3) != 0 || param_4 != 0) {
      bank1_974d();
      bVar1 = *pbVar7;
      if (bVar1 == 0x20) {
        cVar5 = bank1_84fa();
        if (cVar5 == '\0') {
          bank1_974d();
          *pbVar7 = 0x30;
        }
      }
      else if (bVar1 == 0x30) {
        cVar5 = bank1_9987();
        if (cVar5 == '\0') {
          bVar4 = bank1_9845();
          if ((bVar4 >> 4 & 1) == 0) {
            if ((char)bVar4 < '\0') {
              bVar4 = bank1_9845();
              bVar4 = bVar4 & 0xf;
              bank1_97e3();
              bank1_99b0(bVar4);
              bank1_981d();
              *pbVar7 = *pbVar7 & 0xf0;
              bank1_981f();
              param_4 = *pbVar7;
              pbVar6 = pbVar7;
              bank1_97e3();
              *pbVar7 = param_4 | *pbVar6;
              bank1_981d();
              *pbVar7 = *pbVar7 | 0x40;
              DAT_INTMEM_23 = 0;
              DAT_INTMEM_24 = 0;
              pbVar7 = (byte *)CONCAT11('\a' - (((0x26 < DAT_INTMEM_21) << 7) >> 7),
                                        DAT_INTMEM_21 - 0x27);
              bVar4 = *pbVar7;
              if ((bVar4 >> 1 & 1) != 0) {
                bank1_97e3();
                pbVar7 = (byte *)CONCAT11('\a' - (((0xb0 < *pbVar7) << 7) >> 7),*pbVar7 + 0x4f);
                DAT_INTMEM_24 = *pbVar7;
              }
              DAT_INTMEM_23 = 0;
              if ((bVar4 & 1) != 0) {
                bank1_97e3();
                pbVar7 = (byte *)CONCAT11('\a' - (((0xa0 < *pbVar7) << 7) >> 7),*pbVar7 + 0x5f);
                param_4 = (byte)((ushort)*pbVar7 * 0x20 >> 8);
                DAT_INTMEM_24 = DAT_INTMEM_24 | (byte)((ushort)*pbVar7 * 0x20);
                DAT_INTMEM_23 = DAT_INTMEM_23 | param_4;
              }
              cVar5 = bank1_99eb();
              if (cVar5 == '\0') {
                uVar3 = 0x6a;
              }
              else {
                uVar3 = 0x6c;
              }
              common_0cbd(DAT_INTMEM_23,DAT_INTMEM_24,uVar3);
              bank1_97e3();
              param_3 = *pbVar7;
              bank1_ea79(DAT_INTMEM_21);
              bank1_974d();
              *pbVar7 = 0x50;
            }
            else {
              bank1_974d();
              *pbVar7 = 0x20;
            }
          }
          else {
            bank1_974d();
            *pbVar7 = 0;
          }
LAB_CODE_84d6:
          bank1_8501();
        }
        else if (DAT_INTMEM_22 == '\x02') {
LAB_CODE_849b:
          bank1_974d();
          *pbVar7 = 0x20;
        }
      }
      else if (bVar1 == 0x50) {
        bank1_e4ea();
        if (bVar4 == 1) {
          bank1_974d();
          *pbVar7 = 0x60;
        }
      }
      else if (bVar1 == 0x60) {
        cVar5 = bank1_9987();
        if (cVar5 == '\0') {
          cVar5 = bank1_9845();
          if (cVar5 < '\0') {
            bank1_974d();
            *pbVar7 = 0x50;
          }
          else {
            bank1_98a1();
            bank1_981d();
            *pbVar7 = *pbVar7 & 0xbf;
            bank1_974d();
            *pbVar7 = 0x20;
          }
          goto LAB_CODE_84d6;
        }
        if (DAT_INTMEM_22 == '\x02') {
          bank1_974d();
          *pbVar7 = 0x50;
        }
      }
      else if (bVar1 == 0x10) {
        bank1_98a1();
        bank1_981d();
        *pbVar7 = *pbVar7 | 0x80;
        bank1_981f();
        *pbVar7 = *pbVar7 & 0xbf;
        goto LAB_CODE_849b;
      }
    }
    bVar4 = DAT_INTMEM_21;
    DAT_INTMEM_21 = DAT_INTMEM_21 + 1;
    if (1 < DAT_INTMEM_21) {
      return bVar4 - 1;
    }
  } while( true );
LAB_CODE_0e37:
  if ((*pbVar6 == 0) && (pbVar6[1] == 0)) {
    pbVar6 = pbVar6 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    cVar2 = (**(code **)pbVar6)();
    return cVar2;
  }
  if (pbVar6[2] == *pbVar7) goto LAB_CODE_0e42;
  pbVar6 = pbVar6 + 3;
  goto LAB_CODE_0e37;
}



/* FUNCTION bank1_84f3 | CPU 0x84f3 | body 0x1045e | file 0x10462
 */

byte bank1_84f3(byte param_1)

{
  bank1_e4ea();
  return param_1 ^ 1;
}



/* FUNCTION bank1_84fa | CPU 0x84fa | body 0x10465 | file 0x10469
 */

byte bank1_84fa(byte param_1)

{
  bank1_e4ea();
  return param_1 ^ 1;
}



/* FUNCTION bank1_8501 | CPU 0x8501 | body 0x1046c | file 0x10470
 */

void bank1_8501(void)

{
  call_bank0_e736(0,0x65,2);
  return;
}



/* FUNCTION bank1_850b | CPU 0x850b | body 0x10476 | file 0x1047a
 */

void bank1_850b(char *param_1,char param_2,byte param_3,byte param_4,byte param_5)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  char *pcVar4;
  undefined1 uStack_1;
  undefined1 uStack_2;
  
  cVar1 = '\0';
  DAT_INTMEM_21 = 0;
  do {
    bank1_d23a(cVar1);
    bVar2 = bank1_d2a5();
    bVar3 = DAT_INTMEM_21;
    while (param_2 = param_2 + -1, param_2 != '\0') {
      param_5 = param_5 << 1 | bVar2 >> 7;
      bVar2 = bVar2 << 1;
    }
    param_5 = param_5 & param_3;
    if ((bVar2 & param_4) != 0 || param_5 != 0) {
      bank1_d21f();
      cVar1 = *param_1;
      uStack_1 = 0x30;
      uStack_2 = 0x85;
      goto common_0e32;
    }
    DAT_INTMEM_21 = DAT_INTMEM_21 + 1;
    cVar1 = bVar3 - 1;
  } while (DAT_INTMEM_21 < 2);
  if ((DAT_EXTMEM_077c != '\0') || (DAT_EXTMEM_077d != '\0')) {
    return;
  }
  if (DAT_EXTMEM_0788 == '\0') {
    bVar3 = bank1_d23e(&DAT_CODE_2430);
    if ((bVar3 & 1) != 0) {
      bank1_8992(0x86);
    }
    bVar3 = bank1_d23a();
    if ((bVar3 >> 1 & 1) != 0) {
      bank1_8992(0xa6);
    }
    DAT_EXTMEM_0788 = '\x01';
  }
  pcVar4 = "ntactus";
  cVar1 = '\0';
  DAT_INTMEM_21 = 0;
  while( true ) {
    bank1_d23a(cVar1);
    bVar2 = bank1_d2a5();
    bVar3 = DAT_INTMEM_21;
    while (param_2 = param_2 + -1, param_2 != '\0') {
      param_5 = param_5 << 1 | bVar2 >> 7;
      bVar2 = bVar2 << 1;
    }
    param_5 = param_5 & param_3;
    if ((bVar2 & param_4) != 0 || param_5 != 0) break;
    DAT_INTMEM_21 = DAT_INTMEM_21 + 1;
    cVar1 = bVar3 - 1;
    if (1 < DAT_INTMEM_21) {
      return;
    }
  }
  bank1_d213();
  cVar1 = *pcVar4;
  uStack_1 = 0x61;
  uStack_2 = 0x87;
common_0e32:
  for (pcVar4 = (char *)CONCAT11(uStack_2,uStack_1); (*pcVar4 != '\0' || (pcVar4[1] != '\0'));
      pcVar4 = pcVar4 + 3) {
    if (pcVar4[2] == cVar1) goto LAB_CODE_0e42;
  }
  pcVar4 = pcVar4 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pcVar4)();
  return;
}



/* FUNCTION bank1_897d | CPU 0x897d | body 0x108e8 | file 0x108ec
 */

byte bank1_897d(undefined1 param_1,undefined1 param_2,byte param_3)

{
  *(byte *)CONCAT11(param_1,param_2) = param_3;
  bank1_ec6e();
  bank1_e76e();
  return param_3 ^ 1;
}



/* FUNCTION bank1_898b | CPU 0x898b | body 0x108f6 | file 0x108fa
 */

undefined1 bank1_898b(undefined1 param_1)

{
  bank1_ed79();
  DAT_INTMEM_22 = param_1;
  return param_1;
}



/* FUNCTION bank1_8992 | CPU 0x8992 | body 0x108fd | file 0x10901
 */

void bank1_8992(void)

{
  byte bVar1;
  
  common_0c29(0x15,0x28,2);
  bVar1 = common_0c0b(0xc);
  common_0c29(bVar1 & 0x80 | 3);
  bank1_d6a1(1);
  return;
}



/* FUNCTION bank1_89ad | CPU 0x89ad | body 0x10918 | file 0x1091c
 */

undefined1 bank1_89ad(undefined1 param_1)

{
  bank1_ed79();
  DAT_INTMEM_22 = param_1;
  return param_1;
}



/* FUNCTION bank1_89b4 | CPU 0x89b4 | body 0x1091f | file 0x10923
 */

byte bank1_89b4(undefined1 param_1,undefined1 *param_2,byte param_3)

{
  *param_2 = param_1;
  bank1_ec6e();
  bank1_e76e();
  return param_3 ^ 1;
}



/* FUNCTION bank1_89bf | CPU 0x89bf | body 0x1092a | file 0x1092e
 */

undefined1 bank1_89bf(undefined1 param_1)

{
  bank1_ed79();
  DAT_INTMEM_22 = param_1;
  return param_1;
}



/* FUNCTION bank1_89c6 | CPU 0x89c6 | body 0x10931 | file 0x10935
 */

byte bank1_89c6(byte param_1)

{
  bank1_e4ea();
  return param_1 ^ 1;
}



/* FUNCTION bank1_89cd | CPU 0x89cd | body 0x10938 | file 0x1093c
 */

undefined1 bank1_89cd(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_INTMEM_21;
  bank1_ee63(DAT_INTMEM_21);
  return uVar1;
}



/* FUNCTION bank1_89d4 | CPU 0x89d4 | body 0x1093f | file 0x10943
 */

undefined1 bank1_89d4(undefined1 param_1)

{
  bank1_ed79();
  DAT_INTMEM_22 = param_1;
  return param_1;
}



/* FUNCTION bank1_89db | CPU 0x89db | body 0x10946 | file 0x1094a
 */

void bank1_89db(char param_1,byte param_2)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  byte bVar6;
  byte bVar7;
  char cVar8;
  byte bVar9;
  char *pcVar10;
  byte *pbVar11;
  undefined1 *puVar12;
  byte *pbVar13;
  code *pcVar14;
  
  DAT_EXTMEM_05cf = 0;
  DAT_INTMEM_28 = *(undefined1 *)CONCAT11('\b' - (((0x99 < param_2) << 7) >> 7),param_2 + 0x66);
  DAT_EXTMEM_06df = 1;
  DAT_EXTMEM_0a8c = '\x0e';
  cVar3 = '\x06';
  DAT_EXTMEM_05ce = param_2;
  DAT_EXTMEM_0a8b = param_2;
  common_267a();
  if (cVar3 != '\0') {
    return;
  }
  bank1_ab74();
  pcVar10 = (char *)&DAT_EXTMEM_0b2d;
  if (DAT_EXTMEM_0b2d == 0) {
    DAT_INTMEM_25 = DAT_EXTMEM_0b2d;
    do {
      bank1_aacc(0x18);
      cVar3 = *pcVar10;
      pcVar10 = (char *)CONCAT11('\x01' - (((0x42 < DAT_INTMEM_25) << 7) >> 7),DAT_INTMEM_25 + 0xbd)
      ;
      *pcVar10 = cVar3;
      DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
    } while (DAT_INTMEM_25 != 8);
    DAT_INTMEM_25 = 0;
    do {
      bank1_aacc(0x20);
      cVar3 = *pcVar10;
      pcVar10 = (char *)CONCAT11('\x01' - (((0x3a < DAT_INTMEM_25) << 7) >> 7),DAT_INTMEM_25 - 0x3b)
      ;
      *pcVar10 = cVar3;
      DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
    } while (DAT_INTMEM_25 != 0x10);
    DAT_INTMEM_25 = 0;
    do {
      bank1_aacc(4);
      DAT_INTMEM_26 = *pcVar10;
      if (DAT_INTMEM_26 == ' ') {
        DAT_INTMEM_26 = '\0';
      }
      pcVar10 = (char *)CONCAT11('\x04' - (((0xa2 < DAT_INTMEM_25) << 7) >> 7),DAT_INTMEM_25 + 0x5d)
      ;
      *pcVar10 = DAT_INTMEM_26;
      DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
    } while (DAT_INTMEM_25 != 0x14);
  }
  DAT_INTMEM_27 = DAT_EXTMEM_f04d;
  pbVar11 = &DAT_EXTMEM_0892;
  common_0e14(DAT_INTMEM_28,0x22);
  if ((*pbVar11 >> 1 & 1) == 0) {
    if ((4 < DAT_INTMEM_27) || (DAT_INTMEM_27 == 0)) {
      DAT_INTMEM_27 = 4;
    }
  }
  else if ((5 < DAT_INTMEM_27) || (DAT_INTMEM_27 == 0)) {
    DAT_INTMEM_27 = 5;
  }
  if (DAT_INTMEM_27 < 2) {
    return;
  }
  DAT_EXTMEM_0b44 = bank1_ab1b(DAT_INTMEM_27 - 2);
  bVar6 = DAT_EXTMEM_0a8b;
  while (param_1 = param_1 + -1, param_1 != '\0') {
    DAT_EXTMEM_0b44 = DAT_EXTMEM_0b44 << 1;
  }
  *(byte *)CONCAT11('\x06' - (((0x15 < DAT_EXTMEM_0a8b * '\t') << 7) >> 7),
                    DAT_EXTMEM_0a8b * '\t' - 0x16) = DAT_INTMEM_27;
  uVar4 = DAT_EXTMEM_f204;
  *(undefined1 *)CONCAT11('\x06' - (((0x14 < bVar6 * '\t') << 7) >> 7),bVar6 * '\t' - 0x15) = uVar4;
  uVar4 = DAT_EXTMEM_f208;
  puVar12 = &DAT_EXTMEM_0a8b;
  bVar2 = DAT_EXTMEM_0a8b;
  bank1_aa81();
  *puVar12 = uVar4;
  bVar6 = bank1_ab32();
  *(undefined1 *)CONCAT11('\x06' - (((0x12 < bVar6) << 7) >> 7),bVar6 - 0x13) = uVar4;
  pbVar11 = &DAT_EXTMEM_f20d;
  bVar6 = DAT_EXTMEM_f20d;
  bVar6 = bVar6 & 1;
  bank1_aada(bVar2);
  *pbVar11 = bVar6;
  bVar7 = bank1_ab31(&UNK_CODE_f107);
  *(byte *)CONCAT11('\x06' - (((0x10 < bVar7) << 7) >> 7),bVar7 - 0x11) = bVar6;
  bVar7 = bank1_ab31(&UNK_CODE_f100);
  *(byte *)CONCAT11('\x06' - (((0xf < bVar7) << 7) >> 7),bVar7 - 0x10) = bVar6;
  bVar7 = bank1_ab31(&UNK_CODE_f101);
  *(byte *)CONCAT11('\x06' - (((0xe < bVar7) << 7) >> 7),bVar7 - 0xf) = bVar6;
  DAT_EXTMEM_05cf = DAT_EXTMEM_06e4;
  DAT_INTMEM_26 = '\0';
  DAT_EXTMEM_05ce = bVar2;
  do {
    cVar3 = DAT_INTMEM_26 + '\x01';
    pcVar10 = &DAT_EXTMEM_06a8;
    bank1_aa1b(DAT_EXTMEM_06e4);
    *pcVar10 = cVar3;
    DAT_EXTMEM_06df = 0;
    cVar3 = '\x06';
    common_267a();
    if (cVar3 != '\0') {
      return;
    }
    bank1_ab74();
    uVar4 = DAT_EXTMEM_f00f;
    puVar12 = &DAT_EXTMEM_06aa;
    bVar6 = DAT_EXTMEM_05cf;
    bank1_aa32(DAT_EXTMEM_05cf);
    *puVar12 = uVar4;
    uVar5 = DAT_EXTMEM_f00e;
    puVar12 = &DAT_EXTMEM_06ab;
    bank1_aa56();
    *puVar12 = uVar5;
    uVar4 = DAT_EXTMEM_f00d;
    puVar12 = &DAT_EXTMEM_06ac;
    bank1_aab5(uVar4);
    *puVar12 = uVar5;
    puVar12 = &DAT_EXTMEM_f00c;
    uVar4 = DAT_EXTMEM_f00c;
    bank1_aa4d(bVar6);
    *puVar12 = uVar4;
    puVar12 = &DAT_EXTMEM_f00b;
    uVar5 = DAT_EXTMEM_f00b;
    bank1_aa17();
    *puVar12 = uVar5;
    uVar4 = DAT_EXTMEM_f00a;
    puVar12 = &DAT_EXTMEM_06af;
    bank1_aab5(uVar4);
    *puVar12 = uVar5;
    uVar4 = DAT_EXTMEM_f009;
    puVar12 = &DAT_EXTMEM_06b0;
    bank1_ab39(uVar4);
    *puVar12 = uVar5;
    uVar4 = DAT_EXTMEM_f008;
    puVar12 = &DAT_EXTMEM_06b1;
    bank1_ab39(uVar4);
    *puVar12 = uVar5;
    bVar6 = DAT_EXTMEM_f01a;
    DAT_INTMEM_25 = bVar6 & 0xf;
    uVar4 = *(undefined1 *)
             CONCAT11(-0x10 - (((0x7d < DAT_INTMEM_25 * '\x04') << 7) >> 7),
                      DAT_INTMEM_25 * '\x04' + 0x82);
    puVar12 = &DAT_EXTMEM_05cf;
    bVar6 = DAT_EXTMEM_05cf;
    bank1_aa2f(DAT_EXTMEM_05cf);
    *puVar12 = uVar4;
    bank1_aa2f(bVar6);
    bVar2 = 0;
    cVar3 = BANK0_R7 + '\x01';
    bVar6 = 1;
    while (cVar3 = cVar3 + -1, cVar3 != '\0') {
      bVar2 = bVar2 << 1 | bVar6 >> 7;
      bVar6 = bVar6 << 1;
    }
    pbVar11 = &DAT_EXTMEM_06b4;
    bVar7 = DAT_EXTMEM_05cf;
    bank1_aa47(DAT_EXTMEM_05cf,bVar6);
    *pbVar11 = bVar2;
    pbVar11 = pbVar11 + 1;
    bank1_aa2c();
    cVar8 = bank1_ab20('\x0e' - *pbVar11);
    while (cVar3 = cVar3 + -1, cVar3 != '\0') {
      cVar8 = cVar8 << 1;
    }
    bank1_aa74(bVar7,cVar8);
    bank1_aa2c();
    bVar6 = *pbVar11 - 9;
    bank1_aa8f(bVar7);
    *pbVar11 = bVar6;
    DAT_EXTMEM_0b44 = bank1_ab1b();
    while (cVar3 = cVar3 + -1, cVar3 != '\0') {
      DAT_EXTMEM_0b44 = DAT_EXTMEM_0b44 << 1;
    }
    pbVar11 = &DAT_EXTMEM_06a7;
    bank1_aaf0(DAT_EXTMEM_05ce);
    *pbVar11 = bVar6;
    cVar8 = DAT_INTMEM_27 + 0xc;
    bVar9 = cVar8 - DAT_EXTMEM_06b2;
    bVar2 = 0;
    cVar3 = BANK0_R7 + '\x01';
    bVar6 = 1;
    while (cVar3 = cVar3 + -1, cVar3 != '\0') {
      bVar2 = bVar2 << 1 | bVar6 >> 7;
      bVar6 = bVar6 << 1;
    }
    pbVar11 = &DAT_EXTMEM_06b7;
    bank1_aaf0();
    *pbVar11 = bVar2;
    pbVar11[1] = bVar9;
    DAT_EXTMEM_0a8c = '\x0e';
    puVar12 = &DAT_EXTMEM_06b9;
    common_0e14(bVar7,0x14);
    *puVar12 = 1;
    cVar3 = -0x80;
    bVar1 = (0xf3 < DAT_INTMEM_27 ^ 0x80U) <
            0x80U - (((DAT_INTMEM_27 + 0xc < DAT_EXTMEM_0a8c + 1U) << 7) >> 7);
    if (!bVar1) {
      cVar8 = bank1_ab20(cVar8 - (DAT_EXTMEM_0a8c - ((bVar1 << 7) >> 7)));
      while (cVar3 = cVar3 + -1, cVar3 != '\0') {
        cVar8 = cVar8 << 1;
      }
      pcVar10 = &DAT_EXTMEM_06b9;
      bank1_aa50(DAT_EXTMEM_05cf);
      *pcVar10 = cVar8;
    }
    if (DAT_EXTMEM_0b2c == '\0') {
      pbVar11 = &DAT_EXTMEM_05cf;
      bank1_aa2f(DAT_EXTMEM_05cf);
      if ((*pbVar11 < 0xc) << 7 < '\0') {
        bank1_aa43(*pbVar11 - 0xc);
        cVar3 = bank1_aae8();
        if (cVar3 != '\0') {
          puVar12 = &DAT_EXTMEM_06ba;
          bVar6 = DAT_EXTMEM_05cf;
          bank1_aa57(DAT_EXTMEM_05cf);
          *puVar12 = 1;
          puVar12 = &DAT_EXTMEM_06b4;
          common_0e14(bVar6,0x14);
          *puVar12 = 0x10;
          pbVar11 = puVar12 + 1;
          *pbVar11 = 0;
          bank1_aa74(bVar6);
          bVar6 = *pbVar11;
          pcVar10 = (char *)&DAT_EXTMEM_05cf;
          bank1_aa2f(DAT_EXTMEM_05cf);
          cVar3 = *pcVar10;
          cVar8 = BANK0_R5 + '\x01';
          while (cVar8 = cVar8 + -1, cVar8 != '\0') {
            bVar6 = bVar6 >> 1;
          }
          *pbVar11 = bVar6;
          bank1_aa17('\f' - cVar3);
          common_0dc7();
          common_0d76(3);
          common_0e08(pbVar11);
          pbVar13 = &DAT_EXTMEM_05cf;
          bVar2 = DAT_EXTMEM_05cf;
          bank1_aa18(DAT_EXTMEM_05cf);
          bVar6 = *pbVar13;
          pbVar11 = pbVar13;
          bank1_aa4d(bVar2);
          *pbVar13 = bVar6 | *pbVar11 << 5;
          pcVar14 = call_bank0_daf5;
          bank1_aa44(DAT_EXTMEM_05cf);
          common_0dc7();
          common_0d76(3);
          common_0e08(pcVar14);
        }
      }
    }
    bVar6 = DAT_EXTMEM_05cf;
    *(byte *)CONCAT11('\x06' - (((0x1a < DAT_EXTMEM_05cf) << 7) >> 7),DAT_EXTMEM_05cf - 0x1b) =
         DAT_EXTMEM_05ce;
    puVar12 = &DAT_EXTMEM_06a9;
    bank1_aa56(bVar6);
    *puVar12 = 1;
    DAT_EXTMEM_06e4 = DAT_EXTMEM_06e4 + 1;
    DAT_INTMEM_26 = DAT_INTMEM_26 + '\x01';
  } while (DAT_INTMEM_26 == '\0');
  bank1_8e27(7);
  pcVar10 = "ix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2";
  DAT_EXTMEM_06df = 8;
  common_267a(9);
  bank1_8e27(1);
  bank1_aad6();
  if (*pcVar10 != '\0') {
    bank1_ab67();
    common_267a();
  }
  cVar3 = '\x05';
  common_267a();
  if (cVar3 != '\0') {
    return;
  }
  cVar3 = '\x01';
  common_267a();
  if (cVar3 == '\0') {
    DAT_EXTMEM_c422 = DAT_EXTMEM_06b4;
    DAT_EXTMEM_c423 = DAT_EXTMEM_06b5;
    DAT_EXTMEM_c424 = DAT_EXTMEM_06c8;
    DAT_EXTMEM_c425 = DAT_EXTMEM_06c9;
    DAT_EXTMEM_c404 = 2;
    DAT_EXTMEM_c405 = 0;
    return;
  }
  return;
}



/* FUNCTION bank1_8e27 | CPU 0x8e27 | body 0x10d92 | file 0x10d96
 */

void bank1_8e27(undefined1 param_1)

{
  DAT_EXTMEM_06df = param_1;
  common_267a(9);
  return;
}



/* FUNCTION bank1_8e31 | CPU 0x8e31 | body 0x10d9c | file 0x10da0
 */

char bank1_8e31(void)

{
  byte bVar1;
  char cVar2;
  byte *pbVar3;
  undefined1 *puVar4;
  
  bVar1 = DAT_EXTMEM_e741;
  DAT_EXTMEM_e741 = bVar1 & 0xf8 | 3;
  bVar1 = DAT_EXTMEM_e741;
  DAT_EXTMEM_e741 = bVar1 & 199 | 0x28;
  bVar1 = DAT_EXTMEM_e742;
  DAT_EXTMEM_e742 = bVar1 & 0xfc | 3;
  bVar1 = DAT_EXTMEM_e741;
  DAT_EXTMEM_e741 = bVar1 & 0x3f | 0x80;
  bVar1 = DAT_EXTMEM_e742;
  DAT_EXTMEM_e742 = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_cc43;
  DAT_EXTMEM_cc43 = bVar1 & 0x1f | 0x80;
  pbVar3 = (byte *)0xc21f;
  bank1_c3c6();
  common_0c29(0xa0,0x49,0x28,2);
  bVar1 = bank1_c379();
  *pbVar3 = bVar1 | 0x40;
  bank1_c380(0xc2c5);
  bVar1 = DAT_EXTMEM_c2a1;
  DAT_EXTMEM_c2a1 = bVar1 & 0x9f | 0x60;
  bank1_c32e(0xc28c);
  bank1_c32e(0xc29c);
  bank1_c32e(0xc2ac);
  bVar1 = DAT_EXTMEM_c2bc;
  DAT_EXTMEM_c2bc = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c28c;
  DAT_EXTMEM_c28c = bVar1 & 0xfd;
  bank1_c387(0xc29c);
  bank1_c387(0xc2ac);
  bVar1 = DAT_EXTMEM_c2bc;
  DAT_EXTMEM_c2bc = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_c2c3;
  DAT_EXTMEM_c2c3 = bVar1 & 0xc3 | 0x1c;
  bVar1 = DAT_EXTMEM_c2c9;
  DAT_EXTMEM_c2c9 = bVar1 & 0x80 | 0x41;
  bank1_c363(0xc2a5);
  bank1_c33c(bank1_c2ca);
  bVar1 = DAT_EXTMEM_c287;
  DAT_EXTMEM_c287 = bVar1 & 0x1f | 0xe0;
  bank1_c380(0xc294);
  bank1_c38e(0xc2a2);
  bank1_c327(0xc2c5);
  bank1_c335(0xc293);
  pbVar3 = &DAT_EXTMEM_c2ce;
  bank1_c2f5();
  bVar1 = bank1_c35b(*pbVar3 & 0xe3 | 0x14);
  *pbVar3 = bVar1 | 0x40;
  bank1_c380(0xc345);
  bVar1 = DAT_EXTMEM_c321;
  DAT_EXTMEM_c321 = bVar1 & 0x9f | 0x60;
  bank1_c32e(0xc30c);
  bank1_c32e(0xc31c);
  bank1_c32e(0xc32c);
  bVar1 = DAT_EXTMEM_c33c;
  DAT_EXTMEM_c33c = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c30c;
  DAT_EXTMEM_c30c = bVar1 & 0xfd;
  bank1_c387(0xc31c);
  bank1_c387(0xc32c);
  bVar1 = DAT_EXTMEM_c33c;
  DAT_EXTMEM_c33c = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_c343;
  DAT_EXTMEM_c343 = bVar1 & 0xc3 | 0x1c;
  bVar1 = DAT_EXTMEM_c349;
  DAT_EXTMEM_c349 = bVar1 & 0x80 | 0x41;
  bank1_c363(0xc325);
  bank1_c33c(0xc34a);
  bVar1 = DAT_EXTMEM_c307;
  DAT_EXTMEM_c307 = bVar1 & 0x1f | 0xe0;
  bank1_c380(0xc314);
  bank1_c38e(0xc322);
  bank1_c327(0xc345);
  bank1_c335(0xc313);
  pbVar3 = &DAT_EXTMEM_c34e;
  bank1_c2f5();
  *pbVar3 = *pbVar3 & 0xe3 | 0x14;
  bVar1 = DAT_EXTMEM_c21d;
  DAT_EXTMEM_c21d = bVar1 & 0x3f | 0x80;
  DAT_EXTMEM_9316 = 0;
  DAT_EXTMEM_9317 = 0;
  DAT_EXTMEM_931a = 0;
  DAT_EXTMEM_931b = 0;
  DAT_EXTMEM_9322 = 0;
  DAT_EXTMEM_9323 = 0;
  bVar1 = DAT_EXTMEM_c290;
  DAT_EXTMEM_c290 = bVar1 & 0x9f;
  bVar1 = DAT_EXTMEM_c2a0;
  DAT_EXTMEM_c2a0 = bVar1 & 0x9f;
  bank1_c395(0xc282);
  bVar1 = DAT_EXTMEM_c292;
  DAT_EXTMEM_c292 = bVar1 & 0xe0 | 9;
  bank1_c395(0xc2a2);
  bank1_c39c(bank1_c290);
  bank1_c39c(bank1_c2a0);
  bank1_c3a3(0xc291);
  bank1_c3a3(0xc2a1);
  bVar1 = DAT_EXTMEM_c2db;
  DAT_EXTMEM_c2db = bVar1 & 0xe0 | 0x1b;
  bVar1 = DAT_EXTMEM_c284;
  DAT_EXTMEM_c284 = bVar1 & 0xf0 | 5;
  bank1_c316(0xc294);
  bank1_c31d(0xc285);
  bVar1 = DAT_EXTMEM_c295;
  DAT_EXTMEM_c295 = bVar1 & 0xf0 | 0xc;
  bank1_c31d(0xc2a5);
  bank1_c30f(0xc285);
  bank1_c31d(0xc296);
  bank1_c3aa(0xc2a7);
  bVar1 = DAT_EXTMEM_c28b;
  DAT_EXTMEM_c28b = bVar1 & 0xc0 | 10;
  bVar1 = DAT_EXTMEM_c284;
  DAT_EXTMEM_c284 = bVar1 & 0x8f | 0x40;
  bVar1 = DAT_EXTMEM_c2a4;
  DAT_EXTMEM_c2a4 = bVar1 & 0x8f;
  bVar1 = DAT_EXTMEM_c289;
  DAT_EXTMEM_c289 = bVar1 & 0xf | 0x90;
  bank1_c3b1(0xc299);
  bank1_c3b1(0xc2a9);
  bVar1 = DAT_EXTMEM_c282;
  DAT_EXTMEM_c282 = bVar1 & 0x1f | 0xa0;
  bVar1 = DAT_EXTMEM_c292;
  DAT_EXTMEM_c292 = bVar1 & 0x1f | 0x20;
  bank1_c3b8(0xc2c6);
  bank1_c3cd(0xc2cc);
  bVar1 = DAT_EXTMEM_c310;
  DAT_EXTMEM_c310 = bVar1 & 0x9f;
  bVar1 = DAT_EXTMEM_c320;
  DAT_EXTMEM_c320 = bVar1 & 0x9f;
  bank1_c395(0xc302);
  bVar1 = DAT_EXTMEM_c312;
  DAT_EXTMEM_c312 = bVar1 & 0xe0 | 9;
  bank1_c395(0xc322);
  bank1_c39c(0xc310);
  bank1_c39c(0xc320);
  bank1_c3a3(0xc311);
  bank1_c3a3(0xc321);
  bVar1 = DAT_EXTMEM_c35b;
  DAT_EXTMEM_c35b = bVar1 & 0xe0 | 0x1b;
  bVar1 = DAT_EXTMEM_c304;
  DAT_EXTMEM_c304 = bVar1 & 0xf0 | 5;
  bank1_c316(0xc314);
  bank1_c31d(0xc305);
  bVar1 = DAT_EXTMEM_c315;
  DAT_EXTMEM_c315 = bVar1 & 0xf0 | 0xc;
  bank1_c31d(0xc325);
  bank1_c30f(0xc305);
  bank1_c31d(bank1_c316);
  bank1_c3aa(bank1_c327);
  bVar1 = DAT_EXTMEM_c30b;
  DAT_EXTMEM_c30b = bVar1 & 0xc0 | 10;
  bVar1 = DAT_EXTMEM_c304;
  DAT_EXTMEM_c304 = bVar1 & 0x8f | 0x40;
  bVar1 = DAT_EXTMEM_c324;
  DAT_EXTMEM_c324 = bVar1 & 0x8f;
  bVar1 = DAT_EXTMEM_c309;
  DAT_EXTMEM_c309 = bVar1 & 0xf | 0x90;
  bank1_c3b1(0xc319);
  bank1_c3b1(0xc329);
  bVar1 = DAT_EXTMEM_c302;
  DAT_EXTMEM_c302 = bVar1 & 0x1f | 0xa0;
  bVar1 = DAT_EXTMEM_c312;
  DAT_EXTMEM_c312 = bVar1 & 0x1f | 0x20;
  bank1_c3b8(0xc346);
  cVar2 = bank1_c3cd(0xc34c);
  puVar4 = &DAT_EXTMEM_9310;
  DAT_EXTMEM_9310 = cVar2 + '\x01';
  bank1_c3d7(0x60);
  *puVar4 = 0xe3;
  puVar4[1] = 1;
  puVar4[2] = 0x60;
  DAT_EXTMEM_9318 = 1;
  DAT_EXTMEM_9319 = 0x60;
  puVar4 = &DAT_EXTMEM_931c;
  DAT_EXTMEM_931c = 0;
  bank1_c3d7(3);
  *puVar4 = 0xe0;
  puVar4[1] = 0;
  puVar4[2] = 0xe3;
  bank1_c335(bank1_c2a3);
  bank1_c335(0xc323);
  bank1_c3bf(bank1_c297);
  bVar1 = DAT_EXTMEM_c29a;
  DAT_EXTMEM_c29a = bVar1 & 0xf0 | 0xe;
  bank1_c3bf(0xc2a7);
  bVar1 = DAT_EXTMEM_c2ab;
  DAT_EXTMEM_c2ab = bVar1 & 0xc0;
  bank1_c3bf(0xc317);
  bVar1 = DAT_EXTMEM_c31a;
  DAT_EXTMEM_c31a = bVar1 & 0xf0 | 0xe;
  bank1_c3bf(bank1_c327);
  bVar1 = DAT_EXTMEM_c32b;
  DAT_EXTMEM_c32b = bVar1 & 0xc0;
  bank1_c3b8(0xc2aa);
  bVar1 = DAT_EXTMEM_c297;
  DAT_EXTMEM_c297 = bVar1 & 0xe0 | 0x10;
  bVar1 = DAT_EXTMEM_c293;
  DAT_EXTMEM_c293 = bVar1 & 0xfc | 1;
  bank1_c335(0xc283);
  bank1_c327(0xc2a6);
  bank1_c316(0xc2a4);
  bank1_c2f5(bank1_c2a3);
  bVar1 = DAT_EXTMEM_c29b;
  DAT_EXTMEM_c29b = bVar1 & 0xc0;
  bank1_c3b8(0xc32a);
  bVar1 = DAT_EXTMEM_c317;
  DAT_EXTMEM_c317 = bVar1 & 0xe0 | 0x10;
  bVar1 = DAT_EXTMEM_c313;
  DAT_EXTMEM_c313 = bVar1 & 0xfc | 1;
  bank1_c335(0xc303);
  bank1_c327(0xc326);
  bank1_c316(bank1_c324);
  bank1_c2f5(0xc323);
  bVar1 = DAT_EXTMEM_c31b;
  DAT_EXTMEM_c31b = bVar1 & 0xc0;
  bVar1 = DAT_EXTMEM_c8ff;
  if (4 < bVar1) {
    bVar1 = DAT_EXTMEM_c294;
    DAT_EXTMEM_c294 = bVar1 & 0xf0 | 6;
    bank1_c3aa(bank1_c297);
    bVar1 = DAT_EXTMEM_c314;
    DAT_EXTMEM_c314 = bVar1 & 0xf0 | 6;
    bank1_c3aa(0xc317);
  }
  bVar1 = DAT_EXTMEM_c8ff;
  cVar2 = bVar1 - 6;
  if (5 < bVar1) {
    bVar1 = DAT_EXTMEM_c283;
    DAT_EXTMEM_c283 = bVar1 & 0xf3;
    bank1_c38e(bank1_c287);
    bVar1 = DAT_EXTMEM_c303;
    DAT_EXTMEM_c303 = bVar1 & 0xf3;
    cVar2 = bank1_c38e(0xc307);
  }
  return cVar2;
}



