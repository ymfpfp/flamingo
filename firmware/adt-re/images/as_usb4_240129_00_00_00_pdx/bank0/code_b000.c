/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_b095 | CPU 0xb095 | body 0x0b095 | file 0x0b099
 */

void bank0_b095(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  
  bVar3 = common_0c0b(6,0x14,2);
  common_0c29(bVar3 & 0xfe);
  cVar1 = 'M';
  common_0c0b(0x4d,0x12);
  bank0_a3bd();
  bVar3 = common_0c0b(cVar1 + -1);
  common_0c29(bVar3 & 0xef);
  common_0c29(2,0x4e);
  bVar3 = common_0c0b(0x4c);
  common_0c29(bVar3 & 0xdf);
  common_0c29(4,0x4e);
  common_0c29(1,0x58);
  bVar3 = common_0c0b(2,0x18);
  bVar3 = bank0_a341(bVar3 & 0xfd);
  bVar3 = bank0_a341(bVar3 & 0xfb);
  bVar3 = bank0_a341(bVar3 & 0xf7);
  common_0c29(bVar3 & 0xef);
  cVar1 = '\x14';
  bank0_a33a(4,0x14);
  bank0_a3bd();
  cVar1 = cVar1 + '\x01';
  common_0c29(1,0x11,cVar1);
  bVar3 = common_0c0b(4,cVar1 + -1);
  bVar3 = bank0_a341(bVar3 & 0xfd);
  common_0c29(bVar3 & 0xef);
  cVar1 = '\x02';
  bVar3 = bank0_a33a(2,0x18);
  bVar3 = bank0_a341(bVar3 & 0xfb | 4);
  bank0_a341(bVar3 & 0xf7 | 8);
  bank0_a3bd();
  cVar2 = '\x14';
  bVar3 = common_0c0b(cVar1 + '\x01',0x14);
  bVar3 = bank0_a341(bVar3 & 0xfe);
  common_0c29(bVar3 | 1);
  common_0c29(8,8,cVar2 + '\x01');
  bank0_e62c();
  bank0_e7f9();
  call_bank1_e5b3();
  call_bank1_e89c();
  bank0_b705();
  bank0_c08e();
  bank0_d47e();
  bank0_e41c();
  bank0_cbb2();
  call_bank1_dc95();
  bank0_e082(0);
  bank0_e669();
  return;
}



/* FUNCTION bank0_spi_program_driver_b168 | CPU 0xb168 | body 0x0b168 | file 0x0b16c
 */

void bank0_spi_program_driver_b168(void)

{
  bool bVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  char *pcVar6;
  byte *pbVar7;
  
  pcVar6 = "O";
  common_0e08();
  DAT_INTMEM_51 = '\0';
  DAT_INTMEM_52 = 0;
  do {
    uVar4 = bank0_b7ac();
    uVar2 = 6;
    bank0_bd0b(uVar4);
    bank0_b83a();
    *pcVar6 = DAT_INTMEM_51;
    pcVar6[1] = DAT_INTMEM_52;
    pbVar7 = &SPI_OPCODE;
    bVar5 = bank0_b7d4(2);
    *pbVar7 = bVar5 | 3;
    common_0dc7(&UNK_CODE_0ad4);
    SPI_ADDRESS_LOW = uVar2;
    bank0_b7f1(&UNK_CODE_0ad4);
    bank0_b7ff(&UNK_CODE_0ad4);
    cVar3 = ((PROGRAM_REMAINING_LOW < DAT_EXTMEM_0ada + 1) << 7) >> 7;
    if ((PROGRAM_REMAINING_HIGH < (byte)-cVar3) << 7 < '\0') {
      bank0_b814(PROGRAM_REMAINING_HIGH + cVar3,&UNK_CODE_0ad8);
      PROGRAM_REMAINING_HIGH = 0;
      PROGRAM_REMAINING_LOW = 0;
    }
    else {
      DAT_EXTMEM_c8a3 = 0;
      DAT_EXTMEM_c8a4 = DAT_EXTMEM_0ada;
      common_0de0(&UNK_CODE_0ad4,DAT_EXTMEM_0ada);
      common_0ce1(0,0);
      common_0e08(&UNK_CODE_0ad4);
      bVar1 = PROGRAM_REMAINING_LOW < DAT_EXTMEM_0ada;
      PROGRAM_REMAINING_LOW = PROGRAM_REMAINING_LOW - DAT_EXTMEM_0ada;
      PROGRAM_REMAINING_HIGH = PROGRAM_REMAINING_HIGH + ((bVar1 << 7) >> 7);
      bVar1 = CARRY1(DAT_EXTMEM_0ada,DAT_INTMEM_52);
      DAT_INTMEM_52 = DAT_EXTMEM_0ada + DAT_INTMEM_52;
      DAT_INTMEM_51 = DAT_INTMEM_51 - ((bVar1 << 7) >> 7);
    }
    SPI_START_STATUS = 1;
    do {
      bVar5 = SPI_START_STATUS;
    } while ((bVar5 & 1) == 1);
    cVar3 = '\x01';
    bank0_de8e();
    if (cVar3 == '\0') {
      return;
    }
    pcVar6 = "";
    bVar5 = PROGRAM_REMAINING_HIGH;
    if (PROGRAM_REMAINING_HIGH == 0) {
      pcVar6 = "";
      bVar5 = PROGRAM_REMAINING_LOW;
    }
  } while (bVar5 != 0);
  return;
}



/* FUNCTION bank0_b22f | CPU 0xb22f | body 0x0b22f | file 0x0b233
 */

void bank0_b22f(void)

{
  byte *pbVar1;
  
  if (DAT_EXTMEM_0b57 == '\x05') {
    bank0_a6ce();
    return;
  }
  for (pbVar1 = BYTE_ARRAY_CODE_b242; (*pbVar1 != 0 || (pbVar1[1] != 0)); pbVar1 = pbVar1 + 3) {
    if (pbVar1[2] == DAT_EXTMEM_0b15) goto LAB_CODE_0e42;
  }
  pbVar1 = pbVar1 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar1)(DAT_EXTMEM_0b57);
  return;
}



/* FUNCTION bank0_b2ec | CPU 0xb2ec | body 0x0b2ec | file 0x0b2f0
 */

void bank0_b2ec(void)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  
  cVar2 = bank0_a62e();
  if (cVar2 == '\x02') {
    DAT_EXTMEM_0b1d = 2;
    DAT_EXTMEM_0b1e = 0;
  }
  else {
    DAT_EXTMEM_0b1d = 0;
    DAT_EXTMEM_0b1e = 0x40;
  }
  DAT_EXTMEM_0b1f = 0;
  DAT_EXTMEM_0b20 = 0;
  DAT_EXTMEM_0b21 = DAT_EXTMEM_0b1b;
  DAT_EXTMEM_0b22 = DAT_EXTMEM_0b1a;
  if (DAT_EXTMEM_0b1a == 0 && DAT_EXTMEM_0b1b == 0) {
    return;
  }
  if ((DAT_EXTMEM_0b1b < DAT_EXTMEM_0b23 - (((DAT_EXTMEM_0b1a < DAT_EXTMEM_0b24) << 7) >> 7)) << 7 <
      '\0') {
    DAT_EXTMEM_0b24 = DAT_EXTMEM_0b1a;
    DAT_EXTMEM_0b23 = DAT_EXTMEM_0b1b;
  }
  DAT_EXTMEM_0b21 = DAT_EXTMEM_0b23;
  DAT_EXTMEM_0b22 = DAT_EXTMEM_0b24;
  if (DAT_EXTMEM_0b1c < 3) {
    cVar1 = '\0';
    cVar2 = '\0';
    while ((byte)(cVar2 - (((DAT_EXTMEM_0b22 < cVar1 + 1U) << 7) >> 7)) <= DAT_EXTMEM_0b21) {
      puVar4 = (undefined1 *)0xb1c;
      if (DAT_EXTMEM_0b1c == 0) {
        bank0_a6be();
        uVar3 = *puVar4;
LAB_CODE_b37f:
        bank0_a60f();
        *puVar4 = uVar3;
      }
      else {
        if (DAT_EXTMEM_0b1c == 1) {
          bank0_a6be();
          uVar3 = *puVar4;
          goto LAB_CODE_b37f;
        }
        bank0_a60f();
        *puVar4 = 0;
      }
      cVar1 = cVar1 + '\x01';
      if (cVar1 == '\0') {
        cVar2 = cVar2 + '\x01';
      }
    }
  }
  DAT_EXTMEM_0b1c = 0;
  DAT_EXTMEM_0b25 = 0x9e;
  DAT_EXTMEM_0b26 = 0;
  return;
}



