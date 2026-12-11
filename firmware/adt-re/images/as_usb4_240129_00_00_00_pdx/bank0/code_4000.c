/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION common_4011 | CPU 0x4011 | body 0x04011 | file 0x04015
 */

void common_4011(char param_1)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  char cVar5;
  
  if (DAT_EXTMEM_0b62 == '\0') {
    common_1c96(0x5ce);
    DAT_EXTMEM_0b58 = 0;
    common_1c83();
    if (cEXTMEM0002 == '\0') {
      bVar2 = DAT_EXTMEM_b480;
      if ((bVar2 & 1) != 1) {
        return;
      }
      cVar5 = common_1cc9();
      if (-1 < cVar5) goto LAB_CODE_4049;
      uVar3 = 2;
    }
    else {
      DAT_EXTMEM_0b80 = 0;
LAB_CODE_4049:
      if (DAT_EXTMEM_0b3b == '\0') {
        common_4732();
        bVar1 = param_1 != '\0';
        param_1 = '\0';
        if (bVar1) {
          return;
        }
      }
      cVar5 = common_1cc9();
      if (cVar5 == '\x04') {
        if ((DAT_EXTMEM_05b5 == DAT_EXTMEM_09a3) && (DAT_EXTMEM_0b3d == '\0')) {
          bVar2 = DAT_EXTMEM_b480;
          if ((bVar2 & 1) != 1) {
            call_bank0_e125(2);
          }
          common_377a();
          if (DAT_EXTMEM_0b3d != '\0') {
            return;
          }
        }
        return;
      }
      if ((DAT_EXTMEM_09a6 == '\0') &&
         ((call_bank0_e255(), param_1 == '\0' ||
          (*(char *)CONCAT11('\x06' - (((0x16U < (byte)(DAT_EXTMEM_05ce * '\t')) << 7) >> 7),
                             DAT_EXTMEM_05ce * '\t' - 0x17) == '\x0f')))) goto LAB_CODE_40a1;
      if ((DAT_EXTMEM_05b6 == '\0') && ((cEXTMEM0002 != '\0' || (DAT_EXTMEM_0b3b == '\0')))) {
        return;
      }
      DAT_EXTMEM_05b6 = '\0';
      uVar3 = 1;
    }
    uVar4 = 4;
  }
  else {
LAB_CODE_40a1:
    uVar3 = 0;
    uVar4 = 0x3a;
  }
  common_53da(uVar3,uVar4,2);
  return;
}



/* FUNCTION common_40da | CPU 0x40da | body 0x040da | file 0x040de
 */

void common_40da(undefined1 *param_1,undefined1 param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  char cVar7;
  byte bVar8;
  char in_PSW;
  byte *pbVar9;
  
  uVar5 = common_3371();
  *param_1 = uVar5;
  common_327e();
  common_3307();
  if (in_PSW < '\0') {
    common_0dfc(9,0,0,0,0);
  }
  else {
    common_0dbb(9);
    uVar2 = BANK0_R7;
    uVar5 = BANK0_R6;
    uVar6 = common_327e();
    uVar1 = BANK0_R6;
    BANK0_R6 = uVar5;
    BANK0_R7 = uVar2;
    common_0cee(0,0,uVar1,uVar6);
    common_0dfc(9);
    uVar5 = common_327e();
    common_0ca7(param_2,param_1 + 1,uVar5);
  }
  cVar7 = DAT_EXTMEM_0b41 - 0x10;
  if (0xf < DAT_EXTMEM_0b41) {
    DAT_EXTMEM_0b43 = DAT_EXTMEM_0b43 + 1;
    cVar7 = '\0';
    DAT_EXTMEM_0b41 = 0;
    DAT_EXTMEM_0b42 = 0;
  }
  cVar7 = common_3218(cVar7,9);
  if (cVar7 == '\0') {
    return;
  }
  if (DAT_EXTMEM_0b3e == '\x01') {
    DAT_EXTMEM_0aad = 0xf0;
  }
  else if (DAT_EXTMEM_0b3e == '\x02') {
    DAT_EXTMEM_0aad = 0xe8;
  }
  else {
    DAT_EXTMEM_0aad = 0x80;
  }
  DAT_EXTMEM_0aae = 0;
  common_0ca7(DAT_EXTMEM_0b41,&DAT_CODE_0aad,DAT_EXTMEM_0b42);
  pbVar9 = &DAT_EXTMEM_0b43;
  bVar3 = DAT_EXTMEM_0b43;
  bVar8 = common_3371();
  *pbVar9 = bVar3 | bVar8;
  cVar4 = '\0';
  cVar7 = '\0';
  while (bVar3 = cVar7 - (((DAT_EXTMEM_0b40 < cVar4 + 1U) << 7) >> 7), bVar3 <= DAT_EXTMEM_0b3f) {
    common_3286(DAT_EXTMEM_0aae,&DAT_CODE_0aad);
    cVar4 = cVar4 + '\x01';
    if (cVar4 == '\0') {
      cVar7 = cVar7 + '\x01';
    }
  }
  common_53b4(DAT_EXTMEM_0b3f - bVar3);
  return;
}



/* FUNCTION common_41a0 | CPU 0x41a0 | body 0x041a0 | file 0x041a4
 */

void common_41a0(void)

{
  undefined1 *puVar1;
  code *pcVar2;
  char cVar3;
  char cVar4;
  undefined *puVar5;
  code *pcVar6;
  
  if (DAT_INTMEM_6a == '\t') {
    puVar5 = &UNK_CODE_09a4;
    DAT_EXTMEM_09a4 = 1;
    cVar3 = BANK1_R5;
    cVar4 = common_1b44(BANK1_R5 + 'q',BANK1_R5);
    if (cVar4 == '\0') {
      puVar1 = &BANK1_R5;
      cVar3 = BANK1_R5;
      common_1b67(BANK1_R5);
      *puVar5 = 0x60;
      common_1c4c(cVar3 + '\f');
      *puVar1 = *puVar5;
    }
    else {
      common_1b69(cVar3 + '\b');
      *puVar5 = 0xe0;
    }
  }
  else {
    if (DAT_INTMEM_6a != '\n') {
      if (DAT_INTMEM_6a == '\x01') {
        common_547d(1);
        common_1d35();
        return;
      }
      if (DAT_INTMEM_6a == '\x02') {
        common_547d(0);
        common_1d40();
        return;
      }
      if (DAT_INTMEM_6a == '\x03') {
        call_bank0_e577(DAT_EXTMEM_05c0);
      }
      else {
        if (DAT_INTMEM_6a == '\b') {
          common_547d(1);
          common_53b4();
          return;
        }
        if (DAT_INTMEM_6a == '\x05') {
          if (DAT_EXTMEM_0052 != '\0') {
            common_0206(DAT_EXTMEM_0052,BANK1_R5);
            return;
          }
          common_0206(0,BANK1_R5);
          if (cEXTMEM0003 != '\0') {
            common_45f9();
            return;
          }
        }
      }
      return;
    }
    pcVar6 = common_0b58 + 5;
    DAT_EXTMEM_0b5d = 1;
    cVar3 = BANK1_R5;
    cVar4 = common_1b44(BANK1_R5 + 'q',BANK1_R5);
    if (cVar4 == '\0') {
      pcVar2 = (code *)&BANK1_R5;
      cVar3 = BANK1_R5;
      common_1b67(BANK1_R5);
      *pcVar6 = (code)0x74;
      common_1c4c(cVar3 + '\f');
      *pcVar2 = *pcVar6;
    }
    else {
      common_1b69(cVar3 + '\b');
      *pcVar6 = (code)0xf4;
    }
  }
  common_1d56();
  return;
}



