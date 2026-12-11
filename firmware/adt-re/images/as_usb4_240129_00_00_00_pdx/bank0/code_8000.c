/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_8000 | CPU 0x8000 | body 0x08000 | file 0x08004
 */

void bank0_8000(byte param_1,char param_2)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  char cVar6;
  byte bVar7;
  char *pcVar8;
  undefined1 *puVar9;
  undefined *puVar10;
  
  bank0_a014();
  if (param_2 != '\0') {
    return;
  }
  DAT_INTMEM_65 = 3;
  puVar1 = &DAT_INTMEM_64;
  DAT_INTMEM_64 = '\x01';
  DAT_INTMEM_63 = param_2;
  bank0_9924(4);
  bank0_e85c();
  if (param_2 != '\0') {
    return;
  }
  bank0_99ce();
  *puVar1 = 4;
  cVar5 = -1;
  bank0_9924(0xff);
  bank0_e85c();
  if (cVar5 != '\0') {
    return;
  }
  bank0_e7c9();
  if (cVar5 != '\0') {
    return;
  }
  bVar4 = DAT_EXTMEM_b223;
  if ((bVar4 & 9) != 0) {
    return;
  }
  DAT_INTMEM_25 = 0;
  DAT_INTMEM_26 = 0;
  do {
    if (DAT_INTMEM_26 == 0 && DAT_INTMEM_25 == 0) {
      uVar3 = 0xd0;
    }
    else {
      uVar3 = 0;
    }
    cVar5 = '\0';
    bank0_9925(uVar3,0);
    DAT_INTMEM_65 = 0xf;
    bank0_e85c();
    if (cVar5 != '\0') {
      return;
    }
    DAT_INTMEM_64 = DAT_INTMEM_64 + '\x01';
    if (DAT_INTMEM_64 == '\0') {
      DAT_INTMEM_63 = DAT_INTMEM_63 + '\x01';
    }
    DAT_INTMEM_26 = DAT_INTMEM_26 + 1;
    if (DAT_INTMEM_26 == 0) {
      DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
    }
    cVar5 = ((DAT_INTMEM_26 < 6) << 7) >> 7;
  } while ((DAT_INTMEM_25 < (byte)-cVar5) << 7 < '\0');
  DAT_INTMEM_65 = 3;
  DAT_INTMEM_63 = '\0';
  DAT_INTMEM_64 = '\x01';
  cVar6 = '\x06';
  bank0_9923(DAT_INTMEM_25 + cVar5,4);
  bank0_e85c();
  if (cVar6 != '\0') {
    return;
  }
  bank0_9932();
  cVar5 = bank0_99e8();
  if (cVar5 != '\0') {
    DAT_INTMEM_65 = 3;
    bank0_99d8();
    cVar5 = '\x10';
    bank0_9924(0,8);
    bank0_e85c();
    if (cVar5 != '\0') {
      return;
    }
    bank0_9908();
    bank0_e85c();
    if (cVar5 != '\0') {
      return;
    }
  }
  bank0_9932();
  pcVar8 = &DAT_EXTMEM_087a;
  common_0e14();
  if (*pcVar8 == '\0') {
    pcVar8 = &DAT_EXTMEM_0879;
    bank0_9998(DAT_EXTMEM_0864);
    if (*pcVar8 == '\0') {
      return;
    }
    cVar5 = '\x01';
    bank0_caf3();
    if (cVar5 != '\0') {
      return;
    }
    DAT_INTMEM_64 = DAT_INTMEM_64 + '\x01';
    if (DAT_INTMEM_64 == '\0') {
      DAT_INTMEM_63 = DAT_INTMEM_63 + '\x01';
    }
    cVar5 = '\x01';
    bank0_d4c7(0);
    if (cVar5 != '\0') {
      return;
    }
    DAT_INTMEM_65 = 0xc;
    bank0_9932();
    bank0_99ad(&UNK_CODE_0879);
    bVar4 = DAT_EXTMEM_8001;
    if ((bVar4 & 0xe) == 0) {
      cVar5 = '\0';
      bank0_9925(1,0);
      DAT_EXTMEM_086a = 1;
    }
    else {
      cVar5 = '\0';
      bank0_9925(0x11,0);
    }
    bank0_e85c();
    if (cVar5 != '\0') {
      return;
    }
  }
  else {
    bank0_99b1();
    cVar5 = '\x03';
    bank0_cf31();
    if (cVar5 != '\0') {
      return;
    }
    bVar4 = DAT_EXTMEM_8007;
    DAT_INTMEM_26 = bVar4 & 7;
    DAT_INTMEM_25 = '\0';
    bVar4 = DAT_EXTMEM_8007;
    DAT_EXTMEM_8007 = bVar4 & 0xf8;
    common_0dc7(0x8004);
    uVar2 = DAT_EXTMEM_0864;
    bank0_996f(&UNK_CODE_0885,DAT_EXTMEM_0864);
    common_0e08();
    common_0dc7(0x8008);
    bank0_996e(&UNK_CODE_0889);
    common_0e08();
    bVar4 = DAT_EXTMEM_8000;
    DAT_EXTMEM_8000 = bVar4 & 7;
    uVar3 = DAT_EXTMEM_8000;
    cVar5 = DAT_EXTMEM_8001;
    puVar9 = &DAT_EXTMEM_088d;
    bank0_996e();
    *puVar9 = uVar3;
    pcVar8 = puVar9 + 1;
    *pcVar8 = cVar5;
    if (DAT_INTMEM_26 != 0 || DAT_INTMEM_25 != '\0') {
      if ((DAT_INTMEM_26 != 4 || DAT_INTMEM_25 != '\0') &&
         (DAT_INTMEM_26 != 5 || DAT_INTMEM_25 != '\0')) {
        return;
      }
      bank0_994f(uVar2);
      bank0_9967(*pcVar8);
      bank0_99d0();
      bank0_9a57();
      bank0_9926();
      bank0_e85c();
      if (cVar5 != '\0') {
        return;
      }
      bank0_e690();
      bank0_9932();
      puVar10 = &UNK_CODE_0885;
      common_0e14();
      common_0dc7();
      common_0e08(puVar10,param_1 | 1);
      DAT_INTMEM_65 = 0xf;
      DAT_INTMEM_63 = BANK0_R6;
      DAT_INTMEM_64 = BANK0_R7;
      cVar5 = '\0';
      bank0_9926(1,0xd0,0);
      bank0_e85c();
      if (cVar5 != '\0') {
        return;
      }
    }
    bank0_9932();
    pcVar8 = &DAT_EXTMEM_088d;
    common_0e14();
    DAT_INTMEM_27 = *pcVar8;
    if (pcVar8[1] == '\0' && DAT_INTMEM_27 == '\0') {
      DAT_INTMEM_28 = 2;
      DAT_INTMEM_27 = '\0';
    }
    else {
      DAT_INTMEM_28 = pcVar8[1] + 1;
      if (DAT_INTMEM_28 == 0) {
        DAT_INTMEM_27 = DAT_INTMEM_27 + '\x01';
      }
    }
    cVar5 = '\0';
    bank0_e67d();
    common_0dc7(&UNK_CODE_086d);
    bank0_9932();
    common_0e14(&UNK_CODE_0885);
    common_0de0();
    common_0ce1();
    common_0e08(&UNK_CODE_086d);
    DAT_INTMEM_25 = 0;
    DAT_INTMEM_26 = 0;
    while (bVar4 = DAT_INTMEM_27 - (((DAT_INTMEM_26 < DAT_INTMEM_28) << 7) >> 7),
          DAT_INTMEM_25 < bVar4) {
      bank0_e838();
      if (cVar5 != '\0') {
        return;
      }
      bank0_9926(0x10,0,0,0);
      bank0_839c();
      cVar5 = '\0';
      bank0_9924(0);
      bank0_839c();
      bank0_9932();
      cVar6 = bank0_9a16(&UNK_CODE_088d);
      if (cVar6 == '\0' && cVar5 == '\0') {
        bank0_9924(0,0);
        DAT_EXTMEM_086a = 1;
      }
      else {
        bank0_9926(0,0,DAT_INTMEM_25,DAT_INTMEM_26);
      }
      bank0_83b9();
      cVar5 = (byte)-(((DAT_INTMEM_26 < 2) << 7) >> 7) <= DAT_INTMEM_25;
      bank0_9926(0,0,0);
      bank0_83b9();
      DAT_INTMEM_26 = DAT_INTMEM_26 + 1;
      if (DAT_INTMEM_26 == 0) {
        DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
      }
    }
    DAT_INTMEM_65 = 8;
    bank0_9932(DAT_INTMEM_25 - bVar4);
    bank0_99ad(&UNK_CODE_087a);
    DAT_EXTMEM_b220 = 0x80;
    DAT_EXTMEM_b221 = 0;
    bank0_e85c();
    if (cVar5 != '\0') {
      return;
    }
  }
  bank0_9a74();
  cVar5 = '@';
  bank0_cf31();
  if (cVar5 != '\0') {
    return;
  }
  puVar9 = &DAT_EXTMEM_0890;
  uVar3 = DAT_EXTMEM_0864;
  bank0_99e2(DAT_EXTMEM_0864);
  bVar4 = 0;
  cVar5 = BANK0_R7 + '\x01';
  DAT_INTMEM_26 = 4;
  while (cVar5 = cVar5 + -1, cVar5 != '\0') {
    bVar4 = bVar4 << 1 | DAT_INTMEM_26 >> 7;
    DAT_INTMEM_26 = DAT_INTMEM_26 << 1;
  }
  puVar10 = &UNK_EXTMEM_b230;
  DAT_INTMEM_25 = bVar4;
  bank0_99f0(*puVar9);
  puVar10[1] = 0;
  bank0_99f0(0xb234);
  cVar5 = '\x02';
  bVar7 = DAT_INTMEM_26;
  do {
    bVar7 = bVar7 >> 1 | bVar4 << 7;
    cVar5 = cVar5 + -1;
    bVar4 = bVar4 >> 1;
  } while (cVar5 != '\0');
  DAT_EXTMEM_b236 = bVar7;
  bank0_99f0(0xb240);
  bVar4 = DAT_INTMEM_26 * '\x02';
  cVar5 = '\x02';
  bVar7 = DAT_INTMEM_25 << 1 | CARRY1(DAT_INTMEM_26,DAT_INTMEM_26);
  do {
    bVar4 = bVar4 >> 1 | bVar7 << 7;
    cVar5 = cVar5 + -1;
    bVar7 = bVar7 >> 1;
  } while (cVar5 != '\0');
  DAT_EXTMEM_b242 = bVar4;
  bank0_99f0(0xb244);
  bVar4 = DAT_INTMEM_25;
  bVar7 = DAT_INTMEM_26;
  common_0c40(0,3);
  cVar5 = '\x02';
  do {
    bVar7 = bVar7 >> 1 | bVar4 << 7;
    cVar5 = cVar5 + -1;
    bVar4 = bVar4 >> 1;
  } while (cVar5 != '\0');
  DAT_EXTMEM_b246 = bVar7;
  puVar9 = &DAT_EXTMEM_0872;
  bank0_9a7b(uVar3);
  *puVar9 = 2;
  return;
}



