/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION common_303a | CPU 0x303a | body 0x0303a | file 0x0303e
 */

void common_303a(void)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  undefined1 *puVar5;
  code *pcVar6;
  byte *pbVar7;
  
  DAT_EXTMEM_0b3b = 0;
  DAT_INTMEM_3c = BANK1_R5;
  bVar3 = DAT_EXTMEM_ce89;
  _0_1 = bVar3 >> 2 & 1;
  cVar1 = DAT_EXTMEM_ce6c;
  if (cVar1 < '\0') {
    DAT_INTMEM_3b = DAT_EXTMEM_ce3a;
    DAT_EXTMEM_ce6e = DAT_INTMEM_3b;
    cVar1 = _0_1;
    if (cVar1 == '\x01') {
      puVar5 = &DAT_EXTMEM_ce00;
      DAT_EXTMEM_ce00 = 1;
      common_1cc1();
      *puVar5 = 0;
      DAT_EXTMEM_0b5d = 1;
      *(undefined1 *)CONCAT11('\x01' - (((0x8e < DAT_INTMEM_3c) << 7) >> 7),DAT_INTMEM_3c + 0x71) =
           0;
    }
    else {
      puVar5 = &DAT_EXTMEM_05ce;
      cVar1 = DAT_EXTMEM_05ce;
      common_1c25();
      DAT_INTMEM_3a = *puVar5;
      uVar2 = 0;
      if (cVar1 == '\x01') {
        uVar2 = 0x40;
      }
      common_31ea(uVar2);
      common_1c21();
      *puVar5 = DAT_INTMEM_3a;
      DAT_EXTMEM_09a4 = 1;
    }
    *(undefined1 *)CONCAT11(-(((0xa6 < DAT_INTMEM_3c) << 7) >> 7),DAT_INTMEM_3c + 0x59) =
         DAT_INTMEM_3b;
    *(undefined1 *)CONCAT11(-(((0x83 < DAT_INTMEM_3c) << 7) >> 7),DAT_INTMEM_3c + 0x7c) = 1;
    *(undefined1 *)CONCAT11(-(((0x60 < DAT_INTMEM_3c) << 7) >> 7),DAT_INTMEM_3c + 0x9f) = 1;
    pbVar7 = &DAT_EXTMEM_0055;
    DAT_EXTMEM_0055 = 1;
    bVar3 = 0x60;
    cVar1 = _0_1;
    if (cVar1 != '\0') {
      bVar3 = 0x74;
    }
    common_1b69(DAT_INTMEM_3c + 8);
    *pbVar7 = bVar3;
    common_1c48();
    BANK1_R5 = *pbVar7;
  }
  else {
    cVar1 = '\x01';
    common_11e5();
    if (cVar1 == '\0') {
      pcVar6 = call_bank0_e7bc + 1;
      DAT_EXTMEM_05b7 = 1;
      bVar3 = common_1bc6();
      bVar4 = common_1b44();
      if (bVar4 < bVar3) {
        common_1b69(DAT_INTMEM_3c + 8);
        *pcVar6 = (code)((byte)*pcVar6 | 0x80);
      }
      else {
        common_1b69(DAT_INTMEM_3c + 8);
        *pcVar6 = (code)0xc3;
      }
      return;
    }
    pcVar6 = bank0_ce2f + 7;
    DAT_EXTMEM_ce36 = DAT_EXTMEM_05df;
    cVar1 = _0_1;
    if (cVar1 != '\x01') {
      uVar2 = 1;
      common_54b5();
      DAT_INTMEM_3a = uVar2;
    }
    common_1b78(DAT_INTMEM_3c + 0x4e);
    DAT_INTMEM_3d = *pcVar6;
    DAT_EXTMEM_ce3a = DAT_EXTMEM_06a5 | (byte)DAT_INTMEM_3d;
    cVar1 = _0_1;
    if (cVar1 == '\x01') {
      DAT_EXTMEM_ce00 = 1;
      pbVar7 = &DAT_EXTMEM_06a5;
      bVar3 = DAT_EXTMEM_06a5;
      common_1cc1((char)DAT_INTMEM_3d + 0x94);
      *pbVar7 = bVar3;
      pbVar7 = &DAT_EXTMEM_0b5d;
    }
    else {
      uVar2 = 0;
      if (DAT_EXTMEM_05ce == '\x01') {
        uVar2 = 0x40;
      }
      common_31ea(uVar2);
      pbVar7 = &DAT_EXTMEM_09a4;
    }
    *pbVar7 = 1;
    bVar3 = 0x60;
    cVar1 = _0_1;
    if (cVar1 != '\0') {
      bVar3 = 0x74;
    }
    common_1b69(DAT_INTMEM_3c + 8);
    *pbVar7 = bVar3;
    cVar1 = common_1b44(DAT_INTMEM_3c + 0x71);
    *pbVar7 = cVar1 - 1U;
    if (cVar1 - 1U == 0) {
      common_1c48();
      BANK1_R5 = *pbVar7;
      cVar1 = common_1bcf();
      common_1c7c(cVar1 + (char)DAT_INTMEM_3d);
    }
    else {
      cVar1 = common_1bcf();
      bVar3 = cVar1 + (char)DAT_INTMEM_3d & 0x1f;
      common_1b78(DAT_INTMEM_3c + 0x4e);
      *pbVar7 = bVar3;
      common_1b78(DAT_INTMEM_3c + 0x4e);
      if (*pbVar7 == 0) {
        common_1d15();
      }
      common_1b69(DAT_INTMEM_3c + 8);
      *pbVar7 = *pbVar7 | 0x80;
    }
    DAT_EXTMEM_0055 = 0;
    bVar3 = DAT_EXTMEM_ce60;
    if ((bVar3 >> 6 & 1) != 0) {
      DAT_EXTMEM_05b7 = 1;
    }
  }
  common_1d56();
  return;
}



/* FUNCTION common_31ea | CPU 0x31ea | body 0x031ea | file 0x031ee
 */

void common_31ea(byte param_1)

{
  DAT_EXTMEM_ce01 = DAT_INTMEM_3a | param_1;
  DAT_EXTMEM_ce00 = 3;
  DAT_INTMEM_3a = DAT_INTMEM_3a + 1 & 0x1f;
  call_bank0_e577(DAT_INTMEM_3a);
  return;
}



