/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank1_b0fa | CPU 0xb0fa | body 0x13065 | file 0x13069
 */

void bank1_b0fa(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  
  common_54e9(0x31,0x22,0xff);
  bVar3 = DAT_EXTMEM_c6db;
  common_5365(bVar3 & 1);
  common_54e9(0x37,0x22,0xff);
  bank1_969a(1);
  bank1_96db();
  common_0c29();
  cVar2 = DAT_EXTMEM_0ae6;
  if ((DAT_EXTMEM_0ae6 == '\0') && (DAT_EXTMEM_0ae5 == '\0')) {
    bVar3 = bank1_9784();
    bVar3 = bVar3 & 0xfe | 1;
  }
  else {
    bVar3 = bank1_9784();
    bVar3 = bVar3 & 0xfe;
  }
  common_0c29(bVar3);
  bVar3 = DAT_EXTMEM_c6db;
  cVar1 = '\x02';
  if ((bVar3 & 1) == 1) {
    bank1_9972(2,1,2);
    bank1_96e3();
    bank1_9816();
    bank1_9972(cVar1 + -1);
    bVar3 = bank1_96e3();
    bVar3 = bVar3 & 0xfd | 2;
  }
  else {
    common_0c0b();
    bank1_96e3();
    common_0c29();
    common_0c0b(cVar1 + -1);
    bVar3 = bank1_96e3();
    bVar3 = bVar3 & 0xfd;
  }
  common_0c29(bVar3);
  if ((cVar2 == '\0') && (DAT_EXTMEM_0ae5 == '\0')) {
    bank1_96ce(1,1,2);
    common_0c29();
    bVar3 = DAT_EXTMEM_e7fc;
    DAT_EXTMEM_e7fc = bVar3 | 3;
  }
  else {
    bVar3 = bank1_96a1(1);
    bank1_96d3(bVar3 & 0xef | 0x10);
    bank1_9827();
    bVar3 = DAT_EXTMEM_e7fc;
    DAT_EXTMEM_e7fc = bVar3 & 0xfc;
  }
  bank1_96aa(0xd1);
  bank1_99fa();
  common_0c29(0xa0,0x49);
  DAT_EXTMEM_070d = 0;
  common_0d9c(0x94,2,0x71,0,0);
  common_0cbd(0x3e,0x80,0x98);
  bank1_9809();
  bVar3 = DAT_EXTMEM_ccd8;
  DAT_EXTMEM_ccd8 = bVar3 & 0xef;
  bVar3 = DAT_EXTMEM_c801;
  DAT_EXTMEM_c801 = bVar3 & 0xef | 0x10;
  bVar3 = DAT_EXTMEM_ccd8;
  DAT_EXTMEM_ccd8 = bVar3 & 0xf8 | 4;
  DAT_EXTMEM_ccda = 0;
  DAT_EXTMEM_ccdb = 200;
  bank1_98d1(0xcf);
  common_0c29(0xff,0x53);
  common_0c29(0x5d);
  bank1_98d1(0x27);
  cVar2 = '-';
  bank1_9972(0x2d);
  bank1_96e3();
  bank1_9816();
  bank1_995f(cVar2 + -1);
  bVar3 = DAT_EXTMEM_c809;
  DAT_EXTMEM_c809 = bVar3 & 0xf7 | 8;
  common_0c0b(0x67);
  bank1_96e3();
  common_0c29();
  DAT_EXTMEM_074c = 7;
  DAT_EXTMEM_074d = 7;
  cVar2 = DAT_EXTMEM_c8ff;
  if (cVar2 == '\x04') {
    DAT_INTMEM_4e = 0;
    do {
      *(undefined1 *)CONCAT11('\a' - (((0xa0 < DAT_INTMEM_4e) << 7) >> 7),DAT_INTMEM_4e + 0x5f) =
           (&DAT_CODE_2437)[DAT_INTMEM_4e];
      DAT_INTMEM_4e = DAT_INTMEM_4e + 1;
    } while (DAT_INTMEM_4e != 0x10);
  }
  return;
}



/* FUNCTION bank1_b270 | CPU 0xb270 | body 0x131db | file 0x131df
 */

