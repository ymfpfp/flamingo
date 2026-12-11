/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank1_a074 | CPU 0xa074 | body 0x11fdf | file 0x11fe3
 */

void bank1_a074(char *param_1)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  
  cVar2 = '\0';
  DAT_INTMEM_4d = 0;
  do {
    cVar1 = -0x37;
    bVar3 = bank1_9a19(cVar2,0xc9);
    bVar4 = 1;
    cVar2 = BANK0_R7 + '\x01';
    while (cVar2 = cVar2 + -1, cVar2 != '\0') {
      bVar4 = bVar4 << 1;
    }
    if (((bVar4 & bVar3) != 0) && (param_1 = "4-43743f30eed2", DAT_EXTMEM_0712 == DAT_INTMEM_4d)) {
      bank1_c3e8();
      cVar2 = BANK0_R7 + '\x01';
      do {
        cVar2 = cVar2 + -1;
      } while (cVar2 != '\0');
      bank1_9a70(DAT_INTMEM_4d);
      cVar2 = BANK0_R7 + '\x01';
      do {
        cVar2 = cVar2 + -1;
      } while (cVar2 != '\0');
      bank1_9a70(DAT_INTMEM_4d + 4);
      param_1 = "4-43743f30eed2";
      DAT_EXTMEM_0712 = DAT_EXTMEM_0712 + 1 & 3;
      bVar4 = bank1_98b7();
      if ((bVar4 & 1) != 0) {
        bank1_e11a();
      }
    }
    bVar4 = DAT_INTMEM_4d;
    DAT_INTMEM_4d = DAT_INTMEM_4d + 1;
    cVar2 = bVar4 - 3;
  } while ((DAT_INTMEM_4d < 4) << 7 < '\0');
  bank1_d594();
  bVar4 = bank1_978d();
  if ((bVar4 & 1) != 1) {
    cVar1 = cVar1 + -1;
    bVar4 = common_0c0b(cVar1);
    if ((bVar4 & 1) != 0) {
      cVar2 = -0x27;
      common_54e9(0xd9,0x22,0xff);
      cVar1 = bank1_97a3(2);
      common_0c29(cVar1 + '\x01');
      bank1_9972(cVar2 + '\x01');
      bank1_96e3();
      common_0c29();
      bank1_dee5();
      goto LAB_CODE_a14a;
    }
  }
  bVar4 = bank1_978d();
  if (((bVar4 & 2) == 0) && (bVar4 = common_0c0b(cVar1 + -1,0), (bVar4 >> 1 & 1) != 0)) {
    cVar2 = -0x14;
    common_54e9(0xec,0x22,0xff);
    cVar1 = bank1_9711(2);
    common_0c29(cVar1 + -1);
    common_0c0b(cVar2 + '\x01');
    bank1_96e3();
    bank1_9816();
    bank1_e2ab();
  }
LAB_CODE_a14a:
  bVar4 = bank1_96e9();
  if ((bVar4 & 1) != 0) {
    common_0c29(1);
    common_54e9(0xff,0x22,0xff);
    bank1_eeba();
    bank1_988e();
  }
  bVar4 = bank1_9708();
  if ((bVar4 >> 1 & 1) != 0) {
    bank1_a5e6();
    common_0c29(2,0x26,0x28,2);
  }
  bVar4 = bank1_96ff();
  if ((bVar4 & 1) != 0) {
    common_0c29(1);
    common_54e9(0xd,0x23,0xff);
    bVar4 = bank1_9732();
    common_5365(bVar4 & 0xf);
    bank1_97ac();
    bank1_9802();
    bVar4 = bank1_986e();
    if ((bVar4 >> 1 == 0) || (bVar4 = common_0c0b(0xa1), (bVar4 & 0xf) == 2)) {
      bank1_988e();
    }
    bVar4 = bank1_986e();
    if ((bVar4 >> 1 == 0) || (bVar4 = bank1_973b(bVar4), (bVar4 & 0xf) == 2)) {
      bank1_9882();
    }
    param_1 = "";
    if (DAT_EXTMEM_0a22 != '\0') {
      call_bank0_d0d3(1);
    }
  }
  bVar4 = bank1_96ff();
  if ((bVar4 >> 1 & 1) != 0) {
    common_0c29(2);
    common_54e9(0x17,0x23,0xff);
    bVar4 = bank1_973b();
    common_5365(bVar4 & 0xf);
    bank1_97ac();
    bank1_9816();
    if (((DAT_EXTMEM_0819 & 1) == 0) || (bVar4 = common_0c0b(0xa0), (bVar4 & 0xf) == 2)) {
      bank1_988e();
    }
    if (((DAT_EXTMEM_0819 & 1) == 0) || (bVar4 = bank1_9732(), (bVar4 & 0xf) == 2)) {
      bank1_9882();
    }
    param_1 = "";
    if (DAT_EXTMEM_0a23 != '\0') {
      call_bank0_d0d3(2);
    }
  }
  bVar4 = bank1_96e9();
  if ((bVar4 >> 2 & 1) != 0) {
    common_0c29(4);
    common_54e9(0x21,0x23,0xff);
    param_1 = (char *)0xb6d;
    if ((DAT_EXTMEM_0b6d == '\0') && (bVar4 = bank1_98b5(), (bVar4 & 1) != 1)) {
      bank1_e2ab();
    }
  }
  bVar4 = bank1_96e9();
  if ((bVar4 >> 5 & 1) != 0) {
    common_0c29(0x20);
    common_54e9(0x2b,0x23,0xff);
    bVar4 = bank1_986e();
    if (((bVar4 >> 1 != 0) && (param_1 = (char *)0xb6d, DAT_EXTMEM_0b6d == '\0')) &&
       (bVar4 = bank1_98b5(bVar4), (bVar4 & 1) != 1)) {
      bank1_e2ab();
    }
  }
  bVar4 = bank1_96e9();
  if ((bVar4 >> 3 & 1) != 0) {
    common_0c29(8);
    common_54e9(0x35,0x23,0xff);
    bank1_e2ab();
  }
  bVar4 = bank1_96e9();
  if ((bVar4 >> 6 & 1) != 0) {
    common_0c29(0x40);
    common_54e9(0x43,0x23,0xff);
    bank1_e2ab();
  }
  bVar4 = bank1_9708();
  if ((bVar4 >> 2 & 1) != 0) {
    common_0c29(4);
    common_54e9(0x51,0x23,0xff);
    bank1_989a();
    bank1_9720(0x80);
    bank1_d6a1();
    bank1_e2ab();
  }
  bVar4 = bank1_9708();
  if ((bVar4 >> 4 & 1) != 0) {
    common_0c29(0x10);
    common_54e9(0x5e,0x23,0xff);
    bank1_989a();
    bank1_9720(0xa0);
    bank1_d6a1();
    common_0c29(0x40,0x5a,0x28,2);
    cVar2 = bank1_9a40();
    *param_1 = cVar2;
  }
  bVar4 = bank1_96ff();
  if ((bVar4 >> 4 & 1) != 0) {
    common_0c29(0x10);
    common_54e9(0x6b,0x23,0xff);
  }
  bVar4 = bank1_96ff();
  if ((bVar4 >> 5 & 1) != 0) {
    common_0c29(0x20);
    common_54e9(0x79,0x23,0xff);
  }
  cVar2 = common_0c0b(0xf6,0x28,2);
  if (cVar2 < '\0') {
    call_bank0_d557();
  }
  return;
}



/* FUNCTION bank1_a335 | CPU 0xa335 | body 0x122a0 | file 0x122a4
 */

undefined1 bank1_a335(char param_1)