/* FUNCTION common_3203 | CPU 0x3203 | body 0x03203 | file 0x03207
 */

void common_3203(void)

{
  byte bVar1;
  
  DAT_EXTMEM_0b37 = 1;
  bVar1 = DAT_EXTMEM_9006;
  DAT_EXTMEM_9006 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION common_3209 | CPU 0x3209 | body 0x03209 | file 0x0320d
 */

void common_3209(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9006;
  DAT_EXTMEM_9006 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION common_320c | CPU 0x320c | body 0x0320c | file 0x03210
 */

void common_320c(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION common_3213 | CPU 0x3213 | body 0x03213 | file 0x03217
 */

byte common_3213(byte param_1,byte param_2,byte param_3,byte param_4)

{
  common_0dfc();
  common_0dbb(0x6b);
  return param_1 | param_2 | param_3 | param_4;
}



/* FUNCTION common_3216 | CPU 0x3216 | body 0x03216 | file 0x0321a
 */

byte common_3216(byte param_1,byte param_2,byte param_3,byte param_4)

{
  common_0dbb(0x6b);
  return param_1 | param_2 | param_3 | param_4;
}



/* FUNCTION common_3218 | CPU 0x3218 | body 0x03218 | file 0x0321c
 */

byte common_3218(byte param_1,byte param_2,byte param_3,byte param_4)

{
  common_0dbb();
  return param_1 | param_2 | param_3 | param_4;
}



/* FUNCTION common_3220 | CPU 0x3220 | body 0x03220 | file 0x03224
 */

void common_3220(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_EXTMEM_911f;
  DAT_EXTMEM_d804 = uVar1;
  uVar1 = DAT_EXTMEM_9120;
  DAT_EXTMEM_d805 = uVar1;
  uVar1 = DAT_EXTMEM_9121;
  DAT_EXTMEM_d806 = uVar1;
  uVar1 = DAT_EXTMEM_9122;
  DAT_EXTMEM_d807 = uVar1;
  return;
}



/* FUNCTION common_3241 | CPU 0x3241 | body 0x03241 | file 0x03245
 */

char common_3241(void)

{
  *(undefined1 *)CONCAT11(-(((0x3d < DAT_INTMEM_38) << 7) >> 7),DAT_INTMEM_38 - 0x3e) = 0;
  return -(((0x1a < DAT_INTMEM_38) << 7) >> 7);
}



/* FUNCTION common_3252 | CPU 0x3252 | body 0x03252 | file 0x03256
 */

char common_3252(void)

{
  char in_PSW;
  
  return -(in_PSW >> 7);
}



/* FUNCTION common_325a | CPU 0x325a | body 0x0325a | file 0x0325e
 */

undefined1 common_325a(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_EXTMEM_910d;
  uVar1 = DAT_EXTMEM_910e;
  return uVar1;
}



/* FUNCTION common_3262 | CPU 0x3262 | body 0x03262 | file 0x03266
 */

void common_3262(char param_1)

{
  undefined1 *puVar1;
  
  puVar1 = (undefined1 *)
           CONCAT11(']' - (((4U < (byte)(param_1 * '\x02')) << 7) >> 7),param_1 * '\x02' - 5);
  common_0e29(&UNK_CODE_0aae,puVar1[1],BANK0_R6,1,*puVar1);
  return;
}



/* FUNCTION common_327e | CPU 0x327e | body 0x0327e | file 0x03282
 */

undefined1 common_327e(void)

{
  return DAT_EXTMEM_0b40;
}



/* FUNCTION common_3286 | CPU 0x3286 | body 0x03286 | file 0x0328a
 */

void common_3286(byte param_1,char *param_2,char param_3,byte param_4)

{
  *(undefined1 *)CONCAT11(param_3 + -0x80,param_4) =
       *(undefined1 *)
        CONCAT11(*param_2 + (param_3 - ((CARRY1(param_1,param_4) << 7) >> 7)),param_1 + param_4);
  return;
}



/* FUNCTION common_329c | CPU 0x329c | body 0x0329c | file 0x032a0
 */

char common_329c(byte param_1)

{
  return -0x70 - (((0x69 < param_1) << 7) >> 7);
}



/* FUNCTION common_329e | CPU 0x329e | body 0x0329e | file 0x032a2
 */

char common_329e(void)

{
  char in_PSW;
  
  return -0x70 - (in_PSW >> 7);
}



/* FUNCTION common_32a7 | CPU 0x32a7 | body 0x032a7 | file 0x032ab
 */

void common_32a7(byte *param_1)

{
  *param_1 = *param_1 & 0x7f | 0x80;
  return;
}



/* FUNCTION common_32ae | CPU 0x32ae | body 0x032ae | file 0x032b2
 */

char common_32ae(byte param_1)

{
  return '\x01' - (((0xf7 < param_1) << 7) >> 7);
}



/* FUNCTION common_32b1 | CPU 0x32b1 | body 0x032b1 | file 0x032b5
 */

char common_32b1(void)

{
  char in_PSW;
  
  return '\x01' - (in_PSW >> 7);
}



/* FUNCTION common_32b9 | CPU 0x32b9 | body 0x032b9 | file 0x032bd
 */

char common_32b9(byte param_1)

{
  return -(((0xf3 < param_1) << 7) >> 7);
}



/* FUNCTION common_32bb | CPU 0x32bb | body 0x032bb | file 0x032bf
 */

char common_32bb(void)

{
  char in_PSW;
  
  return -(in_PSW >> 7);
}



/* FUNCTION common_32c3 | CPU 0x32c3 | body 0x032c3 | file 0x032c7
 */

undefined1 common_32c3(char *param_1)

{
  return *(undefined1 *)
          CONCAT11('\x06' - (((0x15U < (byte)(*param_1 * '\t')) << 7) >> 7),*param_1 * '\t' - 0x16);
}



/* FUNCTION common_32d4 | CPU 0x32d4 | body 0x032d4 | file 0x032d8
 */

void common_32d4(void)

{
  DAT_EXTMEM_0056 = DAT_EXTMEM_ceb2;
  DAT_EXTMEM_0057 = DAT_EXTMEM_ceb3;
  return;
}



/* FUNCTION common_32e5 | CPU 0x32e5 | body 0x032e5 | file 0x032e9
 */

void common_32e5(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  *param_1 = *param_1 & 0xfb | 4;
  return;
}



/* FUNCTION common_32eb | CPU 0x32eb | body 0x032eb | file 0x032ef
 */

void common_32eb(byte *param_1)

{
  *param_1 = *param_1 & 0xfb | 4;
  return;
}



/* FUNCTION common_32f2 | CPU 0x32f2 | body 0x032f2 | file 0x032f6
 */

void common_32f2(void)

{
  common_551c();
  DAT_EXTMEM_90a1 = 1;
  return;
}



/* FUNCTION common_32fc | CPU 0x32fc | body 0x032fc | file 0x03300
 */

char common_32fc(byte param_1,char param_2)

{
  return param_2 - (((0xf7 < param_1) << 7) >> 7);
}



/* FUNCTION common_32ff | CPU 0x32ff | body 0x032ff | file 0x03303
 */

char common_32ff(char param_1)

{
  char in_PSW;
  
  return param_1 - (in_PSW >> 7);
}



/* FUNCTION common_3307 | CPU 0x3307 | body 0x03307 | file 0x0330b
 */

void common_3307(undefined1 param_1)

{
  common_0dd3(9,0,0,param_1);
  common_0d65();
  return;
}



/* FUNCTION common_3314 | CPU 0x3314 | body 0x03314 | file 0x03318
 */

void common_3314(void)

{
  DAT_EXTMEM_0054 = 10;
  DAT_EXTMEM_0052 = DAT_EXTMEM_0052 | 0x32;
  return;
}



/* FUNCTION common_3322 | CPU 0x3322 | body 0x03322 | file 0x03326
 */

void common_3322(undefined1 *param_1)

{
  byte bVar1;
  
  *param_1 = 1;
  bVar1 = DAT_EXTMEM_c509;
  DAT_EXTMEM_c509 = bVar1 & 0xfe;
  return;
}



/* FUNCTION common_3330 | CPU 0x3330 | body 0x03330 | file 0x03334
 */

char common_3330(void)

{
  char in_PSW;
  
  return '\x06' - (in_PSW >> 7);
}



/* FUNCTION common_3338 | CPU 0x3338 | body 0x03338 | file 0x0333c
 */

char common_3338(void)

{
  char in_PSW;
  
  return -(in_PSW >> 7);
}



/* FUNCTION common_3340 | CPU 0x3340 | body 0x03340 | file 0x03344
 */

void common_3340(void)

{
  DAT_EXTMEM_9093 = 2;
  DAT_EXTMEM_9094 = 0x10;
  return;
}



/* FUNCTION common_334b | CPU 0x334b | body 0x0334b | file 0x0334f
 */

void common_334b(byte *param_1)

{
  *param_1 = *param_1 & 0xef | 0x10;
  return;
}



/* FUNCTION common_3352 | CPU 0x3352 | body 0x03352 | file 0x03356
 */

undefined1 common_3352(void)

{
  return 0;
}



/* FUNCTION common_3359 | CPU 0x3359 | body 0x03359 | file 0x0335d
 */

void common_3359(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c805;
  DAT_EXTMEM_c805 = bVar1 & 0xf9 | 2;
  return;
}



/* FUNCTION common_3363 | CPU 0x3363 | body 0x03363 | file 0x03367
 */

byte common_3363(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9100;
  return bVar1 & 3;
}



/* FUNCTION common_336a | CPU 0x336a | body 0x0336a | file 0x0336e
 */

undefined1 common_336a(void)

{
  return 0;
}



/* FUNCTION common_3371 | CPU 0x3371 | body 0x03371 | file 0x03375
 */

byte common_3371(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c8d9;
  return bVar1 & 0xf8;
}



/* FUNCTION common_3378 | CPU 0x3378 | body 0x03378 | file 0x0337c
 */

void common_3378(void)

{
  common_0e20(&UNK_CODE_0aae);
  return;
}



/* FUNCTION common_337e | CPU 0x337e | body 0x0337e | file 0x03382
 */

void common_337e(byte param_1,char param_2)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  undefined1 uVar4;
  
  if (DAT_INTMEM_6a != '\x02') {
LAB_CODE_34d8:
    common_3203();
    common_32a7();
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) != 0) {
      common_320c(0x905f);
      common_320c(0x905d);
    }
    return;
  }
  if (cEXTMEM0002 != -0x1d) {
    if (cEXTMEM0002 != -7) {
      if (cEXTMEM0002 == -5) goto LAB_CODE_33e4;
      if (cEXTMEM0002 != -0x1f) goto LAB_CODE_34d8;
    }
    if (cEXTMEM0001 == '\a') {
      common_0dbb(0x6b);
      uVar2 = BANK0_R7;
      uVar4 = BANK0_R6;
      common_325a();
      common_3352();
      BANK0_R6 = uVar4;
      BANK0_R7 = uVar2;
      common_0cee();
      cVar3 = common_3213(0x6b);
      if (cVar3 == '\0') {
        common_559a();
        goto LAB_CODE_34c1;
      }
      goto LAB_CODE_34b1;
    }
    common_3359();
    call_bank0_e88c();
    if (param_2 == '\0') {
      common_53da(0,3,3);
    }
    goto LAB_CODE_34c1;
  }
LAB_CODE_33e4:
  common_0dbb(0x6b);
  uVar2 = BANK0_R7;
  uVar4 = BANK0_R6;
  common_325a();
  common_3352();
  BANK0_R6 = uVar4;
  BANK0_R7 = uVar2;
  common_0cee();
  common_0dfc(0x6b);
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    cVar3 = common_3363();
    if (cVar3 == '\x01') {
      common_325a();
      if (param_1 < 2) {
LAB_CODE_3421:
        common_0dfc(0x6b,0,0,0,0);
      }
    }
    else {
      common_325a();
      if (param_1 < 4) goto LAB_CODE_3421;
    }
  }
  cVar3 = DAT_EXTMEM_d80c;
  if (cVar3 == '\x01') {
    cVar3 = common_3216();
    if (cVar3 != '\0') goto LAB_CODE_34b1;
  }
  else {
    common_3359();
    cVar3 = '\0';
    common_0dd3(0x6f,0,DAT_EXTMEM_0005 != '\0',DAT_EXTMEM_0005 == '\0');
    common_0ce1();
    DAT_EXTMEM_0ab1 = DAT_EXTMEM_910d;
    DAT_EXTMEM_0ab2 = DAT_EXTMEM_910e;
    call_bank0_e6b6();
    if (cVar3 == '\0') {
      common_53da(0,3,3);
      cVar3 = common_3216();
      if (cVar3 != '\0') {
        uVar4 = common_325a();
        common_0dd3(0x6b,0,0,uVar4);
        common_0ce1();
        common_0dfc(0x6f);
        goto LAB_CODE_34b1;
      }
      uVar4 = common_325a();
    }
    else {
      common_0dd3(0x6f);
      uVar4 = common_325a();
      common_0ce1(0,0,uVar4);
      cVar3 = common_3213(0x6f);
      if (cVar3 != '\0') {
LAB_CODE_34b1:
        common_3340();
        return;
      }
      uVar4 = 0;
    }
    common_0dfc(0x6f,0,0,uVar4);
  }