void bank1_b270(byte param_1,char param_2)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  char *pcVar7;
  
  DAT_EXTMEM_0774 = DAT_EXTMEM_0773 & 0xde;
  bank1_9a47();
  DAT_INTMEM_50 = common_0c0b();
  bVar3 = common_0c0b(param_1 + 1,param_2 - (((0xfe < param_1) << 7) >> 7));
  DAT_INTMEM_51 = bVar3 & 0x7f;
  DAT_INTMEM_52 = bVar3 & 0x80;
  cVar1 = '\0';
  common_0c29(DAT_INTMEM_50,0,0x29,2);
  common_0c29(DAT_INTMEM_52,cVar1 + '\x01');
  bVar3 = (DAT_INTMEM_50 < 0x13) << 7;
  if (DAT_INTMEM_50 < 0x13) {
    bVar4 = common_0c0b(DAT_INTMEM_50 - 0x13);
    bVar5 = bank1_9796(bVar4);
    common_0c29(bVar5 | bVar4);
    DAT_INTMEM_53 = (&DAT_CODE_2424)[DAT_INTMEM_50];
  }
  if (DAT_INTMEM_52 == 0) {
    DAT_EXTMEM_0775 = DAT_INTMEM_51;
    if (DAT_EXTMEM_0711 == '\0') {
      uVar2 = 0xd;
    }
    else {
      uVar2 = 0xe;
    }
    bVar4 = common_0c0b(uVar2,0x28,2);
    bVar3 = bVar3 & 0xdd;
    cVar1 = bank1_99cf(bVar4 & 0x7f);
    if ((char)bVar3 < '\0') {
      cVar6 = bank1_9796();
      cVar1 = '\0';
      if ((cVar6 != '\0') && (cVar1 = DAT_INTMEM_4f - 1, (DAT_INTMEM_4f == 0) << 7 < '\0')) {
        if (cVar6 + 1U <= DAT_EXTMEM_0775) {
          DAT_EXTMEM_0775 = bank1_9796(DAT_EXTMEM_0775 - (cVar6 + 1U));
        }
        for (DAT_INTMEM_4f = 0; bVar3 = DAT_INTMEM_4f - DAT_EXTMEM_0775,
            DAT_INTMEM_4f < DAT_EXTMEM_0775; DAT_INTMEM_4f = DAT_INTMEM_4f + 1) {
          uVar2 = bank1_96c3();
          bank1_9a01(DAT_INTMEM_4f,uVar2);
          common_0c29(uVar2);
        }
        goto LAB_CODE_b3be;
      }
    }
    bank1_99a2(cVar1);
    bVar3 = 0;
    DAT_EXTMEM_0775 = 0;
  }
  else {
    DAT_EXTMEM_0775 = 1;
    common_0c29(0,2,2);
    if (DAT_EXTMEM_0711 == '\0') {
      cVar1 = '\r';
    }
    else {
      cVar1 = '\x0e';
    }
    bVar4 = common_0c0b();
    bVar3 = bVar3 & 0xdd;
    bVar4 = bank1_99cf(bVar4 & 0x7f);
    if ((char)bVar3 < '\0') {
      cVar6 = bank1_9796();
      bVar4 = 0;
      if ((cVar6 != '\0') && (bVar4 = DAT_INTMEM_51, DAT_INTMEM_51 == DAT_INTMEM_4f)) {
        pcVar7 = (char *)CONCAT11('\a' - (((0xd9 < DAT_INTMEM_50) << 7) >> 7),DAT_INTMEM_50 + 0x26);
        bVar4 = 0;
        if ((*pcVar7 != '\0') &&
           (bVar4 = DAT_INTMEM_51 - (cVar6 + 1U), (DAT_INTMEM_51 < cVar6 + 1U) << 7 < '\0')) {
          for (DAT_INTMEM_4f = 0; DAT_INTMEM_4f < DAT_INTMEM_51; DAT_INTMEM_4f = DAT_INTMEM_4f + 1)
          {
            bank1_9a47();
            cVar1 = common_0c0b();
            bank1_9918();
            *pcVar7 = cVar1;
          }
          bVar3 = DAT_INTMEM_50 ^ 8;
          if (bVar3 == 0) {
            bVar3 = bank1_d2b0();
          }
          goto LAB_CODE_b3be;
        }
      }
    }
    bank1_99a2(bVar4);
    bVar3 = common_0c29(1,cVar1 + '\x01');
  }
LAB_CODE_b3be:
  bVar3 = bank1_96b1(bVar3);
  common_0c29(DAT_EXTMEM_0775 + 8 | bVar3 & 0x80);
  common_0c29(DAT_EXTMEM_0774,0x15);
  bank1_d6a1(0);
  return;
}



/* FUNCTION bank1_b699 | CPU 0xb699 | body 0x13604 | file 0x13608
 */

undefined1 bank1_b699(void)

{
  common_0d89(8,0,0,0,DAT_EXTMEM_0815);
  return 0;
}



/* FUNCTION bank1_b6b2 | CPU 0xb6b2 | body 0x1361d | file 0x13621
 */

undefined1 bank1_b6b2(void)

{
  return 0;
}



/* FUNCTION bank1_b6b9 | CPU 0xb6b9 | body 0x13624 | file 0x13628
 */

void bank1_b6b9(char param_1,byte *param_2)

{
  *param_2 = *param_2 & 0xc3 | param_1 * '\x04';
  *param_2 = *param_2 & 0xfd | 2;
  common_0d76(0x11,DAT_INTMEM_5b,DAT_INTMEM_5c,DAT_INTMEM_5d,DAT_INTMEM_5e);
  return;
}



/* FUNCTION bank1_b6c9 | CPU 0xb6c9 | body 0x13634 | file 0x13638
 */

void bank1_b6c9(void)

{
  common_0d76(0x11,DAT_INTMEM_5b,DAT_INTMEM_5c,DAT_INTMEM_5d,DAT_INTMEM_5e);
  return;
}



/* FUNCTION bank1_b6cb | CPU 0xb6cb | body 0x13636 | file 0x1363a
 */

void bank1_b6cb(void)

{
  common_0d76(DAT_INTMEM_5b,DAT_INTMEM_5c,DAT_INTMEM_5d,DAT_INTMEM_5e);
  return;
}



