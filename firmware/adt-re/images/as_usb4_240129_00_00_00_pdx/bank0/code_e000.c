/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_e004 | CPU 0xe004 | body 0x0e004 | file 0x0e008
 */

void bank0_e004(void)

{
  undefined1 uVar1;
  
  bank0_b845();
  DAT_EXTMEM_c8a6 = 4;
  uVar1 = bank0_b7ac();
  bank0_bd0b(uVar1,6);
  bank0_b7bf();
  bank0_b80d();
  bank0_bd0b();
  DAT_EXTMEM_7000 = DAT_EXTMEM_7000 | 0x1c;
  bank0_e343();
  bank0_de8e(1);
  return;
}



/* FUNCTION bank0_gpio_enable_e02e | CPU 0xe02e | body 0x0e02e | file 0x0e032
 */

void bank0_gpio_enable_e02e(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c656;
  if ((bVar1 >> 5 & 1) != 1) {
    DAT_EXTMEM_09a4 = 1;
    bank0_set_xdata_bit5_bcb7(0xc656);
    bank0_set_xdata_bit5_bcb7(0xc65b);
  }
  bVar1 = DAT_EXTMEM_c657;
  if ((bVar1 >> 2 & 1) != 1) {
    bank0_set_xdata_bit2_bcbe();
    bank0_set_xdata_bit2_bcbe(0xc65c);
  }
  return;
}



/* FUNCTION bank0_e058 | CPU 0xe058 | body 0x0e058 | file 0x0e05c
 */

void bank0_e058(char param_1)

{
  byte bVar1;
  
  if (param_1 == '\0') {
    bVar1 = bank0_e073(0xfb,0x50,0xff);
  }
  else {
    bVar1 = bank0_e073(0xec,0x50,0xff);
    bVar1 = bVar1 | 4;
  }
  common_0c29(bVar1);
  return;
}



/* FUNCTION bank0_e073 | CPU 0xe073 | body 0x0e073 | file 0x0e077
 */

byte bank0_e073(void)

{
  byte bVar1;
  
  common_54e9();
  bVar1 = common_0c0b(10,1,2);
  return bVar1 & 0xfb;
}



/* FUNCTION bank0_e082 | CPU 0xe082 | body 0x0e082 | file 0x0e086
 */

void bank0_e082(void)

{
  bank0_b98f(&UNK_CODE_0acf);
  bank0_b99a();
  DAT_EXTMEM_0b85 = 1;
  bank0_cd81(DAT_EXTMEM_0acf);
  if (DAT_EXTMEM_0acf == '\0') {
    DAT_EXTMEM_0b6d = 0;
    return;
  }
  DAT_EXTMEM_0b6d = 1;
  return;
}



/* FUNCTION bank0_e0ac | CPU 0xe0ac | body 0x0e0ac | file 0x0e0b0
 */

void bank0_e0ac(void)

{
  byte bVar1;
  
  if (BANK0_R7 != '\0') {
    DAT_EXTMEM_0a0d = DAT_EXTMEM_0a0d | 1;
  }
  bank0_a2a4();
  bank0_a35d(1);
  bank0_a2f2();
  bVar1 = bank0_a32a(0x8d);
  common_0c29(bVar1 & 0xe0 | 1);
  bank0_a3c4();
  bank0_cd81();
  return;
}



/* FUNCTION bank0_e0d5 | CPU 0xe0d5 | body 0x0e0d5 | file 0x0e0d9
 */

void bank0_e0d5(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c428;
  DAT_EXTMEM_c428 = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_c473;
  DAT_EXTMEM_c473 = bVar1 & 0xbf | 0x40;
  bank0_bf8a();
  bank0_bf60();
  bank0_bf29();
  bVar1 = DAT_EXTMEM_c473;
  bank0_bf4f(bVar1 & 0xdf | 0x20);
  bank0_bf19();
  return;
}



/* FUNCTION bank0_e0fd | CPU 0xe0fd | body 0x0e0fd | file 0x0e101
 */

void bank0_e0fd(void)

{
  byte bVar1;
  
  bank0_e5a7();
  bVar1 = DAT_EXTMEM_cc1c;
  DAT_EXTMEM_cc1c = bVar1 & 0xf8 | 6;
  DAT_EXTMEM_cc1e = 0;
  DAT_EXTMEM_cc1f = 0x8b;
  bVar1 = DAT_EXTMEM_cc5c;
  DAT_EXTMEM_cc5c = bVar1 & 0xf8 | 4;
  DAT_EXTMEM_cc5e = 0;
  DAT_EXTMEM_cc5f = 199;
  return;
}



/* FUNCTION bank0_e125 | CPU 0xe125 | body 0x0e125 | file 0x0e129
 */

void bank0_e125(byte param_1)

{
  byte bVar1;
  
  bank0_bca1(0xcc17);
  if ((param_1 & 1) != 0) {
    bVar1 = DAT_EXTMEM_92c4;
    DAT_EXTMEM_92c4 = bVar1 & 0xfe;
  }
  if ((param_1 >> 1 & 1) != 0) {
    bank0_bc92(0xb480);
    if (DAT_EXTMEM_05d8 != '\0') {
      DAT_EXTMEM_05d8 = '\0';
      bank0_ca92(0);
    }
  }
  return;
}



/* FUNCTION bank0_e14d | CPU 0xe14d | body 0x0e14d | file 0x0e151
 */

void bank0_e14d(char param_1)

