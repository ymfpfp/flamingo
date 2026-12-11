/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION common_2223 | CPU 0x2223 | body 0x02223 | file 0x02227
 */

undefined1 common_2223(undefined1 param_1)

{
  DAT_EXTMEM_cc5d = 4;
  DAT_EXTMEM_cc5d = 2;
  call_bank0_8fff();
  return param_1;
}



/* FUNCTION common_267a | CPU 0x267a | body 0x0267a | file 0x0267e
 */

void common_267a(char param_1,undefined1 param_2)

{
  undefined1 uVar1;
  char cVar2;
  byte bVar3;
  char cVar4;
  char cVar5;
  undefined1 *puVar6;
  
  puVar6 = &DAT_EXTMEM_0ad2;
  common_169c(param_2);
  common_1715(*puVar6,&UNK_CODE_0ad3);
  common_165d();
  DAT_EXTMEM_c8d7 = DAT_EXTMEM_0ad3 | 0x80;
  common_1742(&UNK_CODE_0ad2);
  common_0c29();
  common_15aa(DAT_EXTMEM_0ad3);
  common_15b4();
  if (DAT_EXTMEM_0ad2 == '\x06') {
    if (DAT_EXTMEM_06df == '\0') {
      uVar1 = common_161f();
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '\x04');
    }
    common_17ce();
    common_1d7c();
    cVar5 = DAT_EXTMEM_06df;
    bVar3 = common_15aa(DAT_EXTMEM_06df);
    cVar2 = (0xd7 < bVar3) << 7;
    cVar4 = bVar3 + 0x28;
LAB_CODE_2788:
    param_1 = param_1 - (cVar2 >> 7);
  }
  else {
    if (DAT_EXTMEM_0ad2 == '\x05') {
      if (DAT_EXTMEM_05ce == 1) {
        uVar1 = 0x92;
      }
      else {
        uVar1 = 0x82;
      }
      common_1528(0,uVar1,0x80,0);
      common_1836();
      common_0c29(1);
      cVar5 = *(char *)CONCAT11('\b' - (((0x95 < DAT_EXTMEM_05ce) << 7) >> 7),DAT_EXTMEM_05ce + 0x6a
                               ) == '\0';
      bVar3 = common_15aa(cVar5);
      cVar2 = (0xd1 < bVar3) << 7;
      cVar4 = bVar3 + 0x2e;
      goto LAB_CODE_2788;
    }
    if (DAT_EXTMEM_0ad2 == '\x01') {
      if (DAT_EXTMEM_05ce == 1) {
        uVar1 = 0x92;
      }
      else {
        uVar1 = 0x82;
      }
      common_1528(0,uVar1,0,0);
      common_1836();
      bVar3 = common_15a7(5);
      cVar4 = bVar3 + 0x2e;
      param_1 = param_1 - (((0xd1 < bVar3) << 7) >> 7);
      cVar5 = '\x01';
    }
    else {
      if (DAT_EXTMEM_0ad2 == '\t') {
        cVar2 = DAT_EXTMEM_06df;
        common_15aa();
        common_15b2();
        if (cVar2 == '\x01') goto LAB_CODE_2880;
        if (cVar2 != '\x02') {
          if ((cVar2 == '\a') || (cVar2 == '\b')) goto LAB_CODE_2880;
          if (cVar2 != '\x06') {
            return;
          }
        }
        cVar5 = DAT_EXTMEM_06e0;
        bVar3 = common_15aa(DAT_EXTMEM_06e0);
        cVar2 = (0xd3 < bVar3) << 7;
        cVar4 = bVar3 + 0x2c;
        goto LAB_CODE_2788;
      }
      if (DAT_EXTMEM_0ad2 != '\x02') goto LAB_CODE_2880;
      cVar2 = common_15aa();
      common_17b3(cVar2 + '\x04');
      cVar2 = common_15a7();
      common_17b3(cVar2 + '\x05');
      cVar2 = common_15a7();
      common_17b3(cVar2 + '\x06');
      cVar2 = common_15a7();
      common_17b3(cVar2 + '\a');
      cVar2 = common_15a7();
      common_183d(cVar2 + '\x1a');
      common_15aa(DAT_EXTMEM_06df);
      common_15b2();
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x16');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '*');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x15');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '+');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x1e');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '0');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x1d');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '1');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x1c');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '2');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x1b');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '3');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x1a');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '4');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x19');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '5');
      cVar2 = common_163d();
      uVar1 = common_15f2(cVar2 + '\x18');
      cVar2 = common_15aa(uVar1);
      common_15b4(cVar2 + '6');
      cVar2 = common_163d();
      cVar5 = common_15f2(cVar2 + '\x17');
      bVar3 = common_15aa(cVar5);
      cVar4 = bVar3 + 0x37;
      param_1 = param_1 - (((200 < bVar3) << 7) >> 7);
    }
  }
  common_0c29(cVar5,cVar4,param_1);