/* FUNCTION bank1_b6d6 | CPU 0xb6d6 | body 0x13641 | file 0x13645
 */

void bank1_b6d6(void)

{
  common_0c29(1,0x40,0x28,2);
  DAT_EXTMEM_cc11 = 4;
  DAT_EXTMEM_cc11 = 2;
  return;
}



/* FUNCTION bank1_b6d8 | CPU 0xb6d8 | body 0x13643 | file 0x13647
 */

void bank1_b6d8(void)

{
  common_0c29(0x40,0x28,2);
  DAT_EXTMEM_cc11 = 4;
  DAT_EXTMEM_cc11 = 2;
  return;
}



/* FUNCTION bank1_b6de | CPU 0xb6de | body 0x13649 | file 0x1364d
 */

void bank1_b6de(void)

{
  common_0c29();
  DAT_EXTMEM_cc11 = 4;
  DAT_EXTMEM_cc11 = 2;
  return;
}



/* FUNCTION bank1_b6e1 | CPU 0xb6e1 | body 0x1364c | file 0x13650
 */

void bank1_b6e1(void)

{
  DAT_EXTMEM_cc11 = 4;
  DAT_EXTMEM_cc11 = 2;
  return;
}



/* FUNCTION bank1_b6e4 | CPU 0xb6e4 | body 0x1364f | file 0x13653
 */

void bank1_b6e4(undefined1 *param_1)

{
  *param_1 = 4;
  *param_1 = 2;
  return;
}



/* FUNCTION bank1_b6eb | CPU 0xb6eb | body 0x13656 | file 0x1365a
 */

undefined1 bank1_b6eb(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c2c3;
  DAT_EXTMEM_c2c3 = bVar1 & 0x7f | 0x80;
  bVar1 = DAT_EXTMEM_c343;
  DAT_EXTMEM_c343 = bVar1 & 0x7f | 0x80;
  return *(undefined1 *)CONCAT11('\a' - (((0x1f < DAT_INTMEM_56) << 7) >> 7),DAT_INTMEM_56 - 0x20);
}



/* FUNCTION bank1_b701 | CPU 0xb701 | body 0x1366c | file 0x13670
 */

undefined1 bank1_b701(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\a' - (in_PSW >> 7),param_1);
}



/* FUNCTION bank1_b70a | CPU 0xb70a | body 0x13675 | file 0x13679
 */

void bank1_b70a(void)

{
  return;
}



/* FUNCTION bank1_b713 | CPU 0xb713 | body 0x1367e | file 0x13682
 */

undefined1 bank1_b713(byte param_1,char param_2,byte param_3)

{
  return *(undefined1 *)
          CONCAT11(param_2 + ((((param_1 < DAT_INTMEM_54) << 7) >> 7) -
                             ((CARRY1(param_3,param_1 - DAT_INTMEM_54) << 7) >> 7)),
                   param_3 + (param_1 - DAT_INTMEM_54));
}



/* FUNCTION bank1_b716 | CPU 0xb716 | body 0x13681 | file 0x13685
 */

undefined1 bank1_b716(byte param_1,char param_2,byte param_3)

{
  char in_PSW;
  
  return *(undefined1 *)
          CONCAT11(param_2 + ((in_PSW >> 7) - ((CARRY1(param_3,param_1) << 7) >> 7)),
                   param_3 + param_1);
}



/* FUNCTION bank1_b726 | CPU 0xb726 | body 0x13691 | file 0x13695
 */

byte bank1_b726(byte param_1)

{
  common_0d76(6);
  return param_1 & 7;
}



/* FUNCTION bank1_b730 | CPU 0xb730 | body 0x1369b | file 0x1369f
 */

void bank1_b730(void)

{
  common_0e08(&UNK_CODE_0810);
  return;
}



/* FUNCTION bank1_b736 | CPU 0xb736 | body 0x136a1 | file 0x136a5
 */

void bank1_b736(byte param_1,undefined1 param_2)

{
  *(undefined1 *)CONCAT11('\b' - (((0xd5 < param_1) << 7) >> 7),param_1 + 0x2a) = param_2;
  return;
}



/* FUNCTION bank1_b738 | CPU 0xb738 | body 0x136a3 | file 0x136a7
 */

void bank1_b738(undefined1 param_1,undefined1 param_2)

{
  char in_PSW;
  
  *(undefined1 *)CONCAT11('\b' - (in_PSW >> 7),param_1) = param_2;
  return;
}



/* FUNCTION bank1_b743 | CPU 0xb743 | body 0x136ae | file 0x136b2
 */

void bank1_b743(byte *param_1)

{
  *param_1 = *param_1 & 0xfe;
  *param_1 = *param_1 & 0xfd;
  *param_1 = *param_1 & 0xc3 | 0x1c;
  *param_1 = *param_1 & 0xbf;
  return;
}



/* FUNCTION bank1_b756 | CPU 0xb756 | body 0x136c1 | file 0x136c5
 */

undefined1 bank1_b756(void)

{
  undefined1 uVar1;
  
  common_0cbd(DAT_INTMEM_59,DAT_INTMEM_5a,0x28,2);
  uVar1 = DAT_EXTMEM_c6db;
  return uVar1;
}