{
  bool bVar1;
  char cVar2;
  byte bVar3;
  undefined1 uVar4;
  byte bVar5;
  code cVar6;
  undefined1 *puVar7;
  byte *pbVar8;
  code *pcVar9;
  short sVar10;
  
  DAT_INTMEM_3c = bank1_a9e6();
  bank1_aa24();
  DAT_INTMEM_3d = bank1_a9ef();
  bank1_aa24();
  DAT_INTMEM_3e = bank1_a9ef();
  common_4011();
  if (param_1 != '\0') {
    if (DAT_EXTMEM_0b58 == '\0') {
      return 0;
    }
    DAT_EXTMEM_0b58 = '\0';
    DAT_EXTMEM_d80c = 0;
    bank1_aba6();
  }
  puVar7 = (undefined1 *)0x9000;
  bVar5 = DAT_EXTMEM_9000;
  if ((bVar5 & 1) != 0) {
    bank1_aa24();
    bank1_aa9a();
    uVar4 = *puVar7;
    puVar7 = puVar7 + 1;
    common_0dfc(0x6b,0,0,uVar4,*puVar7);
  }
  cVar2 = ' ';
  common_449a();
  if (cVar2 != '\0') {
    return DAT_EXTMEM_0214;
  }
  if ((DAT_INTMEM_3c & 1) != 1) {
    if (DAT_INTMEM_3d != 0) {
LAB_CODE_a51e:
      common_559a();
      uVar4 = bank1_aa0a();
      return uVar4;
    }
    call_bank0_e255();
    if (cVar2 == '\0') {
      DAT_EXTMEM_01b6 = 0x80;
    }
    else {
      DAT_EXTMEM_01b6 = 0;
    }
    if (DAT_EXTMEM_0b2f == '\0') {
      DAT_EXTMEM_01b6 = 0x80;
    }
    DAT_INTMEM_3b = 0;
    do {
      bank1_aa00(*(undefined1 *)
                  CONCAT11('\x01' - (((0x4a < DAT_INTMEM_3b) << 7) >> 7),DAT_INTMEM_3b + 0xb5));
      DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
    } while (DAT_INTMEM_3b != 0x4c);
    pcVar9 = (code *)0x9000;
    bVar5 = DAT_EXTMEM_9000;
    if ((bVar5 & 1) != 0) {
      pcVar9 = bank1_8000 + 7;
      DAT_EXTMEM_8007 = 2;
    }
    cVar2 = bank1_aa5d(0x26);
    if (cVar2 == '\0') {
      bVar5 = bank1_ab8c();
      if ((bVar5 >> 1 & 1) == 0) {
        cVar6 = (code)0x64;
      }
      else {
        cVar6 = (code)0x66;
      }
      *pcVar9 = cVar6;
      pcVar9[1] = (code)0x24;
    }
    else {
      cVar2 = bank1_aa5d(0x28);
      if (cVar2 == '\0') {
        DAT_EXTMEM_8024 = DAT_EXTMEM_0454;
        DAT_EXTMEM_8025 = DAT_EXTMEM_0453;
        DAT_EXTMEM_8026 = DAT_EXTMEM_0456;
        DAT_EXTMEM_8027 = DAT_EXTMEM_0455;
      }
      else {
        cVar2 = bank1_aa5e(0,0x2e);
        if (cVar2 == '\0') {
          bVar5 = bank1_ab8c();
          if ((bVar5 >> 1 & 1) == 0) {
            cVar6 = (code)0x64;
          }
          else {
            cVar6 = (code)0x66;
          }
          *pcVar9 = cVar6;
          pcVar9[1] = (code)0x24;
          sVar10 = -0x7fda;
          bank1_ab97(0,0x8026);
          bank1_ab97(sVar10 + 1);
        }
      }
    }
    cVar2 = 'L';
    bVar1 = false;
    goto LAB_CODE_a5db;
  }
  if (DAT_INTMEM_3d == 0) {
    DAT_INTMEM_3b = DAT_INTMEM_3d;
    do {
      bank1_aaf8(&UNK_CODE_5d11);
      bank1_aa00();
      DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
    } while (DAT_INTMEM_3b != 10);
    cVar2 = '\n';
  }
  else {
    if (DAT_INTMEM_3d == 0x80) {
      DAT_INTMEM_3b = 0;
      do {
        DAT_EXTMEM_0ab3 =
             *(char *)CONCAT11('\x04' - (((0xa2 < DAT_INTMEM_3b) << 7) >> 7),DAT_INTMEM_3b + 0x5d);
        if (DAT_EXTMEM_0ab3 == '\0') break;
        bank1_aa00(DAT_EXTMEM_0ab3);
        DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
      } while (DAT_INTMEM_3b != 0x14);
      DAT_EXTMEM_8000 = 0;
      DAT_EXTMEM_8001 = 0x80;
      DAT_EXTMEM_8002 = 0;
      DAT_EXTMEM_8003 = DAT_INTMEM_3b;
      bVar1 = 0xfb < DAT_INTMEM_3b;
      cVar2 = DAT_INTMEM_3b + 4;
      goto LAB_CODE_a5db;
    }
    if (DAT_INTMEM_3d != 0x83) {
      if (DAT_INTMEM_3d == 0xb0) {
        DAT_INTMEM_3b = 0;
        do {
          bank1_ab7c(&UNK_CODE_5d2b);
          bank1_aa00();
          DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
        } while (DAT_INTMEM_3b != 0x40);
        pbVar8 = &DAT_EXTMEM_06a9;
        uVar4 = DAT_EXTMEM_05cf;
        bank1_aa77(DAT_EXTMEM_05cf);
        if (*pbVar8 != 0) {
          bank1_aa8f(uVar4);
          DAT_INTMEM_3b = *pbVar8;
          bVar5 = 0x10;
          cVar2 = BANK0_R7 + '\x01';
          while (cVar2 = cVar2 + -1, cVar2 != '\0') {
            bVar5 = bVar5 >> 1;
          }
          DAT_EXTMEM_800a = bVar5;
          bVar3 = (&DAT_CODE_5d08)[DAT_INTMEM_3b] & 0x10;
          cVar2 = BANK0_R5 + '\x01';
          while (cVar2 = cVar2 + -1, cVar2 != '\0') {
            bVar3 = bVar3 << 1;
          }
          DAT_EXTMEM_800b = bVar3;
          DAT_EXTMEM_800e = bVar5;
          pbVar8 = (byte *)0x800f;
          DAT_EXTMEM_800f = bVar3;
        }
        cVar2 = bank1_ab41();
        if (cVar2 == '\x04') {
          bank1_aa7d();
          if ((*pbVar8 >> 2 & 1) != 0) {
            DAT_EXTMEM_8014 = 8;
            DAT_EXTMEM_8015 = 0;
            DAT_EXTMEM_8016 = 0;
            DAT_EXTMEM_8017 = 0;
            DAT_EXTMEM_801b = 1;
          }
        }
        cVar2 = '@';
        bVar1 = false;
      }
      else if (DAT_INTMEM_3d == 0xb1) {
        DAT_INTMEM_3b = '\0';
        do {
          bank1_ab84(DAT_INTMEM_3b);
          *puVar7 = 0;
          DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
        } while (DAT_INTMEM_3b != '@');
        DAT_INTMEM_3b = 0;
        do {
          bank1_ab7c(&UNK_CODE_5d6b);
          bank1_aa00();
          DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
        } while (DAT_INTMEM_3b != 0xc);
        cVar2 = '@';
        bVar1 = false;
      }
      else {
        if (DAT_INTMEM_3d != 0xb2) goto LAB_CODE_a51e;
        DAT_INTMEM_3b = 0;
        do {
          pbVar8 = &DAT_CODE_5d77;
          bank1_aa00(DAT_INTMEM_3b,(&DAT_CODE_5d77)[DAT_INTMEM_3b]);
          DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
        } while (DAT_INTMEM_3b != 8);
        cVar2 = bank1_ab41();
        if (cVar2 == '\x04') {
          bank1_aa7d();
          if ((*pbVar8 >> 2 & 1) != 0) {
            DAT_EXTMEM_8005 = 0x80;
          }
        }
        cVar2 = '\b';
        bVar1 = false;
      }
      goto LAB_CODE_a5db;
    }
    DAT_INTMEM_3b = 0;
    do {
      bank1_aaf8(&UNK_CODE_5d1b);
      bank1_aa00();
      DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
    } while (DAT_INTMEM_3b != 0x10);
    cVar2 = '\x10';
  }
  bVar1 = false;
LAB_CODE_a5db:
  common_0dfc(9,0,0,bVar1,cVar2);
  uVar4 = common_4326(0);
  return uVar4;
}



