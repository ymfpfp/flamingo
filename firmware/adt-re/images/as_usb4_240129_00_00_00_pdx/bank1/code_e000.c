/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank1_e004 | CPU 0xe004 | body 0x15f6f | file 0x15f73
 */

void bank1_e004(void)

{
  byte bVar1;
  byte bVar2;
  
  DAT_EXTMEM_0ad2 = 0;
  while( true ) {
    if (1 < DAT_EXTMEM_0ad2) break;
    bVar2 = DAT_EXTMEM_0ad2;
    bVar1 = bank1_c290(DAT_EXTMEM_0ad2 - 2,0x35);
    common_0c29(bVar1 & 0x3f | 0x40);
    bVar1 = common_0c0b();
    bank1_c214(bVar2 + 1 | bVar1 & 0xc0);
    call_bank0_e7bc();
    bVar2 = bank1_c2b8(0x40);
    *(byte *)CONCAT11('\n' - (((0x2c < DAT_EXTMEM_0ad2) << 7) >> 7),DAT_EXTMEM_0ad2 - 0x2d) =
         bVar2 >> 4;
    DAT_EXTMEM_0ad2 = DAT_EXTMEM_0ad2 + 1;
  }
  if ((DAT_EXTMEM_0ad3 == '\x03') && (DAT_EXTMEM_0ad4 == '\x03')) {
    bVar2 = bank1_c297(DAT_EXTMEM_0ad2);
    common_0c29(bVar2 & 0xef);
  }
  return;
}



/* FUNCTION bank1_e063 | CPU 0xe063 | body 0x15fce | file 0x15fd2
 */

void bank1_e063(void)

{
  byte bVar1;
  undefined1 *puVar2;
  
  bank1_aa24();
  bVar1 = bank1_a9ef();
  DAT_INTMEM_3b = bVar1 & 3;
  DAT_INTMEM_3c = (bVar1 & 4) >> 2;
  if (DAT_INTMEM_3b == 2) {
    puVar2 = &DAT_EXTMEM_0006;
  }
  else {
    if (DAT_INTMEM_3b == 3) {
      DAT_EXTMEM_0006 = 0;
      goto LAB_CODE_e0bd;
    }
    if (DAT_INTMEM_3b == 1) {
      common_4732(bVar1 & 4);
      goto LAB_CODE_e0bd;
    }
    if (DAT_INTMEM_3b != 0) goto LAB_CODE_e0bd;
    common_3651(DAT_EXTMEM_0b34);
    DAT_EXTMEM_0b5b = 0;
    DAT_EXTMEM_0b80 = 1;
    if ((DAT_EXTMEM_0b36 & 1) == 0) goto LAB_CODE_e0bd;
    puVar2 = &DAT_EXTMEM_0b5e;
  }
  *puVar2 = 1;
LAB_CODE_e0bd:
  bank1_aa0a();
  return;
}



/* FUNCTION bank1_e0c1 | CPU 0xe0c1 | body 0x1602c | file 0x16030
 */

void bank1_e0c1(byte param_1)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  
  if (param_1 == 4) {
    DAT_EXTMEM_c20e = 0x3e;
    DAT_EXTMEM_c20f = 8;
    DAT_EXTMEM_c210 = 8;
    DAT_EXTMEM_c211 = 0x2e;
    DAT_EXTMEM_c212 = 0x3e;
    DAT_EXTMEM_c214 = 0;
    DAT_EXTMEM_c215 = 0x20;
    DAT_EXTMEM_c216 = 0;
    DAT_EXTMEM_c217 = 0x3f;
    return;
  }
  puVar2 = &DAT_EXTMEM_c20e;
  if ((param_1 & 3) == 0) {
    uVar1 = bank1_c371();
    *puVar2 = uVar1;
    puVar2[1] = uVar1;
    puVar2 = &DAT_EXTMEM_c214;
    uVar1 = bank1_c372();
    *puVar2 = uVar1;
    return;
  }
  DAT_EXTMEM_c20e = 0;
  DAT_EXTMEM_c20f = 4;
  DAT_EXTMEM_c210 = 0;
  DAT_EXTMEM_c211 = 0x26;
  DAT_EXTMEM_c212 = 0x26;
  puVar2 = &DAT_EXTMEM_c214;
  bank1_c371();
  *puVar2 = 0x26;
  return;
}



/* FUNCTION bank1_e11a | CPU 0xe11a | body 0x16085 | file 0x16089
 */

void bank1_e11a(void)

{
  byte bVar1;
  char *pcVar2;
  
  call_bank0_b095();
  call_bank0_e082(0);
  bank1_b7da();
  bank1_ebae();
  if ((DAT_EXTMEM_0a2a >> 1 & 1) != 0) {
    if (DAT_EXTMEM_0b92 != '\0') {
      pcVar2 = &DAT_EXTMEM_0872;
      common_0e14(DAT_EXTMEM_0864,0x22);
      if (*pcVar2 == '\x04') {
        call_bank0_e125(2);
      }
    }
    common_3651(DAT_EXTMEM_0b34);
    call_bank0_e89d();
    DAT_EXTMEM_0b5b = 0;
    DAT_EXTMEM_0b80 = 1;
  }
  bVar1 = DAT_EXTMEM_ca60;
  DAT_EXTMEM_ca60 = bVar1 & 0xf7;
  call_bank0_8a75(2);
  return;
}



/* FUNCTION bank1_e16c | CPU 0xe16c | body 0x160d7 | file 0x160db
 */

undefined1 bank1_e16c(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  
  cVar1 = bank1_aa24();
  bVar2 = bank1_a9ef(cVar1 + '\x11');
  DAT_INTMEM_3c = bVar2 & 0x3f;
  cVar1 = '$';
  common_449a();
  if (cVar1 != '\0') {
    return DAT_EXTMEM_0214;
  }
  if ((DAT_INTMEM_3c != 0x3f) && (DAT_INTMEM_3c != 5)) {
    common_559a();
    uVar3 = bank1_aa0a();
    return uVar3;
  }
  DAT_INTMEM_3b = 0;
  do {
    bank1_aa00(DAT_INTMEM_3b,(&DAT_CODE_5dc3)[DAT_INTMEM_3b]);
    DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
  } while (DAT_INTMEM_3b != 0x28);
  bank1_aa3a(0x28);
  uVar3 = common_4326(0);
  return uVar3;
}



/* FUNCTION bank1_e1bc | CPU 0xe1bc | body 0x16127 | file 0x1612b
 */

undefined1 bank1_e1bc(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    bank1_aa6d(0x10,0);
  }
  cVar2 = ' ';
  common_449a();
  if (cVar2 != '\0') {
    return DAT_EXTMEM_0214;
  }
  bank1_ab3b(DAT_EXTMEM_05cf,&UNK_CODE_06a8);
  cVar2 = bank1_aa23(1);
  DAT_EXTMEM_06df = bank1_a9ef(cVar2 + '\x12');
  cVar2 = '\x06';
  common_267a();
  if (cVar2 == '\0') {
    bank1_aa3c(0x10,0);
    uVar3 = common_4326(1);
    return uVar3;
  }
  bank1_abaf();
  uVar3 = common_53da();
  return uVar3;
}



/* FUNCTION bank1_e20c | CPU 0xe20c | body 0x16177 | file 0x1617b
 */

