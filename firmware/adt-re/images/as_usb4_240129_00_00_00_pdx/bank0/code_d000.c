/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_d01f | CPU 0xd01f | body 0x0d01f | file 0x0d023
 */

undefined1 bank0_d01f(undefined1 param_1,undefined1 *param_2)

{
  undefined1 uVar1;
  
  *param_2 = param_1;
  bank0_e736(0,0xf9,0);
  uVar1 = DAT_EXTMEM_cc3f;
  return uVar1;
}



/* FUNCTION bank0_d02e | CPU 0xd02e | body 0x0d02e | file 0x0d032
 */

void bank0_d02e(void)

{
  byte bVar1;
  
  DAT_EXTMEM_b264 = 8;
  DAT_EXTMEM_b265 = 0;
  DAT_EXTMEM_b266 = 8;
  DAT_EXTMEM_b267 = 8;
  DAT_EXTMEM_b26c = 8;
  DAT_EXTMEM_b26d = 0x20;
  DAT_EXTMEM_b26e = 8;
  DAT_EXTMEM_b26f = 0x28;
  DAT_EXTMEM_b250 = 0;
  DAT_EXTMEM_b251 = 0;
  DAT_EXTMEM_cef3 = 8;
  DAT_EXTMEM_cef2 = 0x80;
  bVar1 = DAT_EXTMEM_cef0;
  DAT_EXTMEM_cef0 = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_ceef;
  DAT_EXTMEM_ceef = bVar1 & 0x7f;
  bVar1 = DAT_EXTMEM_c807;
  DAT_EXTMEM_c807 = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_b281;
  DAT_EXTMEM_b281 = bVar1 & 0xcf | 0x10;
  return;
}



/* FUNCTION bank0_d081 | CPU 0xd081 | body 0x0d081 | file 0x0d085
 */

void bank0_d081(void)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  
  uVar3 = bank0_b7ac();
  cVar1 = '\x06';
  bank0_bd0b(uVar3);
  bank0_b7bf();
  bank0_b80d();
  bank0_bd0b();
  bank0_b821();
  bank0_de8e();
  if (cVar1 == '\0') {
    return;
  }
  cVar1 = '\0';
  DAT_INTMEM_51 = '\0';
  do {
    uVar3 = bank0_b7ac(cVar1);
    bank0_bd0b(uVar3,6);
    common_0dc7(0xb6e);
    bank0_b7b1();
    bank0_bd0b(3,DAT_EXTMEM_0b76);
    cVar2 = '\x05';
    bank0_de8e();
    cVar1 = DAT_INTMEM_51;
    if (cVar2 == '\0') {
      return;
    }
    DAT_INTMEM_51 = DAT_INTMEM_51 + '\x01';
  } while ((DAT_INTMEM_51 == '\0') << 7 < '\0');
  return;
}



/* FUNCTION bank0_d0d3 | CPU 0xd0d3 | body 0x0d0d3 | file 0x0d0d7
 */

void bank0_d0d3(char param_1)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = bank0_b98f(&UNK_CODE_0acd);
  bVar1 = bank0_b9da(bVar1 & 0x3f | 0x40);
  common_0c29(DAT_EXTMEM_0acd | bVar1 & 0xc0);
  bank0_b9a4(0x82,param_1 + '\x01');
  bank0_e7bc();
  bVar1 = common_0c0b(0x42,0x12,2);
  bVar2 = common_0c0b(0x40);
  if ((bVar2 & bVar1) != 0) {
    if (DAT_EXTMEM_0acd == 1) {
      bVar1 = common_0c0b(0x10);
      bVar1 = bVar1 | 2;
    }
    else {
      bVar1 = common_0c0b(0x10,0x12,2);
      bVar1 = bVar1 | 4;
    }
    common_0c29(bVar1);
  }
  return;
}



/* FUNCTION bank0_d125 | CPU 0xd125 | body 0x0d125 | file 0x0d129
 */

void bank0_d125(char param_1)

{
  byte bVar1;
  undefined1 *puVar2;
  
  bank0_e669();
  puVar2 = (undefined1 *)0xb6c;
  DAT_EXTMEM_0b6c = param_1;
  if (param_1 != '\x01') {
    if (param_1 == '\x02') {
      bank0_b9fa();
      *puVar2 = 7;
      puVar2[1] = 0xcf;
      goto LAB_CODE_d170;
    }
    if (param_1 != '\x03') {
      if (param_1 != '\x04') {
        DAT_EXTMEM_0b6c = 0;
        return;
      }
      bank0_b9fa();
      *puVar2 = 0;
      puVar2[1] = 199;
      goto LAB_CODE_d170;
    }
  }
  bVar1 = DAT_EXTMEM_ccf8;
  DAT_EXTMEM_ccf8 = bVar1 & 0xf8 | 2;
  DAT_EXTMEM_ccfa = 3;
  DAT_EXTMEM_ccfb = 0xe7;
LAB_CODE_d170:
  DAT_EXTMEM_ccf9 = 1;
  return;
}



/* FUNCTION bank0_d177 | CPU 0xd177 | body 0x0d177 | file 0x0d17b
 */

void bank0_d177(void)

{
  byte *pbVar1;
  
  if (DAT_EXTMEM_0b57 == '\x05') {
    bank0_a6ce();
    return;
  }
  for (pbVar1 = BYTE_ARRAY_CODE_d18a; (*pbVar1 != 0 || (pbVar1[1] != 0)); pbVar1 = pbVar1 + 3) {
    if (pbVar1[2] == DAT_EXTMEM_0b15) goto LAB_CODE_0e42;
  }
  pbVar1 = pbVar1 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar1)(DAT_EXTMEM_0b57);
  return;
}



/* FUNCTION bank0_d1c8 | CPU 0xd1c8 | body 0x0d1c8 | file 0x0d1cc
 */

void bank0_d1c8(void)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  byte *pbVar4;
  
  DAT_EXTMEM_0b92 = 0;
  DAT_EXTMEM_0864 = DAT_EXTMEM_0866;
  cVar3 = '\0';
  cVar2 = DAT_EXTMEM_0b2a;
  if ((DAT_EXTMEM_0b2a == '\0') || (cVar3 = DAT_EXTMEM_0b30 - 3, DAT_EXTMEM_0b30 < 3)) {
    bank0_bca1(cVar3,0xcc17);
    bVar1 = DAT_EXTMEM_cc16;
    DAT_EXTMEM_cc16 = bVar1 & 0xf8 | 4;
    DAT_EXTMEM_cc18 = 1;
    DAT_EXTMEM_cc19 = 0x90;
    DAT_EXTMEM_0b92 = 1;
  }
  if (cVar2 == '\0') {
    bVar1 = DAT_EXTMEM_92c4;
    DAT_EXTMEM_92c4 = bVar1 & 0xfe;
    pbVar4 = &DAT_EXTMEM_9201;
    bank0_bc92();
    *pbVar4 = *pbVar4 & 0xfe;
  }
  return;
}



/* FUNCTION bank0_d219 | CPU 0xd219 | body 0x0d219 | file 0x0d21d
 */

void bank0_d219(undefined1 *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  
  uVar1 = bank0_cc66();
  *param_1 = uVar1;
  bank0_e7d5(0xf);
  bank0_e4c7();
  bank0_d5e6(1);
  bank0_d435(0xf);
  bank0_e20d();
  bVar2 = common_0c0b(0x41,0x70,2);
  common_0c29(bVar2 & 0xbf);
  bank0_e736(3,0xe7,1);
  bank0_d435(0);
  bVar2 = common_0c0b(7,0x15,2);
  common_0c29(bVar2 & 0xfb | 4);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xfd | 2);
  return;
}