/* FUNCTION common_4264 | CPU 0x4264 | body 0x04264 | file 0x04268
 */

void common_4264(undefined1 param_1)

{
  char cVar1;
  byte *pbVar2;
  undefined1 *puVar3;
  
  puVar3 = &DAT_EXTMEM_0ab3;
  DAT_EXTMEM_0ab3 = param_1;
  cVar1 = common_1b5c();
  common_1bfc(cVar1 + '\x06');
  DAT_INTMEM_3a = *puVar3;
  DAT_INTMEM_3b = puVar3[1];
  DAT_EXTMEM_0052 = DAT_EXTMEM_0052 | 0x10;
  cVar1 = common_1b5c();
  DAT_EXTMEM_0053 = common_1c10(cVar1 + '\x04');
  DAT_EXTMEM_0054 = 0;
  for (pbVar2 = BYTE_ARRAY_CODE_4293; (*pbVar2 != 0 || (pbVar2[1] != 0)); pbVar2 = pbVar2 + 3) {
    if (pbVar2[2] == DAT_EXTMEM_0053) goto LAB_CODE_0e42;
  }
  pbVar2 = pbVar2 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar2)();
  return;
}



/* FUNCTION common_4326 | CPU 0x4326 | body 0x04326 | file 0x0432a
 */

char common_4326(byte param_1,char param_2)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 *puVar4;
  
  DAT_EXTMEM_0b41 = 0;
  DAT_EXTMEM_0b42 = 0;
  DAT_EXTMEM_0b43 = 0;
  DAT_EXTMEM_0abe = param_2;
  DAT_EXTMEM_0b3e = param_2;
  cVar2 = common_3363();
  if (cVar2 == '\x01') {
    DAT_EXTMEM_0b3f = 2;
  }
  else {
    if (cVar2 != '\x02') {
      DAT_EXTMEM_0b3f = 0;
      DAT_EXTMEM_0b40 = 0x40;
      goto LAB_CODE_435e;
    }
    DAT_EXTMEM_0b3f = 4;
  }
  DAT_EXTMEM_0b40 = 0;
LAB_CODE_435e:
  common_0dbb(9);
  common_0dd3(0x6b);
  cVar2 = '\0';
  common_0d65();
  if (cVar2 < '\0') {
    common_0dbb(0x6b);
    uVar1 = 9;
  }
  else {
    common_0dd3(9);
    uVar1 = BANK0_R0;
    common_0dbb(0x6b);
    BANK0_R0 = uVar1;
    common_0cee();
    uVar1 = 0x6f;
  }
  common_0dfc(uVar1);
  cVar2 = '\0';
  if (DAT_EXTMEM_0abe != '\0') {
    if (DAT_EXTMEM_0abe == '\x02') {
      DAT_EXTMEM_0ac1 = 0xe8;
      DAT_EXTMEM_0ac2 = 0;
    }
    else {
      DAT_EXTMEM_0ac1 = 0xf0;
      puVar4 = &DAT_EXTMEM_0ac2;
      DAT_EXTMEM_0ac2 = 0;
      uVar1 = common_3371();
      *puVar4 = uVar1;
    }
    DAT_EXTMEM_0abf = 0;
    DAT_EXTMEM_0ac0 = 0;
    while( true ) {
      bVar3 = common_327e();
      param_1 = param_1 - (((DAT_EXTMEM_0ac0 < bVar3) << 7) >> 7);
      cVar2 = DAT_EXTMEM_0abf - param_1;
      if (param_1 <= DAT_EXTMEM_0abf) break;
      param_1 = DAT_EXTMEM_0abf;
      common_3286(DAT_EXTMEM_0ac2,&UNK_CODE_0ac1,DAT_EXTMEM_0ac0);
      common_0ca7(0,&UNK_CODE_0abf,1);
    }
  }
  return cVar2;
}



/* FUNCTION common_43e1 | CPU 0x43e1 | body 0x043e1 | file 0x043e5
 */

void common_43e1(void)