void bank1_e20c(undefined1 param_1,char param_2,char param_3)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  
  PROGRAM_REMAINING_HIGH = param_3;
  PROGRAM_REMAINING_LOW = param_2;
  DAT_EXTMEM_0ada = param_1;
  bank1_d594();
  bank1_9998(&UNK_CODE_0ad9);
  cVar1 = bank1_993d(DAT_EXTMEM_0adb,&UNK_CODE_0ada);
  if (cVar1 == '\0') {
    bVar2 = bank1_96b1();
    bVar2 = bVar2 & 0x80 | 8;
  }
  else {
    bVar2 = bank1_99c6();
    bVar2 = param_2 + 8U | bVar2;
  }
  common_0c29(bVar2);
  pcVar3 = "";
  bank1_9746(PROGRAM_REMAINING_HIGH * '\x02' | 0x41,0x15);
  bank1_d6a1(0);
  cVar1 = bank1_9809();
  *pcVar3 = cVar1 + -1;
  DAT_EXTMEM_073a = cVar1 + -1;
  return;
}



/* FUNCTION bank1_e25c | CPU 0xe25c | body 0x161c7 | file 0x161cb
 */

void bank1_e25c(undefined1 param_1,undefined1 param_2)

{
  undefined1 uVar1;
  
  DAT_INTMEM_4d = DAT_EXTMEM_ea82;
  DAT_INTMEM_4e = bank1_d01d();
  DAT_INTMEM_51 = param_2;
  DAT_INTMEM_50 = param_1;
  DAT_INTMEM_4f = DAT_INTMEM_4e;
  if ((DAT_INTMEM_4d != 'P') && (DAT_INTMEM_4d != 'Q')) {
    return;
  }
  if (DAT_INTMEM_4d == 'Q') {
    uVar1 = DAT_EXTMEM_ea81;
    common_0c29(BANK0_R7,BANK0_R7,BANK0_R6,BANK0_R5,DAT_INTMEM_4e | 2,param_1,param_2);
  }
  else {
    uVar1 = DAT_EXTMEM_ea81;
    *(undefined1 *)CONCAT11(param_1,param_2) = uVar1;
  }
  return;
}



/* FUNCTION bank1_e2ab | CPU 0xe2ab | body 0x16216 | file 0x1621a
 */

void bank1_e2ab(void)

{
  byte bVar1;
  byte *pbVar2;
  
  if ((DAT_EXTMEM_0b36 & 1) != 0) {
    pbVar2 = &DAT_EXTMEM_e716;
    bank1_97bc();
    bVar1 = bank1_9922();
    *pbVar2 = bVar1 | 0x60;
  }
  bank1_e0c1(0);
  bank1_9759(2);
  bank1_97b5();
  bank1_bb6d();
  call_bank0_b095();
  call_bank0_e175();
  if ((DAT_EXTMEM_0b36 & 1) != 0) {
    bVar1 = DAT_EXTMEM_e716;
    DAT_EXTMEM_e716 = bVar1 & 0xfc;
    pbVar2 = &DAT_EXTMEM_ca81;
    bVar1 = DAT_EXTMEM_ca81;
    bVar1 = bank1_9928(bVar1 & 0xfe | 1);
    *pbVar2 = bVar1 | 0x80;
  }
  call_bank0_e736(0,0x65,4);
  return;
}



/* FUNCTION bank1_e2f9 | CPU 0xe2f9 | body 0x16264 | file 0x16268
 */

void bank1_e2f9(undefined1 param_1,char param_2,undefined1 param_3)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  
  PROGRAM_REMAINING_HIGH = param_3;
  PROGRAM_REMAINING_LOW = param_2;
  DAT_EXTMEM_0ada = param_1;
  bank1_d594();
  bank1_9998(&UNK_CODE_0ad9);
  cVar1 = bank1_993d(DAT_EXTMEM_0adb,&UNK_CODE_0ada);
  if (cVar1 == '\0') {
    bVar2 = bank1_96b1();
    bVar2 = bVar2 & 0x80 | 8;
  }
  else {
    bVar2 = bank1_99c6();
    bVar2 = param_2 + 8U | bVar2;
  }
  common_0c29(bVar2);
  pcVar3 = "";
  bank1_9713(PROGRAM_REMAINING_HIGH,0x15);
  bank1_d6a1(0);
  cVar1 = bank1_9809();
  *pcVar3 = cVar1 + -1;
  DAT_EXTMEM_073a = cVar1 + -1;
  return;
}



/* FUNCTION bank1_e345 | CPU 0xe345 | body 0x162b0 | file 0x162b4
 */

void bank1_e345(void)

{
  byte bVar1;
  char cVar2;
  
  DAT_INTMEM_4d = DAT_EXTMEM_ea81;
  cVar2 = DAT_INTMEM_4d + 0xb0;
  if ((DAT_INTMEM_4d < 0x50) && (cVar2 = DAT_INTMEM_4d + 0xae, 0x51 < DAT_INTMEM_4d)) {
    common_54e9(0x10,0x53,0xff);
    return;
  }
  call_bank0_e736(cVar2,3,0xe7,4);
  call_bank0_e7d5(0xf);
  bVar1 = DAT_EXTMEM_c656;
  DAT_EXTMEM_c656 = bVar1 & 0xdf;
  bVar1 = DAT_EXTMEM_c657;
  DAT_EXTMEM_c657 = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_ca06;
  DAT_EXTMEM_ca06 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_cc31;
  DAT_EXTMEM_cc31 = bVar1 & 0xfe | 1;
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* FUNCTION bank1_e38e | CPU 0xe38e | body 0x162f9 | file 0x162fd
 */

void bank1_e38e(void)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = bank1_d381();
  if (cVar2 != '\0') {
    if ((DAT_EXTMEM_0b31 == '\x03') ||
       (((DAT_EXTMEM_0771 != '\x02' || (DAT_EXTMEM_0772 != '\0')) && (DAT_EXTMEM_0771 != '\x01'))))
    {
      bVar1 = DAT_EXTMEM_ca06;
      DAT_EXTMEM_ca06 = bVar1 & 0x1f;
    }
    else {
      bVar1 = DAT_EXTMEM_ca06;
      DAT_EXTMEM_ca06 = bVar1 & 0x1f | 0x20;
    }
    bank1_ee1e();
    bVar1 = DAT_EXTMEM_b402;
    DAT_EXTMEM_b402 = bVar1 & 0xfd;
    call_bank0_a8e2();
    bank1_gpio_argument_control_dd5f(1,1);
  }
  return;
}



/* FUNCTION bank1_e3d4 | CPU 0xe3d4 | body 0x1633f | file 0x16343
 */

void bank1_e3d4(void)

{
  byte bVar1;
  
  DAT_EXTMEM_07d8 = 0;
  DAT_EXTMEM_07d9 = 3;
  DAT_EXTMEM_07da = 3;
  DAT_EXTMEM_07db = 0;
  bank1_b743(0xc2c3);
  bVar1 = DAT_EXTMEM_c2cb;
  DAT_EXTMEM_c2cb = bVar1 & 0xfb;
  bank1_b743(0xc343);
  bVar1 = DAT_EXTMEM_c34b;
  DAT_EXTMEM_c34b = bVar1 & 0xfb;
  bank1_b7cc(0xc21c);
  bVar1 = DAT_EXTMEM_c208;
  DAT_EXTMEM_c208 = bVar1 & 0xbf;
  bank1_b771();
  bVar1 = common_0c0b(0x1d,0x28,2);
  common_0c29(bVar1 & 0xfd);
  return;
}



