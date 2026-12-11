/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION common_5020 | CPU 0x5020 | body 0x05020 | file 0x05024
 */

void common_5020(void)

{
  char in_PSW;
  char *pcVar1;
  undefined1 *puVar2;
  
  common_1c5b();
  if (-1 < in_PSW) {
    DAT_INTMEM_23 = 0;
    while( true ) {
      pcVar1 = &DAT_EXTMEM_06a6;
      if (DAT_EXTMEM_06a6 + 1U <= DAT_INTMEM_23) break;
      common_1d1d(DAT_INTMEM_23 - (DAT_EXTMEM_06a6 + 1U));
      DAT_INTMEM_22 = *pcVar1;
      puVar2 = &DAT_EXTMEM_014e;
      if (DAT_EXTMEM_014e == DAT_INTMEM_22) {
        common_1d1d();
        *puVar2 = 0xff;
        DAT_EXTMEM_0171 = DAT_EXTMEM_0171 + -1;
        if (DAT_EXTMEM_0b46 == '\0') {
          common_47bf(1,DAT_INTMEM_22);
          return;
        }
        common_4fde();
        return;
      }
      DAT_INTMEM_23 = DAT_INTMEM_23 + 1;
    }
  }
  return;
}



/* FUNCTION common_5062 | CPU 0x5062 | body 0x05062 | file 0x05066
 */

void common_5062(void)

{
  undefined1 uVar1;
  
  common_0dbb(0x12);
  common_0e08(0xc4c0);
  DAT_EXTMEM_c4c8 = BANK2_R1;
  common_1bde();
  common_0e08(0xc4c4,0,0);
  DAT_EXTMEM_c4c9 = 0;
  common_1c1a(0xc4ca);
  common_0dc7(0xc4c0);
  common_0dfc(0x12);
  uVar1 = DAT_EXTMEM_c4c8;
  common_0dfc(0xe,0,0,0,uVar1);
  return;
}



/* FUNCTION common_50a2 | CPU 0x50a2 | body 0x050a2 | file 0x050a6
 */

void common_50a2(char param_1)

{
  char cVar1;
  
  DAT_EXTMEM_0ab4 = param_1;
  common_1bb7();
  cVar1 = common_0d65();
  if ((cVar1 == '\0') && (DAT_EXTMEM_0b38 == BANK0_R7)) {
    return;
  }
  if (DAT_EXTMEM_0ab4 == -0x80) {
    common_1bb7();
    cVar1 = -0x80;
    common_0d65();
    if (-1 < cVar1) {
      return;
    }
  }
  else {
    common_1bb7();
    cVar1 = -0x80;
    common_0d65();
    if (-1 < cVar1) {
      return;
    }
  }
  return;
}



/* FUNCTION common_511f | CPU 0x511f | body 0x0511f | file 0x05123
 */

void common_511f(short param_1,byte param_2)

{
  char cVar1;
  
  if ((param_2 & 1) == 0) {
    cVar1 = common_1b5c();
    common_1bfc(cVar1 + '\x11');
    common_0dc7();
    cVar1 = common_1b59(0xe);
    cVar1 = common_1b4d(cVar1 + '\x15');
    cVar1 = cVar1 + '\x1b';
  }
  else {
    cVar1 = common_1b59(0xe,0,0,0,0);
    cVar1 = common_1b4d(cVar1 + '\x11');
    cVar1 = cVar1 + '\x16';
  }
  common_1bfc(cVar1);
  BANK2_R6 = BANK0_R6;
  BANK2_R7 = *(undefined1 *)(param_1 + 1);
  return;
}



/* FUNCTION common_515b | CPU 0x515b | body 0x0515b | file 0x0515f
 */

char common_515b(undefined1 param_1,byte param_2)

{
  char in_PSW;
  
  *(undefined1 *)CONCAT11('\x01' - (in_PSW >> 7),param_1) = 0xff;
  return '\x06' - (((0x7d < param_2) << 7) >> 7);
}



/* FUNCTION common_5165 | CPU 0x5165 | body 0x05165 | file 0x05169
 */

char common_5165(byte param_1)

{
  return '\x06' - (((0x7d < param_1) << 7) >> 7);
}



/* FUNCTION common_5170 | CPU 0x5170 | body 0x05170 | file 0x05174
 */