/* FUNCTION bank0_839c | CPU 0x839c | body 0x0839c | file 0x083a0
 */

void bank0_839c(undefined1 param_1,undefined1 param_2,char param_3,byte param_4)

{
  bank0_e841();
  common_0dc7(&UNK_CODE_086d);
  common_0e08(&UNK_CODE_086d,param_1,param_2,param_3 - (((0xfb < param_4) << 7) >> 7),param_4 + 4);
  return;
}



/* FUNCTION bank0_83b9 | CPU 0x83b9 | body 0x083b9 | file 0x083bd
 */

void bank0_83b9(undefined1 param_1,undefined1 param_2,char param_3,byte param_4)

{
  bank0_e841();
  common_0dc7(&UNK_CODE_086d);
  common_0e08(&UNK_CODE_086d,param_1,param_2,param_3 - (((0xfb < param_4) << 7) >> 7),param_4 + 4);
  return;
}



/* FUNCTION bank0_83d6 | CPU 0x83d6 | body 0x083d6 | file 0x083da
 */

void bank0_83d6(undefined1 param_1,char param_2)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  undefined *puVar5;
  byte *pbVar6;
  
  cVar2 = DAT_EXTMEM_e40f;
  if (cVar2 < '\0') {
    return;
  }
  bVar3 = DAT_EXTMEM_e40f;
  if ((bVar3 >> 5 & 1) != 0) {
    return;
  }
  puVar5 = &UNK_CODE_0aed;
  uVar1 = DAT_EXTMEM_0aed;
  bank0_96a2();
  bank0_96af();
  DAT_EXTMEM_0aee = (byte)puVar5[1] >> 4 & 7;
  DAT_EXTMEM_0ad2 = *(byte *)(CONCAT11(param_1,param_2) + 1) >> 1 & 7;
  pbVar6 = &DAT_EXTMEM_0ad2;
  bank0_96af();
  DAT_EXTMEM_0ad1 = *pbVar6 & 0x1f;
  DAT_EXTMEM_0af6 = *(byte *)CONCAT11(param_1,param_2) >> 6;
  bank0_954a();
  cVar2 = bank0_95ba();
  if (DAT_EXTMEM_0af4 != '\0') {
    return;
  }
  if (cVar2 != '\0') {
    bank0_9538(uVar1);
    bank0_95b9();
    bVar3 = bank0_9685();
    bVar3 = bVar3 & 1;
    uVar4 = bank0_96d1();
    pbVar6 = (byte *)CONCAT11(uVar1,uVar4);
    if ((param_2 != '\0') && (cVar2 = ((*pbVar6 < 0x1b) << 7) >> 7, (byte)-cVar2 <= bVar3)) {
      cVar2 = bank0_9584(bVar3 + cVar2);
      *pbVar6 = cVar2 - 1;
      goto LAB_CODE_8703;
    }
    goto LAB_CODE_8712;
  }
  if (DAT_EXTMEM_0aee == 0) {
    for (pbVar6 = BYTE_ARRAY_CODE_8502; (*pbVar6 != 0 || (pbVar6[1] != 0)); pbVar6 = pbVar6 + 3) {
      if (pbVar6[2] == DAT_EXTMEM_0ad1) goto LAB_CODE_0e42;
    }
    pbVar6 = pbVar6 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)pbVar6)();
    return;
  }
  pbVar6 = &UNK_CODE_0ad1;
  if (DAT_EXTMEM_0ad1 == 1) {
    cVar2 = bank0_8744(0xfa,0x25);
    if ((cVar2 == '\x02') || (cVar2 == '\x03')) {
      bVar3 = bank0_96e1(0x80);
      *pbVar6 = bVar3 | 4;
    }
    pbVar6 = (byte *)&DAT_EXTMEM_0ae9;
    if ((((DAT_EXTMEM_0ae9 == '\x01') || (DAT_EXTMEM_0ae9 == '\x05')) || (DAT_EXTMEM_0ae9 == '\x03')
        ) || (DAT_EXTMEM_0ae9 == '\x06')) {
      bank0_e864();
      bank0_ab84();
      DAT_EXTMEM_0ae9 = '\x02';
      bank0_ac63();
      goto LAB_CODE_8703;
    }
LAB_CODE_84e4:
    bank0_8732(7,0x26);
    if (*pbVar6 == 5) {
      bank0_9d67();
LAB_CODE_8703:
      bank0_968d();
      if (DAT_EXTMEM_0ae3 == '\0') {
        return;
      }
      bank0_e14d();
      return;
    }
  }
  else {
    if (DAT_EXTMEM_0ad1 == 3) {
      bank0_dbda();
      goto LAB_CODE_8703;
    }
    if (5 < DAT_EXTMEM_0ad1 - 2) {
      if (DAT_EXTMEM_0ad1 != 8) {
        if (DAT_EXTMEM_0ad1 != 0xf) goto LAB_CODE_8712;
        common_54e9(0xf4,0x25,0xff);
        bank0_9c07();
        goto LAB_CODE_8703;
      }
      goto LAB_CODE_84e4;
    }
  }
  bank0_95fc();