/* FUNCTION bank1_b767 | CPU 0xb767 | body 0x136d2 | file 0x136d6
 */

byte bank1_b767(byte *param_1)

{
  return *param_1 >> 7;
}



/* FUNCTION bank1_b76a | CPU 0xb76a | body 0x136d5 | file 0x136d9
 */

byte bank1_b76a(byte param_1)

{
  return param_1 >> 7;
}



/* FUNCTION bank1_b771 | CPU 0xb771 | body 0x136dc | file 0x136e0
 */

void bank1_b771(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c2c3;
  DAT_EXTMEM_c2c3 = bVar1 & 0x7f;
  bVar1 = DAT_EXTMEM_c343;
  DAT_EXTMEM_c343 = bVar1 & 0x7f;
  return;
}



/* FUNCTION bank1_b780 | CPU 0xb780 | body 0x136eb | file 0x136ef
 */

void bank1_b780(byte param_1,byte *param_2,byte param_3)

{
  *param_2 = *param_2 << 1 | CARRY1(param_1,param_1);
  param_2[1] = param_1 * '\x02' | param_3;
  return;
}



/* FUNCTION bank1_b78f | CPU 0xb78f | body 0x136fa | file 0x136fe
 */

byte bank1_b78f(byte param_1)

{
  common_0d76(9);
  return param_1 & 0xf;
}



/* FUNCTION bank1_b791 | CPU 0xb791 | body 0x136fc | file 0x13700
 */

byte bank1_b791(byte param_1)

{
  common_0d76();
  return param_1 & 0xf;
}



/* FUNCTION bank1_b799 | CPU 0xb799 | body 0x13704 | file 0x13708
 */

void bank1_b799(byte *param_1)

{
  *param_1 = *param_1 & 0xfd;
  *param_1 = *param_1 & 0xfe;
  return;
}



/* FUNCTION bank1_b7a2 | CPU 0xb7a2 | body 0x1370d | file 0x13711
 */

void bank1_b7a2(void)

{
  return;
}



/* FUNCTION bank1_b7ab | CPU 0xb7ab | body 0x13716 | file 0x1371a
 */

void bank1_b7ab(void)

{
  DAT_EXTMEM_076f = 0;
  DAT_EXTMEM_0770 = 0;
  return;
}



/* FUNCTION bank1_b7b7 | CPU 0xb7b7 | body 0x13722 | file 0x13726
 */

void bank1_b7b7(char param_1,byte *param_2)

{
  *param_2 = *param_2 & 0xc3 | param_1 * '\x04';
  return;
}



/* FUNCTION bank1_b7c2 | CPU 0xb7c2 | body 0x1372d | file 0x13731
 */

void bank1_b7c2(void)

{
  common_0de0("       0   ");
  common_0d65();
  return;
}



/* FUNCTION bank1_b7cc | CPU 0xb7cc | body 0x13737 | file 0x1373b
 */

void bank1_b7cc(byte *param_1)

{
  *param_1 = *param_1 & 0xbf | 0x40;
  return;
}



/* FUNCTION bank1_b7d3 | CPU 0xb7d3 | body 0x1373e | file 0x13742
 */

undefined1 bank1_b7d3(void)

{
  return 0;
}



/* FUNCTION bank1_b7da | CPU 0xb7da | body 0x13745 | file 0x13749
 */

void bank1_b7da(void)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 *puVar3;
  
  DAT_INTMEM_51 = 0;
  do {
    puVar3 = &DAT_EXTMEM_23c0;
    uVar1 = (&DAT_CODE_23c0)[DAT_INTMEM_51];
    bank1_991a();
    *puVar3 = uVar1;
    DAT_INTMEM_51 = DAT_INTMEM_51 + 1;
  } while (DAT_INTMEM_51 != 100);
  DAT_EXTMEM_0804 = DAT_EXTMEM_0a87;
  DAT_EXTMEM_0805 = DAT_EXTMEM_0a88;
  if (-1 < DAT_EXTMEM_0a29) {
    DAT_EXTMEM_081b = DAT_EXTMEM_081b & 0xfd;
  }
  DAT_INTMEM_51 = 0;
  do {
    puVar3 = &DAT_EXTMEM_2457;
    uVar1 = (&DAT_CODE_2457)[DAT_INTMEM_51];
    bank1_99f2();
    *puVar3 = uVar1;
    DAT_INTMEM_51 = DAT_INTMEM_51 + 1;
  } while (DAT_INTMEM_51 != 0x10);
  if ((DAT_EXTMEM_0a25 != '\0') &&
     (((bVar2 = DAT_EXTMEM_081a & 0xdf, DAT_EXTMEM_081a = bVar2 | 0x20, DAT_EXTMEM_0ae6 != '\0' &&
       ((DAT_EXTMEM_0af8 < 3) << 7 < '\0')) ||
      ((DAT_EXTMEM_0ae5 != '\0' && ((DAT_EXTMEM_0afb == '\x01' || (DAT_EXTMEM_0afb == '\x02'))))))))
  {
    DAT_EXTMEM_081a = bVar2;
  }
  if (DAT_EXTMEM_0a26 == '\0') {
    DAT_EXTMEM_081a = DAT_EXTMEM_081a & 0xed;
  }
  DAT_EXTMEM_0771 = 1;
  DAT_EXTMEM_0796 = 0;
  DAT_EXTMEM_0786 = 0;
  DAT_EXTMEM_0787 = 0;
  DAT_EXTMEM_0788 = 0;
  DAT_EXTMEM_070e = 0;
  DAT_EXTMEM_0779 = 0;
  DAT_EXTMEM_077e = 0xf;
  DAT_EXTMEM_077f = 0xf;
  DAT_EXTMEM_0797 = 1;
  DAT_EXTMEM_074b = 0;
  DAT_EXTMEM_074e = 0;
  bank1_9711(4);
  common_0c29(8,0x28);
  common_0c29(0x2a);
  bank1_995f(0xc9);
  bank1_9772(4);
  bank1_9968();
  common_0c29(0x40);
  common_0c29(0x80);
  common_0c29(8,0x66);
  common_0c29(0x40);
  bVar2 = common_0c0b(0x24);
  DAT_EXTMEM_070f = bVar2 & 1;
  bVar2 = common_0c0b(0x80);
  DAT_EXTMEM_0710 = bVar2 & 1;
  bank1_99b8();
  DAT_EXTMEM_073a = 0;
  bank1_9809();
  bank1_988e();
  bVar2 = common_0c0b(0xd4);
  common_0c29(bVar2 & 0xdf);
  bVar2 = common_0c0b(0x8f);
  common_0c29(bVar2 & 0xef | 0x10);
  return;
}