/* FUNCTION bank0_d268 | CPU 0xd268 | body 0x0d268 | file 0x0d26c
 */

void bank0_d268(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = bank0_b9d1();
  common_0c29(bVar2 & 0xfd);
  bVar2 = DAT_EXTMEM_c809;
  DAT_EXTMEM_c809 = bVar2 & 0xfd | 2;
  bank0_b095();
  cVar1 = '\x02';
  bVar2 = bank0_b9f3(2);
  common_0c29(bVar2 & 0xfe);
  cVar1 = cVar1 + '\x01';
  common_0c29(1,cVar1);
  cVar1 = cVar1 + -1;
  bVar2 = common_0c0b(cVar1);
  common_0c29(bVar2 & 0xfd);
  common_0c29(2,cVar1 + '\x01');
  bVar2 = DAT_EXTMEM_c636;
  DAT_EXTMEM_c636 = bVar2 & 0xe0;
  bVar2 = DAT_EXTMEM_c65c;
  DAT_EXTMEM_c65c = bVar2 & 0xbf;
  bVar2 = common_0c0b(0x1e,0x12);
  common_0c29(bVar2 & 0xfe | 1);
  return;
}



/* FUNCTION bank0_d2b7 | CPU 0xd2b7 | body 0x0d2b7 | file 0x0d2bb
 */

void bank0_d2b7(char param_1)

{
  byte bVar1;
  
  if (DAT_EXTMEM_0ae6 == '\0') {
    bVar1 = bank0_b991();
    common_0c29(bVar1 & 0x3f | 0x80);
    param_1 = param_1 + '\x01';
    common_0c29(0x96,param_1);
    bVar1 = common_0c0b(param_1 + '\x01');
    common_0c29(bVar1 & 0xe0 | 1);
    bank0_e7bc();
    bVar1 = bank0_b9c8();
    bVar1 = bVar1 >> 6;
  }
  else {
    bVar1 = bank0_b991();
    common_0c29(bVar1 & 0x3f | 0x80);
    bank0_b9a4(5,param_1 + '\x01');
    bank0_e7bc();
    bVar1 = bank0_b9c8();
    bVar1 = bVar1 >> 1;
  }
  bank0_e058((bVar1 & 1) != 0);
  return;
}



/* FUNCTION bank0_d306 | CPU 0xd306 | body 0x0d306 | file 0x0d30a
 */

void bank0_d306(void)

{
  char cVar1;
  undefined1 uVar2;
  char cVar3;
  char cVar4;
  char *pcVar5;
  undefined1 *puVar6;
  
  cVar3 = '\0';
  cVar1 = '\0';
  do {
    pcVar5 = (char *)0xb1c;
    if (DAT_EXTMEM_0b1c == '\0') {
      bank0_a6a4();
      cVar4 = *pcVar5;
    }
    else {
      bank0_a6a4();
      cVar4 = *pcVar5;
    }
    if ((cVar4 == -1) || (cVar4 == '\0')) break;
    cVar1 = (cVar3 + '\x01') * '\x02';
    bank0_a6dc(0);
    *pcVar5 = cVar4;
    bank0_a6dc(1);
    *pcVar5 = '\0';
    cVar3 = cVar3 + '\x01';
  } while (cVar3 != '\x7f');
  DAT_EXTMEM_9e00 = cVar1 + '\x02';
  DAT_EXTMEM_9e01 = 3;
  DAT_EXTMEM_0b1c = 3;
  puVar6 = &DAT_EXTMEM_9e00;
  uVar2 = DAT_EXTMEM_9e00;
  bank0_a605();
  *puVar6 = uVar2;
  return;
}



/* FUNCTION bank0_d354 | CPU 0xd354 | body 0x0d354 | file 0x0d358
 */

void bank0_d354(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_92c2;
  if (((bVar1 & 0x40) != 0) && (bVar1 = DAT_EXTMEM_91c0, (bVar1 & 2) != 0)) {
    return;
  }
  bVar1 = DAT_EXTMEM_9100;
  if ((bVar1 & 3) != 2) {
    return;
  }
  bVar1 = DAT_EXTMEM_92f8;
  if ((bVar1 & 0x20) == 0) {
    return;
  }
  bVar1 = DAT_EXTMEM_92f8;
  if (((bVar1 & 0xc) == 0) || (bVar1 = DAT_EXTMEM_92f8, (bVar1 & 0x10) == 0)) {
    return;
  }
  return;
}



/* FUNCTION bank0_config_program_d3a1 | CPU 0xd3a1 | body 0x0d3a1 | file 0x0d3a5
 */

void bank0_config_program_d3a1(void)

{
  char cVar1;
  
  bank0_e301();
  if (DAT_EXTMEM_0213 == '\0') {
    DAT_INTMEM_4d = DAT_EXTMEM_0213;
  }
  else {
    if (DAT_EXTMEM_0213 != '\x01') {
      return;
    }
    DAT_INTMEM_4d = -0x80;
  }
  if ((DAT_EXTMEM_0213 == '\0') && (cVar1 = DAT_EXTMEM_0213, bank0_c5d0(), cVar1 == '\0')) {
    return;
  }
  if (DAT_EXTMEM_0004 != '\0') {
    bank0_b82e(DAT_INTMEM_4d);
  }
  PROGRAM_REMAINING_HIGH = 0;
  bank0_b7dc(0x80);
  bank0_spi_program_driver_b168();
  return;
}



/* FUNCTION bank0_d3ec | CPU 0xd3ec | body 0x0d3ec | file 0x0d3f0
 */

void bank0_d3ec(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  undefined1 uVar4;
  byte bVar5;
  byte bVar6;
  undefined1 *puVar7;
  
  bVar1 = DAT_EXTMEM_8000;
  bVar2 = DAT_EXTMEM_8001;
  bVar6 = DAT_EXTMEM_8002;
  bVar3 = DAT_EXTMEM_8003;
  uVar4 = 0;
  bVar5 = bVar3 ^ 0x44;
  if (bVar5 == 0) {
    bVar5 = bVar6 ^ 0x13;
  }
  if (bVar5 != 0) {
    if ((bVar6 == 0x80) && (bVar3 == 0x86)) {
      uVar4 = 2;
    }
    else if ((bVar6 == 0x10) && (bVar3 == 0xec)) {
      bVar6 = bVar2 ^ 0x62;
      if (bVar6 == 0) {
        bVar6 = bVar1 ^ 0x57;
      }
      if ((bVar6 == 0) || ((bVar1 == 0x57 && (bVar2 == 99)))) {
        uVar4 = 4;
      }
    }
  }
  puVar7 = &DAT_EXTMEM_0892;
  bank0_9902(DAT_EXTMEM_0864);
  *puVar7 = uVar4;
  return;
}



/* FUNCTION bank0_d435 | CPU 0xd435 | body 0x0d435 | file 0x0d439
 */