/* FUNCTION bank1_e41a | CPU 0xe41a | body 0x16385 | file 0x16389
 */

void bank1_e41a(void)

{
  undefined1 *puVar1;
  
  DAT_INTMEM_23 = 0;
  do {
    *(undefined1 *)CONCAT11('\a' - (((0xec < DAT_INTMEM_23) << 7) >> 7),DAT_INTMEM_23 + 0x13) =
         (&DAT_CODE_52ea)[DAT_INTMEM_23];
    puVar1 = (undefined1 *)
             CONCAT11('\a' - (((0xd9 < DAT_INTMEM_23) << 7) >> 7),DAT_INTMEM_23 + 0x26);
    *puVar1 = (&DAT_CODE_52fd)[DAT_INTMEM_23];
    DAT_INTMEM_23 = DAT_INTMEM_23 + 1;
  } while (DAT_INTMEM_23 != 0x13);
  DAT_INTMEM_23 = '\0';
  do {
    bank1_d24e(DAT_INTMEM_23 + 'w');
    *puVar1 = 0;
    DAT_INTMEM_23 = DAT_INTMEM_23 + '\x01';
  } while (DAT_INTMEM_23 != '\b');
  return;
}



/* FUNCTION bank1_e460 | CPU 0xe460 | body 0x163cb | file 0x163cf
 */

void bank1_e460(char param_1,byte param_2)

{
  byte bVar1;
  
  DAT_EXTMEM_0abd = param_2;
  common_559a();
  if (DAT_EXTMEM_0abd != 0x12) {
    bank1_aa0a();
    return;
  }
  DAT_INTMEM_3b = 0;
  DAT_INTMEM_3c = 0;
  while( true ) {
    common_0dbb(0x6b);
    bVar1 = param_1 - (((DAT_INTMEM_3c < param_2) << 7) >> 7);
    if (bVar1 <= DAT_INTMEM_3b) break;
    *(undefined1 *)CONCAT11(DAT_INTMEM_3b + 0x80,DAT_INTMEM_3c) = 0;
    DAT_INTMEM_3c = DAT_INTMEM_3c + 1;
    if (DAT_INTMEM_3c == 0) {
      DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
    }
  }
  bank1_ab27(DAT_INTMEM_3b - bVar1);
  common_4326(0);
  return;
}



/* FUNCTION bank1_e4a5 | CPU 0xe4a5 | body 0x16410 | file 0x16414
 */

byte bank1_e4a5(void)

{
  byte bVar1;
  
  if (DAT_EXTMEM_0449 < 3) {
    bVar1 = DAT_EXTMEM_044a ^ 0x75 | DAT_EXTMEM_0449;
  }
  else {
    bVar1 = *(byte *)CONCAT11((DAT_EXTMEM_0449 - (((0xbf < DAT_EXTMEM_044a) << 7) >> 7)) + -1,
                              DAT_EXTMEM_044a + 0x40);
  }
  return bVar1;
}



/* FUNCTION bank1_e4ea | CPU 0xe4ea | body 0x16455 | file 0x16459
 */

void bank1_e4ea(void)

{
  undefined1 uVar1;
  
  if (DAT_EXTMEM_073a != '\0') {
    return;
  }
  if (DAT_EXTMEM_0739 == '\0') {
    bank1_997a(0);
    bank1_e2f9();
    bank1_9784();
    bank1_9802();
    bank1_9813(4,0x28);
  }
  else if (DAT_EXTMEM_0797 == '\0') {
    bank1_997a(DAT_EXTMEM_0739);
    bank1_e2f9();
  }
  else {
    uVar1 = bank1_9980(&UNK_CODE_0adb);
    bank1_e20c(uVar1);
  }
  return;
}



/* FUNCTION bank1_e52f | CPU 0xe52f | body 0x1649a | file 0x1649e
 */

void bank1_e52f(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  
  DAT_EXTMEM_0b80 = 0;
  puVar3 = &DAT_EXTMEM_c659;
  bVar1 = DAT_EXTMEM_c659;
  if ((bVar1 & 1) != 1) {
    bank1_gpio_argument_control_dd5f(0x81,1);
    uVar2 = bank1_d3c5();
    *puVar3 = uVar2;
    bank1_eeab(1);
  }
  call_bank0_d125(3);
  bVar1 = DAT_EXTMEM_b480;
  DAT_EXTMEM_b480 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_b480;
  DAT_EXTMEM_b480 = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_b480;
  DAT_EXTMEM_b480 = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_b480;
  DAT_EXTMEM_b480 = bVar1 & 0xf7;
  bank1_e9b2();
  bank1_eee7();
  common_54e9(0xe8,0x3a,0xff);
  return;
}



/* FUNCTION bank1_e572 | CPU 0xe572 | body 0x164dd | file 0x164e1
 */

void bank1_e572(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ec00;
  DAT_EXTMEM_ec00 = bVar1 & 0xfe;
  call_bank0_e736(0,9,0);
  bVar1 = DAT_EXTMEM_ec00;
  DAT_EXTMEM_ec00 = bVar1 & 0xfe | 1;
  DAT_EXTMEM_ea88 = 100;
  DAT_EXTMEM_ea89 = 0x24;
  DAT_EXTMEM_ec04 = 1;
  bVar1 = DAT_EXTMEM_ec05;
  DAT_EXTMEM_ec05 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c807;
  DAT_EXTMEM_c807 = bVar1 & 0xbf;
  bVar1 = DAT_EXTMEM_c807;
  DAT_EXTMEM_c807 = bVar1 & 0x7f | 0x80;
  DAT_EXTMEM_0b47 = 0;
  return;
}



/* FUNCTION bank1_e5b3 | CPU 0xe5b3 | body 0x1651e | file 0x16522
 */

void bank1_e5b3(void)

{
  char cVar1;
  byte bVar2;
  
  DAT_EXTMEM_09aa = 0;
  bVar2 = bank1_c23e(0x4c);
  common_0c29(bVar2 & 0xfe);
  common_0c29(0x80,3);
  cVar1 = -0x70;
  bVar2 = common_0c0b(0x90);
  common_0c29(bVar2 & 0xfb);
  cVar1 = cVar1 + -1;
  common_0c29(0x80,cVar1);
  cVar1 = cVar1 + '\x01';
  bVar2 = common_0c0b(cVar1);
  common_0c29(bVar2 & 0xdf);
  common_0c29(0x20,cVar1 + -1);
  DAT_EXTMEM_0a20 = 0;
  DAT_EXTMEM_0a21 = 0;
  DAT_EXTMEM_0a22 = 0;
  DAT_EXTMEM_0a23 = 0;
  return;
}



/* FUNCTION bank1_e5f4 | CPU 0xe5f4 | body 0x1655f | file 0x16563
 */

void bank1_e5f4(void)