/* FUNCTION bank1_b911 | CPU 0xb911 | body 0x1387c | file 0x13880
 */

byte bank1_b911(void)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  
  bVar1 = common_0c0b(0,0,2);
  if ((bVar1 >> 1 & 1) == 0) {
    bVar1 = DAT_EXTMEM_92f8;
    if ((bVar1 & 0xc) == 0) {
      return 0;
    }
  }
  else {
    if (DAT_EXTMEM_0771 != '\x01') {
      bVar1 = DAT_EXTMEM_c2a7;
      if ((bVar1 >> 5 & 1) != 0) {
        return bVar1 >> 5;
      }
      DAT_INTMEM_4f = ' ';
      if (DAT_EXTMEM_0ae6 == '\0') {
        DAT_INTMEM_57 = 0x48;
        DAT_INTMEM_59 = 'L';
      }
      else {
        DAT_INTMEM_57 = 0x3e;
        DAT_INTMEM_59 = 'B';
      }
      goto LAB_CODE_b9aa;
    }
    bVar1 = DAT_EXTMEM_c297;
    if ((bVar1 >> 5 & 1) != 0) {
      return bVar1 >> 5;
    }
    DAT_INTMEM_4f = '(';
    if (DAT_EXTMEM_0ae6 == '\0') {
      DAT_INTMEM_57 = 0x47;
      DAT_INTMEM_59 = 'M';
      goto LAB_CODE_b9aa;
    }
  }
  DAT_INTMEM_4f = '(';
  DAT_INTMEM_57 = 0x3d;
  DAT_INTMEM_59 = 'C';
LAB_CODE_b9aa:
  DAT_INTMEM_58 = '\x01';
  DAT_INTMEM_56 = '\x01';
  DAT_INTMEM_4e = 1;
  DAT_INTMEM_4d = 0;
  do {
    bVar1 = DAT_EXTMEM_c2d2;
    DAT_INTMEM_50 = bVar1 & 0x3f;
    DAT_INTMEM_52 = DAT_EXTMEM_c2d9;
    DAT_INTMEM_53 = DAT_EXTMEM_c2da;
    bVar1 = DAT_EXTMEM_c352;
    DAT_INTMEM_51 = bVar1 & 0x3f;
    DAT_INTMEM_54 = DAT_EXTMEM_c359;
    DAT_INTMEM_55 = DAT_EXTMEM_c35a;
    cVar2 = bank1_c3de(0xc2d0);
    cVar3 = '\0';
    if (cVar2 != '\0') {
      cVar2 = bank1_c3de(50000);
      cVar3 = '\0';
      if ((((((cVar2 != '\0') &&
             (cVar3 = DAT_INTMEM_50 - DAT_INTMEM_4e, DAT_INTMEM_4e <= DAT_INTMEM_50)) &&
            (cVar3 = DAT_INTMEM_50 - (DAT_INTMEM_4f + 1U), DAT_INTMEM_50 < DAT_INTMEM_4f + 1U)) &&
           ((cVar3 = DAT_INTMEM_51 - DAT_INTMEM_4e, DAT_INTMEM_4e <= DAT_INTMEM_51 &&
            (cVar3 = DAT_INTMEM_51 - (DAT_INTMEM_4f + 1U), DAT_INTMEM_51 < DAT_INTMEM_4f + 1U)))) &&
          ((bVar1 = DAT_INTMEM_56 - (((DAT_INTMEM_53 < DAT_INTMEM_57) << 7) >> 7),
           cVar3 = DAT_INTMEM_52 - bVar1, bVar1 <= DAT_INTMEM_52 &&
           ((bVar1 = DAT_INTMEM_58 - (((DAT_INTMEM_53 < DAT_INTMEM_59 + 1U) << 7) >> 7),
            cVar3 = DAT_INTMEM_52 - bVar1, DAT_INTMEM_52 < bVar1 &&
            (bVar1 = DAT_INTMEM_56 - (((DAT_INTMEM_55 < DAT_INTMEM_57) << 7) >> 7),
            cVar3 = DAT_INTMEM_54 - bVar1, bVar1 <= DAT_INTMEM_54)))))) &&
         (bVar1 = DAT_INTMEM_58 - (((DAT_INTMEM_55 < DAT_INTMEM_59 + 1U) << 7) >> 7),
         cVar3 = DAT_INTMEM_54 - bVar1, (DAT_INTMEM_54 < bVar1) << 7 < '\0')) {
        bVar1 = common_54e9(cVar3,0x82,0x55,0xff);
        return bVar1;
      }
    }
    bank1_e9e4(cVar3);
    bVar1 = DAT_INTMEM_4d;
    DAT_INTMEM_4d = DAT_INTMEM_4d + 1;
    if (9 < DAT_INTMEM_4d) {
      return bVar1 - 9;
    }
  } while( true );
}