/* FUNCTION bank1_a5e6 | CPU 0xa5e6 | body 0x12551 | file 0x12555
 */

void bank1_a5e6(char param_1)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  byte bVar4;
  char cVar5;
  undefined1 *puVar6;
  byte *pbVar7;
  
  common_54e9(0xb6,0x22,0xff);
  DAT_EXTMEM_0acd = DAT_EXTMEM_09c8;
  DAT_EXTMEM_0ace = DAT_EXTMEM_09c9;
  DAT_EXTMEM_0acf = DAT_EXTMEM_09ca;
  DAT_EXTMEM_0ad0 = DAT_EXTMEM_09cb;
  if (-1 < (char)DAT_EXTMEM_09cb) {
    return;
  }
  DAT_EXTMEM_0ad2 = DAT_EXTMEM_09c8;
  DAT_EXTMEM_0ad3 = DAT_EXTMEM_09c9;
  bVar2 = DAT_EXTMEM_09ca & 7;
  DAT_EXTMEM_0ad7 = DAT_EXTMEM_09ca >> 4;
  DAT_EXTMEM_0ad5 = DAT_EXTMEM_09cb & 1;
  DAT_EXTMEM_0ad6 = (&DAT_CODE_2424)[DAT_EXTMEM_09c8];
  DAT_EXTMEM_0ad4 = bVar2;
  if (bVar2 != 0) {
    if ((bVar2 != 1) && (bVar2 != 2)) {
      DAT_EXTMEM_0acd = DAT_EXTMEM_09c8;
      DAT_EXTMEM_0ace = DAT_EXTMEM_09c9;
      DAT_EXTMEM_0acf = DAT_EXTMEM_09ca;
      DAT_EXTMEM_0ad0 = DAT_EXTMEM_09cb;
      DAT_EXTMEM_0ad2 = DAT_EXTMEM_09c8;
      DAT_EXTMEM_0ad3 = DAT_EXTMEM_09c9;
      return;
    }
    DAT_EXTMEM_074b = 1;
    if (DAT_EXTMEM_0ad5 != 0) {
      DAT_EXTMEM_0ad1 = '\0';
      while ((bVar4 = bank1_998e(), bVar4 < bVar2 && (bVar4 != 0x40))) {
        puVar6 = &DAT_EXTMEM_0ad1;
        bank1_98be();
        uVar1 = *puVar6;
        bank1_9a01(uVar1);
        bVar4 = bank1_98f0(uVar1);
        common_0c29(*(undefined1 *)CONCAT11('\t' - (((0x32 < bVar4) << 7) >> 7),bVar4 - 0x33),
                    bVar2 + 3,param_1 + (')' - (((0xfc < bVar2) << 7) >> 7)));
        bVar2 = bank1_98e9(4,*(undefined1 *)
                              CONCAT11('\t' - (((0x31 < bVar4) << 7) >> 7),bVar4 - 0x32));
        pbVar7 = (byte *)CONCAT11('\t' - (((0x30 < bVar2) << 7) >> 7),bVar2 - 0x31);
        bVar2 = *pbVar7;
        cVar5 = bank1_98e9(5);
        *pbVar7 = cVar5 + 4;
      }
    }
    if (DAT_EXTMEM_0ad4 == 1) {
      DAT_EXTMEM_0adb = bank1_99dd(DAT_EXTMEM_0739 | 1);
      bank1_e2f9();
      return;
    }
    DAT_EXTMEM_0adb = bank1_99dd(DAT_EXTMEM_0ad7);
    bank1_e20c();
    return;
  }
  if (DAT_EXTMEM_0ad5 == 0) {
    cVar5 = DAT_EXTMEM_09c8 - 0x13;
    if (DAT_EXTMEM_09c8 < 0x13) {
      cVar3 = bank1_979a();
      cVar5 = '\0';
      if (cVar3 != '\0') {
        bank1_9a69();
        bVar2 = bank1_979a();
        if (bVar2 + 1 <= DAT_EXTMEM_0ad3) {
          DAT_EXTMEM_0ad3 = bVar2;
        }
        DAT_EXTMEM_0ad1 = '\0';
        while( true ) {
          pbVar7 = (byte *)&DAT_EXTMEM_0ad1;
          bVar4 = bank1_998e();
          cVar5 = bVar4 - bVar2;
          if (bVar2 <= bVar4) break;
          bVar2 = *pbVar7;
          puVar6 = &DAT_EXTMEM_0ad6;
          uVar1 = bank1_96c3();
          bank1_98c2();
          *puVar6 = uVar1;
          DAT_EXTMEM_0ad1 = DAT_EXTMEM_0ad1 + '\x01';
        }
        goto LAB_CODE_a710;
      }
    }
    uVar1 = 0xce;
  }
  else {
    cVar5 = DAT_EXTMEM_09c8 - 0x13;
    if (DAT_EXTMEM_09c8 < 0x13) {
      bVar2 = DAT_EXTMEM_09c8;
      bank1_9a69(cVar5);
      cVar3 = bank1_979a();
      cVar5 = '\0';
      if (((cVar3 != '\0') &&
          (cVar5 = '\0', *(char *)CONCAT11('\a' - (((0xd9 < bVar2) << 7) >> 7),bVar2 + 0x26) != '\0'
          )) && (cVar5 = DAT_EXTMEM_0ad3 - (cVar3 + 1U), (DAT_EXTMEM_0ad3 < cVar3 + 1U) << 7 < '\0')
         ) {
        DAT_EXTMEM_0ad1 = '\0';
        while( true ) {
          puVar6 = &DAT_EXTMEM_0ad1;
          bVar4 = bank1_998e();
          cVar5 = bVar4 - bVar2;
          if (bVar2 <= bVar4) break;
          bank1_98be();
          uVar1 = *puVar6;
          puVar6 = &DAT_EXTMEM_0ad6;
          bank1_9918();
          *puVar6 = uVar1;
          DAT_EXTMEM_0ad1 = DAT_EXTMEM_0ad1 + '\x01';
        }
LAB_CODE_a710:
        bank1_9a69(cVar5);
        DAT_EXTMEM_0ace = bank1_979a();
        goto LAB_CODE_a71a;
      }
    }
    uVar1 = 0xc3;
  }
  common_54e9(cVar5,uVar1,0x22,0xff);
  DAT_EXTMEM_0ace = 0;
  DAT_EXTMEM_0ad0 = DAT_EXTMEM_0ad0 | 4;