/* FUNCTION bank0_b3a4 | CPU 0xb3a4 | body 0x0b3a4 | file 0x0b3a8
 */

char bank0_b3a4(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  
  bVar2 = DAT_EXTMEM_9090;
  cVar1 = '\0';
  if ((char)bVar2 < '\0') {
    cVar1 = DAT_EXTMEM_0b18 + -1;
    if (DAT_EXTMEM_0b18 == '\0') {
      cVar1 = DAT_EXTMEM_0b16 - 2;
      if ((DAT_EXTMEM_0b16 < 2) << 7 < '\0') {
        if (DAT_EXTMEM_0b16 == 0) {
          puVar5 = &DAT_EXTMEM_0b3b;
          DAT_EXTMEM_0b3b = 0;
          uVar3 = bank0_a641(bVar2 & 0x80);
          *puVar5 = uVar3;
          common_49c3();
        }
        else {
          DAT_EXTMEM_0b3b = 1;
          if (DAT_EXTMEM_000a != '\0') {
            common_4f50();
          }
          bank0_be9a(0);
          bank0_a675();
          pbVar4 = &DAT_EXTMEM_9000;
          bVar2 = DAT_EXTMEM_9000;
          bVar2 = bank0_a647(bVar2 & 0xfe | 1);
          *pbVar4 = bVar2 | 1;
          DAT_INTMEM_3c = '\0';
          DAT_INTMEM_3d = '\0';
          do {
            *(undefined1 *)CONCAT11(DAT_INTMEM_3c + -0x28,DAT_INTMEM_3d) = 0;
            DAT_INTMEM_3d = DAT_INTMEM_3d + '\x01';
            if (DAT_INTMEM_3d == '\0') {
              DAT_INTMEM_3c = DAT_INTMEM_3c + '\x01';
            }
          } while ((DAT_INTMEM_3d != '`') || (DAT_INTMEM_3c != '\x06'));
          DAT_EXTMEM_de30 = 3;
          DAT_EXTMEM_de36 = 0;
        }
        bVar2 = DAT_EXTMEM_9200;
        DAT_EXTMEM_9200 = bVar2 & 0xbf | 0x40;
        pbVar4 = &DAT_EXTMEM_900b;
        bank0_a6e5();
        *pbVar4 = *pbVar4 & 0xfe;
        bVar2 = DAT_EXTMEM_9200;
        bank0_a68e(bVar2 & 0xbf);
        bVar2 = DAT_EXTMEM_905f;
        DAT_EXTMEM_905f = bVar2 & 0xf7 | 8;
        cVar1 = bank0_a6f3();
        return cVar1;
      }
    }
  }
  return cVar1;
}



/* FUNCTION bank0_b457 | CPU 0xb457 | body 0x0b457 | file 0x0b45b
 */

void bank0_b457(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar1 = DAT_EXTMEM_92c0;
  DAT_EXTMEM_92c0 = bVar1 & 0x7f | 0x80;
  DAT_EXTMEM_91d1 = 0xf;
  DAT_EXTMEM_9300 = 0xc;
  DAT_EXTMEM_9301 = 0xc0;
  DAT_EXTMEM_9302 = 0xbf;
  DAT_EXTMEM_9091 = 0x1f;
  DAT_EXTMEM_9093 = 0xf;
  DAT_EXTMEM_91c1 = 0xf0;
  DAT_EXTMEM_9303 = 0x33;
  DAT_EXTMEM_9304 = 0x3f;
  DAT_EXTMEM_9305 = 0x40;
  DAT_EXTMEM_9002 = 0xe0;
  DAT_EXTMEM_9005 = 0xf0;
  DAT_EXTMEM_90e2 = 1;
  bVar1 = DAT_EXTMEM_905e;
  DAT_EXTMEM_905e = bVar1 & 0xfe;
  DAT_EXTMEM_c42c = 1;
  bVar1 = DAT_EXTMEM_c42d;
  DAT_EXTMEM_c42d = bVar1 & 0xfe;
  bank0_cf86(0);
  bank0_e0d5();
  bVar1 = DAT_EXTMEM_91c3;
  DAT_EXTMEM_91c3 = bVar1 & 0xdf;
  bVar1 = DAT_EXTMEM_91c0;
  DAT_EXTMEM_91c0 = bVar1 & 0xfe | 1;
  bVar1 = DAT_EXTMEM_91c0;
  DAT_EXTMEM_91c0 = bVar1 & 0xfe;
  common_55aa();
  bank0_e457(1,0x8f,4);
  do {
    bVar1 = DAT_EXTMEM_e318;
    if ((bVar1 & 0x10) != 0) break;
    bVar2 = DAT_EXTMEM_cc11;
  } while ((bVar2 >> 1 & 1) == 0);
  bank0_e824(bVar1 & 0x10);
  if (DAT_EXTMEM_0a29 == '\x04') {
    DAT_EXTMEM_0a2a = 4;
    DAT_EXTMEM_0b27 = 4;
  }
  return;
}



/* FUNCTION bank0_b506 | CPU 0xb506 | body 0x0b506 | file 0x0b50a
 */

void bank0_b506(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  
  bank0_e655();
  bank0_dc87(1,4);
  bank0_957d();
  if ((DAT_EXTMEM_0b08 < (byte)-(((DAT_EXTMEM_0b09 < 0x65) << 7) >> 7)) << 7 < '\0') {
    DAT_EXTMEM_e422 = DAT_EXTMEM_0b07;
    DAT_EXTMEM_e423 = DAT_EXTMEM_0b06;
    uVar2 = bank0_9643();
    DAT_EXTMEM_e423 = uVar2;
    puVar3 = &DAT_EXTMEM_e424;
    bank0_95dd();
    uVar2 = bank0_965d();
    *puVar3 = uVar2;
    DAT_EXTMEM_e425 = 0xc;
  }
  else {
    DAT_EXTMEM_e422 = 0x32;
    DAT_EXTMEM_e423 = 0x90;
    DAT_EXTMEM_e424 = 1;
    DAT_EXTMEM_e425 = 0xc;
    bVar1 = DAT_EXTMEM_e425;
    DAT_EXTMEM_e425 = bVar1 | 0x10;
    DAT_EXTMEM_e426 = DAT_EXTMEM_0b07;
    DAT_EXTMEM_e427 = DAT_EXTMEM_0b06;
    uVar2 = bank0_9643();
    DAT_EXTMEM_e427 = uVar2;
    puVar3 = &DAT_EXTMEM_e428;
    bank0_95dd();
    uVar2 = bank0_965d();
    *puVar3 = uVar2;
    bank0_dc87(2,4);
    DAT_EXTMEM_0af0 = DAT_EXTMEM_0af0 + '\x04';
  }
  bank0_962b();
  bank0_e14d();
  return;
}



/* FUNCTION bank0_b5b1 | CPU 0xb5b1 | body 0x0b5b1 | file 0x0b5b5
 */

void bank0_b5b1(void)

