/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_c014 | CPU 0xc014 | body 0x0c014 | file 0x0c018
 */

void bank0_c014(void)

{
  byte bVar1;
  
  bVar1 = bank0_ba26();
  if ((bVar1 & 1) != 0) {
    bank0_aeed();
  }
  bVar1 = bank0_ba26();
  if ((bVar1 >> 3 & 1) != 0) {
    call_bank1_ca64();
  }
  bVar1 = bank0_b9f1();
  if ((bVar1 & 1) == 0) {
    bVar1 = bank0_b9f1();
    if ((bVar1 >> 1 & 1) != 0) {
      common_0c29(2);
      if ((DAT_EXTMEM_0a2a >> 1 & 1) != 0) {
        bVar1 = bank0_b993();
        bVar1 = bank0_b9da(bVar1 & 0xc0 | 4);
        common_0c29(bVar1 & 0x3f | 0x40);
        bank0_b9a3(9);
        bank0_e7bc();
        bVar1 = bank0_b9ca(0x43);
        if ((bVar1 >> 6 & 1) != 0) {
          bank0_d8ca(0);
          bank0_be18();
        }
      }
    }
  }
  else {
    common_0c29(1);
    if ((DAT_EXTMEM_0a2a >> 1 & 1) != 0) {
      bVar1 = DAT_EXTMEM_92c2;
      if ((bVar1 >> 6 & 1) != 0) {
        DAT_EXTMEM_0b27 = 1;
        bank0_cb53();
      }
      bank0_e669();
      DAT_EXTMEM_07ff = 0x69;
      return;
    }
  }
  return;
}



/* FUNCTION bank0_c08e | CPU 0xc08e | body 0x0c08e | file 0x0c092
 */

void bank0_c08e(void)

{
  bank0_a2e1();
  bank0_a3cd();
  bank0_a2c1(4);
  DAT_EXTMEM_0b87 = 0x20;
  DAT_EXTMEM_0b88 = 4;
  DAT_EXTMEM_0b89 = 2;
  bank0_c268();
  bank0_a2e1();
  bank0_a3cd();
  bank0_a2c1(0x80);
  DAT_EXTMEM_0acd = 0x18;
  if ((DAT_EXTMEM_081a >> 5 & 1) != 0) {
    DAT_EXTMEM_0acd = 0x1c;
  }
  if (DAT_EXTMEM_0a26 != '\0') {
    DAT_EXTMEM_0acd = DAT_EXTMEM_0acd | 0x20;
  }
  DAT_EXTMEM_0b87 = DAT_EXTMEM_0acd;
  DAT_EXTMEM_0b88 = DAT_EXTMEM_0b63;
  DAT_EXTMEM_0b89 = 2;
  bank0_c268();
  if (DAT_EXTMEM_0b63 != '\0') {
    bank0_a2a3(DAT_EXTMEM_0a0d | 4);
    DAT_EXTMEM_0b86 = 4;
    bank0_cd81(1);
  }
  return;
}



/* FUNCTION bank0_c108 | CPU 0xc108 | body 0x0c108 | file 0x0c10c
 */

void bank0_c108(void)

{
  byte bVar1;
  char cVar2;
  undefined1 *puVar3;
  
  DAT_INTMEM_4e = '\0';
  do {
    bank0_9a2b(DAT_INTMEM_4e);
    DAT_INTMEM_4e = DAT_INTMEM_4e + '\x01';
  } while (DAT_INTMEM_4e != '\f');
  if ((DAT_EXTMEM_086c & 1) == 0) {
    DAT_EXTMEM_b210 = 0;
  }
  else {
    DAT_EXTMEM_b210 = 0x40;
  }
  DAT_EXTMEM_b213 = 1;
  bank0_9a08(0xf);
  common_0dc7(&UNK_CODE_086d);
  common_0e08(0xb218);
  bank0_9975();
  do {
    cVar2 = bank0_99c3();
  } while (cVar2 == '\0');
  bank0_9a6d();
  if ((DAT_EXTMEM_086c & 1) != 0) {
    return;
  }
  while (puVar3 = &DAT_EXTMEM_b296, bVar1 = DAT_EXTMEM_b296, (bVar1 & 2) == 0) {
    bVar1 = DAT_EXTMEM_b296;
    if ((bVar1 & 1) != 0) {
      DAT_EXTMEM_b296 = 1;
      return;
    }
  }
  cVar2 = bank0_9a4c();
  if (((cVar2 == '\0') && (puVar3[1] == '\0')) && (cVar2 = DAT_EXTMEM_b22b, cVar2 == '\x04')) {
    bank0_9a38();
    return;
  }
  return;
}



/* FUNCTION bank0_c17f | CPU 0xc17f | body 0x0c17f | file 0x0c183
 */

void bank0_c17f(void)