LAB_CODE_34c1:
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



/* FUNCTION common_34f2 | CPU 0x34f2 | body 0x034f2 | file 0x034f6
 */

void common_34f2(char param_1)

{
  char cVar1;
  byte bVar2;
  char *pcVar3;
  
  if (DAT_EXTMEM_0b92 != '\0') {
    param_1 = '\x01';
    call_bank0_e125();
  }
  if (DAT_INTMEM_6a == '\0') {
    DAT_EXTMEM_0b46 = 0;
    DAT_EXTMEM_06a6 = 0;
    DAT_EXTMEM_00c2 = 0;
    DAT_EXTMEM_0682 = 0;
    DAT_EXTMEM_014e = 0;
    DAT_EXTMEM_00e5 = 0;
    DAT_EXTMEM_ce88 = 0;
    do {
      bVar2 = DAT_EXTMEM_ce89;
    } while ((bVar2 & 1) == 0);
    bVar2 = DAT_EXTMEM_ce89;
    if ((((bVar2 >> 1 & 1) == 0) && (bVar2 = DAT_EXTMEM_ce86, (bVar2 >> 4 & 1) == 0)) &&
       (DAT_EXTMEM_0b3d == '\x01')) {
      common_4dc3();
      DAT_EXTMEM_06a5 = 0;
      bVar2 = DAT_EXTMEM_ce55;
      DAT_EXTMEM_009f = bVar2;
      common_54b5();
      cVar1 = (DAT_EXTMEM_009f < DAT_EXTMEM_0b44 + 1) << 7;
      if (cVar1 < '\0') {
        DAT_INTMEM_39 = DAT_EXTMEM_009f;
        DAT_EXTMEM_0171 = '\0';
      }
      else {
        DAT_INTMEM_39 = DAT_EXTMEM_0b44;
        DAT_EXTMEM_0171 = DAT_EXTMEM_009f - (DAT_EXTMEM_0b44 - (cVar1 >> 7));
        DAT_EXTMEM_06a5 = 0x20;
      }
      DAT_EXTMEM_ce36 = 0;
      DAT_EXTMEM_012b = bVar2;
      DAT_EXTMEM_0b45 = bVar2;
      for (DAT_INTMEM_38 = 0; DAT_INTMEM_38 < DAT_INTMEM_39; DAT_INTMEM_38 = DAT_INTMEM_38 + 1) {
        common_32eb(DAT_INTMEM_38 - DAT_INTMEM_39,0xce8a);
        bVar2 = DAT_EXTMEM_ce01;
        DAT_EXTMEM_ce01 = DAT_EXTMEM_0b45 | bVar2 & 0xc0;
        pcVar3 = &DAT_EXTMEM_06b9;
        common_0e14(DAT_EXTMEM_05cf,0x14);
        DAT_INTMEM_3a = DAT_INTMEM_38 * *pcVar3;
        DAT_EXTMEM_ce3a = DAT_INTMEM_3a;
        DAT_EXTMEM_ce00 = 3;
        do {
          cVar1 = DAT_EXTMEM_ce00;
        } while (cVar1 != '\0');
        DAT_EXTMEM_0b45 = DAT_EXTMEM_0b45 + 1 & 0x1f;
        bVar2 = DAT_EXTMEM_ce89;
        if ((bVar2 >> 2 & 1) != 1) {
          call_bank0_e577(DAT_EXTMEM_0b45);
        }
      }
      DAT_EXTMEM_0b46 = 1;
      DAT_EXTMEM_0b5b = 1;
      DAT_EXTMEM_0b7f = 1;
      DAT_EXTMEM_09a4 = 1;
      DAT_EXTMEM_0b80 = 0;
      uEXTMEM0001 = 0;
      common_3220();
      DAT_EXTMEM_d80c = 0;
      DAT_INTMEM_6f = 0;
      DAT_INTMEM_70 = 0;
      DAT_INTMEM_71 = 0;
      DAT_INTMEM_72 = 0;
      bVar2 = DAT_EXTMEM_ce89;
      if ((bVar2 >> 2 & 1) == 0) {
        DAT_EXTMEM_0108 = 0x20;
        DAT_INTMEM_6a = 3;
        return;
      }
      DAT_EXTMEM_0108 = 0x30;
      DAT_INTMEM_6a = 4;
      DAT_EXTMEM_0b5d = 1;
      return;
    }
    common_538d();
    if (param_1 != '\0') {
      DAT_EXTMEM_0b5b = 1;
      common_52b0();
      return;
    }
    common_3203();
    common_32a7();
  }
  return;
}