{
  char cVar1;
  
  if (DAT_EXTMEM_09be == '\x02') {
    cVar1 = '\t';
    bank1_abb6();
    if (cVar1 == '\0') {
      if (DAT_EXTMEM_09c1 == '\0') goto LAB_CODE_e61f;
    }
    else {
      if ((DAT_EXTMEM_0a1f >> 3 & 1) != 0) {
        bank1_e6f3(1);
      }
      if ((DAT_EXTMEM_0a1f & 1) != 0) {
LAB_CODE_e61f:
        bank1_ee06();
        return;
      }
    }
  }
  else if (DAT_EXTMEM_09be == '\x01') {
    bank1_abb6(10);
  }
  DAT_EXTMEM_09aa = 0x84;
  return;
}



/* FUNCTION bank1_e635 | CPU 0xe635 | body 0x165a0 | file 0x165a4
 */

undefined1 bank1_e635(void)

{
  char cVar1;
  undefined1 uVar2;
  char in_PSW;
  
  cVar1 = '(';
  common_449a();
  if (cVar1 != '\0') {
    return DAT_EXTMEM_0214;
  }
  bank1_aa5e(0,0x10);
  if (in_PSW < '\0') {
    common_559a();
    uVar2 = bank1_aa0a();
    return uVar2;
  }
  DAT_INTMEM_3b = 0;
  do {
    bank1_aa00(DAT_INTMEM_3b,(&DAT_CODE_5deb)[DAT_INTMEM_3b]);
    DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
  } while (DAT_INTMEM_3b != 0x10);
  bank1_aa3b(0,0x10);
  uVar2 = common_4326(0);
  return uVar2;
}



/* FUNCTION bank1_e675 | CPU 0xe675 | body 0x165e0 | file 0x165e4
 */

void bank1_e675(void)

{
  if (DAT_EXTMEM_070e == '\x04') {
    bank1_ad96();
    return;
  }
  if (DAT_EXTMEM_070e == '\x05') {
    if ((((DAT_EXTMEM_077c == '\0') && (DAT_EXTMEM_077a == '\0')) && (DAT_EXTMEM_077d == '\0')) &&
       (DAT_EXTMEM_077b == '\0')) {
      bank1_eb32(0,0);
      return;
    }
    if (DAT_EXTMEM_0739 == '\x04') {
      bank1_8000();
      return;
    }
    bank1_850b();
  }
  else if (DAT_EXTMEM_070e == '\x03') {
    bank1_a7df();
    return;
  }
  return;
}



/* FUNCTION bank1_e6f3 | CPU 0xe6f3 | body 0x1665e | file 0x16662
 */

char bank1_e6f3(char param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined *puVar3;
  
  bVar1 = 0;
  do {
    if (DAT_EXTMEM_0a14 <= bVar1) {
      return bVar1 - DAT_EXTMEM_0a14;
    }
    if (param_1 == '\x01') {
      bank1_c27a();
      uVar2 = common_0c0b();
      puVar3 = &UNK_CODE_0a15;
LAB_CODE_e726:
      bank1_c27d(puVar3,uVar2);
    }
    else {
      if (param_1 != '\x04') {
        bank1_c27d(&UNK_CODE_0a15);
        uVar2 = common_0c0b();
        puVar3 = &UNK_CODE_0a18;
        goto LAB_CODE_e726;
      }
      bank1_c27a();
      uVar2 = 0;
    }
    common_0c29(uVar2);
    bVar1 = bVar1 + 1;
  } while( true );
}



/* FUNCTION bank1_e731 | CPU 0xe731 | body 0x1669c | file 0x166a0
 */

void bank1_e731(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  
  cVar2 = '\x14';
  cVar1 = '\x06';
  bVar3 = common_0c0b(6,0x14,2);
  common_0c29(bVar3 & 0xf7);
  cVar1 = cVar1 + '\x01';
  bVar3 = common_0c0b(cVar1,cVar2 + '\x01');
  common_0c29(bVar3 & 0xef);
  bVar3 = bank1_d3cc(0x10);
  common_0c29(bVar3 & 0xf7);
  bVar3 = bank1_d3cc(8);
  common_0c29(bVar3 & 0xfb);
  cVar1 = cVar1 + '\x01';
  bVar3 = bank1_d3cd(4,cVar1);
  common_0c29(bVar3 & 0xfd);
  common_0c29(2,cVar1 + '\x01');
  return;
}



/* FUNCTION bank1_e76e | CPU 0xe76e | body 0x166d9 | file 0x166dd
 */

void bank1_e76e(void)

{
  byte bVar1;
  
  if (DAT_EXTMEM_073a != '\0') {
    return;
  }
  DAT_EXTMEM_0adb = 1;
  bank1_e2f9(8,0xd,1);
  if (DAT_EXTMEM_0739 == '\0') {
    bVar1 = common_0c0b(0,1,2);
    common_0c29(bVar1 & 0xfe | 1);
    bVar1 = common_0c0b(4,0x28);
    common_0c29(bVar1 & 0xfd | 2);
  }
  return;
}



/* FUNCTION bank1_e7ab | CPU 0xe7ab | body 0x16716 | file 0x1671a
 */

char bank1_e7ab(byte param_1,char param_2,byte param_3)

{
  char cVar1;
  
  DAT_EXTMEM_0ad5 = 0;
  DAT_EXTMEM_0ad2 = param_2;
  DAT_EXTMEM_0ad3 = param_3;
  DAT_EXTMEM_0ad4 = param_1;
  while( true ) {
    if (DAT_EXTMEM_0ad4 <= DAT_EXTMEM_0ad5) {
      return DAT_EXTMEM_0ad5 - DAT_EXTMEM_0ad4;
    }
    cVar1 = DAT_EXTMEM_0ad3 + DAT_EXTMEM_0ad5;
    bank1_ea16(DAT_EXTMEM_0ad2 - ((CARRY1(DAT_EXTMEM_0ad3,DAT_EXTMEM_0ad5) << 7) >> 7));
    if (cVar1 != '\0') break;
    DAT_EXTMEM_0ad5 = DAT_EXTMEM_0ad5 + 1;
  }
  return cVar1;
}



/* FUNCTION bank1_e7e8 | CPU 0xe7e8 | body 0x16753 | file 0x16757
 */

void bank1_e7e8(void)

{
  byte bVar1;
  
  call_bank0_e457(0,199,1);
  do {
    bVar1 = common_0c0b(0x80,0x12,2);
    if ((bVar1 & 1) == 1) break;
    bVar1 = DAT_EXTMEM_cc11;
  } while ((bVar1 >> 1 & 1) == 0);
  if (DAT_EXTMEM_0a20 != '\0') {
    bank1_d91c(1);
    DAT_EXTMEM_0a20 = '\0';
  }
  if (DAT_EXTMEM_0a21 != '\0') {
    bank1_d91c(2);
    DAT_EXTMEM_0a21 = '\0';
  }
  return;
}



/* FUNCTION bank1_e825 | CPU 0xe825 | body 0x16790 | file 0x16794
 */

