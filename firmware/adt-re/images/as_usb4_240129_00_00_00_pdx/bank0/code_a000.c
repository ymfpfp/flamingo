/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_a014 | CPU 0xa014 | body 0x0a014 | file 0x0a018
 */

void bank0_a014(undefined1 param_1)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined1 *puVar5;
  byte *pbVar6;
  char *pcVar7;
  
  bank0_e690();
  bank0_9a74();
  cVar2 = '@';
  bank0_cf31();
  if (cVar2 != '\0') {
    return;
  }
  bank0_d3ec();
  uVar3 = DAT_EXTMEM_8037;
  bank0_9932();
  puVar5 = &DAT_EXTMEM_0877;
  common_0e14();
  *puVar5 = uVar3;
  pbVar6 = (byte *)0x8037;
  bVar4 = DAT_EXTMEM_8037;
  while (bVar4 != 0) {
    cVar2 = *(char *)CONCAT11(-0x80 - (((0xfc < bVar4) << 7) >> 7),bVar4 + 3);
    if (cVar2 == '\x05') {
      bank0_992c();
      puVar5 = &DAT_EXTMEM_0879;
LAB_CODE_a077:
      common_0e14();
      *puVar5 = param_1;
    }
    else {
      if (cVar2 == '\x10') {
        bank0_992c();
        puVar5 = &DAT_EXTMEM_087b;
        goto LAB_CODE_a077;
      }
      if (cVar2 == '\x11') {
        bank0_992c();
        puVar5 = &DAT_EXTMEM_087a;
        goto LAB_CODE_a077;
      }
      if (cVar2 == '\x01') {
        bank0_992c();
        puVar5 = &DAT_EXTMEM_0878;
        goto LAB_CODE_a077;
      }
    }
    pbVar6 = (byte *)CONCAT11(-0x80 - (((0xfd < bVar4) << 7) >> 7),bVar4 + 2);
    bVar4 = *pbVar6;
  }
  DAT_INTMEM_63 = 0;
  DAT_INTMEM_64 = 0x40;
  cVar2 = '\0';
  do {
    if (DAT_INTMEM_64 == 0 && DAT_INTMEM_63 == 0) {
      bank0_9932();
      cVar2 = bank0_99e8();
      if (cVar2 != '\0') {
        bank0_99b1();
        cVar2 = '\x0f';
        bank0_cf31();
        if (cVar2 != '\0') {
          return;
        }
        bVar4 = DAT_EXTMEM_800e;
        bVar4 = bVar4 >> 2 & 3;
        pbVar6 = &DAT_EXTMEM_0882;
        bank0_993c(DAT_EXTMEM_0864);
        *pbVar6 = bVar4;
        bVar4 = DAT_EXTMEM_8007;
        bVar4 = bVar4 & 7;
        pbVar6 = &DAT_EXTMEM_0883;
        bank0_99e1();
        *pbVar6 = bVar4;
      }
      bank0_98fb();
      if (pbVar6[1] != 0 || *pbVar6 != 0) {
        DAT_INTMEM_63 = BANK0_R6;
        DAT_INTMEM_64 = BANK0_R7;
        cVar2 = '\x04';
        bank0_cf31();
        if (cVar2 != '\0') {
          return;
        }
        bVar4 = DAT_EXTMEM_8007;
        bVar4 = bVar4 & 0x1f;
        bank0_9932();
        pbVar6 = &DAT_EXTMEM_0884;
        common_0e14();
        *pbVar6 = bVar4;
      }
      return;
    }
    bank0_e7c9();
    if (cVar2 != '\0') {
      return;
    }
    cVar1 = DAT_EXTMEM_b222;
    cVar2 = DAT_EXTMEM_b223;
    if (cVar1 == '\0') {
      if (cVar2 == '\x18') {
        bank0_9a44();
        bank0_9932();
        pcVar7 = (char *)0x880;
      }
      else if (cVar2 == '\x1e') {
        bank0_9a44();
        bank0_9932();
        pcVar7 = &DAT_EXTMEM_087e;
      }
      else {
        if (cVar2 != '\x01') goto LAB_CODE_a0e0;
        bank0_9a44();
        bank0_9932();
        pcVar7 = &DAT_EXTMEM_087c;
      }
      common_0e14();
      *pcVar7 = cVar1;
      pcVar7[1] = cVar2;
    }
LAB_CODE_a0e0:
    bVar4 = DAT_EXTMEM_b220;
    pbVar6 = (byte *)0xb221;
    DAT_INTMEM_64 = DAT_EXTMEM_b221;
    cVar1 = '\x06';
    do {
      DAT_INTMEM_63 = bVar4 >> 1;
      DAT_INTMEM_64 = DAT_INTMEM_64 >> 1 | bVar4 << 7;
      cVar1 = cVar1 + -1;
      bVar4 = DAT_INTMEM_63;
    } while (cVar1 != '\0');
  } while( true );
}



/* FUNCTION bank0_a165 | CPU 0xa165 | body 0x0a165 | file 0x0a169
 */

byte bank0_a165(char param_1,char param_2)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  byte bVar5;
  char cVar6;
  char *pcVar7;
  
  DAT_EXTMEM_0865 = param_1 + '\x01';
  DAT_INTMEM_25 = 0;
  DAT_INTMEM_26 = param_2;
  DAT_EXTMEM_0864 = param_1;
  DAT_EXTMEM_0a8b = param_2;
  do {
    DAT_INTMEM_61 = DAT_EXTMEM_0a8b;
    DAT_INTMEM_62 = DAT_INTMEM_25 << 3;
    DAT_INTMEM_63 = 0;
    puVar4 = &DAT_INTMEM_64;
    DAT_INTMEM_64 = 0;
    bVar5 = 1;
    bank0_cf31();
    if (bVar5 == 0) {
      bank0_dd8d();
      if ((bVar5 ^ 1) != 0) {
        return bVar5 ^ 1;
      }
      bank0_9a62();
      DAT_INTMEM_26 = DAT_INTMEM_26 + '\x01';
      DAT_EXTMEM_0a8f = DAT_INTMEM_25 << 3;
      bank0_e5bf(DAT_EXTMEM_0a8b,1,DAT_EXTMEM_0864);
      bank0_e690();
      uVar3 = BANK0_R5;
      uVar2 = BANK0_R4;
      common_0e08(&UNK_CODE_0a8f,0,0,0,DAT_INTMEM_26);
      cVar6 = DAT_EXTMEM_0a8b;
      BANK0_R4 = uVar2;
      BANK0_R5 = uVar3;
      bVar5 = bank0_d90a();
      if (cVar6 == -1) {
        return bVar5;
      }
      bank0_99ce();
      *puVar4 = 1;
      bVar5 = 6;
      bank0_9924(0,4);
      bank0_e85c();
      if (bVar5 != 0) {
        return bVar5;
      }
      bank0_a014();
      if (bVar5 != 0) {
        return bVar5;
      }
      DAT_INTMEM_61 = DAT_INTMEM_26;
      DAT_INTMEM_62 = 0;
      DAT_INTMEM_63 = 0;
      DAT_INTMEM_64 = 0;
      cVar6 = '\b';
      bank0_daba(0,199,4);
      if ((cVar6 == '\0') &&
         ((cVar1 = DAT_EXTMEM_8002, cVar1 != '\0' || (cVar1 = DAT_EXTMEM_8003, cVar1 != '\0')))) {
        bank0_9a62();
        bank0_d3ec();
        DAT_INTMEM_27 = 0;
        do {
          DAT_INTMEM_62 = DAT_INTMEM_62 & 0xf8 | DAT_INTMEM_27;
          bank0_dd8d();
          if (cVar6 == '\x02') {
            DAT_EXTMEM_0a8f = DAT_INTMEM_62;
            bank0_e5bf(DAT_INTMEM_26,2,DAT_EXTMEM_0864);
            pcVar7 = &DAT_EXTMEM_0864;
            cVar6 = DAT_EXTMEM_0864 + -1;
            bank0_994f(DAT_EXTMEM_0864);
            *pcVar7 = cVar6;
            bVar5 = DAT_EXTMEM_09a3;
            *(char *)CONCAT11('\b' - (((0x99 < DAT_EXTMEM_09a3) << 7) >> 7),DAT_EXTMEM_09a3 + 0x66)
                 = DAT_EXTMEM_0864;
            cVar6 = bVar5 + 1;
            pcVar7 = &DAT_EXTMEM_0873;
            bank0_9997();
            *pcVar7 = cVar6;
            DAT_EXTMEM_09a3 = DAT_EXTMEM_09a3 + 1;
            break;
          }
          DAT_INTMEM_27 = DAT_INTMEM_27 + 1;
        } while ((DAT_INTMEM_27 < 8) << 7 < '\0');
      }
    }
    bVar5 = DAT_INTMEM_25;
    DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
    if (0x1f < DAT_INTMEM_25) {
      return bVar5 - 0x1f;
    }
  } while( true );
}