undefined1 common_5170(byte param_1)

{
  return *(undefined1 *)CONCAT11('\x01' - (((0xf7 < param_1) << 7) >> 7),param_1 + 8);
}



/* FUNCTION common_5173 | CPU 0x5173 | body 0x05173 | file 0x05177
 */

undefined1 common_5173(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\x01' - (in_PSW >> 7),param_1);
}



/* FUNCTION common_517c | CPU 0x517c | body 0x0517c | file 0x05180
 */

char common_517c(void)

{
  return -(((0xf3 < DAT_EXTMEM_0ab4) << 7) >> 7);
}



/* FUNCTION common_518a | CPU 0x518a | body 0x0518a | file 0x0518e
 */

undefined1 common_518a(byte param_1)

{
  return *(undefined1 *)CONCAT11(-(((0x3d < param_1) << 7) >> 7),param_1 - 0x3e);
}



/* FUNCTION common_gpio_initialize_5196 | CPU 0x5196 | body 0x05196 | file 0x0519a
 */

void common_gpio_initialize_5196(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c65b;
  DAT_EXTMEM_c65b = bVar1 & 0xf7 | 8;
  bVar1 = DAT_EXTMEM_c656;
  DAT_EXTMEM_c656 = bVar1 & 0xdf;
  bVar1 = DAT_EXTMEM_c65b;
  DAT_EXTMEM_c65b = bVar1 & 0xdf | 0x20;
  bVar1 = DAT_EXTMEM_c62d;
  DAT_EXTMEM_c62d = bVar1 & 0xe0 | 7;
  bVar1 = DAT_EXTMEM_c657;
  DAT_EXTMEM_c657 = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_c65c;
  DAT_EXTMEM_c65c = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_c632;
  DAT_EXTMEM_c632 = bVar1 & 0xe0;
  return;
}



/* FUNCTION common_51d0 | CPU 0x51d0 | body 0x051d0 | file 0x051d4
 */

void common_51d0(char param_1)

{
  DAT_EXTMEM_0b3c = 0;
  common_4011();
  DAT_INTMEM_3b = param_1;
  if (param_1 != '\0') {
    if (DAT_EXTMEM_0b58 != '\0') {
      DAT_EXTMEM_0b3c = 1;
    }
    return;
  }
  if ((DAT_EXTMEM_05b5 == '\x01') && (DAT_EXTMEM_0006 != '\0')) {
    common_53da(0,0x3a,2);
  }
  common_1c04();
  return;
}



/* FUNCTION common_5209 | CPU 0x5209 | body 0x05209 | file 0x0520d
 */

void common_5209(char param_1)

{
  char cVar1;
  byte bVar2;
  
  common_4011();
  DAT_INTMEM_3b = param_1;
  if (param_1 != '\0') {
    return;
  }
  common_1b5c();
  bVar2 = common_1c0e();
  DAT_INTMEM_3c = bVar2 & 2;
  if (DAT_INTMEM_3c == 0) {
    if (DAT_EXTMEM_0b5d == '\x01') {
      cVar1 = '\0';
      common_3c94();
      if (cVar1 != '\0') {
        common_53da(0,0x44,4);
      }
    }
  }
  else {
    common_559a();
  }
  common_1c04();
  return;
}



/* FUNCTION common_5242 | CPU 0x5242 | body 0x05242 | file 0x05246
 */

byte common_5242(void)

{
  byte bVar1;
  byte bVar2;
  
  bVar2 = DAT_EXTMEM_9101;
  bVar1 = DAT_EXTMEM_9091;
  return bVar1 & 1 | (bVar2 & 0x40) >> 6;
}



/* FUNCTION common_5256 | CPU 0x5256 | body 0x05256 | file 0x0525a
 */