void bank1_e825(char param_1)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined *puVar5;
  
  if (param_1 == '\0') {
    cVar1 = '\x05';
  }
  else {
    cVar1 = '\x04';
  }
  puVar5 = &UNK_CODE_09bb;
  common_0e29(0,cVar1,2);
  bVar3 = 0;
  do {
    bank1_c2a0();
    uVar2 = *puVar5;
    bVar4 = bank1_c22f(uVar2);
    cVar1 = cVar1 - ((CARRY1(bVar4,bVar3) << 7) >> 7);
    common_0c29(uVar2,bVar4 + bVar3,cVar1);
    bVar3 = bVar3 + 1;
  } while (bVar3 != 0x10);
  bVar3 = bank1_c22f();
  bVar3 = common_0c0b(bVar3 + 7,cVar1 - (((0xf8 < bVar3) << 7) >> 7));
  common_0c29(bVar3 | 0x80);
  return;
}



/* FUNCTION bank1_e861 | CPU 0xe861 | body 0x167cc | file 0x167d0
 */

void bank1_e861(void)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = bank1_a9e6();
  if ((cVar2 != 'P') && (cVar2 != 'Q')) {
    bank1_ab14();
    common_53da();
    return;
  }
  bank1_a9e6();
  cVar2 = bank1_aa21(4);
  DAT_EXTMEM_0213 = bank1_a9ef(cVar2 + '\x11');
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    bank1_aa6c(0,0x80);
  }
  bank1_aa38();
  return;
}



/* FUNCTION bank1_e89c | CPU 0xe89c | body 0x16807 | file 0x1680b
 */

void bank1_e89c(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = 0;
  cVar1 = '\0';
  do {
    common_0c29(0,bVar2 - 0x3c,(cVar1 - (((0x3b < bVar2) << 7) >> 7)) + '\t',1);
    bVar2 = bVar2 + 1;
    if (bVar2 == 0) {
      cVar1 = cVar1 + '\x01';
    }
  } while (bVar2 != 0x50 || cVar1 != '\0');
  DAT_EXTMEM_09c5 = 6;
  DAT_EXTMEM_0a0d = 0x20;
  DAT_EXTMEM_0a0c = 0x10;
  DAT_EXTMEM_0a12 = 4;
  DAT_EXTMEM_0a10 = 6;
  return;
}



/* FUNCTION bank1_e8d7 | CPU 0xe8d7 | body 0x16842 | file 0x16846
 */

void bank1_e8d7(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c80a;
  if ((bVar1 & 1) != 0) {
    bVar1 = DAT_EXTMEM_e763;
    if ((bVar1 >> 2 & 1) != 0) {
      DAT_EXTMEM_e763 = 4;
      bank1_eee7();
      common_54e9(0x82,0x3b,0xff);
      bank1_d381();
      return;
    }
    bVar1 = DAT_EXTMEM_e763;
    if ((bVar1 >> 3 & 1) != 0) {
      DAT_EXTMEM_e763 = 8;
      bank1_eee7();
      common_54e9(0x8e,0x3b,0xff);
    }
  }
  return;
}



/* FUNCTION bank1_e90f | CPU 0xe90f | body 0x1687a | file 0x1687e
 */

void bank1_e90f(void)

{
  byte bVar1;
  
  call_bank0_e779();
  bVar1 = DAT_EXTMEM_c659;
  if (((bVar1 & 1) != 0) && (bVar1 = DAT_EXTMEM_e765, (bVar1 >> 1 & 1) != 0)) {
    bVar1 = bank1_d397(0x74);
    if ((bVar1 & 3) == 3) {
      bVar1 = common_0c0b(4);
      if ((bVar1 & 4) == 0) {
        bVar1 = common_0c0b(0);
        common_0c29(bVar1 & 0xfb | 4);
      }
    }
  }
  call_bank0_e788();
  return;
}



/* FUNCTION bank1_e946 | CPU 0xe946 | body 0x168b1 | file 0x168b5
 */

void bank1_e946(byte param_1,char param_2)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  short sVar5;
  
  bVar1 = DAT_EXTMEM_09c0 + 0xbc;
  cVar2 = bank1_c1e5(bVar1);
  bVar3 = cVar2 << 7;
  sVar5 = (ushort)bVar1 * 4;
  common_0e20(&UNK_CODE_0a18,(char)((ushort)sVar5 >> 8),bVar3,(char)sVar5);
  bVar4 = common_0c0b(param_1 + (byte)sVar5,
                      param_2 + ((char)((ushort)sVar5 >> 8) -
                                ((CARRY1(param_1,(byte)sVar5) << 7) >> 7)));
  common_0c29(bVar4 >> 1 | bVar3);
  bVar3 = bank1_c1e5(bVar1);
  common_0c29(bVar3 >> 1);
  return;
}



/* FUNCTION bank1_e97d | CPU 0xe97d | body 0x168e8 | file 0x168ec
 */

void bank1_e97d(undefined1 *param_1,byte param_2)

{
  undefined1 uVar1;
  byte bVar2;
  undefined1 *puVar3;
  byte *pbVar4;
  
  bank1_c379();
  uVar1 = bank1_c35b();
  *param_1 = uVar1;
  bank1_ebd6();
  uVar1 = bank1_c379();
  *param_1 = uVar1;
  uVar1 = DAT_EXTMEM_c2ec;
  puVar3 = &DAT_EXTMEM_c2c9;
  bVar2 = bank1_c34d(uVar1);
  uVar1 = bank1_c35b(bVar2 | param_2);
  *puVar3 = uVar1;
  uVar1 = DAT_EXTMEM_c36c;
  pbVar4 = &DAT_EXTMEM_c349;
  bVar2 = bank1_c34d(uVar1);
  *pbVar4 = bVar2 | param_2;
  bVar2 = bank1_c379();
  bVar2 = bank1_c35b(bVar2 | 0x80);
  *pbVar4 = bVar2 | 0x80;
  return;
}



/* FUNCTION bank1_e9b2 | CPU 0xe9b2 | body 0x1691d | file 0x16921
 */

void bank1_e9b2(void)

{
  byte bVar1;
  
  bank1_d38e(0xc808);
  DAT_EXTMEM_e761 = 0xff;
  bVar1 = DAT_EXTMEM_e760;
  DAT_EXTMEM_e760 = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_e761;
  DAT_EXTMEM_e761 = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_e760;
  DAT_EXTMEM_e760 = bVar1 & 0xf7 | 8;
  bVar1 = DAT_EXTMEM_e761;
  DAT_EXTMEM_e761 = bVar1 & 0xf7;
  DAT_EXTMEM_e763 = 4;
  DAT_EXTMEM_e763 = 8;
  return;
}



/* FUNCTION bank1_e9e4 | CPU 0xe9e4 | body 0x1694f | file 0x16953
 */

void bank1_e9e4(byte *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  
  common_54e9(0x59,0x22,0xff);
  bVar1 = bank1_9867();
  *param_1 = bVar1 | 4;
  bank1_9a36(0xc20e);
  call_bank0_e736();
  puVar3 = &DAT_EXTMEM_c20e;
  DAT_EXTMEM_c20e = 0;
  call_bank0_e736(0,0x28,2);
  uVar2 = bank1_9867();
  *puVar3 = uVar2;
  common_54e9(0x69,0x22,0xff);
  return;
}



/* FUNCTION bank1_ea16 | CPU 0xea16 | body 0x16981 | file 0x16985
 */