/* FUNCTION common_3651 | CPU 0x3651 | body 0x03651 | file 0x03655
 */

void common_3651(char param_1)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  undefined *puVar6;
  
  pcVar3 = (char *)0xb62;
  DAT_EXTMEM_0ad1 = param_1;
  if (DAT_EXTMEM_0b62 == '\0') {
    common_181c();
    call_bank0_e695();
    call_bank0_e255();
    if ((param_1 != '\0') && (common_15bc(), *pcVar3 == '\x04')) {
      common_55aa();
      DAT_EXTMEM_b455 = 2;
      DAT_EXTMEM_b455 = 4;
      DAT_EXTMEM_b2d5 = 1;
      DAT_EXTMEM_b296 = 8;
      cVar2 = '\0';
      common_3c94();
      if (cVar2 != '\0') {
LAB_CODE_36e3:
        common_17ac();
        puVar5 = &DAT_EXTMEM_05b5;
        DAT_EXTMEM_05b5 = 0;
        common_15bc();
        *puVar5 = 0;
        DAT_EXTMEM_0b5b = 0;
        DAT_EXTMEM_0b5e = 0;
        return;
      }
      if (DAT_EXTMEM_0ad1 != '\0') {
        pbVar4 = &DAT_EXTMEM_0892;
        common_0e14(DAT_EXTMEM_0864,0x22);
        if ((*pbVar4 >> 2 & 1) == 0) {
          call_bank0_e67d(0x14);
          common_0e08(0xb220,0,0x46,0x40,1);
          call_bank0_e841();
          do {
            cVar2 = '\x04';
            call_bank0_e736(0,199);
            call_bank0_e43a();
            if (cVar2 == '\0') {
              bVar1 = DAT_EXTMEM_b480;
              DAT_EXTMEM_b480 = bVar1 & 0xfe;
              common_533c(3);
              do {
                bVar1 = DAT_EXTMEM_b455;
              } while ((bVar1 & 2) == 0);
              DAT_EXTMEM_b455 = 2;
              puVar5 = &DAT_EXTMEM_0ad1;
              if (DAT_EXTMEM_0ad1 == '\x03') {
                common_15bc();
                *puVar5 = 0x80;
                return;
              }
              call_bank0_dd23(0x19);
              call_bank0_e736(1,0x2b,2);
              bVar1 = DAT_EXTMEM_b2d5;
              DAT_EXTMEM_0ad2 = (bVar1 & 1) != 0;
              if ((bool)DAT_EXTMEM_0ad2) {
                DAT_EXTMEM_b2d5 = 1;
              }
              DAT_EXTMEM_b296 = 8;
              puVar5 = &DAT_EXTMEM_0ad1;
              if (DAT_EXTMEM_0ad1 == '\x01') {
                call_bank0_e4fb();
                common_15bc();
                *puVar5 = 0x82;
                return;
              }
              common_17ac();
              DAT_EXTMEM_05b5 = 0;
              puVar6 = &UNK_CODE_0ad2;
              if (DAT_EXTMEM_0ad2 == '\0') {
                call_bank0_e7d5(1);
                common_15bc();
                *puVar6 = 0xf;
                return;
              }
              common_15bc();
              *puVar6 = 0x81;
              return;
            }
            call_bank0_da04();
          } while (cVar2 == '\0');
          goto LAB_CODE_36e3;
        }
      }
    }
  }
  return;
}