{
  char cVar1;
  undefined1 *puVar2;
  byte bVar3;
  byte *pbVar4;
  byte bVar5;
  byte bVar6;
  byte *pbVar7;
  byte *pbVar8;
  
  puVar2 = (undefined1 *)0xff;
  do {
    *puVar2 = 0;
    puVar2 = puVar2 + -1;
  } while (puVar2 != (undefined1 *)0x0);
  SP = 0x72;
  common_030a();
  pbVar7 = &DAT_CODE_062f;
  while( true ) {
    bVar3 = 1;
    bVar5 = *pbVar7;
    if (bVar5 == 0) break;
    bVar6 = bVar5 & 0x3f;
    pbVar8 = pbVar7 + 1;
    if (bVar6 >> 5 != 0) {
      bVar3 = bVar5 & 0x1f;
      bVar6 = pbVar7[1];
      pbVar8 = pbVar7 + 2;
      if (bVar6 != 0) {
        bVar3 = bVar3 + 1;
      }
    }
    pbVar7 = pbVar8;
    if ((bVar5 & 0xe0) == 0xe0) {
      pbVar7 = pbVar7 + 3;
      do {
        do {
          common_0c29(*pbVar7);
          pbVar7 = pbVar7 + 1;
          bVar6 = bVar6 - 1;
        } while (bVar6 != 0);
        bVar3 = bVar3 - 1;
      } while (bVar3 != 0);
    }
    else {
      cVar1 = CARRY1(bVar5 & 0xc0,bVar5 & 0xc0) << 7;
      if ((bVar5 & 0x40) == 0) {
        pbVar4 = (byte *)*pbVar7;
        pbVar7 = pbVar7 + 1;
        do {
          bVar3 = *pbVar7;
          pbVar7 = pbVar7 + 1;
          if (cVar1 < '\0') {
            *(byte *)ZEXT12(pbVar4) = bVar3;
          }
          else {
            *pbVar4 = bVar3;
          }
          pbVar4 = pbVar4 + '\x01';
          bVar6 = bVar6 - 1;
        } while (bVar6 != 0);
      }
      else if (cVar1 < '\0') {
        do {
          bVar3 = *pbVar7;
          pbVar7 = pbVar7 + 1;
          pbVar4 = (byte *)((bVar3 & 0x7f) >> 3 | 0x20);
          bVar5 = *(byte *)((ushort)((bVar3 & 7) + 0xc) + 0x4405);
          if ((char)bVar3 < '\0') {
            bVar5 = bVar5 | *pbVar4;
          }
          else {
            bVar5 = ~bVar5 & *pbVar4;
          }
          *pbVar4 = bVar5;
          bVar6 = bVar6 - 1;
        } while (bVar6 != 0);
      }
      else {
        pbVar8 = *(byte **)pbVar7;
        pbVar7 = pbVar7 + 2;
        do {
          do {
            bVar5 = *pbVar7;
            pbVar7 = pbVar7 + 1;
            *pbVar8 = bVar5;
            pbVar8 = pbVar8 + 1;
            bVar6 = bVar6 - 1;
          } while (bVar6 != 0);
          bVar3 = bVar3 - 1;
        } while (bVar3 != 0);
      }
    }
  }
  common_1fe7();
  return;
}



/* FUNCTION common_449a | CPU 0x449a | body 0x0449a | file 0x0449e
 */

void common_449a(byte param_1)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  
  DAT_EXTMEM_0abd = param_1;
  if (((param_1 & 1) != 0) && (common_4011(), param_1 != 0)) {
    DAT_EXTMEM_0214 = param_1;
    return;
  }
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    if ((DAT_EXTMEM_0abd >> 1 & 1) == 0) {
      if ((DAT_EXTMEM_0abd >> 2 & 1) == 0) {
        if ((DAT_EXTMEM_0abd >> 3 & 1) == 0) {
          if ((DAT_EXTMEM_0abd >> 4 & 1) == 0) goto LAB_CODE_450e;
          common_1b5c();
          common_1bfc();
          uVar2 = common_0dc7();
        }
        else {
          common_1b5c();
          common_1bfc();
          uVar2 = common_0dc7();
        }
      }
      else {
        common_1b5c();
        common_1bfc();
        uVar2 = 0;
      }
    }
    else {
      common_1b5c();
      common_1c10();
      uVar2 = 0;
    }
    common_0dfc(uVar2,0x6b);
  }
LAB_CODE_450e:
  if ((DAT_EXTMEM_0abd >> 5 & 1) != 0) {
    common_0dd3(0x6b,0,0,0,0);
    cVar3 = common_0d65();
    if (cVar3 == '\0') {
      DAT_EXTMEM_0214 = 5;
      return;
    }
  }
  if ((DAT_EXTMEM_0abd >> 6 & 1) != 0) {
    common_0dd3(0x6b,0,0,0x40,0);
    cVar3 = -0x80;
    common_0d65();
    if (-1 < cVar3) {
      common_559a();
      DAT_EXTMEM_0214 = 5;
      return;
    }
  }
  return;
}



/* FUNCTION common_454d | CPU 0x454d | body 0x0454d | file 0x04551
 */

undefined1 common_454d(undefined1 param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  
  uVar9 = BANK0_R7;
  uVar8 = BANK0_R6;
  uVar7 = BANK0_R5;
  uVar6 = BANK0_R4;
  uVar5 = BANK0_R3;
  uVar4 = BANK0_R2;
  uVar3 = BANK0_R1;
  uVar2 = BANK0_R0;
  bVar1 = DAT_EXTMEM_c806;
  if ((bVar1 & 1) != 0) {
    call_bank0_a7f0();
  }
  bVar1 = DAT_EXTMEM_cc33;
  if ((bVar1 >> 2 & 1) != 0) {
    DAT_EXTMEM_cc33 = 4;
    call_bank0_c8a3();
  }
  bVar1 = DAT_EXTMEM_c80a;
  if ((bVar1 >> 6 & 1) != 0) {
    call_bank0_afc2();
  }
  if ((DAT_EXTMEM_0a29 & 0x83) != 0) {
    bVar1 = DAT_EXTMEM_c80a;
    if ((bVar1 >> 5 & 1) != 0) {
      call_bank1_a074();
    }
    bVar1 = DAT_EXTMEM_c80a;
    if ((bVar1 >> 4 & 1) != 0) {
      call_bank0_c014();
    }
    bVar1 = DAT_EXTMEM_ec06;
    if ((bVar1 & 1) != 0) {
      DAT_EXTMEM_ec04 = 1;
      if ((DAT_EXTMEM_0b36 >> 5 & 1) != 0) {
        bVar1 = DAT_EXTMEM_e7e3;
        DAT_EXTMEM_e7e3 = bVar1 & 0xbf;
        bVar1 = DAT_EXTMEM_e7e3;
        DAT_EXTMEM_e7e3 = bVar1 & 0x7f;
      }
      call_bank1_c0db();
    }
    bVar1 = DAT_EXTMEM_c80a;
    if ((bVar1 & 0xf) != 0) {
      call_bank1_e8d7();
    }
  }
  bVar1 = DAT_EXTMEM_c806;
  if ((bVar1 >> 4 & 1) != 0) {
    call_bank1_ef30();
  }
  BANK0_R7 = uVar9;
  BANK0_R6 = uVar8;
  BANK0_R5 = uVar7;
  BANK0_R4 = uVar6;
  BANK0_R3 = uVar5;
  BANK0_R2 = uVar4;
  BANK0_R1 = uVar3;
  BANK0_R0 = uVar2;
  return param_1;
}



/* FUNCTION common_45f9 | CPU 0x45f9 | body 0x045f9 | file 0x045fd
 */

void common_45f9(void)