{
  char cVar1;
  
  bank0_a2e1();
  bank0_a2ea();
  bank0_a2c1(0);
  cVar1 = '<';
  bank0_a3ad(0x3c);
  cVar1 = cVar1 + '\x01';
  common_0c29(DAT_EXTMEM_0b6b,cVar1);
  common_0c29(DAT_EXTMEM_0a87,cVar1 + '\x01');
  bank0_a2da(DAT_EXTMEM_0a88);
  bank0_a2ea();
  bank0_a2c1(7);
  cVar1 = '<';
  common_0c29(DAT_EXTMEM_0b68,0x3c);
  cVar1 = cVar1 + '\x01';
  common_0c29(DAT_EXTMEM_0b69,cVar1);
  bank0_a3ad(cVar1 + '\x01');
  bank0_a2da(DAT_EXTMEM_0b6b);
  bank0_a2ea();
  bank0_a2c1(8);
  cVar1 = '<';
  common_0c29(DAT_EXTMEM_0b64,0x3c);
  cVar1 = cVar1 + '\x01';
  common_0c29(DAT_EXTMEM_0b65,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(DAT_EXTMEM_0b66,cVar1);
  common_0c29(DAT_EXTMEM_0b67,cVar1 + '\x01');
  bank0_e716();
  return;
}



/* FUNCTION bank0_c1f5 | CPU 0xc1f5 | body 0x0c1f5 | file 0x0c1f9
 */

void bank0_c1f5(void)

{
  byte bVar1;
  byte *pbVar2;
  
  if (DAT_EXTMEM_0b81 == '\x02') {
    pbVar2 = &DAT_EXTMEM_c620;
    bank0_e64b();
    *pbVar2 = *pbVar2 & 0xf7 | 8;
  }
  else {
    if (DAT_EXTMEM_0b81 == '\x01') {
      bVar1 = DAT_EXTMEM_c655;
      bVar1 = bVar1 & 0xfe;
    }
    else {
      bVar1 = DAT_EXTMEM_c655;
      bVar1 = bVar1 & 0xfe | 1;
    }
    DAT_EXTMEM_c655 = bVar1;
    bVar1 = DAT_EXTMEM_c620;
    DAT_EXTMEM_c620 = bVar1 & 0xe0;
    bVar1 = DAT_EXTMEM_c65a;
    DAT_EXTMEM_c65a = bVar1 & 0xfe | 1;
  }
  if (DAT_EXTMEM_0b29 == '\0') {
    if (DAT_EXTMEM_0b82 == '\x02') {
      pbVar2 = &DAT_EXTMEM_c623;
      bank0_e64b();
    }
    else {
      if (DAT_EXTMEM_0b82 == '\x01') {
        bVar1 = DAT_EXTMEM_c655;
        bVar1 = bVar1 & 0xf7;
      }
      else {
        bVar1 = DAT_EXTMEM_c655;
        bVar1 = bVar1 & 0xf7 | 8;
      }
      DAT_EXTMEM_c655 = bVar1;
      bVar1 = DAT_EXTMEM_c623;
      DAT_EXTMEM_c623 = bVar1 & 0xe0;
      pbVar2 = &DAT_EXTMEM_c65a;
    }
    *pbVar2 = *pbVar2 & 0xf7 | 8;
  }
  return;
}



/* FUNCTION bank0_c268 | CPU 0xc268 | body 0x0c268 | file 0x0c26c
 */

void bank0_c268(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  
  DAT_EXTMEM_0ace = DAT_EXTMEM_0b85;
  DAT_EXTMEM_0acf = DAT_EXTMEM_0b86;
  DAT_EXTMEM_0ad0 = DAT_EXTMEM_0b87;
  DAT_EXTMEM_0ad1 = DAT_EXTMEM_0b88;
  bVar2 = 1;
  do {
    bVar3 = bank0_a316();
    bank0_a309(bVar3 & 0xc0 | bVar2);
    DAT_EXTMEM_0b85 = DAT_EXTMEM_0ace;
    cVar1 = '<';
    common_0c29(0x3c);
    DAT_EXTMEM_0b86 = DAT_EXTMEM_0acf;
    cVar1 = cVar1 + '\x01';
    common_0c29(cVar1);
    DAT_EXTMEM_0b87 = DAT_EXTMEM_0ad0;
    cVar1 = cVar1 + '\x01';
    common_0c29(cVar1);
    DAT_EXTMEM_0b88 = DAT_EXTMEM_0ad1;
    common_0c29(cVar1 + '\x01');
    if (DAT_EXTMEM_0b89 == '\x02') {
      bank0_e716(2);
    }
    else {
      bank0_cd81();
    }
    bVar2 = bVar2 + 1;
  } while (bVar2 != 3);
  return;
}



/* FUNCTION bank0_c2db | CPU 0xc2db | body 0x0c2db | file 0x0c2df
 */

void bank0_c2db(void)

{
  byte bVar1;
  
  DAT_EXTMEM_000b = 0;
  DAT_EXTMEM_000a = 0;
  DAT_EXTMEM_0052 = 0;
  DAT_INTMEM_4d = 0;
  do {
    *(undefined1 *)CONCAT11('\x01' - (((0xf7 < DAT_INTMEM_4d) << 7) >> 7),DAT_INTMEM_4d + 8) = 0;
    *(undefined1 *)CONCAT11('\x01' - (((0x8e < DAT_INTMEM_4d) << 7) >> 7),DAT_INTMEM_4d + 0x71) =
         0xff;
    *(undefined1 *)CONCAT11('\x06' - (((0x7d < DAT_INTMEM_4d) << 7) >> 7),DAT_INTMEM_4d + 0x82) = 0;
    DAT_INTMEM_4d = DAT_INTMEM_4d + 1;
  } while (DAT_INTMEM_4d != 0x20);
  DAT_EXTMEM_01b4 = 0;
  DAT_EXTMEM_002d = 0x22;
  DAT_EXTMEM_0051 = 0x21;
  DAT_EXTMEM_002e = 0x22;
  DAT_EXTMEM_0050 = 0x21;
  BANK1_R5 = 0x22;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xdf | 0x20;
  bank0_e0d5();
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xdf;
  return;
}



/* FUNCTION bank0_c34b | CPU 0xc34b | body 0x0c34b | file 0x0c34f
 */

void bank0_c34b(void)

{
  char cVar1;
  byte bVar2;
  
  bank0_b9e7(0xe0,2);
  bVar2 = common_0c0b(0xf7);
  common_0c29(bVar2 & 0xfd);
  bVar2 = common_0c0b(0xed);
  common_0c29(bVar2 & 0xfe | 1);
  bVar2 = DAT_EXTMEM_c202;
  DAT_EXTMEM_c202 = bVar2 & 0x7f | 0x80;
  bVar2 = common_0c0b(5,0x15);
  common_0c29(bVar2 & 0xf | 0x20);
  bank0_b9e7(0x57);
  cVar1 = 'a';
  bank0_b9e9(0x61);
  common_0cbd(0,0x20,cVar1 + '\x01');
  common_0c29(0x90,0xe5);
  bVar2 = common_0c0b(0xe8);
  bVar2 = bank0_b9da(bVar2 & 0xef);
  common_0c29(bVar2 & 0xdf);
  common_0cbd(1,0x81,0x7e);
  common_0cbd(1,0x1b,0x74);
  return;
}



/* FUNCTION bank0_c3bb | CPU 0xc3bb | body 0x0c3bb | file 0x0c3bf
 */

void bank0_c3bb(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = DAT_EXTMEM_ccb0;
  DAT_EXTMEM_ccb0 = bVar2 & 0xf8 | 5;
  DAT_EXTMEM_ccb2 = 0;
  DAT_EXTMEM_ccb3 = 200;
  common_0c29(4,0x4d,0x13,2);
  cVar1 = '4';
  common_0c29(2,0x34);
  cVar1 = cVar1 + '\x01';
  common_0c29(cVar1);
  bVar2 = bank0_e855();
  common_0c29(bVar2 & 0xfe | 1);
  if (DAT_EXTMEM_074e == '\0') {
    bVar2 = bank0_e853();
    bVar2 = bVar2 & 0xfd;
  }
  else {
    bVar2 = common_0c0b();
    bVar2 = bVar2 & 0xfd | 2;
  }
  common_0c29(bVar2);
  bVar2 = bank0_e853();
  common_0c29(bVar2 & 0xfb | 4);
  bVar2 = common_0c0b(cVar1 + -1);
  common_0c29(bVar2 & 0x7f | 0x80);
  bVar2 = common_0c0b(0x85,0x12);
  common_0c29(bVar2 & 0xf | 0x30);
  return;
}



/* FUNCTION bank0_c427 | CPU 0xc427 | body 0x0c427 | file 0x0c42b
 */

void bank0_c427(undefined1 param_1)

{
  byte bVar1;
  char cVar2;
  
  DAT_EXTMEM_0aad = param_1;
  if ((DAT_EXTMEM_0a2a >> 2 & 1) == 0) {
    if (((DAT_EXTMEM_0a2a >> 1 & 1) != 0) && (DAT_EXTMEM_0b92 != '\0')) {
      bank0_e125(1);
    }
    return;
  }
  if (DAT_EXTMEM_0b92 != '\0') {
    cVar2 = bank0_c9b6();
    if (cVar2 == '\x04') {
      bank0_e125(3);
    }
  }
  common_3651(DAT_EXTMEM_0b34);
  bank0_e89d();
  if (((DAT_EXTMEM_0b36 & 1) != 0) && ((DAT_EXTMEM_0b5b != '\0' || (DAT_EXTMEM_0b5e != '\0')))) {
    common_55aa();
    bVar1 = DAT_EXTMEM_c6a8;
    DAT_EXTMEM_c6a8 = bVar1 & 0xfe;
    bank0_8a75(DAT_EXTMEM_0aad);
  }
  DAT_EXTMEM_0b5b = 0;
  DAT_EXTMEM_0b80 = 1;
  return;
}



/* FUNCTION bank0_c492 | CPU 0xc492 | body 0x0c492 | file 0x0c496
 */

void bank0_c492(void)

{
  char cVar1;
  undefined1 *puVar2;
  
  DAT_EXTMEM_0864 = 0;
  cVar1 = '\0';
  bank0_e695();
  bank0_dd8d();
  if (cVar1 == '\x01') {
    bank0_a014();
    if (cVar1 == '\0') {
      common_0e08(&UNK_CODE_0a8f,0,0,0,2);
      cVar1 = '\0';
      bank0_d90a(0,1);
      if (cVar1 != -1) {
        DAT_INTMEM_63 = 0;
        DAT_INTMEM_64 = 1;
        cVar1 = '\x06';
        bank0_9924(0,4);
        bank0_e85c();
        if (cVar1 == '\0') {
          DAT_INTMEM_63 = 0;
          bank0_9a57(100);
          bank0_9926();
          bank0_e85c();
          if (cVar1 == '\0') {
            bank0_9908();
            bank0_e85c();
            if (cVar1 == '\0') {
              bank0_9932();
              puVar2 = &DAT_EXTMEM_0872;
              common_0e14();
              *puVar2 = 2;
            }
          }
        }
      }
    }
  }
  return;
}



/* FUNCTION bank0_c4fd | CPU 0xc4fd | body 0x0c4fd | file 0x0c501
 */

void bank0_c4fd(void)

{
  byte bVar1;
  byte *pbVar2;
  
  bank0_be18();
  bVar1 = DAT_EXTMEM_91c0;
  if ((bVar1 >> 1 & 1) == 1) {
    return;
  }
  bVar1 = DAT_EXTMEM_92fb;
  for (pbVar2 = BYTE_ARRAY_CODE_c50e; (*pbVar2 != 0 || (pbVar2[1] != 0)); pbVar2 = pbVar2 + 3) {
    if (pbVar2[2] == bVar1) goto LAB_CODE_0e42;
  }
  pbVar2 = pbVar2 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar2)();
  return;
}