LAB_CODE_a71a:
  DAT_EXTMEM_0ad0 = DAT_EXTMEM_0ad0 & 0x7f;
  DAT_EXTMEM_09c8 = DAT_EXTMEM_0acd;
  DAT_EXTMEM_09c9 = DAT_EXTMEM_0ace;
  bank1_994e(&UNK_CODE_0acf,DAT_EXTMEM_0ad0);
  common_0c29();
  return;
}



/* FUNCTION bank1_a7df | CPU 0xa7df | body 0x1274a | file 0x1274e
 */

void bank1_a7df(char param_1)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  byte *pbVar4;
  undefined1 *puVar5;
  
  if (DAT_EXTMEM_0779 == '\x10') {
    cVar2 = '\f';
    bank1_edea(0,3);
    if (cVar2 == '\x01') {
      DAT_EXTMEM_0779 = 0x11;
      return;
    }
    return;
  }
  if (DAT_EXTMEM_0779 != '\x11') {
    if (DAT_EXTMEM_0779 == '\0') {
      bank1_eb32(0,4);
      return;
    }
    return;
  }
  bank1_ed79();
  DAT_INTMEM_21 = param_1;
  if (param_1 == '\x02') {
    DAT_EXTMEM_0779 = 0x10;
    return;
  }
  if (param_1 != '\0') {
    return;
  }
  if (DAT_EXTMEM_0798 != '\f') {
    DAT_EXTMEM_0779 = 0x10;
    return;
  }
  if (DAT_EXTMEM_0ae5 != '\0') {
    if ((((DAT_EXTMEM_0799 & 0x7f) == 2) || ((DAT_EXTMEM_081b & 1) == 0)) ||
       ((DAT_EXTMEM_0afa != '\0' && (DAT_EXTMEM_0af9 == '\0')))) {
      DAT_EXTMEM_0797 = '\0';
    }
    else {
      bank1_982e(0xed);
      common_0c29();
    }
  }
  if (DAT_EXTMEM_0797 == '\0') {
    bank1_e41a();
  }
  if ((DAT_EXTMEM_0797 == '\0') && (DAT_EXTMEM_0afa != '\0')) {
    common_54e9(0x92,0x22,0xff);
    DAT_EXTMEM_0739 = 0;
  }
  else {
    common_54e9(0x87,0x22,0xff);
    DAT_EXTMEM_0739 = 4;
  }
  if (((DAT_EXTMEM_079b & 1) != 0) && ((DAT_EXTMEM_081a & 1) != 0)) {
    DAT_EXTMEM_0819 = DAT_EXTMEM_0819 & 0xfe | 1;
  }
  if (((DAT_EXTMEM_079b >> 1 & 1) != 0) && (pbVar4 = &DAT_EXTMEM_081a, (DAT_EXTMEM_081a & 2) != 0))
  {
    bVar1 = bank1_9a40();
    *pbVar4 = bVar1 | 2;
  }
  if (((((DAT_EXTMEM_079b >> 4 & 1) == 0) || ((DAT_EXTMEM_081a & 0x10) == 0)) ||
      ((DAT_EXTMEM_0819 & 1) == 0)) || ((DAT_EXTMEM_0819 & 2) == 0)) {
    DAT_EXTMEM_0772 = 0;
  }
  else {
    DAT_EXTMEM_0772 = 1;
  }
  if (((DAT_EXTMEM_079b >> 5 & 1) != 0) && ((DAT_EXTMEM_081a & 0x20) != 0)) {
    DAT_EXTMEM_0771 = '\x02';
  }
  DAT_EXTMEM_0784 = 0;
  DAT_EXTMEM_0785 = 0;
  if (DAT_EXTMEM_0771 == '\x02') {
    if ((-1 < (char)DAT_EXTMEM_079b) || (-1 < (char)DAT_EXTMEM_081a)) goto LAB_CODE_a960;
    puVar5 = &DAT_EXTMEM_0785;
  }
  else if (((DAT_EXTMEM_0ae6 == '\0') || ((DAT_EXTMEM_079b >> 6 & 1) == 0)) ||
          (cVar2 = bank1_9a0d(), cVar2 == '\0')) {
    if ((DAT_EXTMEM_0ae5 == '\0') ||
       (((DAT_EXTMEM_079b >> 6 & 1) != 1 && (cVar2 = bank1_9a0d(), cVar2 == '\0'))))
    goto LAB_CODE_a960;
    puVar5 = &DAT_EXTMEM_0784;
  }
  else {
    puVar5 = &DAT_EXTMEM_0784;
  }
  *puVar5 = 1;
LAB_CODE_a960:
  call_bank0_daf5(DAT_EXTMEM_0785,DAT_EXTMEM_0784);
  cVar2 = bank1_9a20();
  if (cVar2 == '\0') {
    bVar1 = bank1_96de(0x65,0x28,2);
    bVar1 = bVar1 & 0x7f;
  }
  else {
    bVar1 = common_0c0b();
    bVar1 = bank1_96e3(bVar1 & 0xbf | 0x40);
    bVar1 = bVar1 & 0x7f | 0x80;
  }
  common_0c29(bVar1);
  if (DAT_EXTMEM_0771 == '\x01') {
    DAT_INTMEM_22 = 0;
    do {
      puVar5 = &DAT_EXTMEM_2447;
      uVar3 = (&DAT_CODE_2447)[DAT_INTMEM_22];
      bank1_99f2(DAT_INTMEM_22 + 0x3b);
      *puVar5 = uVar3;
      DAT_INTMEM_22 = DAT_INTMEM_22 + 1;
    } while (DAT_INTMEM_22 != 0x10);
  }
  bank1_c4e0();
  call_bank0_e0ac(DAT_EXTMEM_0772);
  call_bank0_e231(DAT_EXTMEM_0ae5);
  call_bank0_c08e();
  DAT_EXTMEM_0779 = 0;
  return;
}



/* FUNCTION bank1_a9cb | CPU 0xa9cb | body 0x12936 | file 0x1293a
 */

void bank1_a9cb(byte param_1,char param_2)

{
  byte bVar1;
  undefined1 *puVar2;
  
  common_0e20();
  bVar1 = param_1 + 0x12;
  puVar2 = (undefined1 *)CONCAT11(param_2 - (((0xed < param_1) << 7) >> 7),bVar1);
  DAT_INTMEM_3d = *puVar2;
  DAT_INTMEM_3e = puVar2[1];
  DAT_INTMEM_3c = 0;
  DAT_INTMEM_3b = 0;
  common_0e20(7);
  common_0c0b(bVar1 + 0x10,param_2 - (((0xef < bVar1) << 7) >> 7));
  return;
}



/* FUNCTION bank1_a9e6 | CPU 0xa9e6 | body 0x12951 | file 0x12955
 */

void bank1_a9e6(byte param_1,char param_2)

{
  common_0e20(7);
  common_0c0b(param_1 + 0x10,param_2 - (((0xef < param_1) << 7) >> 7));
  return;
}



/* FUNCTION bank1_a9ef | CPU 0xa9ef | body 0x1295a | file 0x1295e
 */

void bank1_a9ef(undefined1 param_1,char param_2)

{
  char in_PSW;
  
  common_0c0b(param_1,param_2 - (in_PSW >> 7));
  return;
}



/* FUNCTION bank1_a9f6 | CPU 0xa9f6 | body 0x12961 | file 0x12965
 */

void bank1_a9f6(void)

{
  *(undefined *)CONCAT11(0x80,DAT_INTMEM_3b) = (&UNK_CODE_5d7f)[DAT_INTMEM_3b];
  return;
}