{
  byte bVar1;
  
  do {
    bank0_df80();
  } while (param_1 != '\0');
  DAT_EXTMEM_e403 = DAT_EXTMEM_0af0;
  bank0_95d3();
  do {
    bVar1 = DAT_EXTMEM_e41c;
  } while ((bVar1 & 1) == 1);
  DAT_EXTMEM_0aef = DAT_EXTMEM_0aef + 1 & 7;
  DAT_EXTMEM_0ae3 = 0;
  return;
}



/* FUNCTION bank0_e175 | CPU 0xe175 | body 0x0e175 | file 0x0e179
 */

void bank0_e175(void)

{
  char cVar1;
  
  cVar1 = bank0_ba1f();
  if (cVar1 != '\0') {
    call_bank1_ee1e();
    call_bank1_dd5f(1,0);
    DAT_EXTMEM_0b80 = 1;
    bank0_d741();
    call_bank1_eee7();
    common_54e9(0xe1,0x50,0xff);
    bank0_e6c9();
  }
  return;
}



/* FUNCTION bank0_e19d | CPU 0xe19d | body 0x0e19d | file 0x0e1a1
 */

void bank0_e19d(char *param_1)

{
  byte bVar1;
  char cVar2;
  
  bank0_ca00();
  if (*param_1 == '\x02') {
    cVar2 = '\x14';
    bank0_e67d();
    bank0_e838();
    if (cVar2 == '\0') {
      bVar1 = DAT_EXTMEM_b223;
      if ((bVar1 & 1) == 0) {
        return;
      }
      common_5574();
      return;
    }
  }
  return;
}



/* FUNCTION bank0_e1c3 | CPU 0xe1c3 | body 0x0e1c3 | file 0x0e1c7
 */

void bank0_e1c3(void)

{
  byte bVar1;
  char cVar2;
  char *pcVar3;
  
  cVar2 = DAT_EXTMEM_9090;
  if (-1 < cVar2) {
    return;
  }
  pcVar3 = &DAT_EXTMEM_0b18;
  if (DAT_EXTMEM_0b18 == '\0') {
    cVar2 = bank0_a6d5();
    *pcVar3 = cVar2 + '\x01';
    bVar1 = DAT_EXTMEM_9000;
    DAT_EXTMEM_9e00 = bVar1 & 1;
    return;
  }
  return;
}



/* FUNCTION bank0_e1e8 | CPU 0xe1e8 | body 0x0e1e8 | file 0x0e1ec
 */

void bank0_e1e8(void)

{
  char cVar1;
  byte bVar2;
  
  bank0_d125(2);
  cVar1 = '4';
  bVar2 = bank0_b9e0(0x34);
  common_0c29(bVar2 & 0xf0 | 8);
  common_0c0b(cVar1 + '\x01');
  bank0_b99a();
  common_0c29(3,0x3f);
  bank0_e716();
  call_bank1_eec6();
  return;
}



/* FUNCTION bank0_e20d | CPU 0xe20d | body 0x0e20d | file 0x0e211
 */

void bank0_e20d(void)

{
  byte bVar1;
  
  bank0_d6fd(0xf);
  bVar1 = bank0_cc4c();
  bVar1 = bank0_cc1c(bVar1 & 0xbf | 0x40);
  bVar1 = bank0_cc1c(bVar1 & 0xbf | 0x40);
  bVar1 = bank0_cc1c(bVar1 & 0xbf | 0x40);
  common_0c29(bVar1 & 0xbf | 0x40);
  return;
}



/* FUNCTION bank0_e231 | CPU 0xe231 | body 0x0e231 | file 0x0e235
 */

void bank0_e231(void)

{
  if (BANK0_R7 != '\0') {
    DAT_EXTMEM_0a0d = DAT_EXTMEM_0a0d | 2;
  }
  bank0_a2a4();
  bank0_a35d(2);
  bank0_a2f2();
  bank0_a2c1(0x97);
  bank0_a3c6(2);
  bank0_cd81();
  return;
}



/* FUNCTION bank0_e255 | CPU 0xe255 | body 0x0e255 | file 0x0e259
 */

void bank0_e255(void)

{
  byte bVar1;
  
  if (DAT_EXTMEM_0b62 != '\0') {
    return;
  }
  bVar1 = DAT_EXTMEM_b432;
  if (((bVar1 & 7) == 7) && (bVar1 = DAT_EXTMEM_e765, (bVar1 & 2) != 0)) {
    return;
  }
  return;
}



/* FUNCTION bank0_e278 | CPU 0xe278 | body 0x0e278 | file 0x0e27c
 */

void bank0_e278(void)

{
  if (((DAT_EXTMEM_0819 & 1) == 0) || ((DAT_EXTMEM_0819 >> 1 & 1) == 0)) {
    return;
  }
  return;
}



/* FUNCTION bank0_e29b | CPU 0xe29b | body 0x0e29b | file 0x0e29f
 */

void bank0_e29b(void)

{
  if (DAT_EXTMEM_05b5 != '\0') {
    if (DAT_EXTMEM_0b7f == '\0') {
      if (DAT_EXTMEM_0b80 == '\0') {
        bank0_e795();
        return;
      }
    }
    else {
      DAT_EXTMEM_0b80 = '\0';
    }
  }
  bank0_e890();
  return;
}



/* FUNCTION bank0_e2bd | CPU 0xe2bd | body 0x0e2bd | file 0x0e2c1
 */

void bank0_e2bd(void)