/* FUNCTION bank0_c567 | CPU 0xc567 | body 0x0c567 | file 0x0c56b
 */

void bank0_c567(undefined1 *param_1)

{
  byte bVar1;
  char cVar2;
  char in_PSW;
  byte *pbVar3;
  undefined1 *puVar4;
  
  DAT_INTMEM_27 = 2;
  DAT_INTMEM_25 = 0xff;
  cVar2 = '\0';
  DAT_INTMEM_28 = 0;
  DAT_INTMEM_26 = '\0';
  while (bank0_9a92(cVar2), in_PSW < '\0') {
    pbVar3 = &DAT_EXTMEM_0883;
    bank0_993a();
    bVar1 = *pbVar3;
    in_PSW = (bVar1 < DAT_INTMEM_25) << 7;
    cVar2 = bVar1 - DAT_INTMEM_25;
    if (bVar1 < DAT_INTMEM_25) {
      DAT_INTMEM_25 = bVar1;
    }
    DAT_INTMEM_26 = DAT_INTMEM_26 + '\x01';
  }
  DAT_INTMEM_26 = '\0';
  while( true ) {
    bank0_9a92();
    if (-1 < in_PSW) {
      return;
    }
    bank0_9966(DAT_INTMEM_26,&UNK_CODE_0864);
    *param_1 = 3;
    puVar4 = &DAT_EXTMEM_087b;
    bank0_993a();
    bank0_99d8(*puVar4);
    bank0_99f8(0xc,DAT_INTMEM_27);
    cVar2 = DAT_INTMEM_25 * ' ';
    in_PSW = '\0';
    common_0d4b(0,0);
    param_1 = (undefined1 *)0x66;
    common_0dfc();
    bank0_de29();
    if (cVar2 != '\0') break;
    DAT_INTMEM_26 = DAT_INTMEM_26 + '\x01';
  }
  return;
}



/* FUNCTION bank0_c5d0 | CPU 0xc5d0 | body 0x0c5d0 | file 0x0c5d4
 */

void bank0_c5d0(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  
  uVar3 = bank0_b7ac();
  cVar2 = '\x06';
  bank0_bd0b(uVar3);
  bank0_b7bf();
  bank0_b80d();
  bank0_bd0b();
  bank0_b821();
  bank0_de8e();
  if (cVar2 == '\0') {
    return;
  }
  cVar2 = '\0';
  DAT_INTMEM_4e = 0;
  do {
    uVar3 = bank0_b7ac(cVar2);
    bank0_bd0b(uVar3,6);
    common_0cfc(0,1,0,0,0,
                CARRY1(DAT_EXTMEM_0004,DAT_EXTMEM_0004) -
                ((CARRY1(DAT_EXTMEM_0004 * '\x02',DAT_INTMEM_4e) << 7) >> 7),
                DAT_EXTMEM_0004 * '\x02' + DAT_INTMEM_4e);
    bank0_b7b1();
    bank0_bd0b(3,DAT_EXTMEM_0b75);
    cVar2 = '\a';
    bank0_de8e();
    bVar1 = DAT_INTMEM_4e;
    if (cVar2 == '\0') {
      return;
    }
    DAT_INTMEM_4e = DAT_INTMEM_4e + 1;
    cVar2 = bVar1 - 1;
  } while ((DAT_INTMEM_4e < 2) << 7 < '\0');
  return;
}



/* FUNCTION bank0_c639 | CPU 0xc639 | body 0x0c639 | file 0x0c63d
 */

void bank0_c639(byte param_1)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  
  EA = 0;
  if (((DAT_EXTMEM_0a2a & 0x81) == 0) || ((DAT_EXTMEM_0a29 & 0x81) == 0)) {
    if (DAT_EXTMEM_0b80 == '\0') {
      pcVar3 = &DAT_EXTMEM_0b7f;
      if (DAT_EXTMEM_0b7f != '\0') {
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
    cVar2 = DAT_EXTMEM_0b29;
    if (DAT_EXTMEM_0b29 == '\0') {
      bank0_d354();
      cVar2 = param_1 - 2;
      if (1 < param_1) {
        DAT_EXTMEM_0b82 = DAT_EXTMEM_0b81;
        cVar2 = '\0';
        DAT_EXTMEM_0b81 = 0;
      }
    }
    bank0_c1f5(cVar2);
  }
  else {
    bank0_d741();
  }
  EA = 1;
  return;
}



/* FUNCTION bank0_c6a1 | CPU 0xc6a1 | body 0x0c6a1 | file 0x0c6a5
 */

byte bank0_c6a1(undefined1 *param_1)

{
  byte bVar1;
  byte bVar2;
  byte *pbVar3;
  
  bVar1 = DAT_EXTMEM_0b30 - 3;
  if (DAT_EXTMEM_0b30 < 3) {
    DAT_INTMEM_26 = 3;
    DAT_INTMEM_25 = '\0';
    bVar2 = 0x80;
    while (bank0_9a81(), (char)bVar2 < '\0') {
      pbVar3 = &DAT_EXTMEM_0882;
      bank0_9a7b(DAT_INTMEM_25);
      DAT_INTMEM_26 = DAT_INTMEM_26 & *pbVar3;
      bVar2 = bVar2 & 0xdd;
      DAT_INTMEM_25 = DAT_INTMEM_25 + '\x01';
    }
    bVar1 = DAT_INTMEM_26;
    if (DAT_INTMEM_26 != 0) {
      DAT_INTMEM_25 = '\0';
      while (bank0_9a81(), (char)bVar2 < '\0') {
        bank0_9963(DAT_INTMEM_25);
        *param_1 = 3;
        bank0_9932();
        bVar1 = bank0_99e8();
        bVar2 = (0xfb < bVar1) << 7;
        bank0_99da();
        bVar1 = DAT_INTMEM_26 & (DAT_EXTMEM_0b30 ^ 3);
        bVar2 = bVar2 & 0xdd;
        param_1 = (undefined1 *)0x66;
        common_0dfc(0,0,0);
        bank0_de29();
        if (bVar1 != 0) {
          return bVar1;
        }
        DAT_INTMEM_25 = DAT_INTMEM_25 + '\x01';
      }
      DAT_EXTMEM_09a9 = DAT_INTMEM_26;
      bVar1 = DAT_INTMEM_26;
    }
  }
  return bVar1;
}



/* FUNCTION bank0_c708 | CPU 0xc708 | body 0x0c708 | file 0x0c70c
 */

byte bank0_c708(undefined1 *param_1,char param_2)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 *puVar4;
  
  bank0_e255();
  if (param_2 == '\0') {
    return 0;
  }
  cVar2 = '\0';
  if (DAT_EXTMEM_09a3 == 0) {
    return 0;
  }
  puVar4 = &DAT_EXTMEM_0864;
  DAT_EXTMEM_0864 = DAT_EXTMEM_0866;
  bVar3 = DAT_EXTMEM_09a3;
  bank0_994f();
  bank0_9967(*puVar4);
  bank0_99d0();
  *param_1 = 8;
  if (cVar2 == '\0') {
    bVar3 = 0xd0;
    uVar1 = 0xd0;
  }
  else {
    if (cVar2 != '\x01') goto LAB_CODE_c74f;
    bVar3 = 0xe0;
    uVar1 = 0xe0;
  }
  bank0_9926(0,uVar1,0);
LAB_CODE_c74f:
  bank0_e85c();
  if (bVar3 != 0) {
    return bVar3;
  }
  bank0_e690();
  bank0_dd8d();
  if ((bVar3 ^ 2) == 0) {
    bVar3 = bank0_8000();
    return bVar3;
  }
  return bVar3 ^ 2;
}