LAB_CODE_8712:
  if (DAT_EXTMEM_0af6 == 1) {
    bank0_dc87(0,4);
  }
  else {
    bank0_9632();
    bank0_962b();
  }
  bank0_95b2();
  bank0_e14d();
  bank0_968d();
  return;
}



/* FUNCTION bank0_8732 | CPU 0x8732 | body 0x08732 | file 0x08736
 */

void bank0_8732(void)

{
  common_54e9(0xff);
  return;
}



/* FUNCTION bank0_873b | CPU 0x873b | body 0x0873b | file 0x0873f
 */

void bank0_873b(void)

{
  common_54e9(0xff);
  return;
}



/* FUNCTION bank0_8744 | CPU 0x8744 | body 0x08744 | file 0x08748
 */

undefined1 bank0_8744(void)

{
  common_54e9(0xff);
  return DAT_EXTMEM_0af6;
}



/* FUNCTION bank0_874e | CPU 0x874e | body 0x0874e | file 0x08752
 */

char bank0_874e(void)

{
  undefined1 uVar1;
  char cVar2;
  byte *pbVar3;
  undefined1 *puVar4;
  
  puVar4 = (undefined1 *)0xb17;
  if (DAT_EXTMEM_0b17 == '\x02') {
    cVar2 = bank0_a62e();
    if (cVar2 == '\x02') {
      bank0_a5ff();
      *puVar4 = 0x79;
      puVar4[1] = 0x59;
      bank0_8a53(0xbe);
      DAT_EXTMEM_9e02 = 0x79;
    }
    else {
      cVar2 = bank0_a628();
      if (cVar2 == '\0') {
        uVar1 = 0x20;
      }
      else {
        uVar1 = 0x55;
      }
      bank0_8a3a(0,uVar1);
      cVar2 = bank0_a62e();
      if (cVar2 != '\0') {
        DAT_EXTMEM_9e02 = 0x55;
      }
      cVar2 = bank0_a62e();
      if (cVar2 == '\0') {
        bank0_a662();
      }
    }
    puVar4 = (undefined1 *)0xb12;
    if ((DAT_EXTMEM_0b12 >> 1 & 1) != 1) goto LAB_CODE_8a29;
    bank0_a605();
    bank0_8a5e();
LAB_CODE_895c:
    bank0_a60c(0x59,2);
    *puVar4 = 0x12;
    bank0_a610(1);
    *puVar4 = 0;
    bank0_a60c(0x59,0xd);
    *puVar4 = 0;
    bank0_a60c(0x59,0xe);
    *puVar4 = 0x11;
    bank0_a60c(0x59,0xf);
    *puVar4 = 0;
    bank0_a60c(0x59,0x10);
    *puVar4 = 0;
  }
  else {
    if (DAT_EXTMEM_0b17 == '\x03') {
      for (pbVar3 = BYTE_ARRAY_CODE_880f; (*pbVar3 != 0 || (pbVar3[1] != 0)); pbVar3 = pbVar3 + 3) {
        if (pbVar3[2] == DAT_EXTMEM_0b16) goto LAB_CODE_0e42;
      }
      pbVar3 = pbVar3 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      cVar2 = (**(code **)pbVar3)();
      return cVar2;
    }
    if (DAT_EXTMEM_0b17 == '\x06') {
      bank0_a5ff();
      *puVar4 = 10;
      puVar4[1] = 0x59;
      bank0_8a6a(0xb4);
    }
    else {
      if (DAT_EXTMEM_0b17 == '\a') {
        cVar2 = bank0_a62e();
        if (cVar2 == '\x02') {
          return '\x02';
        }
        cVar2 = bank0_a628();
        if (cVar2 == '\0') {
          uVar1 = 0x55;
        }
        else {
          uVar1 = 0x20;
        }
        bank0_8a3a(0,uVar1);
        DAT_EXTMEM_9e01 = 7;
        cVar2 = bank0_a62e();
        if (cVar2 == '\0') {
          DAT_EXTMEM_9e02 = 0x55;
        }
        cVar2 = bank0_a62e();
        if (cVar2 == '\x01') {
          bank0_a662();
        }
        if ((DAT_EXTMEM_0b12 >> 1 & 1) != 1) goto LAB_CODE_8a29;
        bank0_a605();
        bank0_8a5e();
        puVar4 = &DAT_EXTMEM_9e01;
        DAT_EXTMEM_9e01 = 7;
        goto LAB_CODE_895c;
      }
      if (DAT_EXTMEM_0b17 == '\x0f') {
        bank0_a5ff();
        *puVar4 = 0xac;
        puVar4[1] = 0x5a;
        bank0_8a6a(0x90);
        if (DAT_EXTMEM_0b12 != 0) {
          bank0_a619(0x5a,0x1a,DAT_EXTMEM_0b64);
          bank0_a61d(1,DAT_EXTMEM_0b65);
          bank0_a61d(2,DAT_EXTMEM_0b66);
          bank0_a61d(3,DAT_EXTMEM_0b67);
          bank0_a61d(4,DAT_EXTMEM_0b68);
          bank0_a61d(5,DAT_EXTMEM_0b69);
          bank0_a61d(6,DAT_EXTMEM_0b6a);
          bank0_a61d(7,DAT_EXTMEM_0b6b);
          bank0_a619(0x5b,0x70,DAT_EXTMEM_0b13);
        }
        goto LAB_CODE_8a29;
      }
      if (DAT_EXTMEM_0b17 + -1 != '\0') {
        return DAT_EXTMEM_0b17 + -1;
      }
      bank0_a605();
      *puVar4 = 0x12;
      puVar4[1] = 4;
      bank0_8a53(0x4b);
      cVar2 = bank0_a62e();
      if (cVar2 == '\x02') {
        DAT_EXTMEM_9e02 = 0x20;
        DAT_EXTMEM_9e03 = 3;
        DAT_EXTMEM_9e07 = 9;
      }
    }
    if ((DAT_EXTMEM_0b12 >> 1 & 1) == 1) {
      puVar4 = &DAT_EXTMEM_0b12;
      bank0_a60e(0,4);
      *puVar4 = 0x11;
    }
  }
LAB_CODE_8a29:
  if (DAT_EXTMEM_0b2a == '\0') {
    DAT_EXTMEM_0b5c = 1;
  }
  return DAT_EXTMEM_0ab3;
}