/* FUNCTION common_377a | CPU 0x377a | body 0x0377a | file 0x0377e
 */

void common_377a(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  byte *pbVar4;
  
  if ((DAT_EXTMEM_06a9 != '\0') || (DAT_EXTMEM_06bd != '\0')) {
    DAT_EXTMEM_ce73 = 0x20;
    DAT_EXTMEM_ce74 = 0;
    DAT_EXTMEM_ce81 = 0xff;
    DAT_EXTMEM_ce80 = 0x7f;
    DAT_EXTMEM_ce82 = 0x3f;
    bVar2 = DAT_EXTMEM_06b2 - 9;
    bVar1 = DAT_EXTMEM_ce44;
    DAT_EXTMEM_ce44 = bVar1 & 0xf0 | bVar2;
    cVar3 = common_32c3("-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
    bVar1 = DAT_EXTMEM_ce44;
    DAT_EXTMEM_ce44 = bVar1 & 0xf | cVar3 << 4;
    bVar1 = DAT_EXTMEM_ce45;
    DAT_EXTMEM_ce45 = bVar2 | bVar1 & 0xf0;
    common_0dc7(&UNK_CODE_06ae);
    common_0e08(0xce76);
    common_0dc7(&UNK_CODE_06aa);
    DAT_EXTMEM_ce75 = bVar2;
    DAT_EXTMEM_ce70 = DAT_EXTMEM_06a8;
    if (DAT_EXTMEM_06ba != '\0') {
      common_320c(0xcef9);
    }
    DAT_EXTMEM_ce72 = 0;
    bVar1 = DAT_EXTMEM_ce83;
    DAT_EXTMEM_ce83 = bVar1 & 0xef;
    bVar1 = DAT_EXTMEM_ce83;
    DAT_EXTMEM_ce83 = bVar1 & 0xdf;
    bVar1 = DAT_EXTMEM_ce83;
    DAT_EXTMEM_ce83 = bVar1 & 0xbf;
    bVar1 = DAT_EXTMEM_ce83;
    DAT_EXTMEM_ce83 = bVar1 & 0x7f;
    if (DAT_EXTMEM_06e4 >= 2) {
      bVar1 = (DAT_EXTMEM_06c6 - ('\t' - (((DAT_EXTMEM_06e4 < 2) << 7) >> 7))) * '\x10';
      bVar2 = DAT_EXTMEM_ce45;
      DAT_EXTMEM_ce45 = bVar2 & 0xf | bVar1;
      common_32c3("c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
      bVar2 = DAT_EXTMEM_ce46;
      DAT_EXTMEM_ce46 = bVar1 | bVar2 & 0xf0;
      bVar1 = bVar1 << 4;
      bVar2 = DAT_EXTMEM_ce46;
      DAT_EXTMEM_ce46 = bVar2 & 0xf | bVar1;
      common_0dc7(
                 "microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
                 );
      common_0e08(0xce7b);
      common_0dc7(
                 "ort.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
                 );
      DAT_EXTMEM_ce7a = bVar1;
      DAT_EXTMEM_ce71 = DAT_EXTMEM_06bc;
      if (DAT_EXTMEM_06ce != '\0') {
        bVar1 = DAT_EXTMEM_cef9;
        DAT_EXTMEM_cef9 = bVar1 & 0xfd | 2;
      }
      DAT_EXTMEM_ce72 = 1;
    }
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) != 0) {
      pbVar4 = &DAT_EXTMEM_c42a;
      common_334b();
      *pbVar4 = *pbVar4 & 0xef;
    }
    DAT_EXTMEM_0b3d = 1;
  }
  return;
}



/* FUNCTION common_3892 | CPU 0x3892 | body 0x03892 | file 0x03896
 */

void common_3892(void)