void bank0_d435(byte param_1)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  
  DAT_EXTMEM_0a8b = param_1;
  bank0_e779();
  bank0_bf98(DAT_EXTMEM_0a8b);
  if (DAT_EXTMEM_0a8b != 0xf) {
    pbVar3 = &DAT_EXTMEM_b401;
    bank0_cc45();
    *pbVar3 = *pbVar3 & 0xfe;
  }
  bank0_e788();
  bVar1 = DAT_EXTMEM_b436;
  DAT_EXTMEM_b436 = bVar1 & 0xf0 | DAT_EXTMEM_0a8b & 0xe;
  bVar1 = DAT_EXTMEM_b404;
  bVar2 = DAT_EXTMEM_b436;
  DAT_EXTMEM_b436 = bVar2 & 0xf | (bVar1 & 0xf ^ 0xf) << 4;
  return;
}



/* FUNCTION bank0_d47e | CPU 0xd47e | body 0x0d47e | file 0x0d482
 */

void bank0_d47e(char param_1)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = bank0_a2e1();
  bVar2 = bank0_a32a(bVar2 & 0xf0 | 2);
  bank0_a309(bVar2 & 0xc0 | 3);
  bank0_a2c1(5,param_1 + '\x01');
  cVar1 = '=';
  bVar2 = bank0_a2db(0x40,0x3d);
  bank0_a2fe(bVar2 & 0xf0 | 8);
  bank0_a2c1(9,cVar1 + '\x01');
  cVar1 = '=';
  bVar2 = bank0_a2db(4,0x3d);
  bank0_a2fe(bVar2 & 0xf0 | 2);
  bank0_a2c1(5,cVar1 + '\x01');
  common_0c29(0x40,0x3d);
  bank0_e716();
  return;
}



/* FUNCTION bank0_d4c7 | CPU 0xd4c7 | body 0x0d4c7 | file 0x0d4cb
 */

byte bank0_d4c7(void)

{
  byte bVar1;
  byte bVar2;
  
  DAT_INTMEM_65 = 3;
  bVar2 = BANK0_R5;
  bank0_9926(0,0,0);
  bank0_e85c();
  if (bVar2 != 0) {
    return bVar2;
  }
  bVar2 = DAT_EXTMEM_8000;
  if ((bVar2 & 1) != 0) {
    DAT_INTMEM_65 = 0xf;
    bVar1 = 0;
    bank0_9924(0);
    DAT_INTMEM_29 = 0;
    do {
      DAT_INTMEM_64 = DAT_INTMEM_64 + '\x01';
      if (DAT_INTMEM_64 == '\0') {
        DAT_INTMEM_63 = DAT_INTMEM_63 + '\x01';
      }
      bank0_e85c();
      bVar2 = DAT_INTMEM_29;
      if (bVar1 != 0) {
        return bVar1;
      }
      DAT_INTMEM_29 = DAT_INTMEM_29 + 1;
      bVar2 = bVar2 - 1;
      bVar1 = 0;
    } while ((DAT_INTMEM_29 < 2) << 7 < '\0');
  }
  return bVar2;
}



/* FUNCTION bank0_d50f | CPU 0xd50f | body 0x0d50f | file 0x0d513
 */

void bank0_d50f(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 *puVar3;
  
  if (DAT_EXTMEM_0b2e != 0xf) {
    bVar2 = DAT_EXTMEM_0b2e;
    bank0_bc99();
    bVar1 = DAT_EXTMEM_cc22;
    DAT_EXTMEM_cc22 = bVar1 & 0xef;
    bVar1 = DAT_EXTMEM_cc22;
    DAT_EXTMEM_cc22 = bVar1 & 0xf8 | 7;
    if ((bVar2 == 0) || (0xb < DAT_EXTMEM_0b2e)) {
      DAT_EXTMEM_0b2e = 0xf;
      return;
    }
    puVar3 = (undefined1 *)
             CONCAT11('N' - (((0xa8 < DAT_EXTMEM_0b2e * '\x02') << 7) >> 7),
                      DAT_EXTMEM_0b2e * '\x02' + 0x57);
    DAT_EXTMEM_cc24 = *puVar3;
    DAT_EXTMEM_cc25 = puVar3[1];
  }
  return;
}



/* FUNCTION bank0_d557 | CPU 0xd557 | body 0x0d557 | file 0x0d55b
 */

void bank0_d557(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = common_0c0b(0xf4,0x28,2);
  if ((bVar2 >> 5 & 1) != 0) {
    common_0c29(0x20);
    cVar1 = '5';
    bVar2 = common_0c0b(0x35,0x12);
    common_0c29(bVar2 & 0x3f | 0x80);
    cVar1 = cVar1 + '\x01';
    common_0c29(0x96,cVar1);
    bVar2 = common_0c0b(cVar1 + '\x01');
    common_0c29(bVar2 & 0xe0 | 1);
    bank0_e7bc();
    cVar1 = common_0c0b(0x43,0x12,2);
    if (cVar1 < '\0') {
      bank0_d2b7();
      bank0_e082(1);
    }
  }
  return;
}



/* FUNCTION bank0_d59f | CPU 0xd59f | body 0x0d59f | file 0x0d5a3
 */

void bank0_d59f(char param_1)

{
  byte bVar1;
  short sVar2;
  
  DAT_EXTMEM_e403 = 0xfe;
  DAT_EXTMEM_e404 = 0xff;
  DAT_EXTMEM_e405 = 0xfe;
  bVar1 = DAT_EXTMEM_e402;
  DAT_EXTMEM_e402 = bVar1 & 0x1f;
  do {
    bank0_df80();
  } while (param_1 != '\0');
  bank0_95d3();
  bank0_9590(0xcc89);
  bank0_95e5();
  sVar2 = -0x3378;
  bVar1 = bank0_9615(0xcc88);
  bank0_95f5(bVar1 | 4);
  bank0_952c(0x5a,sVar2 + 1);
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_961d();
  bank0_e7ed();
  return;
}



/* FUNCTION bank0_d5e6 | CPU 0xd5e6 | body 0x0d5e6 | file 0x0d5ea
 */

/* WARNING: Removing unreachable block (CODE,0xd602) */

void bank0_d5e6(byte param_1)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = DAT_EXTMEM_b432;
  DAT_EXTMEM_b432 = bVar1 & 0xf8 | 7;
  bVar1 = DAT_EXTMEM_b404;
  DAT_EXTMEM_b404 = bVar1 & 0xf0 | param_1;
  if (param_1 == 1) {
    bVar1 = bank0_cc23(0xe76c,0);
    bVar2 = bank0_cc23(0xe774,(bVar1 >> 2 & 1) != 0);
    bVar1 = DAT_EXTMEM_e77c;
    DAT_EXTMEM_e77c = bVar1 & 0xef | ((bVar2 >> 3 & 1) != 0) << 4;
  }
  return;
}



/* FUNCTION bank0_d62c | CPU 0xd62c | body 0x0d62c | file 0x0d630
 */

void bank0_d62c(void)