/* FUNCTION bank1_bb6d | CPU 0xbb6d | body 0x13ad8 | file 0x13adc
 */

void bank1_bb6d(void)

{
  char cVar1;
  byte bVar2;
  
  common_54e9(0x39,0x22,0xff);
  bank1_e0c1(0);
  bank1_9784();
  bank1_96db();
  bank1_96e3();
  common_0c29();
  cVar1 = bank1_97a3();
  common_0c29(cVar1 + '\x01');
  cVar1 = common_0c29(0x26);
  common_0c29(cVar1 + -1,0x66);
  common_0c0b(0x2d);
  bank1_96e3();
  bank1_9816();
  bank1_98d9(0x29);
  bank1_98d9(0x2b);
  bank1_96ce(200);
  common_0c29();
  bank1_98e1(0x27);
  common_0c0b(0x67);
  bank1_96e3();
  common_0c29();
  common_0c29(8,0x81);
  cVar1 = -0x7d;
  common_0c29(0x83);
  bank1_98d9(cVar1 + -1);
  bank1_98d9(0x84);
  bank1_995f(0x9e);
  bank1_996a(4,0x66);
  common_0c0b(0x9f);
  bank1_96e3();
  common_0c29();
  common_0c0b(0x67);
  bank1_96e3();
  common_0c29();
  cVar1 = -0x62;
  bank1_9968(0x9e);
  common_0c0b(cVar1 + '\x01');
  bank1_96e3();
  common_0c29();
  DAT_EXTMEM_070d = 0;
  bank1_b7da();
  bVar2 = bank1_96a1(0x28);
  bank1_96e3(bVar2 & 0xbf | 0x40);
  bank1_9827();
  bank1_98e1(0xc4);
  common_0c0b(0x27);
  bank1_96e3();
  common_0c29();
  bVar2 = DAT_EXTMEM_c233;
  DAT_EXTMEM_c233 = bVar2 & 0xf7;
  bVar2 = DAT_EXTMEM_c2c4;
  DAT_EXTMEM_c2c4 = bVar2 & 0xbf | 0x40;
  bVar2 = DAT_EXTMEM_c2dc;
  DAT_EXTMEM_c2dc = bVar2 & 0xc0;
  bVar2 = DAT_EXTMEM_c344;
  DAT_EXTMEM_c344 = bVar2 & 0xbf | 0x40;
  bVar2 = DAT_EXTMEM_c35c;
  DAT_EXTMEM_c35c = bVar2 & 0xc0;
  bank1_e3d4();
  bank1_9852(0x3f,0xba);
  common_0c29(0xbd);
  if (DAT_EXTMEM_0a27 < 2) {
    call_bank0_c34b(DAT_EXTMEM_0a27 - 2);
  }
  return;
}



/* FUNCTION bank1_bc94 | CPU 0xbc94 | body 0x13bff | file 0x13c03
 */