/* FUNCTION bank0_8a3a | CPU 0x8a3a | body 0x08a3a | file 0x08a3e
 */

void bank0_8a3a(undefined1 param_1,undefined1 param_2)

{
  DAT_EXTMEM_0b25 = 0x5a;
  DAT_EXTMEM_0b26 = 0x37;
  DAT_EXTMEM_0b23 = param_1;
  DAT_EXTMEM_0b24 = param_2;
  bank0_b2ec();
  DAT_EXTMEM_0ab3 = param_2;
  return;
}



/* FUNCTION bank0_8a53 | CPU 0x8a53 | body 0x08a53 | file 0x08a57
 */

void bank0_8a53(undefined1 param_1,short param_2,undefined1 param_3)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  bank0_b2ec();
  DAT_EXTMEM_0ab3 = param_3;
  return;
}



/* FUNCTION bank0_8a5e | CPU 0x8a5e | body 0x08a5e | file 0x08a62
 */

void bank0_8a5e(undefined1 *param_1,undefined1 param_2)

{
  *param_1 = 0x12;
  bank0_b2ec();
  DAT_EXTMEM_0ab3 = param_2;
  return;
}



/* FUNCTION bank0_8a6a | CPU 0x8a6a | body 0x08a6a | file 0x08a6e
 */

void bank0_8a6a(undefined1 param_1,short param_2,undefined1 param_3)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  bank0_b2ec();
  DAT_EXTMEM_0ab3 = param_3;
  return;
}



/* FUNCTION bank0_8a75 | CPU 0x8a75 | body 0x08a75 | file 0x08a79
 */