{
  byte bVar1;
  short sVar2;
  undefined1 *puVar3;
  
  common_54e9(0xce,0x25,0xff);
  bank0_95d6(0xcc32);
  DAT_EXTMEM_e7fa = 0xf;
  sVar2 = -0x3378;
  bVar1 = DAT_EXTMEM_cc88;
  bank0_95f5(bVar1 & 0xf8 | 4);
  bank0_952c(0x31,sVar2 + 1);
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_961d();
  puVar3 = &DAT_EXTMEM_cc31;
  bank0_95d6();
  puVar3[1] = puVar3[1] & 0xfe;
  common_54e9(0xdf,0x25,0xff);
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* FUNCTION bank0_d672 | CPU 0xd672 | body 0x0d672 | file 0x0d676
 */

void bank0_d672(char param_1,char param_2,char param_3)

{
  code cVar1;
  code *pcVar2;
  
  if (param_3 == '\0') {
    pcVar2 = (code *)&DAT_EXTMEM_0455;
    bank0_da4e(0x65);
    cVar1 = (code)0x65;
  }
  else if (param_2 == '\0') {
    pcVar2 = call_bank0_e841 + 2;
    if (param_1 == '\0') {
      bank0_da4e(0x62);
      cVar1 = (code)0x62;
    }
    else {
      bank0_da4e(0x61);
      cVar1 = (code)0x61;
    }
  }
  else {
    pcVar2 = call_bank0_e841 + 2;
    if (param_1 == '\0') {
      bank0_da4e(100);
      cVar1 = (code)0x64;
    }
    else {
      bank0_da4e(99);
      cVar1 = (code)0x63;
    }
  }
  *pcVar2 = cVar1;
  pcVar2[1] = (code)0x24;
  return;
}



/* FUNCTION bank0_d6b8 | CPU 0xd6b8 | body 0x0d6b8 | file 0x0d6bc
 */

void bank0_d6b8(void)

{
  char cVar1;
  char *pcVar2;
  
  bank0_e655();
  bank0_ddf5(7,0xf);
  bank0_e3e0(0,0x18,0,0);
  DAT_EXTMEM_e424 = 0x4c;
  DAT_EXTMEM_e425 = 0x17;
  DAT_EXTMEM_e426 = DAT_EXTMEM_0a87;
  DAT_EXTMEM_e427 = DAT_EXTMEM_0a88;
  pcVar2 = &DAT_EXTMEM_e428;
  cVar1 = bank0_95c7();
  *pcVar2 = cVar1;
  pcVar2[1] = cVar1 + '\x01';
  DAT_EXTMEM_e435 = 4;
  DAT_EXTMEM_0af0 = 0x1e;
  bank0_e14d();
  return;
}



/* FUNCTION bank0_d6fd | CPU 0xd6fd | body 0x0d6fd | file 0x0d701
 */

void bank0_d6fd(undefined1 param_1,byte param_2)

{
  byte bVar1;
  
  bank0_cc4c();
  bVar1 = bank0_cc55();
  if ((bVar1 & 1) != 0) {
    param_1 = 1;
  }
  bank0_cc10(0x78);
  bVar1 = bank0_cc55();
  if ((bVar1 >> 1 & 1) != 0) {
    param_1 = 1;
  }
  bank0_cc10(0x79);
  bVar1 = bank0_cc55();
  if ((bVar1 >> 2 & 1) != 0) {
    param_1 = 1;
  }
  bank0_cc5c(param_1);
  bVar1 = bank0_cc1a(0x7a);
  bank0_cc5c((param_2 >> 3 & 1) != 0,bVar1 & 0x7f);
  common_0c29(0xaf,0x7b);
  return;
}



/* FUNCTION bank0_d741 | CPU 0xd741 | body 0x0d741 | file 0x0d745
 */

void bank0_d741(void)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  
  bVar1 = DAT_EXTMEM_ca81;
  if ((bVar1 & 1) != 1) {
    bVar1 = DAT_EXTMEM_b481;
    DAT_EXTMEM_b481 = 0xff;
    pcVar3 = &DAT_EXTMEM_0b80;
    if (DAT_EXTMEM_0b80 == '\0') {
      if ((bVar1 & 3) != 0) {
        cVar2 = bank0_e641();
        *pcVar3 = cVar2 + -1;
      }
      bVar1 = DAT_EXTMEM_cd31;
      if (((bVar1 & 1) == 0) || (bVar1 = DAT_EXTMEM_cd31, (bVar1 >> 1 & 1) == 1)) {
        DAT_EXTMEM_0b81 = 1;
      }
      else {
        DAT_EXTMEM_0b81 = 2;
      }
    }
    else {
      DAT_EXTMEM_0b81 = 0;
    }
    bank0_c1f5();
  }
  return;
}



/* FUNCTION bank0_d784 | CPU 0xd784 | body 0x0d784 | file 0x0d788
 */

void bank0_d784(void)

{
  byte bVar1;
  
  if (((DAT_EXTMEM_0b92 != '\0') && (bVar1 = DAT_EXTMEM_9091, (bVar1 & 1) != 1)) &&
     (DAT_EXTMEM_0b57 == '\x01')) {
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) == 0) {
      bVar1 = DAT_EXTMEM_9101;
      if ((bVar1 >> 6 & 1) == 1) {
        return;
      }
      if (DAT_INTMEM_6a != '\0') {
        return;
      }
    }
    else {
      bVar1 = DAT_EXTMEM_c471;
      if ((bVar1 & 1) == 1) {
        return;
      }
      if (DAT_EXTMEM_000a != '\0') {
        return;
      }
    }
    DAT_EXTMEM_cc17 = 4;
    DAT_EXTMEM_cc17 = 2;
    DAT_EXTMEM_cc17 = 1;
  }
  return;
}



/* FUNCTION bank0_d7c6 | CPU 0xd7c6 | body 0x0d7c6 | file 0x0d7ca
 */

void bank0_d7c6(byte param_1)

{
  byte bVar1;
  
  bVar1 = bank0_967c();
  bVar1 = bVar1 ^ 0x80;
  if (bVar1 == 0) {
    bVar1 = param_1 ^ 0x87;
  }
  if ((bVar1 == 0) && (DAT_EXTMEM_0a29 < '\0')) {
    bank0_9708();
    bank0_dfd9(3);
    DAT_EXTMEM_e424 = 0x87;
    DAT_EXTMEM_e425 = 0x80;
    DAT_EXTMEM_e426 = 1;
    DAT_EXTMEM_e427 = 0;
    DAT_EXTMEM_e428 = 0;
    DAT_EXTMEM_e429 = 0;
    DAT_EXTMEM_0af0 = 10;
    return;
  }
  bank0_dc83();
  bank0_9570(2,3);
  return;
}



/* FUNCTION bank0_d808 | CPU 0xd808 | body 0x0d808 | file 0x0d80c
 */

void bank0_d808(void)

{
  byte bVar1;
  char cVar2;
  
  bVar1 = bank0_b9e0(0x67);
  bVar1 = bank0_b9da(bVar1 & 0xfd | 2);
  bVar1 = bank0_b9da(bVar1 & 0xfb);
  common_0c29(bVar1 & 0xf7 | 8);
  if ((DAT_EXTMEM_0b36 >> 1 & 1) != 0) {
    call_bank1_e0c1(3);
  }
  cVar2 = bank0_ba1f();
  if (cVar2 != '\0') {
    call_bank1_e9b2();
    bVar1 = DAT_EXTMEM_b402;
    DAT_EXTMEM_b402 = bVar1 & 0xfe;
    bVar1 = DAT_EXTMEM_b402;
    DAT_EXTMEM_b402 = bVar1 & 0xfd;
    call_bank1_eeab(1);
  }
  bank0_d125(1);
  return;
}



/* FUNCTION bank0_d849 | CPU 0xd849 | body 0x0d849 | file 0x0d84d
 */

void bank0_d849(void)