{
  byte bVar1;
  byte *pbVar2;
  
  bank0_9590(0xcc81);
  bank0_95e5();
  pbVar2 = &DAT_EXTMEM_cc80;
  bVar1 = bank0_9615();
  *pbVar2 = bVar1 | 3;
  bank0_958d();
  bank0_95e5();
  pbVar2 = &DAT_EXTMEM_cc98;
  bVar1 = bank0_9615();
  *pbVar2 = bVar1 | 4;
  return;
}



/* FUNCTION bank0_e2df | CPU 0xe2df | body 0x0e2df | file 0x0e2e3
 */

void bank0_e2df(void)

{
  byte bVar1;
  byte *pbVar2;
  
  bank0_9590(0xcc91);
  bank0_95e5();
  pbVar2 = &DAT_EXTMEM_cc90;
  bVar1 = bank0_9615();
  *pbVar2 = bVar1 | 5;
  DAT_EXTMEM_cc92 = 0;
  DAT_EXTMEM_cc93 = 200;
  DAT_EXTMEM_cc91 = 1;
  return;
}



/* FUNCTION bank0_e301 | CPU 0xe301 | body 0x0e301 | file 0x0e305
 */

void bank0_e301(undefined1 *param_1)

{
  bank0_b845();
  bank0_b7bf();
  *param_1 = 3;
  bank0_bd0b(0,0x9f);
  DAT_EXTMEM_0b72 = 0x80;
  DAT_EXTMEM_0b75 = 0xd8;
  DAT_EXTMEM_0b76 = 0x20;
  return;
}



/* FUNCTION bank0_e322 | CPU 0xe322 | body 0x0e322 | file 0x0e326
 */

void bank0_e322(void)

{
  if (DAT_EXTMEM_0b92 != '\0') {
    bank0_e125(3);
  }
  common_3651(DAT_EXTMEM_0b33);
  bank0_d784();
  DAT_EXTMEM_0b5b = 0;
  DAT_EXTMEM_0b80 = 1;
  return;
}



/* FUNCTION bank0_e343 | CPU 0xe343 | body 0x0e343 | file 0x0e347
 */

void bank0_e343(undefined1 *param_1)

{
  byte bVar1;
  undefined1 uVar2;
  
  bank0_b83a();
  *param_1 = 0;
  param_1 = param_1 + 1;
  *param_1 = 0;
  uVar2 = bank0_b7d1(1);
  *param_1 = uVar2;
  DAT_EXTMEM_c8a3 = 0;
  DAT_EXTMEM_c8a4 = 1;
  SPI_START_STATUS = 1;
  do {
    bVar1 = SPI_START_STATUS;
  } while ((bVar1 & 1) == 1);
  return;
}



/* FUNCTION bank0_e363 | CPU 0xe363 | body 0x0e363 | file 0x0e367
 */

void bank0_e363(void)

{
  byte bVar1;
  
  common_54e9(0xdd,0x24,0xff);
  bank0_9504();
  do {
    bVar1 = DAT_EXTMEM_cc89;
  } while ((bVar1 >> 1 & 1) == 0);
  bank0_9552();
  bank0_b65b();
  DAT_EXTMEM_0b0b = 1;
  return;
}



/* FUNCTION bank0_e383 | CPU 0xe383 | body 0x0e383 | file 0x0e387
 */

void bank0_e383(void)

{
  byte bVar1;
  byte bVar2;
  
  DAT_EXTMEM_0aef = DAT_EXTMEM_0aef - 1 & 7;
  bVar1 = DAT_EXTMEM_e421;
  bVar2 = bank0_96be();
  DAT_EXTMEM_e421 = bVar1 | bVar2;
  bank0_e14d();
  return;
}



/* FUNCTION bank0_e3a3 | CPU 0xe3a3 | body 0x0e3a3 | file 0x0e3a7
 */

void bank0_e3a3(void)

{
  bank0_e655();
  bank0_dc87(1,0xc);
  bank0_957d();
  DAT_EXTMEM_e422 = 0;
  DAT_EXTMEM_e423 = 0;
  DAT_EXTMEM_e424 = 0x16;
  DAT_EXTMEM_e425 = 0x31;
  bank0_e14d();
  return;
}



/* FUNCTION bank0_e3c2 | CPU 0xe3c2 | body 0x0e3c2 | file 0x0e3c6
 */

void bank0_e3c2(void)

{
  DAT_EXTMEM_0b73 = 0;
  DAT_EXTMEM_0b74 = 4;
  common_0dc7(0xb6e);
  PROGRAM_REMAINING_HIGH = 0;
  bank0_b7dd(4,&UNK_CODE_0ad9);
  bank0_spi_program_driver_b168();
  return;
}



/* FUNCTION bank0_e3e0 | CPU 0xe3e0 | body 0x0e3e0 | file 0x0e3e4
 */

void bank0_e3e0(undefined1 param_1,char param_2,char param_3)

{
  byte bVar1;
  
  DAT_EXTMEM_e422 = param_1;
  bVar1 = DAT_EXTMEM_e423;
  DAT_EXTMEM_e423 = bVar1 | param_3 << 3 | param_2 * '\x04';
  bVar1 = DAT_EXTMEM_e423;
  DAT_EXTMEM_e423 = bVar1 | 0x80;
  return;
}



/* FUNCTION bank0_e3fe | CPU 0xe3fe | body 0x0e3fe | file 0x0e402
 */

void bank0_e3fe(void)

{
  char cVar1;
  
  bank0_e655();
  cVar1 = '\x0e';
  bank0_95af(0);
  DAT_EXTMEM_0ae9 = 0xe;
  bank0_e14d();
  if (cVar1 != '\0') {
    bank0_e747(0x27,0x10);
  }
  return;
}