char bank1_ea16(byte param_1,byte param_2)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = '\0';
  if (DAT_EXTMEM_09c1 != 0) {
    bVar1 = param_1 - (((DAT_EXTMEM_09c0 < param_2 + 1) << 7) >> 7);
    cVar2 = DAT_EXTMEM_09bf - bVar1;
    if ((DAT_EXTMEM_09bf < bVar1) &&
       (bVar1 = ((DAT_EXTMEM_09bf - ((CARRY1(DAT_EXTMEM_09c0,DAT_EXTMEM_09c1) << 7) >> 7)) +
                (-1 - (((DAT_EXTMEM_09c0 + DAT_EXTMEM_09c1 != 0) << 7) >> 7))) -
                (((param_2 < DAT_EXTMEM_09c0 + DAT_EXTMEM_09c1) << 7) >> 7), cVar2 = param_1 - bVar1
       , param_1 < bVar1)) {
      return cVar2;
    }
  }
  return cVar2;
}



/* FUNCTION bank1_ea48 | CPU 0xea48 | body 0x169b3 | file 0x169b7
 */

void bank1_ea48(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  
  bVar3 = bank1_c237();
  common_0c29(bVar3 & 0x3f,9);
  DAT_EXTMEM_09aa = 0x82;
  cVar2 = '\x04';
  cVar1 = '\x10';
  bank1_c24f(0x10,4);
  bank1_c24f(cVar1 + '\x01',cVar2 + -1);
  cVar1 = (DAT_EXTMEM_09c1 + '\x04') * '\x04';
  bank1_c22f(cVar1);
  bank1_c2db();
  common_0c29(cVar1);
  return;
}



/* FUNCTION bank1_ea79 | CPU 0xea79 | body 0x169e4 | file 0x169e8
 */

void bank1_ea79(char param_1,byte param_2)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = DAT_EXTMEM_c6db;
  if ((bVar1 & 1) == 1) {
    DAT_INTMEM_5f = param_2 + 1 & 1;
  }
  else {
    DAT_INTMEM_5f = param_2;
  }
  if (DAT_INTMEM_5f == 0) {
    pbVar2 = &DAT_EXTMEM_c2cb;
  }
  else {
    pbVar2 = &DAT_EXTMEM_c34b;
  }
  if (param_1 == '\x0f') {
    bank1_c3c6();
    return;
  }
  *pbVar2 = *pbVar2 & 0xfb;
  return;
}



/* FUNCTION bank1_eaa9 | CPU 0xeaa9 | body 0x16a14 | file 0x16a18
 */

void bank1_eaa9(void)

{
  undefined1 uVar1;
  
  DAT_EXTMEM_0796 = 1;
  DAT_INTMEM_4f = 0;
  do {
    bank1_9a47();
    uVar1 = common_0c0b();
    *(undefined1 *)CONCAT11('\a' - (((0x67 < DAT_INTMEM_4f) << 7) >> 7),DAT_INTMEM_4f + 0x98) =
         uVar1;
    DAT_INTMEM_4f = DAT_INTMEM_4f + 1;
  } while (DAT_INTMEM_4f != 0x40);
  bank1_9809();
  return;
}



/* FUNCTION bank1_ead8 | CPU 0xead8 | body 0x16a43 | file 0x16a47
 */

void bank1_ead8(void)

{
  undefined1 uVar1;
  byte bVar2;
  
  bank1_d0d3();
  if ((DAT_EXTMEM_09aa >> 1 & 1) == 0) {
    bVar2 = bank1_c2d4(DAT_EXTMEM_09aa);
    if ((bVar2 & 1) == 0) {
      uVar1 = 0;
    }
    else {
      uVar1 = 2;
    }
  }
  else {
    bank1_c2d4();
    uVar1 = 1;
  }
  common_0c29(uVar1);
  common_0c29(1,0x8e,0x12,2);
  bank1_e7e8();
  return;
}



/* FUNCTION bank1_eb07 | CPU 0xeb07 | body 0x16a72 | file 0x16a76
 */

void bank1_eb07(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = BANK0_R7;
  bVar2 = bank1_c1e5(DAT_EXTMEM_09c0 + '\x7f');
  bVar2 = bVar2 & 0xc0;
  if (cVar1 == '\x01') {
    DAT_EXTMEM_0a20 = bVar2;
  }
  else {
    DAT_EXTMEM_0a21 = bVar2;
  }
  if (bVar2 != 0) {
    bVar2 = common_0c0b();
    common_0c29(bVar2 & 0x3f);
  }
  return;
}



/* FUNCTION bank1_eb32 | CPU 0xeb32 | body 0x16a9d | file 0x16aa1
 */

void bank1_eb32(undefined1 param_1,undefined1 param_2)

{
  undefined1 uVar1;
  
  DAT_EXTMEM_0adc = param_1;
  DAT_EXTMEM_0add = param_2;
  uVar1 = bank1_eb51(0x7f,0x22);
  common_5365(uVar1);
  DAT_EXTMEM_070e = bank1_eb51(0x37,0x22);
  return;
}



/* FUNCTION bank1_eb51 | CPU 0xeb51 | body 0x16abc | file 0x16ac0
 */

undefined1 bank1_eb51(void)

{
  common_54e9(0xff);
  return DAT_EXTMEM_0add;
}



/* FUNCTION bank1_eb85 | CPU 0xeb85 | body 0x16af0 | file 0x16af4
 */

void bank1_eb85(void)

{
  byte bVar1;
  
  if ((DAT_EXTMEM_0773 >> 1 & 0xf) != 0) {
    bVar1 = bank1_97ae(0x57);
    common_0c29(bVar1 & 0xf7 | 8);
    bVar1 = common_0c0b(0x61);
    common_0c29(bVar1 & 0xf7 | 8);
  }
  DAT_EXTMEM_0786 = 1;
  return;
}



/* FUNCTION bank1_ebae | CPU 0xebae | body 0x16b19 | file 0x16b1d
 */

void bank1_ebae(void)

{
  char cVar1;
  
  cVar1 = bank1_d381();
  if (cVar1 != '\0') {
    bank1_ee1e();
    bank1_gpio_argument_control_dd5f(1,0);
    DAT_EXTMEM_0b80 = 1;
    call_bank0_d741();
    bank1_eee7();
    common_54e9(0x14,0x3b,0xff);
    call_bank0_e6c9();
  }
  return;
}



/* FUNCTION bank1_ebd6 | CPU 0xebd6 | body 0x16b41 | file 0x16b45
 */

void bank1_ebd6(void)

{
  byte bVar1;
  
  bank1_9a36(0xc20f);
  call_bank0_e736();
  DAT_EXTMEM_c20f = 0;
  do {
    bVar1 = DAT_EXTMEM_c2d0;
  } while ((bVar1 & 0x20) == 0);
  do {
    bVar1 = DAT_EXTMEM_c350;
  } while ((bVar1 & 0x20) == 0);
  return;
}



/* FUNCTION bank1_ebfd | CPU 0xebfd | body 0x16b68 | file 0x16b6c
 */

void bank1_ebfd(void)

{
  short sVar1;
  byte bVar2;
  undefined1 *puVar3;
  
  puVar3 = &UNK_CODE_09c0;
  sVar1 = (ushort)(DAT_EXTMEM_09c0 + 0x7e) * 4;
  bVar2 = bank1_c1eb((char)sVar1 + '\x02',(char)((ushort)sVar1 >> 8),BANK0_R7);
  bVar2 = common_0c29(bVar2 & 0x12);
  if ((bVar2 >> 1 & 1) == 0) {
    bank1_c2bf();
    *puVar3 = 0;
    return;
  }
  bank1_c2bf();
  *puVar3 = 1;
  return;
}