{
  byte bVar1;
  undefined1 uVar2;
  byte *pbVar3;
  
  bVar1 = bEXTMEM0002;
  if (bEXTMEM0002 != 3) {
    common_1c83(0);
  }
  if (bVar1 == 0x28) {
    uVar2 = 3;
  }
  else if (bEXTMEM0002 == 0x2a) {
    uVar2 = 1;
  }
  else if (bEXTMEM0002 == 0x88) {
    uVar2 = 2;
  }
  else {
    if (bEXTMEM0002 != 0x8a) {
      for (pbVar3 = BYTE_ARRAY_CODE_38d3; (*pbVar3 != 0 || (pbVar3[1] != 0)); pbVar3 = pbVar3 + 3) {
        if (pbVar3[2] == bEXTMEM0002) goto LAB_CODE_0e42;
      }
      pbVar3 = pbVar3 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)pbVar3)();
      return;
    }
    uVar2 = 0;
  }
  common_2e6d(uVar2);
  DAT_INTMEM_6a = BANK0_R7;
  return;
}



/* FUNCTION common_39a2 | CPU 0x39a2 | body 0x039a2 | file 0x039a6
 */

void common_39a2(void)

{
  bool bVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  byte bVar5;
  char cVar6;
  byte *pbVar7;
  char *pcVar8;
  undefined1 *puVar9;
  
  DAT_EXTMEM_05b5 = 0;
  uEXTMEM0000 = 0;
  DAT_EXTMEM_05d8 = 0;
  pbVar7 = &DAT_EXTMEM_c8d8;
  common_1739();
  *pbVar7 = *pbVar7 & 0xfe;
  pbVar7 = &DAT_EXTMEM_c8d7;
  DAT_EXTMEM_c8d7 = 0;
  common_1736();
  *pbVar7 = *pbVar7 & 0xfe;
  DAT_EXTMEM_c8d5 = 0;
  pcVar8 = "b-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2";
  DAT_EXTMEM_06e4 = 0;
  bVar4 = 0;
  common_1808(0,0xa0,1);
  common_4b16(1);
  bVar3 = 0xa0;
  common_1808(0);
  common_4b16(0);
  common_1782(3);
  common_4b16(3);
  common_1782(0,2);
  common_4b16(2);
  bVar5 = 0;
  do {
    common_16a3();
    *pcVar8 = '\0';
    common_16e9();
    *pcVar8 = '\0';
    common_172e();
    *pcVar8 = '\0';
    common_16d1();
    common_16fa(0);
    *pcVar8 = '\0';
    common_1721();
    *pcVar8 = '\0';
    bVar5 = bVar5 + 1;
    cVar6 = (bVar5 < 4) << 7;
  } while (bVar5 != 4);
  common_17ba();
  while( true ) {
    bVar5 = common_1812();
    cVar2 = ((bVar5 < 0x24U - (cVar6 >> 7)) << 7) >> 7;
    bVar1 = bVar3 < (byte)-cVar2;
    cVar6 = bVar1 << 7;
    if (!bVar1) break;
    cVar6 = (0x16 < bVar4) << 7;
    common_1706(6,bVar4 - 0x17,1);
  }
  common_17ba(bVar3 + cVar2);
  while( true ) {
    bVar5 = common_1812();
    if ((byte)-(((bVar5 < 0x28U - (cVar6 >> 7)) << 7) >> 7) <= bVar3) break;
    cVar6 = (0x58 < bVar4) << 7;
    common_1706(6,bVar4 + 0xa7,1);
  }
  cVar6 = '\x04';
  puVar9 = &DAT_EXTMEM_06e5;
  do {
    *puVar9 = 0;
    puVar9 = puVar9 + 1;
    cVar6 = cVar6 + -1;
  } while (cVar6 != '\0');
  cVar6 = '\0';
  do {
    common_1632();
    *puVar9 = 0;
    cVar6 = cVar6 + '\x01';
  } while (cVar6 != '\x04');
  common_17ba();
  while (puVar9 = &DAT_EXTMEM_0ad4, DAT_EXTMEM_0ad3 < (byte)-(((DAT_EXTMEM_0ad4 < 0x20) << 7) >> 7))
  {
    common_16dd();
    *puVar9 = 0xff;
    common_170f(0,&UNK_CODE_0ad3);
  }
  DAT_EXTMEM_05b7 = 0;
  return;
}



/* FUNCTION common_3ba2 | CPU 0x3ba2 | body 0x03ba2 | file 0x03ba6
 */

void common_3ba2(char param_1)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  undefined1 *puVar5;
  byte *pbVar6;
  
  puVar5 = &DAT_EXTMEM_0ada;
  DAT_EXTMEM_0ada = param_1;
  common_16e5();
  pbVar6 = &DAT_EXTMEM_0adc;
  common_16fa(*puVar5);
  DAT_EXTMEM_0adb = *pbVar6;
  bVar3 = DAT_EXTMEM_c8d6;
  DAT_EXTMEM_c8d6 = bVar3 & 0xf7 | 8;
  bVar3 = DAT_EXTMEM_c8d6;
  DAT_EXTMEM_c8d6 = bVar3 & 0xfb;
  while( true ) {
    bVar3 = (byte)((ushort)DAT_EXTMEM_0adc * 0x10);
    if (DAT_EXTMEM_0ada == '\0') {
      bVar1 = 0;
    }
    else {
      bVar1 = 0x40;
    }
    common_0e29(0x5cb,((char)((ushort)DAT_EXTMEM_0adc * 0x10 >> 8) -
                      ((CARRY1(bVar1,bVar3) << 7) >> 7)) + -0x48,1,bVar1 + bVar3);
    bVar3 = common_15ef();
    if (DAT_EXTMEM_0adb == (bVar3 & 1)) break;
    common_1826();
    cVar4 = common_15f2();
    pbVar6 = (byte *)&DAT_EXTMEM_0ada;
    cVar2 = '\0';
    if (DAT_EXTMEM_0ada != '\0') {
      cVar2 = '\x04';
    }
    DAT_INTMEM_51 = cVar2 + cVar4;
    common_16bc();
    *pbVar6 = 1;
    common_1826();
    bVar3 = common_15f2();
    bVar3 = bVar3 >> 1 & 7;
    common_1790(DAT_INTMEM_51);
    *pbVar6 = bVar3;
    cVar2 = common_0c0b();
    bVar3 = cVar2 << 7;
    common_1826();
    bVar1 = common_15ef();
    bVar3 = bVar1 >> 1 | bVar3;
    common_179e(DAT_INTMEM_51,bVar1);
    *pbVar6 = bVar3;
    DAT_EXTMEM_0adc = DAT_EXTMEM_0adc + 1 & 3;
    call_bank0_e55f(DAT_EXTMEM_0adc);
    if (DAT_EXTMEM_0adc == 0) {
      DAT_EXTMEM_0adb = DAT_EXTMEM_0adb ^ 1;
    }
  }
  common_1736();
  pbVar6 = (byte *)&DAT_EXTMEM_0ada;
  common_16e7(DAT_EXTMEM_0ada);
  if (DAT_EXTMEM_0adc != *pbVar6) {
    pbVar6 = (byte *)&DAT_EXTMEM_0ada;
    bVar3 = DAT_EXTMEM_0adc;
    common_16e5();
    *pbVar6 = bVar3;
    pbVar6 = &DAT_EXTMEM_0adb;
    bVar3 = DAT_EXTMEM_0adb;
    common_16fb();
    *pbVar6 = bVar3;
  }
  return;
}