/* FUNCTION bank0_e41c | CPU 0xe41c | body 0x0e41c | file 0x0e420
 */

void bank0_e41c(char param_1)

{
  byte bVar1;
  
  bVar1 = bank0_a2e1();
  bVar1 = bank0_a32a(bVar1 & 0xf0 | 4);
  common_0c29(bVar1 & 0x3f);
  bank0_a2c1(0,param_1 + '\x01');
  common_0c29(4,0x3e);
  bank0_e716();
  return;
}



/* FUNCTION bank0_e43a | CPU 0xe43a | body 0x0e43a | file 0x0e43e
 */

void bank0_e43a(void)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = '\x1c';
  bank0_e67d();
  bank0_e838();
  if ((cVar2 == '\0') && (bVar1 = DAT_EXTMEM_b223, (bVar1 >> 2 & 3) == 2)) {
    return;
  }
  return;
}



/* FUNCTION bank0_e457 | CPU 0xe457 | body 0x0e457 | file 0x0e45b
 */

void bank0_e457(undefined1 param_1,byte param_2)

{
  byte bVar1;
  
  bank0_e824();
  bVar1 = DAT_EXTMEM_cc10;
  DAT_EXTMEM_cc10 = bVar1 & 0xf8 | param_2;
  DAT_EXTMEM_cc12 = param_1;
  DAT_EXTMEM_cc13 = BANK0_R5;
  DAT_EXTMEM_cc11 = 1;
  return;
}



/* FUNCTION bank0_e473 | CPU 0xe473 | body 0x0e473 | file 0x0e477
 */

void bank0_e473(undefined1 param_1)

{
  char cVar1;
  
  cVar1 = '\0';
  DAT_EXTMEM_0ad3 = param_1;
  bank0_dced();
  bank0_e602();
  if (cVar1 != '\0') {
    DAT_EXTMEM_7000 = DAT_EXTMEM_0ad3;
    bank0_e3c2();
  }
  return;
}



/* FUNCTION bank0_e48f | CPU 0xe48f | body 0x0e48f | file 0x0e493
 */

void bank0_e48f(void)

{
  byte bVar1;
  
  common_54e9(0xb,0x51,0xff);
  bank0_e6c9();
  bank0_e473(0x3a);
  bVar1 = DAT_EXTMEM_cc31;
  DAT_EXTMEM_cc31 = bVar1 & 0xfe | 1;
  do {
                    /* WARNING: Do nothing block with infinite loop */
  } while( true );
}



/* FUNCTION bank0_e4ab | CPU 0xe4ab | body 0x0e4ab | file 0x0e4af
 */

void bank0_e4ab(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = -0xb;
  bVar2 = common_0c0b(0xf5,0x28,2);
  common_0c29(bVar2 & 0x7f);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xdf);
  common_0c29(0x20,cVar1 + -1);
  return;
}



/* FUNCTION bank0_e4c7 | CPU 0xe4c7 | body 0x0e4c7 | file 0x0e4cb
 */

void bank0_e4c7(byte param_1)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfd;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfe;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xf7;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfb | 4;
  }
  return;
}



/* FUNCTION bank0_e4e1 | CPU 0xe4e1 | body 0x0e4e1 | file 0x0e4e5
 */

void bank0_e4e1(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c004;
  DAT_EXTMEM_c004 = bVar1 & 0xfd | 2;
  bVar1 = DAT_EXTMEM_c007;
  DAT_EXTMEM_c007 = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_ca2e;
  DAT_EXTMEM_ca2e = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_disable_e4fb | CPU 0xe4fb | body 0x0e4fb | file 0x0e4ff
 */

void bank0_disable_e4fb(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c656;
  DAT_EXTMEM_c656 = bVar1 & 0xdf;
  bVar1 = DAT_EXTMEM_c657;
  DAT_EXTMEM_c657 = bVar1 & 0xfb;
  bank0_e4c7(0xf);
  DAT_EXTMEM_09a4 = 1;
  bank0_c76f();
  return;
}



/* FUNCTION bank0_e515 | CPU 0xe515 | body 0x0e515 | file 0x0e519
 */

void bank0_e515(char *param_1)

{
  char cVar1;
  
  cVar1 = bank0_a6d5();
  *param_1 = cVar1 + '\x01';
  cVar1 = DAT_EXTMEM_9090;
  if (cVar1 < '\0') {
    DAT_EXTMEM_9e00 = 1;
  }
  else {
    DAT_EXTMEM_9e00 = 0;
  }
  return;
}



/* FUNCTION bank0_e52e | CPU 0xe52e | body 0x0e52e | file 0x0e532
 */

void bank0_e52e(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c6bd;
  DAT_EXTMEM_c6bd = bVar1 & 0xfe;
  bank0_set_xdata_bit5_bcb7(0xc801);
  DAT_EXTMEM_cc33 = 4;
  bVar1 = DAT_EXTMEM_cc34;
  DAT_EXTMEM_cc34 = bVar1 & 0xfb;
  return;
}



/* FUNCTION bank0_e547 | CPU 0xe547 | body 0x0e547 | file 0x0e54b
 */

void bank0_e547(undefined1 *param_1)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = bank0_c9ed();
  if (cVar2 == '\0') {
    *param_1 = 1;
  }
  else {
    *param_1 = 2;
  }
  do {
    bVar1 = DAT_EXTMEM_b296;
  } while ((bVar1 >> 2 & 1) == 0);
  bank0_ca0d();
  return;
}