{
  byte bVar1;
  byte bVar2;
  
  if ((DAT_EXTMEM_0b57 == '\x05') || (DAT_EXTMEM_0b57 != '\x04')) {
    bank0_a6ce();
    return;
  }
  bVar2 = 4;
  if (DAT_EXTMEM_0b61 != '\0') {
    bVar2 = DAT_EXTMEM_9206;
    DAT_EXTMEM_9206 = bVar2 & 0xfc | 3;
    bVar2 = DAT_EXTMEM_9207;
    DAT_EXTMEM_9207 = bVar2 & 0xfc | 3;
    bVar2 = DAT_EXTMEM_9206;
    DAT_EXTMEM_9206 = bVar2 & 0xf3 | 4;
    bVar2 = DAT_EXTMEM_9207;
    DAT_EXTMEM_9207 = bVar2 & 0xf3 | 4;
    bVar2 = DAT_EXTMEM_92f8;
    if ((bVar2 >> 4 & 1) == 0) {
      bVar2 = DAT_EXTMEM_9206;
      DAT_EXTMEM_9206 = bVar2 & 0xf;
      bVar2 = DAT_EXTMEM_9207;
      DAT_EXTMEM_9207 = bVar2 & 0xf;
    }
    else {
      bVar2 = DAT_EXTMEM_9206;
      DAT_EXTMEM_9206 = bVar2 & 0xf | 0x10;
      bVar2 = DAT_EXTMEM_9207;
      DAT_EXTMEM_9207 = bVar2 & 0xf | 0x10;
    }
    bVar2 = DAT_EXTMEM_92f8;
    bVar2 = bVar2 & 0xc;
    if (bVar2 == 0) {
      DAT_EXTMEM_9208 = 0;
      DAT_EXTMEM_9209 = 5;
      DAT_EXTMEM_920a = 0;
      DAT_EXTMEM_920b = 5;
    }
    else {
      DAT_EXTMEM_9208 = 0;
      DAT_EXTMEM_9209 = 10;
      DAT_EXTMEM_920a = 0;
      DAT_EXTMEM_920b = 10;
    }
    bVar1 = DAT_EXTMEM_9202;
    DAT_EXTMEM_9202 = bVar1 & 0xfd;
    bVar1 = DAT_EXTMEM_9220;
    DAT_EXTMEM_9220 = bVar1 & 0xfb | 4;
  }
  DAT_EXTMEM_9092 = 8;
  DAT_EXTMEM_0b57 = 1;
  bank0_d784(bVar2);
  return;
}



/* FUNCTION bank0_b65b | CPU 0xb65b | body 0x0b65b | file 0x0b65f
 */

void bank0_b65b(void)

{
  byte bVar1;
  
  common_54e9(0x67,0x24,0xff);
  DAT_EXTMEM_0ae3 = 0;
  DAT_EXTMEM_0ae4 = 0;
  DAT_EXTMEM_0aef = 0;
  DAT_EXTMEM_0af0 = 0;
  DAT_EXTMEM_0af3 = 0;
  DAT_EXTMEM_0af1 = 0;
  DAT_EXTMEM_0aee = 0;
  DAT_EXTMEM_0aed = 0;
  DAT_EXTMEM_0b0f = 0;
  DAT_EXTMEM_0ae9 = 1;
  bVar1 = DAT_EXTMEM_e400;
  if ((bVar1 & 0x40) == 0) {
    DAT_EXTMEM_0b01 = 1;
  }
  else {
    DAT_EXTMEM_0b01 = 0x10;
  }
  if (DAT_EXTMEM_0b0a == '\0') {
    DAT_EXTMEM_0af6 = 2;
  }
  DAT_EXTMEM_0b0a = 0;
  DAT_EXTMEM_0b0b = 0;
  DAT_EXTMEM_0ae5 = 0;
  DAT_EXTMEM_0ae6 = 0;
  DAT_EXTMEM_0af8 = 0;
  DAT_EXTMEM_0af7 = 0;
  DAT_EXTMEM_0af9 = 0;
  DAT_EXTMEM_0afa = 0;
  DAT_EXTMEM_0afb = 0;
  DAT_EXTMEM_0ae7 = 0;
  DAT_EXTMEM_0af4 = 0;
  DAT_EXTMEM_0aea = 0;
  DAT_EXTMEM_0ae8 = 0;
  bank0_e2bd(bVar1 & 0x40);
  bank0_e8a3();
  DAT_EXTMEM_0b0c = 5;
  DAT_EXTMEM_0b0d = 0;
  DAT_EXTMEM_0b0e = 0;
  DAT_EXTMEM_0b08 = 0;
  DAT_EXTMEM_0b09 = 100;
  DAT_EXTMEM_0b06 = 0;
  DAT_EXTMEM_0b07 = 0;
  return;
}



/* FUNCTION bank0_b705 | CPU 0xb705 | body 0x0b705 | file 0x0b709
 */

void bank0_b705(void)

{
  char cVar1;
  byte bVar2;
  
  bank0_c17f();
  bank0_cc6d();
  if (-1 < DAT_EXTMEM_0a29) {
    bVar2 = bank0_a316();
    common_0c29(bVar2 & 0x3f | 0x80);
    bank0_a2c0(6);
    bank0_cd7e(2,&UNK_CODE_0b85);
  }
  bank0_a366();
  bank0_a2f2();
  bank0_a2c1(0x20);
  bank0_cd7e(0x40,&UNK_CODE_0b88);
  bank0_a2e1();
  bank0_a2ea();
  bank0_a2c1(0x41);
  common_0c29(1,0x3c);
  bank0_a2da(0x40);
  bank0_a2ea();
  bank0_a2c1(0x44);
  common_0c29(0x8a,0x3c);
  bank0_a2db(3,0x3e);
  bank0_a2ea();
  bank0_a2c1(0x4c);
  cVar1 = '<';
  common_0c29(0,0x3c);
  cVar1 = cVar1 + '\x01';
  common_0c29(3,cVar1);
  common_0c29(0,cVar1 + '\x01');
  bVar2 = bank0_a2da();
  bank0_a2ee(bVar2 & 0xf0 | 4);
  bVar2 = bank0_a32a(0x97);
  common_0c29(bVar2 & 0xe0 | 1);
  bank0_e713(4,0x3e);
  bVar2 = bank0_a31f(6);
  bank0_a3b6(bVar2 & 0xdf);
  common_0c29();
  return;
}



/* FUNCTION bank0_b7ac | CPU 0xb7ac | body 0x0b7ac | file 0x0b7b0
 */

void bank0_b7ac(void)

{
  common_0e08(&UNK_CODE_0add,0,0,0,0);
  DAT_EXTMEM_0ae1 = 0;
  DAT_EXTMEM_0ae2 = 0;
  return;
}



/* FUNCTION bank0_b7b1 | CPU 0xb7b1 | body 0x0b7b1 | file 0x0b7b5
 */

void bank0_b7b1(void)

{
  common_0e08(&UNK_CODE_0add);
  DAT_EXTMEM_0ae1 = 0;
  DAT_EXTMEM_0ae2 = 0;
  return;
}



/* FUNCTION bank0_b7bf | CPU 0xb7bf | body 0x0b7bf | file 0x0b7c3
 */

void bank0_b7bf(void)

{
  common_0e08(&UNK_CODE_0add,0,0,0,0);
  DAT_EXTMEM_0ae1 = 0;
  return;
}



/* FUNCTION bank0_b7c4 | CPU 0xb7c4 | body 0x0b7c4 | file 0x0b7c8
 */

void bank0_b7c4(void)

{
  common_0e08(&UNK_CODE_0add);
  DAT_EXTMEM_0ae1 = 0;
  return;
}



/* FUNCTION bank0_b7d1 | CPU 0xb7d1 | body 0x0b7d1 | file 0x0b7d5
 */

byte bank0_b7d1(undefined1 param_1)

{
  byte bVar1;
  
  SPI_OPCODE = param_1;
  bVar1 = DAT_EXTMEM_c8ac;
  return bVar1 & 0xfc;
}



/* FUNCTION bank0_b7d4 | CPU 0xb7d4 | body 0x0b7d4 | file 0x0b7d8
 */