/* FUNCTION bank0_c76f | CPU 0xc76f | body 0x0c76f | file 0x0c773
 */

void bank0_c76f(void)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  if (DAT_EXTMEM_09a4 != '\0') {
    DAT_EXTMEM_09a4 = '\0';
    DAT_EXTMEM_09a5 = 1;
    DAT_EXTMEM_09a6 = 1;
    DAT_EXTMEM_0865 = 0;
    DAT_EXTMEM_09a9 = 0;
    DAT_EXTMEM_086a = 0;
    DAT_EXTMEM_086b = 0;
    common_55aa();
    pbVar3 = &DAT_EXTMEM_b401;
    bank0_99bc();
    *pbVar3 = *pbVar3 & 0xfe;
    bank0_ccca();
    bVar2 = DAT_EXTMEM_ca06;
    bank0_99b8(bVar2 & 0xef);
    bank0_e7d5(1);
    DAT_INTMEM_62 = 0;
    DAT_EXTMEM_09a3 = 0;
    bVar2 = 0;
    cVar1 = '\0';
    do {
      common_0c29(0,bVar2 + 0x71,(cVar1 - (((0x8e < bVar2) << 7) >> 7)) + '\b',1);
      bVar2 = bVar2 + 1;
      if (bVar2 == 0) {
        cVar1 = cVar1 + '\x01';
      }
    } while ((cVar1 != '\x01') || (bVar2 != 0x32));
    common_39a2();
    DAT_EXTMEM_0872 = 0x10;
  }
  return;
}



/* FUNCTION bank0_c7d6 | CPU 0xc7d6 | body 0x0c7d6 | file 0x0c7da
 */

void bank0_c7d6(void)

{
  undefined1 uVar1;
  undefined1 uVar2;
  
  DAT_EXTMEM_b410 = DAT_EXTMEM_0a83;
  DAT_EXTMEM_b411 = DAT_EXTMEM_0a82;
  uVar1 = DAT_EXTMEM_0a83;
  uVar2 = bank0_cc2f(0xb420,DAT_EXTMEM_0a82);
  DAT_EXTMEM_b412 = uVar2;
  DAT_EXTMEM_b413 = DAT_EXTMEM_0a84;
  DAT_EXTMEM_b422 = uVar1;
  DAT_EXTMEM_b423 = DAT_EXTMEM_0a84;
  bank0_cc3a(0xb415);
  bank0_cc3a(0xb425);
  DAT_EXTMEM_b41a = DAT_EXTMEM_0a83;
  DAT_EXTMEM_b41b = DAT_EXTMEM_0a82;
  uVar1 = DAT_EXTMEM_0a83;
  uVar2 = bank0_cc2f(0xb42a,DAT_EXTMEM_0a82);
  DAT_EXTMEM_b418 = uVar2;
  DAT_EXTMEM_b419 = DAT_EXTMEM_0a84;
  DAT_EXTMEM_b428 = uVar1;
  DAT_EXTMEM_b429 = DAT_EXTMEM_0a84;
  return;
}



/* FUNCTION bank0_c83d | CPU 0xc83d | body 0x0c83d | file 0x0c841
 */

char bank0_c83d(void)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = '\0';
  bank0_e67d();
  DAT_INTMEM_25 = 0;
  do {
    if ((DAT_INTMEM_25 != 3) && (DAT_INTMEM_25 != 4)) {
      bank0_e838();
      if (cVar2 != '\0') {
        return cVar2;
      }
      common_0dc7(0xb220);
      cVar2 = (char)((ushort)DAT_INTMEM_25 * 4);
      common_0e08(CONCAT11((char)((ushort)DAT_INTMEM_25 * 4 >> 8) + -0x80,cVar2));
    }
    common_0dc7(&UNK_CODE_086d);
    cVar2 = cVar2 + '\x04';
    common_0e08(&UNK_CODE_086d);
    bVar1 = DAT_INTMEM_25;
    DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
  } while ((DAT_INTMEM_25 < 6) << 7 < '\0');
  return bVar1 - 5;
}



/* FUNCTION bank0_c8a3 | CPU 0xc8a3 | body 0x0c8a3 | file 0x0c8a7
 */

void bank0_c8a3(void)