/* FUNCTION bank0_e55f | CPU 0xe55f | body 0x0e55f | file 0x0e563
 */

void bank0_e55f(undefined1 *param_1)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = bank0_c9ed();
  if (cVar2 == '\0') {
    *param_1 = 0x11;
  }
  else {
    *param_1 = 0x12;
  }
  do {
    bVar1 = DAT_EXTMEM_b296;
  } while ((bVar1 >> 2 & 1) == 0);
  bank0_ca0d();
  return;
}



/* FUNCTION bank0_e577 | CPU 0xe577 | body 0x0e577 | file 0x0e57b
 */

void bank0_e577(undefined1 *param_1)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = bank0_c9ed();
  if (cVar2 == '\0') {
    *param_1 = 3;
  }
  else {
    *param_1 = 4;
  }
  do {
    bVar1 = DAT_EXTMEM_b296;
  } while ((bVar1 >> 2 & 1) == 0);
  bank0_ca0d();
  return;
}



/* FUNCTION bank0_e58f | CPU 0xe58f | body 0x0e58f | file 0x0e593
 */

void bank0_e58f(undefined1 *param_1)

{
  byte bVar1;
  char cVar2;
  
  cVar2 = bank0_c9ed();
  if (cVar2 == '\0') {
    *param_1 = 0x13;
  }
  else {
    *param_1 = 0x14;
  }
  do {
    bVar1 = DAT_EXTMEM_b296;
  } while ((bVar1 >> 2 & 1) == 0);
  bank0_ca0d();
  return;
}



/* FUNCTION bank0_e5a7 | CPU 0xe5a7 | body 0x0e5a7 | file 0x0e5ab
 */

void bank0_e5a7(void)

{
  DAT_EXTMEM_05b6 = 0;
  DAT_EXTMEM_cc1d = 4;
  DAT_EXTMEM_cc1d = 2;
  DAT_EXTMEM_cc5d = 4;
  DAT_EXTMEM_cc5d = 2;
  return;
}



/* FUNCTION bank0_e5bf | CPU 0xe5bf | body 0x0e5bf | file 0x0e5c3
 */

void bank0_e5bf(undefined1 param_1,undefined1 param_2)

{
  undefined1 uVar1;
  undefined1 *puVar2;
  
  puVar2 = &DAT_EXTMEM_0871;
  bank0_995b();
  *puVar2 = param_2;
  bank0_9994();
  *puVar2 = param_1;
  puVar2 = &DAT_EXTMEM_0a8f;
  uVar1 = DAT_EXTMEM_0a8f;
  bank0_9958();
  *puVar2 = uVar1;
  return;
}



/* FUNCTION bank0_e5d7 | CPU 0xe5d7 | body 0x0e5d7 | file 0x0e5db
 */

byte bank0_e5d7(void)

{
  byte bVar1;
  
  bVar1 = 0x1c;
  bank0_e67d();
  bank0_e838();
  if (bVar1 == 0) {
    bVar1 = DAT_EXTMEM_b223;
    return bVar1 & 1;
  }
  return bVar1;
}



/* FUNCTION bank0_e5ed | CPU 0xe5ed | body 0x0e5ed | file 0x0e5f1
 */

void bank0_e5ed(void)

{
  byte bVar1;
  
  bank0_c9ac();
  bVar1 = DAT_EXTMEM_92c2;
  if ((bVar1 & 0x40) == 0) {
    bank0_be18(0);
  }
  return;
}



/* FUNCTION bank0_e602 | CPU 0xe602 | body 0x0e602 | file 0x0e606
 */

void bank0_e602(void)

{
  bank0_e301();
  common_0e08(0xb6e,0,1,0x80,0);
  bank0_d081();
  return;
}



/* FUNCTION bank0_e617 | CPU 0xe617 | body 0x0e617 | file 0x0e61b
 */

void bank0_e617(undefined1 *param_1)

{
  bank0_b7c4(0,1,0x80,0);
  *param_1 = 4;
  bank0_bd0b(3,3);
  return;
}



/* FUNCTION bank0_e62c | CPU 0xe62c | body 0x0e62c | file 0x0e630
 */

void bank0_e62c(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = '5';
  bVar2 = bank0_a2e3(0x35);
  common_0c29(bVar2 & 0xc0);
  bank0_a349(0);
  common_0c29();
  common_0c29(cVar1 + '\x01');
  return;
}



/* FUNCTION bank0_e641 | CPU 0xe641 | body 0x0e641 | file 0x0e645
 */

void bank0_e641(void)

{
  DAT_EXTMEM_cd31 = 4;
  DAT_EXTMEM_cd31 = 2;
  return;
}



/* FUNCTION bank0_e64b | CPU 0xe64b | body 0x0e64b | file 0x0e64f
 */

void bank0_e64b(byte *param_1)

{
  *param_1 = *param_1 & 0xe0 | 5;
  return;
}



/* FUNCTION bank0_e655 | CPU 0xe655 | body 0x0e655 | file 0x0e659
 */

void bank0_e655(void)

{
  byte bVar1;
  
  bVar1 = 0;
  do {
    *(undefined1 *)CONCAT11(-0x1c - (((0xdf < bVar1) << 7) >> 7),bVar1 + 0x20) = 0;
    bVar1 = bVar1 + 1;
  } while (bVar1 != 0x20);
  return;
}



/* FUNCTION bank0_e669 | CPU 0xe669 | body 0x0e669 | file 0x0e66d
 */