/* FUNCTION bank1_ec24 | CPU 0xec24 | body 0x16b8f | file 0x16b93
 */

void bank1_ec24(void)

{
  byte bVar1;
  
  bank1_97b5();
  call_bank0_e457(0,200,2);
  do {
    bVar1 = DAT_EXTMEM_e712;
    if (((bVar1 & 1) == 1) || (bVar1 = DAT_EXTMEM_e712, (bVar1 & 2) != 0)) break;
    bVar1 = DAT_EXTMEM_cc11;
  } while ((bVar1 >> 1 & 1) == 0);
  call_bank0_e824();
  return;
}



/* FUNCTION bank1_ec49 | CPU 0xec49 | body 0x16bb4 | file 0x16bb8
 */

void bank1_ec49(void)

{
  byte bVar1;
  
  bank1_980c(0xcce1);
  bVar1 = DAT_EXTMEM_cce0;
  DAT_EXTMEM_cce0 = bVar1 & 0xf8 | 4;
  DAT_EXTMEM_cce2 = 0xff;
  DAT_EXTMEM_cce3 = 0xff;
  DAT_EXTMEM_cce1 = 1;
  DAT_EXTMEM_0795 = DAT_EXTMEM_0795 ^ 1;
  return;
}



/* FUNCTION bank1_ec6e | CPU 0xec6e | body 0x16bd9 | file 0x16bdd
 */

void bank1_ec6e(undefined1 *param_1)

{
  DAT_INTMEM_25 = 0;
  do {
    bank1_d24e(DAT_INTMEM_25 + 0x77);
    common_0c29(*param_1,DAT_INTMEM_25 + 2,')' - (((0xfd < DAT_INTMEM_25) << 7) >> 7),2);
    DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
  } while (DAT_INTMEM_25 != 8);
  return;
}



/* FUNCTION bank1_ec93 | CPU 0xec93 | body 0x16bfe | file 0x16c02
 */

void bank1_ec93(char param_1)

{
  common_4011();
  DAT_INTMEM_3b = param_1;
  if (param_1 != '\0') {
    return;
  }
  DAT_INTMEM_3c = bank1_a9e6();
  if (DAT_INTMEM_3c == '\x06') {
    bank1_e1bc();
    return;
  }
  if (DAT_INTMEM_3c == '\x02') {
    bank1_d724();
    return;
  }
  common_559a();
  return;
}



/* FUNCTION bank1_ecb6 | CPU 0xecb6 | body 0x16c21 | file 0x16c25
 */

void bank1_ecb6(char param_1)

{
  char in_PSW;
  undefined1 *puVar1;
  
  puVar1 = &DAT_EXTMEM_09c1;
  bank1_c25f();
  if (-1 < in_PSW) {
    DAT_EXTMEM_0a14 = ((param_1 + '\x01') - puVar1[1]) * '\x04';
  }
  return;
}



/* FUNCTION bank1_ecd9 | CPU 0xecd9 | body 0x16c44 | file 0x16c48
 */

void bank1_ecd9(char param_1)

{
  char cVar1;
  
  cVar1 = 'x';
  bank1_949d(0x78,2);
  common_0c29(8);
  param_1 = param_1 + '\x01';
  common_0c29(0xbc,param_1);
  bank1_949d(cVar1 + '\x01');
  common_0c29(8);
  common_0c29(0xbc,param_1 + '\x01');
  return;
}



/* FUNCTION bank1_ecfa | CPU 0xecfa | body 0x16c65 | file 0x16c69
 */

void bank1_ecfa(byte *param_1)

{
  byte bVar1;
  
  bVar1 = bank1_9867();
  *param_1 = bVar1 | 4;
  bank1_96b3(5);
  bank1_9827();
  bVar1 = bank1_98f8();
  *param_1 = bVar1;
  bank1_98e1(0,0);
  bank1_ec24();
  bVar1 = bank1_9867();
  *param_1 = bVar1;
  return;
}



/* FUNCTION bank1_ed1b | CPU 0xed1b | body 0x16c86 | file 0x16c8a
 */

void bank1_ed1b(void)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  
  DAT_INTMEM_25 = 0;
  do {
    puVar2 = (undefined1 *)
             CONCAT11('\a' - (((0x65 < DAT_INTMEM_25) << 7) >> 7),DAT_INTMEM_25 + 0x9a);
    uVar1 = *puVar2;
    bank1_d24e();
    *puVar2 = uVar1;
    DAT_INTMEM_25 = DAT_INTMEM_25 + 1;
  } while (DAT_INTMEM_25 != 4);
  return;
}



/* FUNCTION bank1_ed3c | CPU 0xed3c | body 0x16ca7 | file 0x16cab
 */

void bank1_ed3c(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = 0xff;
  bVar1 = 0;
  do {
    bVar2 = *(byte *)CONCAT11('\x02' - (((0xbe < bVar1) << 7) >> 7),bVar1 + 0x41) ^ bVar2;
    bank1_ee35();
    bVar1 = bVar1 + 1;
  } while (bVar1 != 8);
  DAT_EXTMEM_0240 = bVar2;
  return;
}



/* FUNCTION bank1_ed5b | CPU 0xed5b | body 0x16cc6 | file 0x16cca
 */

void bank1_ed5b(undefined1 param_1)

{
  byte bVar1;
  
  bVar1 = bank1_c001();
  bank1_bfdd(bVar1 & 0xf0 | 8);
  bank1_bfed(0x1a);
  common_0c29(param_1,0x3f);
  call_bank0_e716();
  DAT_EXTMEM_023f = 0;
  return;
}



/* FUNCTION bank1_ed79 | CPU 0xed79 | body 0x16ce4 | file 0x16ce8
 */

void bank1_ed79(void)

{
  if (DAT_EXTMEM_0796 != '\0') {
    DAT_EXTMEM_0796 = 0;
    DAT_EXTMEM_073a = 0;
    return;
  }
  if (DAT_EXTMEM_073a == '\x02') {
    DAT_EXTMEM_073a = 0;
    return;
  }
  return;
}



/* FUNCTION bank1_ed96 | CPU 0xed96 | body 0x16d01 | file 0x16d05
 */

void bank1_ed96(void)

{
  byte *pbVar1;
  
  pbVar1 = &DAT_EXTMEM_b401;
  bank1_d388();
  *pbVar1 = *pbVar1 & 0xfe;
  *pbVar1 = *pbVar1 & 0xfd;
  pbVar1 = pbVar1 + 1;
  *pbVar1 = *pbVar1 & 0xf7 | 8;
  *pbVar1 = *pbVar1 & 0xfd;
  bank1_dfa5();
  return;
}



/* FUNCTION bank1_edb2 | CPU 0xedb2 | body 0x16d1d | file 0x16d21
 */

void bank1_edb2(void)

{
  byte bVar1;
  
  if (DAT_EXTMEM_0ae6 == '\0') {
    bVar1 = common_0c0b(0x1c,0x28,2);
    bVar1 = bVar1 | 1;
  }
  else {
    bVar1 = common_0c0b(0x1c,0x28,2);
    bVar1 = bVar1 & 0xfe;
  }
  common_0c29(bVar1);
  return;
}