/* FUNCTION common_3c94 | CPU 0x3c94 | body 0x03c94 | file 0x03c98
 */

char common_3c94(char param_1,byte param_2)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  char in_PSW;
  byte bVar4;
  undefined1 *puVar5;
  
  uVar1 = 1;
  DAT_EXTMEM_0ad3 = param_2;
  common_54b5(1);
  cVar2 = common_1715(uVar1,&UNK_CODE_0ad4);
  common_165d(cVar2 + (-0x60 - (in_PSW >> 7)));
  DAT_EXTMEM_c8d7 = DAT_EXTMEM_0ad4;
  common_1742(&UNK_CODE_0ad3);
  cVar2 = common_15a7();
  common_183d(cVar2 + '\x03');
  if (DAT_EXTMEM_0ad3 == 0) {
    uVar1 = common_161f();
    bVar3 = common_15aa(uVar1);
    bVar4 = 0;
    common_0c29(uVar1,bVar3 + 4,param_1 - (((0xfb < bVar3) << 7) >> 7));
  }
  else {
    bVar4 = (DAT_EXTMEM_0ad3 < 9) << 7;
    if (DAT_EXTMEM_0ad3 == 9) {
      uVar1 = common_161f();
      bVar3 = common_15aa(uVar1);
      bVar4 = 0;
      common_15a7(uVar1,bVar3 + 4,param_1 - (((0xfb < bVar3) << 7) >> 7));
      common_1836();
      common_0c29(4);
      common_17ce();
      common_1d7c();
    }
  }
  bVar3 = DAT_EXTMEM_c8d8;
  bVar4 = bVar4 & 0xdd;
  DAT_EXTMEM_c8d8 = bVar3 & 0xfe;
  puVar5 = &DAT_EXTMEM_05ce;
  common_172c(DAT_EXTMEM_05ce);
  call_bank0_e577(*puVar5);
  DAT_EXTMEM_00e2 = '\0';
  DAT_EXTMEM_0105 = 0;
  DAT_EXTMEM_0128 = 0;
  DAT_EXTMEM_00bf = 1;
  DAT_EXTMEM_0642 = '\0';
  DAT_EXTMEM_0662 = '\0';
  DAT_EXTMEM_0ad5 = -0x80;
  while( true ) {
    uVar1 = 2;
    if (DAT_EXTMEM_05ce != '\0') {
      uVar1 = 8;
    }
    cVar2 = DAT_EXTMEM_05ce;
    common_4a36(uVar1);
    if (cVar2 != '\0') break;
    if (DAT_EXTMEM_05ce == '\0') {
      common_288b();
    }
    bVar4 = (DAT_EXTMEM_00e2 == '\0') << 7;
    if (DAT_EXTMEM_00e2 == '\x01') {
      if ((DAT_EXTMEM_0642 == '\0') && (DAT_EXTMEM_0662 == '\0')) {
        DAT_EXTMEM_0ad5 = DAT_EXTMEM_0662;
      }
LAB_CODE_3d67:
      cVar2 = common_1716(&UNK_CODE_0ad4);
      common_4b16(0,0x40,cVar2 + (-0x60 - ((char)bVar4 >> 7)),0);
      return DAT_EXTMEM_0ad5;
    }
  }
  common_17ac();
  goto LAB_CODE_3d67;
}



/* FUNCTION common_3d7f | CPU 0x3d7f | body 0x03d7f | file 0x03d83
 */

void common_3d7f(char *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  code *pcVar4;
  undefined1 *puVar5;
  
  common_1b5c();
  common_1bfa();
  cEXTMEM0002 = *param_1;
  uEXTMEM0001 = 0;
  common_4dc3();
  pcVar4 = reset_vector + 2;
  if (cEXTMEM0002 != '\0') {
    pcVar4 = (code *)&UNK_CODE_0b3b;
    DAT_EXTMEM_0b3b = 0;
  }
  if (cEXTMEM0002 == '(') {
    uVar1 = 3;
LAB_CODE_3dc5:
    common_2a97(uVar1);
  }
  else {
    pcVar4 = reset_vector + 2;
    if (cEXTMEM0002 == '*') {
      uVar1 = 1;
      goto LAB_CODE_3dc5;
    }
    pcVar4 = reset_vector + 2;
    if (cEXTMEM0002 == -0x78) {
      uVar1 = 2;
      goto LAB_CODE_3dc5;
    }
    pcVar4 = reset_vector + 2;
    if (cEXTMEM0002 == -0x76) {
      uVar1 = 0;
      goto LAB_CODE_3dc5;
    }
    if (cEXTMEM0002 != '\0') {
      if (DAT_EXTMEM_002d != BANK1_R5) {
        puVar5 = &DAT_EXTMEM_000b;
        DAT_EXTMEM_000b = 1;
        common_1b69(BANK1_R5 + '\b');
        *puVar5 = 0xc2;
        return;
      }
      DAT_EXTMEM_900c = DAT_EXTMEM_0056;
      DAT_EXTMEM_900d = DAT_EXTMEM_0057;
      DAT_EXTMEM_900e = DAT_EXTMEM_0056;
      pcVar4 = (code *)&DAT_EXTMEM_900f;
      DAT_EXTMEM_900f = DAT_EXTMEM_0057;
      common_3892();
      common_1b64();
      *pcVar4 = (code)0xc0;
      goto LAB_CODE_3e1a;
    }
    pcVar4 = (code *)0x52;
    DAT_EXTMEM_0052 = DAT_EXTMEM_0052 | 0x80;
    common_51d0();
  }
  DAT_INTMEM_6a = BANK0_R7;
LAB_CODE_3e1a:
  if (DAT_INTMEM_6a == '\v') {
    common_1b64();
    *pcVar4 = (code)0xc1;
  }
  else if (DAT_INTMEM_6a == '\f') {
    pcVar4 = call_bank0_e7bc + 1;
    DAT_EXTMEM_05b7 = 1;
    bVar2 = common_1bc6();
    bVar3 = common_1b44();
    if (bVar3 < bVar2) {
      common_1b66();
      *pcVar4 = (code)((byte)*pcVar4 | 0x80);
    }
    else {
      common_1b64(bVar3 - bVar2);
      *pcVar4 = (code)0xc3;
    }
  }
  else if (DAT_INTMEM_6a != '\x06') {
    common_41a0();
  }
  DAT_EXTMEM_0052 = 0;
  return;
}