byte bank0_b7d4(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_c8ac;
  return bVar1 & 0xfc;
}



/* FUNCTION bank0_b7dc | CPU 0xb7dc | body 0x0b7dc | file 0x0b7e0
 */

void bank0_b7dc(undefined1 param_1,short param_2)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  DAT_EXTMEM_0ada = DAT_EXTMEM_0b72;
  return;
}



/* FUNCTION bank0_b7dd | CPU 0xb7dd | body 0x0b7dd | file 0x0b7e1
 */

void bank0_b7dd(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_0ada = DAT_EXTMEM_0b72;
  return;
}



/* FUNCTION bank0_b7e7 | CPU 0xb7e7 | body 0x0b7e7 | file 0x0b7eb
 */

void bank0_b7e7(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c8ad;
  DAT_EXTMEM_c8ad = bVar1 & 0xef | 0x10;
  return;
}



/* FUNCTION bank0_b7f1 | CPU 0xb7f1 | body 0x0b7f1 | file 0x0b7f5
 */

void bank0_b7f1(undefined1 param_1)

{
  common_0dc7();
  common_0d76(8);
  SPI_ADDRESS_MID = param_1;
  return;
}



/* FUNCTION bank0_b7ff | CPU 0xb7ff | body 0x0b7ff | file 0x0b803
 */

void bank0_b7ff(undefined1 param_1)

{
  common_0dc7();
  common_0d76(0x10);
  SPI_ADDRESS_HIGH = param_1;
  return;
}



/* FUNCTION bank0_b80d | CPU 0xb80d | body 0x0b80d | file 0x0b811
 */

undefined1 bank0_b80d(char param_1,char *param_2)

{
  *param_2 = param_1 + '\x01';
  return 0;
}



/* FUNCTION bank0_b814 | CPU 0xb814 | body 0x0b814 | file 0x0b818
 */

void bank0_b814(undefined1 *param_1)

{
  DAT_EXTMEM_c8a3 = *param_1;
  DAT_EXTMEM_c8a4 = param_1[1];
  return;
}



/* FUNCTION bank0_b821 | CPU 0xb821 | body 0x0b821 | file 0x0b825
 */

void bank0_b821(void)

{
  DAT_EXTMEM_7000 = DAT_EXTMEM_7000 & 99;
  bank0_e343();
  return;
}



/* FUNCTION bank0_b82e | CPU 0xb82e | body 0x0b82e | file 0x0b832
 */

undefined1 bank0_b82e(void)

{
  return 0;
}



/* FUNCTION bank0_b83a | CPU 0xb83a | body 0x0b83a | file 0x0b83e
 */

void bank0_b83a(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c8ad;
  DAT_EXTMEM_c8ad = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_b845 | CPU 0xb845 | body 0x0b845 | file 0x0b849
 */

void bank0_b845(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c805;
  DAT_EXTMEM_c805 = bVar1 & 0xf9 | 2;
  return;
}



/* FUNCTION bank0_b84f | CPU 0xb84f | body 0x0b84f | file 0x0b853
 */

void bank0_b84f(undefined1 *param_1)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  
  bank0_a6d5();
  *param_1 = 2;
  DAT_EXTMEM_9e00 = 0;
  DAT_EXTMEM_9e01 = 0;
  cVar2 = bank0_a6b7();
  if (cVar2 == '\x01') {
    if (DAT_EXTMEM_0b18 != '\0') {
      return;
    }
    bVar3 = DAT_EXTMEM_0b11 * '\x02';
  }
  else if (cVar2 == '\x02') {
    if (DAT_EXTMEM_0b18 == '\0') {
      return;
    }
    if (DAT_EXTMEM_0b18 == '\x04') {
      bVar3 = DAT_EXTMEM_905f;
      bVar3 = bVar3 & 1;
    }
    else if (DAT_EXTMEM_0b18 == -0x7f) {
      bVar3 = DAT_EXTMEM_9006;
      bVar3 = bVar3 & 1;
    }
    else if (DAT_EXTMEM_0b18 == -0x7d) {
      bVar3 = DAT_EXTMEM_905d;
      bVar3 = bVar3 & 1;
    }
    else {
      if (DAT_EXTMEM_0b18 != '\x02') {
        return;
      }
      bVar3 = DAT_EXTMEM_9006;
      bVar3 = bVar3 >> 7;
    }
  }
  else {
    if (cVar2 != '\0') {
      return;
    }
    cVar2 = bank0_a62e();
    if (cVar2 != '\x02') {
      DAT_EXTMEM_9e00 = 1;
      return;
    }
    bVar3 = DAT_EXTMEM_92c8;
    bVar1 = DAT_EXTMEM_92c8;
    bVar3 = ((bVar1 & 2) >> 1) << 3 | (bVar3 & 1) * '\x04' | 1;
  }
  DAT_EXTMEM_9e00 = bVar3;
  return;
}



/* FUNCTION bank0_b8ef | CPU 0xb8ef | body 0x0b8ef | file 0x0b8f3
 */

void bank0_b8ef(byte param_1,byte param_2,byte param_3)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  
  PROGRAM_REMAINING_HIGH = param_2;
  PROGRAM_REMAINING_LOW = param_3;
  DAT_EXTMEM_0ada = param_1;
  uVar1 = bank0_9534();
  uVar2 = bank0_9639(uVar1);
  DAT_EXTMEM_0af9 = bank0_95c0(uVar2);
  bVar3 = bank0_9639(uVar1);
  bank0_9712(&UNK_CODE_0afa,bVar3 & 0x40);
  bank0_954a();
  bVar3 = bank0_9639();
  DAT_EXTMEM_0afb = bVar3 & 7;
  bank0_dc80();
  bVar3 = PROGRAM_REMAINING_HIGH ^ 0x87;
  if (bVar3 == 0) {
    bVar3 = PROGRAM_REMAINING_LOW ^ 0x80;
  }
  if ((((bVar3 == 0) && (DAT_EXTMEM_0ada == 1)) && (DAT_EXTMEM_0a29 < '\0')) &&
     (DAT_EXTMEM_0ae8 == '\0')) {
    bank0_e86b();
    bank0_dfd9(1,4);
    DAT_EXTMEM_0ae5 = 1;
    DAT_EXTMEM_0ae7 = 1;
    common_54e9(0x73,0x25,0xff);
  }
  else {
    bank0_dfd9(2,4);
  }
  bVar3 = DAT_EXTMEM_e423;
  DAT_EXTMEM_e423 = bVar3 | DAT_EXTMEM_0ada;
  bank0_9576(PROGRAM_REMAINING_HIGH,PROGRAM_REMAINING_LOW);
  return;
}



/* FUNCTION bank0_b98f | CPU 0xb98f | body 0x0b98f | file 0x0b993
 */

void bank0_b98f(undefined1 *param_1,undefined1 param_2)

{
  *param_1 = param_2;
  common_0c0b(0x35,0x12,2);
  return;
}



/* FUNCTION bank0_b991 | CPU 0xb991 | body 0x0b991 | file 0x0b995
 */

void bank0_b991(void)

{
  common_0c0b(0x35,0x12,2);
  return;
}



/* FUNCTION bank0_b993 | CPU 0xb993 | body 0x0b993 | file 0x0b997
 */

void bank0_b993(void)

{
  common_0c0b(0x35,0x12);
  return;
}



/* FUNCTION bank0_b99a | CPU 0xb99a | body 0x0b99a | file 0x0b99e
 */

void bank0_b99a(byte param_1,char param_2)