void bank1_bc94(char param_1,byte param_2,byte param_3)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  
  bVar4 = bank1_a9e6();
  if (((bVar4 & 0x7f) == 0x50) || ((bVar4 & 0x7f) == 0x51)) {
    bVar4 = bank1_a9e6();
    cVar5 = bank1_ab59();
    DAT_INTMEM_3e = cVar5 == '\0';
    DAT_INTMEM_3f = 0;
    DAT_INTMEM_3d = !(bool)DAT_INTMEM_3e;
    DAT_INTMEM_3c = '\0';
    DAT_INTMEM_3b = (bVar4 & 1) * '\x03';
    cVar5 = '\0';
    bVar4 = DAT_EXTMEM_9000;
    if ((bVar4 & 1) != 0) {
      bank1_aa24();
      bank1_aa98();
      common_0dc7();
      common_0dfc(0x6b);
    }
    bank1_aabd();
    if (cVar5 < '\0') {
      bank1_ab27();
      cVar5 = bank1_aa5e(0);
      if (cVar5 == '\0') {
        return;
      }
      common_4326(0);
      bVar4 = 1;
      common_547d();
      while (common_0dbb(9), ((param_1 != '\0' || param_2 != 0) || param_3 != 0) || bVar4 != 0) {
        bVar4 = DAT_EXTMEM_c805;
        DAT_EXTMEM_c805 = bVar4 & 0xf9;
        cVar5 = DAT_INTMEM_3b - 3;
        if ((DAT_INTMEM_3b < 3) << 7 < '\0') {
          param_1 = DAT_INTMEM_3c;
          bVar4 = DAT_INTMEM_3d;
        }
        else {
          cVar5 = DAT_INTMEM_3c - (((0xfd < DAT_INTMEM_3d) << 7) >> 7);
          param_1 = cVar5;
          bVar4 = DAT_INTMEM_3d + 2;
        }
        common_0e08(cVar5,&UNK_CODE_0add,bVar4,DAT_INTMEM_3e,DAT_INTMEM_3f);
        DAT_EXTMEM_0ae1 = 4;
        DAT_EXTMEM_0ae2 = 0;
        bVar2 = 3;
        bVar3 = 3;
        call_bank0_bd0b();
        common_53b4();
        do {
          bVar4 = DAT_EXTMEM_9093;
        } while ((bVar4 >> 3 & 1) == 0);
        DAT_EXTMEM_9093 = 8;
        common_0dbb(9);
        cVar5 = DAT_EXTMEM_9007;
        uVar1 = DAT_EXTMEM_9008;
        common_0cee(0,0,BANK0_R6,uVar1);
        common_0dfc(9);
        bank1_ab50(&UNK_CODE_0b3f);
        bVar4 = DAT_INTMEM_3f + bVar3;
        bVar3 = cVar5 - ((CARRY1(DAT_INTMEM_3f,bVar3) << 7) >> 7);
        param_3 = DAT_INTMEM_3e + bVar3;
        bVar3 = DAT_INTMEM_3d - ((CARRY1(DAT_INTMEM_3e,bVar3) << 7) >> 7);
        param_2 = bVar2 + bVar3;
        DAT_INTMEM_3c = param_1 + (DAT_INTMEM_3c - ((CARRY1(bVar2,bVar3) << 7) >> 7));
        DAT_INTMEM_3d = param_2;
        DAT_INTMEM_3e = param_3;
        DAT_INTMEM_3f = bVar4;
      }
      bank1_aa6a();
      return;
    }
  }
  bank1_ab14();
  common_53da();
  return;
}



/* FUNCTION bank1_bdac | CPU 0xbdac | body 0x13d17 | file 0x13d1b
 */

undefined1 bank1_bdac(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  
  bank1_aa24();
  bVar3 = bank1_a9ef();
  DAT_INTMEM_3c = bVar3 & 0x3f;
  bank1_aa24();
  DAT_INTMEM_3d = bank1_a9ef();
  DAT_INTMEM_3e = bVar3 >> 6;
  cVar1 = '\"';
  common_449a();
  if (cVar1 != '\0') {
    return DAT_EXTMEM_0214;
  }
  if (DAT_INTMEM_3c == 0x3f) {
    DAT_INTMEM_3b = '\0';
    do {
      bank1_a9f6();
      DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
    } while (DAT_INTMEM_3b != 'D');
    uVar2 = 0;
    if (cEXTMEM0000 != '\0') {
      uVar2 = 4;
    }
    DAT_EXTMEM_8026 = uVar2;
    if ((DAT_INTMEM_3e == 1) || (DAT_INTMEM_3e == 2)) {
      DAT_EXTMEM_8026 = 4;
    }
    uVar2 = 0x44;
  }
  else if (DAT_INTMEM_3c == 5) {
    DAT_INTMEM_3b = '\0';
    do {
      bank1_a9f6();
      DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
    } while (DAT_INTMEM_3b != '$');
    DAT_EXTMEM_8000 = 0x23;
    uVar2 = 0x24;
  }
  else if (DAT_INTMEM_3c == 8) {
    DAT_INTMEM_3b = '\0';
    do {
      bank1_a9f6();
      DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
    } while (DAT_INTMEM_3b != '\x04');
    DAT_INTMEM_3b = '\x04';
    do {
      bank1_a9f9(&UNK_CODE_5d9f);
      DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
    } while (DAT_INTMEM_3b != '\x18');
    DAT_EXTMEM_8000 = 0x17;
    uVar2 = 0;
    if (cEXTMEM0000 != '\0') {
      uVar2 = 4;
    }
    DAT_EXTMEM_8006 = uVar2;
    if ((DAT_INTMEM_3e == 1) || (DAT_INTMEM_3e == 2)) {
      DAT_EXTMEM_8006 = 4;
    }
    uVar2 = 0x18;
  }
  else {
    if ((DAT_INTMEM_3c != 0x1c) || (DAT_INTMEM_3d != '\0')) {
      common_559a();
      uVar2 = bank1_aa0a();
      return uVar2;
    }
    DAT_INTMEM_3b = DAT_INTMEM_3d;
    do {
      bank1_a9f6();
      DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
    } while (DAT_INTMEM_3b != '\x04');
    DAT_INTMEM_3b = '\x04';
    do {
      bank1_a9fb(DAT_INTMEM_3b,&UNK_CODE_5db3);
      DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
    } while (DAT_INTMEM_3b != '\x10');
    DAT_EXTMEM_8000 = 0xf;
    uVar2 = 0x10;
  }
  bank1_aa3b(0,uVar2);
  uVar2 = common_4326(0);
  return uVar2;
}



