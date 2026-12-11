/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank1_d009 | CPU 0xd009 | body 0x14f74 | file 0x14f78
 */

void bank1_d009(void)

{
  common_0ce1(0,0,0);
  common_0e08(&UNK_CODE_0b4f);
  return;
}



/* FUNCTION bank1_d016 | CPU 0xd016 | body 0x14f81 | file 0x14f85
 */

byte bank1_d016(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ea81;
  return bVar1 ^ 0x50;
}



/* FUNCTION bank1_d01d | CPU 0xd01d | body 0x14f88 | file 0x14f8c
 */

undefined1 bank1_d01d(void)

{
  return 0;
}



/* FUNCTION bank1_d027 | CPU 0xd027 | body 0x14f92 | file 0x14f96
 */

void bank1_d027(undefined1 param_1,char param_2)

{
  char cVar1;
  byte bVar2;
  char cVar3;
  char in_PSW;
  char cVar4;
  
  DAT_INTMEM_4e = 1;
  bank1_cfa0();
  if (in_PSW < '\0') {
    DAT_INTMEM_4d = -0x80;
  }
  else {
    DAT_INTMEM_4d = bank1_cfdb();
  }
  bank1_cfff();
  bank1_cfd1();
  DAT_EXTMEM_c8b2 = DAT_EXTMEM_0b4d + 0x70;
  DAT_EXTMEM_c8b3 = DAT_EXTMEM_0b4e;
  cVar1 = -1 - (((DAT_INTMEM_4d != '\0') << 7) >> 7);
  cVar4 = '\0';
  DAT_EXTMEM_c8b4 = cVar1;
  bank1_cf8f(DAT_INTMEM_4d + -1,0xc8b5,cVar1);
  do {
    bVar2 = DAT_EXTMEM_c8b8;
  } while ((bVar2 & 1) == 1);
  common_0ca7(0,&UNK_CODE_0b4d,DAT_INTMEM_4d);
  common_0de0(&UNK_CODE_0b4f);
  cVar1 = DAT_INTMEM_4d;
  bank1_d009();
  bVar2 = DAT_EXTMEM_0b4d ^ 2;
  if ((DAT_EXTMEM_0b4d ^ 2) == 0) {
    bVar2 = DAT_EXTMEM_0b4e;
  }
  if ((bVar2 == 0) || (cVar3 = bank1_cf75(), cVar3 == '\0')) {
    bank1_cfed(&UNK_CODE_0b53);
    DAT_EXTMEM_0ad1 = DAT_EXTMEM_0b4d;
    DAT_EXTMEM_0ad2 = DAT_EXTMEM_0b4e;
    call_bank0_db6a(param_1,param_2 - (cVar4 >> 7));
    DAT_INTMEM_4e = cVar1;
    common_0de0(&UNK_CODE_0b53);
    common_0ce1(0,0,DAT_EXTMEM_0b4d,DAT_EXTMEM_0b4e);
    common_0e08(&UNK_CODE_0b53);
    DAT_EXTMEM_0b4e = 0;
    DAT_EXTMEM_0b4d = 0;
    return;
  }
  return;
}



/* FUNCTION bank1_d0d3 | CPU 0xd0d3 | body 0x1503e | file 0x15042
 */

void bank1_d0d3(char param_1)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  undefined1 *puVar4;
  
  if (DAT_EXTMEM_09be == '\x01') {
    cVar1 = '\x12';
    bank1_abb6();
    if (cVar1 == '\0') {
      return;
    }
    if ((DAT_EXTMEM_0a1f & 1) != 0) {
      bank1_ea48();
      bVar3 = bank1_c22f();
      common_0e29(&UNK_CODE_0a18,bVar3 + 0x10,param_1 - (((0xef < bVar3) << 7) >> 7));
    }
    if ((DAT_EXTMEM_0a1f & 0x14) != 0) {
      if ((DAT_EXTMEM_0a1f >> 4 & 1) == 0) {
        uVar2 = 2;
      }
      else {
        uVar2 = 4;
      }
      bank1_e6f3(uVar2);
    }
  }
  else {
    if (DAT_EXTMEM_09be != '\x02') {
      return;
    }
    DAT_EXTMEM_0acf = '\x04';
    do {
      puVar4 = &DAT_EXTMEM_0acf;
      cVar1 = DAT_EXTMEM_0acf;
      bank1_c2a3(DAT_EXTMEM_0acf + -0x55,DAT_EXTMEM_0acf);
      common_0c29(*puVar4,cVar1,4,2);
      DAT_EXTMEM_0acf = DAT_EXTMEM_0acf + '\x01';
    } while (DAT_EXTMEM_0acf != '\f');
    bVar3 = common_0c0b(7,4,2);
    common_0c29(bVar3 | 0x80);
    cVar1 = '\x11';
    bank1_abb6();
    if (cVar1 == '\0') {
      return;
    }
  }
  if ((DAT_EXTMEM_0a1f >> 5 & 1) != 0) {
    bank1_df45(2);
  }
  return;
}



/* FUNCTION bank1_d176 | CPU 0xd176 | body 0x150e1 | file 0x150e5
 */

void bank1_d176(void)

{
  byte bVar1;
  
  bank1_9667(0x78,2);
  bank1_93a6();
  bank1_9693();
  bank1_95cf(0x60);
  bank1_9421();
  bank1_9640();
  bank1_9421();
  bank1_95aa();
  bank1_9667(0x79);
  bank1_93a6();
  bank1_9693();
  bank1_95cf(100);
  bank1_9421();
  bank1_9640();
  bank1_9421();
  bank1_95aa();
  bank1_9667(0x7a);
  bank1_93a6();
  bank1_9693();
  bank1_95cf(0x68);
  bank1_9421();
  bank1_9640();
  bank1_9421();
  bank1_95aa();
  bank1_9667(0x7b);
  bank1_93a6();
  bank1_9693();
  bank1_95cf(0x6c);
  bank1_9421();
  bank1_9640();
  bank1_9421();
  bank1_95aa();
  bank1_9601(0x78);
  bank1_93a6();
  bank1_95ef();
  bank1_93a6();
  bank1_95ef();
  bank1_93a6();
  bank1_95ef();
  bVar1 = bank1_93a6();
  common_0c29(bVar1 & 0x7f);
  bVar1 = common_0c0b(0x67);
  common_0c29(bVar1 & 0x3f | 0xc0);
  return;
}