void common_5256(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc32;
  DAT_EXTMEM_cc32 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION common_5259 | CPU 0x5259 | body 0x05259 | file 0x0525d
 */

void common_5259(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION common_5260 | CPU 0x5260 | body 0x05260 | file 0x05264
 */

void common_5260(void)

{
  DAT_EXTMEM_0b62 = 1;
  DAT_EXTMEM_0b12 = 1;
  return;
}



/* FUNCTION common_5265 | CPU 0x5265 | body 0x05265 | file 0x05269
 */

void common_5265(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_0b12 = param_1;
  return;
}



/* FUNCTION common_526e | CPU 0x526e | body 0x0526e | file 0x05272
 */

byte common_526e(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_92f7;
  return bVar1 >> 4;
}



/* FUNCTION common_5279 | CPU 0x5279 | body 0x05279 | file 0x0527d
 */

void common_5279(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  char *pcVar4;
  
  pcVar4 = (char *)&DAT_EXTMEM_0b3a;
  if (DAT_EXTMEM_0b3a < 0x20) {
    bVar3 = DAT_EXTMEM_0b3a;
    common_32ae(DAT_EXTMEM_0b3a - 0x20,DAT_EXTMEM_0b3a);
    *pcVar4 = '\0';
    common_32bb(bVar3 + 0xc);
    cVar2 = *pcVar4;
    common_3338(bVar3 + 0x2f);
    cVar1 = *pcVar4;
    common_32b9();
    *pcVar4 = cVar2;
    common_3338(cVar2 + '/');
    *pcVar4 = cVar1;
    if (BANK1_R5 == BANK0_R7) {
      BANK1_R5 = BANK0_R7;
    }
  }
  return;
}



/* FUNCTION common_52b0 | CPU 0x52b0 | body 0x052b0 | file 0x052b4
 */

void common_52b0(void)

{
  byte bVar1;
  
  common_3220();
  DAT_INTMEM_6b = DAT_EXTMEM_9126;
  DAT_INTMEM_6c = DAT_EXTMEM_9125;
  DAT_INTMEM_6d = DAT_EXTMEM_9124;
  DAT_INTMEM_6e = DAT_EXTMEM_9123;
  bVar1 = DAT_EXTMEM_9127;
  DAT_EXTMEM_0b38 = bVar1 & 0x80;
  bVar1 = DAT_EXTMEM_9128;
  DAT_EXTMEM_0b39 = bVar1 & 0xf;
  common_4ebd();
  return;
}



/* FUNCTION common_533c | CPU 0x533c | body 0x0533c | file 0x05340
 */

void common_533c(byte param_1)

{
  char cVar1;
  byte *pbVar2;
  
  cVar1 = 'e';
  DAT_INTMEM_65 = 3;
  pbVar2 = &DAT_EXTMEM_0878;
  common_15c3(DAT_EXTMEM_0864);
  *(byte *)(cVar1 + -1) = *pbVar2 + 1;
  *(bool *)(cVar1 + -2) = 0xfe < *pbVar2;
  common_0e08(0,0xb220,0,0,0,param_1 | 8);
  call_bank0_e85c();
  return;
}



/* FUNCTION common_5365 | CPU 0x5365 | body 0x05365 | file 0x05369
 */

void common_5365(byte param_1)

{
  char cVar1;
  
  cVar1 = '7';
  if (param_1 >> 4 < 10) {
    cVar1 = '0';
  }
  DAT_EXTMEM_c001 = cVar1 + (param_1 >> 4);
  cVar1 = '7';
  if ((param_1 & 0xf) < 10) {
    cVar1 = '0';
  }
  DAT_EXTMEM_c001 = cVar1 + (param_1 & 0xf);
  return;
}



/* FUNCTION common_538d | CPU 0x538d | body 0x0538d | file 0x05391
 */

void common_538d(void)

{
  char cVar1;
  char cVar2;
  
  cVar1 = DAT_EXTMEM_9119;
  cVar2 = DAT_EXTMEM_911a;
  if ((((cVar2 == '\x1f' && cVar1 == '\0') && (cVar1 = DAT_EXTMEM_911b, cVar1 == 'U')) &&
      (cVar1 = DAT_EXTMEM_911c, cVar1 == 'S')) &&
     ((cVar1 = DAT_EXTMEM_911d, cVar1 == 'B' && (cVar1 = DAT_EXTMEM_911e, cVar1 == 'C')))) {
    return;
  }
  return;
}



/* FUNCTION common_53b4 | CPU 0x53b4 | body 0x053b4 | file 0x053b8
 */

void common_53b4(undefined1 param_1,undefined1 param_2)

{
  char in_PSW;
  
  common_327e();
  common_3307();
  if (in_PSW < '\0') {
    common_0dbb(9);
  }
  else {
    param_2 = common_327e();
  }
  DAT_EXTMEM_9007 = param_1;
  DAT_EXTMEM_9008 = param_2;
  DAT_EXTMEM_9093 = 8;
  DAT_EXTMEM_9094 = 2;
  return;
}



/* FUNCTION common_53da | CPU 0x53da | body 0x053da | file 0x053de
 */

void common_53da(undefined1 param_1,undefined1 param_2,undefined1 param_3)

{
  byte bVar1;
  
  DAT_EXTMEM_0b58 = 1;
  bVar1 = DAT_EXTMEM_9000;
  DAT_EXTMEM_0203 = param_3;
  DAT_EXTMEM_020d = param_2;
  DAT_EXTMEM_020e = param_1;
  if ((bVar1 & 1) != 1) {
    DAT_EXTMEM_d80c = 1;
    common_1c04();
  }
  return;
}



/* FUNCTION common_53fe | CPU 0x53fe | body 0x053fe | file 0x05402
 */

void common_53fe(char param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  
  if ((param_1 == '\0') && (puVar3 = &DAT_EXTMEM_ce5c, bVar1 = DAT_EXTMEM_ce5c, (bVar1 & 1) != 0)) {
    uVar2 = common_174c();
  }
  else {
    if ((param_1 != '\x10') ||
       (puVar3 = &DAT_EXTMEM_ce5c, bVar1 = DAT_EXTMEM_ce5c, (bVar1 >> 1 & 1) == 0)) {
      return;
    }
    uVar2 = common_1756();
  }
  *puVar3 = uVar2;
  return;
}



/* FUNCTION common_5422 | CPU 0x5422 | body 0x05422 | file 0x05426
 */

void common_5422(void)

{
  if (DAT_INTMEM_6a != '\x05') {
    common_3203();
    common_32a7();
    return;
  }
  DAT_EXTMEM_90e3 = 2;
  if (cEXTMEM0003 != '\0') {
    common_45f9();
  }
  common_5565();
  return;
}



/* FUNCTION common_5442 | CPU 0x5442 | body 0x05442 | file 0x05446
 */

void common_5442(byte param_1)

{
  byte bVar1;
  char *pcVar2;
  
  pcVar2 = &DAT_EXTMEM_ce5f;
  bVar1 = DAT_EXTMEM_ce5f;
  if ((bVar1 & (&DAT_CODE_5cc8)[param_1]) == 0) {
    return;
  }
  common_16f3(param_1);
  *pcVar2 = param_1 + 2;
  *pcVar2 = param_1 + 3;
  return;
}



/* FUNCTION common_5461 | CPU 0x5461 | body 0x05461 | file 0x05465
 */

void common_5461(void)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  
  common_4d6a();
  bVar1 = DAT_EXTMEM_e795;
  bVar2 = DAT_EXTMEM_e795;
  bVar3 = DAT_EXTMEM_e795;
  call_bank0_d672(bVar3 & 0x20,bVar2 & 2,bVar1 & 1);
  DAT_EXTMEM_07f6 = 1;
  return;
}



/* FUNCTION common_547d | CPU 0x547d | body 0x0547d | file 0x05481
 */

void common_547d(char param_1)

{
  byte bVar1;
  char cVar2;
  
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    cVar2 = common_3363();
    if (cVar2 == '\x01') {
      if (param_1 != '\0') {
        DAT_EXTMEM_91d0 = 8;
        return;
      }
      DAT_EXTMEM_91d0 = 0x10;
    }
  }
  return;
}