{
  byte bVar1;
  
  DAT_INTMEM_3a = bEXTMEM0003;
  if ((char)bEXTMEM0003 < '\0') {
    call_bank0_e736(0,0x13,5);
    call_bank0_d8ca(0);
    DAT_EXTMEM_0b80 = 1;
    call_bank0_e89d();
  }
  if ((DAT_INTMEM_3a >> 4 & 1) != 0) {
    call_bank0_e736(1,0x8f,5);
  }
  if ((DAT_INTMEM_3a >> 3 & 1) != 0) {
    common_3651(0x81);
  }
  if ((DAT_INTMEM_3a >> 1 & 1) != 0) {
    call_bank0_e4fb();
  }
  bVar1 = DAT_EXTMEM_ca06;
  DAT_EXTMEM_ca06 = bVar1 & 0xfe | (DAT_INTMEM_3a >> 5 & 1) == 0;
  if ((DAT_INTMEM_3a >> 6 & 1) != 0) {
    common_320c(0xcc31);
    do {
                    /* WARNING: Do nothing block with infinite loop */
    } while( true );
  }
  if ((DAT_INTMEM_3a >> 2 & 1) != 0) {
    DAT_EXTMEM_9300 = 4;
    DAT_EXTMEM_91d1 = 2;
    DAT_EXTMEM_9301 = 0x40;
    DAT_EXTMEM_9301 = 0x80;
    DAT_EXTMEM_91d1 = 8;
    DAT_EXTMEM_91d1 = 1;
    DAT_EXTMEM_01b6 = 0;
    common_320c(0xcc30);
    DAT_EXTMEM_09a4 = 1;
    call_bank0_928d();
    call_bank0_be18();
    call_bank0_b457();
  }
  return;
}



/* FUNCTION common_4697 | CPU 0x4697 | body 0x04697 | file 0x0469b
 */

void common_4697(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  byte *pbVar4;
  
  pbVar4 = &DAT_EXTMEM_05b7;
  DAT_EXTMEM_05b7 = 0;
  common_16b2();
  bVar2 = *pbVar4;
  if (bVar2 == 1) {
    common_1777();
    DAT_EXTMEM_ce6f = *pbVar4;
    return;
  }
  common_1777();
  bVar1 = *pbVar4;
  common_1617();
  if (1 < *pbVar4) {
    pbVar4 = (byte *)0x6e3;
    bVar1 = DAT_EXTMEM_06e3;
    bVar2 = common_1689();
  }
  uVar3 = common_17f2(bVar1);
  if (bVar2 < 3) {
    DAT_EXTMEM_ce6f = bVar1;
    DAT_EXTMEM_ce6f = bVar1 + 1;
    return;
  }
  if (bVar2 < 5) {
    bVar2 = bVar1 >> 2 & 1;
    common_1632(uVar3);
    bVar1 = 0xf0;
    if (bVar2 != 0) {
      bVar1 = 0xf;
    }
    bVar1 = *pbVar4 & bVar1;
    common_1632();
    *pbVar4 = bVar1;
    return;
  }
  if (bVar2 < 9) {
    uVar3 = 0x40;
  }
  else if (bVar2 < 0x11) {
    common_1632(bVar2 - 0x11,uVar3);
    *pbVar4 = 0;
    uVar3 = 0x3f;
  }
  else {
    common_1632(bVar2 - 0x11,uVar3);
    *pbVar4 = 0;
    common_1634(0x3f);
    *pbVar4 = 0;
    common_1634(0x3e);
    *pbVar4 = 0;
    uVar3 = 0x3d;
  }
  common_1634(uVar3);
  *pbVar4 = 0;
  return;
}



/* FUNCTION common_4732 | CPU 0x4732 | body 0x04732 | file 0x04736
 */

void common_4732(void)

{
  byte bVar1;
  char *pcVar2;
  undefined1 *puVar3;
  
  if (DAT_EXTMEM_0b62 != '\0') {
    return;
  }
  pcVar2 = &DAT_EXTMEM_0864;
  DAT_EXTMEM_0864 = DAT_EXTMEM_0866;
  common_15c0();
  DAT_EXTMEM_0abe = *pcVar2;
  if (DAT_EXTMEM_0b8c != '\0') {
    return;
  }
  bVar1 = DAT_EXTMEM_c656;
  if ((bVar1 >> 5 & 1) != 1) {
    call_bank0_e725();
    return;
  }
  if (DAT_EXTMEM_0abe == '\x10') {
    return;
  }
  if (DAT_EXTMEM_0abe == -0x80) {
    puVar3 = (undefined1 *)0xb480;
    common_1676();
    common_181c();
    call_bank0_e695();
    common_533c(0);
    common_15bc();
    *puVar3 = 3;
    call_bank0_e736(0,199,3);
    puVar3 = &DAT_EXTMEM_09a8;
    if (DAT_EXTMEM_09a8 == -2) {
      return;
    }
    common_5574();
    common_15bc();
    *puVar3 = 5;
    return;
  }
  if ((DAT_EXTMEM_0abe == -0x7f) || (DAT_EXTMEM_0abe == '\x0f')) {
    common_17ac();
    call_bank0_c76f();
    return;
  }
  return;
}



/* FUNCTION common_47bf | CPU 0x47bf | body 0x047bf | file 0x047c3
 */

void common_47bf(undefined1 *param_1,char param_2,byte param_3)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  char in_PSW;
  byte *pbVar6;
  
  DAT_EXTMEM_0aad = param_3;
  DAT_EXTMEM_0aae = param_2;
  common_1bb0();
  common_1c54();
  if (-1 < in_PSW) {
    common_1bde();
    param_1[-1] = BANK0_R6;
    *param_1 = BANK0_R7;
    common_1ca6();
  }
  common_1cfa();
  DAT_EXTMEM_06d0 = DAT_EXTMEM_0aad;
  uVar1 = 2;
  if (DAT_EXTMEM_0aae == '\x01') {
    uVar1 = 1;
  }
  common_1ae6(uVar1);
  common_1d7c();
  bVar3 = DAT_EXTMEM_c414;
  DAT_EXTMEM_c414 = bVar3 & 0x7f;
  cVar2 = DAT_EXTMEM_0171;
  if ((DAT_EXTMEM_0171 == '\0') << 7 < '\0') {
    common_1b80(DAT_EXTMEM_0171 + -1);
  }
  else {
    pbVar6 = &DAT_EXTMEM_0aad;
    bVar3 = DAT_EXTMEM_0aad + DAT_EXTMEM_0216;
    bVar4 = common_1c8f();
    *pbVar6 = bVar4 | bVar3;
  }
  pbVar6 = &DAT_EXTMEM_0aad;
  bVar3 = DAT_EXTMEM_0aad;
  bVar4 = common_1cb0();
  *pbVar6 = bVar3 | bVar4;
  cVar5 = cVar2 + -1;
  if (cVar2 != '\0') {
    common_1d72(DAT_EXTMEM_0216);
    cVar5 = common_5062();
  }
  common_1ce7(cVar5);
  if (DAT_EXTMEM_0aae == '\0') {
    call_bank0_e577(DAT_EXTMEM_0b45);
  }
  return;
}