{
  DAT_EXTMEM_0acd = DAT_EXTMEM_0b6c;
  bank0_e669();
  if (DAT_EXTMEM_0acd == '\x01') {
    bank0_e1e8();
    return;
  }
  if (DAT_EXTMEM_0acd == '\x02') {
    if (DAT_EXTMEM_07ff != 'i') {
      bank0_e48f();
      return;
    }
  }
  else {
    if (DAT_EXTMEM_0acd == '\x03') {
      call_bank1_c68f();
      return;
    }
    if (DAT_EXTMEM_0acd == '\x04') {
      call_bank1_e90f();
      bank0_d125(4);
    }
  }
  return;
}



/* FUNCTION bank0_d88a | CPU 0xd88a | body 0x0d88a | file 0x0d88e
 */

void bank0_d88a(void)

{
  byte bVar1;
  
  DAT_EXTMEM_9300 = 8;
  bank0_c9ac();
  DAT_EXTMEM_0b5a = 0;
  if ((DAT_EXTMEM_0b59 ^ 10) == 0) {
    bVar1 = DAT_EXTMEM_e716;
    DAT_EXTMEM_e716 = bVar1 & 0xfc;
    DAT_EXTMEM_0b59 = DAT_EXTMEM_0b59 ^ 10;
    bank0_c9af();
    bVar1 = DAT_EXTMEM_92c2;
    DAT_EXTMEM_92c2 = bVar1 & 0xbf | 0x40;
    bank0_be18();
    bank0_c96c();
    DAT_EXTMEM_0b27 = 1;
    bank0_cb53();
    return;
  }
  DAT_EXTMEM_0b59 = DAT_EXTMEM_0b59 + 1;
  return;
}



/* FUNCTION bank0_d8ca | CPU 0xd8ca | body 0x0d8ca | file 0x0d8ce
 */

void bank0_d8ca(char param_1)

{
  byte bVar1;
  
  bank0_c982();
  bank0_c972();
  bank0_c9a2();
  bVar1 = DAT_EXTMEM_9090;
  DAT_EXTMEM_9090 = bVar1 & 0x7f;
  if (param_1 != '\0') {
    bank0_e736(2,0x57,5);
  }
  DAT_EXTMEM_9300 = 4;
  DAT_EXTMEM_91d1 = 2;
  DAT_EXTMEM_9301 = 0x40;
  DAT_EXTMEM_9301 = 0x80;
  DAT_EXTMEM_91d1 = 8;
  DAT_EXTMEM_91d1 = 1;
  DAT_EXTMEM_0b27 = 0;
  return;
}



/* FUNCTION bank0_d90a | CPU 0xd90a | body 0x0d90a | file 0x0d90e
 */

void bank0_d90a(undefined1 param_1)

{
  undefined1 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar4 = BANK0_R7;
  uVar3 = BANK0_R6;
  uVar2 = BANK0_R5;
  uVar1 = BANK0_R4;
  DAT_INTMEM_65 = 7;
  DAT_INTMEM_63 = 0;
  DAT_INTMEM_64 = 6;
  common_0dc7(&UNK_CODE_0a8f,0,0,param_1);
  common_0d89(0x10);
  BANK0_R3 = uVar4;
  BANK0_R2 = uVar3;
  BANK0_R1 = uVar2;
  BANK0_R0 = uVar1;
  common_0d4b();
  bank0_9926();
  bank0_e85c();
  return;
}



/* FUNCTION bank0_d94a | CPU 0xd94a | body 0x0d94a | file 0x0d94e
 */

void bank0_d94a(void)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = (byte *)&DAT_EXTMEM_0b16;
  if (DAT_EXTMEM_0b16 == '\x01') {
    common_0e08(0xd800,0x55,0x53,0x42,0x53);
    pbVar2 = (byte *)0x901a;
    bank0_a68e(0xd);
    bank0_a6f3();
    bank0_a675();
    bVar1 = bank0_a6ec();
    *pbVar2 = bVar1 | 0x80;
  }
  else {
    if (DAT_EXTMEM_0b16 != '\0') {
      return;
    }
    bVar1 = bank0_a6ec();
    *pbVar2 = bVar1;
  }
  bVar1 = bank0_a641();
  *pbVar2 = bVar1;
  return;
}



/* FUNCTION bank0_d988 | CPU 0xd988 | body 0x0d988 | file 0x0d98c
 */

void bank0_d988(undefined1 param_1)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 *puVar5;
  
  DAT_EXTMEM_0a8b = param_1;
  bank0_e67d(0x14);
  puVar5 = &DAT_EXTMEM_0891;
  bank0_c9d6(DAT_EXTMEM_0864);
  uVar4 = *puVar5;
  uVar1 = 0;
  bVar2 = 0;
  uVar3 = 0;
  common_0d89(7,0,0,0,uVar4);
  common_0d4b(uVar1,bVar2 | 0x46,uVar3,uVar4,0,0,0,DAT_EXTMEM_0a8b);
  common_0e08(0xb220);
  bank0_e841();
  return;
}



/* FUNCTION bank0_d9c6 | CPU 0xd9c6 | body 0x0d9c6 | file 0x0d9ca
 */

void bank0_d9c6(void)

{
  byte bVar1;
  char cVar2;
  
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0x7f | 0x80;
  bVar1 = DAT_EXTMEM_e40b;
  cVar2 = bank0_95c0(bVar1 & 0x80);
  if (cVar2 != '\0') {
    bVar1 = DAT_EXTMEM_e401;
    DAT_EXTMEM_e401 = bVar1 & 0xf8 | 4;
    bVar1 = DAT_EXTMEM_e401;
    DAT_EXTMEM_e401 = bVar1 & 7 | 0xb0;
    bVar1 = DAT_EXTMEM_e406;
    DAT_EXTMEM_e406 = bVar1 & 0xf0 | 6;
    bVar1 = DAT_EXTMEM_e406;
    DAT_EXTMEM_e406 = bVar1 & 0xf | 0xa0;
    bVar1 = DAT_EXTMEM_e407;
    DAT_EXTMEM_e407 = bVar1 & 0xe0 | 0x15;
    bVar1 = DAT_EXTMEM_e408;
    DAT_EXTMEM_e408 = bVar1 & 0xe0 | 0x1c;
  }
  return;
}



/* FUNCTION bank0_da04 | CPU 0xda04 | body 0x0da04 | file 0x0da08
 */

void bank0_da04(void)

{
  byte bVar1;
  char cVar2;
  
  if ((DAT_EXTMEM_0b28 == '\0') && (bVar1 = DAT_EXTMEM_cc33, (bVar1 >> 2 & 1) != 0)) {
    return;
  }
  bVar1 = DAT_EXTMEM_91d1;
  if (((bVar1 >> 3 & 1) == 1) ||
     (((bVar1 = DAT_EXTMEM_91d1, (bVar1 & 1) == 1 ||
       (bVar1 = DAT_EXTMEM_9301, (bVar1 >> 6 & 1) == 1)) || (cVar2 = DAT_EXTMEM_9301, cVar2 < '\0'))
     )) {
    return;
  }
  bVar1 = DAT_EXTMEM_9091;
  if (((bVar1 & 1) == 0) || (cVar2 = DAT_EXTMEM_9105, cVar2 != -1)) {
    return;
  }
  return;
}



/* FUNCTION bank0_da41 | CPU 0xda41 | body 0x0da41 | file 0x0da45
 */

undefined1 bank0_da41(void)

{
  return *(undefined1 *)CONCAT11('p' - (((0xfb < DAT_INTMEM_21) << 7) >> 7),DAT_INTMEM_21 + 4);
}



/* FUNCTION bank0_da43 | CPU 0xda43 | body 0x0da43 | file 0x0da47
 */