/* FUNCTION common_5499 | CPU 0x5499 | body 0x05499 | file 0x0549d
 */

void common_5499(byte param_1)

{
  char cVar1;
  
  DAT_EXTMEM_ce95 = param_1 >> 1;
  cVar1 = DAT_EXTMEM_ce65;
  if (cVar1 == BANK0_R6) {
    DAT_EXTMEM_ce6e = param_1;
    DAT_EXTMEM_ce6e = param_1 + 1;
    return;
  }
  return;
}



/* FUNCTION common_54b5 | CPU 0x54b5 | body 0x054b5 | file 0x054b9
 */

void common_54b5(char param_1)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  pbVar3 = (byte *)&DAT_EXTMEM_05ce;
  cVar1 = DAT_EXTMEM_05ce;
  common_172c(DAT_EXTMEM_05ce);
  DAT_INTMEM_4e = *pbVar3;
  bVar2 = DAT_INTMEM_4e + param_1 & 0x1f;
  common_172e(cVar1 + -0x40);
  *pbVar3 = bVar2;
  return;
}



/* FUNCTION common_54cf | CPU 0x54cf | body 0x054cf | file 0x054d3
 */

void common_54cf(byte param_1)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ce5d;
  if ((bVar1 & (&DAT_CODE_5ce8)[param_1]) == 0) {
    return;
  }
  common_17f2(param_1);
  common_164a();
  return;
}