/* FUNCTION bank1_a9f9 | CPU 0xa9f9 | body 0x12964 | file 0x12968
 */

void bank1_a9f9(short param_1)

{
  *(undefined1 *)CONCAT11(0x80,DAT_INTMEM_3b) = *(undefined1 *)(param_1 + (ushort)DAT_INTMEM_3b);
  return;
}



/* FUNCTION bank1_a9fb | CPU 0xa9fb | body 0x12966 | file 0x1296a
 */

void bank1_a9fb(byte param_1,short param_2)

{
  *(undefined1 *)CONCAT11(0x80,DAT_INTMEM_3b) = *(undefined1 *)(param_2 + (ushort)param_1);
  return;
}



/* FUNCTION bank1_aa00 | CPU 0xaa00 | body 0x1296b | file 0x1296f
 */

void bank1_aa00(undefined1 param_1,undefined1 param_2)

{
  char in_PSW;
  
  *(undefined1 *)CONCAT11(-0x80 - (in_PSW >> 7),param_1) = param_2;
  return;
}



/* FUNCTION bank1_aa0a | CPU 0xaa0a | body 0x12975 | file 0x12979
 */

void bank1_aa0a(void)

{
  common_0dbb(0x6b);
  common_0dfc(0x6f);
  return;
}



/* FUNCTION bank1_aa17 | CPU 0xaa17 | body 0x12982 | file 0x12986
 */

void bank1_aa17(undefined1 param_1)

{
  common_0e14(param_1,&UNK_CODE_06ae,0x14);
  return;
}



/* FUNCTION bank1_aa18 | CPU 0xaa18 | body 0x12983 | file 0x12987
 */

void bank1_aa18(void)

{
  common_0e14(&UNK_CODE_06ae,0x14);
  return;
}



/* FUNCTION bank1_aa1b | CPU 0xaa1b | body 0x12986 | file 0x1298a
 */