LAB_CODE_2880:
  bVar3 = DAT_EXTMEM_c8d8;
  DAT_EXTMEM_c8d8 = bVar3 & 0xfe;
  common_4d0f();
  return;
}



/* FUNCTION common_288b | CPU 0x288b | body 0x0288b | file 0x0288f
 */

void common_288b(byte *param_1)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  undefined *puVar5;
  undefined1 *puVar6;
  byte *pbVar7;
  undefined2 uStack_1;
  
  common_16ca();
  DAT_INTMEM_50 = *param_1;
  common_1721();
  DAT_EXTMEM_0ad7 = *param_1;
  do {
    if (DAT_EXTMEM_05ce == '\0') {
      DAT_INTMEM_53 = DAT_INTMEM_50;
    }
    else {
      DAT_INTMEM_53 = DAT_INTMEM_50 + 0x20;
    }
    common_1676(0xc8d6);
    DAT_EXTMEM_c8d5 = DAT_INTMEM_53;
    bVar3 = DAT_EXTMEM_b80e;
    if (DAT_EXTMEM_0ad7 == BANK0_R7) {
      bVar2 = DAT_EXTMEM_c8d6;
      DAT_EXTMEM_c8d6 = bVar2 & 0xfe;
      pbVar7 = (byte *)&DAT_EXTMEM_05ce;
      common_16cf(DAT_EXTMEM_05ce,bVar3 & 1);
      if (*pbVar7 != DAT_INTMEM_50) {
        call_bank0_e58f(DAT_INTMEM_50);
        common_16ca();
        *pbVar7 = DAT_INTMEM_50;
        pbVar7 = &DAT_EXTMEM_0ad7;
        bVar3 = DAT_EXTMEM_0ad7;
        common_1721();
        *pbVar7 = bVar3;
      }
      return;
    }
    DAT_INTMEM_4e = DAT_EXTMEM_b80c;
    DAT_INTMEM_4f = DAT_EXTMEM_b80d;
    DAT_EXTMEM_0ad6 = 0;
    bVar3 = DAT_EXTMEM_b80e;
    cVar4 = DAT_EXTMEM_b80f;
    if (cVar4 != '\0' || (bVar3 & 0xfe) != 0) {
      bVar3 = DAT_EXTMEM_b80f;
      *(byte *)CONCAT11('\x06' - (((0xbd < DAT_INTMEM_4e) << 7) >> 7),DAT_INTMEM_4e + 0x42) =
           bVar3 >> 1 & 7;
      cVar4 = DAT_EXTMEM_b80f;
      bVar3 = DAT_EXTMEM_b80e;
      DAT_EXTMEM_0ad6 = bVar3 >> 1 | cVar4 << 7;
      *(byte *)CONCAT11('\x06' - (((0x9d < DAT_INTMEM_4e) << 7) >> 7),DAT_INTMEM_4e + 0x62) =
           DAT_EXTMEM_0ad6;
    }
    if (DAT_EXTMEM_0b8f == '\x01') {
      DAT_EXTMEM_0b90 = DAT_EXTMEM_0b90 + '\x01';
    }
    pbVar7 = (byte *)CONCAT11('\x01' - (((0xf7 < DAT_INTMEM_4f) << 7) >> 7),DAT_INTMEM_4f + 8);
    DAT_INTMEM_51 = *pbVar7;
    cVar4 = '\0';
    common_1613();
    if (*pbVar7 == 1) {
      if ((DAT_INTMEM_51 >> 4 & 1) == 0) {
        common_17c2();
        *pbVar7 = 1;
      }
      else {
        cVar4 = cVar4 + '\x01';
      }
    }
    else {
      common_17c2();
      *pbVar7 = *pbVar7 + 1;
      cVar1 = -(((0x1a < DAT_INTMEM_4f) << 7) >> 7);
      uStack_1 = (byte *)CONCAT11(cVar1,DAT_INTMEM_4f - 0x1b);
      bVar3 = *(byte *)CONCAT11(cVar1,DAT_INTMEM_4f - 0x1b);
      DAT_EXTMEM_0ad6 = bVar3 | DAT_EXTMEM_0ad6;
      *uStack_1 = DAT_EXTMEM_0ad6;
      if ((DAT_INTMEM_51 >> 4 & 1) != 0) {
        if ((DAT_INTMEM_51 >> 6 & 1) == 0) {
          pbVar7 = (byte *)0x171;
          if ((DAT_EXTMEM_0171 == '\0') << 7 < '\0') {
            common_1606(DAT_EXTMEM_0171 + -1);
            if (*pbVar7 == BANK0_R6) {
              cVar4 = '\x01';
            }
          }
          else {
            DAT_INTMEM_52 = 0;
            do {
              common_16d9();
              if (*pbVar7 == 0xff) {
                common_16d9();
                *pbVar7 = DAT_INTMEM_4e;
                if (DAT_EXTMEM_06a6 + 1 <= DAT_INTMEM_52) {
                  DAT_EXTMEM_06a6 = DAT_INTMEM_52;
                }
                break;
              }
              DAT_INTMEM_52 = DAT_INTMEM_52 + 1;
            } while (DAT_INTMEM_52 != 0x20);
          }
        }
        else {
          pbVar7 = &DAT_EXTMEM_06e3;
          DAT_EXTMEM_06e3 = DAT_INTMEM_4e;
          common_1606();
          if (*pbVar7 == bVar3) {
            cVar4 = '\x01';
          }
        }
      }
    }
    if (cVar4 != '\0') {
      if ((DAT_INTMEM_51 >> 6 & 1) == 0) {
        if (DAT_INTMEM_6a == '\x04') {
          if (DAT_EXTMEM_0ad6 != 0) {
            common_2a8d();
          }
          common_551c();
          DAT_EXTMEM_90a1 = 1;
          DAT_INTMEM_6a = '\x05';
          DAT_INTMEM_52 = 0;
          while( true ) {
            puVar6 = &DAT_EXTMEM_06a6;
            if (DAT_EXTMEM_06a6 + 1 <= DAT_INTMEM_52) break;
            common_16d9(DAT_INTMEM_52 - (DAT_EXTMEM_06a6 + 1));
            *puVar6 = 0xff;
            DAT_INTMEM_52 = DAT_INTMEM_52 + 1;
          }
        }
      }
      else {
        puVar5 = &UNK_CODE_0ad6;
        if (DAT_EXTMEM_0ad6 == 0) {
          bVar3 = DAT_EXTMEM_c508;
          DAT_EXTMEM_c508 = bVar3 & 0xc0 | DAT_INTMEM_4f;
          puVar5 = &UNK_CODE_0b3a;
          DAT_EXTMEM_0b3a = DAT_INTMEM_4f;
          common_5503();
        }
        else {
          common_2a8d();
          common_0206(0,DAT_INTMEM_4f);
        }
        common_15fe();
        *puVar5 = 0xff;
        *(undefined1 *)CONCAT11('\x06' - (((0x7d < DAT_INTMEM_4f) << 7) >> 7),DAT_INTMEM_4f + 0x82)
             = 0;
      }
    }
    if ((DAT_INTMEM_51 >> 2 & 1) != 0) {
      common_4697(DAT_INTMEM_4f);
    }
    DAT_INTMEM_50 = DAT_INTMEM_50 + 1 & 0x1f;
    if (DAT_INTMEM_50 == 0) {
      DAT_EXTMEM_0ad7 = DAT_EXTMEM_0ad7 ^ 1;
    }
  } while( true );
}