void bank0_e669(void)

{
  byte bVar1;
  
  DAT_EXTMEM_0b6c = 0;
  bVar1 = DAT_EXTMEM_ccf8;
  DAT_EXTMEM_ccf8 = bVar1 & 0xef;
  DAT_EXTMEM_ccf9 = 4;
  DAT_EXTMEM_ccf9 = 2;
  return;
}



/* FUNCTION bank0_e67d | CPU 0xe67d | body 0x0e67d | file 0x0e681
 */

void bank0_e67d(undefined1 param_1)

{
  common_0e08(&UNK_CODE_086d,0,0xd0,0,param_1);
  return;
}



/* FUNCTION bank0_e690 | CPU 0xe690 | body 0x0e690 | file 0x0e694
 */

void bank0_e690(void)

{
  char cVar1;
  undefined1 *puVar2;
  
  puVar2 = &DAT_EXTMEM_0864;
  bank0_9994(DAT_EXTMEM_0864);
  DAT_INTMEM_61 = *puVar2;
  cVar1 = 'a';
  bank0_9958();
  *(undefined1 *)(cVar1 + '\x01') = *puVar2;
  return;
}



/* FUNCTION bank0_e695 | CPU 0xe695 | body 0x0e695 | file 0x0e699
 */

void bank0_e695(undefined1 *param_1)

{
  char cVar1;
  
  bank0_9994();
  DAT_INTMEM_61 = *param_1;
  cVar1 = 'a';
  bank0_9958();
  *(undefined1 *)(cVar1 + '\x01') = *param_1;
  return;
}



/* FUNCTION bank0_e6a3 | CPU 0xe6a3 | body 0x0e6a3 | file 0x0e6a7
 */

void bank0_e6a3(void)

{
  if ((DAT_EXTMEM_09a7 != '\0') && ((DAT_EXTMEM_0b36 >> 3 & 1) != 0)) {
    bank0_9719();
  }
  bank0_c6a1();
  return;
}



/* FUNCTION bank0_program_length_forwarder_e6b6 | CPU 0xe6b6 | body 0x0e6b6 | file 0x0e6ba
 */

void bank0_program_length_forwarder_e6b6(void)

{
  DAT_EXTMEM_0ad1 = DAT_EXTMEM_0ab1;
  DAT_EXTMEM_0ad2 = DAT_EXTMEM_0ab2;
  bank0_program_image_offset_db6a();
  return;
}



/* FUNCTION bank0_e6c9 | CPU 0xe6c9 | body 0x0e6c9 | file 0x0e6cd
 */

void bank0_e6c9(void)

{
  byte bVar1;
  
  do {
    bVar1 = DAT_EXTMEM_c006;
  } while ((bVar1 & 0x1f) != 0x10);
  do {
    bVar1 = DAT_EXTMEM_c00e;
  } while ((bVar1 & 7) != 0);
  return;
}



/* FUNCTION bank0_e6dc | CPU 0xe6dc | body 0x0e6dc | file 0x0e6e0
 */

void bank0_e6dc(char param_1)

{
  if (param_1 == '\x01') {
    bank0_bca8();
    return;
  }
  if ((DAT_EXTMEM_0b36 >> 4 & 1) != 0) {
    bank0_bc7c();
  }
  return;
}



/* FUNCTION bank0_e6ef | CPU 0xe6ef | body 0x0e6ef | file 0x0e6f3
 */

void bank0_e6ef(byte param_1)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xf7 | 8;
    bVar1 = DAT_EXTMEM_e764;
    DAT_EXTMEM_e764 = bVar1 & 0xfb;
  }
  return;
}



/* FUNCTION bank0_e701 | CPU 0xe701 | body 0x0e701 | file 0x0e705
 */

void bank0_e701(void)

{
  char cVar1;
  
  bank0_95a8();
  cVar1 = bank0_966b(0xd);
  if (cVar1 != '\0') {
    bank0_e747(0x27,0x10);
  }
  return;
}



/* FUNCTION bank0_e713 | CPU 0xe713 | body 0x0e713 | file 0x0e717
 */

void bank0_e713(void)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = bank0_a31f(0x37);
  common_0c29(bVar1 & 0x7f | 0x80);
  bank0_e769();
  return;
}



/* FUNCTION bank0_e716 | CPU 0xe716 | body 0x0e716 | file 0x0e71a
 */

void bank0_e716(void)

{
  byte bVar1;
  
  bVar1 = bank0_a31f(0x37);
  common_0c29(bVar1 & 0x7f | 0x80);
  bank0_e769();
  return;
}



/* FUNCTION bank0_enable_e725 | CPU 0xe725 | body 0x0e725 | file 0x0e729
 */

void bank0_enable_e725(void)

{
  DAT_EXTMEM_0866 = 0;
  DAT_EXTMEM_0867 = 0;
  DAT_EXTMEM_0b80 = 0;
  bank0_gpio_enable_e02e();
  bank0_c76f();
  return;
}



/* FUNCTION bank0_e736 | CPU 0xe736 | body 0x0e736 | file 0x0e73a
 */

void bank0_e736(void)

{
  byte bVar1;
  
  bank0_e457();
  do {
    bVar1 = DAT_EXTMEM_cc11;
  } while ((bVar1 >> 1 & 1) == 0);
  DAT_EXTMEM_cc11 = 2;
  return;
}



/* FUNCTION bank0_e747 | CPU 0xe747 | body 0x0e747 | file 0x0e74b
 */