/* FUNCTION bank0_a2a3 | CPU 0xa2a3 | body 0x0a2a3 | file 0x0a2a7
 */

void bank0_a2a3(undefined1 param_1,undefined1 *param_2)

{
  char cVar1;
  byte bVar2;
  
  *param_2 = param_1;
  cVar1 = '5';
  bVar2 = common_0c0b(0x35,0x12,2);
  common_0c29(bVar2 & 0xc0 | 1);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0x3f | 0x40);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xd2,cVar1);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xe0);
  return;
}



/* FUNCTION bank0_a2a4 | CPU 0xa2a4 | body 0x0a2a4 | file 0x0a2a8
 */

void bank0_a2a4(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = '5';
  bVar2 = common_0c0b(0x35,0x12,2);
  common_0c29(bVar2 & 0xc0 | 1);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0x3f | 0x40);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xd2,cVar1);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xe0);
  return;
}



/* FUNCTION bank0_a2c0 | CPU 0xa2c0 | body 0x0a2c0 | file 0x0a2c4
 */

void bank0_a2c0(char param_1)

{
  byte bVar1;
  
  param_1 = param_1 + '\x01';
  common_0c29(param_1);
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank0_a2c1 | CPU 0xa2c1 | body 0x0a2c1 | file 0x0a2c5
 */

void bank0_a2c1(char param_1)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank0_a2cd | CPU 0xa2cd | body 0x0a2cd | file 0x0a2d1
 */

void bank0_a2cd(void)

{
  char cVar1;
  
  cVar1 = '<';
  common_0c29(0xcc,0x3c);
  cVar1 = cVar1 + '\x01';
  common_0c29(cVar1);
  common_0c29(8,cVar1 + '\x01');
  bank0_e716();
  common_0c0b(0x34,0x12,2);
  return;
}



/* FUNCTION bank0_a2da | CPU 0xa2da | body 0x0a2da | file 0x0a2de
 */

void bank0_a2da(char param_1)

{
  common_0c29(param_1 + '\x01');
  bank0_e716();
  common_0c0b(0x34,0x12,2);
  return;
}



/* FUNCTION bank0_a2db | CPU 0xa2db | body 0x0a2db | file 0x0a2df
 */

void bank0_a2db(void)

{
  common_0c29();
  bank0_e716();
  common_0c0b(0x34,0x12,2);
  return;
}



/* FUNCTION bank0_a2e1 | CPU 0xa2e1 | body 0x0a2e1 | file 0x0a2e5
 */

void bank0_a2e1(void)

{
  common_0c0b(0x34,0x12,2);
  return;
}



/* FUNCTION bank0_a2e3 | CPU 0xa2e3 | body 0x0a2e3 | file 0x0a2e7
 */

void bank0_a2e3(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_a2ea | CPU 0xa2ea | body 0x0a2ea | file 0x0a2ee
 */

void bank0_a2ea(byte param_1,char param_2)

{
  byte bVar1;
  
  common_0c29(param_1 & 0xf0 | 0xf);
  bVar1 = common_0c0b(param_2 + '\x01');
  common_0c29(bVar1 & 0x3f | 0x80);
  return;
}



/* FUNCTION bank0_a2ee | CPU 0xa2ee | body 0x0a2ee | file 0x0a2f2
 */

void bank0_a2ee(char param_1)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0x3f | 0x80);
  return;
}



/* FUNCTION bank0_a2f2 | CPU 0xa2f2 | body 0x0a2f2 | file 0x0a2f6
 */

void bank0_a2f2(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0x3f | 0x80);
  return;
}



/* FUNCTION bank0_a2fe | CPU 0xa2fe | body 0x0a2fe | file 0x0a302
 */

void bank0_a2fe(char param_1)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xc0 | 4);
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0x3f | 0x40);
  return;
}



/* FUNCTION bank0_a309 | CPU 0xa309 | body 0x0a309 | file 0x0a30d
 */

void bank0_a309(void)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0x3f | 0x40);
  return;
}



/* FUNCTION bank0_a316 | CPU 0xa316 | body 0x0a316 | file 0x0a31a
 */

void bank0_a316(void)

{
  common_0c0b(0x35,0x12,2);
  return;
}



/* FUNCTION bank0_a318 | CPU 0xa318 | body 0x0a318 | file 0x0a31c
 */