/* FUNCTION common_484b | CPU 0x484b | body 0x0484b | file 0x0484f
 */

void common_484b(void)

{
  byte bVar1;
  byte *pbVar2;
  
  if (DAT_INTMEM_6a == '\x03') {
    if ((cEXTMEM0001 == '\x03') || (cEXTMEM0001 == '\0')) {
      if ((cEXTMEM0001 == '\x03') && (bVar1 = DAT_EXTMEM_9000, (bVar1 & 1) != 1)) {
        common_3209();
      }
LAB_CODE_48a2:
      bVar1 = DAT_EXTMEM_9000;
      if ((bVar1 & 1) == 0) {
        common_32f2();
      }
      else {
        common_336a();
        common_0206();
      }
      DAT_INTMEM_6a = 5;
      return;
    }
  }
  else if (DAT_INTMEM_6a == '\x04') {
    if ((cEXTMEM0001 == '\a') || (cEXTMEM0001 == '\0')) {
      common_5530();
      return;
    }
  }
  else if ((DAT_INTMEM_6a == '\x05') && (cEXTMEM0001 == '\x05')) {
    pbVar2 = &DAT_EXTMEM_c42a;
    common_320c();
    *pbVar2 = *pbVar2 & 0xf7 | 8;
    *pbVar2 = *pbVar2 & 0xfe;
    *pbVar2 = *pbVar2 & 0xf7;
    goto LAB_CODE_48a2;
  }
  common_3203();
  common_32a7();
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    common_320c(0x905f);
    common_320c(0x905d);
  }
  return;
}



/* FUNCTION common_48d3 | CPU 0x48d3 | body 0x048d3 | file 0x048d7
 */

void common_48d3(void)

{
  byte bVar1;
  byte *pbVar2;
  
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) == 0) {
    bVar1 = DAT_EXTMEM_ce89;
    if ((bVar1 >> 2 & 1) != 0) {
      common_5020();
    }
  }
  else {
    while( true ) {
      if (DAT_EXTMEM_0055 == '\0') {
        bVar1 = DAT_EXTMEM_cef3;
        if ((bVar1 >> 3 & 1) != 0) {
          DAT_EXTMEM_cef3 = 8;
          common_288b();
        }
        bVar1 = DAT_EXTMEM_c520;
        if ((bVar1 >> 1 & 1) != 0) {
          common_494e();
        }
        bVar1 = DAT_EXTMEM_c520;
        if ((bVar1 & 1) != 0) {
          common_3f48();
        }
      }
      if ((BANK1_R5 == '\"') || (pbVar2 = (byte *)&DAT_EXTMEM_05b7, DAT_EXTMEM_05b7 != '\0')) break;
      common_32ae(BANK1_R5);
      DAT_INTMEM_21 = *pbVar2;
      if ((DAT_INTMEM_21 < 0xc3) << 7 < '\0') {
        if (DAT_EXTMEM_000b == '\0') {
          return;
        }
        if (DAT_EXTMEM_002d != BANK1_R5) {
          return;
        }
        if (DAT_INTMEM_21 == 0xc0) {
          return;
        }
        if (DAT_INTMEM_21 == 0x88) {
          return;
        }
        DAT_EXTMEM_000b = '\0';
      }
      common_1846(0);
    }
  }
  return;
}



/* FUNCTION common_494e | CPU 0x494e | body 0x0494e | file 0x04952
 */

byte common_494e(void)

{
  undefined1 uVar1;
  byte bVar2;
  char *pcVar3;
  
  DAT_EXTMEM_09a4 = 1;
  DAT_INTMEM_39 = 0;
  do {
    bVar2 = DAT_EXTMEM_c520;
    if ((bVar2 >> 1 & 1) == 0) {
      return bVar2;
    }
    DAT_EXTMEM_05ce = 0;
    DAT_EXTMEM_05cf = 0;
    if (DAT_EXTMEM_0b3d == '\0') {
      bVar2 = DAT_EXTMEM_c51e;
      DAT_INTMEM_38 = bVar2 & 0x3f;
      common_3e68(DAT_INTMEM_38);
    }
    else {
      uVar1 = DAT_EXTMEM_c51a;
      common_4c4a(uVar1);
      bVar2 = DAT_EXTMEM_c51e;
      DAT_INTMEM_38 = bVar2 & 0x3f;
    }
    DAT_INTMEM_3a = 'u';
    pcVar3 = (char *)CONCAT11('\x01' - (((0x8e < DAT_INTMEM_38) << 7) >> 7),DAT_INTMEM_38 + 0x71);
    if (*pcVar3 != '\0') {
      DAT_INTMEM_3a = -0xb;
    }
    common_32b1();
    *pcVar3 = DAT_INTMEM_3a;
    common_3330();
    bVar2 = DAT_INTMEM_39;
    *pcVar3 = *pcVar3 + '\x01';
    DAT_EXTMEM_c51a = 0xff;
    DAT_INTMEM_39 = DAT_INTMEM_39 + 1;
  } while ((DAT_INTMEM_39 < 0x20) << 7 < '\0');
  return bVar2 - 0x1f;
}



/* FUNCTION common_49c3 | CPU 0x49c3 | body 0x049c3 | file 0x049c7
 */

void common_49c3(void)

{
  byte bVar1;
  byte *pbVar2;
  
  common_32e5(0x900b);
  common_320c(0xc42a);
  common_320c(0x900b);
  pbVar2 = &DAT_EXTMEM_c42a;
  common_32e5();
  *pbVar2 = *pbVar2 & 0xf7 | 8;
  common_334b();
  bVar1 = DAT_EXTMEM_900b;
  DAT_EXTMEM_900b = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_900b;
  DAT_EXTMEM_900b = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_900b;
  DAT_EXTMEM_900b = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xef;
  DAT_INTMEM_6a = 0;
  common_0e08(0xd800,0x55,0x53,0x42,0x53);
  DAT_EXTMEM_901a = 0xd;
  DAT_EXTMEM_c42c = 1;
  bVar1 = DAT_EXTMEM_c42d;
  DAT_EXTMEM_c42d = bVar1 & 0xfe;
  call_bank0_c2db();
  return;
}



/* FUNCTION common_4a36 | CPU 0x4a36 | body 0x04a36 | file 0x04a3a
 */