/* FUNCTION bank1_d213 | CPU 0xd213 | body 0x1517e | file 0x15182
 */

char bank1_d213(void)

{
  return '\a' - (((0x85 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d215 | CPU 0xd215 | body 0x15180 | file 0x15184
 */

char bank1_d215(byte param_1)

{
  return '\a' - ((CARRY1(param_1,DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d21f | CPU 0xd21f | body 0x1518a | file 0x1518e
 */

char bank1_d21f(void)

{
  return '\a' - (((0x83 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d22b | CPU 0xd22b | body 0x15196 | file 0x1519a
 */

char bank1_d22b(void)

{
  return '\a' - (((0x7d < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d22d | CPU 0xd22d | body 0x15198 | file 0x1519c
 */

char bank1_d22d(void)

{
  return '\a' - (((0x7d < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d22e | CPU 0xd22e | body 0x15199 | file 0x1519d
 */

char bank1_d22e(void)

{
  return '\a' - (((0x7d < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d23a | CPU 0xd23a | body 0x151a5 | file 0x151a9
 */

undefined1 bank1_d23a(void)

{
  return DAT_EXTMEM_0819;
}



/* FUNCTION bank1_d23e | CPU 0xd23e | body 0x151a9 | file 0x151ad
 */

undefined1 bank1_d23e(byte param_1,short param_2)

{
  return *(undefined1 *)CONCAT11(8,*(undefined1 *)(param_2 + (ushort)param_1));
}



/* FUNCTION bank1_d24a | CPU 0xd24a | body 0x151b5 | file 0x151b9
 */

char bank1_d24a(void)

{
  return '\v' - (((0x88 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d24e | CPU 0xd24e | body 0x151b9 | file 0x151bd
 */

char bank1_d24e(void)

{
  char in_PSW;
  
  return '\v' - (in_PSW >> 7);
}



/* FUNCTION bank1_d256 | CPU 0xd256 | body 0x151c1 | file 0x151c5
 */

char bank1_d256(void)

{
  return '\a' - (((0x7f < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d262 | CPU 0xd262 | body 0x151cd | file 0x151d1
 */

char bank1_d262(void)

{
  return '\v' - (((0x82 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d26c | CPU 0xd26c | body 0x151d7 | file 0x151db
 */

char bank1_d26c(void)

{
  return '\a' - (((0x81 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d278 | CPU 0xd278 | body 0x151e3 | file 0x151e7
 */

undefined1 bank1_d278(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\b' - (in_PSW >> 7),param_1);
}



/* FUNCTION bank1_d288 | CPU 0xd288 | body 0x151f3 | file 0x151f7
 */

char bank1_d288(void)

{
  return '\v' - (((0x84 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_d292 | CPU 0xd292 | body 0x151fd | file 0x15201
 */

undefined1 bank1_d292(void)

{
  return DAT_INTMEM_21;
}



/* FUNCTION bank1_d299 | CPU 0xd299 | body 0x15204 | file 0x15208
 */

undefined1 bank1_d299(char param_1,undefined1 param_2)

{
  return *(undefined1 *)CONCAT11(param_1 + '\b',param_2);
}



/* FUNCTION bank1_d2a5 | CPU 0xd2a5 | body 0x15210 | file 0x15214
 */

undefined1 bank1_d2a5(void)

{
  return 1;
}



/* FUNCTION bank1_d2b0 | CPU 0xd2b0 | body 0x1521b | file 0x1521f
 */

void bank1_d2b0(byte param_1,byte param_2,byte param_3,byte param_4)

{
  byte *pbVar1;
  
  common_0dc7(&UNK_CODE_0810);
  common_0e08("       0   ");
  if (DAT_EXTMEM_0a28 != '\0') {
    bank1_b7a2();
    bank1_b730();
    return;
  }
  common_0dc7("       0   ");
  for (pbVar1 = BYTE_ARRAY_CODE_d2ce; (*pbVar1 != 0 || (pbVar1[1] != 0)); pbVar1 = pbVar1 + 6) {
    if ((pbVar1[2] == param_1) &&
       (((pbVar1[3] == param_2 && (pbVar1[4] == param_3)) && (pbVar1[5] == param_4))))
    goto LAB_CODE_0e67;
  }
  pbVar1 = pbVar1 + 2;
LAB_CODE_0e67:
                    /* WARNING: Could not recover jumptable at 0x0e71. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar1)();
  return;
}



/* FUNCTION bank1_d34b | CPU 0xd34b | body 0x152b6 | file 0x152ba
 */

void bank1_d34b(void)

{
  char cVar1;
  byte bVar2;
  
  common_0c29();
  cVar1 = '5';
  bVar2 = common_0c0b(0x35,0x12);
  common_0c29(bVar2 & 0xc0 | 3);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0x3f | 0x40);
  cVar1 = cVar1 + '\x01';
  common_0c29(9,cVar1);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xe0);
  return;
}



/* FUNCTION bank1_d34e | CPU 0xd34e | body 0x152b9 | file 0x152bd
 */

void bank1_d34e(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = '5';
  bVar2 = common_0c0b(0x35,0x12);
  common_0c29(bVar2 & 0xc0 | 3);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0x3f | 0x40);
  cVar1 = cVar1 + '\x01';
  common_0c29(9,cVar1);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xe0);
  return;
}



/* FUNCTION bank1_d375 | CPU 0xd375 | body 0x152e0 | file 0x152e4
 */

void bank1_d375(void)

{
  common_0c0b(8,0x15,2);
  return;
}



/* FUNCTION bank1_d37e | CPU 0xd37e | body 0x152e9 | file 0x152ed
 */

byte bank1_d37e(void)

{
  common_0c29();
  return DAT_EXTMEM_0a2a & 0x81;
}



/* FUNCTION bank1_d381 | CPU 0xd381 | body 0x152ec | file 0x152f0
 */

byte bank1_d381(void)

{
  return DAT_EXTMEM_0a2a & 0x81;
}



/* FUNCTION bank1_d388 | CPU 0xd388 | body 0x152f3 | file 0x152f7
 */

void bank1_d388(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  *param_1 = *param_1 & 0xfd | 2;
  return;
}



/* FUNCTION bank1_d38e | CPU 0xd38e | body 0x152f9 | file 0x152fd
 */

void bank1_d38e(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  return;
}



/* FUNCTION bank1_d395 | CPU 0xd395 | body 0x15300 | file 0x15304
 */

void bank1_d395(void)

{
  common_0c0b(0x18,0x40,2);
  return;
}



/* FUNCTION bank1_d397 | CPU 0xd397 | body 0x15302 | file 0x15306
 */

void bank1_d397(void)

{
  common_0c0b(0x40,2);
  return;
}



/* FUNCTION bank1_d39e | CPU 0xd39e | body 0x15309 | file 0x1530d
 */

void bank1_d39e(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_b402;
  DAT_EXTMEM_b402 = bVar1 & 0xfd;
  common_0c0b(0x41,0x70);
  return;
}



/* FUNCTION bank1_d3a5 | CPU 0xd3a5 | body 0x15310 | file 0x15314
 */

void bank1_d3a5(void)

{
  common_0c0b(0x41,0x70);
  return;
}



/* FUNCTION bank1_d3ac | CPU 0xd3ac | body 0x15317 | file 0x1531b
 */

void bank1_d3ac(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(4,0x71,2);
  common_0c29(bVar1 & 0xbf | 0x40);
  return;
}



/* FUNCTION bank1_d3bc | CPU 0xd3bc | body 0x15327 | file 0x1532b
 */

void bank1_d3bc(void)

{
  common_0c0b(0x43,0x12,2);
  return;
}



/* FUNCTION bank1_d3c5 | CPU 0xd3c5 | body 0x15330 | file 0x15334
 */

byte bank1_d3c5(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_b402;
  return bVar1 & 0xfe;
}



/* FUNCTION bank1_d3cc | CPU 0xd3cc | body 0x15337 | file 0x1533b
 */

void bank1_d3cc(char param_1)

{
  param_1 = param_1 + '\x01';
  common_0c29(param_1);
  common_0c0b(param_1 + -1);
  return;
}



/* FUNCTION bank1_d3cd | CPU 0xd3cd | body 0x15338 | file 0x1533c
 */

void bank1_d3cd(char param_1)

{
  common_0c29();
  common_0c0b(param_1 + -1);
  return;
}



/* FUNCTION bank1_d3d4 | CPU 0xd3d4 | body 0x1533f | file 0x15343
 */

byte bank1_d3d4(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x8d);
  return bVar1 & 0xf3 | 8;
}



/* FUNCTION bank1_d3de | CPU 0xd3de | body 0x15349 | file 0x1534d
 */

void bank1_d3de(void)

{
  return;
}



/* FUNCTION bank1_d3e5 | CPU 0xd3e5 | body 0x15350 | file 0x15354
 */

void bank1_d3e5(byte param_1)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  
  bVar2 = 0xff;
  bank1_c0b1(0xff,0xff,0xff);
  DAT_EXTMEM_0add = DAT_EXTMEM_024e;
  DAT_EXTMEM_0adc = 0;
  while( true ) {
    if (DAT_EXTMEM_0add <= DAT_EXTMEM_0adc) break;
    common_0e14(DAT_EXTMEM_0adb ^
                *(byte *)CONCAT11('\x02' - (((0xb2 < DAT_EXTMEM_0adc) << 7) >> 7),
                                  DAT_EXTMEM_0adc + 0x4d),&UNK_CODE_55b4,4);
    common_0dec();
    uVar1 = BANK0_R0;
    common_0dc7(&UNK_CODE_0ad8);
    common_0d76(8);
    BANK0_R0 = uVar1;
    common_0d58();
    bank1_c0b2();
    DAT_EXTMEM_0adc = DAT_EXTMEM_0adc + 1;
  }
  bVar3 = DAT_EXTMEM_0adc;
  bVar4 = DAT_EXTMEM_0add;
  common_0dc7(DAT_EXTMEM_0adc - DAT_EXTMEM_0add,&UNK_CODE_0ad8);
  bank1_c0b1(~param_1,~bVar2,~bVar3,~bVar4);
  DAT_EXTMEM_0249 = DAT_EXTMEM_0adb;
  DAT_EXTMEM_024a = DAT_EXTMEM_0ada;
  DAT_EXTMEM_024b = PROGRAM_REMAINING_LOW;
  DAT_EXTMEM_024c = PROGRAM_REMAINING_HIGH;
  return;
}



/* FUNCTION bank1_d477 | CPU 0xd477 | body 0x153e2 | file 0x153e6
 */

void bank1_d477(byte param_1)

{
  byte bVar1;
  
  DAT_EXTMEM_0a8c = param_1;
  if (DAT_EXTMEM_0771 == '\x01') {
    if ((param_1 & 1) != 0) {
      bank1_96a8();
      bank1_99fa();
    }
    if ((param_1 >> 1 & 1) != 0) {
      bank1_96a8();
      bank1_9887();
    }
    bVar1 = bank1_d4fc(0x43,0x22);
    if ((bVar1 & 1) != 0) {
      bVar1 = bank1_96a8();
      common_0c29(bVar1 & 0xef);
    }
    if ((param_1 >> 1 & 1) != 0) {
      bVar1 = bank1_96a8();
      common_0c29(bVar1 & 0xdf);
    }
  }
  else {
    if ((param_1 & 1) != 0) {
      bVar1 = bank1_96a8();
      common_0c29(bVar1 & 0xef);
    }
    if ((param_1 >> 1 & 1) != 0) {
      bVar1 = bank1_96a8();
      common_0c29(bVar1 & 0xdf);
    }
    bVar1 = bank1_d4fc(0x4e,0x22);
    if ((bVar1 & 1) != 0) {
      bank1_96a8();
      bank1_99fa();
    }
    if ((param_1 >> 1 & 1) != 0) {
      bank1_96a8();
      bank1_9887();
    }
  }
  call_bank0_e736(0,200,2);
  return;
}



/* FUNCTION bank1_d4fc | CPU 0xd4fc | body 0x15467 | file 0x1546b
 */

undefined1 bank1_d4fc(void)

{
  common_54e9(0xff);
  return DAT_EXTMEM_0a8c;
}



/* FUNCTION bank1_d507 | CPU 0xd507 | body 0x15472 | file 0x15476
 */

void bank1_d507(char param_1)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  char *pcVar4;
  
  common_4011();
  DAT_INTMEM_3b = param_1;
  if (param_1 != '\0') {
    return;
  }
  cVar2 = bank1_aa24();
  bank1_a9ef(cVar2 + '\x17');
  bank1_aa21(&UNK_CODE_0ab3);
  bank1_aa98();
  common_0dc7();
  common_0e08(&UNK_CODE_0ab4);
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    bank1_aa6c(0,8);
  }
  if (DAT_EXTMEM_0ab3 == '\0') {
    cVar2 = bank1_aae8(&UNK_CODE_0ab4);
    if (cVar2 != '\0') {
      common_559a();
      bank1_aa0a();
      return;
    }
  }
  pcVar4 = &DAT_EXTMEM_06a9;
  bank1_aa92(DAT_EXTMEM_05cf);
  if (*pcVar4 != '\0') {
    bank1_aa43();
    cVar2 = bank1_aae8();
    if (cVar2 == '\0') {
      bank1_aa18(DAT_EXTMEM_05cf);
      uVar3 = bank1_aaa2();
    }
    else {
      uVar3 = 0xff;
    }
    bank1_ab9f(uVar3);
    bank1_aab7(DAT_EXTMEM_05cf,
               "tps://support.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
              );
    bank1_ab50();
    common_0e08(0x8004);
  }
  bank1_aa3b(0,8);
  common_4326(0);
  return;
}



/* FUNCTION bank1_d594 | CPU 0xd594 | body 0x154ff | file 0x15503
 */

void bank1_d594(void)

{
  byte bVar1;
  
  bVar1 = bank1_982e(0x28);
  if (((bVar1 >> 3 & 1) != 0) && (DAT_EXTMEM_070f == '\0')) {
    DAT_EXTMEM_0711 = DAT_EXTMEM_070f;
    bank1_ce09();
    bank1_9762(0x28);
    DAT_EXTMEM_070f = '\x01';
  }
  bVar1 = bank1_98ca(0x2a);
  if (((bVar1 >> 3 & 1) != 0) && (DAT_EXTMEM_070f == '\x01')) {
    DAT_EXTMEM_0711 = '\x01';
    bank1_ce09();
    bank1_9762(0x2a);
    DAT_EXTMEM_070f = '\0';
  }
  bVar1 = bank1_98ca(0x81);
  if (((bVar1 >> 3 & 1) != 0) && (DAT_EXTMEM_0710 == '\0')) {
    bank1_d613(2);
    bank1_9766(0x81);
    DAT_EXTMEM_0710 = '\x01';
  }
  bVar1 = bank1_9a19(0x83);
  if (((bVar1 >> 3 & 1) != 0) && (DAT_EXTMEM_0710 == '\x01')) {
    bank1_d613(3);
    bank1_9766(0x83);
    DAT_EXTMEM_0710 = '\0';
  }
  return;
}



/* FUNCTION bank1_d613 | CPU 0xd613 | body 0x1557e | file 0x15582
 */

void bank1_d613(undefined1 param_1,short param_2)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  bank1_ce09();
  return;
}



/* FUNCTION bank1_d61d | CPU 0xd61d | body 0x15588 | file 0x1558c
 */

void bank1_d61d(void)

{
  char cVar1;
  byte bVar2;
  
  if ((DAT_EXTMEM_0a2a >> 1 & 1) != 0) {
    DAT_EXTMEM_0250 = 2;
    DAT_EXTMEM_0251 = 0xc3;
    bank1_d3e5();
  }
  if (DAT_EXTMEM_0a29 < '\0') {
    DAT_EXTMEM_0247 = DAT_EXTMEM_0b6a;
    DAT_EXTMEM_0248 = DAT_EXTMEM_0b6b;
    bank1_ed3c();
    bVar2 = DAT_EXTMEM_0441;
    cVar1 = DAT_EXTMEM_0440;
    if ((char)DAT_EXTMEM_0a2a < '\0') {
      *(undefined1 *)
       CONCAT11((DAT_EXTMEM_0440 - (((0xbb < DAT_EXTMEM_0441) << 7) >> 7)) + '\x02',
                DAT_EXTMEM_0441 + 0x44) = DAT_EXTMEM_0250;
      *(undefined1 *)CONCAT11((cVar1 - (((0xba < bVar2) << 7) >> 7)) + '\x02',bVar2 + 0x45) =
           DAT_EXTMEM_0251;
      *(undefined1 *)CONCAT11((cVar1 - (((0xb9 < bVar2) << 7) >> 7)) + '\x02',bVar2 + 0x46) =
           DAT_EXTMEM_0252;
      *(undefined1 *)CONCAT11((cVar1 - (((0xb8 < bVar2) << 7) >> 7)) + '\x02',bVar2 + 0x47) =
           DAT_EXTMEM_0253;
      bank1_d3e5();
    }
  }
  return;
}



/* FUNCTION bank1_d6a1 | CPU 0xd6a1 | body 0x1560c | file 0x15610
 */

char bank1_d6a1(char param_1)

{
  byte bVar1;
  char cVar2;
  
  DAT_EXTMEM_0adc = param_1;
  if (param_1 == '\x01') {
    bank1_96eb(0xf);
    bank1_9802();
  }
  bank1_9784();
  common_0c29();
  bank1_98e1(4,0x28);
  common_0c29(1,0x10);
  do {
    bVar1 = bank1_9701(0x2c);
  } while ((bVar1 & 4) == 0);
  bank1_97a5(4,2);
  call_bank0_e736(0,0xb,1);
  bank1_970a(0xf);
  common_0c29();
  cVar2 = DAT_EXTMEM_0adc;
  if (DAT_EXTMEM_0adc == '\0') {
    bVar1 = common_0c0b(0xc);
    cVar2 = bVar1 - 7;
    if (6 < bVar1) {
      cVar2 = common_0c0b(cVar2);
      DAT_INTMEM_55 = cVar2 - 6;
      for (DAT_INTMEM_54 = 0; cVar2 = DAT_INTMEM_54 - DAT_INTMEM_55, DAT_INTMEM_54 < DAT_INTMEM_55;
          DAT_INTMEM_54 = DAT_INTMEM_54 + 1) {
        common_0c29(0,DAT_INTMEM_54,0x29,2);
      }
    }
  }
  return cVar2;
}



/* FUNCTION bank1_d724 | CPU 0xd724 | body 0x1568f | file 0x15693
 */

undefined1 bank1_d724(void)

{
  byte bVar1;
  char cVar2;
  char cVar3;
  undefined1 uVar4;
  undefined *puVar5;
  
  cVar3 = bank1_aa24();
  bank1_a9ef(cVar3 + '\x12');
  puVar5 = &UNK_CODE_0ab3;
  cVar3 = bank1_aa23();
  bank1_aa9a(cVar3 + '\x15');
  cVar3 = puVar5[1] + '\x01';
  cVar2 = '\x02';
  do {
    cVar3 = cVar3 << 1;
    cVar2 = cVar2 + -1;
  } while (cVar2 != '\0');
  common_0dfc(9,0,0,cVar3);
  if ((DAT_EXTMEM_0ab3 == '\x03') || (DAT_EXTMEM_0ab3 == '\x02')) {
    bank1_aa3c(2,0);
  }
  bVar1 = DAT_EXTMEM_9000;
  if ((bVar1 & 1) != 0) {
    common_0dbb(9);
    common_0dfc(0x6b);
  }
  cVar3 = '`';
  common_449a();
  if (cVar3 != '\0') {
    return DAT_EXTMEM_0214;
  }
  DAT_EXTMEM_06df = DAT_EXTMEM_0ab3;
  cVar3 = '\x02';
  common_267a();
  if (cVar3 == '\0') {
    uVar4 = common_4326(1);
    return uVar4;
  }
  bank1_abaf();
  uVar4 = common_53da();
  return uVar4;
}



/* FUNCTION bank1_d7a3 | CPU 0xd7a3 | body 0x1570e | file 0x15712
 */

byte bank1_d7a3(char param_1,byte param_2)

{
  byte bVar1;
  undefined1 uVar2;
  
  DAT_INTMEM_4f = DAT_EXTMEM_ea81;
  DAT_INTMEM_4e = DAT_EXTMEM_ea82;
  DAT_INTMEM_50 = bank1_d01d();
  DAT_INTMEM_53 = param_2;
  DAT_INTMEM_52 = param_1;
  DAT_INTMEM_51 = DAT_INTMEM_50;
  bVar1 = DAT_INTMEM_4f + 0x7f;
  if ((0x80 < DAT_INTMEM_4f) ||
     ((DAT_INTMEM_4e != 0x50 && (bVar1 = DAT_INTMEM_4e ^ 0x51, bVar1 != 0)))) {
    return bVar1;
  }
  for (DAT_INTMEM_4d = 0; DAT_INTMEM_4d < DAT_INTMEM_4f; DAT_INTMEM_4d = DAT_INTMEM_4d + 1) {
    if (DAT_INTMEM_4e == 0x51) {
      common_0ce1(DAT_INTMEM_50,DAT_INTMEM_51 | 2,DAT_INTMEM_52,DAT_INTMEM_53,0,0,0,DAT_INTMEM_4d);
      uVar2 = common_0c0b(BANK0_R7,BANK0_R6,BANK0_R5);
    }
    else {
      uVar2 = *(undefined1 *)
               CONCAT11(DAT_INTMEM_52 - ((CARRY1(DAT_INTMEM_53,DAT_INTMEM_4d) << 7) >> 7),
                        DAT_INTMEM_53 + DAT_INTMEM_4d);
    }
    *(undefined1 *)CONCAT11(0xea,DAT_INTMEM_4d) = uVar2;
  }
  return DAT_INTMEM_4d - DAT_INTMEM_4f;
}



/* FUNCTION bank1_d822 | CPU 0xd822 | body 0x1578d | file 0x15791
 */

void bank1_d822(void)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  
  if ((DAT_EXTMEM_07db & 1) != 0) {
    bVar2 = DAT_EXTMEM_07db;
    cVar3 = bank1_b767(0xc2d1);
    if (cVar3 != '\0') {
      bVar1 = DAT_EXTMEM_c6db;
      if ((bVar1 & 1) == 1) {
        bVar1 = DAT_EXTMEM_c2dd;
        DAT_EXTMEM_082a = bVar1 & 0x3f;
      }
      else {
        bVar1 = DAT_EXTMEM_c2dd;
        DAT_EXTMEM_0828 = bVar1 & 0x3f;
      }
      bVar1 = DAT_EXTMEM_c2c4;
      DAT_EXTMEM_c2c4 = bVar1 & 0x7f;
      DAT_EXTMEM_07db = bVar2 & 2;
    }
  }
  if ((DAT_EXTMEM_07db >> 1 & 1) != 0) {
    bVar2 = DAT_EXTMEM_07db;
    cVar3 = bank1_b767(0xc351);
    if (cVar3 != '\0') {
      bVar1 = DAT_EXTMEM_c6db;
      if ((bVar1 & 1) == 1) {
        bVar1 = DAT_EXTMEM_c35d;
        DAT_EXTMEM_0828 = bVar1 & 0x3f;
      }
      else {
        bVar1 = DAT_EXTMEM_c35d;
        DAT_EXTMEM_082a = bVar1 & 0x3f;
      }
      bVar1 = DAT_EXTMEM_c344;
      DAT_EXTMEM_c344 = bVar1 & 0x7f;
      DAT_EXTMEM_07db = bVar2 & 1;
    }
  }
  if (DAT_EXTMEM_07db == 0) {
    bank1_b730(0,0,0,0);
  }
  return;
}



/* FUNCTION bank1_d91c | CPU 0xd91c | body 0x15887 | file 0x1588b
 */

void bank1_d91c(char param_1)

{
  byte bVar1;
  byte *pbVar2;
  
  if (param_1 == '\x01') {
    pbVar2 = &DAT_EXTMEM_0a20;
  }
  else {
    pbVar2 = &DAT_EXTMEM_0a21;
  }
  DAT_EXTMEM_0ad0 = *pbVar2;
  DAT_EXTMEM_0acf = param_1;
  bank1_c1ff(0x35,0x12,2);
  call_bank0_e7bc();
  bVar1 = bank1_c2b8(8);
  common_0c29(bVar1 & 0xef | 0x10);
  bank1_c1ff(0xd);
  common_0c29(1,0xc);
  common_0c0b(0x40);
  common_0c29(0x3c);
  bVar1 = common_0c0b(0x41);
  common_0c29(DAT_EXTMEM_0ad0 | bVar1,0x3d);
  common_0c0b(0x42);
  common_0c29(0x3e);
  common_0c0b(0x43);
  common_0c29(0x3f);
  common_0c29(1,0xb);
  bVar1 = common_0c0b(8);
  common_0c29(bVar1 & 0xef);
  return;
}



/* FUNCTION bank1_d994 | CPU 0xd994 | body 0x158ff | file 0x15903
 */

void bank1_d994(char param_1,byte param_2)

{
  byte bVar1;
  char cVar2;
  char in_PSW;
  char cVar3;
  
  DAT_INTMEM_4e = 1;
  bank1_cfa0();
  if (in_PSW < '\0') {
    DAT_INTMEM_4d = -0x80;
  }
  else {
    DAT_INTMEM_4d = bank1_cfdb();
  }
  bank1_cfff();
  if (DAT_EXTMEM_0004 == '\0') {
    bank1_cfed(&UNK_CODE_0b4f);
    cVar2 = param_2 - (in_PSW >> 7);
    cVar3 = '\0';
  }
  else {
    bank1_cfed(&UNK_CODE_0b4f);
    bVar1 = 2 - (in_PSW >> 7);
    cVar3 = CARRY1(param_2,bVar1) << 7;
    cVar2 = param_2 + bVar1;
  }
  common_0e08(&UNK_CODE_0add,param_1 - (cVar3 >> 7),cVar2);
  DAT_EXTMEM_0ae1 = 0;
  DAT_EXTMEM_0ae2 = DAT_INTMEM_4d;
  call_bank0_bd0b(3,3);
  common_0de0(&UNK_CODE_0b4f);
  bank1_d009(DAT_INTMEM_4d);
  DAT_EXTMEM_c8b0 = 0x70;
  DAT_EXTMEM_c8b1 = 0;
  DAT_EXTMEM_c8b2 = 0xea;
  DAT_EXTMEM_c8b3 = 0;
  cVar3 = -1 - (((DAT_INTMEM_4d != '\0') << 7) >> 7);
  DAT_EXTMEM_c8b4 = cVar3;
  bank1_cf8e(DAT_INTMEM_4d + -1,cVar3);
  do {
    bVar1 = DAT_EXTMEM_c8b8;
  } while ((bVar1 & 1) == 1);
  return;
}



/* FUNCTION bank1_da7f | CPU 0xda7f | body 0x159ea | file 0x159ee
 */

void bank1_da7f(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = bank1_a9e6();
  if ((cVar1 == 'P') || (cVar1 == 'Q')) {
    bVar2 = bank1_a9e6();
    DAT_INTMEM_3b = bVar2 & 1;
    cVar1 = bank1_aa24();
    DAT_EXTMEM_0213 = bank1_a9ef(cVar1 + '\x11');
    bVar2 = DAT_EXTMEM_9000;
    if ((bVar2 & 1) != 0) {
      bank1_aa6c(0,0x80);
    }
    cVar1 = bank1_aa5e(0,0x80);
    if (cVar1 != '\0') {
      common_559a();
      bank1_aa0a();
      return;
    }
    bVar2 = DAT_EXTMEM_c805;
    DAT_EXTMEM_c805 = bVar2 & 0xf9;
    cVar1 = (char)((ushort)DAT_INTMEM_3b * 3);
    call_bank0_e888((char)((ushort)DAT_INTMEM_3b * 3 >> 8));
    if (cVar1 != '\0') {
      bank1_aa38();
      DAT_EXTMEM_9007 = 0;
      DAT_EXTMEM_9008 = 0x80;
      return;
    }
  }
  else {
    bank1_ab14();
  }
  common_53da();
  return;
}



/* FUNCTION bank1_daee | CPU 0xdaee | body 0x15a59 | file 0x15a5d
 */

void bank1_daee(void)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  bVar2 = DAT_EXTMEM_c21b;
  DAT_EXTMEM_c21b = bVar2 & 0x3f | 0xc0;
  bVar2 = DAT_EXTMEM_c202;
  DAT_EXTMEM_c202 = bVar2 & 0xf7 | 8;
  bVar2 = common_0c0b(0x62,0x12,2);
  common_0c29(bVar2 & 0xef);
  bVar2 = common_0c0b(0xed,0x28);
  common_0c29(bVar2 & 0xbf | 0x40);
  bVar2 = common_0c0b(0xce);
  common_0c29(bVar2 & 0xfe);
  cVar1 = '\x1c';
  bVar2 = common_0c0b(0x1c);
  common_0c29(bVar2 | 0x80);
  bVar2 = common_0c0b();
  common_0c29(bVar2 | 0x40);
  bVar2 = common_0c0b();
  common_0c29(bVar2 | 2);
  bVar2 = DAT_EXTMEM_c20b;
  DAT_EXTMEM_c20b = bVar2 & 0x7f;
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xfe);
  pbVar3 = &DAT_EXTMEM_c22f;
  bank1_c3c6();
  *pbVar3 = *pbVar3 & 0xbf;
  return;
}



/* FUNCTION bank1_db5b | CPU 0xdb5b | body 0x15ac6 | file 0x15aca
 */

void bank1_db5b(void)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = (byte *)0xca60;
  if (DAT_EXTMEM_0ae5 == '\0') {
    bVar1 = DAT_EXTMEM_ca60;
    DAT_EXTMEM_ca60 = bVar1 & 0xf7;
    bVar1 = bank1_98f8();
    *pbVar2 = bVar1;
    bVar1 = DAT_EXTMEM_e7fa;
    DAT_EXTMEM_e7fa = bVar1 & 0xef;
    bVar1 = DAT_EXTMEM_ca60;
    bank1_977a(bVar1 & 0x8f | 0x50);
    bank1_9827();
  }
  else {
    bVar1 = DAT_EXTMEM_ca60;
    DAT_EXTMEM_ca60 = bVar1 & 0xf7;
    bVar1 = bank1_9867();
    *pbVar2 = bVar1 | 4;
    DAT_EXTMEM_c20f = 0xff;
    pbVar2 = &DAT_EXTMEM_ca70;
    bVar1 = DAT_EXTMEM_ca70;
    bVar1 = bank1_98fe(bVar1 & 0xfc | 2);
    *pbVar2 = bVar1 | 4;
    bVar1 = DAT_EXTMEM_e7fa;
    DAT_EXTMEM_e7fa = bVar1 | 0x10;
    bVar1 = DAT_EXTMEM_ca60;
    bVar1 = bank1_977a(bVar1 & 0x8f | 0x60);
    common_0c29(bVar1 & 0x7f);
    DAT_EXTMEM_c20f = 0;
  }
  bank1_eb32(0,3);
  bank1_9906();
  return;
}



/* FUNCTION bank1_update_selector_handler_dbc8 | CPU 0xdbc8 | body 0x15b33 | file 0x15b37
 */

void bank1_update_selector_handler_dbc8(void)

{
  byte bVar1;
  byte in_PSW;
  char cVar2;
  
  bVar1 = bank1_a9e6();
  in_PSW = in_PSW & 0xdd;
  if (((bVar1 & 0x7f) == 0x50) || ((bVar1 & 0x7f) == 0x51)) {
    bVar1 = bank1_a9e6();
    DAT_EXTMEM_0004 = bVar1 & 1;
    in_PSW = in_PSW & 0xdd;
    bank1_ab59(bVar1);
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) != 0) {
      bank1_aa24();
      bank1_aa98();
      common_0dc7();
      common_0dfc(0x6b);
      bank1_aba6(0);
      DAT_EXTMEM_d80c = 0;
    }
    if (((DAT_EXTMEM_0005 != '\0') || (bank1_aac2(0,0xff,0), (char)in_PSW < '\0')) &&
       ((cVar2 = (DAT_EXTMEM_0005 == '\0') << 7, DAT_EXTMEM_0005 != '\x01' ||
        (bank1_aabd(), cVar2 < '\0')))) {
      bank1_ab27();
      return;
    }
  }
  bank1_ab14();
  common_53da();
  return;
}



/* FUNCTION bank1_dc2f | CPU 0xdc2f | body 0x15b9a | file 0x15b9e
 */

byte bank1_dc2f(void)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  DAT_EXTMEM_0213 = DAT_EXTMEM_ea82;
  pbVar3 = &DAT_EXTMEM_0213;
  cVar1 = bank1_d016();
  if (((cVar1 != '\0') && (bVar2 = *pbVar3, bVar2 != 0x51)) ||
     (bVar2 = DAT_EXTMEM_0213 - 2, -1 < (DAT_EXTMEM_0213 < 2) << 7)) {
    return bVar2;
  }
  bVar2 = DAT_EXTMEM_ea81;
  DAT_EXTMEM_0004 = bVar2 & 1;
  bank1_cfff();
  if (DAT_EXTMEM_0b48 == -0x20) {
    call_bank0_e888((char)((ushort)DAT_EXTMEM_0004 * 3 >> 8),(char)((ushort)DAT_EXTMEM_0004 * 3));
    bank1_cfd3(0x70);
    bank1_cf85(0xea);
    do {
      bVar2 = DAT_EXTMEM_c8b8;
    } while ((bVar2 & 1) != 0);
  }
  else {
    bank1_cfd1();
    bank1_cf85(0x70);
    do {
      bVar2 = DAT_EXTMEM_c8b8;
    } while ((bVar2 & 1) == 1);
    bVar2 = call_bank0_e88c();
  }
  return bVar2;
}



/* FUNCTION bank1_dc95 | CPU 0xdc95 | body 0x15c00 | file 0x15c04
 */

void bank1_dc95(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = 'N';
  common_0c29(1,0x4e,0x12,2);
  common_0c29(8,cVar1 + '\x01');
  bVar2 = common_0c0b(0x4c);
  common_0c29(bVar2 & 0xf7);
  bVar2 = common_0c0b(6,0x14);
  common_0c29(bVar2 & 0xfe);
  bVar2 = DAT_EXTMEM_c809;
  DAT_EXTMEM_c809 = bVar2 & 0xfd | 2;
  bVar2 = common_0c0b(0x4d,0x12);
  common_0c29(bVar2 & 0xbf);
  bVar2 = common_0c0b(0x7a);
  common_0c29(bVar2 & 0xfe | 1);
  DAT_EXTMEM_023f = 0;
  DAT_EXTMEM_0443 = 0;
  DAT_EXTMEM_0444 = 0;
  DAT_EXTMEM_0445 = 0;
  DAT_EXTMEM_0448 = 0;
  DAT_EXTMEM_0446 = 0;
  DAT_EXTMEM_0449 = 0;
  DAT_EXTMEM_044a = 0;
  bank1_d3e5();
  return;
}



/* FUNCTION bank1_dcfb | CPU 0xdcfb | body 0x15c66 | file 0x15c6a
 */

void bank1_dcfb(undefined1 param_1)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  
  cVar2 = bank1_aa24();
  cVar2 = bank1_a9ef(cVar2 + '\x11');
  if ((cVar2 != 'P') && (cVar2 != 'Q')) {
    bank1_ab14();
    common_53da();
    return;
  }
  uVar1 = 1;
  call_bank0_e6dc();
  cVar2 = bank1_aa24();
  bVar3 = bank1_a9ef(cVar2 + '\x11');
  DAT_EXTMEM_0215 = bVar3 & 1;
  if (DAT_EXTMEM_0215 == 0) {
    uVar4 = bank1_a9cb(7);
    *(undefined1 *)CONCAT11(param_1,uVar1) = uVar4;
  }
  else {
    bank1_a9cb(7);
    common_0c29(BANK0_R7,BANK0_R7,BANK0_R6,BANK0_R5,DAT_INTMEM_3c | 2,DAT_INTMEM_3e);
  }
  bVar3 = DAT_EXTMEM_9000;
  if ((bVar3 & 1) != 0) {
    bank1_aa6a();
  }
  bank1_aa0a();
  return;
}



/* FUNCTION bank1_gpio_argument_control_dd5f | CPU 0xdd5f | body 0x15cca | file 0x15cce
 */

void bank1_gpio_argument_control_dd5f(undefined1 param_1,char param_2)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  
  DAT_EXTMEM_0ad1 = param_2;
  DAT_EXTMEM_0ad2 = param_1;
  cVar3 = bank1_d381();
  if (cVar3 != '\0') {
    if (DAT_EXTMEM_0ad1 == '\x01') {
      call_bank0_cd24(DAT_EXTMEM_0ad2);
    }
    else {
      call_bank0_e4c7(DAT_EXTMEM_0ad2);
    }
    if (DAT_EXTMEM_0ad1 == '\x01') {
      bVar1 = DAT_EXTMEM_c657;
      DAT_EXTMEM_c657 = bVar1 & 0xfb | 4;
    }
    bVar1 = DAT_EXTMEM_c656;
    DAT_EXTMEM_c656 = bVar1 & 0xdf | DAT_EXTMEM_0ad1 << 5;
  }
  bank1_eee7();
  if (DAT_EXTMEM_0ad1 == '\x01') {
    uVar2 = 5;
  }
  else {
    uVar2 = 0xc;
  }
  common_54e9(uVar2,0x3b,0xff);
  return;
}



/* FUNCTION bank1_ddc2 | CPU 0xddc2 | body 0x15d2d | file 0x15d31
 */

void bank1_ddc2(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = bank1_a9e6();
  if ((cVar1 != 'P') && (cVar1 != 'Q')) {
    common_53da(0,0x20,5);
    return;
  }
  bVar2 = DAT_EXTMEM_cc3b;
  DAT_EXTMEM_cc3b = bVar2 & 0xfd;
  bVar2 = DAT_EXTMEM_cc3b;
  DAT_EXTMEM_cc3b = bVar2 & 0xfe;
  bVar2 = common_0c0b(0,0,2);
  common_0c29(bVar2 & 0xfd);
  call_bank0_e736(1,0x8f,2);
  cVar1 = bank1_a9e6();
  if (cVar1 == 'P') {
    uEXTMEM0003 = 0x60;
  }
  else if (cVar1 == 'Q') {
    uEXTMEM0003 = 0x8a;
  }
  bVar2 = DAT_EXTMEM_9000;
  if ((bVar2 & 1) != 0) {
    bank1_aa6a();
  }
  bank1_aa0a();
  return;
}



/* FUNCTION bank1_de24 | CPU 0xde24 | body 0x15d8f | file 0x15d93
 */

undefined1 bank1_de24(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  char *pcVar4;
  
  cVar2 = '\"';
  common_449a();
  if (cVar2 != '\0') {
    return DAT_EXTMEM_0214;
  }
  common_547d(0);
  common_4f07();
  if ((*(byte *)CONCAT11('p' - (((0xfb < DAT_EXTMEM_7003) << 7) >> 7),DAT_EXTMEM_7003 + 4) & 0x3f)
      == 8) {
    if ((*(byte *)CONCAT11('p' - (((0xf9 < DAT_EXTMEM_7003) << 7) >> 7),DAT_EXTMEM_7003 + 6) >> 2 &
        1) == 0) {
      bVar1 = DAT_EXTMEM_9000;
      if ((bVar1 & 1) != 0) {
        uEXTMEM0000 = 0;
      }
    }
    else {
      pcVar4 = (char *)0x0;
      uEXTMEM0000 = 1;
      bank1_aad6();
      if (*pcVar4 != '\0') {
        bank1_ab67();
        common_267a();
      }
    }
  }
  uVar3 = bank1_aa6a();
  return uVar3;
}



/* FUNCTION bank1_dee5 | CPU 0xdee5 | body 0x15e50 | file 0x15e54
 */

void bank1_dee5(void)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = bank1_98b5();
  if ((bVar2 & 1) != 0) {
    bank1_98d1();
    bank1_9759();
  }
  bVar2 = bank1_969a(0x28);
  bank1_96e3(bVar2 & 0xbf | 0x40);
  bank1_9827();
  bank1_97ff(4);
  cVar1 = '\x01';
  bVar2 = common_0c0b(1);
  bank1_96e3(bVar2 & 0xbf | 0x40);
  bank1_9827();
  bVar2 = common_0c0b(cVar1 + -1,1);
  bVar2 = bank1_96e3(bVar2 & 0xef | 0x10);
  common_0c29(bVar2 & 0xfe);
  call_bank0_e736(0,0x15,2);
  bVar2 = bank1_9784();
  bank1_96e3(bVar2 & 0xbf | 0x40);
  bank1_9827();
  DAT_EXTMEM_070d = 1;
  bank1_db5b();
  return;
}



/* FUNCTION bank1_df45 | CPU 0xdf45 | body 0x15eb0 | file 0x15eb4
 */

void bank1_df45(char param_1)

{
  undefined1 uVar1;
  byte bVar2;
  
  uVar1 = BANK0_R7;
  bVar2 = bank1_c237(BANK0_R7);
  bank1_c226(bVar2 & 0x3f,9);
  bank1_c2db();
  common_0c29(0x10);
  bVar2 = bank1_c22f();
  param_1 = param_1 - (((0xfc < bVar2) << 7) >> 7);
  bVar2 = common_0c0b(bVar2 + 3,param_1);
  common_0c29(bVar2 & 0xf | 0x30);
  bVar2 = bank1_c22f();
  param_1 = param_1 - (((0xf3 < bVar2) << 7) >> 7);
  common_0c29(uVar1,bVar2 + 0xc,param_1);
  uVar1 = DAT_EXTMEM_09c2;
  bVar2 = bank1_c22f(DAT_EXTMEM_09c2);
  param_1 = param_1 - (((0xf2 < bVar2) << 7) >> 7);
  common_0c29(uVar1,bVar2 + 0xd,param_1);
  bVar2 = bank1_c22f();
  param_1 = param_1 - (((0xf1 < bVar2) << 7) >> 7);
  common_0c29(0,bVar2 + 0xe,param_1);
  bVar2 = bank1_c22f();
  common_0c29(0,bVar2 + 0xf,param_1 - (((0xf0 < bVar2) << 7) >> 7));
  return;
}



/* FUNCTION bank1_dfa5 | CPU 0xdfa5 | body 0x15f10 | file 0x15f14
 */

void bank1_dfa5(void)

{
  byte bVar1;
  
  bank1_d3ac();
  common_0c29(0,8,0x18);
  bVar1 = common_0c0b(0x35);
  common_0c29(bVar1 & 0xfe | 1);
  bVar1 = bank1_d3a5();
  common_0c29(bVar1 | 0x40);
  common_0c29(0x70,0x43,0x60);
  bVar1 = common_0c0b(0x25);
  common_0c29(bVar1 & 0x7f | 0x80);
  common_0c29(1,0x8f,0x50);
  bank1_d3d4();
  common_0c29();
  bVar1 = common_0c0b(4,0x52);
  common_0c29(bVar1 & 0xfe);
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xfd);
  bank1_d3d4(0x40);
  common_0c29();
  return;
}