/* FUNCTION common_3e68 | CPU 0x3e68 | body 0x03e68 | file 0x03e6c
 */

void common_3e68(char param_1,undefined1 param_2)

{
  undefined1 *puVar1;
  undefined1 uVar2;
  byte bVar3;
  char cVar4;
  char *pcVar5;
  char *pcVar6;
  byte *pbVar7;
  short sVar8;
  
  pcVar5 = "";
  DAT_EXTMEM_0aad = param_2;
  bVar3 = common_1c69(2);
  pcVar6 = &DAT_EXTMEM_0007;
  uVar2 = BANK0_R7;
  common_0e29(BANK0_R7,*pcVar5 - (((0xfe < bVar3) << 7) >> 7),1,bVar3 + 1);
  common_1bfa(uVar2);
  cEXTMEM0002 = *pcVar6;
  common_511f(cEXTMEM0002 == '*');
  common_4f98();
  if (DAT_EXTMEM_0217 != '\0') {
    common_1cb7();
    uVar2 = BANK0_R4;
    common_1be7();
    BANK0_R0 = uVar2;
    common_1b99();
    param_1 = '\x03';
    do {
      param_1 = param_1 + -1;
    } while (param_1 != '\0');
    common_1d6b();
  }
  uVar2 = 1;
  common_54b5();
  DAT_INTMEM_3b = 0;
  DAT_INTMEM_3c = uVar2;
  do {
    pbVar7 = &DAT_EXTMEM_0aad;
    bVar3 = common_1bc6();
    if (bVar3 <= DAT_INTMEM_3b) {
LAB_CODE_3f35:
      call_bank0_e577(DAT_EXTMEM_05c0);
      pcVar5 = &DAT_EXTMEM_0aad;
      common_1cf0(DAT_EXTMEM_0aad);
      *pcVar5 = *pcVar5 + '\x01';
      return;
    }
    common_1cf2();
    if (*pbVar7 == DAT_INTMEM_3b) {
      sVar8 = -0x3ae6;
      DAT_INTMEM_3d = DAT_EXTMEM_c51a;
      if (bVar3 - 1 == DAT_INTMEM_3b) {
        common_1bb0();
        puVar1 = (undefined1 *)(param_1 + '\x01');
      }
      else {
        common_1bde();
        puVar1 = &BANK3_R0;
      }
      *puVar1 = BANK0_R6;
      puVar1['\x01'] = BANK0_R7;
      common_1cfa();
      *(undefined1 *)(sVar8 + 1) = DAT_INTMEM_3d;
      *(undefined1 *)(sVar8 + 2) = 1;
      common_1c2f(DAT_INTMEM_3c);
      common_1b0a(DAT_EXTMEM_0aad);
      common_1d7c();
      goto LAB_CODE_3f35;
    }
    common_1bde();
    common_1ca6();
    cVar4 = common_1bc6();
    if (cVar4 - 1U != DAT_INTMEM_3b) {
      common_5062();
    }
    DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
  } while( true );
}



/* FUNCTION common_3f48 | CPU 0x3f48 | body 0x03f48 | file 0x03f4c
 */

void common_3f48(byte param_1)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  char *pcVar4;
  undefined1 *puVar5;
  
  do {
    pcVar4 = &DAT_EXTMEM_c516;
    bVar2 = DAT_EXTMEM_c516;
    DAT_INTMEM_38 = bVar2 & 0x3f;
    common_3330();
    DAT_INTMEM_39 = *pcVar4 + '\x01';
    *pcVar4 = DAT_INTMEM_39;
    if (*(char *)CONCAT11(-(((0x60 < DAT_INTMEM_38) << 7) >> 7),DAT_INTMEM_38 + 0x9f) ==
        DAT_INTMEM_39) {
      while (pcVar4 = (char *)CONCAT11(-(((0x3d < DAT_INTMEM_38) << 7) >> 7),DAT_INTMEM_38 - 0x3e),
            *pcVar4 != DAT_INTMEM_39) {
        bVar2 = DAT_EXTMEM_cef3;
        if (((bVar2 >> 3 & 1) == 1) ||
           ((DAT_EXTMEM_086a != '\0' && (cVar3 = DAT_EXTMEM_cef2, cVar3 < '\0')))) {
          DAT_EXTMEM_cef3 = 8;
          common_288b();
        }
        else {
          call_bank0_da04();
          bVar1 = param_1 != 0;
          param_1 = 0;
          if (bVar1) {
            return;
          }
        }
      }
      common_3252();
      if (*pcVar4 != '\0') {
        common_53da(3,0x47,0xb);
      }
      common_3252();
      if (*pcVar4 == '\0') {
        bVar2 = DAT_EXTMEM_c508;
        DAT_EXTMEM_c508 = bVar2 & 0xc0 | DAT_INTMEM_38;
        DAT_EXTMEM_0b3a = DAT_INTMEM_38;
        common_5503();
      }
      else {
        common_0206(0,DAT_INTMEM_38);
      }
      puVar5 = (undefined1 *)
               CONCAT11('\x01' - (((0x8e < DAT_INTMEM_38) << 7) >> 7),DAT_INTMEM_38 + 0x71);
      *puVar5 = 0xff;
      common_3330();
      *puVar5 = 0;
    }
    DAT_EXTMEM_06e3 = DAT_EXTMEM_c512;
    param_1 = DAT_INTMEM_38;
    common_4697();
    DAT_EXTMEM_c512 = 0xff;
    bVar2 = DAT_EXTMEM_c520;
  } while ((bVar2 & 1) != 0);
  return;
}