void common_4a36(byte param_1,char param_2)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  
  PROGRAM_REMAINING_HIGH = param_2;
  PROGRAM_REMAINING_LOW = param_1;
  do {
    if ((PROGRAM_REMAINING_LOW >> 1 & 1) != 0) {
      if (PROGRAM_REMAINING_HIGH == '\0') {
        bVar2 = DAT_EXTMEM_cef3;
        if ((bVar2 >> 3 & 1) != 0) {
          DAT_EXTMEM_cef3 = 8;
          return;
        }
      }
      else {
        bVar2 = DAT_EXTMEM_b294;
        if ((bVar2 >> 5 & 1) != 0) {
          DAT_EXTMEM_b294 = 0x20;
          return;
        }
        if ((DAT_EXTMEM_086b != '\0') && (bVar2 = DAT_EXTMEM_b294, (bVar2 >> 4 & 1) != 0)) {
          DAT_EXTMEM_b294 = 0x10;
          return;
        }
      }
    }
    if ((PROGRAM_REMAINING_LOW & 1) != 0) {
      if (PROGRAM_REMAINING_HIGH == '\0') {
        puVar4 = &DAT_EXTMEM_cef2;
        cVar1 = DAT_EXTMEM_cef2;
        if (cVar1 < '\0') {
          uVar3 = 0x80;
LAB_CODE_4a94:
          *puVar4 = uVar3;
          common_3ba2(0);
          return;
        }
      }
      else {
        puVar4 = &DAT_EXTMEM_b294;
        bVar2 = DAT_EXTMEM_b294;
        if ((bVar2 >> 4 & 1) != 0) {
          uVar3 = 0x10;
          goto LAB_CODE_4a94;
        }
      }
    }
    bVar2 = PROGRAM_REMAINING_LOW;
    call_bank0_da04();
    if (bVar2 != 0) {
      return;
    }
  } while( true );
}



/* FUNCTION common_4aa8 | CPU 0x4aa8 | body 0x04aa8 | file 0x04aac
 */

char common_4aa8(void)

{
  byte bVar1;
  char cVar2;
  
  DAT_INTMEM_38 = DAT_EXTMEM_c512;
  DAT_EXTMEM_c512 = 0xff;
  DAT_EXTMEM_0682 = DAT_EXTMEM_0682 + '\x01';
  if (DAT_EXTMEM_0682 == DAT_EXTMEM_009f) {
    while (DAT_EXTMEM_0682 != BANK0_R7) {
      bVar1 = DAT_EXTMEM_cef3;
      if ((bVar1 >> 3 & 1) == 0) {
        cVar2 = DAT_EXTMEM_00c2;
        call_bank0_da04();
        if (cVar2 != '\0') {
          return cVar2;
        }
      }
      else {
        DAT_EXTMEM_cef3 = 8;
        common_288b();
      }
    }
    if (DAT_EXTMEM_00e5 != '\0') {
      common_53da(3,0x47,0xb);
    }
    common_484b();
  }
  cVar2 = DAT_EXTMEM_0171 + -1;
  if (DAT_EXTMEM_0171 != '\0') {
    DAT_EXTMEM_0171 = DAT_EXTMEM_0171 + -1;
    if (DAT_EXTMEM_0b46 != '\0') {
      cVar2 = common_4fde(0,DAT_INTMEM_38);
      return cVar2;
    }
    cVar2 = common_47bf(0,DAT_INTMEM_38);
  }
  return cVar2;
}



/* FUNCTION common_4b16 | CPU 0x4b16 | body 0x04b16 | file 0x04b1a
 */

void common_4b16(char param_1,char param_2,undefined1 param_3)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  cVar1 = (BANK0_R7 < 2) << 7;
  if (cVar1 < '\0') {
    pbVar3 = &DAT_EXTMEM_c8d8;
    cVar1 = BANK0_R1;
  }
  else {
    pbVar3 = &DAT_EXTMEM_c8d6;
    cVar1 = BANK0_R7 - ('\x02' - (cVar1 >> 7));
  }
  *pbVar3 = *pbVar3 & 0xfd | cVar1 * '\x02';
  DAT_EXTMEM_c8b7 = 0;
  bVar2 = DAT_EXTMEM_c8b6;
  DAT_EXTMEM_c8b6 = bVar2 & 0xfb | 4;
  bVar2 = DAT_EXTMEM_c8b6;
  DAT_EXTMEM_c8b6 = bVar2 & 0xfe;
  bVar2 = DAT_EXTMEM_c8b6;
  DAT_EXTMEM_c8b6 = bVar2 & 0xfd;
  bVar2 = DAT_EXTMEM_c8b6;
  DAT_EXTMEM_c8b6 = bVar2 & 0x7f | 0x80;
  DAT_EXTMEM_c8b2 = param_3;
  DAT_EXTMEM_c8b3 = BANK0_R5;
  DAT_EXTMEM_c8b4 = param_1 + (-1 - (((param_2 != '\0') << 7) >> 7));
  DAT_EXTMEM_c8b5 = param_2 + -1;
  DAT_EXTMEM_c8b8 = 1;
  do {
    bVar2 = DAT_EXTMEM_c8b8;
  } while ((bVar2 & 1) == 1);
  bVar2 = DAT_EXTMEM_c8b6;
  DAT_EXTMEM_c8b6 = bVar2 & 0x7f;
  return;
}



/* FUNCTION common_4b7e | CPU 0x4b7e | body 0x04b7e | file 0x04b82
 */

void common_4b7e(void)

{
  byte bVar1;
  
  common_5461();
  call_bank0_e4e1();
  call_bank0_e004();
  common_4cb0();
  call_bank0_928d();
  call_bank0_8d62();
  call_bank0_ddc1();
  call_bank1_eedd();
  common_5256();
  bVar1 = DAT_EXTMEM_c801;
  DAT_EXTMEM_c801 = bVar1 & 0xdf | 0x20;
  DAT_EXTMEM_cc33 = 4;
  bVar1 = DAT_EXTMEM_cc34;
  DAT_EXTMEM_cc34 = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_e7fa;
  DAT_EXTMEM_e7fa = bVar1 | 0xf;
  call_bank0_e736(0,99,5);
  bVar1 = DAT_EXTMEM_e7fa;
  DAT_EXTMEM_e7fa = bVar1 & 0xf0;
  do {
    bVar1 = DAT_EXTMEM_c6b3;
  } while ((bVar1 & 0x30) == 0);
  DAT_EXTMEM_cc33 = 4;
  DAT_EXTMEM_cc33 = 2;
  call_bank0_ccca();
  DAT_EXTMEM_09a4 = 1;
  call_bank0_d02e();
  call_bank0_be18();
  return;
}