void bank0_8a75(byte param_1)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  byte *pbVar6;
  undefined1 *puVar7;
  
  DAT_EXTMEM_0acd = param_1;
  common_54e9(0x1a,0x4e,0xff);
  bVar2 = DAT_EXTMEM_c8ff;
  if (bVar2 < 6) {
    DAT_EXTMEM_0ad0 = 10;
    uVar1 = 0x22;
  }
  else {
    DAT_EXTMEM_0ad0 = 0xb;
    bank0_bc92(0xcc37);
    bank0_bc92(0xcc36);
    bVar2 = DAT_EXTMEM_cc3a;
    DAT_EXTMEM_cc3a = bVar2 & 0xf7 | 8;
    uVar1 = 0x26;
  }
  common_54e9(uVar1,0x4e,0xff);
  if ((DAT_EXTMEM_0acd < 3) << 7 < '\0') {
    bank0_dced(DAT_EXTMEM_0acd - 3,0xff);
    bVar2 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar2 & 0xef;
    bank0_e6c9();
    bank0_bc92(0xca81);
    bVar2 = DAT_EXTMEM_e710;
    DAT_EXTMEM_0acf = bVar2 & 0x1f;
    pbVar6 = &DAT_EXTMEM_0acf;
    bVar2 = bank0_bce5();
    *pbVar6 = bVar2 | 0x1f;
    bVar2 = DAT_EXTMEM_ca06;
    DAT_EXTMEM_0ace = bVar2 >> 5;
    pbVar6 = &DAT_EXTMEM_0ace;
    bVar2 = bank0_bcf3();
    *pbVar6 = bVar2 | 0x80;
    bVar2 = DAT_EXTMEM_0ad0;
    if ((DAT_EXTMEM_0ad0 & 1) != 0) {
      bank0_set_xdata_bit5_bcb7(0xe40b);
      bank0_set_xdata_bit5_bcb7(0xc698);
      bank0_bcce();
      bank0_bc92(0xcac4);
      DAT_EXTMEM_e751 = 1;
      bank0_bcfa(0xe313);
      bank0_bc88(0xe413);
    }
    puVar7 = &DAT_EXTMEM_0acd;
    if (DAT_EXTMEM_0acd == 2) {
      if ((bVar2 >> 1 & 1) != 0) {
        uVar1 = bank0_bcec();
        *puVar7 = uVar1;
        bank0_bc88(0xcc3e);
        bVar2 = DAT_EXTMEM_e717;
        DAT_EXTMEM_e717 = bVar2 & 0xfe;
      }
      bank0_8d59(0x2a,0x4e);
      common_0c29(1,0x1f,1,2);
      if ((DAT_EXTMEM_0ad0 >> 1 & 1) != 0) {
        bank0_bc7c();
      }
    }
    else if (DAT_EXTMEM_0acd == 1) {
      if ((DAT_EXTMEM_0ad0 >> 1 & 1) != 0) {
        bank0_bcdd();
      }
      bank0_8d59(0x2f,0x4e);
      DAT_EXTMEM_92e0 = 1;
      if ((DAT_EXTMEM_0ad0 >> 1 & 1) != 0) {
        bank0_bcce(0xcc3b);
        bank0_set_xdata_bit2_bcbe(0xcc37);
      }
    }
    else {
      common_54e9(0x34,0x4e,0xff);
      bank0_e6c9();
      DAT_EXTMEM_91d0 = 1;
    }
    bank0_e736(0,0x27,2);
    DAT_EXTMEM_0b60 = '\x01';
    common_54e9(0x39,0x4e,0xff);
    cVar3 = bank0_bd01();
    if ((cVar3 != '\0') && ((DAT_EXTMEM_0ad0 >> 3 & 1) != 0)) {
      common_54e9(0x41,0x4e,0xff);
      bank0_bc88(0xcc3f);
      bank0_set_xdata_bit2_bcbe();
      bank0_bcc5();
      bank0_bcfa(0xcc3d);
    }
    while (cVar3 = bank0_bd01(), cVar3 != '\0') {
      bVar2 = DAT_EXTMEM_c80a;
      if ((bVar2 >> 6 & 1) != 0) {
        bank0_afc2();
      }
      if (((DAT_EXTMEM_0b28 == '\0') && (bVar2 = DAT_EXTMEM_cc33, (bVar2 >> 2 & 1) == 1)) ||
         (DAT_EXTMEM_0b60 == '\0')) break;
    }
    common_54e9(0x49,0x4e,0xff);
    if (((DAT_EXTMEM_0ad0 >> 3 & 1) != 0) && (cVar3 = DAT_EXTMEM_cc3d, cVar3 < '\0')) {
      bank0_cfda();
    }
    bVar2 = DAT_EXTMEM_0ad0;
    if ((DAT_EXTMEM_0ad0 & 1) != 0) {
      bVar5 = DAT_EXTMEM_cac4;
      DAT_EXTMEM_cac4 = bVar5 & 0xfe;
      bVar5 = DAT_EXTMEM_e40b;
      DAT_EXTMEM_e40b = bVar5 & 0xdf;
      bank0_bcc5(0xc698);
      bVar5 = DAT_EXTMEM_e313;
      DAT_EXTMEM_e313 = bVar5 & 0x7f;
      bVar5 = DAT_EXTMEM_e413;
      DAT_EXTMEM_e413 = bVar5 & 0xfd;
    }
    bVar5 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar5 & 0xef | 0x10;
    pbVar6 = &DAT_EXTMEM_0acf;
    bVar5 = DAT_EXTMEM_0acf;
    bVar4 = bank0_bce5();
    *pbVar6 = bVar5 | bVar4;
    pbVar6 = &DAT_EXTMEM_0ace;
    bVar5 = DAT_EXTMEM_0ace << 5;
    bVar4 = bank0_bcf3();
    *pbVar6 = bVar4 | bVar5;
    bVar5 = DAT_EXTMEM_ca81;
    DAT_EXTMEM_ca81 = bVar5 & 0xfe;
    pbVar6 = &DAT_EXTMEM_0acd;
    if (DAT_EXTMEM_0acd == 2) {
      if ((bVar2 >> 1 & 1) != 0) {
        bVar2 = bank0_bcec();
        *pbVar6 = bVar2 | 3;
        bank0_bc92(pbVar6 + 1);
        bank0_bcd5();
        bank0_bca8();
      }
      call_bank1_e0c1(0);
      uVar1 = 1;
      if ((DAT_EXTMEM_0a2a >> 1 & 1) != 0) {
        uVar1 = 2;
      }
    }
    else if (DAT_EXTMEM_0acd == 1) {
      if ((DAT_EXTMEM_0ad0 >> 1 & 1) != 0) {
        do {
          do {
            bVar2 = DAT_EXTMEM_cd4e;
          } while ((bVar2 & 1) == 0);
          bVar2 = DAT_EXTMEM_cd4e;
        } while ((bVar2 & 2) == 0);
        do {
          bVar2 = DAT_EXTMEM_e712;
          if ((bVar2 & 1) == 1) break;
          bVar2 = DAT_EXTMEM_e712;
        } while ((bVar2 & 2) == 0);
        bVar2 = DAT_EXTMEM_cc3b;
        DAT_EXTMEM_cc3b = bVar2 & 0xbf;
        bank0_e736(0,0x13,2);
        bVar2 = DAT_EXTMEM_cc37;
        DAT_EXTMEM_cc37 = bVar2 & 0xfb;
        bank0_bc88(0xcc3b);
      }
      uVar1 = 4;
    }
    else {
      uVar1 = 4;
    }
    bank0_dced(uVar1);
    if (DAT_EXTMEM_0b60 == '\0') {
      bVar2 = DAT_EXTMEM_0acd;
      if (DAT_EXTMEM_0acd == 0) {
        bank0_bc88(0xcc3e);
        bank0_bc8f();
        bVar5 = DAT_EXTMEM_cc36;
        DAT_EXTMEM_cc36 = bVar5 & 0xdf;
      }
      bank0_set_xdata_bit5_bcb7(0x92c4);
      if (bVar2 == 0) {
        bank0_bcd5();
        bank0_set_xdata_bit5_bcb7(0xcc36);
      }
      bVar2 = DAT_EXTMEM_92c4;
      DAT_EXTMEM_92c4 = bVar2 & 0xdf;
      bank0_a3d7();
    }
    DAT_EXTMEM_0b60 = 0;
    if ((DAT_EXTMEM_0b28 == '\0') && (bVar2 = DAT_EXTMEM_cc33, (bVar2 >> 2 & 1) != 0)) {
      DAT_EXTMEM_cc33 = 4;
      bank0_c8a3();
    }
    common_54e9(0x4f,0x4e,0xff);
  }
  return;
}