void bank1_aa1b(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aa21 | CPU 0xaa21 | body 0x1298c | file 0x12990
 */

undefined1 bank1_aa21(byte param_1,byte *param_2,undefined1 param_3)

{
  *param_2 = param_1 & 1;
  common_0e20(7);
  return param_3;
}



/* FUNCTION bank1_aa23 | CPU 0xaa23 | body 0x1298e | file 0x12992
 */

undefined1 bank1_aa23(undefined1 param_1,undefined1 *param_2,undefined1 param_3)

{
  *param_2 = param_1;
  common_0e20(7);
  return param_3;
}



/* FUNCTION bank1_aa24 | CPU 0xaa24 | body 0x1298f | file 0x12993
 */

undefined1 bank1_aa24(undefined1 param_1)

{
  common_0e20(7);
  return param_1;
}



/* FUNCTION bank1_aa2c | CPU 0xaa2c | body 0x12997 | file 0x1299b
 */

void bank1_aa2c(undefined1 *param_1,undefined1 param_2,undefined1 param_3)

{
  *param_1 = param_3;
  common_0e14(param_2,
              "https://support.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
              ,0x14);
  return;
}



/* FUNCTION bank1_aa2f | CPU 0xaa2f | body 0x1299a | file 0x1299e
 */

void bank1_aa2f(void)

{
  common_0e14("https://support.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
              ,0x14);
  return;
}



/* FUNCTION bank1_aa32 | CPU 0xaa32 | body 0x1299d | file 0x129a1
 */

void bank1_aa32(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aa38 | CPU 0xaa38 | body 0x129a3 | file 0x129a7
 */

void bank1_aa38(void)

{
  common_0dfc(9,0,0,0,0x80);
  return;
}



/* FUNCTION bank1_aa3a | CPU 0xaa3a | body 0x129a5 | file 0x129a9
 */

void bank1_aa3a(void)

{
  common_0dfc(9,0,0,0);
  return;
}



/* FUNCTION bank1_aa3b | CPU 0xaa3b | body 0x129a6 | file 0x129aa
 */

void bank1_aa3b(undefined1 param_1)

{
  common_0dfc(9,param_1,param_1,param_1);
  return;
}



/* FUNCTION bank1_aa3c | CPU 0xaa3c | body 0x129a7 | file 0x129ab
 */

void bank1_aa3c(undefined1 param_1)

{
  common_0dfc(9,param_1,param_1);
  return;
}



/* FUNCTION bank1_aa43 | CPU 0xaa43 | body 0x129ae | file 0x129b2
 */

void bank1_aa43(undefined1 param_1)

{
  common_0e14(param_1,&UNK_CODE_06aa,0x14);
  return;
}



/* FUNCTION bank1_aa44 | CPU 0xaa44 | body 0x129af | file 0x129b3
 */

void bank1_aa44(void)

{
  common_0e14(&UNK_CODE_06aa,0x14);
  return;
}



/* FUNCTION bank1_aa47 | CPU 0xaa47 | body 0x129b2 | file 0x129b6
 */

void bank1_aa47(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aa4d | CPU 0xaa4d | body 0x129b8 | file 0x129bc
 */

void bank1_aa4d(void)

{
  common_0e14(&UNK_CODE_06ad,0x14);
  return;
}



/* FUNCTION bank1_aa50 | CPU 0xaa50 | body 0x129bb | file 0x129bf
 */

void bank1_aa50(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aa56 | CPU 0xaa56 | body 0x129c1 | file 0x129c5
 */

void bank1_aa56(undefined1 param_1)

{
  common_0e14(param_1,0x14);
  return;
}



/* FUNCTION bank1_aa57 | CPU 0xaa57 | body 0x129c2 | file 0x129c6
 */

void bank1_aa57(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aa5d | CPU 0xaa5d | body 0x129c8 | file 0x129cc
 */

void bank1_aa5d(void)

{
  common_0dd3(0x6b,0,0,0);
  common_0d65();
  return;
}



/* FUNCTION bank1_aa5e | CPU 0xaa5e | body 0x129c9 | file 0x129cd
 */

void bank1_aa5e(undefined1 param_1)

{
  common_0dd3(0x6b,param_1,param_1,param_1);
  common_0d65();
  return;
}



/* FUNCTION bank1_aa6a | CPU 0xaa6a | body 0x129d5 | file 0x129d9
 */

void bank1_aa6a(void)

{
  common_0dfc(0x6b,0,0,0,0);
  return;
}



/* FUNCTION bank1_aa6c | CPU 0xaa6c | body 0x129d7 | file 0x129db
 */

void bank1_aa6c(undefined1 param_1)

{
  common_0dfc(0x6b,param_1,param_1,param_1);
  return;
}



/* FUNCTION bank1_aa6d | CPU 0xaa6d | body 0x129d8 | file 0x129dc
 */

void bank1_aa6d(undefined1 param_1)

{
  common_0dfc(0x6b,param_1,param_1);
  return;
}



/* FUNCTION bank1_aa74 | CPU 0xaa74 | body 0x129df | file 0x129e3
 */

void bank1_aa74(void)

{
  common_0e14("s://support.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
              ,0x14);
  return;
}



/* FUNCTION bank1_aa77 | CPU 0xaa77 | body 0x129e2 | file 0x129e6
 */

void bank1_aa77(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aa7d | CPU 0xaa7d | body 0x129e8 | file 0x129ec
 */

char bank1_aa7d(void)

{
  return '\x06' - (((0x13U < (byte)(DAT_EXTMEM_05ce * '\t')) << 7) >> 7);
}



/* FUNCTION bank1_aa81 | CPU 0xaa81 | body 0x129ec | file 0x129f0
 */

char bank1_aa81(char param_1)

{
  return '\x06' - (((0x13U < (byte)(param_1 * '\t')) << 7) >> 7);
}



/* FUNCTION bank1_aa8f | CPU 0xaa8f | body 0x129fa | file 0x129fe
 */

void bank1_aa8f(void)

{
  common_0e14("ttps://support.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
              ,0x14);
  return;
}



/* FUNCTION bank1_aa92 | CPU 0xaa92 | body 0x129fd | file 0x12a01
 */

void bank1_aa92(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aa98 | CPU 0xaa98 | body 0x12a03 | file 0x12a07
 */

char bank1_aa98(byte param_1,char param_2)

{
  return param_2 - (((0xee < param_1) << 7) >> 7);
}



/* FUNCTION bank1_aa9a | CPU 0xaa9a | body 0x12a05 | file 0x12a09
 */

char bank1_aa9a(char param_1)

{
  char in_PSW;
  
  return param_1 - (in_PSW >> 7);
}



/* FUNCTION bank1_aaa2 | CPU 0xaaa2 | body 0x12a0d | file 0x12a11
 */

char bank1_aaa2(char param_1,byte param_2,byte param_3,char param_4)

{
  common_0dc7();
  return param_1 + (-1 - ((CARRY1(param_2,0xff - ((CARRY1(param_3,0xff - (((param_4 != '\0') << 7)
                                                                         >> 7)) << 7) >> 7)) << 7)
                         >> 7));
}



/* FUNCTION bank1_aab5 | CPU 0xaab5 | body 0x12a20 | file 0x12a24
 */

void bank1_aab5(undefined1 param_1,undefined1 param_2)

{
  common_0e14(param_2,0x14,param_1);
  return;
}



/* FUNCTION bank1_aab7 | CPU 0xaab7 | body 0x12a22 | file 0x12a26
 */

void bank1_aab7(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aabd | CPU 0xaabd | body 0x12a28 | file 0x12a2c
 */

void bank1_aabd(void)

{
  common_0dd3(0x6b,0,1,0,0);
  common_0d65();
  return;
}



/* FUNCTION bank1_aac2 | CPU 0xaac2 | body 0x12a2d | file 0x12a31
 */

void bank1_aac2(undefined1 param_1)

{
  common_0dd3(0x6b,param_1);
  common_0d65();
  return;
}



/* FUNCTION bank1_aacc | CPU 0xaacc | body 0x12a37 | file 0x12a3b
 */

char bank1_aacc(byte param_1)

{
  return -0x10 - ((CARRY1(param_1,DAT_INTMEM_25) << 7) >> 7);
}



/* FUNCTION bank1_aace | CPU 0xaace | body 0x12a39 | file 0x12a3d
 */

char bank1_aace(void)

{
  char in_PSW;
  
  return -0x10 - (in_PSW >> 7);
}



/* FUNCTION bank1_aad6 | CPU 0xaad6 | body 0x12a41 | file 0x12a45
 */

char bank1_aad6(void)

{
  return '\x06' - (((0x11U < (byte)(DAT_EXTMEM_05ce * '\t')) << 7) >> 7);
}



/* FUNCTION bank1_aada | CPU 0xaada | body 0x12a45 | file 0x12a49
 */

char bank1_aada(char param_1)

{
  return '\x06' - (((0x11U < (byte)(param_1 * '\t')) << 7) >> 7);
}



/* FUNCTION bank1_aae8 | CPU 0xaae8 | body 0x12a53 | file 0x12a57
 */

byte bank1_aae8(byte param_1,byte param_2,byte param_3,byte param_4)

{
  common_0dc7();
  return param_1 | param_2 | param_3 | param_4;
}



/* FUNCTION bank1_aaf0 | CPU 0xaaf0 | body 0x12a5b | file 0x12a5f
 */

void bank1_aaf0(undefined1 param_1,undefined1 param_2)

{
  common_0e14(param_2,0x14,param_1);
  return;
}



/* FUNCTION bank1_aaf2 | CPU 0xaaf2 | body 0x12a5d | file 0x12a61
 */

void bank1_aaf2(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_aaf8 | CPU 0xaaf8 | body 0x12a63 | file 0x12a67
 */

undefined1 bank1_aaf8(void)

{
  return DAT_INTMEM_3b;
}



/* FUNCTION bank1_ab00 | CPU 0xab00 | body 0x12a6b | file 0x12a6f
 */

undefined1 bank1_ab00(byte param_1)

{
  return *(undefined1 *)
          CONCAT11((((param_1 < DAT_INTMEM_3b) << 7) >> 7) + 'p',param_1 - DAT_INTMEM_3b);
}



/* FUNCTION bank1_ab14 | CPU 0xab14 | body 0x12a7f | file 0x12a83
 */

undefined1 bank1_ab14(void)

{
  return 0;
}



/* FUNCTION bank1_ab1b | CPU 0xab1b | body 0x12a86 | file 0x12a8a
 */

undefined1 bank1_ab1b(void)

{
  return 1;
}



/* FUNCTION bank1_ab20 | CPU 0xab20 | body 0x12a8b | file 0x12a8f
 */

undefined1 bank1_ab20(void)

{
  return 1;
}



/* FUNCTION bank1_ab27 | CPU 0xab27 | body 0x12a92 | file 0x12a96
 */

void bank1_ab27(void)

{
  common_0dbb(0x6b);
  common_0dfc(9);
  return;
}



/* FUNCTION bank1_ab31 | CPU 0xab31 | body 0x12a9c | file 0x12aa0
 */

char bank1_ab31(char param_1)

{
  return param_1 * '\t';
}



/* FUNCTION bank1_ab32 | CPU 0xab32 | body 0x12a9d | file 0x12aa1
 */

char bank1_ab32(char param_1)

{
  return param_1 * '\t';
}



/* FUNCTION bank1_ab39 | CPU 0xab39 | body 0x12aa4 | file 0x12aa8
 */

void bank1_ab39(undefined1 param_1,undefined1 param_2)

{
  common_0e14(param_2,0x14,param_1);
  return;
}



/* FUNCTION bank1_ab3b | CPU 0xab3b | body 0x12aa6 | file 0x12aaa
 */

void bank1_ab3b(void)

{
  common_0e14(0x14);
  return;
}



/* FUNCTION bank1_ab41 | CPU 0xab41 | body 0x12aac | file 0x12ab0
 */

undefined1 bank1_ab41(void)

{
  undefined1 *puVar1;
  
  puVar1 = &DAT_EXTMEM_0872;
  common_0e14(DAT_EXTMEM_0864,0x22);
  return *puVar1;
}



/* FUNCTION bank1_ab50 | CPU 0xab50 | body 0x12abb | file 0x12abf
 */

undefined1 bank1_ab50(void)

{
  return 0;
}



/* FUNCTION bank1_ab59 | CPU 0xab59 | body 0x12ac4 | file 0x12ac8
 */

void bank1_ab59(byte param_1)

{
  DAT_EXTMEM_0005 = param_1 >> 7;
  return;
}



/* FUNCTION bank1_ab67 | CPU 0xab67 | body 0x12ad2 | file 0x12ad6
 */

void bank1_ab67(void)

{
  DAT_EXTMEM_06df = 6;
  DAT_EXTMEM_06e0 = 1;
  return;
}



/* FUNCTION bank1_ab74 | CPU 0xab74 | body 0x12adf | file 0x12ae3
 */

void bank1_ab74(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c8d9;
  DAT_EXTMEM_c8d9 = bVar1 & 0xf8;
  return;
}



/* FUNCTION bank1_ab7c | CPU 0xab7c | body 0x12ae7 | file 0x12aeb
 */

undefined1 bank1_ab7c(void)

{
  return DAT_INTMEM_3b;
}



/* FUNCTION bank1_ab84 | CPU 0xab84 | body 0x12aef | file 0x12af3
 */

char bank1_ab84(void)

{
  char in_PSW;
  
  return -0x80 - (in_PSW >> 7);
}



/* FUNCTION bank1_ab8c | CPU 0xab8c | body 0x12af7 | file 0x12afb
 */

void bank1_ab8c(undefined1 param_1)

{
  common_0c0b(param_1,param_1,2);
  return;
}



/* FUNCTION bank1_ab97 | CPU 0xab97 | body 0x12b02 | file 0x12b06
 */

void bank1_ab97(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  param_2[1] = param_1;
  param_2[2] = param_1;
  param_2[3] = param_1;
  return;
}



/* FUNCTION bank1_ab9f | CPU 0xab9f | body 0x12b0a | file 0x12b0e
 */

void bank1_ab9f(undefined1 param_1)

{
  common_0e08(0x8000,param_1);
  return;
}



/* FUNCTION bank1_aba0 | CPU 0xaba0 | body 0x12b0b | file 0x12b0f
 */

void bank1_aba0(void)

{
  common_0e08(0x8000);
  return;
}



/* FUNCTION bank1_aba6 | CPU 0xaba6 | body 0x12b11 | file 0x12b15
 */

void bank1_aba6(undefined1 param_1)

{
  common_0dfc(0x6f,param_1,param_1,param_1,param_1);
  return;
}



/* FUNCTION bank1_abaf | CPU 0xabaf | body 0x12b1a | file 0x12b1e
 */

undefined1 bank1_abaf(void)

{
  return 0;
}



/* FUNCTION bank1_abb6 | CPU 0xabb6 | body 0x12b21 | file 0x12b25
 */

undefined1 bank1_abb6(byte param_1,byte param_2)

{
  bool bVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  char cVar6;
  
  DAT_EXTMEM_0a1f = 0;
  if ((param_2 & 1) == 0) {
    uVar2 = 4;
  }
  else {
    uVar2 = 2;
  }
  DAT_EXTMEM_0ad1 = param_2;
  common_0e29(&UNK_CODE_0a18,0x10,uVar2,2);
  DAT_EXTMEM_0a14 = DAT_EXTMEM_09c1 * '\x04';
  if (DAT_EXTMEM_09c1 == 0) {
    return 0;
  }
  cVar5 = (DAT_EXTMEM_09c3 < 2) << 7;
  if (DAT_EXTMEM_09c3 == 2) {
    bVar4 = DAT_EXTMEM_09c1;
    bVar3 = bank1_c245();
    if (param_1 < (byte)-(((bVar3 < 0x20U - (cVar5 >> 7)) << 7) >> 7)) {
      return DAT_EXTMEM_0a1f;
    }
    cVar5 = ((bVar4 < 0x3a) << 7) >> 7;
    bVar4 = param_1 + cVar5;
    if ((byte)-cVar5 <= param_1) {
      return DAT_EXTMEM_0a1f;
    }
    uVar2 = 0x39;
  }
  else {
    if (DAT_EXTMEM_09c3 == 1) {
      if (DAT_EXTMEM_09c2 == 0) {
        DAT_EXTMEM_0a1f = 0x11;
        return 0x11;
      }
      if (DAT_EXTMEM_09c2 != 1) {
        if (DAT_EXTMEM_09c2 != 2) {
          return DAT_EXTMEM_0a1f;
        }
        bVar4 = DAT_EXTMEM_09c2;
        bVar3 = bank1_c245();
        if ((param_1 < (byte)-(((bVar3 < 0x80U - (cVar5 >> 7)) << 7) >> 7)) << 7 < '\0') {
          return DAT_EXTMEM_0a1f;
        }
        cVar5 = ((bVar4 < 0x83) << 7) >> 7;
        if ((byte)-cVar5 <= param_1) {
          return DAT_EXTMEM_0a1f;
        }
        cVar5 = bank1_ad80(param_1 + cVar5);
        if (cVar5 != '\0') {
          if (DAT_EXTMEM_0ad1 == 9) {
            bank1_eb07(2);
          }
          if ((DAT_EXTMEM_0ad1 == 0x11) && (bVar4 = bank1_c297(), (bVar4 >> 4 & 1) != 0)) {
            bank1_e004();
          }
        }
        cVar5 = bank1_ad8b();
        if (cVar5 == '\0') {
          return DAT_EXTMEM_0a1f;
        }
        cVar5 = bank1_c2e2();
        if (cVar5 != '\0') {
          return DAT_EXTMEM_0a1f;
        }
        uVar2 = 1;
LAB_CODE_ad4a:
        bank1_ebfd(uVar2);
        return DAT_EXTMEM_0a1f;
      }
      bVar4 = DAT_EXTMEM_09c2;
      bVar3 = bank1_c245();
      cVar5 = ((bVar3 < 0x40U - (cVar5 >> 7)) << 7) >> 7;
      bVar1 = param_1 < (byte)-cVar5;
      if (!bVar1) {
        cVar5 = ((bVar4 < 0x48) << 7) >> 7;
        bVar1 = false;
        if (param_1 < (byte)-cVar5) {
          cVar5 = 'D';
          bank1_e7ab(1,0);
          if (cVar5 == '\0') {
            return DAT_EXTMEM_0a1f;
          }
          if (DAT_EXTMEM_0771 != '\x02') {
            return DAT_EXTMEM_0a1f;
          }
          if (DAT_EXTMEM_0ad1 == 0x12) {
            bank1_e946();
            return DAT_EXTMEM_0a1f;
          }
          return DAT_EXTMEM_0a1f;
        }
      }
      cVar6 = bVar1 << 7;
      bVar3 = bank1_c245(param_1 + cVar5);
      cVar5 = ((bVar3 < 0x80U - (cVar6 >> 7)) << 7) >> 7;
      bVar1 = param_1 < (byte)-cVar5;
      if (!bVar1) {
        cVar5 = ((bVar4 < 0x83) << 7) >> 7;
        bVar1 = false;
        if (param_1 < (byte)-cVar5) {
          cVar5 = bank1_ad80();
          if (cVar5 != '\0') {
            if (DAT_EXTMEM_0ad1 == 9) {
              bank1_eb07(1);
            }
            if ((DAT_EXTMEM_0ad1 == 0x11) && (bVar4 = bank1_c297(), (bVar4 >> 4 & 1) != 0)) {
              bank1_e004();
            }
          }
          cVar5 = bank1_ad8b();
          if (cVar5 == '\0') {
            return DAT_EXTMEM_0a1f;
          }
          cVar5 = bank1_c2e2();
          if (cVar5 != '\0') {
            return DAT_EXTMEM_0a1f;
          }
          uVar2 = 0;
          goto LAB_CODE_ad4a;
        }
      }
      cVar6 = bVar1 << 7;
      bVar3 = bank1_c245(param_1 + cVar5);
      if (param_1 < (byte)-(((bVar3 < 0xc0U - (cVar6 >> 7)) << 7) >> 7)) {
        return DAT_EXTMEM_0a1f;
      }
      if ((byte)-(((bVar4 < 0xd4) << 7) >> 7) <= param_1) {
        return DAT_EXTMEM_0a1f;
      }
      param_1 = param_1 + (-1 - (((0xbf < bVar4) << 7) >> 7));
      cVar5 = '\x02';
      bVar4 = bVar4 + 0x40;
      do {
        bVar3 = bVar4 * '\x02';
        param_1 = param_1 << 1 | bVar4 >> 7;
        cVar5 = cVar5 + -1;
        bVar4 = bVar3;
      } while (cVar5 != '\0');
      common_0e29(&UNK_CODE_0a15,bVar3 - 0x3c,(param_1 - (((0x3b < bVar3) << 7) >> 7)) + '\t',1);
      DAT_EXTMEM_0a1f = 0xe;
      cVar5 = bank1_c2e2();
      if (cVar5 == '\0') {
        bank1_ecb6(0,0xd3);
        return DAT_EXTMEM_0a1f;
      }
      return DAT_EXTMEM_0a1f;
    }
    if (DAT_EXTMEM_09c3 != 0) {
      return DAT_EXTMEM_0a1f;
    }
    bVar4 = 0;
    if ((DAT_EXTMEM_09c2 == 1) || (bVar4 = DAT_EXTMEM_09c2, DAT_EXTMEM_09c2 == 2)) {
      uVar2 = 0x37;
    }
    else {
      bVar4 = 0;
      if ((DAT_EXTMEM_09c2 != 3) && (bVar4 = DAT_EXTMEM_09c2, DAT_EXTMEM_09c2 != 4)) {
        return DAT_EXTMEM_0a1f;
      }
      uVar2 = 0x11;
    }
  }
  bank1_ee9a(bVar4,0,uVar2);
  return DAT_EXTMEM_0a1f;
}



/* FUNCTION bank1_ad80 | CPU 0xad80 | body 0x12ceb | file 0x12cef
 */

undefined1 bank1_ad80(void)

{
  undefined1 uVar1;
  
  uVar1 = 0x81;
  bank1_e7ab(1,0,0x81);
  return uVar1;
}



/* FUNCTION bank1_ad8b | CPU 0xad8b | body 0x12cf6 | file 0x12cfa
 */

undefined1 bank1_ad8b(void)

{
  undefined1 uVar1;
  
  uVar1 = 0x82;
  bank1_e7ab(1,0,0x82);
  return uVar1;
}



/* FUNCTION bank1_ad96 | CPU 0xad96 | body 0x12d01 | file 0x12d05
 */

char bank1_ad96(char param_1)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  byte bVar4;
  char cVar5;
  byte *pbVar6;
  
  if (DAT_EXTMEM_0797 == '\0') {
    if ((DAT_EXTMEM_0819 & 1) != 0) {
      cVar1 = bank1_9896();
      if (cVar1 == '\x02') {
        uVar3 = 0x85;
      }
      else {
        uVar3 = 0x81;
      }
      common_0c29(uVar3);
      bank1_96b1();
      bank1_9728();
      bank1_d6a1();
    }
    bVar2 = bank1_986e();
    if (bVar2 >> 1 != 0) {
      cVar1 = bank1_9896();
      if (cVar1 == '\x02') {
        uVar3 = 0xa5;
      }
      else {
        uVar3 = 0xa1;
      }
      common_0c29(uVar3);
      bank1_96b1();
      bank1_9728();
      bank1_d6a1();
    }
    bank1_af61();
  }
  else {
    cVar1 = '\0';
    DAT_INTMEM_21 = 0;
    do {
      bank1_989a(cVar1);
      common_0c29(0x61);
      param_1 = param_1 + '\x01';
      common_0c29(9,0,param_1);
      cVar1 = bank1_9a20();
      if (cVar1 != '\0') {
        bVar2 = common_0c0b();
        common_0c29(bVar2 | 4);
      }
      if (DAT_EXTMEM_0ae5 != '\0') {
        param_1 = ')';
        bVar2 = common_0c0b(0,2);
        common_0c29(bVar2 | 0x10);
      }
      bVar2 = bank1_986e();
      bank1_999b(DAT_EXTMEM_0819 & 1 | DAT_EXTMEM_0771 << 4 | bVar2 & 0xfe,1,DAT_EXTMEM_0771);
      bVar2 = bank1_99c6();
      common_0c29(bVar2 | 8);
      bank1_d6a1(0);
      bank1_af61();
      bVar2 = DAT_INTMEM_21;
      DAT_INTMEM_21 = DAT_INTMEM_21 + 1;
      cVar1 = bVar2 - 1;
    } while ((DAT_INTMEM_21 < 2) << 7 < '\0');
  }
  cVar1 = DAT_EXTMEM_cce4;
  bVar2 = DAT_EXTMEM_cce5;
  bVar4 = DAT_EXTMEM_0789 - (cVar1 - (((DAT_EXTMEM_078a < bVar2) << 7) >> 7));
  cVar1 = ((DAT_EXTMEM_078a - bVar2 < 0x38) << 7) >> 7;
  cVar5 = bVar4 + cVar1;
  if ((byte)-cVar1 <= bVar4) {
    if ((DAT_EXTMEM_0786 == '\0') && (DAT_EXTMEM_0787 == '\0')) {
      cVar5 = '\0';
    }
    else {
      if ((DAT_EXTMEM_0b36 & 1) != 0) {
        pbVar6 = (byte *)0xe716;
        bank1_97bc();
        call_bank0_e736(0,0x28,2);
        bank1_97b5();
        bVar2 = bank1_9922();
        *pbVar6 = bVar2 | 0x60;
      }
      bank1_e38e();
      pbVar6 = &UNK_CODE_0819;
      if ((DAT_EXTMEM_0819 & 1) != 0) {
        bank1_971a(0x82);
        bank1_d6a1();
        pbVar6 = &UNK_CODE_081e;
        DAT_EXTMEM_081e = DAT_EXTMEM_081e & 0x7f | 0x80;
      }
      bVar2 = bank1_986e();
      if (bVar2 >> 1 != 0) {
        bank1_971a(0xa2);
        bank1_d6a1();
        pbVar6 = &DAT_EXTMEM_081f;
        DAT_EXTMEM_081f = DAT_EXTMEM_081f & 0x7f | 0x80;
      }
      bVar2 = bank1_9867();
      *pbVar6 = bVar2 | 4;
      bank1_d477(3);
      bank1_e97d();
      bank1_e9e4();
      bVar2 = bank1_9867();
      *pbVar6 = bVar2;
      bank1_b911();
      bVar2 = DAT_EXTMEM_ca60;
      DAT_EXTMEM_ca60 = bVar2 & 0xf7 | 8;
      call_bank0_c3bb();
      if ((DAT_EXTMEM_0819 & 1) == 0) {
        DAT_EXTMEM_077a = 0;
      }
      else {
        common_54e9(0x9d,0x22,0xff);
        bank1_975b(0x50,2);
        bank1_97fd(0xb);
        DAT_EXTMEM_077a = 0x10;
      }
      DAT_EXTMEM_077c = DAT_EXTMEM_077a;
      bVar2 = bank1_986e();
      if (bVar2 >> 1 == 0) {
        DAT_EXTMEM_077b = 0;
      }
      else {
        common_54e9(0xa6,0x22,0xff,bVar2);
        bank1_9744(2);
        bank1_9813(0xb,1);
        DAT_EXTMEM_077b = 0x10;
      }
      DAT_EXTMEM_077d = DAT_EXTMEM_077b;
      bank1_ec49();
      DAT_EXTMEM_076f = DAT_EXTMEM_cce4;
      DAT_EXTMEM_0770 = DAT_EXTMEM_cce5;
      cVar5 = bank1_eb32(0,5);
    }
  }
  return cVar5;
}



/* FUNCTION bank1_af61 | CPU 0xaf61 | body 0x12ecc | file 0x12ed0
 */

void bank1_af61(void)

{
  call_bank0_e736(0,200,2);
  return;
}