/* FUNCTION common_4be4 | CPU 0x4be4 | body 0x04be4 | file 0x04be8
 */

undefined1 common_4be4(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  
  common_1b5c();
  bVar2 = common_1c0e();
  DAT_INTMEM_3c = bVar2 & 1;
  cVar1 = '\"';
  common_449a();
  if (cVar1 != '\0') {
    return DAT_EXTMEM_0214;
  }
  if (DAT_INTMEM_3c != 0) {
    common_559a();
    uVar3 = common_1c04();
    return uVar3;
  }
  if (DAT_EXTMEM_0b58 == '\0') {
    common_1c83();
  }
  DAT_INTMEM_3b = 0;
  do {
    *(undefined1 *)CONCAT11(0x80,DAT_INTMEM_3b) =
         *(undefined1 *)CONCAT11('\x02' - (((0xfe < DAT_INTMEM_3b) << 7) >> 7),DAT_INTMEM_3b + 1);
    DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
  } while (DAT_INTMEM_3b != 0x12);
  common_0dfc(9,0,0,0,0x12);
  DAT_EXTMEM_0b58 = 0;
  uVar3 = common_4326(0);
  return uVar3;
}



/* FUNCTION common_4c4a | CPU 0x4c4a | body 0x04c4a | file 0x04c4e
 */

void common_4c4a(byte param_1)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  bVar2 = DAT_EXTMEM_c51e;
  DAT_INTMEM_3b = bVar2 & 0x3f;
  bVar2 = DAT_EXTMEM_ce88;
  DAT_EXTMEM_ce88 = bVar2 & 0xc0 | DAT_INTMEM_3b;
  do {
    bVar2 = DAT_EXTMEM_ce89;
  } while ((bVar2 & 1) == 0);
  pbVar3 = (byte *)&DAT_EXTMEM_05ce;
  cVar1 = DAT_EXTMEM_05ce;
  common_1c25();
  DAT_INTMEM_3c = *pbVar3;
  pbVar3 = &DAT_EXTMEM_ce36;
  DAT_EXTMEM_ce36 =
       *(undefined1 *)CONCAT11(-(((0xa6 < DAT_INTMEM_3b) << 7) >> 7),DAT_INTMEM_3b + 0x59);
  common_1cc1(param_1 + 0x94);
  DAT_EXTMEM_ce3a = *pbVar3 | param_1;
  bVar2 = 0;
  if (cVar1 == '\x01') {
    bVar2 = 0x40;
  }
  DAT_EXTMEM_ce01 = DAT_INTMEM_3c | bVar2;
  pbVar3 = (byte *)0xce00;
  common_1b92();
  DAT_INTMEM_3c = DAT_INTMEM_3c + 1 & 0x1f;
  call_bank0_e577(DAT_INTMEM_3c);
  common_1c21();
  *pbVar3 = DAT_INTMEM_3c;
  return;
}



/* FUNCTION common_4cb0 | CPU 0x4cb0 | body 0x04cb0 | file 0x04cb4
 */

void common_4cb0(void)

{
  byte bVar1;
  byte *pbVar2;
  
  DAT_EXTMEM_07f0 = 0x24;
  DAT_EXTMEM_07f1 = 1;
  DAT_EXTMEM_07f2 = 0x29;
  DAT_EXTMEM_07f3 = 0;
  DAT_EXTMEM_07f4 = 0;
  DAT_EXTMEM_07f5 = 0;
  bVar1 = DAT_EXTMEM_cc35;
  DAT_EXTMEM_cc35 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c801;
  DAT_EXTMEM_c801 = bVar1 & 0xef | 0x10;
  bVar1 = DAT_EXTMEM_c800;
  DAT_EXTMEM_c800 = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_ca60;
  DAT_EXTMEM_ca60 = bVar1 & 0xf8 | 6;
  bVar1 = DAT_EXTMEM_ca60;
  DAT_EXTMEM_ca60 = bVar1 & 0xf7 | 8;
  bVar1 = DAT_EXTMEM_c610;
  DAT_EXTMEM_c610 = bVar1 & 0xfe;
  common_5259(0xc800);
  pbVar2 = &DAT_EXTMEM_cc3b;
  common_5259();
  *pbVar2 = *pbVar2 & 0xfd | 2;
  call_bank0_ca31();
  call_bank1_ef08();
  call_bank1_ef02();
  return;
}



/* FUNCTION common_4d0f | CPU 0x4d0f | body 0x04d0f | file 0x04d13
 */

void common_4d0f(void)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  char *pcVar4;
  undefined1 *puVar5;
  
  pcVar4 = &DAT_EXTMEM_05ce;
  cVar2 = DAT_EXTMEM_05ce;
  common_16a1(DAT_EXTMEM_05ce);
  DAT_INTMEM_50 = *pcVar4;
  bVar3 = DAT_INTMEM_50 + 1U & 3;
  common_16a3(cVar2 + -0x48,bVar3);
  common_169c(bVar3);
  call_bank0_e547(*pcVar4);
  puVar5 = &DAT_EXTMEM_05ce;
  if (DAT_EXTMEM_05ce == '\0') {
    common_16ba();
    *puVar5 = 0;
  }
  while( true ) {
    uVar1 = 1;
    if (DAT_EXTMEM_05ce != '\0') {
      uVar1 = 4;
    }
    cVar2 = DAT_EXTMEM_05ce;
    common_4a36(uVar1);
    if (cVar2 != '\0') break;
    pcVar4 = &DAT_EXTMEM_05ce;
    if ((DAT_EXTMEM_05ce == '\0') && (common_16ba(), *pcVar4 != '\0')) {
      common_1790(DAT_INTMEM_50);
      if ((*pcVar4 == '\0') && (common_179e(DAT_INTMEM_50), *pcVar4 == '\0')) {
        return;
      }
      return;
    }
  }
  return;
}



/* FUNCTION common_4d6a | CPU 0x4d6a | body 0x04d6a | file 0x04d6e
 */

void common_4d6a(void)