/* FUNCTION bank1_bebe | CPU 0xbebe | body 0x13e29 | file 0x13e2d
 */

void bank1_bebe(char param_1,char param_2)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  
  bank1_c0d4();
  bank1_bfe1();
  bank1_bfee(0x44,param_2 + '\x01');
  call_bank0_e7bc();
  cVar1 = '@';
  DAT_EXTMEM_0acf = bank1_c0a3(0x40);
  if ((DAT_EXTMEM_0acf & 0x13) == 0x11) {
    bVar2 = DAT_EXTMEM_0acf >> 2 & 1;
    if (DAT_EXTMEM_0446 == '\0') {
      pcVar3 = &DAT_EXTMEM_0448;
      bank1_c0b8(DAT_EXTMEM_0448 * '\x02' | bVar2,DAT_EXTMEM_0448);
      if (*pcVar3 == '\b') {
        *pcVar3 = '\0';
        pcVar3[1] = '\x01';
      }
    }
    else if (DAT_EXTMEM_0446 == '\x01') {
      DAT_EXTMEM_0449 = DAT_EXTMEM_0449 << 1 | CARRY1(DAT_EXTMEM_044a,DAT_EXTMEM_044a);
      pcVar3 = (char *)&DAT_EXTMEM_044a;
      bank1_c0b8(DAT_EXTMEM_044a * '\x02' | bVar2);
      if (*pcVar3 == '\x10') {
        *pcVar3 = '\0';
        DAT_EXTMEM_0446 = '\x02';
        DAT_EXTMEM_0447 = 0;
      }
    }
    else {
      bVar2 = bank1_c001();
      bank1_bfdd(bVar2 & 0xf0 | 1);
      cVar1 = cVar1 + '\x01';
      bank1_bfee(0x44,cVar1);
      bank1_c03f();
      do {
        param_1 = param_1 + -1;
      } while (param_1 != '\0');
      bank1_c00a();
      call_bank0_e716();
      bank1_c0b9();
      DAT_EXTMEM_0447 = DAT_EXTMEM_0447 + 1;
      if (DAT_EXTMEM_0445 == '\b') {
        DAT_EXTMEM_0445 = '\0';
        common_0ca7(call_bank0_dd23,1);
      }
    }
  }
  if ((DAT_EXTMEM_0acf & 0x13) == 0x10) {
    if ((DAT_EXTMEM_0446 == '\x02') && (DAT_EXTMEM_0447 < 0x10)) {
      bVar2 = bank1_c001(DAT_EXTMEM_0447 - 0x10);
      bank1_bfdd(bVar2 & 0xf0 | 1);
      bank1_bfee(0x44,cVar1 + '\x01');
      bVar2 = bank1_c03f();
      while (param_1 = param_1 + -1, param_1 != '\0') {
        bVar2 = bVar2 >> 1;
      }
      bank1_c00a(bVar2);
      call_bank0_e716();
    }
  }
  else if ((DAT_EXTMEM_0acf >> 4 & 1) != 1) {
    DAT_EXTMEM_0448 = '\0';
    DAT_EXTMEM_0445 = '\0';
    DAT_EXTMEM_0449 = 0;
    DAT_EXTMEM_044a = 0;
    DAT_EXTMEM_0446 = '\0';
  }
  bVar2 = common_0c0b(7,0x12,2);
  common_0c29(bVar2 & 0xfd | 2);
  return;
}



/* FUNCTION bank1_bfd0 | CPU 0xbfd0 | body 0x13f3b | file 0x13f3f
 */

void bank1_bfd0(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = '4';
  bVar2 = common_0c0b(0x34,0x12,2);
  common_0c29(bVar2 & 0xf0 | 0xf);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0x3f | 0x80);
  return;
}



/* FUNCTION bank1_bfdd | CPU 0xbfdd | body 0x13f48 | file 0x13f4c
 */

void bank1_bfdd(char param_1)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0x3f | 0x80);
  return;
}



/* FUNCTION bank1_bfe1 | CPU 0xbfe1 | body 0x13f4c | file 0x13f50
 */

void bank1_bfe1(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0x3f | 0x80);
  return;
}



/* FUNCTION bank1_bfeb | CPU 0xbfeb | body 0x13f56 | file 0x13f5a
 */

void bank1_bfeb(char param_1)

{
  byte bVar1;
  
  param_1 = param_1 + '\x01';
  common_0c29(0x19,param_1);
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank1_bfed | CPU 0xbfed | body 0x13f58 | file 0x13f5c
 */

void bank1_bfed(char param_1)

{
  byte bVar1;
  
  param_1 = param_1 + '\x01';
  common_0c29(param_1);
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank1_bfee | CPU 0xbfee | body 0x13f59 | file 0x13f5d
 */

void bank1_bfee(char param_1)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank1_bffa | CPU 0xbffa | body 0x13f65 | file 0x13f69
 */

void bank1_bffa(char param_1,undefined1 param_2,undefined1 param_3)

{
  char in_PSW;
  
  *(undefined1 *)CONCAT11(param_1 + (DAT_INTMEM_24 - (in_PSW >> 7)),param_2) = param_3;
  return;
}