/* FUNCTION bank0_8d59 | CPU 0x8d59 | body 0x08d59 | file 0x08d5d
 */

void bank0_8d59(void)

{
  common_54e9(0xff);
  bank0_e6c9();
  return;
}



/* FUNCTION bank0_8d62 | CPU 0x8d62 | body 0x08d62 | file 0x08d66
 */

void bank0_8d62(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined *puVar5;
  
  DAT_EXTMEM_0a24 = 3;
  DAT_EXTMEM_0a25 = 1;
  DAT_EXTMEM_0a26 = 1;
  DAT_EXTMEM_0a27 = 3;
  DAT_EXTMEM_0a28 = 1;
  DAT_EXTMEM_0a86 = '\0';
  DAT_INTMEM_22 = 0;
LAB_CODE_8d7d:
  DAT_EXTMEM_0213 = 1;
  bVar1 = DAT_INTMEM_22;
  bank0_e888();
  if ((bVar1 != 0) && (DAT_EXTMEM_707e == -0x5b)) {
    DAT_INTMEM_21 = '\x04';
    DAT_INTMEM_23 = '\0';
    do {
      cVar2 = bank0_da43(0);
      DAT_INTMEM_23 = cVar2 + DAT_INTMEM_23;
      DAT_INTMEM_21 = DAT_INTMEM_21 + '\x01';
    } while (DAT_INTMEM_21 != '\x7f');
    if (DAT_EXTMEM_707f == DAT_INTMEM_23) {
      DAT_EXTMEM_0a86 = '\x01';
      if (DAT_EXTMEM_7004 == -1) goto LAB_CODE_8de6;
      DAT_INTMEM_21 = 0;
      do {
        bank0_da60();
        cVar2 = bank0_da6a();
      } while (cVar2 != ' ');
      DAT_INTMEM_21 = 0;
      do {
        cVar2 = bank0_da41();
        if (cVar2 == -1) break;
        uVar3 = bank0_da41();
        bank0_da60(uVar3);
        cVar2 = bank0_da57();
      } while (cVar2 != ' ');
LAB_CODE_8de6:
      if (DAT_EXTMEM_702c != -1) {
        DAT_INTMEM_21 = 0;
        do {
          bank0_da74();
          cVar2 = bank0_da6a();
        } while (cVar2 != ' ');
        DAT_INTMEM_21 = 0;
        do {
          cVar2 = bank0_da43(0x2c);
          if (cVar2 == -1) break;
          uVar3 = bank0_da43(0x2c);
          bank0_da74(uVar3);
          cVar2 = bank0_da57();
        } while (cVar2 != ' ');
      }
      DAT_INTMEM_21 = 0;
      do {
        cVar2 = bank0_da43(0x54);
        if (cVar2 == -1) break;
        uVar3 = bank0_da43(0x54);
        *(undefined1 *)CONCAT11('\n' - (((0x93 < DAT_INTMEM_21) << 7) >> 7),DAT_INTMEM_21 + 0x6c) =
             uVar3;
        if (DAT_INTMEM_21 == 5) {
          DAT_EXTMEM_0a71 = DAT_EXTMEM_0a71 & 0xf;
        }
        DAT_INTMEM_21 = DAT_INTMEM_21 + 1;
      } while (DAT_INTMEM_21 != 6);
      if ((DAT_EXTMEM_705c != -1) || (DAT_EXTMEM_705d != -1)) {
        DAT_EXTMEM_0a72 = DAT_EXTMEM_705c;
        DAT_EXTMEM_0a73 = DAT_EXTMEM_705d;
      }
      if ((DAT_EXTMEM_705e == -1) && (DAT_EXTMEM_705f == -1)) {
        DAT_EXTMEM_0a74 = DAT_EXTMEM_0a87;
        DAT_EXTMEM_0a75 = DAT_EXTMEM_0a88;
      }
      else {
        DAT_EXTMEM_0a74 = DAT_EXTMEM_705e;
        DAT_EXTMEM_0a75 = DAT_EXTMEM_705f;
      }
      puVar5 = &UNK_CODE_0a75;
      DAT_INTMEM_21 = '\0';
      do {
        cVar2 = bank0_da43(0x60);
        uVar3 = (undefined1)((ushort)puVar5 >> 8);
        if (cVar2 == -1) break;
        uVar4 = bank0_da43(0x60);
        puVar5 = (undefined *)CONCAT11(uVar3,DAT_INTMEM_21 + 'v');
        cVar2 = bank0_da57(puVar5,uVar4);
      } while (cVar2 != '\x04');
      DAT_INTMEM_21 = '\0';
      do {
        uVar3 = (undefined1)((ushort)puVar5 >> 8);
        cVar2 = bank0_da43(100);
        if (cVar2 == -1) break;
        uVar4 = bank0_da43(100);
        puVar5 = (undefined *)CONCAT11(uVar3,DAT_INTMEM_21 + 'z');
        cVar2 = bank0_da57(puVar5,uVar4);
      } while (cVar2 != '\x02');
      if (DAT_EXTMEM_7066 != -1) {
        DAT_EXTMEM_0a7c = DAT_EXTMEM_7066;
      }
      if ((DAT_EXTMEM_706c != -1) || (DAT_EXTMEM_706d != -1)) {
        DAT_EXTMEM_0a7d = DAT_EXTMEM_706c;
        DAT_EXTMEM_0a7e = DAT_EXTMEM_706d;
      }
      if ((DAT_EXTMEM_706e == -1) && (DAT_EXTMEM_706f == -1)) {
        DAT_EXTMEM_0a7f = DAT_EXTMEM_0a87;
        DAT_EXTMEM_0a80 = DAT_EXTMEM_0a88;
      }
      else {
        DAT_EXTMEM_0a7f = DAT_EXTMEM_706e;
        DAT_EXTMEM_0a80 = DAT_EXTMEM_706f;
      }
      if (DAT_EXTMEM_7070 != -1) {
        DAT_EXTMEM_0a81 = DAT_EXTMEM_7070;
      }
      if ((DAT_EXTMEM_7074 != -1) || (DAT_EXTMEM_7075 != -1)) {
        DAT_EXTMEM_0a82 = DAT_EXTMEM_7074;
        DAT_EXTMEM_0a83 = DAT_EXTMEM_7075;
      }
      if ((DAT_EXTMEM_7076 == -1) && (DAT_EXTMEM_7077 == -1)) {
        DAT_EXTMEM_0a84 = DAT_EXTMEM_0a87;
        DAT_EXTMEM_0a85 = DAT_EXTMEM_0a88;
      }
      else {
        DAT_EXTMEM_0a84 = DAT_EXTMEM_7076;
        DAT_EXTMEM_0a85 = DAT_EXTMEM_7077;
      }
      DAT_EXTMEM_0a24 = DAT_EXTMEM_7059 >> 4 & 3;
      DAT_EXTMEM_0a25 = DAT_EXTMEM_7059 >> 6 & 1;
      DAT_EXTMEM_0a26 = DAT_EXTMEM_7059 >> 7;
      DAT_EXTMEM_0a27 = DAT_EXTMEM_705a & 3;
      DAT_EXTMEM_0a28 = DAT_EXTMEM_705a >> 2 & 1;
      DAT_EXTMEM_07f7 = DAT_EXTMEM_07f7 | 4;
LAB_CODE_8fcc:
      bVar1 = DAT_EXTMEM_e795;
      if ((bVar1 >> 1 & 1) == 1) {
        DAT_EXTMEM_0a29 = 4;
      }
      else {
        DAT_EXTMEM_0a29 = 0x85;
        DAT_EXTMEM_0a2b = 2;
      }
      bVar1 = DAT_EXTMEM_e795;
      if ((bVar1 >> 5 & 1) != 1) {
        DAT_EXTMEM_0a29 = 4;
      }
      bank0_bbec();
      if (DAT_EXTMEM_0a86 == '\x01') {
        call_bank1_9d9e();
      }
      return;
    }
  }
  DAT_INTMEM_22 = DAT_INTMEM_22 + 1;
  if (5 < DAT_INTMEM_22) goto LAB_CODE_8fcc;
  goto LAB_CODE_8d7d;
}