undefined1 bank0_da43(byte param_1)

{
  return *(undefined1 *)
          CONCAT11('p' - ((CARRY1(param_1,DAT_INTMEM_21) << 7) >> 7),param_1 + DAT_INTMEM_21);
}



/* FUNCTION bank0_da4e | CPU 0xda4e | body 0x0da4e | file 0x0da52
 */

void bank0_da4e(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  param_2[1] = 0x24;
  return;
}



/* FUNCTION bank0_da57 | CPU 0xda57 | body 0x0da57 | file 0x0da5b
 */

char bank0_da57(undefined1 param_1,undefined1 param_2,undefined1 param_3)

{
  *(undefined1 *)CONCAT11(param_1,param_2) = param_3;
  DAT_INTMEM_21 = DAT_INTMEM_21 + '\x01';
  return DAT_INTMEM_21;
}



/* FUNCTION bank0_da60 | CPU 0xda60 | body 0x0da60 | file 0x0da64
 */

char bank0_da60(void)

{
  return '\n' - (((0xd3 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank0_da6a | CPU 0xda6a | body 0x0da6a | file 0x0da6e
 */

char bank0_da6a(undefined1 param_1,undefined1 param_2)

{
  *(undefined1 *)CONCAT11(param_1,param_2) = 0xff;
  DAT_INTMEM_21 = DAT_INTMEM_21 + '\x01';
  return DAT_INTMEM_21;
}



/* FUNCTION bank0_da74 | CPU 0xda74 | body 0x0da74 | file 0x0da78
 */

char bank0_da74(void)

{
  return '\n' - (((0xb3 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank0_da7e | CPU 0xda7e | body 0x0da7e | file 0x0da82
 */

void bank0_da7e(byte param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  
  puVar2 = (undefined1 *)0x213;
  if (DAT_EXTMEM_0213 == '\0') {
    DAT_INTMEM_4d = DAT_EXTMEM_0213;
  }
  else {
    if (DAT_EXTMEM_0213 != '\x01') {
      return;
    }
    DAT_INTMEM_4d = -0x80;
  }
  if ((param_1 < 3) << 7 < '\0') {
    uVar1 = 0;
  }
  else {
    uVar1 = bank0_b82e(DAT_INTMEM_4d);
  }
  bank0_b7c4(uVar1);
  *puVar2 = 0x80;
  bank0_bd0b(3,3);
  return;
}



/* FUNCTION bank0_daba | CPU 0xdaba | body 0x0daba | file 0x0dabe
 */

void bank0_daba(undefined1 param_1,undefined1 param_2,undefined1 param_3,byte param_4)

{
  char cVar1;
  
  DAT_INTMEM_28 = 0;
  DAT_EXTMEM_0a8c = param_4;
  DAT_EXTMEM_0a8d = param_3;
  DAT_EXTMEM_0a8e = param_1;
  DAT_EXTMEM_0a8f = param_2;
  while( true ) {
    if (DAT_EXTMEM_0a8c <= DAT_INTMEM_28) {
      return;
    }
    cVar1 = '\x01';
    bank0_cf31(DAT_INTMEM_28 - DAT_EXTMEM_0a8c);
    if (cVar1 == '\0') break;
    bank0_e736(DAT_EXTMEM_0a8e,DAT_EXTMEM_0a8f,DAT_EXTMEM_0a8d);
    DAT_INTMEM_28 = DAT_INTMEM_28 + 1;
  }
  return;
}



/* FUNCTION bank0_daf5 | CPU 0xdaf5 | body 0x0daf5 | file 0x0daf9
 */

void bank0_daf5(char param_1,char param_2)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = 0;
  if (param_1 != '\0') {
    bVar2 = 0x10;
  }
  bVar1 = 0;
  if (param_2 != '\0') {
    bVar1 = 8;
  }
  DAT_EXTMEM_0a8c = param_2;
  bank0_a2a3(bVar1 | bVar2 | DAT_EXTMEM_0a0d,&UNK_CODE_0a0d);
  DAT_EXTMEM_0b86 = 8;
  bank0_cd81(DAT_EXTMEM_0a8c);
  bank0_a2a4();
  bank0_a3c4();
  bank0_cd81();
  return;
}



/* FUNCTION bank0_db30 | CPU 0xdb30 | body 0x0db30 | file 0x0db34
 */

void bank0_db30(void)

{
  byte bVar1;
  
  bank0_bc92(0xc20d);
  DAT_EXTMEM_ca69 = 0;
  DAT_EXTMEM_ca6a = 0x3f;
  DAT_EXTMEM_ca6b = 0;
  DAT_EXTMEM_ca6c = 0x4e;
  bank0_bcfa(0xcc37);
  bank0_bc88();
  call_bank1_e0c1(0);
  bank0_bc88(0xcc36);
  bank0_bcce();
  bVar1 = DAT_EXTMEM_e74b;
  DAT_EXTMEM_e74b = bVar1 & 0xef | 0x10;
  bank0_bcce();
  return;
}



/* FUNCTION bank0_program_image_offset_db6a | CPU 0xdb6a | body 0x0db6a | file 0x0db6e
 */

void bank0_program_image_offset_db6a(void)

{
  common_0e08(&UNK_CODE_0acd);
  if (DAT_EXTMEM_0004 == '\0') {
    common_0dc7(&UNK_CODE_0acd);
  }
  else {
    common_0dc7(&UNK_CODE_0acd);
  }
  PROGRAM_REMAINING_HIGH = DAT_EXTMEM_0ad1;
  bank0_b7dc(DAT_EXTMEM_0ad2);
  bank0_spi_program_driver_b168();
  return;
}



/* FUNCTION bank0_dba2 | CPU 0xdba2 | body 0x0dba2 | file 0x0dba6
 */

void bank0_dba2(void)

{
  byte bVar1;
  char cVar2;
  
  common_54e9(0xd2,0x24,0xff);
  bank0_e864();
  bank0_969b();
  bank0_b65b();
  bank0_9504();
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_9552();
  bank0_e655();
  cVar2 = '\r';
  bank0_95ad();
  bank0_e14d();
  if (cVar2 != '\0') {
    bank0_e747(2,0x30);
  }
  bank0_969b();
  return;
}



/* FUNCTION bank0_dbda | CPU 0xdbda | body 0x0dbda | file 0x0dbde
 */

void bank0_dbda(char param_1)

{
  char cVar1;
  char in_PSW;
  undefined1 *puVar2;
  
  cVar1 = DAT_EXTMEM_e400;
  if (-1 < cVar1) {
    return;
  }
  DAT_EXTMEM_0aec = bank0_96ec();
  DAT_EXTMEM_0aeb = param_1 + (-0x1c - (in_PSW >> 7));
  puVar2 = &DAT_EXTMEM_0aec;
  bank0_9675(DAT_EXTMEM_0aeb);
  if ((puVar2[1] & 0xf0) == 0x80) {
    DAT_EXTMEM_0af4 = 1;
  }
  else if ((puVar2[1] & 0xf0) == 0x50) {
    bank0_d59f(0x50);
  }
  return;
}



/* FUNCTION bank0_dc12 | CPU 0xdc12 | body 0x0dc12 | file 0x0dc16
 */

void bank0_dc12(void)

{
  if ((((DAT_EXTMEM_0b14 != '!') || (DAT_EXTMEM_0b18 != '\0')) || (DAT_EXTMEM_0b1a != '\0')) ||
     (DAT_EXTMEM_0b16 != '\0')) {
    return;
  }
  if (DAT_EXTMEM_0b37 != '\0') {
    DAT_EXTMEM_0b10 = 1;
  }
  bank0_c76f();
  common_49c3();
  bank0_a6f3();
  return;
}



/* FUNCTION bank0_dc49 | CPU 0xdc49 | body 0x0dc49 | file 0x0dc4d
 */

void bank0_dc49(char param_1)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ca00;
  DAT_EXTMEM_ca00 = bVar1 & 0xc0 | 7;
  DAT_EXTMEM_ca0a = 2;
  if (BANK0_R7 == '\x02') {
    bVar1 = DAT_EXTMEM_ca0e;
    if ((bVar1 >> 2 & 1) != 0) {
      return;
    }
  }
  else if (param_1 == '\x01') {
    bVar1 = DAT_EXTMEM_ca0d;
    if ((bVar1 >> 3 & 1) != 0) {
      return;
    }
  }
  else {
    bVar1 = DAT_EXTMEM_ca0d;
    if ((bVar1 >> 2 & 1) != 0) {
      return;
    }
  }
  return;
}



/* FUNCTION bank0_dc80 | CPU 0xdc80 | body 0x0dc80 | file 0x0dc84
 */

void bank0_dc80(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  
  bank0_e655();
  if ((DAT_EXTMEM_0af6 == 2) || (DAT_EXTMEM_0af6 == 3)) {
    DAT_EXTMEM_e420 = 0x80;
  }
  else {
    DAT_EXTMEM_e420 = 0x40;
  }
  uVar3 = 0xe420;
  bVar1 = DAT_EXTMEM_0af6;
  bank0_9603(1,0xf);
  bVar2 = bank0_96bc();
  bank0_96c5(bVar1 | bVar2,uVar3);
  return;
}



/* FUNCTION bank0_dc83 | CPU 0xdc83 | body 0x0dc83 | file 0x0dc87
 */

void bank0_dc83(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  
  if ((DAT_EXTMEM_0af6 == 2) || (DAT_EXTMEM_0af6 == 3)) {
    DAT_EXTMEM_e420 = 0x80;
  }
  else {
    DAT_EXTMEM_e420 = 0x40;
  }
  uVar3 = 0xe420;
  bVar1 = DAT_EXTMEM_0af6;
  bank0_9603(1,0xf);
  bVar2 = bank0_96bc();
  bank0_96c5(bVar1 | bVar2,uVar3);
  return;
}



/* FUNCTION bank0_dc87 | CPU 0xdc87 | body 0x0dc87 | file 0x0dc8b
 */

void bank0_dc87(void)

{
  byte bVar1;
  byte bVar2;
  undefined2 uVar3;
  
  if ((DAT_EXTMEM_0af6 == 2) || (DAT_EXTMEM_0af6 == 3)) {
    DAT_EXTMEM_e420 = 0x80;
  }
  else {
    DAT_EXTMEM_e420 = 0x40;
  }
  uVar3 = 0xe420;
  bVar1 = DAT_EXTMEM_0af6;
  bank0_9603();
  bVar2 = bank0_96bc();
  bank0_96c5(bVar1 | bVar2,uVar3);
  return;
}



/* FUNCTION bank0_dcb7 | CPU 0xdcb7 | body 0x0dcb7 | file 0x0dcbb
 */

void bank0_dcb7(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  
  if (DAT_EXTMEM_0b5a == '\x05') {
    puVar3 = &DAT_EXTMEM_e716;
    bVar1 = DAT_EXTMEM_e716;
    uVar2 = bank0_c981(bVar1 & 0xfc | 3);
    *puVar3 = uVar2;
    bank0_c96c();
    DAT_EXTMEM_0b27 = 4;
    bank0_cb53();
    DAT_EXTMEM_0b5a = 0;
    return;
  }
  bVar1 = DAT_EXTMEM_92e1;
  DAT_EXTMEM_92e1 = bVar1 & 0xbf | 0x40;
  DAT_EXTMEM_0b5a = DAT_EXTMEM_0b5a + '\x01';
  return;
}



/* FUNCTION bank0_dced | CPU 0xdced | body 0x0dced | file 0x0dcf1
 */

void bank0_dced(char param_1)

{
  if ((((DAT_EXTMEM_0b36 >> 5 & 1) == 0) || (param_1 == '\0')) || (param_1 == '\x02')) {
    DAT_EXTMEM_e7e3 = 0;
  }
  else {
    if (param_1 == '\x04') {
      DAT_EXTMEM_e7e3 = 0x30;
      return;
    }
    if (param_1 == '\x01') {
      DAT_EXTMEM_e7e3 = 0xcc;
      return;
    }
    if (param_1 == -1) {
      DAT_EXTMEM_e7e3 = 0xfc;
      return;
    }
  }
  return;
}



/* FUNCTION bank0_dd23 | CPU 0xdd23 | body 0x0dd23 | file 0x0dd27
 */

void bank0_dd23(char param_1)

{
  char cVar1;
  
  DAT_INTMEM_4e = 0;
  do {
    *(undefined1 *)CONCAT11(-0x4e - (((0xef < DAT_INTMEM_4e) << 7) >> 7),DAT_INTMEM_4e + 0x10) = 0;
    DAT_INTMEM_4e = DAT_INTMEM_4e + 1;
  } while (DAT_INTMEM_4e != 0xc);
  if (param_1 == '\x19') {
    DAT_EXTMEM_b210 = 0x33;
    bank0_9a08(0x19);
  }
  bank0_9975();
  do {
    cVar1 = bank0_99c3();
  } while (cVar1 == '\0');
  bank0_9a6d();
  return;
}



/* FUNCTION bank0_dd58 | CPU 0xdd58 | body 0x0dd58 | file 0x0dd5c
 */

void bank0_dd58(char param_1)

{
  char cVar1;
  
  cVar1 = bank0_967c();
  if ((cVar1 == -1 && param_1 == '\0') && (DAT_EXTMEM_0a29 < '\0')) {
    bank0_9708();
    bank0_dfd9(2);
    DAT_EXTMEM_e426 = 0;
    DAT_EXTMEM_e427 = 0;
    DAT_EXTMEM_e428 = 0x87;
    DAT_EXTMEM_e429 = 0x80;
    DAT_EXTMEM_0af0 = 10;
    return;
  }
  bank0_dc83();
  bank0_956e(2);
  return;
}



/* FUNCTION bank0_dd8d | CPU 0xdd8d | body 0x0dd8d | file 0x0dd91
 */

void bank0_dd8d(void)

{
  byte bVar1;
  char cVar2;
  
  bank0_9a74();
  cVar2 = '\x04';
  bank0_cf31();
  if (cVar2 != '\0') {
    return;
  }
  bVar1 = DAT_EXTMEM_800d;
  if ((bVar1 & 0x7f) != 0) {
    return;
  }
  cVar2 = DAT_EXTMEM_8008;
  if (((cVar2 == '\x01') && (cVar2 = DAT_EXTMEM_800a, cVar2 == '\x02')) &&
     (cVar2 = DAT_EXTMEM_8009, cVar2 == '\b')) {
    return;
  }
  return;
}



/* FUNCTION bank0_ddc1 | CPU 0xddc1 | body 0x0ddc1 | file 0x0ddc5
 */

void bank0_ddc1(void)

{
  byte bVar1;
  
  DAT_EXTMEM_0b81 = 0;
  DAT_EXTMEM_0b82 = 0;
  DAT_EXTMEM_0b83 = 0;
  DAT_EXTMEM_0b84 = 0;
  bank0_e641();
  bVar1 = DAT_EXTMEM_cd30;
  DAT_EXTMEM_cd30 = bVar1 & 0xf8 | 5;
  DAT_EXTMEM_cd32 = 0;
  DAT_EXTMEM_cd33 = 199;
  bVar1 = DAT_EXTMEM_cc2a;
  DAT_EXTMEM_cc2a = bVar1 & 0xf8 | 4;
  DAT_EXTMEM_cc2c = 199;
  DAT_EXTMEM_cc2d = 199;
  bank0_c1f5();
  return;
}



/* FUNCTION bank0_ddf5 | CPU 0xddf5 | body 0x0ddf5 | file 0x0ddf9
 */

void bank0_ddf5(void)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  
  if ((DAT_EXTMEM_0af6 == 2) || (DAT_EXTMEM_0af6 == 3)) {
    DAT_EXTMEM_e420 = 0x80;
  }
  else {
    DAT_EXTMEM_e420 = 0x40;
  }
  pbVar3 = &DAT_EXTMEM_e420;
  bVar1 = DAT_EXTMEM_0af6;
  bank0_9603();
  *pbVar3 = *pbVar3 | 0x80;
  bVar2 = bank0_96bc();
  bank0_96c5(bVar1 | bVar2,pbVar3);
  return;
}



/* FUNCTION bank0_de29 | CPU 0xde29 | body 0x0de29 | file 0x0de2d
 */

void bank0_de29(char param_1)

{
  DAT_EXTMEM_0a91 = DAT_INTMEM_65;
  bank0_e7c9();
  if (param_1 == '\0') {
    DAT_INTMEM_65 = DAT_EXTMEM_0a91;
    common_0dc7();
    common_0dd3(0x66);
    common_0d4b();
    common_0e08(0xb220);
    bank0_e85c();
    return;
  }
  return;
}



/* FUNCTION bank0_de5c | CPU 0xde5c | body 0x0de5c | file 0x0de60
 */

void bank0_de5c(void)

{
  byte *pbVar1;
  
  for (pbVar1 = BYTE_ARRAY_CODE_de63; (*pbVar1 != 0 || (pbVar1[1] != 0)); pbVar1 = pbVar1 + 3) {
    if (pbVar1[2] == DAT_EXTMEM_0b15) goto LAB_CODE_0e42;
  }
  pbVar1 = pbVar1 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar1)();
  return;
}



/* FUNCTION bank0_de8e | CPU 0xde8e | body 0x0de8e | file 0x0de92
 */

void bank0_de8e(byte param_1)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = (char)((ushort)param_1 * 0x5a);
  bank0_e457((char)((ushort)param_1 * 0x5a >> 8) + (-1 - (((cVar2 != '\0') << 7) >> 7)),cVar2 + -1,5
            );
  do {
    bank0_b7bf();
    bank0_b80d();
    bank0_bd0b();
    if ((DAT_EXTMEM_7000 & 1) != 1) {
      bank0_e824();
      return;
    }
    bVar1 = DAT_EXTMEM_cc11;
  } while ((bVar1 >> 1 & 1) == 0);
  return;
}



/* FUNCTION bank0_dec0 | CPU 0xdec0 | body 0x0dec0 | file 0x0dec4
 */

void bank0_dec0(void)

{
  byte bVar1;
  
  if (DAT_EXTMEM_0ae8 != '\0') {
    bank0_958d();
    bVar1 = DAT_EXTMEM_9100;
    if ((bVar1 & 3) != 2) {
      if (DAT_EXTMEM_0ae8 == '\x02') {
        bank0_e473(0x3c);
        bank0_bd94();
        return;
      }
      if (DAT_EXTMEM_0ae8 != '\x03') {
        return;
      }
    }
    bank0_e473(0xff);
  }
  return;
}



/* FUNCTION bank0_def1 | CPU 0xdef1 | body 0x0def1 | file 0x0def5
 */

void bank0_def1(void)

{
  byte bVar1;
  
  common_54e9(0xc3,0x24,0xff);
  bank0_969b();
  bank0_b65b();
  bank0_9504();
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_9552();
  bank0_969b();
  bank0_e758();
  bank0_e747(0x18,0x9c);
  DAT_EXTMEM_0ae9 = 1;
  return;
}



/* FUNCTION bank0_df21 | CPU 0xdf21 | body 0x0df21 | file 0x0df25
 */

void bank0_df21(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = DAT_EXTMEM_0b85 != '\0';
  if (DAT_EXTMEM_0b86 != '\0') {
    bVar1 = bVar1 | 2;
  }
  if (DAT_EXTMEM_0b87 != '\0') {
    bVar1 = bVar1 | 4;
  }
  if (DAT_EXTMEM_0b88 != '\0') {
    bVar1 = bVar1 | 8;
  }
  bVar2 = bank0_a2e1(bVar1);
  common_0c29(bVar2 & 0xf0 | bVar1);
  return;
}



/* FUNCTION bank0_df51 | CPU 0xdf51 | body 0x0df51 | file 0x0df55
 */

void bank0_df51(void)

{
  if ((((DAT_EXTMEM_0b14 == -0x5f) && (DAT_EXTMEM_0b18 == '\0')) && (DAT_EXTMEM_0b1a == '\x01')) &&
     (DAT_EXTMEM_0b16 == '\0')) {
    DAT_EXTMEM_9003 = 0;
    DAT_EXTMEM_9004 = 1;
    DAT_EXTMEM_9e00 = 0;
    return;
  }
  return;
}



/* FUNCTION bank0_df80 | CPU 0xdf80 | body 0x0df80 | file 0x0df84
 */

void bank0_df80(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e402;
  if (((((bVar1 & 2) == 0) && (bVar1 = DAT_EXTMEM_e41c, (bVar1 & 1) != 1)) &&
      (bVar1 = DAT_EXTMEM_e402, (bVar1 & 4) == 0)) && (bVar1 = DAT_EXTMEM_e402, (bVar1 & 8) == 0)) {
    return;
  }
  return;
}



/* FUNCTION bank0_dfad | CPU 0xdfad | body 0x0dfad | file 0x0dfb1
 */

bool bank0_dfad(byte param_1,char param_2)

{
  undefined1 uVar1;
  
  if (param_2 == '\x01') {
    uVar1 = 10;
  }
  else {
    if (param_2 != '\x02') {
      if (param_2 == '\0') {
        return CARRY1(param_1,param_1);
      }
      return false;
    }
    uVar1 = 100;
    param_1 = BANK0_R5;
  }
  uVar1 = common_0c40(0,uVar1,0,param_1);
  return (bool)uVar1;
}



/* FUNCTION bank0_dfd9 | CPU 0xdfd9 | body 0x0dfd9 | file 0x0dfdd
 */

void bank0_dfd9(byte param_1)

{
  DAT_EXTMEM_e422 = BANK0_R5 << 6 | param_1 & 0xcf;
  if (DAT_EXTMEM_0af6 == '\x01') {
    DAT_EXTMEM_e423 = 0x80;
  }
  else {
    DAT_EXTMEM_e423 = 0xa8;
  }
  DAT_EXTMEM_e424 = 0;
  DAT_EXTMEM_e425 = 0xff;
  return;
}