/* FUNCTION common_2a8d | CPU 0x2a8d | body 0x02a8d | file 0x02a91
 */

void common_2a8d(void)

{
  common_53da(3,0x47,0xb);
  return;
}



/* FUNCTION common_2a97 | CPU 0x2a97 | body 0x02a97 | file 0x02a9b
 */

void common_2a97(undefined1 param_1,undefined1 param_2,byte param_3)

{
  undefined1 uVar1;
  code cVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  byte bVar6;
  char cVar7;
  byte *pbVar8;
  undefined1 *puVar9;
  short sVar10;
  code *pcVar11;
  char *pcVar12;
  
  DAT_EXTMEM_0ab3 = param_3;
  common_4011();
  DAT_INTMEM_3a = param_3;
  if (param_3 != 0) {
    if ((param_3 == 5) && (DAT_EXTMEM_0b58 == '\x01')) {
      DAT_EXTMEM_0052 = DAT_EXTMEM_0052 | 0x40;
    }
    return;
  }
  cVar3 = common_1cd8(DAT_EXTMEM_0ab3);
  if (cVar3 != '\0') {
    DAT_EXTMEM_05db = 10;
    pbVar8 = &DAT_EXTMEM_05de;
    cVar3 = '\0';
    DAT_EXTMEM_05dd = param_1;
    DAT_EXTMEM_05de = param_2;
    common_11e5();
    if (cVar3 != '\0') {
      DAT_INTMEM_3e = BANK1_R5;
      common_1b78();
      DAT_INTMEM_3c = *pbVar8;
      common_1d0d();
      bVar5 = DAT_EXTMEM_c412;
      DAT_EXTMEM_c412 = bVar5 & 0xfe | (DAT_EXTMEM_0ab3 >> 1 & 1) == 0;
      bVar5 = DAT_EXTMEM_c428;
      DAT_EXTMEM_c428 = bVar5 & 0xfc;
      DAT_EXTMEM_c426 = BANK2_R6;
      DAT_EXTMEM_c427 = BANK2_R7;
      bVar5 = DAT_EXTMEM_c413;
      DAT_EXTMEM_c413 = bVar5 & 0xc0 | DAT_INTMEM_3e;
      DAT_EXTMEM_c420 = DAT_EXTMEM_0056;
      DAT_EXTMEM_c421 = DAT_EXTMEM_0057;
      pbVar8 = &DAT_EXTMEM_05df;
      bVar5 = DAT_EXTMEM_05df;
      bVar6 = DAT_EXTMEM_0ab3;
      bVar4 = common_1d5d();
      *pbVar8 = bVar5 | bVar4;
      puVar9 = (undefined1 *)0xc412;
      bVar5 = DAT_EXTMEM_c412;
      DAT_EXTMEM_c412 = bVar5 & 0xfd;
      if ((bVar6 >> 1 & 1) != 1) {
        common_1b40();
        cVar3 = common_1bc1();
        if (cVar3 == BANK0_R7) {
          common_1cf0(BANK1_R5);
          *puVar9 = 0;
        }
        pbVar8 = (byte *)&DAT_EXTMEM_0216;
        bVar5 = DAT_EXTMEM_0216 + DAT_INTMEM_3c & 0x1f;
        cVar3 = DAT_EXTMEM_0216;
        bVar6 = common_1c8f();
        *pbVar8 = bVar6 | bVar5;
        cVar7 = common_1b40();
        if (cVar7 == '\x01') {
          common_1b80();
        }
        bVar5 = common_1cb0();
        *pbVar8 = bVar5 | DAT_INTMEM_3c;
        pcVar12 = &DAT_EXTMEM_06a5;
        cVar7 = DAT_EXTMEM_06a5;
        common_1cc1(DAT_INTMEM_3c + 0x94);
        *pcVar12 = cVar7;
        cVar7 = common_1b32();
        if (cVar7 == '\0') {
          common_1b74();
          common_1c73();
        }
        else {
          common_1b74();
          common_1b71(*pcVar12 + cVar3);
          *pcVar12 = cVar3;
          common_1b74();
          if (*pcVar12 == '\0') {
            common_1d15();
          }
        }
        return;
      }
      sVar10 = 0x217;
      if (DAT_EXTMEM_0217 != '\0') {
        common_1cb7();
        uVar1 = BANK0_R4;
        common_1be7();
        BANK0_R0 = uVar1;
        common_1b99();
        cVar3 = '\x03';
        do {
          cVar3 = cVar3 + -1;
        } while (cVar3 != '\0');
        common_1d6b();
      }
      bVar5 = 1;
      common_54b5();
      DAT_INTMEM_3b = bVar5;
      common_1b40();
      cVar3 = common_1bc1();
      for (DAT_INTMEM_3d = cVar3 - bVar5; DAT_INTMEM_3d != '\0'; DAT_INTMEM_3d = DAT_INTMEM_3d + -1)
      {
        common_5062();
      }
      cVar3 = common_1b40();
      if (cVar3 == '\x01') {
        cVar3 = common_1bc2();
        bVar5 = cVar3 - 1;
        cVar3 = -1 - (((cVar3 != '\0') << 7) >> 7);
        sVar10 = 0x219;
        common_0c40(DAT_EXTMEM_0218,DAT_EXTMEM_0219);
        BANK3_R1 = BANK2_R7 - bVar5;
        BANK3_R0 = BANK2_R6 - (cVar3 - (((BANK2_R7 < bVar5) << 7) >> 7));
      }
      else {
        common_1bde();
        BANK3_R0 = BANK0_R6;
        BANK3_R1 = BANK0_R7;
      }
      common_1cfa();
      *(byte *)(sVar10 + 1) = DAT_INTMEM_3c;
      *(undefined1 *)(sVar10 + 2) = 2;
      common_1c2f(DAT_INTMEM_3b);
      common_1b0d(DAT_INTMEM_3e,
                  "-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
      common_1d7c();
      pcVar11 = (code *)&DAT_EXTMEM_0216;
      bVar6 = common_1c8e(DAT_EXTMEM_0216 + DAT_INTMEM_3c);
      *pcVar11 = (code)(bVar6 | bVar5);
      cVar3 = common_1b40();
      if (cVar3 == '\x01') {
        pcVar11 = call_bank1_dc95 + 2;
        bVar6 = common_1c8e(DAT_EXTMEM_05e0);
        common_1b8e(bVar5 | bVar6);
      }
      bVar5 = common_1cb0();
      *pcVar11 = (code)(bVar5 | DAT_INTMEM_3c);
      DAT_INTMEM_3b = DAT_INTMEM_3b + 1 & 0x1f;
      call_bank0_e577(DAT_INTMEM_3b);
      cVar3 = common_1b32();
      if (cVar3 == '\0') {
        common_1b74();
        common_1c73();
      }
      else {
        common_1b74();
        cVar2 = *pcVar11;
        pcVar11 = (code *)&DAT_EXTMEM_0216;
        common_1b71((char)cVar2 + DAT_EXTMEM_0216);
        *pcVar11 = cVar2;
      }
      return;
    }
    if (DAT_EXTMEM_0b58 == '\0') {
      return;
    }
  }
  DAT_EXTMEM_0052 = DAT_EXTMEM_0052 | 0x40;
  return;
}



/* FUNCTION common_2c93 | CPU 0x2c93 | body 0x02c93 | file 0x02c97
 */

void common_2c93(char param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  char *pcVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  
  bVar2 = DAT_EXTMEM_c451;
  bVar1 = DAT_EXTMEM_c462;
  DAT_EXTMEM_c462 = bVar1 & 0xe0 | bVar2 & 0x1f;
  bVar2 = DAT_EXTMEM_c470;
  DAT_EXTMEM_0ab3 = bVar2 & 0x3f;
  bVar2 = common_5173();
  DAT_EXTMEM_0ab5 = bVar2 & 0x7f;
  bVar2 = DAT_EXTMEM_9000;
  if ((((bVar2 & 1) == 1) && (bVar2 = DAT_EXTMEM_c450, (bVar2 & 2) != 0)) &&
     ((DAT_EXTMEM_0ab5 == 0x74 || (DAT_EXTMEM_0ab5 == 0x75)))) {
    DAT_EXTMEM_0b8e = 1;
    DAT_EXTMEM_0b8f = 1;
    call_bank0_e736(0,0x32,5);
    DAT_EXTMEM_0b90 = 0;
    DAT_EXTMEM_0ab6 = 0;
    DAT_EXTMEM_0ab4 = DAT_EXTMEM_002d;
    while (DAT_EXTMEM_0ab4 != 0x22) {
      bVar2 = common_5170(DAT_EXTMEM_0ab4);
      DAT_EXTMEM_0ab5 = bVar2 & 0x7f;
      if (DAT_EXTMEM_0ab5 == 0x60) {
        param_1 = *(char *)CONCAT11('\x01' - (((0x8e < DAT_EXTMEM_0ab4) << 7) >> 7),
                                    DAT_EXTMEM_0ab4 + 0x71);
        cVar3 = *(char *)CONCAT11(-(((0x60 < DAT_EXTMEM_0ab4) << 7) >> 7),DAT_EXTMEM_0ab4 + 0x9f) -
                param_1;
        common_518a(DAT_EXTMEM_0ab4);
LAB_CODE_2d5b:
        pbVar5 = &DAT_EXTMEM_0ab6;
        DAT_EXTMEM_0ab6 = DAT_EXTMEM_0ab6 + (cVar3 - param_1);
      }
      else {
        pbVar5 = &DAT_EXTMEM_0ab5;
        if ((DAT_EXTMEM_0ab5 == 0x74) || (DAT_EXTMEM_0ab5 == 0x75)) {
          pcVar4 = (char *)&DAT_EXTMEM_0ab4;
          common_518a(DAT_EXTMEM_0ab4);
          common_5165();
          cVar3 = *pcVar4;
          goto LAB_CODE_2d5b;
        }
      }
      common_517c();
      DAT_EXTMEM_0ab4 = *pbVar5;
    }
    DAT_EXTMEM_09a4 = '\0';
    if (DAT_EXTMEM_0ab6 != 0) {
      call_bank0_e457(0,0x28,3);
      while (DAT_EXTMEM_0b90 < DAT_EXTMEM_0ab6) {
        do {
          bVar2 = DAT_EXTMEM_cef3;
          if ((bVar2 >> 3 & 1) == 1) goto LAB_CODE_2daa;
          bVar2 = DAT_EXTMEM_cc11;
        } while ((bVar2 >> 1 & 1) == 0);
        DAT_EXTMEM_09a4 = '\x01';
        DAT_EXTMEM_0b90 = DAT_EXTMEM_0ab6;
LAB_CODE_2daa:
        if (DAT_EXTMEM_09a4 == '\0') {
          DAT_EXTMEM_cef3 = 8;
          common_288b();
        }
      }
      call_bank0_e824(DAT_EXTMEM_0b90 - DAT_EXTMEM_0ab6);
    }
    bVar2 = DAT_EXTMEM_9201;
    DAT_EXTMEM_9201 = bVar2 & 0xef | 0x10;
    common_4f50();
    bVar2 = DAT_EXTMEM_9201;
    DAT_EXTMEM_9201 = bVar2 & 0xef;
    bVar2 = DAT_EXTMEM_b298;
    DAT_EXTMEM_b298 = bVar2 & 0xfb | 4;
    bVar2 = DAT_EXTMEM_b298;
    DAT_EXTMEM_b298 = bVar2 & 0xfb;
    DAT_EXTMEM_000a = DAT_EXTMEM_000a + -1;
    DAT_EXTMEM_0b3a = DAT_EXTMEM_0ab3;
    common_5279();
    DAT_EXTMEM_c488 = DAT_EXTMEM_0ab3;
    DAT_EXTMEM_c4e9 = DAT_EXTMEM_0ab3;
    DAT_EXTMEM_05b7 = 0;
    DAT_EXTMEM_ce40 = 0;
    DAT_EXTMEM_ce41 = 0;
    DAT_EXTMEM_ce42 = 0;
    puVar6 = &DAT_EXTMEM_ce43;
    DAT_EXTMEM_ce43 = 0;
    common_515b(DAT_EXTMEM_0ab3 + 0x71);
    *puVar6 = 0;
    pcVar4 = (char *)&DAT_EXTMEM_002d;
    while (DAT_EXTMEM_0ab4 = *pcVar4, DAT_EXTMEM_0ab4 != '\"') {
      DAT_EXTMEM_0ab5 = common_5170(DAT_EXTMEM_0ab4);
      pcVar4 = "\x03\x04";
      if ((((DAT_EXTMEM_0ab5 != 0) && (DAT_EXTMEM_0ab5 != 8)) && (DAT_EXTMEM_0ab5 != 0x88)) &&
         (DAT_EXTMEM_0ab5 != 9)) {
        common_53da(0,0,0xb);
        common_0206(0,DAT_EXTMEM_0ab4);
        pcVar4 = (char *)&DAT_EXTMEM_0ab4;
        common_515b(DAT_EXTMEM_0ab4 + 'q',DAT_EXTMEM_0ab4);
        *pcVar4 = '\0';
      }
      common_517c();
    }
    DAT_EXTMEM_0b8f = 0;
    DAT_EXTMEM_000b = 0;
    DAT_EXTMEM_0ab4 = 0x22;
  }
  return;
}



/* FUNCTION common_2e6d | CPU 0x2e6d | body 0x02e6d | file 0x02e71
 */

void common_2e6d(undefined1 param_1,undefined1 param_2,byte param_3)

{
  undefined1 *puVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  undefined1 *puVar6;
  short sVar7;
  byte *pbVar8;
  
  DAT_EXTMEM_0ab3 = param_3;
  common_4011();
  DAT_INTMEM_3b = param_3;
  if (param_3 != 0) {
    return;
  }
  common_1d56();
  if ((DAT_EXTMEM_0ab3 >> 1 & 1) != 1) {
    DAT_EXTMEM_0b5d = 1;
  }
  cVar3 = common_1cd8(DAT_EXTMEM_0ab3);
  if (cVar3 == '\0') {
    return;
  }
  DAT_EXTMEM_c426 = param_1;
  DAT_EXTMEM_c427 = param_2;
  common_0dc7(0xc4cc);
  common_0dfc(9);
  common_0dd3(9);
  uVar4 = BANK0_R0;
  common_0dbb(0x6b);
  BANK0_R0 = uVar4;
  common_0cee();
  common_0dfc(0x6f);
  cVar3 = '\0';
  if ((DAT_EXTMEM_0ab3 >> 1 & 1) != 0) {
    cVar3 = -0x80;
  }
  common_50a2();
  if (cVar3 == '\0') {
    return;
  }
  DAT_EXTMEM_05db = 0xe;
  common_1d01(0x5dd);
  cVar3 = '\0';
  common_11e5();
  if (cVar3 == '\0') {
    return;
  }
  DAT_EXTMEM_009f = DAT_EXTMEM_05e1;
  bVar2 = DAT_EXTMEM_05e1;
  common_54b5();
  if ((DAT_EXTMEM_0ab3 >> 1 & 1) == 0) {
    DAT_EXTMEM_0108 = 0x30;
    DAT_EXTMEM_012b = bVar2;
  }
  else {
    DAT_EXTMEM_0108 = 0x20;
  }
  bVar5 = DAT_EXTMEM_0ab3;
  DAT_EXTMEM_0b45 = bVar2;
  common_1d0d();
  bVar2 = DAT_EXTMEM_c412;
  DAT_EXTMEM_c412 = bVar2 & 0xfe | (bVar5 >> 1 & 1) == 0;
  common_1d01(0xc426);
  bVar2 = DAT_EXTMEM_c413;
  puVar1 = &BANK1_R5;
  DAT_EXTMEM_c413 = bVar2 & 0xc0 | BANK1_R5;
  DAT_EXTMEM_c420 = DAT_EXTMEM_0056;
  puVar6 = &DAT_EXTMEM_c421;
  DAT_EXTMEM_c421 = DAT_EXTMEM_0057;
  uVar4 = common_1d5d();
  *puVar6 = uVar4;
  common_1d64();
  bVar2 = DAT_EXTMEM_c412;
  DAT_EXTMEM_c412 = bVar2 & 0xfd;
  if (DAT_EXTMEM_0217 != '\0') {
    common_1cb9(puVar1 + '\x01');
    uVar4 = BANK0_R4;
    common_1be7();
    BANK0_R0 = uVar4;
    common_1b99();
    puVar1 = &BANK0_R3;
    do {
      puVar1 = puVar1 + -1;
    } while (puVar1 != (undefined1 *)0x0);
    common_1d6b();
  }
  cVar3 = (DAT_EXTMEM_009f < DAT_EXTMEM_0b44 + 1) << 7;
  if (cVar3 < '\0') {
    DAT_INTMEM_3d = DAT_EXTMEM_009f;
    DAT_EXTMEM_0171 = '\0';
  }
  else {
    DAT_INTMEM_3d = DAT_EXTMEM_0b44;
    DAT_EXTMEM_0171 = DAT_EXTMEM_009f - (DAT_EXTMEM_0b44 - (cVar3 >> 7));
  }
  DAT_INTMEM_3c = 0;
  do {
    cVar3 = (DAT_INTMEM_3c < DAT_INTMEM_3d) << 7;
    if (DAT_INTMEM_3c >= DAT_INTMEM_3d) {
      common_1c5b(DAT_INTMEM_3c - DAT_INTMEM_3d);
      if (-1 < cVar3) {
        common_5062();
      }
      return;
    }
    sVar7 = 0x216;
    DAT_INTMEM_3e = DAT_INTMEM_3c * DAT_EXTMEM_0216;
    cVar3 = (DAT_INTMEM_3d - 1 < DAT_INTMEM_3c) << 7;
    if (DAT_INTMEM_3d - 1 == DAT_INTMEM_3c) {
      common_1bb0();
      common_1c54();
      if (-1 < cVar3) {
        common_1bde();
        puVar1[-1] = BANK0_R6;
        *puVar1 = BANK0_R7;
        goto LAB_CODE_2fd9;
      }
    }
    else {
      common_1bde();
      BANK3_R0 = BANK0_R6;
      puVar1 = &BANK3_R1;
      BANK3_R1 = BANK0_R7;
LAB_CODE_2fd9:
      common_1ca6();
    }
    common_1cfa();
    *(byte *)(sVar7 + 1) = DAT_INTMEM_3e;
    bVar2 = 1;
    if ((DAT_EXTMEM_0ab3 >> 1 & 1) != 0) {
      bVar2 = 2;
    }
    common_1ae6();
    common_1d7c();
    pbVar8 = (byte *)&DAT_EXTMEM_0216;
    bVar5 = common_1c8e();
    *pbVar8 = bVar5 | bVar2;
    bVar2 = DAT_INTMEM_3d - 1;
    if ((bVar2 == DAT_INTMEM_3c) && (pbVar8 = (byte *)0x171, DAT_EXTMEM_0171 == '\0')) {
      common_1b80();
    }
    bVar5 = common_1cb0();
    *pbVar8 = bVar5 | DAT_INTMEM_3e;
    if (bVar2 != DAT_INTMEM_3c) {
      common_5062();
    }
    common_1ce7();
    DAT_INTMEM_3c = DAT_INTMEM_3c + 1;
  } while( true );
}