/* FUNCTION bank0_recovery_counter_8fff | CPU 0x8fff | body 0x08fff | file 0x09003
 */

char bank0_recovery_counter_8fff(byte param_1)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  byte *pbVar4;
  undefined *puVar5;
  undefined1 *puVar6;
  
  DAT_EXTMEM_0b8a = DAT_EXTMEM_0b8a + 1;
  if (DAT_EXTMEM_0b8c != '\0') {
    DAT_EXTMEM_0b8c = '\0';
    DAT_EXTMEM_0b8b = '\x01';
    bank0_disable_e4fb();
  }
  if (DAT_EXTMEM_0b8b != '\0') {
    if (DAT_EXTMEM_0b8a == 0x15) {
      cVar2 = bank0_enable_e725();
      return cVar2;
    }
    if ((DAT_EXTMEM_0b8a < 0x18) << 7 < '\0') {
      return DAT_EXTMEM_0b8a - 0x18;
    }
    DAT_EXTMEM_0b8b = '\0';
  }
  bVar3 = (DAT_EXTMEM_0872 < 0x10) << 7;
  if (DAT_EXTMEM_0872 == 0x10) {
    bank0_e736(1,0x2b,4);
    bank0_a8e2();
    bank0_cd24(1);
    bank0_e805(1);
    DAT_EXTMEM_0872 = 0;
    param_1 = 4;
    bank0_e736(3,0xe7);
  }
  bank0_e255();
  if (param_1 == 0) {
    if (DAT_EXTMEM_0b8a == 10) {
      DAT_EXTMEM_0b8c = '\x01';
    }
    else if (DAT_EXTMEM_0b8a == 5) {
      bank0_9283();
    }
    if (DAT_EXTMEM_0b8a < 0x1d) {
      return DAT_EXTMEM_0b8a - 0x1d;
    }
    DAT_EXTMEM_09a6 = 0;
    return '\0';
  }
  if (DAT_EXTMEM_09a3 == 0) {
    bank0_c492();
    if ((DAT_EXTMEM_0b36 >> 3 & 1) != 0) {
      bVar1 = DAT_EXTMEM_ca06;
      bVar3 = bVar3 & 0xdd;
      DAT_EXTMEM_ca06 = bVar1 & 0xef | 0x10;
    }
    param_1 = 1;
    bank0_a165(0);
    if (param_1 != 0) {
      puVar6 = &DAT_EXTMEM_0b62;
      goto LAB_CODE_9273;
    }
    if (DAT_EXTMEM_09a3 == 0) {
LAB_CODE_90ee:
      DAT_EXTMEM_0b62 = DAT_EXTMEM_09a3 + 1;
      return DAT_EXTMEM_09a3 + 1;
    }
    bank0_c708();
    if (param_1 == 0) {
      bank0_c567();
    }
    else {
      bVar3 = (DAT_EXTMEM_0b8d < 3) << 7;
      if (DAT_EXTMEM_0b8d >= 3) {
        DAT_EXTMEM_09a6 = 0;
        DAT_EXTMEM_09a3 = 0;
        goto LAB_CODE_90ee;
      }
      DAT_EXTMEM_0b8d = DAT_EXTMEM_0b8d + 1;
      DAT_EXTMEM_0b8a = 10;
      DAT_EXTMEM_0b8c = '\x01';
      DAT_EXTMEM_09a3 = 0;
    }
  }
  pbVar4 = &UNK_CODE_09a3;
  if (DAT_EXTMEM_09a3 != 0) {
    DAT_INTMEM_21 = 0;
    while (bank0_ca27(), (char)bVar3 < '\0') {
      bVar3 = (0x99 < DAT_INTMEM_21) << 7;
      bank0_ca14();
      bank0_c9d3();
      DAT_INTMEM_23 = *pbVar4;
      bank0_c9dd();
      if (*pbVar4 != 0xf) {
        bVar3 = (DAT_INTMEM_23 < 2) << 7;
        if (DAT_INTMEM_23 == 2) {
          bank0_e19d();
          DAT_INTMEM_24 = param_1;
          if (param_1 != 0xff) {
            bank0_c9cf();
            *pbVar4 = DAT_INTMEM_24;
          }
        }
        else {
          bVar3 = (DAT_INTMEM_23 < 0x13) << 7;
          if (DAT_INTMEM_23 == 0x13) {
            cVar2 = bank0_927b();
            if (cVar2 == '\0') {
              bank0_c9cf();
              *pbVar4 = 0x12;
            }
          }
          else if (DAT_INTMEM_23 == 5) {
            cVar2 = bank0_927b();
            if (cVar2 == '\0') {
              param_1 = 1;
              bank0_d988();
              common_39a2();
              bank0_c9cf();
              bank0_c9dc(3);
              *pbVar4 = 0;
            }
          }
          else {
            bVar3 = (DAT_INTMEM_23 < 0x12) << 7;
            if (DAT_INTMEM_23 == 0x12) {
              bank0_aaa5();
              if (param_1 == 0) {
                bank0_c9cf();
                *pbVar4 = 3;
              }
              else {
                bank0_c9dd();
                *pbVar4 = 0xf;
              }
            }
            else if (DAT_INTMEM_23 == 3) {
              bank0_e5d7();
              DAT_INTMEM_24 = param_1;
              if (param_1 == 1) {
                bank0_c9dd();
                *pbVar4 = 1;
                param_1 = DAT_INTMEM_21;
                call_bank1_89db();
                puVar5 = &UNK_CODE_0864;
                if (param_1 == 0) {
                  bank0_c9d2();
                  bank0_c9dc(1);
                  *puVar5 = 0xf;
                }
                else {
                  bank0_c9d2();
                  *puVar5 = 4;
                }
                pbVar4 = &UNK_CODE_09a3;
                if (DAT_EXTMEM_09a3 - 1 == DAT_INTMEM_21) {
                  DAT_INTMEM_22 = 0;
                  DAT_EXTMEM_09a6 = 0;
                  while ((pbVar4 = &UNK_CODE_09a3, param_1 = DAT_EXTMEM_09a3,
                         DAT_INTMEM_22 < DAT_EXTMEM_09a3 &&
                         (bank0_c9df(DAT_INTMEM_22), *pbVar4 == 1))) {
                    pbVar4 = (byte *)CONCAT11('\b' - (((0x99 < DAT_INTMEM_22) << 7) >> 7),
                                              DAT_INTMEM_22 + 0x66);
                    bank0_c9d2();
                    if (*pbVar4 != 4) break;
                    DAT_INTMEM_22 = DAT_INTMEM_22 + 1;
                  }
                  bVar3 = (DAT_INTMEM_22 < BANK0_R7) << 7;
                  if (DAT_INTMEM_22 == BANK0_R7) {
                    DAT_EXTMEM_05b5 = DAT_EXTMEM_09a3;
                    bank0_e6a3();
                    cVar2 = common_377a();
                    return cVar2;
                  }
                }
              }
              else {
                bVar3 = (param_1 != 0xff) << 7;
                if (param_1 == 0xff) {
                  bank0_9283();
                }
              }
            }
          }
        }
      }
      DAT_INTMEM_21 = DAT_INTMEM_21 + 1;
    }
    DAT_INTMEM_22 = 0;
    DAT_INTMEM_21 = '\0';
    while (bank0_ca27(), (char)bVar3 < '\0') {
      bank0_c9dd();
      bVar1 = *pbVar4;
      if ((bVar1 == 0xf) || (bVar3 = (bVar1 == 0) << 7, bVar1 == 1)) {
        DAT_INTMEM_22 = DAT_INTMEM_22 + 1;
      }
      DAT_INTMEM_21 = DAT_INTMEM_21 + '\x01';
    }
    if (DAT_INTMEM_22 == BANK0_R7) {
      DAT_EXTMEM_09a6 = 0;
      return '\0';
    }
  }
  if (cEXTMEM0002 == '\x12') {
    puVar6 = &DAT_EXTMEM_05b6;
  }
  else {
    cVar2 = cEXTMEM0002;
    if ((cEXTMEM0002 != '\0') ||
       (cVar2 = DAT_EXTMEM_0b8a - 0x15, (DAT_EXTMEM_0b8a < 0x15) << 7 < '\0')) {
      return cVar2;
    }
    puVar6 = &DAT_EXTMEM_05b6;
  }
LAB_CODE_9273:
  *puVar6 = 1;
  return '\x01';
}