/* FUNCTION common_54e9 | CPU 0x54e9 | body 0x054e9 | file 0x054ed
 */

void common_54e9(void)

{
  char cVar1;
  
  while( true ) {
    cVar1 = common_0c0b();
    if (cVar1 == '\0') break;
    DAT_EXTMEM_c001 = cVar1;
  }
  return;
}



/* FUNCTION common_5503 | CPU 0x5503 | body 0x05503 | file 0x05507
 */

void common_5503(void)

{
  common_5279();
  if (DAT_EXTMEM_000a < 2) {
    DAT_EXTMEM_000a = 0;
    common_5565();
    return;
  }
  DAT_EXTMEM_000a = DAT_EXTMEM_000a - 1;
  return;
}



/* FUNCTION common_551c | CPU 0x551c | body 0x0551c | file 0x05520
 */

void common_551c(void)

{
  DAT_EXTMEM_d808 = DAT_INTMEM_72;
  DAT_EXTMEM_d809 = DAT_INTMEM_71;
  DAT_EXTMEM_d80a = DAT_INTMEM_70;
  DAT_EXTMEM_d80b = DAT_INTMEM_6f;
  return;
}



/* FUNCTION common_5530 | CPU 0x5530 | body 0x05530 | file 0x05534
 */

void common_5530(void)

{
  DAT_EXTMEM_c51a = 0xff;
  DAT_EXTMEM_012b = DAT_EXTMEM_012b + 1 & 0x1f;
  call_bank0_e577(DAT_EXTMEM_012b);
  return;
}



/* FUNCTION common_5542 | CPU 0x5542 | body 0x05542 | file 0x05546
 */

undefined1 common_5542(void)

{
  char cVar1;
  undefined1 uVar2;
  
  cVar1 = '(';
  common_449a();
  if (cVar1 == '\0') {
    uVar2 = common_1d29();
    return uVar2;
  }
  return DAT_EXTMEM_0214;
}



/* FUNCTION common_5565 | CPU 0x5565 | body 0x05565 | file 0x05569
 */

void common_5565(void)

{
  DAT_EXTMEM_0b7f = 0;
  DAT_INTMEM_6a = 0;
  DAT_EXTMEM_09a4 = 0;
  call_bank0_d784();
  return;
}



/* FUNCTION common_5574 | CPU 0x5574 | body 0x05574 | file 0x05578
 */

void common_5574(void)

{
  call_bank0_e67d(0x14);
  common_176f(0xb220);
  call_bank0_e841();
  return;
}



/* FUNCTION common_5590 | CPU 0x5590 | body 0x05590 | file 0x05594
 */

void common_5590(void)

{
  if (DAT_EXTMEM_000a == '\0') {
    common_5565();
  }
  return;
}



/* FUNCTION common_559a | CPU 0x559a | body 0x0559a | file 0x0559e
 */

void common_559a(void)

{
  common_53da(0,0x24,5);
  return;
}



/* FUNCTION common_55a3 | CPU 0x55a3 | body 0x055a3 | file 0x055a7
 */

void common_55a3(void)

{
  common_3203();
  common_32a7();
  return;
}



/* FUNCTION common_55aa | CPU 0x55aa | body 0x055aa | file 0x055ae
 */

void common_55aa(void)

{
  DAT_EXTMEM_0b3d = 0;
  return;
}



/* FUNCTION common_55b0 | CPU 0x55b0 | body 0x055b0 | file 0x055b4
 */

void common_55b0(void)

{
  common_1d29();
  return;
}