{
  byte bVar1;
  
  common_0c29(param_1 & 0x3f | 0x80);
  param_2 = param_2 + '\x01';
  common_0c29(6,param_2);
  bVar1 = common_0c0b(param_2 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank0_b9a3 | CPU 0xb9a3 | body 0x0b9a3 | file 0x0b9a7
 */

void bank0_b9a3(char param_1)

{
  byte bVar1;
  
  param_1 = param_1 + '\x01';
  common_0c29(param_1);
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank0_b9a4 | CPU 0xb9a4 | body 0x0b9a4 | file 0x0b9a8
 */

void bank0_b9a4(char param_1)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank0_b9b0 | CPU 0xb9b0 | body 0x0b9b0 | file 0x0b9b4
 */

byte bank0_b9b0(byte *param_1)

{
  byte bVar1;
  
  bVar1 = *param_1 >> 4;
  DAT_EXTMEM_0a8c = (bVar1 | *param_1 << 4) ^ bVar1;
  DAT_EXTMEM_0a8b = DAT_EXTMEM_0a8b << 4 | bVar1;
  return DAT_EXTMEM_0a8b;
}



/* FUNCTION bank0_b9c8 | CPU 0xb9c8 | body 0x0b9c8 | file 0x0b9cc
 */

void bank0_b9c8(void)

{
  common_0c0b(0x40,0x12,2);
  return;
}



/* FUNCTION bank0_b9ca | CPU 0xb9ca | body 0x0b9ca | file 0x0b9ce
 */

void bank0_b9ca(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_b9d1 | CPU 0xb9d1 | body 0x0b9d1 | file 0x0b9d5
 */

void bank0_b9d1(void)

{
  common_0c0b(0,0,2);
  return;
}



/* FUNCTION bank0_b9d3 | CPU 0xb9d3 | body 0x0b9d3 | file 0x0b9d7
 */

void bank0_b9d3(void)

{
  common_0c0b(0,0);
  return;
}



/* FUNCTION bank0_b9da | CPU 0xb9da | body 0x0b9da | file 0x0b9de
 */

void bank0_b9da(void)

{
  common_0c29();
  common_0c0b();
  return;
}



/* FUNCTION bank0_b9e0 | CPU 0xb9e0 | body 0x0b9e0 | file 0x0b9e4
 */

void bank0_b9e0(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank0_b9e7 | CPU 0xb9e7 | body 0x0b9e7 | file 0x0b9eb
 */

void bank0_b9e7(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x28);
  common_0c29(bVar1 & 0xf7);
  return;
}



/* FUNCTION bank0_b9e9 | CPU 0xb9e9 | body 0x0b9e9 | file 0x0b9ed
 */

void bank0_b9e9(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xf7);
  return;
}



/* FUNCTION bank0_b9f1 | CPU 0xb9f1 | body 0x0b9f1 | file 0x0b9f5
 */

void bank0_b9f1(void)

{
  common_0c0b(3,0x16,2);
  return;
}



/* FUNCTION bank0_b9f3 | CPU 0xb9f3 | body 0x0b9f3 | file 0x0b9f7
 */

void bank0_b9f3(void)

{
  common_0c0b(0x16,2);
  return;
}



/* FUNCTION bank0_b9fa | CPU 0xb9fa | body 0x0b9fa | file 0x0b9fe
 */

void bank0_b9fa(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ccf8;
  DAT_EXTMEM_ccf8 = bVar1 & 0xf8 | 5;
  return;
}



/* FUNCTION bank0_ba07 | CPU 0xba07 | body 0x0ba07 | file 0x0ba0b
 */

byte bank0_ba07(byte *param_1)

{
  return DAT_EXTMEM_0a8c | *param_1 >> 4;
}



/* FUNCTION bank0_ba13 | CPU 0xba13 | body 0x0ba13 | file 0x0ba17
 */

byte bank0_ba13(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(4,0x15,2);
  return bVar1 & 0xf3;
}



/* FUNCTION bank0_ba1f | CPU 0xba1f | body 0x0ba1f | file 0x0ba23
 */

byte bank0_ba1f(void)

{
  return DAT_EXTMEM_0a2a & 0x81;
}



/* FUNCTION bank0_ba26 | CPU 0xba26 | body 0x0ba26 | file 0x0ba2a
 */

void bank0_ba26(void)

{
  common_0c0b(7,0x14,2);
  return;
}



/* FUNCTION bank0_ba2f | CPU 0xba2f | body 0x0ba2f | file 0x0ba33
 */

char bank0_ba2f(void)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  byte bVar6;
  undefined1 *puVar7;
  
  if ((DAT_EXTMEM_0b23 < DAT_EXTMEM_0b1d - (((DAT_EXTMEM_0b24 < DAT_EXTMEM_0b1e + 1) << 7) >> 7)) <<
      7 < '\0') {
    DAT_EXTMEM_9003 = DAT_EXTMEM_0b23;
    DAT_EXTMEM_9004 = DAT_EXTMEM_0b24;
  }
  else {
    DAT_EXTMEM_9003 = DAT_EXTMEM_0b1d;
    DAT_EXTMEM_9004 = DAT_EXTMEM_0b1e;
  }
  DAT_EXTMEM_9092 = 4;
  do {
    bVar6 = DAT_EXTMEM_9092;
  } while ((bVar6 >> 2 & 1) == 1);
  uVar4 = DAT_EXTMEM_9003;
  uVar3 = DAT_EXTMEM_9004;
  common_0ca7(uVar4,common_0b1f,uVar3);
  cVar5 = DAT_EXTMEM_9003;
  bVar6 = DAT_EXTMEM_9004;
  bVar1 = DAT_EXTMEM_0b24 < bVar6;
  DAT_EXTMEM_0b24 = DAT_EXTMEM_0b24 - bVar6;
  DAT_EXTMEM_0b23 = DAT_EXTMEM_0b23 - (cVar5 - ((bVar1 << 7) >> 7));
  cVar5 = DAT_EXTMEM_0b23;
  if (DAT_EXTMEM_0b23 == '\0') {
    cVar5 = DAT_EXTMEM_0b24;
  }
  if (cVar5 == '\0') {
    DAT_EXTMEM_0b57 = 4;
    return '\x04';
  }
  bVar6 = 0;
  cVar5 = '\0';
  while (bVar2 = cVar5 - (((DAT_EXTMEM_0b1e < bVar6 + 1) << 7) >> 7), bVar2 <= DAT_EXTMEM_0b1d) {
    puVar7 = (undefined1 *)
             CONCAT11(DAT_EXTMEM_0b1f + (cVar5 - ((CARRY1(DAT_EXTMEM_0b20,bVar6) << 7) >> 7)) +
                      -0x62,DAT_EXTMEM_0b20 + bVar6);
    uVar4 = *puVar7;
    bank0_a60f();
    *puVar7 = uVar4;
    bVar6 = bVar6 + 1;
    if (bVar6 == 0) {
      cVar5 = cVar5 + '\x01';
    }
  }
  return DAT_EXTMEM_0b1d - bVar2;
}



/* FUNCTION bank0_bac9 | CPU 0xbac9 | body 0x0bac9 | file 0x0bacd
 */

byte bank0_bac9(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  
  bank0_dec0();
  bVar1 = DAT_EXTMEM_0b17;
  if (DAT_EXTMEM_0b17 == 0) {
    bVar1 = DAT_EXTMEM_0b16 + 0x80;
    if ((DAT_EXTMEM_0b16 < 0x80) << 7 < '\0') {
      bVar1 = DAT_EXTMEM_9090;
      DAT_EXTMEM_9090 = bVar1 & 0x80 | DAT_EXTMEM_0b16;
      DAT_EXTMEM_91d0 = 2;
      cVar2 = bank0_a62e();
      if ((cVar2 == '\x02') && (bVar1 = DAT_EXTMEM_92f8, (bVar1 & 0x20) != 0)) {
        DAT_EXTMEM_0b61 = 1;
      }
      puVar4 = &DAT_EXTMEM_0b16;
      if (DAT_EXTMEM_0b16 == 0) {
        uVar3 = bank0_a6ec();
        *puVar4 = uVar3;
        puVar4 = &DAT_EXTMEM_92c8;
        bVar1 = DAT_EXTMEM_92c8;
        DAT_EXTMEM_92c8 = bVar1 & 0xfe;
        bVar1 = DAT_EXTMEM_92c8;
        DAT_EXTMEM_92c8 = bVar1 & 0xfd;
        uVar3 = bank0_a641();
        *puVar4 = uVar3;
      }
      bVar1 = DAT_EXTMEM_0a2a ^ 4;
      if ((DAT_EXTMEM_0a2a ^ 4) == 0) {
        bVar1 = DAT_EXTMEM_92f8;
        if ((bVar1 >> 4 & 1) != 1) {
          bVar1 = DAT_EXTMEM_c6db;
          if ((bVar1 & 1) == 1) {
            bVar1 = DAT_EXTMEM_e716;
            DAT_EXTMEM_e716 = bVar1 & 0xfc | 2;
          }
          else {
            bVar1 = DAT_EXTMEM_e716;
            DAT_EXTMEM_e716 = bVar1 & 0xfc | 1;
          }
        }
        DAT_EXTMEM_0b62 = 1;
        bVar1 = DAT_EXTMEM_0b36;
        if ((DAT_EXTMEM_0b36 >> 1 & 1) != 0) {
          bVar1 = call_bank1_e0c1(4);
        }
      }
      return bVar1;
    }
  }
  return bVar1;
}



/* FUNCTION bank0_bb5b | CPU 0xbb5b | body 0x0bb5b | file 0x0bb5f
 */

void bank0_bb5b(void)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  
  bVar1 = DAT_EXTMEM_e795;
  if ((bVar1 >> 5 & 1) != 1) {
    return;
  }
  bank0_ae16();
  bank0_b65b();
  bank0_dced(0);
  bank0_e617();
  if (DAT_EXTMEM_7000 == ':') {
    DAT_EXTMEM_0ae8 = 1;
    DAT_EXTMEM_0ae4 = 1;
    bank0_e3fe();
    common_54e9(0x7e,0x24,0xff);
    bank0_e473(0xff);
    return;
  }
  if (DAT_EXTMEM_7000 == ';') {
    DAT_EXTMEM_0ae8 = 2;
    common_54e9(0x8e,0x24,0xff);
  }
  else {
    if (DAT_EXTMEM_7000 != '<') {
      bank0_e747(0x18,0x9c);
      bank0_e2df();
      return;
    }
    common_54e9(0xa8,0x24,0xff);
    DAT_EXTMEM_0ae8 = 3;
  }
  pcVar3 = &DAT_EXTMEM_cc98;
  bVar1 = DAT_EXTMEM_cc98;
  DAT_EXTMEM_cc98 = bVar1 & 0xf8 | 6;
  cVar2 = bank0_9584();
  *pcVar3 = cVar2 + -1;
  bank0_e473(0xff);
  DAT_EXTMEM_0b27 = 1;
  bank0_cb53();
  return;
}



/* FUNCTION bank0_bbec | CPU 0xbbec | body 0x0bbec | file 0x0bbf0
 */

void bank0_bbec(void)

{
  undefined1 uVar1;
  byte bVar2;
  
  bVar2 = 0;
  do {
    uVar1 = 0;
    common_0c29(0,bVar2 + 99,'\v' - (((0x9c < bVar2) << 7) >> 7),1);
    bVar2 = bVar2 + 1;
  } while (bVar2 != 9);
  if (DAT_EXTMEM_0a27 == '\0') {
    DAT_EXTMEM_0b63 = 0xc;
  }
  else if (DAT_EXTMEM_0a27 == '\x01') {
    DAT_EXTMEM_0b63 = 0x1c;
  }
  else {
    DAT_EXTMEM_0b63 = 0;
  }
  DAT_EXTMEM_0b6b = 0x17;
  DAT_EXTMEM_0b6a = 0x4c;
  DAT_EXTMEM_0a8b = DAT_EXTMEM_0a71;
  DAT_EXTMEM_0b69 = bank0_b9b0(&UNK_CODE_0a70);
  DAT_EXTMEM_0b68 = bank0_ba07(&UNK_CODE_0a6f);
  DAT_EXTMEM_0a8b = uVar1;
  DAT_EXTMEM_0b67 = bank0_b9b0(&UNK_CODE_0a6e);
  DAT_EXTMEM_0b66 = bank0_ba07(&UNK_CODE_0a6d);
  DAT_EXTMEM_0a8b = uVar1;
  DAT_EXTMEM_0b65 = bank0_b9b0(&UNK_CODE_0a6c);
  DAT_EXTMEM_0b64 = DAT_EXTMEM_0a8c;
  return;
}



/* FUNCTION bank0_bc7c | CPU 0xbc7c | body 0x0bc7c | file 0x0bc80
 */

void bank0_bc7c(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc3a;
  DAT_EXTMEM_cc3a = bVar1 & 0xfd | 2;
  bVar1 = DAT_EXTMEM_cc38;
  DAT_EXTMEM_cc38 = bVar1 & 0xfd | 2;
  return;
}



/* FUNCTION bank0_bc88 | CPU 0xbc88 | body 0x0bc88 | file 0x0bc8c
 */

void bank0_bc88(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  return;
}



/* FUNCTION bank0_bc8f | CPU 0xbc8f | body 0x0bc8f | file 0x0bc93
 */

void bank0_bc8f(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e717;
  DAT_EXTMEM_e717 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_bc92 | CPU 0xbc92 | body 0x0bc92 | file 0x0bc96
 */

void bank0_bc92(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_bc99 | CPU 0xbc99 | body 0x0bc99 | file 0x0bc9d
 */

void bank0_bc99(void)

{
  DAT_EXTMEM_0b91 = 0;
  DAT_EXTMEM_cc23 = 4;
  DAT_EXTMEM_cc23 = 2;
  return;
}



/* FUNCTION bank0_bc9d | CPU 0xbc9d | body 0x0bc9d | file 0x0bca1
 */

void bank0_bc9d(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_cc23 = 4;
  DAT_EXTMEM_cc23 = 2;
  return;
}



/* FUNCTION bank0_bca1 | CPU 0xbca1 | body 0x0bca1 | file 0x0bca5
 */

void bank0_bca1(undefined1 *param_1)

{
  *param_1 = 4;
  *param_1 = 2;
  return;
}



/* FUNCTION bank0_bca8 | CPU 0xbca8 | body 0x0bca8 | file 0x0bcac
 */

void bank0_bca8(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc3a;
  DAT_EXTMEM_cc3a = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_cc38;
  DAT_EXTMEM_cc38 = bVar1 & 0xfd;
  return;
}



/* FUNCTION bank0_bcab | CPU 0xbcab | body 0x0bcab | file 0x0bcaf
 */

void bank0_bcab(byte *param_1)

{
  byte bVar1;
  
  *param_1 = *param_1 & 0xfd;
  bVar1 = DAT_EXTMEM_cc38;
  DAT_EXTMEM_cc38 = bVar1 & 0xfd;
  return;
}



/* FUNCTION bank0_set_xdata_bit5_bcb7 | CPU 0xbcb7 | body 0x0bcb7 | file 0x0bcbb
 */

void bank0_set_xdata_bit5_bcb7(byte *param_1)

{
  *param_1 = *param_1 & 0xdf | 0x20;
  return;
}



/* FUNCTION bank0_set_xdata_bit2_bcbe | CPU 0xbcbe | body 0x0bcbe | file 0x0bcc2
 */

void bank0_set_xdata_bit2_bcbe(byte *param_1)

{
  *param_1 = *param_1 & 0xfb | 4;
  return;
}



/* FUNCTION bank0_bcc5 | CPU 0xbcc5 | body 0x0bcc5 | file 0x0bcc9
 */

void bank0_bcc5(byte *param_1)

{
  *param_1 = *param_1 & 0xdf;
  *param_1 = *param_1 & 0xbf;
  return;
}



/* FUNCTION bank0_bcce | CPU 0xbcce | body 0x0bcce | file 0x0bcd2
 */

void bank0_bcce(byte *param_1)

{
  *param_1 = *param_1 & 0xbf | 0x40;
  return;
}



/* FUNCTION bank0_bcd5 | CPU 0xbcd5 | body 0x0bcd5 | file 0x0bcd9
 */

void bank0_bcd5(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc3e;
  DAT_EXTMEM_cc3e = bVar1 & 0xfd;
  return;
}



/* FUNCTION bank0_bcdd | CPU 0xbcdd | body 0x0bcdd | file 0x0bce1
 */

void bank0_bcdd(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc3b;
  DAT_EXTMEM_cc3b = bVar1 & 0xfd;
  return;
}



/* FUNCTION bank0_bce5 | CPU 0xbce5 | body 0x0bce5 | file 0x0bce9
 */

byte bank0_bce5(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e710;
  return bVar1 & 0xe0;
}



/* FUNCTION bank0_bcec | CPU 0xbcec | body 0x0bcec | file 0x0bcf0
 */

byte bank0_bcec(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e716;
  return bVar1 & 0xfc;
}



/* FUNCTION bank0_bcf3 | CPU 0xbcf3 | body 0x0bcf3 | file 0x0bcf7
 */

byte bank0_bcf3(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ca06;
  return bVar1 & 0x1f;
}



/* FUNCTION bank0_bcfa | CPU 0xbcfa | body 0x0bcfa | file 0x0bcfe
 */

void bank0_bcfa(byte *param_1)

{
  *param_1 = *param_1 & 0x7f | 0x80;
  return;
}



/* FUNCTION bank0_bd01 | CPU 0xbd01 | body 0x0bd01 | file 0x0bd05
 */

undefined1 bank0_bd01(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_EXTMEM_0acd;
  bank0_dc49(DAT_EXTMEM_0acd);
  return uVar1;
}



/* FUNCTION bank0_bd0b | CPU 0xbd0b | body 0x0bd0b | file 0x0bd0f
 */

void bank0_bd0b(byte *param_1,byte param_2,undefined1 param_3)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  cVar1 = BANK0_R7;
  if (BANK0_R7 == ';') {
    bank0_b7e7();
    *param_1 = *param_1 & 0xdf | 0x20;
  }
  else if (BANK0_R7 == -0x45) {
    bank0_b7e7();
    *param_1 = *param_1 & 0xdf | 0x20;
    *param_1 = *param_1 & 0xbf | 0x40;
    *param_1 = *param_1 & 0x7f | 0x80;
    DAT_EXTMEM_c89f = 0;
  }
  else if (BANK0_R7 == '\v') {
    bank0_b7e7();
  }
  bVar2 = DAT_EXTMEM_c8ad;
  DAT_EXTMEM_c8ad = bVar2 & 0xfe;
  DAT_EXTMEM_c8ae = 0;
  pbVar3 = &DAT_EXTMEM_c8af;
  DAT_EXTMEM_c8af = 0;
  bVar2 = bank0_b7d1(cVar1);
  *pbVar3 = bVar2 | param_2;
  common_0dc7(&UNK_CODE_0add);
  SPI_ADDRESS_LOW = param_3;
  bank0_b7f1(&UNK_CODE_0add);
  bank0_b7ff(&UNK_CODE_0add);
  bank0_b814(&UNK_CODE_0ae1);
  SPI_START_STATUS = 1;
  do {
    bVar2 = SPI_START_STATUS;
  } while ((bVar2 & 1) == 1);
  bVar2 = DAT_EXTMEM_c8ad;
  DAT_EXTMEM_c8ad = bVar2 & 0xef;
  bVar2 = DAT_EXTMEM_c8ad;
  DAT_EXTMEM_c8ad = bVar2 & 0xdf;
  bVar2 = DAT_EXTMEM_c8ad;
  DAT_EXTMEM_c8ad = bVar2 & 0xbf;
  bVar2 = DAT_EXTMEM_c8ad;
  DAT_EXTMEM_c8ad = bVar2 & 0x7f;
  return;
}



/* FUNCTION bank0_bd94 | CPU 0xbd94 | body 0x0bd94 | file 0x0bd98
 */

void bank0_bd94(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = DAT_EXTMEM_e302;
  bVar2 = bVar2 & 0x30;
  if (bVar2 == 0x30) {
    bank0_be04();
    common_5365();
    common_54e9(8,0x25,0xff);
    return;
  }
  bank0_be04();
  common_5365();
  common_54e9(0xf7,0x24,0xff);
  bank0_e655();
  bank0_b65b();
  bank0_9504();
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_9552();
  DAT_EXTMEM_e403 = 0;
  DAT_EXTMEM_e404 = 0x40;
  bVar1 = DAT_EXTMEM_e405;
  DAT_EXTMEM_e405 = bVar1 & 0xf8 | 5;
  bVar1 = DAT_EXTMEM_e402;
  DAT_EXTMEM_e402 = bVar1 & 0x1f | 0x20;
  do {
    bank0_df80();
  } while (bVar2 != 0);
  bank0_95d3();
  do {
    bVar2 = DAT_EXTMEM_e41c;
  } while ((bVar2 & 1) == 1);
  DAT_EXTMEM_0b0b = 1;
  return;
}



/* FUNCTION bank0_be04 | CPU 0xbe04 | body 0x0be04 | file 0x0be08
 */

byte bank0_be04(void)

{
  byte bVar1;
  
  common_54e9(0xec,0x24,0xff);
  bVar1 = DAT_EXTMEM_e302;
  return (bVar1 & 0x30) >> 4;
}



/* FUNCTION bank0_be18 | CPU 0xbe18 | body 0x0be18 | file 0x0be1c
 */

void bank0_be18(void)

{
  byte bVar1;
  
  DAT_EXTMEM_0b8e = 0;
  DAT_EXTMEM_0b8f = 0;
  DAT_EXTMEM_0b3b = 0;
  DAT_EXTMEM_0b61 = 0;
  DAT_EXTMEM_0b37 = 0;
  DAT_EXTMEM_0b10 = 0;
  DAT_EXTMEM_0b57 = 5;
  DAT_EXTMEM_0b80 = 0;
  DAT_EXTMEM_0b11 = 0;
  DAT_EXTMEM_0b59 = 0;
  DAT_EXTMEM_0b5c = 0;
  DAT_EXTMEM_0b5d = 0;
  DAT_EXTMEM_0b5f = 0;
  DAT_EXTMEM_0b7f = 0;
  DAT_EXTMEM_0b58 = 0;
  uEXTMEM0003 = 0;
  DAT_EXTMEM_0006 = 0;
  DAT_EXTMEM_0b5e = 0;
  DAT_EXTMEM_0b5b = 0;
  DAT_EXTMEM_0b8d = 0;
  DAT_EXTMEM_0b60 = 0;
  common_55aa();
  bank0_c99b(0xc6a8);
  bVar1 = DAT_EXTMEM_92c8;
  DAT_EXTMEM_92c8 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_92c8;
  DAT_EXTMEM_92c8 = bVar1 & 0xfd;
  DAT_EXTMEM_cd31 = 4;
  DAT_EXTMEM_cd31 = 2;
  bank0_d1c8();
  bank0_d50f();
  bank0_e0fd();
  bank0_c76f();
  common_49c3();
  return;
}



/* FUNCTION bank0_be9a | CPU 0xbe9a | body 0x0be9a | file 0x0be9e
 */

void bank0_be9a(void)

{
  byte bVar1;
  char cVar2;
  byte *pbVar3;
  
  cVar2 = BANK0_R7;
  bank0_c2db();
  bank0_cf86(1);
  bVar1 = DAT_EXTMEM_c428;
  DAT_EXTMEM_c428 = bVar1 & 0xfb;
  bank0_bf50(0xc473);
  bank0_bf8a();
  bVar1 = DAT_EXTMEM_c428;
  DAT_EXTMEM_c428 = bVar1 & 0xdf | 0x20;
  bank0_bf60(0xc473);
  bank0_bf29();
  bank0_bf19(0xc473);
  pbVar3 = &DAT_EXTMEM_c42a;
  bank0_bf4a();
  bank0_bf91();
  *pbVar3 = *pbVar3 & 0xfd;
  *pbVar3 = *pbVar3 & 0xfb;
  *pbVar3 = *pbVar3 & 0xf7;
  DAT_EXTMEM_c471 = 1;
  bVar1 = DAT_EXTMEM_c472;
  DAT_EXTMEM_c472 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xef | 0x10;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xef;
  if (cVar2 == '\0') {
    pbVar3 = &DAT_EXTMEM_900b;
    bank0_bf4a();
    *pbVar3 = *pbVar3 & 0xfd;
    *pbVar3 = *pbVar3 & 0xfb;
    bVar1 = DAT_EXTMEM_9000;
    DAT_EXTMEM_9000 = bVar1 & 0xfe;
    bVar1 = DAT_EXTMEM_924c;
    DAT_EXTMEM_924c = bVar1 & 0xfe;
  }
  return;
}



/* FUNCTION bank0_bf19 | CPU 0xbf19 | body 0x0bf19 | file 0x0bf1d
 */

void bank0_bf19(byte *param_1)

{
  byte bVar1;
  
  *param_1 = *param_1 & 0xef;
  bVar1 = DAT_EXTMEM_c472;
  DAT_EXTMEM_c472 = bVar1 & 0xfb;
  UNK_EXTMEM_c438 = 0xff;
  UNK_EXTMEM_c439 = 0xff;
  UNK_EXTMEM_c43a = 0xff;
  UNK_EXTMEM_c43b = 0xff;
  return;
}



/* FUNCTION bank0_bf26 | CPU 0xbf26 | body 0x0bf26 | file 0x0bf2a
 */

void bank0_bf26(undefined1 param_1)

{
  UNK_EXTMEM_c438 = param_1;
  UNK_EXTMEM_c439 = param_1;
  UNK_EXTMEM_c43a = param_1;
  UNK_EXTMEM_c43b = param_1;
  return;
}



/* FUNCTION bank0_bf29 | CPU 0xbf29 | body 0x0bf29 | file 0x0bf2d
 */

void bank0_bf29(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  param_2[1] = param_1;
  param_2[2] = param_1;
  param_2[3] = param_1;
  return;
}



/* FUNCTION bank0_bf2a | CPU 0xbf2a | body 0x0bf2a | file 0x0bf2e
 */

void bank0_bf2a(undefined1 param_1,short param_2)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  *(undefined1 *)(param_2 + 2) = param_1;
  *(undefined1 *)(param_2 + 3) = param_1;
  return;
}



/* FUNCTION bank0_bf31 | CPU 0xbf31 | body 0x0bf31 | file 0x0bf35
 */

undefined1 bank0_bf31(byte param_1,byte param_2)

{
  DAT_EXTMEM_0ab4 =
       *(undefined1 *)CONCAT11('p' - ((CARRY1(param_1,param_2) << 7) >> 7),param_1 + param_2);
  return DAT_EXTMEM_0ab4;
}



/* FUNCTION bank0_bf40 | CPU 0xbf40 | body 0x0bf40 | file 0x0bf44
 */

undefined1 bank0_bf40(byte param_1,byte *param_2)

{
  *param_2 = param_1 >> 2 & 1;
  return DAT_EXTMEM_707d;
}



/* FUNCTION bank0_bf4a | CPU 0xbf4a | body 0x0bf4a | file 0x0bf4e
 */

void bank0_bf4a(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  *param_1 = *param_1 & 0xfb | 4;
  return;
}



/* FUNCTION bank0_bf4f | CPU 0xbf4f | body 0x0bf4f | file 0x0bf53
 */

void bank0_bf4f(byte param_1,byte *param_2)

{
  *param_2 = param_1;
  *param_2 = *param_2 & 0xfb | 4;
  return;
}



/* FUNCTION bank0_bf50 | CPU 0xbf50 | body 0x0bf50 | file 0x0bf54
 */

void bank0_bf50(byte *param_1)

{
  *param_1 = *param_1 & 0xfb | 4;
  return;
}



/* FUNCTION bank0_bf57 | CPU 0xbf57 | body 0x0bf57 | file 0x0bf5b
 */

undefined1 bank0_bf57(byte param_1,byte *param_2)

{
  *param_2 = param_1 >> 1 & 1;
  return DAT_EXTMEM_707d;
}



/* FUNCTION bank0_bf60 | CPU 0xbf60 | body 0x0bf60 | file 0x0bf64
 */

undefined1 bank0_bf60(byte *param_1)

{
  byte bVar1;
  
  *param_1 = *param_1 & 0xf7;
  bVar1 = DAT_EXTMEM_c472;
  DAT_EXTMEM_c472 = bVar1 & 0xfd;
  return 0xff;
}



/* FUNCTION bank0_bf71 | CPU 0xbf71 | body 0x0bf71 | file 0x0bf75
 */

char bank0_bf71(undefined1 param_1,undefined1 param_2,char param_3,undefined1 param_4)

{
  *(undefined1 *)CONCAT11(param_1,param_2) = param_4;
  return param_3 + '\x01';
}



/* FUNCTION bank0_bf78 | CPU 0xbf78 | body 0x0bf78 | file 0x0bf7c
 */

undefined1 bank0_bf78(byte param_1,byte *param_2)

{
  *param_2 = param_1 >> 2 & 3;
  return DAT_EXTMEM_707b;
}



/* FUNCTION bank0_bf82 | CPU 0xbf82 | body 0x0bf82 | file 0x0bf86
 */

undefined1 bank0_bf82(byte param_1,byte *param_2)

{
  *param_2 = param_1 & 1;
  return DAT_EXTMEM_707d;
}



/* FUNCTION bank0_bf8a | CPU 0xbf8a | body 0x0bf8a | file 0x0bf8e
 */

void bank0_bf8a(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  return;
}



/* FUNCTION bank0_bf91 | CPU 0xbf91 | body 0x0bf91 | file 0x0bf95
 */

void bank0_bf91(byte *param_1)

{
  *param_1 = *param_1 & 0xf7 | 8;
  return;
}



/* FUNCTION bank0_bf98 | CPU 0xbf98 | body 0x0bf98 | file 0x0bf9c
 */

char bank0_bf98(byte param_1)

{
  byte bVar1;
  char cVar2;
  
  DAT_EXTMEM_0a8f = 1;
  bVar1 = DAT_EXTMEM_b434;
  DAT_EXTMEM_0a8e = bVar1 & 0xf;
  DAT_EXTMEM_0a8d = 0;
  DAT_EXTMEM_0a8c = param_1;
  do {
    if (DAT_EXTMEM_0a8c < 0xf) {
      if (DAT_EXTMEM_0a8e == DAT_EXTMEM_0a8c) {
        return '\0';
      }
      DAT_EXTMEM_0a8e = (DAT_EXTMEM_0a8c | DAT_EXTMEM_0a8f ^ 0xf) & DAT_EXTMEM_0a8e;
    }
    else {
      if (DAT_EXTMEM_0a8e == 0xf) {
        return '\0';
      }
      DAT_EXTMEM_0a8e = DAT_EXTMEM_0a8f | DAT_EXTMEM_0a8e;
    }
    bVar1 = DAT_EXTMEM_b434;
    DAT_EXTMEM_b434 = DAT_EXTMEM_0a8e | bVar1 & 0xf0;
    bank0_d6fd();
    bank0_e736(0,199,2);
    DAT_EXTMEM_0a8f = DAT_EXTMEM_0a8f * '\x02';
    bVar1 = DAT_EXTMEM_0a8d + 1;
    cVar2 = DAT_EXTMEM_0a8d - 3;
    DAT_EXTMEM_0a8d = bVar1;
  } while ((bVar1 < 4) << 7 < '\0');
  return cVar2;
}