void bank0_a318(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_a31f | CPU 0xa31f | body 0x0a31f | file 0x0a323
 */

void bank0_a31f(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_a326 | CPU 0xa326 | body 0x0a326 | file 0x0a32a
 */

void bank0_a326(byte param_1,char param_2)

{
  common_0c29(param_1 & 0xf0 | 0xf);
  common_0c0b(param_2 + '\x01');
  return;
}



/* FUNCTION bank0_a32a | CPU 0xa32a | body 0x0a32a | file 0x0a32e
 */

void bank0_a32a(char param_1)

{
  common_0c29();
  common_0c0b(param_1 + '\x01');
  return;
}



/* FUNCTION bank0_a331 | CPU 0xa331 | body 0x0a331 | file 0x0a335
 */

void bank0_a331(void)

{
  common_0c0b(0x4e,0x12,2);
  return;
}



/* FUNCTION bank0_a333 | CPU 0xa333 | body 0x0a333 | file 0x0a337
 */

void bank0_a333(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_a33a | CPU 0xa33a | body 0x0a33a | file 0x0a33e
 */

void bank0_a33a(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xfd | 2);
  common_0c0b();
  return;
}



/* FUNCTION bank0_a341 | CPU 0xa341 | body 0x0a341 | file 0x0a345
 */

void bank0_a341(void)

{
  common_0c29();
  common_0c0b();
  return;
}



/* FUNCTION bank0_a347 | CPU 0xa347 | body 0x0a347 | file 0x0a34b
 */

void bank0_a347(void)

{
  char cVar1;
  
  cVar1 = '<';
  common_0c29(0x66,0x3c);
  common_0c29(cVar1 + '\x01');
  return;
}



/* FUNCTION bank0_a349 | CPU 0xa349 | body 0x0a349 | file 0x0a34d
 */

void bank0_a349(void)

{
  char cVar1;
  
  cVar1 = '<';
  common_0c29(0x3c);
  common_0c29(cVar1 + '\x01');
  return;
}



/* FUNCTION bank0_a34b | CPU 0xa34b | body 0x0a34b | file 0x0a34f
 */

void bank0_a34b(char param_1)

{
  common_0c29();
  common_0c29(param_1 + '\x01');
  return;
}



/* FUNCTION bank0_a354 | CPU 0xa354 | body 0x0a354 | file 0x0a358
 */

void bank0_a354(void)

{
  common_0c0b(0x40,0x12,2);
  return;
}



/* FUNCTION bank0_a356 | CPU 0xa356 | body 0x0a356 | file 0x0a35a
 */

void bank0_a356(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_a35d | CPU 0xa35d | body 0x0a35d | file 0x0a361
 */

void bank0_a35d(undefined1 param_1)

{
  DAT_EXTMEM_0b86 = param_1;
  bank0_cd81(BANK0_R5);
  return;
}



/* FUNCTION bank0_a366 | CPU 0xa366 | body 0x0a366 | file 0x0a36a
 */

void bank0_a366(void)

{
  return;
}



/* FUNCTION bank0_a36d | CPU 0xa36d | body 0x0a36d | file 0x0a371
 */

undefined1 bank0_a36d(void)

{
  common_0c29(0x3c);
  common_0c0b(0x41);
  return DAT_EXTMEM_0b86;
}



/* FUNCTION bank0_a37d | CPU 0xa37d | body 0x0a37d | file 0x0a381
 */

undefined1 bank0_a37d(void)

{
  common_0c29(0x3d);
  common_0c0b(0x42);
  return DAT_EXTMEM_0b87;
}



/* FUNCTION bank0_a38d | CPU 0xa38d | body 0x0a38d | file 0x0a391
 */

undefined1 bank0_a38d(void)

{
  common_0c29(0x3e);
  common_0c0b(0x43);
  return DAT_EXTMEM_0b88;
}



/* FUNCTION bank0_a39d | CPU 0xa39d | body 0x0a39d | file 0x0a3a1
 */

void bank0_a39d(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_a3a4 | CPU 0xa3a4 | body 0x0a3a4 | file 0x0a3a8
 */

void bank0_a3a4(void)

{
  common_0c29(1,0x12,2);
  return;
}



/* FUNCTION bank0_a3ad | CPU 0xa3ad | body 0x0a3ad | file 0x0a3b1
 */

void bank0_a3ad(void)

{
  common_0c29(DAT_EXTMEM_0b6a);
  return;
}



/* FUNCTION bank0_a3b4 | CPU 0xa3b4 | body 0x0a3b4 | file 0x0a3b8
 */

undefined1 bank0_a3b4(void)

{
  common_0c29(0x7b);
  return 1;
}



/* FUNCTION bank0_a3b6 | CPU 0xa3b6 | body 0x0a3b6 | file 0x0a3ba
 */

undefined1 bank0_a3b6(void)

{
  common_0c29();
  return 1;
}



/* FUNCTION bank0_a3bd | CPU 0xa3bd | body 0x0a3bd | file 0x0a3c1
 */

void bank0_a3bd(byte param_1)

{
  common_0c29(param_1 & 0xef | 0x10);
  return;
}



/* FUNCTION bank0_a3c4 | CPU 0xa3c4 | body 0x0a3c4 | file 0x0a3c8
 */

void bank0_a3c4(void)

{
  DAT_EXTMEM_0b86 = 0x10;
  return;
}



/* FUNCTION bank0_a3c6 | CPU 0xa3c6 | body 0x0a3c6 | file 0x0a3ca
 */

void bank0_a3c6(undefined1 param_1)

{
  DAT_EXTMEM_0b86 = param_1;
  return;
}



/* FUNCTION bank0_a3cd | CPU 0xa3cd | body 0x0a3cd | file 0x0a3d1
 */

void bank0_a3cd(byte param_1)

{
  common_0c29(param_1 & 0xf0 | 0xc);
  return;
}



/* FUNCTION bank0_a3d7 | CPU 0xa3d7 | body 0x0a3d7 | file 0x0a3db
 */

void bank0_a3d7(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  
  if ((DAT_EXTMEM_0b36 & 1) != 0) {
    bVar2 = DAT_EXTMEM_e716;
    DAT_EXTMEM_e716 = bVar2 & 0xfc | 3;
    bVar2 = DAT_EXTMEM_ca81;
    DAT_EXTMEM_ca81 = bVar2 & 0xfe;
    bVar2 = DAT_EXTMEM_ca06;
    DAT_EXTMEM_ca06 = bVar2 & 0x1f | 0x60;
  }
  bank0_dced(0);
  bank0_e6dc(1);
  call_bank1_e0c1(0);
  if (DAT_EXTMEM_0ae6 == '\0') {
    if (DAT_EXTMEM_0ae5 == '\0') {
      return;
    }
    DAT_EXTMEM_0a2a = 0x81;
    DAT_EXTMEM_0a2b = 2;
  }
  else {
    DAT_EXTMEM_0a2a = DAT_EXTMEM_0a29 & 3;
    if (DAT_EXTMEM_0a24 == '\x03') {
      if (DAT_EXTMEM_0aea == '\0') {
        DAT_EXTMEM_0a2a = 2;
        DAT_EXTMEM_0a2b = 1;
      }
      else {
        DAT_EXTMEM_0a2a = 1;
        DAT_EXTMEM_0a2b = 2;
      }
    }
    if (DAT_EXTMEM_0a2a >> 1 != 0) {
      bVar2 = DAT_EXTMEM_e716;
      DAT_EXTMEM_e716 = bVar2 & 0xfc;
      bVar2 = DAT_EXTMEM_e716;
      DAT_EXTMEM_e716 = bVar2 & 0xfc | 3;
      common_0c29(2,0xd8,0x28,2);
    }
  }
  call_bank1_edb2();
  bVar2 = bank0_b9d1();
  common_0c29(bVar2 & 0xfd | 2);
  call_bank1_e5b3();
  uVar1 = 1;
  if ((DAT_EXTMEM_0a2a >> 1 & 1) != 0) {
    uVar1 = 2;
  }
  bank0_dced(uVar1);
  cVar3 = bank0_ba1f();
  if (cVar3 != '\0') {
    bank0_ba13();
    common_0c29();
    bVar2 = bank0_b9d3();
    common_0c29(bVar2 & 0xfb);
    bVar2 = DAT_EXTMEM_ca06;
    DAT_EXTMEM_ca06 = bVar2 & 0xef;
    if ((DAT_EXTMEM_0b36 >> 4 & 1) != 0) {
      bank0_e6c9();
      bVar2 = DAT_EXTMEM_cc30;
      DAT_EXTMEM_cc30 = bVar2 & 0xfe;
      bVar2 = DAT_EXTMEM_e710;
      DAT_EXTMEM_e710 = bVar2 & 0xe0 | 0x1f;
    }
    call_bank1_ee77();
  }
  if ((DAT_EXTMEM_0a2a >> 1 & 1) != 0) {
    if ((DAT_EXTMEM_0a2a & 0x81) == 0) {
      bVar2 = bank0_ba13(DAT_EXTMEM_0a2a);
      common_0c29(bVar2 | 8);
    }
    bVar2 = DAT_EXTMEM_924c;
    DAT_EXTMEM_924c = bVar2 & 0xf7 | 8;
    bVar2 = bank0_b9d1();
    common_0c29(bVar2 & 0xfb | 4);
  }
  bank0_cc6d();
  bank0_c17f();
  call_bank1_d61d();
  DAT_EXTMEM_07ff = 0;
  call_bank1_b0fa();
  call_bank1_bb6d();
  return;
}



/* FUNCTION bank0_a4ff | CPU 0xa4ff | body 0x0a4ff | file 0x0a503
 */

void bank0_a4ff(void)

{
  byte bVar1;
  byte *pbVar2;
  
  DAT_EXTMEM_0b57 = 0;
  DAT_EXTMEM_0b5f = 1;
  bVar1 = DAT_EXTMEM_9002;
  DAT_EXTMEM_9002 = bVar1 & 0xfd;
  if (DAT_EXTMEM_0b2a == '\0') {
    bVar1 = DAT_EXTMEM_92c4;
    DAT_EXTMEM_92c4 = bVar1 & 0xfe;
    DAT_EXTMEM_cc17 = 4;
    DAT_EXTMEM_cc17 = 2;
  }
  DAT_EXTMEM_0b61 = 0;
  bVar1 = DAT_EXTMEM_9220;
  if ((bVar1 >> 2 & 1) != 0) {
    bVar1 = DAT_EXTMEM_9220;
    DAT_EXTMEM_9220 = bVar1 & 0xfb;
  }
  DAT_EXTMEM_0b1c = 0;
  do {
    DAT_EXTMEM_9091 = 1;
    bVar1 = 0;
    do {
      *(undefined1 *)CONCAT11('\v' - (((0xeb < bVar1) << 7) >> 7),bVar1 + 0x14) =
           *(undefined1 *)CONCAT11(-0x6f - (((0xfb < bVar1) << 7) >> 7),bVar1 + 4);
      bVar1 = bVar1 + 1;
    } while (bVar1 != 8);
    bVar1 = DAT_EXTMEM_9091;
  } while ((bVar1 & 1) == 1);
  for (pbVar2 = BYTE_ARRAY_CODE_a56e; (*pbVar2 != 0 || (pbVar2[1] != 0)); pbVar2 = pbVar2 + 3) {
    if (pbVar2[2] == DAT_EXTMEM_0b15) goto LAB_CODE_0e42;
  }
  pbVar2 = pbVar2 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar2)();
  return;
}



/* FUNCTION bank0_a5ff | CPU 0xa5ff | body 0x0a5ff | file 0x0a603
 */

void bank0_a5ff(void)

{
  DAT_EXTMEM_0b1c = 1;
  DAT_EXTMEM_0b23 = 0;
  return;
}



/* FUNCTION bank0_a601 | CPU 0xa601 | body 0x0a601 | file 0x0a605
 */

void bank0_a601(undefined1 param_1)

{
  DAT_EXTMEM_0b1c = param_1;
  DAT_EXTMEM_0b23 = 0;
  return;
}



/* FUNCTION bank0_a605 | CPU 0xa605 | body 0x0a605 | file 0x0a609
 */

void bank0_a605(void)

{
  DAT_EXTMEM_0b23 = 0;
  return;
}



/* FUNCTION bank0_a60c | CPU 0xa60c | body 0x0a60c | file 0x0a610
 */

char bank0_a60c(char param_1)

{
  char in_PSW;
  
  return (param_1 - ('Y' - (in_PSW >> 7))) + -0x62;
}



/* FUNCTION bank0_a60e | CPU 0xa60e | body 0x0a60e | file 0x0a612
 */

char bank0_a60e(char param_1)

{
  return param_1 + -0x62;
}



/* FUNCTION bank0_a60f | CPU 0xa60f | body 0x0a60f | file 0x0a613
 */

char bank0_a60f(char param_1)

{
  return param_1 + -0x62;
}



/* FUNCTION bank0_a610 | CPU 0xa610 | body 0x0a610 | file 0x0a614
 */

char bank0_a610(byte param_1,char param_2,byte param_3)

{
  return (param_2 - ((CARRY1(param_1,param_3) << 7) >> 7)) + -0x62;
}



/* FUNCTION bank0_a619 | CPU 0xa619 | body 0x0a619 | file 0x0a61d
 */

void bank0_a619(char param_1,undefined1 param_2,undefined1 param_3)

{
  char in_PSW;
  
  *(undefined1 *)CONCAT11((param_1 - ('Z' - (in_PSW >> 7))) + -0x62,param_2) = param_3;
  return;
}



/* FUNCTION bank0_a61d | CPU 0xa61d | body 0x0a61d | file 0x0a621
 */

void bank0_a61d(byte param_1,char param_2,byte param_3,undefined1 param_4)

{
  *(undefined1 *)
   CONCAT11((param_2 - ((CARRY1(param_1,param_3) << 7) >> 7)) + -0x62,param_1 + param_3) = param_4;
  return;
}



/* FUNCTION bank0_a628 | CPU 0xa628 | body 0x0a628 | file 0x0a62c
 */

byte bank0_a628(void)

{
  byte bVar1;
  
  DAT_EXTMEM_0b1c = 1;
  bVar1 = DAT_EXTMEM_9100;
  return bVar1 & 3;
}



/* FUNCTION bank0_a62e | CPU 0xa62e | body 0x0a62e | file 0x0a632
 */

byte bank0_a62e(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9100;
  return bVar1 & 3;
}



/* FUNCTION bank0_a635 | CPU 0xa635 | body 0x0a635 | file 0x0a639
 */

byte bank0_a635(void)

{
  return DAT_EXTMEM_0b37 & DAT_EXTMEM_0b10;
}



/* FUNCTION bank0_a641 | CPU 0xa641 | body 0x0a641 | file 0x0a645
 */

byte bank0_a641(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9000;
  DAT_EXTMEM_9000 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_924c;
  return bVar1 & 0xfe;
}



/* FUNCTION bank0_a647 | CPU 0xa647 | body 0x0a647 | file 0x0a64b
 */

byte bank0_a647(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_924c;
  return bVar1 & 0xfe;
}



/* FUNCTION bank0_a64f | CPU 0xa64f | body 0x0a64f | file 0x0a653
 */

void bank0_a64f(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9002;
  DAT_EXTMEM_9002 = bVar1 & 0xfd | 2;
  DAT_EXTMEM_9092 = 2;
  return;
}



/* FUNCTION bank0_a65a | CPU 0xa65a | body 0x0a65a | file 0x0a65e
 */

void bank0_a65a(undefined1 param_1)

{
  DAT_EXTMEM_9092 = param_1;
  return;
}



/* FUNCTION bank0_a662 | CPU 0xa662 | body 0x0a662 | file 0x0a666
 */

void bank0_a662(void)

{
  DAT_EXTMEM_9e16 = 0x40;
  DAT_EXTMEM_9e17 = 0;
  DAT_EXTMEM_9e1d = 0x40;
  DAT_EXTMEM_9e1e = 0;
  return;
}



/* FUNCTION bank0_a675 | CPU 0xa675 | body 0x0a675 | file 0x0a679
 */

void bank0_a675(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_905f;
  DAT_EXTMEM_905f = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_905d;
  DAT_EXTMEM_905d = bVar1 & 0xfe;
  DAT_EXTMEM_90e3 = 1;
  DAT_EXTMEM_90a0 = 1;
  return;
}



/* FUNCTION bank0_a68e | CPU 0xa68e | body 0x0a68e | file 0x0a692
 */

void bank0_a68e(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_9006;
  DAT_EXTMEM_9006 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_9006;
  DAT_EXTMEM_9006 = bVar1 & 0x7f;
  DAT_EXTMEM_9094 = 1;
  DAT_EXTMEM_9094 = 8;
  return;
}



/* FUNCTION bank0_a6a4 | CPU 0xa6a4 | body 0x0a6a4 | file 0x0a6a8
 */

char bank0_a6a4(byte param_1)

{
  return DAT_EXTMEM_0b25 - ((CARRY1(DAT_EXTMEM_0b26,param_1) << 7) >> 7);
}



/* FUNCTION bank0_a6b7 | CPU 0xa6b7 | body 0x0a6b7 | file 0x0a6bb
 */

byte bank0_a6b7(void)

{
  return DAT_EXTMEM_0b14 & 0x1f;
}



/* FUNCTION bank0_a6be | CPU 0xa6be | body 0x0a6be | file 0x0a6c2
 */

char bank0_a6be(char param_1,byte param_2)

{
  return DAT_EXTMEM_0b25 + (param_1 - ((CARRY1(DAT_EXTMEM_0b26,param_2) << 7) >> 7));
}



/* FUNCTION bank0_a6ce | CPU 0xa6ce | body 0x0a6ce | file 0x0a6d2
 */

void bank0_a6ce(void)

{
  DAT_EXTMEM_9092 = 1;
  return;
}



/* FUNCTION bank0_a6d5 | CPU 0xa6d5 | body 0x0a6d5 | file 0x0a6d9
 */

void bank0_a6d5(void)

{
  DAT_EXTMEM_9003 = 0;
  return;
}



/* FUNCTION bank0_a6dc | CPU 0xa6dc | body 0x0a6dc | file 0x0a6e0
 */

char bank0_a6dc(byte param_1,byte param_2)

{
  return -0x62 - ((CARRY1(param_1,param_2) << 7) >> 7);
}



/* FUNCTION bank0_a6dd | CPU 0xa6dd | body 0x0a6dd | file 0x0a6e1
 */

char bank0_a6dd(void)

{
  char in_PSW;
  
  return -0x62 - (in_PSW >> 7);
}



/* FUNCTION bank0_a6e5 | CPU 0xa6e5 | body 0x0a6e5 | file 0x0a6e9
 */

void bank0_a6e5(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_a6ec | CPU 0xa6ec | body 0x0a6ec | file 0x0a6f0
 */

byte bank0_a6ec(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9090;
  return bVar1 & 0x7f;
}



/* FUNCTION bank0_a6f3 | CPU 0xa6f3 | body 0x0a6f3 | file 0x0a6f7
 */

void bank0_a6f3(void)

{
  DAT_EXTMEM_90e3 = 2;
  return;
}



/* FUNCTION bank0_a6fa | CPU 0xa6fa | body 0x0a6fa | file 0x0a6fe
 */

void bank0_a6fa(char param_1)

{
  byte bVar1;
  char cVar2;
  undefined1 *puVar3;
  
  if (DAT_EXTMEM_0b16 == '0') {
    cVar2 = DAT_EXTMEM_9090;
    if (-1 < cVar2) {
      return;
    }
    bVar1 = DAT_EXTMEM_92c8;
    DAT_EXTMEM_92c8 = bVar1 & 0xfe;
  }
  else if (DAT_EXTMEM_0b16 == '1') {
    cVar2 = DAT_EXTMEM_9090;
    if (-1 < cVar2) {
      return;
    }
    bVar1 = DAT_EXTMEM_92c8;
    DAT_EXTMEM_92c8 = bVar1 & 0xfd;
  }
  else if (DAT_EXTMEM_0b16 == '2') {
    cVar2 = DAT_EXTMEM_9090;
    if (-1 < cVar2) {
      return;
    }
  }
  else {
    if (DAT_EXTMEM_0b16 != '\0') {
      return;
    }
    cVar2 = bank0_a6b7();
    if (cVar2 == '\x02') {
      if (DAT_EXTMEM_0b18 == '\x04') {
        cVar2 = bank0_a635();
        if ((cVar2 == '\0') && (param_1 != '\0')) {
          return;
        }
        bVar1 = DAT_EXTMEM_905f;
        DAT_EXTMEM_905f = bVar1 & 0xfe;
        puVar3 = &DAT_EXTMEM_90e3;
      }
      else if (DAT_EXTMEM_0b18 == -0x7f) {
        cVar2 = bank0_a635();
        if ((cVar2 == '\0') && (param_1 != '\0')) {
          return;
        }
        bVar1 = DAT_EXTMEM_9006;
        DAT_EXTMEM_9006 = bVar1 & 0xfe;
        puVar3 = &DAT_EXTMEM_9094;
      }
      else {
        if (DAT_EXTMEM_0b18 != -0x7d) {
          if (DAT_EXTMEM_0b18 != '\x02') {
            return;
          }
          cVar2 = bank0_a635();
          if ((cVar2 != '\0') || (param_1 == '\0')) {
            DAT_EXTMEM_0b37 = 0;
            DAT_EXTMEM_0b10 = 0;
            bVar1 = DAT_EXTMEM_9006;
            DAT_EXTMEM_9006 = bVar1 & 0x7f;
            DAT_EXTMEM_9094 = 8;
          }
          common_2c93();
          return;
        }
        cVar2 = bank0_a635();
        if ((cVar2 == '\0') && (param_1 != '\0')) {
          return;
        }
        bVar1 = DAT_EXTMEM_905d;
        DAT_EXTMEM_905d = bVar1 & 0xfe;
        puVar3 = &DAT_EXTMEM_90a0;
      }
      *puVar3 = 1;
    }
    else {
      cVar2 = bank0_a6b7();
      if (cVar2 != '\x01') {
        return;
      }
      cVar2 = DAT_EXTMEM_9090;
      if (-1 < cVar2) {
        return;
      }
      DAT_EXTMEM_0b11 = 0;
    }
  }
  return;
}



/* FUNCTION bank0_a7f0 | CPU 0xa7f0 | body 0x0a7f0 | file 0x0a7f4
 */

void bank0_a7f0(void)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  
  bVar1 = DAT_EXTMEM_cc23;
  if ((bVar1 >> 1 & 1) != 0) {
    bank0_e322();
    DAT_EXTMEM_cc23 = 2;
  }
  bVar1 = DAT_EXTMEM_cc81;
  if ((bVar1 >> 1 & 1) != 0) {
    if ((DAT_EXTMEM_0ae9 == '\x0e') || (DAT_EXTMEM_0ae9 == '\r')) {
      DAT_EXTMEM_cc81 = 2;
      if (DAT_EXTMEM_0ae8 != '\0') {
        bank0_e473(0x3b);
      }
      bank0_d62c();
    }
    else {
      bank0_e84a();
      DAT_EXTMEM_cc81 = 2;
    }
  }
  bVar1 = DAT_EXTMEM_cc91;
  if ((bVar1 >> 1 & 1) != 0) {
    DAT_EXTMEM_cc91 = 2;
    common_54e9(0x54,0x55,0xff);
    DAT_EXTMEM_0ae7 = 1;
    pcVar3 = "";
    if ((DAT_EXTMEM_0a29 >> 6 & 1) == 0) {
      bVar1 = DAT_EXTMEM_0a29;
      bank0_e82e();
      *pcVar3 = '\x01';
      DAT_EXTMEM_0b12 = '\x01';
      if ((bVar1 & 0x81) == 0) {
        DAT_EXTMEM_0b13 = 0xd;
      }
      else {
        DAT_EXTMEM_0b13 = 5;
      }
    }
    else {
      cVar2 = bank0_e82e();
      *pcVar3 = cVar2;
      DAT_EXTMEM_0b12 = cVar2 + -1;
      DAT_EXTMEM_0b13 = 1;
      bVar1 = DAT_EXTMEM_92c2;
      DAT_EXTMEM_92c2 = bVar1 & 0xbf | 0x40;
      DAT_EXTMEM_92e1 = 0x10;
      bVar1 = DAT_EXTMEM_9090;
      DAT_EXTMEM_9090 = bVar1 & 0x7f;
    }
  }
  bVar1 = DAT_EXTMEM_cc99;
  if ((bVar1 >> 1 & 1) != 0) {
    if (DAT_EXTMEM_0ae8 == '\x02') {
      bank0_e473(0x3c);
      bank0_bd94();
    }
    else if (DAT_EXTMEM_0ae8 == '\x03') {
      bank0_e473(0xff);
    }
    else {
      bank0_e7af();
      DAT_EXTMEM_cc99 = 2;
    }
  }
  bVar1 = DAT_EXTMEM_ccd9;
  if ((bVar1 >> 1 & 1) != 0) {
    DAT_EXTMEM_ccd9 = 2;
    DAT_EXTMEM_073a = 2;
  }
  bVar1 = DAT_EXTMEM_ccf9;
  if ((bVar1 >> 1 & 1) != 0) {
    DAT_EXTMEM_ccf9 = 2;
    bank0_d849();
  }
  return;
}



/* FUNCTION bank0_a8e2 | CPU 0xa8e2 | body 0x0a8e2 | file 0x0a8e6
 */

void bank0_a8e2(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  
  bVar2 = DAT_EXTMEM_ca81;
  DAT_EXTMEM_ca81 = bVar2 & 0xfe;
  bVar2 = DAT_EXTMEM_0b32;
  bVar1 = DAT_EXTMEM_0b31;
  if ((DAT_EXTMEM_0b31 == 3) && (DAT_EXTMEM_0b32 == 3)) {
    if ((DAT_EXTMEM_0a2a & 0x81) == 0) {
      bVar3 = DAT_EXTMEM_0b31;
      bank0_d354();
      bVar1 = (&DAT_CODE_5e72)[bVar3];
      bVar2 = (&DAT_CODE_5e77)[bVar3];
      DAT_EXTMEM_0a8c = bVar3;
    }
    else {
      bVar3 = DAT_EXTMEM_0b31;
      bank0_e278();
      bVar1 = *(byte *)CONCAT11(';' - (((0x65 < bVar3 * '\x02') << 7) >> 7),bVar3 * '\x02' + 0x9a);
      bVar2 = *(byte *)CONCAT11(';' - (((100 < bVar3 * '\x02') << 7) >> 7),bVar3 * '\x02' + 0x9b);
      DAT_EXTMEM_0a8c = bVar3;
      if (DAT_EXTMEM_0ae5 != '\0') {
        bVar2 = 1;
      }
    }
  }
  bVar3 = DAT_EXTMEM_0a2a & 0x81;
  if (bVar3 == 0) {
    if (2 < bVar1) goto LAB_CODE_a979;
    bVar4 = DAT_EXTMEM_ca06;
    if (bVar2 < 2) {
      DAT_EXTMEM_ca06 = bVar4 & 0x1f | 0x20;
      goto LAB_CODE_a980;
    }
  }
  else {
    if (bVar1 != 3) goto LAB_CODE_a980;
LAB_CODE_a979:
    bVar4 = DAT_EXTMEM_ca06;
  }
  DAT_EXTMEM_ca06 = bVar4 & 0x1f;
LAB_CODE_a980:
  bVar4 = DAT_EXTMEM_b403;
  if (bVar1 < 3) {
    bVar4 = bank0_9a1e(bVar4 & 0xfe | 1);
    bVar4 = bVar1 + 1 | bVar4;
  }
  else {
    bVar4 = bank0_9a1e();
    bVar4 = bVar4 | 4;
  }
  common_0c29(bVar4);
  bVar1 = 0;
  if (bVar2 < 3) {
    if (bVar2 == 1) {
      bVar1 = 0xc;
    }
    else if (bVar2 == 0) {
      bVar1 = 0xe;
    }
  }
  bVar2 = DAT_EXTMEM_b431;
  DAT_EXTMEM_b431 = bVar2 & 0xf0 | bVar1;
  if (bVar3 != 0) {
    call_bank1_ed96();
  }
  return;
}



/* FUNCTION bank0_a9c5 | CPU 0xa9c5 | body 0x0a9c5 | file 0x0a9c9
 */

void bank0_a9c5(char param_1)

{
  undefined1 uVar1;
  char cVar2;
  char cVar3;
  undefined1 *puVar4;
  
  cVar3 = bank0_967c();
  if (cVar3 != -1 || param_1 != '\0') {
    bank0_dc83();
    bank0_956e(1);
    return;
  }
  if (DAT_EXTMEM_0af6 == '\x02') {
    uVar1 = 5;
  }
  else {
    uVar1 = 4;
  }
  bank0_dc87(uVar1,0xf);
  bank0_dfd9(1,1);
  DAT_EXTMEM_e426 = 0x4c;
  DAT_EXTMEM_e427 = 0x17;
  if (DAT_EXTMEM_0af6 == '\x02') {
    DAT_EXTMEM_e428 = 0x40;
  }
  else {
    DAT_EXTMEM_e428 = 0;
  }
  if ((DAT_EXTMEM_0ae8 == '\0') && ((char)DAT_EXTMEM_0a29 < '\0')) {
    DAT_EXTMEM_e429 = 0x54;
  }
  else {
    DAT_EXTMEM_e429 = 0x50;
  }
  puVar4 = &DAT_EXTMEM_e42a;
  cVar3 = DAT_EXTMEM_0ae8;
  cVar2 = DAT_EXTMEM_0af6;
  uVar1 = bank0_95c7();
  *puVar4 = uVar1;
  DAT_EXTMEM_e430 = DAT_EXTMEM_0a87;
  DAT_EXTMEM_e431 = DAT_EXTMEM_0a88;
  if (cVar2 == '\x02') {
    PROGRAM_REMAINING_HIGH = 2;
    if ((DAT_EXTMEM_0a29 & 3) != 0) {
      PROGRAM_REMAINING_HIGH = 3;
    }
    if ((char)DAT_EXTMEM_0a29 < '\0') {
      PROGRAM_REMAINING_HIGH = PROGRAM_REMAINING_HIGH | 8;
    }
    if (cVar3 == '\0') {
      DAT_EXTMEM_e432 = PROGRAM_REMAINING_HIGH;
    }
    else {
      DAT_EXTMEM_e432 = 2;
    }
    DAT_EXTMEM_e433 = 0;
    DAT_EXTMEM_e434 = 0x80;
    if ((DAT_EXTMEM_0ae8 == '\0') && ((DAT_EXTMEM_0a29 & 3) != 0)) {
      DAT_EXTMEM_e435 = 0x6d;
    }
    else {
      DAT_EXTMEM_e435 = 0x65;
    }
  }
  if (DAT_EXTMEM_0af6 == '\x02') {
    DAT_EXTMEM_0af0 = 0x16;
    return;
  }
  DAT_EXTMEM_0af0 = 0x12;
  return;
}



/* FUNCTION bank0_aaa5 | CPU 0xaaa5 | body 0x0aaa5 | file 0x0aaa9
 */

byte bank0_aaa5(byte *param_1,byte param_2)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  
  bank0_ca00();
  bVar4 = *param_1 ^ 2;
  if ((bVar4 != 0) || (bank0_c83d(), bVar4 = param_2, param_2 != 0)) {
    return bVar4;
  }
  bVar4 = DAT_EXTMEM_8002;
  bVar2 = DAT_EXTMEM_8003;
  cVar1 = ((bVar2 < 0x1f) << 7) >> 7;
  if (bVar4 < (byte)-cVar1) {
    return bVar4 + cVar1;
  }
  pbVar5 = &DAT_EXTMEM_0892;
  uVar3 = DAT_EXTMEM_0864;
  bank0_ca07(DAT_EXTMEM_0864);
  if ((*pbVar5 & 1) == 0) {
    DAT_EXTMEM_b260 = 0;
    puVar6 = &DAT_EXTMEM_0864;
    bank0_ca21(DAT_EXTMEM_0864,0x22);
    *puVar6 = 0;
  }
  else {
    bVar4 = DAT_EXTMEM_8005;
    if ((bVar4 & 0xf0) < 0x30) {
      return (bVar4 & 0xf0) - 0x30;
    }
    puVar6 = &DAT_EXTMEM_b260;
    DAT_EXTMEM_b260 = 3;
    bank0_ca21(uVar3,0x22);
    *puVar6 = 3;
  }
  bVar4 = DAT_EXTMEM_8007;
  bVar4 = bVar4 & 0xf;
  pbVar5 = &DAT_EXTMEM_0890;
  common_0e14(DAT_EXTMEM_0864,0x22);
  *pbVar5 = bVar4;
  bank0_e67d(0x24);
  bank0_ab78(3,0,3);
  bank0_e67d(0x28);
  common_0e08(0xb220,0,0x80,0,0);
  bank0_e841();
  bank0_ab66(0x2c);
  bank0_e67d(0x30);
  bank0_ab78(0x80,0x80,0);
  bank0_ab66(0x34);
  bVar4 = bank0_d988(1);
  return bVar4;
}



/* FUNCTION bank0_ab66 | CPU 0xab66 | body 0x0ab66 | file 0x0ab6a
 */

void bank0_ab66(void)

{
  bank0_e67d();
  common_0e08(0xb220,0,0,0,0);
  bank0_e841();
  return;
}



/* FUNCTION bank0_ab78 | CPU 0xab78 | body 0x0ab78 | file 0x0ab7c
 */

void bank0_ab78(void)

{
  common_0e08(0xb220,0);
  bank0_e841();
  return;
}



/* FUNCTION bank0_ab84 | CPU 0xab84 | body 0x0ab84 | file 0x0ab88
 */

void bank0_ab84(char param_1)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined *puVar4;
  char *pcVar5;
  undefined1 *puVar6;
  
  bank0_96ec();
  bank0_96a2();
  bVar1 = 0;
  do {
    puVar4 = &UNK_CODE_0aee;
    if (DAT_EXTMEM_0aee <= bVar1) {
      uVar3 = bank0_9549(DAT_EXTMEM_0aee,&UNK_CODE_0af3);
      DAT_EXTMEM_0b00 = *(undefined1 *)CONCAT11(param_1,uVar3);
      bVar1 = bank0_9686(uVar3);
      DAT_EXTMEM_0aff = bVar1 & 3;
      DAT_EXTMEM_0af1 = 0;
      return;
    }
    uVar3 = bank0_96d1(bVar1 * '\x04');
    bank0_959f(uVar3);
    pcVar5 = &DAT_EXTMEM_0af2;
    bank0_9624(puVar4[3]);
    if (*pcVar5 == '\0') {
      bank0_9598();
      bank0_9597(*pcVar5);
      bank0_9597();
      puVar6 = &DAT_EXTMEM_0afe;
      bank0_9597();
      DAT_EXTMEM_0afd = puVar6[2] & 0xf;
      bVar2 = (byte)((ushort)DAT_EXTMEM_0afd * 0x40);
      DAT_EXTMEM_0b05 = (DAT_EXTMEM_0afe >> 2) + bVar2;
      DAT_EXTMEM_0b04 =
           (char)((ushort)DAT_EXTMEM_0afd * 0x40 >> 8) -
           ((CARRY1(DAT_EXTMEM_0afe >> 2,bVar2) << 7) >> 7);
      DAT_EXTMEM_0b02 = DAT_EXTMEM_0aff;
      DAT_EXTMEM_0b03 = DAT_EXTMEM_0b00;
      param_1 = DAT_EXTMEM_0b08;
      if (((DAT_EXTMEM_0b04 == BANK0_R6) && (DAT_EXTMEM_0b05 == BANK0_R7)) &&
         (param_1 = DAT_EXTMEM_0b06,
         (byte)(DAT_EXTMEM_0b06 - (((DAT_EXTMEM_0b00 < DAT_EXTMEM_0b07) << 7) >> 7)) <=
         DAT_EXTMEM_0aff)) {
        DAT_EXTMEM_0af3 = bVar1;
        DAT_EXTMEM_0af1 = 1;
        return;
      }
    }
    bVar1 = bVar1 + 1;
  } while( true );
}



/* FUNCTION bank0_ac63 | CPU 0xac63 | body 0x0ac63 | file 0x0ac67
 */

void bank0_ac63(void)

{
  byte bVar1;
  byte bVar2;
  
  bank0_e655();
  bank0_dc87(1,2);
  if (DAT_EXTMEM_0aee == BANK0_R7) {
    DAT_EXTMEM_0af3 = '\0';
  }
  else {
    DAT_EXTMEM_0b00 = DAT_EXTMEM_0b07;
    DAT_EXTMEM_0aff = DAT_EXTMEM_0b06;
  }
  DAT_EXTMEM_e422 = DAT_EXTMEM_0b00;
  DAT_EXTMEM_e423 = DAT_EXTMEM_0aff;
  bVar1 = DAT_EXTMEM_e423;
  DAT_EXTMEM_e423 = bVar1 | DAT_EXTMEM_0b00 * '\x04';
  DAT_EXTMEM_e424 = DAT_EXTMEM_0aff * '\x04' & 0xc;
  bVar1 = DAT_EXTMEM_e424;
  DAT_EXTMEM_e424 = bVar1 | DAT_EXTMEM_0b00 >> 6;
  DAT_EXTMEM_e425 = 1;
  bVar2 = DAT_EXTMEM_e425;
  DAT_EXTMEM_e425 = bVar2 | (DAT_EXTMEM_0af3 + 1U & 7) << 4;
  bVar1 = DAT_EXTMEM_e425;
  DAT_EXTMEM_e425 = bVar1 | 2;
  bVar1 = DAT_EXTMEM_e425;
  DAT_EXTMEM_e425 = bVar1 & 0xfe;
  bank0_957d();
  DAT_EXTMEM_0ae9 = 3;
  bVar1 = DAT_EXTMEM_cc10;
  DAT_EXTMEM_cc10 = bVar1 & 0xf7;
  bank0_9590(0xcc11);
  bVar1 = DAT_EXTMEM_cc10;
  DAT_EXTMEM_cc10 = bVar1 & 0xf8 | 3;
  DAT_EXTMEM_cc12 = 0;
  DAT_EXTMEM_cc13 = 0x28;
  DAT_EXTMEM_cc11 = 1;
  do {
    bVar1 = DAT_EXTMEM_cc11;
  } while ((bVar1 >> 1 & 1) == 0);
  DAT_EXTMEM_cc11 = 2;
  bank0_e14d();
  if (bVar2 != 0) {
    bank0_e747(2,0x30);
  }
  return;
}



/* FUNCTION bank0_ad3f | CPU 0xad3f | body 0x0ad3f | file 0x0ad43
 */

void bank0_ad3f(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  undefined1 *puVar5;
  
  DAT_EXTMEM_09a8 = 0;
  DAT_INTMEM_4e = '\0';
  do {
    bank0_9a2b(DAT_INTMEM_4e);
    DAT_INTMEM_4e = DAT_INTMEM_4e + '\x01';
  } while (DAT_INTMEM_4e != '\f');
  if ((DAT_INTMEM_60 & 1) == 0) {
    uVar3 = 4;
    if (DAT_INTMEM_61 != '\0') {
      uVar3 = 5;
    }
  }
  else {
    uVar3 = 0x44;
    if (DAT_INTMEM_61 != '\0') {
      uVar3 = 0x45;
    }
  }
  DAT_EXTMEM_b210 = uVar3;
  DAT_EXTMEM_b213 = 1;
  DAT_EXTMEM_b217 = DAT_INTMEM_65 & 0xf;
  DAT_EXTMEM_b218 = DAT_INTMEM_61;
  DAT_EXTMEM_b219 = DAT_INTMEM_62;
  bVar4 = DAT_INTMEM_64 & 0xc0;
  cVar1 = '\x06';
  bVar2 = DAT_INTMEM_63 & 3;
  do {
    bVar4 = bVar4 >> 1 | bVar2 << 7;
    cVar1 = cVar1 + -1;
    bVar2 = bVar2 >> 1;
  } while (cVar1 != '\0');
  bVar2 = DAT_EXTMEM_b21a;
  DAT_EXTMEM_b21a = bVar2 & 0xf0 | bVar4;
  bVar2 = DAT_EXTMEM_b21b;
  bank0_9a0b(bVar2 & 3 | DAT_INTMEM_64 * '\x04');
  bank0_9975();
  do {
    cVar1 = bank0_99c3();
  } while (cVar1 == '\0');
  bank0_9a6d();
  while( true ) {
    puVar5 = &DAT_EXTMEM_b296;
    bVar2 = DAT_EXTMEM_b296;
    if ((bVar2 & 2) != 0) break;
    bVar2 = DAT_EXTMEM_b296;
    if ((bVar2 & 1) != 0) {
      DAT_EXTMEM_b296 = 1;
      DAT_EXTMEM_09a8 = 0xfe;
      DAT_EXTMEM_09a4 = 1;
      bank0_c76f();
      return;
    }
  }
  cVar1 = bank0_9a4c(bVar2 & 2);
  if ((((cVar1 == '\0') && (puVar5[1] == '\0')) && (cVar1 = DAT_EXTMEM_b22b, cVar1 == '\x04')) &&
     (((DAT_INTMEM_60 == 0 && (bVar2 = DAT_EXTMEM_b284, (bVar2 & 1) == 1)) ||
      ((DAT_INTMEM_60 == 1 && (bVar2 = DAT_EXTMEM_b284, (bVar2 & 1) != 1)))))) {
    bank0_9a38();
    return;
  }
  return;
}



/* FUNCTION bank0_ae16 | CPU 0xae16 | body 0x0ae16 | file 0x0ae1a
 */

void bank0_ae16(void)

{
  byte bVar1;
  short sVar2;
  byte *pbVar3;
  
  bank0_96f7(0xe40b);
  DAT_EXTMEM_e40a = 0xf;
  bVar1 = DAT_EXTMEM_e413;
  DAT_EXTMEM_e413 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_e413;
  DAT_EXTMEM_e413 = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_e400;
  DAT_EXTMEM_e400 = bVar1 & 0x7f;
  bank0_95ef();
  bank0_952b(10);
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_961d();
  sVar2 = -0x1bf5;
  bank0_95d6(0xe40b);
  bank0_95ef();
  bank0_952c(0x3c,sVar2 + 1);
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_961d();
  do {
    bVar1 = DAT_EXTMEM_e402;
  } while ((bVar1 & 8) != 0);
  pbVar3 = &DAT_EXTMEM_e409;
  bVar1 = DAT_EXTMEM_e409;
  DAT_EXTMEM_e409 = bVar1 & 0xfe;
  bank0_96f7(0);
  bVar1 = bank0_96e1(0x40);
  *pbVar3 = bVar1 | 6;
  bank0_96f7(0xe400);
  DAT_EXTMEM_e411 = 0xa1;
  DAT_EXTMEM_e412 = 0x79;
  bVar1 = DAT_EXTMEM_e400;
  DAT_EXTMEM_e400 = bVar1 & 0xc3 | 0x3c;
  bVar1 = DAT_EXTMEM_e409;
  DAT_EXTMEM_e409 = bVar1 & 0x7f;
  bVar1 = DAT_EXTMEM_c809;
  DAT_EXTMEM_c809 = bVar1 & 0xdf | 0x20;
  bank0_d9c6();
  DAT_EXTMEM_e40e = 0x8a;
  bVar1 = DAT_EXTMEM_e400;
  DAT_EXTMEM_e400 = bVar1 & 0x7f | 0x80;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_e66a;
  DAT_EXTMEM_e66a = bVar1 & 0xef;
  DAT_EXTMEM_e40d = 0x28;
  bVar1 = DAT_EXTMEM_e413;
  DAT_EXTMEM_e413 = bVar1 & 0x8f | 0x60;
  bVar1 = DAT_EXTMEM_cac4;
  DAT_EXTMEM_cac4 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xdf;
  bVar1 = DAT_EXTMEM_c698;
  DAT_EXTMEM_c698 = bVar1 & 0xdf;
  return;
}



/* FUNCTION bank0_aeed | CPU 0xaeed | body 0x0aeed | file 0x0aef1
 */

void bank0_aeed(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = bank0_a356(3);
  if (cVar1 < '\0') {
    common_0c29(0x80);
    call_bank1_c81b();
  }
  cVar1 = bank0_a39d(0x8f);
  if (cVar1 < '\0') {
    common_0c29(0x80);
    call_bank1_ead8();
  }
  bVar2 = bank0_a331();
  if ((bVar2 >> 1 & 1) != 0) {
    common_0c29(2);
    bank0_a2f2(0x35);
    bank0_a2c1(3);
    bank0_e7bc();
    cVar1 = bank0_a39d(0x43);
    if (cVar1 < '\0') {
      bank0_d808();
    }
  }
  bVar2 = common_0c0b(7,0x12,2);
  if ((bVar2 & 1) != 0) {
    common_0c29(1);
    bank0_a2f2(0x35);
    bank0_a2c1(4);
    bank0_e7bc();
    DAT_EXTMEM_0acd = '\0';
    bVar2 = bank0_a354();
    DAT_EXTMEM_0ace = bVar2 * '\x02';
    DAT_EXTMEM_0acd = DAT_EXTMEM_0acd << 1 | CARRY1(bVar2,bVar2);
    cVar1 = '\x04';
    common_0c29(DAT_EXTMEM_0ace,4);
    common_0c29(DAT_EXTMEM_0acd,cVar1 + '\x01');
  }
  bVar2 = bank0_a331();
  if ((bVar2 >> 2 & 1) != 0) {
    common_0c29(4);
    bank0_a2f2(0x35);
    bank0_a2c1(5);
    bank0_e7bc();
    bVar2 = bank0_a354();
    if ((bVar2 & 1) != 0) {
      bank0_d2b7();
      bank0_e082(1);
    }
  }
  bVar2 = bank0_a331();
  if ((bVar2 & 1) != 0) {
    call_bank1_cc96();
    bank0_a3a4(0x4e);
  }
  bVar2 = common_0c0b(0x4f,0x12,2);
  if ((bVar2 >> 3 & 1) != 0) {
    call_bank1_bebe();
    common_0c29(8,0x4f,0x12,2);
  }
  return;
}



/* FUNCTION bank0_afc2 | CPU 0xafc2 | body 0x0afc2 | file 0x0afc6
 */

void bank0_afc2(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 *puVar4;
  
  DAT_EXTMEM_c001 = 10;
  DAT_EXTMEM_c001 = 0xd;
  common_54e9(0x71,0x26,0xff);
  uVar2 = DAT_EXTMEM_e40f;
  common_5365(uVar2);
  DAT_EXTMEM_c001 = 0x3a;
  uVar2 = DAT_EXTMEM_e410;
  common_5365(uVar2);
  DAT_EXTMEM_c001 = 0x5d;
  cVar3 = DAT_EXTMEM_e40f;
  if (cVar3 < '\0') {
    bank0_def1();
    puVar4 = &DAT_EXTMEM_e40f;
  }
  else {
    bVar1 = DAT_EXTMEM_e40f;
    if ((bVar1 & 1) != 0) {
      DAT_EXTMEM_e40f = 1;
      bank0_83d6();
      goto LAB_CODE_b069;
    }
    bVar1 = DAT_EXTMEM_e40f;
    if ((bVar1 >> 5 & 1) != 0) {
      DAT_EXTMEM_e40f = 0x20;
      bank0_e363();
      goto LAB_CODE_b069;
    }
    bVar1 = DAT_EXTMEM_e410;
    if ((bVar1 & 1) != 0) {
      DAT_EXTMEM_e410 = 1;
      goto LAB_CODE_b069;
    }
    bVar1 = DAT_EXTMEM_e410;
    if ((bVar1 >> 3 & 1) != 0) {
      DAT_EXTMEM_e410 = 8;
      goto LAB_CODE_b069;
    }
    bVar1 = DAT_EXTMEM_e410;
    if ((bVar1 >> 4 & 1) != 0) {
      DAT_EXTMEM_e410 = 0x10;
      goto LAB_CODE_b069;
    }
    bVar1 = DAT_EXTMEM_e410;
    if ((bVar1 >> 5 & 1) != 0) {
      DAT_EXTMEM_e410 = 0x20;
      bank0_e7a2();
      goto LAB_CODE_b069;
    }
    bVar1 = DAT_EXTMEM_e410;
    if ((bVar1 >> 6 & 1) != 0) {
      DAT_EXTMEM_e410 = 0x40;
      bank0_e383();
      goto LAB_CODE_b069;
    }
    puVar4 = &DAT_EXTMEM_e410;
    cVar3 = DAT_EXTMEM_e410;
    if (-1 < cVar3) goto LAB_CODE_b069;
  }
  *puVar4 = 0x80;
LAB_CODE_b069:
  bVar1 = DAT_EXTMEM_e314;
  if ((bVar1 & 1) != 0) {
    DAT_EXTMEM_e314 = 1;
    return;
  }
  bVar1 = DAT_EXTMEM_e314;
  if ((bVar1 >> 1 & 1) != 0) {
    DAT_EXTMEM_e314 = 2;
    return;
  }
  bVar1 = DAT_EXTMEM_e314;
  if ((bVar1 >> 2 & 1) != 0) {
    DAT_EXTMEM_e314 = 4;
    return;
  }
  cVar3 = DAT_EXTMEM_e661;
  if (cVar3 < '\0') {
    DAT_EXTMEM_e661 = 0x80;
  }
  return;
}