void bank0_e747(undefined1 param_1,undefined1 param_2)

{
  char cVar1;
  char *pcVar2;
  
  DAT_EXTMEM_cc82 = param_1;
  DAT_EXTMEM_cc83 = param_2;
  pcVar2 = &DAT_EXTMEM_cc81;
  cVar1 = bank0_9590();
  *pcVar2 = cVar1 + -1;
  return;
}



/* FUNCTION bank0_e758 | CPU 0xe758 | body 0x0e758 | file 0x0e75c
 */

void bank0_e758(void)

{
  char cVar1;
  
  cVar1 = bank0_95a8();
  cVar1 = bank0_966b(cVar1 + -1);
  if (cVar1 != '\0') {
    bank0_e747(0x18,0x9c);
  }
  return;
}



/* FUNCTION bank0_e769 | CPU 0xe769 | body 0x0e769 | file 0x0e76d
 */

void bank0_e769(void)

{
  byte bVar1;
  
  bank0_a3a4(0x38);
  do {
    bVar1 = bank0_a318(0x38);
  } while ((bVar1 & 1) == 1);
  bank0_e62c();
  return;
}



/* FUNCTION bank0_e779 | CPU 0xe779 | body 0x0e779 | file 0x0e77d
 */

void bank0_e779(void)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  
  bVar1 = DAT_EXTMEM_b402;
  DAT_EXTMEM_0b95 = bVar1 & 2;
  puVar3 = &DAT_EXTMEM_0b95;
  uVar2 = bank0_cc66();
  *puVar3 = uVar2;
  return;
}



/* FUNCTION bank0_e788 | CPU 0xe788 | body 0x0e788 | file 0x0e78c
 */

void bank0_e788(void)

{
  byte bVar1;
  byte *pbVar2;
  
  pbVar2 = (byte *)&DAT_EXTMEM_0b95;
  if (DAT_EXTMEM_0b95 != '\0') {
    bVar1 = bank0_cc66();
    *pbVar2 = bVar1 | 2;
  }
  return;
}



/* FUNCTION bank0_e795 | CPU 0xe795 | body 0x0e795 | file 0x0e799
 */

void bank0_e795(void)

{
  char cVar1;
  char *pcVar2;
  
  pcVar2 = &DAT_EXTMEM_0b91;
  if (DAT_EXTMEM_0b91 == '\0') {
    cVar1 = bank0_bc9d(1);
    *pcVar2 = cVar1 + -1;
  }
  return;
}



/* FUNCTION bank0_e7a2 | CPU 0xe7a2 | body 0x0e7a2 | file 0x0e7a6
 */

void bank0_e7a2(void)

{
  if (DAT_EXTMEM_0b0a == '\0') {
    bank0_dba2();
    return;
  }
  bank0_bd94();
  return;
}



/* FUNCTION bank0_e7af | CPU 0xe7af | body 0x0e7af | file 0x0e7b3
 */

void bank0_e7af(void)

{
  bank0_e655();
  bank0_95af(0,0x10);
  bank0_e14d();
  return;
}



/* FUNCTION bank0_e7bc | CPU 0xe7bc | body 0x0e7bc | file 0x0e7c0
 */

void bank0_e7bc(void)

{
  byte bVar1;
  
  bVar1 = bank0_a333(0x37);
  common_0c29(bVar1 & 0x7f);
  bank0_e769();
  return;
}



/* FUNCTION bank0_e7c9 | CPU 0xe7c9 | body 0x0e7c9 | file 0x0e7cd
 */

void bank0_e7c9(void)

{
  DAT_INTMEM_65 = 0xf;
  DAT_INTMEM_60 = 0;
  bank0_ad3f();
  return;
}



/* FUNCTION bank0_e7d5 | CPU 0xe7d5 | body 0x0e7d5 | file 0x0e7d9
 */

void bank0_e7d5(byte param_1)

{
  byte bVar1;
  
  if ((param_1 & 1) != 0) {
    bVar1 = DAT_EXTMEM_c659;
    DAT_EXTMEM_c659 = bVar1 & 0xfe;
  }
  return;
}



/* FUNCTION bank0_e7e1 | CPU 0xe7e1 | body 0x0e7e1 | file 0x0e7e5
 */

void bank0_e7e1(void)

{
  bank0_bcdd();
  bank0_bc92(0xcc35);
  bank0_disable_e4fb();
  return;
}



/* FUNCTION bank0_e7ed | CPU 0xe7ed | body 0x0e7ed | file 0x0e7f1
 */

void bank0_e7ed(void)

{
  DAT_EXTMEM_0ae9 = 9;
  bank0_ae16();
  bank0_b65b();
  return;
}



/* FUNCTION bank0_e7f9 | CPU 0xe7f9 | body 0x0e7f9 | file 0x0e7fd
 */

void bank0_e7f9(void)

{
  DAT_EXTMEM_0b85 = 0;
  DAT_EXTMEM_0b86 = 0;
  DAT_EXTMEM_0b87 = 0;
  DAT_EXTMEM_0b88 = 0;
  return;
}



/* FUNCTION bank0_e805 | CPU 0xe805 | body 0x0e805 | file 0x0e809
 */

void bank0_e805(byte param_1)

{
  if ((param_1 & 1) != 0) {
    bank0_cc45(0xc659);
  }
  return;
}



/* FUNCTION bank0_e810 | CPU 0xe810 | body 0x0e810 | file 0x0e814
 */

void bank0_e810(void)

{
  bank0_c99b(0xc6a8);
  bank0_c9c5();
  return;
}