{
  byte bVar1;
  char cVar2;
  
  bVar1 = DAT_EXTMEM_c6b3;
  if ((bVar1 & 0x30) != 0) {
    return;
  }
  if (DAT_EXTMEM_0b28 != '\0') {
    if ((DAT_EXTMEM_0a2a & 0x81) != 0) {
      bank0_c8f1(0);
    }
    bank0_c991();
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((DAT_EXTMEM_0a2a & 0x81) == 0) {
    if (DAT_EXTMEM_09a4 == '\0') {
      cVar2 = bank0_c9b6();
      if (cVar2 == '\x04') {
        bank0_e125(3);
      }
      common_3651(1);
    }
    bank0_e7e1();
  }
  else {
    bank0_c8f1(0);
  }
  bank0_c991();
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* FUNCTION bank0_c8f1 | CPU 0xc8f1 | body 0x0c8f1 | file 0x0c8f5
 */

void bank0_c8f1(void)

{
  byte bVar1;
  
  bank0_e7d5(0xf);
  call_bank1_dd5f(1,0);
  bank0_e89d();
  bVar1 = DAT_EXTMEM_c657;
  DAT_EXTMEM_c657 = bVar1 & 0xfb;
  return;
}



/* FUNCTION bank0_c908 | CPU 0xc908 | body 0x0c908 | file 0x0c90c
 */

void bank0_c908(byte param_1,char param_2,char param_3)

{
  byte bVar1;
  
  PROGRAM_REMAINING_HIGH = param_2;
  PROGRAM_REMAINING_LOW = param_3;
  DAT_EXTMEM_0ada = param_1;
  bank0_dc80();
  if ((((PROGRAM_REMAINING_HIGH == -0x79) && (PROGRAM_REMAINING_LOW == -0x80)) &&
      (DAT_EXTMEM_0ada == 1)) && (DAT_EXTMEM_0ae5 != '\0')) {
    bank0_dfd9(1,5);
    DAT_EXTMEM_0ae5 = '\0';
    call_bank1_b0fa();
    call_bank1_bb6d();
  }
  else {
    bank0_dfd9(2,5);
  }
  bVar1 = DAT_EXTMEM_e423;
  DAT_EXTMEM_e423 = bVar1 | DAT_EXTMEM_0ada;
  bank0_9579(PROGRAM_REMAINING_HIGH,0xe424,PROGRAM_REMAINING_LOW);
  return;
}



/* FUNCTION bank0_c96c | CPU 0xc96c | body 0x0c96c | file 0x0c970
 */

void bank0_c96c(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9090;
  DAT_EXTMEM_9090 = bVar1 & 0x7f;
  bVar1 = DAT_EXTMEM_9000;
  DAT_EXTMEM_9000 = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_9000;
  DAT_EXTMEM_9000 = bVar1 & 0xfb;
  return;
}



/* FUNCTION bank0_c972 | CPU 0xc972 | body 0x0c972 | file 0x0c976
 */

void bank0_c972(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_9000;
  DAT_EXTMEM_9000 = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_9000;
  DAT_EXTMEM_9000 = bVar1 & 0xfb;
  return;
}



/* FUNCTION bank0_c981 | CPU 0xc981 | body 0x0c981 | file 0x0c985
 */

undefined1 bank0_c981(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_92c2;
  DAT_EXTMEM_92c2 = bVar1 & 0xbf | 0x40;
  return 0x10;
}



/* FUNCTION bank0_c982 | CPU 0xc982 | body 0x0c982 | file 0x0c986
 */

undefined1 bank0_c982(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_92c2;
  DAT_EXTMEM_92c2 = bVar1 & 0xbf | 0x40;
  return 0x10;
}



/* FUNCTION bank0_c991 | CPU 0xc991 | body 0x0c991 | file 0x0c995
 */

void bank0_c991(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc32;
  DAT_EXTMEM_cc32 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_cc31;
  DAT_EXTMEM_cc31 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_c99b | CPU 0xc99b | body 0x0c99b | file 0x0c99f
 */

void bank0_c99b(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_c9a2 | CPU 0xc9a2 | body 0x0c9a2 | file 0x0c9a6
 */

void bank0_c9a2(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_91c0;
  DAT_EXTMEM_91c0 = bVar1 & 0xfd | 2;
  return;
}



/* FUNCTION bank0_c9a5 | CPU 0xc9a5 | body 0x0c9a5 | file 0x0c9a9
 */

void bank0_c9a5(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  return;
}



/* FUNCTION bank0_c9ac | CPU 0xc9ac | body 0x0c9ac | file 0x0c9b0
 */

void bank0_c9ac(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e716;
  DAT_EXTMEM_e716 = bVar1 & 0xfc | 3;
  return;
}



/* FUNCTION bank0_c9af | CPU 0xc9af | body 0x0c9af | file 0x0c9b3
 */

void bank0_c9af(byte *param_1)

{
  *param_1 = *param_1 & 0xfc | 3;
  return;
}



/* FUNCTION bank0_c9b6 | CPU 0xc9b6 | body 0x0c9b6 | file 0x0c9ba
 */

undefined1 bank0_c9b6(void)

{
  undefined1 *puVar1;
  
  puVar1 = &DAT_EXTMEM_0872;
  common_0e14(DAT_EXTMEM_0864,0x22);
  return *puVar1;
}



/* FUNCTION bank0_c9c5 | CPU 0xc9c5 | body 0x0c9c5 | file 0x0c9c9
 */

void bank0_c9c5(void)

{
  DAT_EXTMEM_0b80 = 0;
  DAT_EXTMEM_0b5e = 0;
  return;
}



/* FUNCTION bank0_c9cf | CPU 0xc9cf | body 0x0c9cf | file 0x0c9d3
 */

void bank0_c9cf(void)

{
  common_0e14(DAT_EXTMEM_0864,&UNK_CODE_0872,0x22);
  return;
}



/* FUNCTION bank0_c9d2 | CPU 0xc9d2 | body 0x0c9d2 | file 0x0c9d6
 */

void bank0_c9d2(undefined1 *param_1)

{
  common_0e14(*param_1,&UNK_CODE_0872,0x22);
  return;
}



/* FUNCTION bank0_c9d3 | CPU 0xc9d3 | body 0x0c9d3 | file 0x0c9d7
 */

void bank0_c9d3(void)

{
  common_0e14(&UNK_CODE_0872,0x22);
  return;
}



/* FUNCTION bank0_c9d6 | CPU 0xc9d6 | body 0x0c9d6 | file 0x0c9da
 */

void bank0_c9d6(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_c9dc | CPU 0xc9dc | body 0x0c9dc | file 0x0c9e0
 */

char bank0_c9dc(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return '\x06' - (((0x16U < (byte)(DAT_INTMEM_21 * '\t')) << 7) >> 7);
}



/* FUNCTION bank0_c9dd | CPU 0xc9dd | body 0x0c9dd | file 0x0c9e1
 */

char bank0_c9dd(void)

{
  return '\x06' - (((0x16U < (byte)(DAT_INTMEM_21 * '\t')) << 7) >> 7);
}



/* FUNCTION bank0_c9df | CPU 0xc9df | body 0x0c9df | file 0x0c9e3
 */

char bank0_c9df(char param_1)

{
  return '\x06' - (((0x16U < (byte)(param_1 * '\t')) << 7) >> 7);
}



/* FUNCTION bank0_c9ed | CPU 0xc9ed | body 0x0c9ed | file 0x0c9f1
 */

undefined1 bank0_c9ed(undefined1 param_1)

{
  DAT_EXTMEM_b296 = 4;
  DAT_EXTMEM_b251 = param_1;
  return DAT_EXTMEM_05ce;
}



/* FUNCTION bank0_ca00 | CPU 0xca00 | body 0x0ca00 | file 0x0ca04
 */

void bank0_ca00(void)

{
  common_0e14(DAT_EXTMEM_0864,&UNK_CODE_0871,0x22);
  return;
}



/* FUNCTION bank0_ca07 | CPU 0xca07 | body 0x0ca07 | file 0x0ca0b
 */

void bank0_ca07(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_ca0d | CPU 0xca0d | body 0x0ca0d | file 0x0ca11
 */

void bank0_ca0d(void)

{
  DAT_EXTMEM_b296 = 4;
  return;
}



/* FUNCTION bank0_ca14 | CPU 0xca14 | body 0x0ca14 | file 0x0ca18
 */

void bank0_ca14(undefined1 param_1)

{
  char in_PSW;
  
  DAT_EXTMEM_0864 = *(undefined1 *)CONCAT11('\b' - (in_PSW >> 7),param_1);
  return;
}



/* FUNCTION bank0_ca21 | CPU 0xca21 | body 0x0ca21 | file 0x0ca25
 */

void bank0_ca21(void)

{
  common_0e14(&UNK_CODE_0891);
  return;
}



/* FUNCTION bank0_ca27 | CPU 0xca27 | body 0x0ca27 | file 0x0ca2b
 */

char bank0_ca27(void)

{
  return DAT_INTMEM_21 - DAT_EXTMEM_09a3;
}



/* FUNCTION bank0_ca31 | CPU 0xca31 | body 0x0ca31 | file 0x0ca35
 */

void bank0_ca31(void)

{
  byte bVar1;
  
  DAT_EXTMEM_92c6 = 5;
  DAT_EXTMEM_92c7 = 0;
  bVar1 = DAT_EXTMEM_9201;
  DAT_EXTMEM_9201 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_9201;
  DAT_EXTMEM_9201 = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_92c1;
  DAT_EXTMEM_92c1 = bVar1 & 0xfd | 2;
  bVar1 = DAT_EXTMEM_920c;
  DAT_EXTMEM_920c = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_920c;
  DAT_EXTMEM_920c = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c20c;
  DAT_EXTMEM_c20c = bVar1 & 0xbf | 0x40;
  bVar1 = DAT_EXTMEM_c208;
  DAT_EXTMEM_c208 = bVar1 & 0xef;
  bVar1 = DAT_EXTMEM_92c0;
  DAT_EXTMEM_92c0 = bVar1 & 0xfe | 1;
  bVar1 = DAT_EXTMEM_92c1;
  DAT_EXTMEM_92c1 = bVar1 & 0xfe | 1;
  bVar1 = DAT_EXTMEM_92c5;
  DAT_EXTMEM_92c5 = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_9241;
  DAT_EXTMEM_9241 = bVar1 & 0xef | 0x10;
  bVar1 = DAT_EXTMEM_9241;
  DAT_EXTMEM_9241 = bVar1 & 0x3f | 0xc0;
  return;
}



/* FUNCTION bank0_ca92 | CPU 0xca92 | body 0x0ca92 | file 0x0ca96
 */

char bank0_ca92(char param_1)

{
  char cVar1;
  char *pcVar2;
  
  DAT_EXTMEM_0ad1 = param_1;
  bank0_e255();
  cVar1 = '\0';
  if (param_1 != '\0') {
    DAT_INTMEM_4e = 0;
    while( true ) {
      pcVar2 = (char *)&DAT_EXTMEM_09a3;
      cVar1 = DAT_INTMEM_4e - DAT_EXTMEM_09a3;
      if (DAT_EXTMEM_09a3 <= DAT_INTMEM_4e) break;
      bank0_ca14();
      bank0_c9d3();
      if ((*pcVar2 == '\x04') &&
         (DAT_INTMEM_4f =
               *(char *)CONCAT11('\x06' - (((0x10 < DAT_INTMEM_4e * '\t') << 7) >> 7),
                                 DAT_INTMEM_4e * '\t' - 0x11), DAT_INTMEM_4f != '\0')) {
        DAT_EXTMEM_05ce = DAT_INTMEM_4e;
        DAT_EXTMEM_06df = 2;
        DAT_EXTMEM_06e0 = '\0';
        if (DAT_EXTMEM_0ad1 != '\0') {
          DAT_EXTMEM_06e0 = DAT_INTMEM_4f;
        }
        common_267a(9);
      }
      DAT_INTMEM_4e = DAT_INTMEM_4e + 1;
    }
  }
  return cVar1;
}



/* FUNCTION bank0_caf3 | CPU 0xcaf3 | body 0x0caf3 | file 0x0caf7
 */

void bank0_caf3(undefined1 param_1)

{
  char cVar1;
  char *pcVar2;
  
  DAT_EXTMEM_0a8b = param_1;
  bank0_9952(&UNK_CODE_0879);
  bank0_99b0();
  cVar1 = '\x06';
  bank0_cf31();
  if (cVar1 != '\0') {
    return;
  }
  DAT_INTMEM_65 = 0xf;
  pcVar2 = &DAT_EXTMEM_0879;
  bank0_995c(DAT_EXTMEM_0a8b);
  bank0_99da(*pcVar2 + '\x01');
  cVar1 = '\0';
  bank0_9926(0x10,0,0);
  bank0_e85c();
  if (cVar1 != '\0') {
    return;
  }
  DAT_INTMEM_64 = DAT_INTMEM_64 + '\x01';
  if (DAT_INTMEM_64 == '\0') {
    DAT_INTMEM_63 = DAT_INTMEM_63 + '\x01';
  }
  cVar1 = DAT_EXTMEM_8001;
  if (cVar1 < '\0') {
    cVar1 = '\0';
    bank0_9924(0);
    bank0_e85c();
    if (cVar1 != '\0') {
      return;
    }
  }
  return;
}



/* FUNCTION bank0_cb53 | CPU 0xcb53 | body 0x0cb53 | file 0x0cb57
 */

void bank0_cb53(void)

{
  byte bVar1;
  
  if (DAT_EXTMEM_0a2a == '\x04') {
    bank0_dced(4);
    bank0_e6dc(0);
  }
  if (DAT_EXTMEM_0b27 == '\x01') {
    call_bank1_b911();
    bVar1 = DAT_EXTMEM_92e1;
    DAT_EXTMEM_92e1 = bVar1 & 0xbf | 0x40;
    bVar1 = DAT_EXTMEM_92c2;
    DAT_EXTMEM_92c2 = bVar1 & 0xbf;
    return;
  }
  if (DAT_EXTMEM_0b27 == '\x02') {
    bVar1 = DAT_EXTMEM_91c0;
    DAT_EXTMEM_91c0 = bVar1 & 0xfd;
    return;
  }
  if (DAT_EXTMEM_0b27 == '\x04') {
    bVar1 = DAT_EXTMEM_cc30;
    DAT_EXTMEM_cc30 = bVar1 & 0xfe;
    bVar1 = DAT_EXTMEM_e710;
    DAT_EXTMEM_e710 = bVar1 & 0xe0 | 0x1f;
    bVar1 = DAT_EXTMEM_91c0;
    DAT_EXTMEM_91c0 = bVar1 & 0xfd;
    bank0_bf8a(0xcc3b);
  }
  return;
}



/* FUNCTION bank0_cbb2 | CPU 0xcbb2 | body 0x0cbb2 | file 0x0cbb6
 */

void bank0_cbb2(char param_1)

{
  byte bVar1;
  
  bank0_a2e1();
  bVar1 = bank0_a326();
  bank0_a309(bVar1 & 0xc0 | 1);
  param_1 = param_1 + '\x01';
  bank0_a2c1(0x41,param_1);
  bank0_a2cd();
  bVar1 = bank0_a326();
  bank0_a309(bVar1 & 0xc0 | 1);
  param_1 = param_1 + '\x01';
  bank0_a2c1(0x42,param_1);
  bank0_a347();
  bank0_a3b4();
  bank0_a2db();
  bVar1 = bank0_a326();
  bank0_a309(bVar1 & 0xc0 | 2);
  param_1 = param_1 + '\x01';
  bank0_a2c1(0x41,param_1);
  bank0_a2cd();
  bVar1 = bank0_a326();
  bank0_a309(bVar1 & 0xc0 | 2);
  bank0_a2c1(0x42,param_1 + '\x01');
  bank0_a347();
  bank0_a3b4();
  common_0c29();
  bank0_e716();
  return;
}



/* FUNCTION bank0_cc10 | CPU 0xcc10 | body 0x0cc10 | file 0x0cc14
 */

void bank0_cc10(char param_1,char param_2,byte param_3)

{
  common_0c29(param_2 << 7 | param_3,0xaf,2);
  common_0c0b(param_1 + '\x01');
  return;
}



/* FUNCTION bank0_cc1a | CPU 0xcc1a | body 0x0cc1a | file 0x0cc1e
 */

void bank0_cc1a(char param_1)

{
  common_0c29(0xaf);
  common_0c0b(param_1 + '\x01');
  return;
}



/* FUNCTION bank0_cc1c | CPU 0xcc1c | body 0x0cc1c | file 0x0cc20
 */

void bank0_cc1c(char param_1)

{
  common_0c29();
  common_0c0b(param_1 + '\x01');
  return;
}



/* FUNCTION bank0_cc23 | CPU 0xcc23 | body 0x0cc23 | file 0x0cc27
 */

undefined1 bank0_cc23(byte *param_1,char param_2,undefined1 param_3)

{
  *param_1 = *param_1 & 0xef | param_2 << 4;
  return param_3;
}



/* FUNCTION bank0_cc2f | CPU 0xcc2f | body 0x0cc2f | file 0x0cc33
 */

undefined1 bank0_cc2f(undefined1 *param_1,undefined1 param_2,undefined1 param_3)

{
  *param_1 = param_3;
  param_1[1] = param_2;
  return DAT_EXTMEM_0a85;
}



/* FUNCTION bank0_cc3a | CPU 0xcc3a | body 0x0cc3a | file 0x0cc3e
 */

void bank0_cc3a(undefined1 *param_1)

{
  *param_1 = 6;
  param_1[1] = 4;
  param_1[2] = 0;
  return;
}



/* FUNCTION bank0_cc45 | CPU 0xcc45 | body 0x0cc45 | file 0x0cc49
 */

void bank0_cc45(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_cc4c | CPU 0xcc4c | body 0x0cc4c | file 0x0cc50
 */

void bank0_cc4c(void)

{
  common_0c0b(0xaf,0x78,2);
  return;
}



/* FUNCTION bank0_cc55 | CPU 0xcc55 | body 0x0cc55 | file 0x0cc59
 */

undefined1 bank0_cc55(undefined1 param_1)

{
  return param_1;
}



/* FUNCTION bank0_cc5c | CPU 0xcc5c | body 0x0cc5c | file 0x0cc60
 */

byte bank0_cc5c(char param_1,byte param_2)

{
  return param_1 << 7 | param_2;
}



/* FUNCTION bank0_cc66 | CPU 0xcc66 | body 0x0cc66 | file 0x0cc6a
 */

byte bank0_cc66(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_b402;
  return bVar1 & 0xfd;
}



/* FUNCTION bank0_cc6d | CPU 0xcc6d | body 0x0cc6d | file 0x0cc71
 */

void bank0_cc6d(void)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  
  bVar2 = bank0_a2e1();
  bank0_a2ee(bVar2 & 0xf0 | 0xe);
  bank0_a2c1(1);
  cVar1 = '<';
  cVar3 = common_0c29(0,0x3c);
  cVar1 = cVar1 + '\x01';
  bank0_a34b(cVar3 + '\x01',cVar1);
  common_0c29(0);
  bank0_e716();
  if ((DAT_EXTMEM_0a2b & 1) != 1) {
    bVar2 = bank0_a2e1();
    bank0_a2fe(bVar2 & 0xf0 | 7);
    cVar1 = cVar1 + '\x01';
    bank0_a2c1(2,cVar1);
    bank0_e716();
  }
  if ((DAT_EXTMEM_0a2b >> 1 & 1) != 1) {
    bVar2 = bank0_a2e1();
    bVar2 = bank0_a32a(bVar2 & 0xf0 | 7);
    bank0_a309(bVar2 & 0xc0 | 3);
    bank0_a2c1(2,cVar1 + '\x01');
    bank0_e716();
  }
  return;
}



/* FUNCTION bank0_ccca | CPU 0xccca | body 0x0ccca | file 0x0ccce
 */

void bank0_ccca(void)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = DAT_EXTMEM_ca06;
  DAT_EXTMEM_ca06 = bVar1 & 0xef;
  bank0_c7d6();
  common_0c29(0x22,0x84,0x40,2);
  common_0c29(0x50);
  bank0_99bc(0xb401);
  pbVar2 = &DAT_EXTMEM_b482;
  bank0_99bc();
  *pbVar2 = *pbVar2 & 0xf | 0xf0;
  bVar1 = DAT_EXTMEM_b401;
  bank0_99b8(bVar1 & 0xfe);
  bVar1 = DAT_EXTMEM_b430;
  DAT_EXTMEM_b430 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_b298;
  DAT_EXTMEM_b298 = bVar1 & 0xef | 0x10;
  common_0c29(0x70,0x43,0x60);
  bVar1 = common_0c0b(0x25);
  common_0c29(bVar1 & 0x7f | 0x80);
  return;
}



/* FUNCTION bank0_cd24 | CPU 0xcd24 | body 0x0cd24 | file 0x0cd28
 */

void bank0_cd24(byte param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  DAT_EXTMEM_0ad3 = param_1;
  bank0_e6ef();
  if ((DAT_EXTMEM_0ad3 & 1) != 0) {
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfe;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfd | 2;
  }
  bank0_e736(7,0xcf,1);
  if ((DAT_EXTMEM_0ad3 & 1) != 0) {
    bVar1 = DAT_EXTMEM_e762;
    pbVar2 = &DAT_EXTMEM_e764;
    if ((bVar1 >> 4 & 1) != 0) {
      bank0_cc45();
      *pbVar2 = *pbVar2 & 0xfd;
      DAT_EXTMEM_09a7 = 0;
      return;
    }
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xf7;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfb;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfe;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfd;
    DAT_EXTMEM_09a7 = 1;
  }
  return;
}



/* FUNCTION bank0_cd7e | CPU 0xcd7e | body 0x0cd7e | file 0x0cd82
 */

void bank0_cd7e(undefined1 param_1,undefined1 *param_2)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  
  *param_2 = param_1;
  cVar1 = '\x01';
  bVar2 = bank0_a316();
  bVar2 = bVar2 & 0x3f;
  bank0_e7bc(bVar2);
  if (cVar1 == '\0') {
    bVar4 = common_0c0b(0x40,0x12,2);
    bVar3 = bank0_a36d(~DAT_EXTMEM_0b85 & bVar4);
    bVar3 = bank0_a37d(~bVar3 & bVar4);
    bVar3 = bank0_a38d(~bVar3 & bVar4);
    bVar4 = ~bVar3 & bVar4;
  }
  else {
    bVar3 = common_0c0b(0x40,0x12,2);
    bVar4 = bank0_a36d(DAT_EXTMEM_0b85 | bVar3);
    bVar4 = bank0_a37d(bVar4 | bVar3);
    bVar4 = bank0_a38d(bVar4 | bVar3);
    bVar4 = bVar4 | bVar3;
  }
  common_0c29(bVar4,0x3f);
  bank0_df21();
  bVar4 = bank0_a316();
  bank0_e713(bVar4 & 0xc0 | bVar2);
  bank0_e7f9();
  return;
}



/* FUNCTION bank0_cd81 | CPU 0xcd81 | body 0x0cd81 | file 0x0cd85
 */

void bank0_cd81(char param_1)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  bVar1 = bank0_a316();
  bVar1 = bVar1 & 0x3f;
  bank0_e7bc(bVar1);
  if (param_1 == '\0') {
    bVar3 = common_0c0b(0x40,0x12,2);
    bVar2 = bank0_a36d(~DAT_EXTMEM_0b85 & bVar3);
    bVar2 = bank0_a37d(~bVar2 & bVar3);
    bVar2 = bank0_a38d(~bVar2 & bVar3);
    bVar3 = ~bVar2 & bVar3;
  }
  else {
    bVar2 = common_0c0b(0x40,0x12,2);
    bVar3 = bank0_a36d(DAT_EXTMEM_0b85 | bVar2);
    bVar3 = bank0_a37d(bVar3 | bVar2);
    bVar3 = bank0_a38d(bVar3 | bVar2);
    bVar3 = bVar3 | bVar2;
  }
  common_0c29(bVar3,0x3f);
  bank0_df21();
  bVar3 = bank0_a316();
  bank0_e713(bVar3 & 0xc0 | bVar1);
  bank0_e7f9();
  return;
}



/* FUNCTION bank0_cdd7 | CPU 0xcdd7 | body 0x0cdd7 | file 0x0cddb
 */

void bank0_cdd7(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc3f;
  if (((bVar1 >> 1 & 1) == 1) || (bVar1 = DAT_EXTMEM_cc3f, (bVar1 >> 2 & 1) != 0)) {
    bank0_cfda();
  }
  bank0_ce2f();
  call_bank1_ecfa();
  bVar1 = DAT_EXTMEM_c233;
  DAT_EXTMEM_c233 = bVar1 & 0xfc;
  bank0_set_xdata_bit2_bcbe();
  bank0_e736(0,0x14,2);
  bVar1 = DAT_EXTMEM_c233;
  DAT_EXTMEM_c233 = bVar1 & 0xfb;
  bank0_e457(0,10,3);
  do {
    bVar1 = DAT_EXTMEM_e712;
    if (((bVar1 & 1) == 1) || (bVar1 = DAT_EXTMEM_e712, (bVar1 & 2) != 0)) break;
    bVar1 = DAT_EXTMEM_cc11;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_e824();
  bank0_dced(0);
  bank0_d219();
  return;
}



/* FUNCTION bank0_ce2f | CPU 0xce2f | body 0x0ce2f | file 0x0ce33
 */

void bank0_ce2f(void)

{
  byte bVar1;
  byte *pbVar2;
  code *pcVar3;
  short sVar4;
  
  pbVar2 = &DAT_EXTMEM_cc30;
  bank0_bc92();
  bVar1 = bank0_bce5();
  *pbVar2 = bVar1 | 4;
  bank0_bc92(0xc6a8);
  DAT_EXTMEM_cc33 = 4;
  bVar1 = DAT_EXTMEM_e324;
  DAT_EXTMEM_e324 = bVar1 & 0xfb;
  pcVar3 = bank0_cc3a + 1;
  bVar1 = DAT_EXTMEM_cc3b;
  DAT_EXTMEM_cc3b = bVar1 & 0xfe;
  bank0_bc8f();
  bank0_bcd5();
  bank0_bcdd();
  *pcVar3 = (code)((byte)*pcVar3 & 0xbf);
  bVar1 = bank0_bcec();
  *pcVar3 = (code)(bVar1 | 3);
  bVar1 = DAT_EXTMEM_cc3e;
  DAT_EXTMEM_cc3e = bVar1 & 0xfe;
  sVar4 = -0x33c7;
  bank0_bc88();
  pbVar2 = (byte *)(sVar4 + 1);
  bank0_bcab();
  bVar1 = bank0_bcf3();
  *pbVar2 = bVar1 | 0x60;
  bank0_bc92(0xca81);
  return;
}



/* FUNCTION bank0_ce86 | CPU 0xce86 | body 0x0ce86 | file 0x0ce8a
 */

void bank0_ce86(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9091;
  if (((bVar1 & 1) != 0) && (bVar1 = DAT_EXTMEM_9091, (bVar1 >> 2 & 1) != 1)) {
    bank0_a4ff();
  }
  bVar1 = DAT_EXTMEM_9002;
  if (((bVar1 >> 1 & 1) != 1) && (bVar1 = DAT_EXTMEM_9091, (bVar1 >> 1 & 1) != 0)) {
    bank0_d177();
    DAT_EXTMEM_9091 = 2;
  }
  bVar1 = DAT_EXTMEM_9091;
  if ((bVar1 >> 2 & 1) != 0) {
    bank0_de5c();
    DAT_EXTMEM_9091 = 4;
  }
  bVar1 = DAT_EXTMEM_9091;
  if ((bVar1 >> 3 & 1) != 0) {
    bank0_b22f();
    DAT_EXTMEM_9091 = 8;
  }
  bVar1 = DAT_EXTMEM_9091;
  if ((bVar1 >> 4 & 1) != 0) {
    bank0_b5b1();
    DAT_EXTMEM_9091 = 0x10;
  }
  return;
}



/* FUNCTION bank0_cedc | CPU 0xcedc | body 0x0cedc | file 0x0cee0
 */

void bank0_cedc(void)

{
  undefined1 uVar1;
  undefined *puVar2;
  
  DAT_EXTMEM_0ab3 = DAT_EXTMEM_0b19;
  DAT_EXTMEM_0ab4 = DAT_EXTMEM_0b18;
  if ((DAT_EXTMEM_0b17 != '\0') || (DAT_EXTMEM_0b16 != '\0')) {
    return;
  }
  puVar2 = &UNK_CODE_0ab4;
  if (DAT_EXTMEM_0b19 != '\0') {
    return;
  }
  if (DAT_EXTMEM_0b18 == '\x04') {
    bank0_a5ff();
    *puVar2 = 0x28;
    puVar2[1] = 0x5b;
    uVar1 = 0x90;
  }
  else {
    if (DAT_EXTMEM_0b18 != '\x05') {
      return;
    }
    bank0_a5ff();
    *puVar2 = 0x42;
    puVar2[1] = 0x5b;
    uVar1 = 0x4e;
  }
  puVar2[2] = uVar1;
  bank0_b2ec();
  return;
}



/* FUNCTION bank0_cf31 | CPU 0xcf31 | body 0x0cf31 | file 0x0cf35
 */

void bank0_cf31(byte param_1)

{
  byte bVar1;
  
  DAT_EXTMEM_0a92 = 0;
  DAT_EXTMEM_0a91 = param_1;
  while( true ) {
    if (DAT_EXTMEM_0a91 <= DAT_EXTMEM_0a92) {
      return;
    }
    bVar1 = DAT_EXTMEM_0a91;
    bank0_e7c9(DAT_EXTMEM_0a92 - DAT_EXTMEM_0a91);
    if (bVar1 != 0) break;
    common_0dc7(0xb220);
    common_0e08(CONCAT11((char)((ushort)DAT_EXTMEM_0a92 * 4 >> 8) + -0x80,
                         (char)((ushort)DAT_EXTMEM_0a92 * 4)));
    DAT_INTMEM_64 = DAT_INTMEM_64 + '\x01';
    if (DAT_INTMEM_64 == '\0') {
      DAT_INTMEM_63 = DAT_INTMEM_63 + '\x01';
    }
    DAT_EXTMEM_0a92 = DAT_EXTMEM_0a92 + 1;
  }
  return;
}



/* FUNCTION bank0_cf86 | CPU 0xcf86 | body 0x0cf86 | file 0x0cf8a
 */

void bank0_cf86(char param_1)

{
  undefined1 uVar1;
  short sVar2;
  
  if (param_1 == '\0') {
    DAT_INTMEM_3e = 0xff;
  }
  else {
    DAT_INTMEM_3e = 0;
  }
  bank0_bf29(0xff,0xc430);
  bank0_bf29(0xc440);
  sVar2 = -0x6f6a;
  bank0_bf29();
  sVar2 = sVar2 + 1;
  bank0_bf29();
  *(undefined1 *)(sVar2 + 1) = 3;
  bank0_bf26(DAT_INTMEM_3e);
  bank0_bf29(0xc448);
  bank0_bf29(0x9011);
  bank0_bf2a();
  uVar1 = 3;
  if (param_1 != '\0') {
    uVar1 = 2;
  }
  DAT_EXTMEM_9018 = uVar1;
  uVar1 = 0xfe;
  if (param_1 != '\0') {
    uVar1 = 0;
  }
  DAT_EXTMEM_9010 = uVar1;
  return;
}



/* FUNCTION bank0_cfda | CPU 0xcfda | body 0x0cfda | file 0x0cfde
 */

void bank0_cfda(void)

{
  byte bVar1;
  byte *pbVar2;
  
  bank0_bcc5(0xcc3f);
  bank0_e736(0,9,0);
  pbVar2 = &DAT_EXTMEM_cc3f;
  bVar1 = DAT_EXTMEM_cc3f;
  bVar1 = bank0_d01f(bVar1 & 0xfd);
  *pbVar2 = bVar1 & 0xdf | 0x20;
  bank0_e736(1,0x67,1);
  pbVar2 = &DAT_EXTMEM_cc3f;
  bVar1 = DAT_EXTMEM_cc3f;
  bVar1 = bank0_d01f(bVar1 & 0xfb);
  *pbVar2 = bVar1 & 0xbf | 0x40;
  bank0_e736(0,0xf9,0);
  bVar1 = DAT_EXTMEM_cc3d;
  DAT_EXTMEM_cc3d = bVar1 & 0x7f;
  return;
}