{
  char cVar1;
  byte bVar2;
  undefined1 *puVar3;
  
  DAT_EXTMEM_0b27 = 0;
  DAT_EXTMEM_0b5a = 0;
  DAT_EXTMEM_0866 = 0;
  DAT_EXTMEM_0867 = 0;
  bVar2 = 0;
  cVar1 = '\0';
  do {
    common_0c29(0,bVar2 + 0x71,(cVar1 - (((0x8e < bVar2) << 7) >> 7)) + '\b',1);
    bVar2 = bVar2 + 1;
    if (bVar2 == 0) {
      cVar1 = cVar1 + '\x01';
    }
  } while ((cVar1 != '\x01') || (bVar2 != 0x32));
  DAT_EXTMEM_0b8c = 0;
  puVar3 = &DAT_EXTMEM_0b8b;
  common_5265();
  *puVar3 = 0xf;
  DAT_EXTMEM_0b62 = 0;
  DAT_EXTMEM_0ae5 = 0;
  DAT_EXTMEM_0ae6 = 0;
  DAT_EXTMEM_0ae7 = 0;
  DAT_EXTMEM_0a29 = 4;
  DAT_EXTMEM_0a2a = 4;
  DAT_EXTMEM_0a2b = 0;
  return;
}



/* FUNCTION common_4dc3 | CPU 0x4dc3 | body 0x04dc3 | file 0x04dc7
 */

void common_4dc3(void)

{
  byte bVar1;
  
  DAT_EXTMEM_05cf = DAT_EXTMEM_0b39;
  DAT_EXTMEM_05ce =
       *(undefined1 *)
        CONCAT11('\x06' - (((0x1a < DAT_EXTMEM_0b39) << 7) >> 7),DAT_EXTMEM_0b39 - 0x1b);
  bVar1 = DAT_EXTMEM_0b39;
  common_1c96();
  if (bVar1 == 0) {
    bVar1 = DAT_EXTMEM_c428;
    DAT_EXTMEM_c428 = bVar1 & 0xfc;
  }
  else {
    bVar1 = DAT_EXTMEM_c428;
    DAT_EXTMEM_c428 = bVar1 & 0xfc | 1;
  }
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 1) {
    DAT_EXTMEM_0056 = 0;
    DAT_EXTMEM_0057 = 0;
    BANK1_R5 = 0;
    DAT_EXTMEM_0108 = 1;
  }
  *(byte *)CONCAT11('\x02' - (((0xe3 < BANK1_R5) << 7) >> 7),BANK1_R5 + 0x1c) = DAT_EXTMEM_05cf;
  return;
}



/* FUNCTION common_4e6f | CPU 0x4e6f | body 0x04e6f | file 0x04e73
 */

void common_4e6f(char param_1)

{
  byte bVar1;
  
  if (DAT_INTMEM_6a != '\x01') {
    if (DAT_INTMEM_6a != '\b') goto LAB_CODE_4ea3;
    common_40da();
    if (param_1 != '\0') {
      return;
    }
  }
  if (cEXTMEM0001 != '\0') {
    if (cEXTMEM0001 != '\x03') {
LAB_CODE_4ea3:
      common_3203();
      common_32a7();
      bVar1 = DAT_EXTMEM_9000;
      if ((bVar1 & 1) != 0) {
        common_320c(0x905f);
        common_320c(0x905d);
      }
      return;
    }
    common_3209();
  }
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) == 0) {
    common_32f2();
  }
  else {
    common_336a();
    common_0206();
  }
  DAT_INTMEM_6a = 5;
  return;
}



/* FUNCTION common_4ebd | CPU 0x4ebd | body 0x04ebd | file 0x04ec1
 */

void common_4ebd(void)

{
  char cVar1;
  
  common_0e29(7,0x1b,0x91,1);
  DAT_INTMEM_6a = '\x05';
  DAT_INTMEM_6f = 0;
  DAT_INTMEM_70 = 0;
  DAT_INTMEM_71 = 0;
  DAT_INTMEM_72 = 0;
  DAT_EXTMEM_d80c = 0;
  BANK1_R1 = 0;
  BANK1_R2 = 0;
  BANK1_R3 = 0;
  BANK1_R4 = 0;
  cVar1 = common_1b5c();
  uEXTMEM0002 = common_1c10(cVar1 + '\x0f');
  common_4dc3();
  common_3892();
  if ((DAT_INTMEM_6a != '\x06') && (DAT_INTMEM_6a != '\v')) {
    common_0016();
  }
  return;
}



/* FUNCTION common_4f50 | CPU 0x4f50 | body 0x04f50 | file 0x04f54
 */

void common_4f50(void)

{
  byte bVar1;
  
  DAT_EXTMEM_0b7f = 0;
  DAT_INTMEM_6a = 0;
  common_1c1a(0xc42a);
  common_1c1a(0x900b);
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xf7 | 8;
  bVar1 = DAT_EXTMEM_920f;
  DAT_EXTMEM_920f = bVar1 & 0xef | 0x10;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_900b;
  DAT_EXTMEM_900b = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_c42a;
  DAT_EXTMEM_c42a = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_920f;
  DAT_EXTMEM_920f = bVar1 & 0xef;
  call_bank0_e5a7();
  call_bank0_c76f();
  return;
}



/* FUNCTION common_4f98 | CPU 0x4f98 | body 0x04f98 | file 0x04f9c
 */

void common_4f98(void)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  
  DAT_EXTMEM_021a = 0xa0;
  if (DAT_EXTMEM_05ce == '\x01') {
    DAT_EXTMEM_021a = 0xa8;
  }
  DAT_EXTMEM_021b = 0;
  uVar1 = DAT_EXTMEM_05cf;
  DAT_EXTMEM_0216 = common_1bd3(DAT_EXTMEM_05cf);
  puVar2 = &DAT_EXTMEM_06b7;
  common_0e14(uVar1,0x14);
  DAT_EXTMEM_0218 = *puVar2;
  DAT_EXTMEM_0219 = puVar2[1];
  DAT_EXTMEM_0217 =
       common_1bd6(DAT_EXTMEM_05cf,
                   "support.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
                  );
  return;
}



/* FUNCTION common_4fde | CPU 0x4fde | body 0x04fde | file 0x04fe2
 */

void common_4fde(char param_1,byte param_2)

{
  byte bVar1;
  char cVar2;
  undefined1 *puVar3;
  
  bVar1 = DAT_EXTMEM_ce8a;
  DAT_EXTMEM_ce8a = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_ce01;
  DAT_EXTMEM_ce01 = DAT_EXTMEM_0b45 | bVar1 & 0xc0;
  DAT_EXTMEM_ce3a = DAT_EXTMEM_06a5 | param_2;
  DAT_EXTMEM_ce00 = 3;
  do {
    puVar3 = &DAT_EXTMEM_ce00;
    cVar2 = DAT_EXTMEM_ce00;
  } while (cVar2 != '\0');
  common_1ce7();
  if (param_1 == '\0') {
    call_bank0_e577(*puVar3);
  }
  common_1bcf();
  cVar2 = common_1d72();
  if (cVar2 == '\0') {
    common_1d15();
  }
  return;
}