/* FUNCTION bank0_e81a | CPU 0xe81a | body 0x0e81a | file 0x0e81e
 */

void bank0_e81a(void)

{
  bank0_c99b(0xc6a8);
  bank0_c9c5();
  return;
}



/* FUNCTION bank0_e824 | CPU 0xe824 | body 0x0e824 | file 0x0e828
 */

void bank0_e824(void)

{
  DAT_EXTMEM_cc11 = 4;
  DAT_EXTMEM_cc11 = 2;
  return;
}



/* FUNCTION bank0_e82e | CPU 0xe82e | body 0x0e82e | file 0x0e832
 */

void bank0_e82e(void)

{
  DAT_EXTMEM_0a2a = 4;
  return;
}



/* FUNCTION bank0_e838 | CPU 0xe838 | body 0x0e838 | file 0x0e83c
 */

void bank0_e838(void)

{
  DAT_EXTMEM_086c = 0;
  bank0_c108();
  return;
}



/* FUNCTION bank0_e841 | CPU 0xe841 | body 0x0e841 | file 0x0e845
 */

void bank0_e841(void)

{
  DAT_EXTMEM_086c = 1;
  bank0_c108();
  return;
}



/* FUNCTION bank0_e84a | CPU 0xe84a | body 0x0e84a | file 0x0e84e
 */

void bank0_e84a(void)

{
  DAT_EXTMEM_cc81 = 4;
  bank0_bd94();
  return;
}



/* FUNCTION bank0_e853 | CPU 0xe853 | body 0x0e853 | file 0x0e857
 */

void bank0_e853(void)

{
  common_0c0b(5,0x28,2);
  return;
}



/* FUNCTION bank0_e855 | CPU 0xe855 | body 0x0e855 | file 0x0e859
 */

void bank0_e855(void)

{
  common_0c0b(5,0x28);
  return;
}



/* FUNCTION bank0_e85c | CPU 0xe85c | body 0x0e85c | file 0x0e860
 */

void bank0_e85c(void)

{
  DAT_INTMEM_60 = 1;
  bank0_ad3f();
  return;
}



/* FUNCTION bank0_e864 | CPU 0xe864 | body 0x0e864 | file 0x0e868
 */

void bank0_e864(void)

{
  bank0_9590(0xcc81);
  return;
}



/* FUNCTION bank0_e86b | CPU 0xe86b | body 0x0e86b | file 0x0e86f
 */

void bank0_e86b(void)

{
  bank0_9590(0xcc91);
  return;
}



/* FUNCTION bank0_e872 | CPU 0xe872 | body 0x0e872 | file 0x0e876
 */

void bank0_e872(void)

{
  DAT_EXTMEM_0b80 = 0;
  return;
}



/* FUNCTION bank0_e878 | CPU 0xe878 | body 0x0e878 | file 0x0e87c
 */

void bank0_e878(void)

{
  DAT_EXTMEM_0b80 = 0;
  return;
}



/* FUNCTION bank0_e87e | CPU 0xe87e | body 0x0e87e | file 0x0e882
 */

void bank0_e87e(void)

{
  bank0_c427(0);
  return;
}



/* FUNCTION bank0_e883 | CPU 0xe883 | body 0x0e883 | file 0x0e887
 */

void bank0_e883(void)

{
  bank0_c427(1);
  return;
}



/* FUNCTION bank0_e888 | CPU 0xe888 | body 0x0e888 | file 0x0e88c
 */

void bank0_e888(void)

{
  bank0_da7e();
  return;
}



/* FUNCTION bank0_e88c | CPU 0xe88c | body 0x0e88c | file 0x0e890
 */

void bank0_e88c(void)

{
  bank0_config_program_d3a1();
  return;
}



/* FUNCTION bank0_e890 | CPU 0xe890 | body 0x0e890 | file 0x0e894
 */

void bank0_e890(void)

{
  bank0_bc99();
  return;
}



/* FUNCTION bank0_e894 | CPU 0xe894 | body 0x0e894 | file 0x0e898
 */

void bank0_e894(void)

{
  return;
}



/* FUNCTION bank0_e897 | CPU 0xe897 | body 0x0e897 | file 0x0e89b
 */

void bank0_e897(void)

{
  return;
}



/* FUNCTION bank0_e89a | CPU 0xe89a | body 0x0e89a | file 0x0e89e
 */

void bank0_e89a(void)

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



/* FUNCTION bank0_e89d | CPU 0xe89d | body 0x0e89d | file 0x0e8a1
 */

void bank0_e89d(void)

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



/* FUNCTION bank0_e8a0 | CPU 0xe8a0 | body 0x0e8a0 | file 0x0e8a4
 */

void bank0_e8a0(void)

{
  return;
}



/* FUNCTION bank0_e8a1 | CPU 0xe8a1 | body 0x0e8a1 | file 0x0e8a5
 */

void bank0_e8a1(void)

{
  return;
}



/* FUNCTION bank0_e8a2 | CPU 0xe8a2 | body 0x0e8a2 | file 0x0e8a6
 */

void bank0_e8a2(void)

{
  return;
}



/* FUNCTION bank0_e8a3 | CPU 0xe8a3 | body 0x0e8a3 | file 0x0e8a7
 */

void bank0_e8a3(void)

{
  return;
}



/* FUNCTION bank0_e8a4 | CPU 0xe8a4 | body 0x0e8a4 | file 0x0e8a8
 */

void bank0_e8a4(void)

{
  return;
}