/* FUNCTION bank1_edce | CPU 0xedce | body 0x16d39 | file 0x16d3d
 */

void bank1_edce(void)

{
  byte bVar1;
  
  bVar1 = bank1_9786(9);
  if ((bVar1 & 1) != 0) {
    bank1_98d1();
    bank1_9759();
    bank1_97b5();
    bank1_eb32(0,3);
    bank1_9906();
  }
  return;
}



/* FUNCTION bank1_edea | CPU 0xedea | body 0x16d55 | file 0x16d59
 */

void bank1_edea(void)

{
  if (DAT_EXTMEM_073a == '\0') {
    DAT_EXTMEM_0adb = 0;
    bank1_e2f9(BANK0_R4,BANK0_R5,BANK0_R7,5);
    return;
  }
  return;
}



/* FUNCTION bank1_ee06 | CPU 0xee06 | body 0x16d71 | file 0x16d75
 */

void bank1_ee06(void)

{
  bank1_e825(0);
  bank1_c226(1,9,0x12,2);
  bank1_c2db();
  common_0c29(0x10);
  return;
}



/* FUNCTION bank1_ee1e | CPU 0xee1e | body 0x16d89 | file 0x16d8d
 */

void bank1_ee1e(undefined1 *param_1)

{
  undefined1 uVar1;
  
  call_bank0_e7d5(0xf);
  uVar1 = bank1_d3c5();
  *param_1 = uVar1;
  bank1_ed96();
  call_bank0_e669();
  DAT_EXTMEM_0b93 = 0;
  DAT_EXTMEM_0b94 = 0;
  return;
}



/* FUNCTION bank1_ee35 | CPU 0xee35 | body 0x16da0 | file 0x16da4
 */

void bank1_ee35(byte param_1)

{
  char cVar1;
  
  cVar1 = '\0';
  do {
    if ((char)param_1 < '\0') {
      param_1 = param_1 * '\x02' ^ 7;
    }
    else {
      param_1 = param_1 * '\x02';
    }
    cVar1 = cVar1 + '\x01';
  } while (cVar1 != '\b');
  return;
}



/* FUNCTION bank1_ee4c | CPU 0xee4c | body 0x16db7 | file 0x16dbb
 */

undefined1 bank1_ee4c(void)

{
  byte bVar1;
  undefined1 uVar2;
  
  bVar1 = DAT_EXTMEM_cce1;
  if (((bVar1 & 1) == 0) || (bVar1 = DAT_EXTMEM_cce1, (bVar1 >> 1 & 1) != 0)) {
    bank1_ec49();
  }
  uVar2 = DAT_EXTMEM_cce4;
  uVar2 = DAT_EXTMEM_cce5;
  return uVar2;
}



/* FUNCTION bank1_ee63 | CPU 0xee63 | body 0x16dce | file 0x16dd2
 */

byte bank1_ee63(char param_1)

{
  undefined1 uVar1;
  byte bVar2;
  
  if (param_1 == '\0') {
    uVar1 = 0x56;
  }
  else {
    uVar1 = 0x60;
  }
  bVar2 = common_0c0b(uVar1,0x28,2);
  return bVar2 & 1;
}



/* FUNCTION bank1_ee77 | CPU 0xee77 | body 0x16de2 | file 0x16de6
 */

void bank1_ee77(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_b430;
  DAT_EXTMEM_b430 = bVar1 & 0xfe | 1;
  bank1_e731();
  call_bank0_e4ab();
  bank1_ee1e();
  return;
}



/* FUNCTION bank1_ee89 | CPU 0xee89 | body 0x16df4 | file 0x16df8
 */

void bank1_ee89(void)

{
  char cVar1;
  
  cVar1 = bank1_b7c2(0x52,0x48,0x4d,0x47);
  if (cVar1 == '\0') {
    bank1_d822();
  }
  return;
}



/* FUNCTION bank1_ee9a | CPU 0xee9a | body 0x16e05 | file 0x16e09
 */

void bank1_ee9a(void)

{
  char in_PSW;
  
  bank1_c25f(DAT_EXTMEM_09c1);
  if (-1 < in_PSW) {
    DAT_EXTMEM_0a1f = DAT_EXTMEM_0a1f | 0x20;
  }
  return;
}



/* FUNCTION bank1_eeab | CPU 0xeeab | body 0x16e16 | file 0x16e1a
 */

void bank1_eeab(void)

{
  call_bank0_e805();
  bank1_eee7();
  common_54e9(0xde,0x3a,0xff);
  return;
}



/* FUNCTION bank1_eeba | CPU 0xeeba | body 0x16e25 | file 0x16e29
 */

void bank1_eeba(void)

{
  DAT_EXTMEM_074e = 1;
  bank1_eed2();
  call_bank0_c3bb();
  return;
}



/* FUNCTION bank1_eec6 | CPU 0xeec6 | body 0x16e31 | file 0x16e35
 */

void bank1_eec6(void)

{
  byte bVar1;
  
  bVar1 = bank1_c290(0x4c);
  common_0c29(bVar1 & 0xfe | 1);
  return;
}



/* FUNCTION bank1_eed2 | CPU 0xeed2 | body 0x16e3d | file 0x16e41
 */

void bank1_eed2(void)

{
  bank1_9852(0xff,0xc9);
  bank1_99b8();
  return;
}



/* FUNCTION bank1_eedd | CPU 0xeedd | body 0x16e48 | file 0x16e4c
 */

void bank1_eedd(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c801;
  DAT_EXTMEM_c801 = bVar1 & 0xbf | 0x40;
  return;
}



/* FUNCTION bank1_eee7 | CPU 0xeee7 | body 0x16e52 | file 0x16e56
 */

void bank1_eee7(void)

{
  common_54e9(0xa3,0x3a,0xff);
  return;
}



/* FUNCTION bank1_ef02 | CPU 0xef02 | body 0x16e6d | file 0x16e71
 */

void bank1_ef02(void)

{
  bank1_d176();
  bank1_9a79();
  return;
}



/* FUNCTION bank1_ef08 | CPU 0xef08 | body 0x16e73 | file 0x16e77
 */

void bank1_ef08(void)

{
  bank1_daee();
  bank1_8e31();
  return;
}



/* FUNCTION bank1_ef1d | CPU 0xef1d | body 0x16e88 | file 0x16e8c
 */

void bank1_ef1d(void)

{
  bank1_ed5b(0x40);
  return;
}



/* FUNCTION bank1_ef22 | CPU 0xef22 | body 0x16e8d | file 0x16e91
 */

void bank1_ef22(void)

{
  bank1_aa0a();
  return;
}



/* FUNCTION bank1_ef26 | CPU 0xef26 | body 0x16e91 | file 0x16e95
 */

void bank1_ef26(void)

{
  bank1_aa0a();
  return;
}



/* FUNCTION bank1_ef2a | CPU 0xef2a | body 0x16e95 | file 0x16e99
 */

void bank1_ef2a(void)

{
  bank1_aa0a();
  return;
}



/* FUNCTION bank1_ef30 | CPU 0xef30 | body 0x16e9b | file 0x16e9f
 */

void bank1_ef30(void)

{
  return;
}



