/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION common_11d9 | CPU 0x11d9 | body 0x011d9 | file 0x011dd
 */

void common_11d9(void)

{
  common_1846(1);
  DAT_EXTMEM_c47a = 0xff;
  return;
}



/* FUNCTION common_11e5 | CPU 0x11e5 | body 0x011e5 | file 0x011e9
 */

byte common_11e5(char param_1,char param_2,byte param_3)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  char *pcVar7;
  code *pcVar8;
  
  DAT_INTMEM_43 = BANK1_R5;
  if (param_3 == 0) {
    if ((DAT_EXTMEM_05db & 1) == 0) {
      common_1760(0,*(undefined1 *)
                     CONCAT11('\x06' - (((0x49U < (byte)(DAT_EXTMEM_05cf * '\x14')) << 7) >> 7),
                              DAT_EXTMEM_05cf * '\x14' + 0xb6));
      DAT_INTMEM_3f = param_3;
      common_1760();
      if (param_2 != '\0' || param_1 != '\0') {
        DAT_INTMEM_3f = DAT_INTMEM_3f + 1;
      }
    }
    else {
      DAT_INTMEM_3f = DAT_EXTMEM_05de;
    }
    if ((DAT_EXTMEM_05db >> 3 & 1) != 0) {
      bVar2 = common_1689();
      bVar3 = 0;
      DAT_EXTMEM_05e1 = DAT_INTMEM_3f;
      if (bVar2 != 0) {
        DAT_EXTMEM_05e1 = DAT_INTMEM_3f / bVar2;
        bVar3 = DAT_INTMEM_3f % bVar2;
      }
      if (bVar3 != 0) {
        DAT_EXTMEM_05e1 = DAT_EXTMEM_05e1 + 1;
      }
      pcVar7 = &DAT_EXTMEM_9000;
      bVar3 = DAT_EXTMEM_9000;
      if ((bVar3 & 1) != 0) {
        common_15fa();
        if (*pcVar7 == -1) {
          pbVar5 = &DAT_EXTMEM_05e1;
          bVar3 = DAT_EXTMEM_05e1;
          common_1617();
          common_15f9(bVar3);
          *pbVar5 = bVar3;
          pcVar7 = &DAT_EXTMEM_06a5;
          DAT_EXTMEM_06a5 = 0;
        }
        common_1617();
        common_15fa(*pcVar7);
        if (*pcVar7 == BANK0_R7) {
          bVar3 = DAT_EXTMEM_c414;
          DAT_EXTMEM_c414 = bVar3 & 0x7f | 0x80;
        }
        else {
          bVar3 = DAT_EXTMEM_c414;
          DAT_EXTMEM_c414 = bVar3 & 0x7f;
        }
      }
    }
    if (0x81U - (((DAT_INTMEM_3f == 0) << 7) >> 7) < 0x81) {
      bVar3 = common_53da(0,0x24,5);
      return bVar3;
    }
    pbVar5 = &DAT_EXTMEM_05db;
    if ((DAT_EXTMEM_05db >> 2 & 1) != 0) {
      DAT_EXTMEM_05df = 0;
      bVar3 = DAT_INTMEM_3f & 0x1f;
      pbVar5 = (byte *)&DAT_EXTMEM_05e0;
      goto LAB_CODE_1524;
    }
  }
  else {
    pbVar5 = &DAT_EXTMEM_ce51;
    DAT_INTMEM_3f = DAT_EXTMEM_ce51;
    common_15fa();
    if (*pbVar5 == 0xff) {
      puVar6 = &DAT_EXTMEM_ce55;
      uVar1 = DAT_EXTMEM_ce55;
      common_1617();
      *puVar6 = uVar1;
      puVar6 = &DAT_EXTMEM_ce55;
      uVar1 = DAT_EXTMEM_ce55;
      common_15fa();
      *puVar6 = uVar1;
      pbVar5 = &DAT_EXTMEM_06a5;
      DAT_EXTMEM_06a5 = 0;
    }
  }
  if (DAT_INTMEM_3f == 1) {
    DAT_INTMEM_40 = DAT_EXTMEM_ce60;
    if (DAT_INTMEM_40 < 0x40) {
      DAT_EXTMEM_ce6e = DAT_INTMEM_40;
      DAT_EXTMEM_05e0 = DAT_INTMEM_40 + 1;
      pcVar8 = call_bank1_dc95 + 2;
      DAT_EXTMEM_05df = DAT_INTMEM_40;
      common_177a(DAT_INTMEM_43 + 0x59);
      common_15e2(DAT_INTMEM_40);
      common_16ad(DAT_INTMEM_40);
      common_15f9(1);
      *pcVar8 = (code)0x1;
      return 1;
    }
    return DAT_INTMEM_40 - 0x40;
  }
  common_1617();
  DAT_INTMEM_42 = *pbVar5;
  DAT_INTMEM_44 = common_1689();
  if (DAT_INTMEM_42 < 2) {
    if ((DAT_INTMEM_3f < 3) << 7 < '\0') {
      if (DAT_INTMEM_3f == 2) {
        pbVar5 = (byte *)0xce65;
        bVar3 = DAT_EXTMEM_ce65;
        DAT_INTMEM_41 = (bVar3 & 0x3f) * '\x02';
        if (0x3f < DAT_INTMEM_41) {
          return DAT_INTMEM_41 - 0x40;
        }
        common_16f1(DAT_INTMEM_41 - 0x40);
      }
    }
    else {
      cVar4 = (DAT_INTMEM_3f < 5) << 7;
      if (DAT_INTMEM_3f < 5) {
        bVar3 = common_17da(DAT_INTMEM_3f - 5);
        if (-1 < cVar4) {
          return bVar3;
        }
        DAT_INTMEM_41 = DAT_INTMEM_40 * '\x04';
        common_16f3();
        common_17fd();
      }
      else {
        cVar4 = (DAT_INTMEM_3f < 9) << 7;
        if (DAT_INTMEM_3f < 9) {
          bVar3 = common_17e6(DAT_INTMEM_3f - 9);
          if (-1 < cVar4) {
            return bVar3;
          }
          common_1645();
          pbVar5 = &DAT_CODE_5cc0;
          DAT_INTMEM_41 = (&DAT_CODE_5cc0)[DAT_INTMEM_40];
        }
        else {
          pbVar5 = (byte *)0xce5c;
          DAT_INTMEM_41 = DAT_EXTMEM_ce5c;
          if (DAT_INTMEM_41 == 0) {
            return 0;
          }
          if ((DAT_INTMEM_41 & 1) == 0) {
            if ((DAT_INTMEM_41 >> 1 & 1) == 0) {
              return DAT_INTMEM_41;
            }
            bVar3 = common_1756();
            *pbVar5 = bVar3;
            DAT_INTMEM_41 = 0x10;
          }
          else {
            bVar3 = common_174c();
            *pbVar5 = bVar3;
            DAT_INTMEM_41 = 0;
          }
        }
      }
    }
    common_15c9();
    common_16ab();
    bVar3 = DAT_INTMEM_3f;
  }
  else {
    common_15fa(DAT_INTMEM_42 - 2);
    bVar3 = DAT_INTMEM_43;
    if (*pbVar5 != DAT_INTMEM_42) {
      if (DAT_INTMEM_44 == '\x02') {
        common_15e3();
        bVar3 = common_5499(*pbVar5);
        return bVar3;
      }
      if (DAT_INTMEM_44 == '\b') {
        common_15e3();
        bVar3 = common_54cf(*pbVar5);
        return bVar3;
      }
      if (DAT_INTMEM_44 == '\x04') {
        common_15e3();
        bVar3 = common_5442(*pbVar5);
        return bVar3;
      }
      common_15e3();
      bVar3 = common_53fe(*pbVar5);
      return bVar3;
    }
    do {
      DAT_INTMEM_45 = *(byte *)CONCAT11(-(((0xd0 < bVar3) << 7) >> 7),bVar3 + 0x2f);
      DAT_INTMEM_46 = '\0';
      if (DAT_INTMEM_45 == 0x21) goto LAB_CODE_1373;
      bVar3 = DAT_INTMEM_45;
    } while (*(char *)CONCAT11('\x06' - (((0x7d < DAT_INTMEM_45) << 7) >> 7),DAT_INTMEM_45 + 0x82)
             != '\0');
    DAT_INTMEM_46 = '\x01';
LAB_CODE_1373:
    DAT_INTMEM_47 = DAT_INTMEM_42 * DAT_INTMEM_44;
    if (0x20 < DAT_INTMEM_47) {
      DAT_INTMEM_47 = 0x20;
    }
    if (DAT_INTMEM_44 == '\x02') {
      pbVar5 = (byte *)0xce65;
      bVar3 = DAT_EXTMEM_ce65;
      DAT_INTMEM_40 = (bVar3 & 0x3f) * '\x02';
      if (0x3f < DAT_INTMEM_40) {
        return DAT_INTMEM_40 - 0x40;
      }
      cVar4 = (DAT_INTMEM_46 == '\0') << 7;
      DAT_INTMEM_41 = DAT_INTMEM_40;
      if ((DAT_INTMEM_46 == '\x01') && (bVar3 = common_167d(), cVar4 < '\0')) {
        return bVar3;
      }
      common_16f1();
    }
    else {
      cVar4 = (5 < DAT_INTMEM_44 - 2U) << 7;
      if (DAT_INTMEM_44 == '\b') {
        bVar3 = common_17e6();
        if (-1 < cVar4) {
          return bVar3;
        }
        pbVar5 = &DAT_CODE_5cc0;
        DAT_INTMEM_41 = (&DAT_CODE_5cc0)[DAT_INTMEM_40];
        cVar4 = (DAT_INTMEM_46 == '\0') << 7;
        if ((DAT_INTMEM_46 == '\x01') && (bVar3 = common_167d(), cVar4 < '\0')) {
          return bVar3;
        }
        common_1645();
      }
      else {
        cVar4 = (0xfb < DAT_INTMEM_44 - 8U) << 7;
        if (DAT_INTMEM_44 == '\x04') {
          DAT_INTMEM_41 = DAT_EXTMEM_01b4;
          pbVar5 = (byte *)0xce5f;
          bVar3 = DAT_EXTMEM_ce5f;
          if ((bVar3 & (&DAT_CODE_5cc8)[DAT_EXTMEM_01b4]) == 0) {
            bVar3 = common_17da();
            if (-1 < cVar4) {
              return bVar3;
            }
            DAT_INTMEM_41 = DAT_INTMEM_40 * '\x04';
            cVar4 = (DAT_INTMEM_46 == '\0') << 7;
            if ((DAT_INTMEM_46 == '\x01') && (bVar3 = common_167d(), cVar4 < '\0')) {
              return bVar3;
            }
          }
          else if ((DAT_INTMEM_46 == '\x01') && (bVar3 = common_167d(), cVar4 < '\0')) {
            return bVar3;
          }
          common_16f1();
          common_17fd();
        }
        else {
          pbVar5 = (byte *)0xce5c;
          DAT_INTMEM_41 = DAT_EXTMEM_ce5c;
          cVar4 = (DAT_INTMEM_46 == '\0') << 7;
          if ((DAT_INTMEM_46 == '\x01') && (bVar3 = common_167d(), cVar4 < '\0')) {
            return bVar3;
          }
          if (DAT_INTMEM_41 == 0) {
            return 0;
          }
          if ((DAT_INTMEM_41 & 1) == 0) {
            if ((DAT_INTMEM_41 >> 1 & 1) == 0) {
              return DAT_INTMEM_41;
            }
            bVar3 = common_1756();
            *pbVar5 = bVar3;
            DAT_INTMEM_41 = 0x10;
          }
          else {
            bVar3 = common_174c();
            *pbVar5 = bVar3;
            DAT_INTMEM_41 = 0;
          }
        }
      }
    }
    common_15c9();
    common_16ab();
    bVar3 = DAT_INTMEM_3f;
  }
LAB_CODE_1524:
  *pbVar5 = bVar3;
  return bVar3;
}



/* FUNCTION common_1528 | CPU 0x1528 | body 0x01528 | file 0x0152c
 */

char common_1528(byte param_1,char param_2)

{
  undefined1 uVar1;
  byte bVar2;
  byte bVar3;
  char cVar4;
  
  common_0e08(&UNK_CODE_0ad4);
  uVar1 = DAT_EXTMEM_0ad7;
  common_0e20(0x5c8,DAT_EXTMEM_0ad7);
  bVar2 = param_1 + 0x18;
  param_2 = param_2 - (((0xe7 < param_1) << 7) >> 7);
  common_0c29(uVar1,bVar2,param_2);
  uVar1 = DAT_EXTMEM_0ad6;
  common_0e20(0x5c8,DAT_EXTMEM_0ad6);
  bVar3 = bVar2 + 0x19;
  param_2 = param_2 - (((0xe6 < bVar2) << 7) >> 7);
  common_0c29(uVar1,bVar3,param_2);
  uVar1 = DAT_EXTMEM_0ad5;
  common_0e20(0x5c8,DAT_EXTMEM_0ad5);
  bVar2 = bVar3 + 0x1a;
  param_2 = param_2 - (((0xe5 < bVar3) << 7) >> 7);
  common_0c29(uVar1,bVar2,param_2);
  uVar1 = DAT_EXTMEM_0ad4;
  common_0e20(0x5c8,DAT_EXTMEM_0ad4);
  bVar3 = bVar2 + 0x1b;
  param_2 = param_2 - (((0xe4 < bVar2) << 7) >> 7);
  common_0c29(uVar1,bVar3,param_2);
  common_0e20(0x5c8);
  bVar2 = bVar3 + 0x28;
  param_2 = param_2 - (((0xd7 < bVar3) << 7) >> 7);
  common_0c29(1,bVar2,param_2);
  common_0e20(0x5c8);
  cVar4 = bVar2 + 0x2a;
  common_0c29(0x1f,cVar4,param_2 - (((0xd5 < bVar2) << 7) >> 7));
  common_0e20(0x5c8);
  return cVar4;
}



/* FUNCTION common_15a7 | CPU 0x15a7 | body 0x015a7 | file 0x015ab
 */

undefined1 common_15a7(undefined1 param_1)

{
  common_0c29();
  common_0e20(0x5c8);
  return param_1;
}



/* FUNCTION common_15aa | CPU 0x15aa | body 0x015aa | file 0x015ae
 */

undefined1 common_15aa(undefined1 param_1)

{
  common_0e20(0x5c8);
  return param_1;
}



/* FUNCTION common_15b2 | CPU 0x15b2 | body 0x015b2 | file 0x015b6
 */

void common_15b2(byte param_1,char param_2,undefined1 param_3)

{
  common_0c29(param_3,param_1 + 0x28,param_2 - (((0xd7 < param_1) << 7) >> 7));
  return;
}



/* FUNCTION common_15b4 | CPU 0x15b4 | body 0x015b4 | file 0x015b8
 */

void common_15b4(undefined1 param_1,char param_2,undefined1 param_3)

{
  char in_PSW;
  
  common_0c29(param_3,param_1,param_2 - (in_PSW >> 7));
  return;
}



/* FUNCTION common_15bc | CPU 0x15bc | body 0x015bc | file 0x015c0
 */

void common_15bc(void)

{
  common_0e14(DAT_EXTMEM_0864,&UNK_CODE_0872,0x22);
  return;
}



/* FUNCTION common_15c0 | CPU 0x15c0 | body 0x015c0 | file 0x015c4
 */

void common_15c0(void)

{
  common_0e14(&UNK_CODE_0872,0x22);
  return;
}



/* FUNCTION common_15c3 | CPU 0x15c3 | body 0x015c3 | file 0x015c7
 */

void common_15c3(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION common_15c9 | CPU 0x15c9 | body 0x015c9 | file 0x015cd
 */

char common_15c9(void)

{
  DAT_EXTMEM_05df = DAT_INTMEM_41;
  DAT_EXTMEM_05e0 = DAT_INTMEM_41 + DAT_INTMEM_3f & 0x1f;
  *(char *)CONCAT11(-(((0xa6 < DAT_INTMEM_43) << 7) >> 7),DAT_INTMEM_43 + 0x59) = DAT_INTMEM_41;
  return '\x01' - (((0xb1 < DAT_INTMEM_43) << 7) >> 7);
}



/* FUNCTION common_15e2 | CPU 0x15e2 | body 0x015e2 | file 0x015e6
 */

char common_15e2(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return '\x01' - (((0xb1 < DAT_INTMEM_43) << 7) >> 7);
}



/* FUNCTION common_15e3 | CPU 0x15e3 | body 0x015e3 | file 0x015e7
 */

char common_15e3(void)

{
  return '\x01' - (((0xb1 < DAT_INTMEM_43) << 7) >> 7);
}



/* FUNCTION common_15ef | CPU 0x15ef | body 0x015ef | file 0x015f3
 */

void common_15ef(byte param_1,char param_2)

{
  common_0c0b(param_1 + 0xe,param_2 - (((0xf1 < param_1) << 7) >> 7));
  return;
}



/* FUNCTION common_15f2 | CPU 0x15f2 | body 0x015f2 | file 0x015f6
 */

void common_15f2(undefined1 param_1,char param_2)

{
  char in_PSW;
  
  common_0c0b(param_1,param_2 - (in_PSW >> 7));
  return;
}



/* FUNCTION common_15f9 | CPU 0x15f9 | body 0x015f9 | file 0x015fd
 */

char common_15f9(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return '\x01' - (((0x8e < DAT_INTMEM_43) << 7) >> 7);
}



/* FUNCTION common_15fa | CPU 0x15fa | body 0x015fa | file 0x015fe
 */

char common_15fa(void)

{
  return '\x01' - (((0x8e < DAT_INTMEM_43) << 7) >> 7);
}



/* FUNCTION common_15fe | CPU 0x15fe | body 0x015fe | file 0x01602
 */

char common_15fe(void)

{
  char in_PSW;
  
  return '\x01' - (in_PSW >> 7);
}



/* FUNCTION common_1606 | CPU 0x1606 | body 0x01606 | file 0x0160a
 */

char common_1606(void)

{
  return -(((0x60 < DAT_INTMEM_4f) << 7) >> 7);
}



/* FUNCTION common_1613 | CPU 0x1613 | body 0x01613 | file 0x01617
 */

char common_1613(void)

{
  return -(((0x60 < DAT_INTMEM_4f) << 7) >> 7);
}



/* FUNCTION common_1617 | CPU 0x1617 | body 0x01617 | file 0x0161b
 */

char common_1617(void)

{
  char in_PSW;
  
  return -(in_PSW >> 7);
}



/* FUNCTION common_161f | CPU 0x161f | body 0x0161f | file 0x01623
 */

undefined1 common_161f(void)

{
  return *(undefined1 *)
          CONCAT11('\x06' - (((0x57U < (byte)(DAT_EXTMEM_05cf * '\x14')) << 7) >> 7),
                   DAT_EXTMEM_05cf * '\x14' + 0xa8);
}



/* FUNCTION common_1632 | CPU 0x1632 | body 0x01632 | file 0x01636
 */

char common_1632(byte param_1)

{
  return -0x32 - (((0xbf < param_1) << 7) >> 7);
}



/* FUNCTION common_1634 | CPU 0x1634 | body 0x01634 | file 0x01638
 */

char common_1634(byte param_1,byte param_2)

{
  return -0x32 - ((CARRY1(param_1,param_2) << 7) >> 7);
}



/* FUNCTION common_163d | CPU 0x163d | body 0x0163d | file 0x01641
 */

undefined1 common_163d(undefined1 param_1)

{
  common_0e20(7);
  return param_1;
}



/* FUNCTION common_1645 | CPU 0x1645 | body 0x01645 | file 0x01649
 */

void common_1645(void)

{
  *(undefined1 *)
   CONCAT11(((((3 < DAT_INTMEM_40) << 7) >> 7) - (((0xbf < -DAT_INTMEM_40 + 3) << 7) >> 7)) + -0x32,
            -DAT_INTMEM_40 + 'C') = 0xff;
  return;
}



/* FUNCTION common_164a | CPU 0x164a | body 0x0164a | file 0x0164e
 */

void common_164a(byte param_1)

{
  char in_PSW;
  
  *(undefined1 *)CONCAT11(((in_PSW >> 7) - (((0xbf < param_1) << 7) >> 7)) + -0x32,param_1 + 0x40) =
       0xff;
  return;
}



/* FUNCTION common_165d | CPU 0x165d | body 0x0165d | file 0x01661
 */

void common_165d(undefined1 param_1)

{
  byte bVar1;
  
  common_4b16(0,0x40,param_1,0);
  common_0e29(0x5c8,0,0xa0,1);
  bVar1 = DAT_EXTMEM_c8d8;
  DAT_EXTMEM_c8d8 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION common_1676 | CPU 0x1676 | body 0x01676 | file 0x0167a
 */

void common_1676(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION common_167d | CPU 0x167d | body 0x0167d | file 0x01681
 */

char common_167d(void)

{
  char cVar1;
  
  DAT_EXTMEM_ce96 = DAT_INTMEM_41;
  cVar1 = DAT_EXTMEM_ce97;
  return cVar1 - DAT_INTMEM_47;
}



/* FUNCTION common_1689 | CPU 0x1689 | body 0x01689 | file 0x0168d
 */

undefined1 common_1689(void)

{
  return *(undefined1 *)
          CONCAT11('\x06' - (((0x46U < (byte)(DAT_EXTMEM_05cf * '\x14')) << 7) >> 7),
                   DAT_EXTMEM_05cf * '\x14' + 0xb9);
}



/* FUNCTION common_169c | CPU 0x169c | body 0x0169c | file 0x016a0
 */

char common_169c(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return '\x05' - (((0x47 < DAT_EXTMEM_05ce) << 7) >> 7);
}



/* FUNCTION common_16a1 | CPU 0x16a1 | body 0x016a1 | file 0x016a5
 */

char common_16a1(byte param_1)

{
  return '\x05' - (((0x47 < param_1) << 7) >> 7);
}



/* FUNCTION common_16a3 | CPU 0x16a3 | body 0x016a3 | file 0x016a7
 */

char common_16a3(void)

{
  char in_PSW;
  
  return '\x05' - (in_PSW >> 7);
}



/* FUNCTION common_16ab | CPU 0x16ab | body 0x016ab | file 0x016af
 */

char common_16ab(undefined1 *param_1)

{
  *param_1 = DAT_INTMEM_41;
  return -(((0x83 < DAT_INTMEM_43) << 7) >> 7);
}



/* FUNCTION common_16ad | CPU 0x16ad | body 0x016ad | file 0x016b1
 */

char common_16ad(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return -(((0x83 < DAT_INTMEM_43) << 7) >> 7);
}



/* FUNCTION common_16b2 | CPU 0x16b2 | body 0x016b2 | file 0x016b6
 */

char common_16b2(void)

{
  char in_PSW;
  
  return -(in_PSW >> 7);
}



/* FUNCTION common_16ba | CPU 0x16ba | body 0x016ba | file 0x016be
 */

char common_16ba(void)

{
  return '\x05' - (((0x1dU < (byte)(DAT_INTMEM_50 * '\x04')) << 7) >> 7);
}



/* FUNCTION common_16bc | CPU 0x16bc | body 0x016bc | file 0x016c0
 */

char common_16bc(char param_1)

{
  return '\x05' - (((0x1dU < (byte)(param_1 * '\x04')) << 7) >> 7);
}



/* FUNCTION common_16ca | CPU 0x16ca | body 0x016ca | file 0x016ce
 */

char common_16ca(void)

{
  return '\x05' - (((0x3b < DAT_EXTMEM_05ce) << 7) >> 7);
}



/* FUNCTION common_16cf | CPU 0x16cf | body 0x016cf | file 0x016d3
 */

char common_16cf(byte param_1)

{
  return '\x05' - (((0x3b < param_1) << 7) >> 7);
}



/* FUNCTION common_16d1 | CPU 0x16d1 | body 0x016d1 | file 0x016d5
 */

char common_16d1(void)

{
  char in_PSW;
  
  return '\x05' - (in_PSW >> 7);
}



/* FUNCTION common_16d9 | CPU 0x16d9 | body 0x016d9 | file 0x016dd
 */

char common_16d9(void)

{
  return '\x06' - (((0xdd < DAT_INTMEM_52) << 7) >> 7);
}



/* FUNCTION common_16dd | CPU 0x16dd | body 0x016dd | file 0x016e1
 */

char common_16dd(void)

{
  char in_PSW;
  
  return '\x06' - (in_PSW >> 7);
}



/* FUNCTION common_16e5 | CPU 0x16e5 | body 0x016e5 | file 0x016e9
 */

char common_16e5(byte *param_1)

{
  return '\x05' - (((0x43 < *param_1) << 7) >> 7);
}



/* FUNCTION common_16e7 | CPU 0x16e7 | body 0x016e7 | file 0x016eb
 */

char common_16e7(byte param_1)

{
  return '\x05' - (((0x43 < param_1) << 7) >> 7);
}



/* FUNCTION common_16e9 | CPU 0x16e9 | body 0x016e9 | file 0x016ed
 */

char common_16e9(void)

{
  char in_PSW;
  
  return '\x05' - (in_PSW >> 7);
}



/* FUNCTION common_16f1 | CPU 0x16f1 | body 0x016f1 | file 0x016f5
 */

void common_16f1(void)

{
  DAT_EXTMEM_ce6e = DAT_INTMEM_41;
  DAT_EXTMEM_ce6e = DAT_INTMEM_41 + '\x01';
  return;
}



/* FUNCTION common_16f3 | CPU 0x16f3 | body 0x016f3 | file 0x016f7
 */

void common_16f3(char param_1)

{
  DAT_EXTMEM_ce6e = param_1;
  DAT_EXTMEM_ce6e = param_1 + '\x01';
  return;
}



/* FUNCTION common_16fa | CPU 0x16fa | body 0x016fa | file 0x016fe
 */

char common_16fa(undefined1 param_1,undefined1 *param_2,byte param_3)

{
  *param_2 = param_1;
  return '\x05' - (((0x2b < param_3) << 7) >> 7);
}



/* FUNCTION common_16fb | CPU 0x16fb | body 0x016fb | file 0x016ff
 */

char common_16fb(byte param_1)

{
  return '\x05' - (((0x2b < param_1) << 7) >> 7);
}



/* FUNCTION common_1706 | CPU 0x1706 | body 0x01706 | file 0x0170a
 */

void common_1706(char param_1,char param_2)

{
  char in_PSW;
  
  common_0c29(0,param_1 + (param_2 - (in_PSW >> 7)));
  common_0ca7(&UNK_CODE_0ad3,1);
  return;
}



/* FUNCTION common_170f | CPU 0x170f | body 0x0170f | file 0x01713
 */

void common_170f(void)

{
  common_0ca7(1);
  return;
}



/* FUNCTION common_1715 | CPU 0x1715 | body 0x01715 | file 0x01719
 */

undefined1 common_1715(byte param_1,byte *param_2)

{
  *param_2 = param_1;
  return (char)((ushort)*param_2 * 0x40 >> 8);
}



/* FUNCTION common_1716 | CPU 0x1716 | body 0x01716 | file 0x0171a
 */

undefined1 common_1716(byte *param_1)

{
  return (char)((ushort)*param_1 * 0x40 >> 8);
}



/* FUNCTION common_1721 | CPU 0x1721 | body 0x01721 | file 0x01725
 */

char common_1721(byte param_1)

{
  return '\x05' - (((0x2f < param_1) << 7) >> 7);
}



/* FUNCTION common_172c | CPU 0x172c | body 0x0172c | file 0x01730
 */

char common_172c(byte param_1)

{
  return '\x05' - (((0x3f < param_1) << 7) >> 7);
}



/* FUNCTION common_172e | CPU 0x172e | body 0x0172e | file 0x01732
 */

char common_172e(void)

{
  char in_PSW;
  
  return '\x05' - (in_PSW >> 7);
}



/* FUNCTION common_1736 | CPU 0x1736 | body 0x01736 | file 0x0173a
 */

void common_1736(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c8d6;
  DAT_EXTMEM_c8d6 = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_c8d6;
  DAT_EXTMEM_c8d6 = bVar1 & 0xfb;
  return;
}



/* FUNCTION common_1739 | CPU 0x1739 | body 0x01739 | file 0x0173d
 */

void common_1739(byte *param_1)

{
  *param_1 = *param_1 & 0xf7;
  *param_1 = *param_1 & 0xfb;
  return;
}



/* FUNCTION common_1742 | CPU 0x1742 | body 0x01742 | file 0x01746
 */

undefined1 common_1742(undefined1 *param_1)

{
  undefined1 uVar1;
  
  uVar1 = *param_1;
  common_0e20(0x5c8,uVar1);
  return uVar1;
}



/* FUNCTION common_174c | CPU 0x174c | body 0x0174c | file 0x01750
 */

void common_174c(void)

{
  DAT_EXTMEM_ce43 = 0xff;
  return;
}



/* FUNCTION common_1756 | CPU 0x1756 | body 0x01756 | file 0x0175a
 */

void common_1756(void)

{
  DAT_EXTMEM_ce41 = 0xff;
  return;
}



/* FUNCTION common_1760 | CPU 0x1760 | body 0x01760 | file 0x01764
 */

void common_1760(void)

{
  common_0c52(0,BANK0_R3,DAT_EXTMEM_05dd,DAT_EXTMEM_05de);
  return;
}



/* FUNCTION common_176f | CPU 0x176f | body 0x0176f | file 0x01773
 */

void common_176f(void)

{
  common_0e08(0,0,0,0);
  return;
}



/* FUNCTION common_1777 | CPU 0x1777 | body 0x01777 | file 0x0177b
 */

char common_1777(byte param_1)

{
  return -(((0xa6 < param_1) << 7) >> 7);
}



/* FUNCTION common_177a | CPU 0x177a | body 0x0177a | file 0x0177e
 */

char common_177a(void)

{
  char in_PSW;
  
  return -(in_PSW >> 7);
}



/* FUNCTION common_1782 | CPU 0x1782 | body 0x01782 | file 0x01786
 */

void common_1782(void)

{
  common_4b16(4,0xb8);
  return;
}



/* FUNCTION common_1790 | CPU 0x1790 | body 0x01790 | file 0x01794
 */

char common_1790(char param_1)

{
  return '\x05' - (((0x1cU < (byte)(param_1 * '\x04')) << 7) >> 7);
}



/* FUNCTION common_179e | CPU 0x179e | body 0x0179e | file 0x017a2
 */

char common_179e(char param_1)

{
  return '\x05' - (((0x1bU < (byte)(param_1 * '\x04')) << 7) >> 7);
}



/* FUNCTION common_17ac | CPU 0x17ac | body 0x017ac | file 0x017b0
 */

void common_17ac(void)

{
  DAT_EXTMEM_09a4 = 1;
  return;
}



/* FUNCTION common_17b3 | CPU 0x17b3 | body 0x017b3 | file 0x017b7
 */

undefined1 common_17b3(void)

{
  return 0xff;
}



/* FUNCTION common_17ba | CPU 0x17ba | body 0x017ba | file 0x017be
 */

void common_17ba(void)

{
  DAT_EXTMEM_0ad3 = 0;
  DAT_EXTMEM_0ad4 = 0;
  return;
}



/* FUNCTION common_17c2 | CPU 0x17c2 | body 0x017c2 | file 0x017c6
 */

char common_17c2(void)

{
  return -(((0x3d < DAT_INTMEM_4f) << 7) >> 7);
}



/* FUNCTION common_17ce | CPU 0x17ce | body 0x017ce | file 0x017d2
 */

void common_17ce(void)

{
  DAT_EXTMEM_06d0 = 0;
  DAT_EXTMEM_06cf = 8;
  return;
}



/* FUNCTION common_17da | CPU 0x17da | body 0x017da | file 0x017de
 */

char common_17da(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ce66;
  DAT_INTMEM_40 = bVar1 & 0x1f;
  return (bVar1 & 0x1f) - 0x10;
}



/* FUNCTION common_17e6 | CPU 0x17e6 | body 0x017e6 | file 0x017ea
 */

char common_17e6(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ce67;
  DAT_INTMEM_40 = bVar1 & 0xf;
  return (bVar1 & 0xf) - 8;
}



/* FUNCTION common_17f2 | CPU 0x17f2 | body 0x017f2 | file 0x017f6
 */

char common_17f2(byte param_1)

{
  return '\x03' - (param_1 >> 3);
}



/* FUNCTION common_17fd | CPU 0x17fd | body 0x017fd | file 0x01801
 */

void common_17fd(char *param_1)

{
  *param_1 = DAT_INTMEM_41 + '\x02';
  *param_1 = DAT_INTMEM_41 + '\x03';
  return;
}



/* FUNCTION common_1808 | CPU 0x1808 | body 0x01808 | file 0x0180c
 */

void common_1808(void)

{
  common_4b16(0x10);
  return;
}



/* FUNCTION common_1812 | CPU 0x1812 | body 0x01812 | file 0x01816
 */

undefined1 common_1812(void)

{
  return DAT_EXTMEM_0ad4;
}



/* FUNCTION common_181c | CPU 0x181c | body 0x0181c | file 0x01820
 */

void common_181c(void)

{
  DAT_EXTMEM_0864 = DAT_EXTMEM_0866;
  return;
}



/* FUNCTION common_1826 | CPU 0x1826 | body 0x01826 | file 0x0182a
 */

void common_1826(void)

{
  common_0e20(0x5cb);
  return;
}



/* FUNCTION common_182c | CPU 0x182c | body 0x0182c | file 0x01830
 */

byte common_182c(byte param_1)

{
  return param_1 >> 2 | 0x20;
}



/* FUNCTION common_1836 | CPU 0x1836 | body 0x01836 | file 0x0183a
 */

char common_1836(byte param_1,char param_2)

{
  return param_2 - (((0xd3 < param_1) << 7) >> 7);
}



/* FUNCTION common_183d | CPU 0x183d | body 0x0183d | file 0x01841
 */

void common_183d(undefined1 param_1,char param_2)

{
  char in_PSW;
  
  common_0c29(0x20,param_1,param_2 - (in_PSW >> 7));
  return;
}



/* FUNCTION common_1846 | CPU 0x1846 | body 0x01846 | file 0x0184a
 */

void common_1846(byte param_1,char param_2,byte param_3,byte param_4,byte param_5,char param_6)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  char cVar5;
  byte *pbVar6;
  undefined1 *puVar7;
  
  DAT_EXTMEM_0aad = param_6;
  if (param_6 != '\x01') {
    if (param_6 == '\0') {
      bVar4 = DAT_EXTMEM_ce88;
      DAT_EXTMEM_ce88 = bVar4 & 0xc0 | BANK1_R5;
      do {
        bVar4 = DAT_EXTMEM_ce89;
      } while ((bVar4 & 1) == 0);
      DAT_INTMEM_39 = '\x01';
      goto LAB_CODE_1a74;
    }
    DAT_EXTMEM_0056 = DAT_EXTMEM_911d;
    DAT_EXTMEM_0057 = DAT_EXTMEM_911e;
    DAT_EXTMEM_0052 = DAT_EXTMEM_0052 | 6;
    DAT_INTMEM_38 = 0x20;
    if (DAT_EXTMEM_0b3c == '\0') {
      DAT_EXTMEM_0b3b = DAT_EXTMEM_0b3c;
    }
    goto LAB_CODE_1ab7;
  }
  if ((DAT_EXTMEM_000a == 0) && (DAT_EXTMEM_0b5b = 1, DAT_EXTMEM_0b92 != '\0')) {
    call_bank0_e125(1);
  }
  DAT_INTMEM_38 = DAT_EXTMEM_c47a;
  DAT_EXTMEM_ce88 = DAT_INTMEM_38;
  do {
    bVar4 = DAT_EXTMEM_ce89;
  } while ((bVar4 & 1) == 0);
  DAT_EXTMEM_000a = DAT_EXTMEM_000a + 1;
  bVar4 = DAT_EXTMEM_924c;
  if (DAT_EXTMEM_000a < 3) {
    DAT_EXTMEM_924c = bVar4 & 0xfe;
  }
  else {
    DAT_EXTMEM_924c = bVar4 & 0xfe | 1;
  }
  pbVar6 = &DAT_EXTMEM_0051;
  bVar4 = DAT_EXTMEM_0051;
  common_32b9();
  *pbVar6 = DAT_INTMEM_38;
  common_3338();
  *pbVar6 = bVar4;
  common_32bb();
  *pbVar6 = 0x22;
  DAT_EXTMEM_0051 = DAT_INTMEM_38;
  if ((((BANK1_R5 == 0x22) && (cVar5 = DAT_EXTMEM_ce6c, cVar5 < '\0')) && (DAT_EXTMEM_0b3d != '\0'))
     && (bVar4 = DAT_EXTMEM_ce89, (bVar4 >> 1 & 1) != 1)) {
    uVar1 = DAT_EXTMEM_ceb2;
    uVar2 = DAT_EXTMEM_ceb3;
    DAT_EXTMEM_c4ea = uVar1;
    DAT_EXTMEM_c4eb = uVar2;
    puVar7 = &DAT_EXTMEM_c4e8;
    DAT_EXTMEM_c4e8 = DAT_INTMEM_38;
    BANK1_R5 = DAT_INTMEM_38;
    common_303a();
    common_3241();
    *puVar7 = 0;
    return;
  }
  common_32d4();
  DAT_INTMEM_39 = DAT_EXTMEM_ceb0;
  DAT_EXTMEM_c4ea = DAT_EXTMEM_0056;
  puVar7 = &DAT_EXTMEM_c4eb;
  DAT_EXTMEM_c4eb = DAT_EXTMEM_0057;
  cVar5 = DAT_EXTMEM_0057;
  common_3241();
  *puVar7 = 0;
  bVar4 = DAT_EXTMEM_c4ec;
  if ((bVar4 & 1) == 1) {
    param_4 = 0;
    do {
      bVar4 = DAT_EXTMEM_c4ed;
      DAT_EXTMEM_c4ed = bVar4 & 0xc0 | param_4;
      param_2 = DAT_EXTMEM_c4ee;
      pbVar6 = &DAT_EXTMEM_c4ef;
      cVar5 = DAT_EXTMEM_c4ef;
      if ((cVar5 == BANK0_R7) && (param_2 == BANK0_R6)) {
        DAT_EXTMEM_0ab2 = (byte)((ushort)param_4 * 0x30);
        DAT_EXTMEM_0ab1 = (char)((ushort)param_4 * 0x30 >> 8) + -0x28;
        pbVar6 = &DAT_EXTMEM_0ab2;
        cVar5 = DAT_EXTMEM_0ab1;
        break;
      }
      param_4 = param_4 + 1;
      cVar5 = DAT_EXTMEM_0056;
    } while (param_4 != 0x20);
    bVar4 = param_4 - 0x20;
    if (param_4 < 0x20) {
      bVar3 = param_4 >> 3;
      common_329c(cVar5);
      if (*pbVar6 == 0) {
        bVar4 = *(byte *)CONCAT11(-0x70 - (((0x5e < param_4) << 7) >> 7),param_4 + 0xa1);
        if ((bVar4 & 1) != 0) {
          common_4f50();
          call_bank0_be9a(2);
          *(undefined1 *)
           CONCAT11(DAT_EXTMEM_0ab1 - (((0xf8 < DAT_EXTMEM_0ab2) << 7) >> 7),DAT_EXTMEM_0ab2 + 7) =
               10;
          DAT_EXTMEM_0052 = 0;
          return;
        }
      }
      else {
        param_5 = param_4 & 7;
        common_329c(bVar3);
        param_3 = *pbVar6;
        bVar4 = 0;
        if ((param_3 & (&DAT_CODE_5cb8)[param_5]) != 0) {
          cVar5 = bVar3 + 0x96;
          *(undefined1 *)CONCAT11(-0x70 - (((0x69 < bVar3) << 7) >> 7),cVar5) =
               (&DAT_CODE_5cb8)[param_5];
          goto LAB_CODE_19ba;
        }
      }
    }
    common_3314(bVar4);
  }
  else {
LAB_CODE_19ba:
    DAT_EXTMEM_c4e8 = DAT_INTMEM_38;
    if (DAT_INTMEM_39 == '\x01') {
      if (BANK1_R5 != 0x22) {
        puVar7 = &DAT_EXTMEM_0052;
        DAT_EXTMEM_0052 = 0;
        common_32b1(DAT_INTMEM_38 + 8);
        *puVar7 = 0xc4;
        return;
      }
      BANK1_R5 = DAT_INTMEM_38;
LAB_CODE_1a74:
      if (DAT_INTMEM_39 != '\x01') {
        common_4264(DAT_INTMEM_38);
        DAT_EXTMEM_0052 = 0;
        return;
      }
      bVar4 = DAT_EXTMEM_ce89;
      if (((bVar4 >> 1 & 1) == 1) || (DAT_EXTMEM_0b3d == '\0')) {
        common_3262(BANK1_R5);
        common_32d4();
        common_3378();
        puVar7 = &DAT_EXTMEM_0007;
        common_0e29(param_1 + 1,param_2 - (((0xfe < param_1) << 7) >> 7));
        common_32fc();
        DAT_EXTMEM_0b39 = *puVar7;
        common_3d7f();
        DAT_EXTMEM_0052 = 0;
        return;
      }
      common_303a();
      return;
    }
    if (DAT_INTMEM_39 == '\x05') {
      common_3262(DAT_INTMEM_38);
      common_32fc();
      common_0dc7();
      if (((param_3 == 0 && param_4 == 0) && param_5 == 0) && cVar5 == '\0') {
        common_3378();
        common_32ff();
        common_0dc7();
        param_2 = '\0';
        param_1 = 0;
        cVar5 = '\0';
        common_0d65(0,0,0,0);
        if (-1 < cVar5) {
          common_3378();
          common_0e29(7);
          goto LAB_CODE_1a74;
        }
      }
      DAT_EXTMEM_0054 = 9;
    }
    else {
      DAT_EXTMEM_0054 = 2;
    }
    DAT_EXTMEM_0052 = DAT_EXTMEM_0052 | 0x10;
  }
LAB_CODE_1ab7:
  if ((DAT_EXTMEM_0052 >> 5 & 1) != 0) {
    common_334b(0x9201);
    common_4f50();
    bVar4 = DAT_EXTMEM_9201;
    DAT_EXTMEM_9201 = bVar4 & 0xef;
    call_bank0_be9a(2);
    common_3314();
  }
  common_0206(DAT_EXTMEM_0052,DAT_INTMEM_38);
  DAT_EXTMEM_0052 = 0;
  return;
}



/* FUNCTION common_1ae6 | CPU 0x1ae6 | body 0x01ae6 | file 0x01aea
 */

void common_1ae6(undefined1 param_1)

{
  byte bVar1;
  
  bVar1 = (byte)((ushort)DAT_EXTMEM_0b45 * 0x40);
  DAT_EXTMEM_06d4 = DAT_EXTMEM_021b + bVar1;
  DAT_EXTMEM_06d3 =
       DAT_EXTMEM_021a +
       ((char)((ushort)DAT_EXTMEM_0b45 * 0x40 >> 8) - ((CARRY1(DAT_EXTMEM_021b,bVar1) << 7) >> 7));
  DAT_EXTMEM_06d2 = BANK1_R5;
  DAT_EXTMEM_06d5 = BANK3_R0;
  DAT_EXTMEM_06d6 = BANK3_R1;
  DAT_EXTMEM_06d1 = param_1;
  common_0dbb(0xe,DAT_EXTMEM_06d3);
  common_0e08("ws/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
  common_0dbb(0x12);
  common_0e08("indows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
  return;
}



/* FUNCTION common_1b0a | CPU 0x1b0a | body 0x01b0a | file 0x01b0e
 */

void common_1b0a(undefined1 param_1)

{
  DAT_EXTMEM_06d5 = BANK3_R0;
  DAT_EXTMEM_06d6 = BANK3_R1;
  DAT_EXTMEM_06d2 = param_1;
  common_0dbb(0xe);
  common_0e08("ws/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
  common_0dbb(0x12);
  common_0e08("indows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
  return;
}



/* FUNCTION common_1b0d | CPU 0x1b0d | body 0x01b0d | file 0x01b11
 */

void common_1b0d(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_06d5 = BANK3_R0;
  DAT_EXTMEM_06d6 = BANK3_R1;
  common_0dbb(0xe);
  common_0e08("ws/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
  common_0dbb(0x12);
  common_0e08("indows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
  return;
}



/* FUNCTION common_1b32 | CPU 0x1b32 | body 0x01b32 | file 0x01b36
 */

undefined1 common_1b32(void)

{
  char *pcVar1;
  
  pcVar1 = (char *)CONCAT11('\x01' - (((0x8e < DAT_INTMEM_3e) << 7) >> 7),DAT_INTMEM_3e + 0x71);
  *pcVar1 = *pcVar1 + -1;
  return *(undefined1 *)CONCAT11('\x01' - (((0x8e < DAT_INTMEM_3e) << 7) >> 7),DAT_INTMEM_3e + 0x71)
  ;
}



/* FUNCTION common_1b40 | CPU 0x1b40 | body 0x01b40 | file 0x01b44
 */

undefined1 common_1b40(void)

{
  return *(undefined1 *)CONCAT11('\x01' - (((0x8e < DAT_INTMEM_3e) << 7) >> 7),DAT_INTMEM_3e + 0x71)
  ;
}



/* FUNCTION common_1b44 | CPU 0x1b44 | body 0x01b44 | file 0x01b48
 */

undefined1 common_1b44(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\x01' - (in_PSW >> 7),param_1);
}



/* FUNCTION common_1b4d | CPU 0x1b4d | body 0x01b4d | file 0x01b51
 */

undefined1 common_1b4d(undefined1 param_1,char param_2)

{
  char in_PSW;
  
  common_0dc7(CONCAT11(param_2 - (in_PSW >> 7),param_1));
  common_0dfc(0x12);
  common_0e20(7);
  return param_1;
}



/* FUNCTION common_1b59 | CPU 0x1b59 | body 0x01b59 | file 0x01b5d
 */

undefined1 common_1b59(undefined1 param_1)

{
  common_0dfc();
  common_0e20(7);
  return param_1;
}



/* FUNCTION common_1b5c | CPU 0x1b5c | body 0x01b5c | file 0x01b60
 */

undefined1 common_1b5c(undefined1 param_1)

{
  common_0e20(7);
  return param_1;
}



/* FUNCTION common_1b64 | CPU 0x1b64 | body 0x01b64 | file 0x01b68
 */

char common_1b64(void)

{
  return '\x01' - (((0xf7 < BANK1_R5) << 7) >> 7);
}



/* FUNCTION common_1b66 | CPU 0x1b66 | body 0x01b66 | file 0x01b6a
 */

char common_1b66(byte *param_1)

{
  return '\x01' - (((0xf7 < *param_1) << 7) >> 7);
}



/* FUNCTION common_1b67 | CPU 0x1b67 | body 0x01b67 | file 0x01b6b
 */

char common_1b67(byte param_1)

{
  return '\x01' - (((0xf7 < param_1) << 7) >> 7);
}



/* FUNCTION common_1b69 | CPU 0x1b69 | body 0x01b69 | file 0x01b6d
 */

char common_1b69(void)

{
  char in_PSW;
  
  return '\x01' - (in_PSW >> 7);
}



/* FUNCTION common_1b71 | CPU 0x1b71 | body 0x01b71 | file 0x01b75
 */

char common_1b71(void)

{
  return '\x01' - (((0xb1 < DAT_INTMEM_3e) << 7) >> 7);
}



/* FUNCTION common_1b74 | CPU 0x1b74 | body 0x01b74 | file 0x01b78
 */

char common_1b74(void)

{
  return '\x01' - (((0xb1 < DAT_INTMEM_3e) << 7) >> 7);
}



/* FUNCTION common_1b78 | CPU 0x1b78 | body 0x01b78 | file 0x01b7c
 */

char common_1b78(void)

{
  char in_PSW;
  
  return '\x01' - (in_PSW >> 7);
}



/* FUNCTION common_1b80 | CPU 0x1b80 | body 0x01b80 | file 0x01b84
 */

void common_1b80(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c415;
  DAT_EXTMEM_c415 = DAT_EXTMEM_05e0 | bVar1 & 0xc0;
  bVar1 = DAT_EXTMEM_c412;
  DAT_EXTMEM_c412 = bVar1 & 0xfd | 2;
  return;
}



/* FUNCTION common_1b8e | CPU 0x1b8e | body 0x01b8e | file 0x01b92
 */

void common_1b8e(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_c412;
  DAT_EXTMEM_c412 = bVar1 & 0xfd | 2;
  return;
}



/* FUNCTION common_1b92 | CPU 0x1b92 | body 0x01b92 | file 0x01b96
 */

void common_1b92(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  return;
}



/* FUNCTION common_1b99 | CPU 0x1b99 | body 0x01b99 | file 0x01b9d
 */

undefined1 common_1b99(void)

{
  common_0d4b();
  common_0dfc(0xe);
  common_0dbb(0x12);
  common_0d89(3);
  common_0dfc(0x12);
  return BANK2_R7;
}



/* FUNCTION common_1bb0 | CPU 0x1bb0 | body 0x01bb0 | file 0x01bb4
 */

undefined1 common_1bb0(void)

{
  return BANK2_R7;
}



/* FUNCTION common_1bb7 | CPU 0x1bb7 | body 0x01bb7 | file 0x01bbb
 */

void common_1bb7(void)

{
  common_0dbb(9);
  common_0dd3(0x6b);
  return;
}



/* FUNCTION common_1bc1 | CPU 0x1bc1 | body 0x01bc1 | file 0x01bc5
 */

undefined1 common_1bc1(void)

{
  return *(undefined1 *)CONCAT11(-(((0x60 < DAT_INTMEM_3e) << 7) >> 7),DAT_INTMEM_3e + 0x9f);
}



/* FUNCTION common_1bc2 | CPU 0x1bc2 | body 0x01bc2 | file 0x01bc6
 */

undefined1 common_1bc2(void)

{
  return *(undefined1 *)CONCAT11(-(((0x60 < DAT_INTMEM_3e) << 7) >> 7),DAT_INTMEM_3e + 0x9f);
}



/* FUNCTION common_1bc6 | CPU 0x1bc6 | body 0x01bc6 | file 0x01bca
 */

undefined1 common_1bc6(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11(-(in_PSW >> 7),param_1);
}



/* FUNCTION common_1bcf | CPU 0x1bcf | body 0x01bcf | file 0x01bd3
 */

undefined1 common_1bcf(void)

{
  undefined1 *puVar1;
  
  puVar1 = &DAT_EXTMEM_06b9;
  common_0e14(DAT_EXTMEM_05cf,0x14);
  return *puVar1;
}



/* FUNCTION common_1bd3 | CPU 0x1bd3 | body 0x01bd3 | file 0x01bd7
 */

undefined1 common_1bd3(void)

{
  undefined1 *puVar1;
  
  puVar1 = &DAT_EXTMEM_06b9;
  common_0e14(0x14);
  return *puVar1;
}



/* FUNCTION common_1bd6 | CPU 0x1bd6 | body 0x01bd6 | file 0x01bda
 */

undefined1 common_1bd6(undefined1 *param_1)

{
  common_0e14(0x14);
  return *param_1;
}



/* FUNCTION common_1bde | CPU 0x1bde | body 0x01bde | file 0x01be2
 */

undefined1 common_1bde(void)

{
  return DAT_EXTMEM_0219;
}



/* FUNCTION common_1be7 | CPU 0x1be7 | body 0x01be7 | file 0x01beb
 */

undefined1 common_1be7(void)

{
  return 0;
}



/* FUNCTION common_1bfa | CPU 0x1bfa | body 0x01bfa | file 0x01bfe
 */

char common_1bfa(byte param_1,char param_2)

{
  return param_2 - (((0xf0 < param_1) << 7) >> 7);
}



/* FUNCTION common_1bfc | CPU 0x1bfc | body 0x01bfc | file 0x01c00
 */

char common_1bfc(char param_1)

{
  char in_PSW;
  
  return param_1 - (in_PSW >> 7);
}



/* FUNCTION common_1c04 | CPU 0x1c04 | body 0x01c04 | file 0x01c08
 */

void common_1c04(void)

{
  common_0dbb(0x6b);
  common_0dfc(0x6f);
  return;
}



/* FUNCTION common_1c0e | CPU 0x1c0e | body 0x01c0e | file 0x01c12
 */

void common_1c0e(byte param_1,char param_2)

{
  common_0c0b(param_1 + 0x10,param_2 - (((0xef < param_1) << 7) >> 7));
  return;
}



/* FUNCTION common_1c10 | CPU 0x1c10 | body 0x01c10 | file 0x01c14
 */

void common_1c10(undefined1 param_1,char param_2)

{
  char in_PSW;
  
  common_0c0b(param_1,param_2 - (in_PSW >> 7));
  return;
}



/* FUNCTION common_1c17 | CPU 0x1c17 | body 0x01c17 | file 0x01c1b
 */

void common_1c17(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_9006;
  DAT_EXTMEM_9006 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION common_1c1a | CPU 0x1c1a | body 0x01c1a | file 0x01c1e
 */

void common_1c1a(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION common_1c21 | CPU 0x1c21 | body 0x01c21 | file 0x01c25
 */

char common_1c21(void)

{
  return '\x05' - (((0x3f < DAT_EXTMEM_05ce) << 7) >> 7);
}



/* FUNCTION common_1c25 | CPU 0x1c25 | body 0x01c25 | file 0x01c29
 */

char common_1c25(byte param_1)

{
  return '\x05' - (((0x3f < param_1) << 7) >> 7);
}



/* FUNCTION common_1c2f | CPU 0x1c2f | body 0x01c2f | file 0x01c33
 */

void common_1c2f(byte param_1)

{
  byte bVar1;
  
  bVar1 = (byte)((ushort)param_1 * 0x40);
  DAT_EXTMEM_06d3 =
       DAT_EXTMEM_021a +
       ((char)((ushort)param_1 * 0x40 >> 8) - ((CARRY1(DAT_EXTMEM_021b,bVar1) << 7) >> 7));
  DAT_EXTMEM_06d4 = DAT_EXTMEM_021b + bVar1;
  return;
}



/* FUNCTION common_1c48 | CPU 0x1c48 | body 0x01c48 | file 0x01c4c
 */

char common_1c48(void)

{
  return -(((0xf3 < DAT_INTMEM_3c) << 7) >> 7);
}



/* FUNCTION common_1c4c | CPU 0x1c4c | body 0x01c4c | file 0x01c50
 */

char common_1c4c(void)

{
  char in_PSW;
  
  return -(in_PSW >> 7);
}



/* FUNCTION common_1c54 | CPU 0x1c54 | body 0x01c54 | file 0x01c58
 */

char common_1c54(char param_1)

{
  *(undefined1 *)(param_1 + '\x01') = BANK0_R6;
  *(undefined1 *)(param_1 + '\x02') = BANK0_R7;
  return DAT_EXTMEM_0171 + -1;
}



/* FUNCTION common_1c5b | CPU 0x1c5b | body 0x01c5b | file 0x01c5f
 */

char common_1c5b(void)

{
  return DAT_EXTMEM_0171 + -1;
}



/* FUNCTION common_1c63 | CPU 0x1c63 | body 0x01c63 | file 0x01c67
 */

undefined1 common_1c63(undefined1 param_1)

{
  undefined *puVar1;
  
  puVar1 = &UNK_CODE_5dfb;
  common_0e14(DAT_INTMEM_3c,2,param_1);
  return puVar1[1];
}



/* FUNCTION common_1c69 | CPU 0x1c69 | body 0x01c69 | file 0x01c6d
 */

undefined1 common_1c69(void)

{
  undefined *puVar1;
  
  puVar1 = &UNK_CODE_5dfb;
  common_0e14();
  return puVar1[1];
}



/* FUNCTION common_1c73 | CPU 0x1c73 | body 0x01c73 | file 0x01c77
 */

void common_1c73(char *param_1)

{
  DAT_EXTMEM_01b4 = *param_1 + DAT_EXTMEM_0216 & 0x1f;
  return;
}



/* FUNCTION common_1c7c | CPU 0x1c7c | body 0x01c7c | file 0x01c80
 */

void common_1c7c(byte param_1)

{
  DAT_EXTMEM_01b4 = param_1 & 0x1f;
  return;
}



/* FUNCTION common_1c83 | CPU 0x1c83 | body 0x01c83 | file 0x01c87
 */

void common_1c83(undefined1 param_1)

{
  DAT_EXTMEM_0203 = param_1;
  DAT_EXTMEM_020d = param_1;
  DAT_EXTMEM_020e = param_1;
  return;
}



/* FUNCTION common_1c8e | CPU 0x1c8e | body 0x01c8e | file 0x01c92
 */

byte common_1c8e(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c415;
  return bVar1 & 0xc0;
}



/* FUNCTION common_1c8f | CPU 0x1c8f | body 0x01c8f | file 0x01c93
 */

byte common_1c8f(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c415;
  return bVar1 & 0xc0;
}



/* FUNCTION common_1c96 | CPU 0x1c96 | body 0x01c96 | file 0x01c9a
 */

void common_1c96(byte *param_1)

{
  DAT_EXTMEM_0864 = *(undefined1 *)CONCAT11('\b' - (((0x99 < *param_1) << 7) >> 7),*param_1 + 0x66);
  return;
}



/* FUNCTION common_1ca6 | CPU 0x1ca6 | body 0x01ca6 | file 0x01caa
 */

void common_1ca6(char param_1,char param_2)

{
  bool bVar1;
  byte bVar2;
  char in_PSW;
  
  bVar2 = param_2 - (in_PSW >> 7);
  bVar1 = BANK2_R7 < bVar2;
  BANK2_R7 = BANK2_R7 - bVar2;
  BANK2_R6 = BANK2_R6 - (param_1 - ((bVar1 << 7) >> 7));
  return;
}



/* FUNCTION common_1cb0 | CPU 0x1cb0 | body 0x01cb0 | file 0x01cb4
 */

byte common_1cb0(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c429;
  return bVar1 & 0xe0;
}



/* FUNCTION common_1cb7 | CPU 0x1cb7 | body 0x01cb7 | file 0x01cbb
 */

void common_1cb7(void)

{
  common_0dbb(0xe);
  common_0d89(3);
  return;
}



/* FUNCTION common_1cb9 | CPU 0x1cb9 | body 0x01cb9 | file 0x01cbd
 */

void common_1cb9(void)

{
  common_0dbb();
  common_0d89(3);
  return;
}



/* FUNCTION common_1cc1 | CPU 0x1cc1 | body 0x01cc1 | file 0x01cc5
 */

char common_1cc1(void)

{
  char in_PSW;
  
  return '\x01' - (in_PSW >> 7);
}



/* FUNCTION common_1cc9 | CPU 0x1cc9 | body 0x01cc9 | file 0x01ccd
 */

undefined1 common_1cc9(void)

{
  undefined1 *puVar1;
  
  puVar1 = &DAT_EXTMEM_0872;
  common_0e14(DAT_EXTMEM_0864,0x22);
  return *puVar1;
}



/* FUNCTION common_1cd8 | CPU 0x1cd8 | body 0x01cd8 | file 0x01cdc
 */

byte common_1cd8(void)

{
  common_511f();
  common_4f98();
  return BANK2_R7 | BANK2_R6;
}



/* FUNCTION common_1ce7 | CPU 0x1ce7 | body 0x01ce7 | file 0x01ceb
 */

void common_1ce7(void)

{
  DAT_EXTMEM_0b45 = DAT_EXTMEM_0b45 + 1 & 0x1f;
  return;
}



/* FUNCTION common_1cf0 | CPU 0x1cf0 | body 0x01cf0 | file 0x01cf4
 */

char common_1cf0(byte param_1)

{
  return '\x01' - (((0xd4 < param_1) << 7) >> 7);
}



/* FUNCTION common_1cf2 | CPU 0x1cf2 | body 0x01cf2 | file 0x01cf6
 */

char common_1cf2(void)

{
  char in_PSW;
  
  return '\x01' - (in_PSW >> 7);
}



/* FUNCTION common_1cfa | CPU 0x1cfa | body 0x01cfa | file 0x01cfe
 */

void common_1cfa(void)

{
  DAT_EXTMEM_06cf = 0x84;
  return;
}



/* FUNCTION common_1d01 | CPU 0x1d01 | body 0x01d01 | file 0x01d05
 */

void common_1d01(undefined1 *param_1)

{
  *param_1 = BANK2_R6;
  param_1[1] = BANK2_R7;
  return;
}



/* FUNCTION common_1d0d | CPU 0x1d0d | body 0x01d0d | file 0x01d11
 */

void common_1d0d(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c401;
  DAT_EXTMEM_c401 = bVar1 & 0xfd;
  return;
}



/* FUNCTION common_1d15 | CPU 0x1d15 | body 0x01d15 | file 0x01d19
 */

void common_1d15(void)

{
  DAT_EXTMEM_06a5 = DAT_EXTMEM_06a5 + ' ';
  return;
}



/* FUNCTION common_1d1d | CPU 0x1d1d | body 0x01d1d | file 0x01d21
 */

char common_1d1d(void)

{
  return '\x06' - (((0xdd < DAT_INTMEM_23) << 7) >> 7);
}



/* FUNCTION common_1d29 | CPU 0x1d29 | body 0x01d29 | file 0x01d2d
 */

void common_1d29(void)

{
  common_53da(0,0x20,5);
  return;
}



/* FUNCTION common_1d35 | CPU 0x1d35 | body 0x01d35 | file 0x01d39
 */

void common_1d35(void)

{
  DAT_EXTMEM_9093 = 8;
  DAT_EXTMEM_9094 = 2;
  return;
}



/* FUNCTION common_1d40 | CPU 0x1d40 | body 0x01d40 | file 0x01d44
 */

void common_1d40(void)

{
  DAT_EXTMEM_9093 = 2;
  DAT_EXTMEM_9094 = 0x10;
  return;
}



/* FUNCTION common_1d4b | CPU 0x1d4b | body 0x01d4b | file 0x01d4f
 */

undefined1 common_1d4b(undefined1 param_1,char *param_2)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11(*param_2 - (in_PSW >> 7),param_1);
}



/* FUNCTION common_1d56 | CPU 0x1d56 | body 0x01d56 | file 0x01d5a
 */

void common_1d56(void)

{
  DAT_EXTMEM_0b7f = 1;
  return;
}



/* FUNCTION common_1d5d | CPU 0x1d5d | body 0x01d5d | file 0x01d61
 */

byte common_1d5d(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c414;
  return bVar1 & 0xc0;
}



/* FUNCTION common_1d64 | CPU 0x1d64 | body 0x01d64 | file 0x01d68
 */

void common_1d64(byte *param_1)

{
  *param_1 = *param_1 & 0x7f | 0x80;
  return;
}



/* FUNCTION common_1d6b | CPU 0x1d6b | body 0x01d6b | file 0x01d6f
 */

void common_1d6b(undefined1 param_1,undefined1 param_2)

{
  BANK2_R7 = param_1;
  BANK2_R6 = param_2;
  return;
}



/* FUNCTION common_1d72 | CPU 0x1d72 | body 0x01d72 | file 0x01d76
 */

void common_1d72(char param_1)

{
  DAT_EXTMEM_014e = DAT_EXTMEM_014e + param_1 & 0x1f;
  return;
}



/* FUNCTION common_1d7c | CPU 0x1d7c | body 0x01d7c | file 0x01d80
 */

void common_1d7c(char param_1)

{
  byte bVar1;
  byte bVar2;
  char cVar3;
  undefined1 uVar4;
  undefined1 *puVar5;
  
  DAT_EXTMEM_0ada = '\0';
  puVar5 = &DAT_EXTMEM_0891;
  common_0e14(DAT_EXTMEM_0864,0x22);
  PROGRAM_REMAINING_HIGH = *puVar5;
  PROGRAM_REMAINING_LOW =
       *(undefined1 *)
        CONCAT11('\x06' - (((0x4cU < (byte)(DAT_EXTMEM_05cf * '\x14')) << 7) >> 7),
                 DAT_EXTMEM_05cf * '\x14' + 0xb3);
  if ((DAT_EXTMEM_06cf >> 3 & 1) == 0) {
    if ((DAT_EXTMEM_06cf >> 2 & 1) == 1) {
      DAT_EXTMEM_0adb = DAT_EXTMEM_06d0;
      param_1 = BANK0_R6;
      common_0e29(0x5c8,DAT_EXTMEM_06d4,1,DAT_EXTMEM_06d3);
      bVar2 = 0;
      cVar3 = BANK0_R7 + '\x01';
      bVar1 = 0x10;
      while (cVar3 = cVar3 + -1, cVar3 != '\0') {
        bVar2 = bVar2 << 1 | bVar1 >> 7;
        bVar1 = bVar1 << 1;
      }
      cVar3 = BANK0_R1 + '\x01';
      while (cVar3 = cVar3 + -1, cVar3 != '\0') {
        bVar1 = bVar1 >> 1 | bVar2 << 7;
        bVar2 = bVar2 >> 1 | bVar2 & 0x80;
      }
      if ((DAT_EXTMEM_06d5 < bVar2 - (((DAT_EXTMEM_06d6 < bVar1 + 1) << 7) >> 7)) << 7 < '\0') {
        bVar2 = 0;
        cVar3 = BANK0_R7 + '\x01';
        bVar1 = 8;
        while (cVar3 = cVar3 + -1, cVar3 != '\0') {
          bVar2 = bVar2 << 1 | bVar1 >> 7;
          bVar1 = bVar1 << 1;
        }
        cVar3 = BANK0_R1 + '\x01';
        while (cVar3 = cVar3 + -1, cVar3 != '\0') {
          bVar1 = bVar1 >> 1 | bVar2 << 7;
          bVar2 = bVar2 >> 1 | bVar2 & 0x80;
        }
        if (bVar2 - (((DAT_EXTMEM_06d6 < bVar1 + 1) << 7) >> 7) <= DAT_EXTMEM_06d5) {
          DAT_EXTMEM_0ada = '\x01';
        }
      }
      else {
        DAT_EXTMEM_0ada = '\x02';
      }
    }
  }
  else {
    DAT_EXTMEM_0adb = DAT_EXTMEM_06d0;
  }
  if ((DAT_EXTMEM_06cf & 0xf) != 0) {
    cVar3 = DAT_EXTMEM_0adb << 6;
    bVar2 = DAT_EXTMEM_0adb;
    bVar1 = common_15aa(cVar3);
    common_0c29(cVar3,bVar1 + 0x19,param_1 - (((0xe6 < bVar1) << 7) >> 7));
    common_182c(bVar2);
    common_15aa();
    common_15b4();
    common_176f(&UNK_CODE_0adc);
    if (DAT_EXTMEM_0ada == '\x02') {
      bVar2 = (byte)((ushort)DAT_EXTMEM_0adb * 4);
      DAT_EXTMEM_b275 = (char)((ushort)DAT_EXTMEM_0adb * 4 >> 8) - (((0xfe < bVar2) << 7) >> 7);
      DAT_EXTMEM_b276 = bVar2 + 1;
      DAT_EXTMEM_0adf = DAT_EXTMEM_b27b;
      DAT_EXTMEM_0ade = DAT_EXTMEM_b27a;
      DAT_EXTMEM_0add = DAT_EXTMEM_b279;
      DAT_EXTMEM_0adc = DAT_EXTMEM_b278;
    }
    else if (DAT_EXTMEM_0ada == '\x01') {
      bVar1 = 0x10;
      cVar3 = BANK0_R5 + '\x01';
      while (cVar3 = cVar3 + -1, cVar3 != '\0') {
        bVar1 = bVar1 << 1;
      }
      DAT_EXTMEM_0ade = bVar1 | DAT_EXTMEM_0adb << 6;
      common_182c(DAT_EXTMEM_0adb,PROGRAM_REMAINING_HIGH);
      DAT_EXTMEM_0add = bVar2;
    }
    cVar3 = common_15aa(DAT_EXTMEM_0adf);
    common_15b4(cVar3 + ' ');
    cVar3 = common_15aa(DAT_EXTMEM_0ade);
    common_15b4(cVar3 + '!');
    cVar3 = common_15aa(DAT_EXTMEM_0add);
    common_15b4(cVar3 + '\"');
    cVar3 = common_15aa(DAT_EXTMEM_0adc);
    common_15b4(cVar3 + '#');
  }
  if ((char)DAT_EXTMEM_06cf < '\0') {
    common_1742("n-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2");
    common_0c29();
    cVar3 = common_15aa(DAT_EXTMEM_06d0);
    common_15b4(cVar3 + '\x02');
    cVar3 = common_15aa(DAT_EXTMEM_06d2);
    common_15b4(cVar3 + '\x03');
    uVar4 = common_161f();
    cVar3 = common_15aa(uVar4);
    common_15b4(cVar3 + '\x04');
    common_15aa(DAT_EXTMEM_06da);
    common_15b2();
    cVar3 = common_15aa(DAT_EXTMEM_06d9);
    common_15b4(cVar3 + ')');
    cVar3 = common_15aa(DAT_EXTMEM_06d8);
    common_15b4(cVar3 + '*');
    cVar3 = common_15aa(DAT_EXTMEM_06d7);
    common_15b4(cVar3 + '+');
    cVar3 = common_15aa(DAT_EXTMEM_06de);
    common_15b4(cVar3 + ',');
    cVar3 = common_15aa(DAT_EXTMEM_06dd);
    common_15b4(cVar3 + '-');
    cVar3 = common_15aa(DAT_EXTMEM_06dc);
    common_15b4(cVar3 + '.');
    cVar3 = common_15aa(DAT_EXTMEM_06db);
    common_15b4(cVar3 + '/');
    common_0ca7("/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2",0xff);
    cVar3 = common_15aa(DAT_EXTMEM_06d6);
    common_15b4(cVar3 + '0');
    cVar3 = common_15aa(DAT_EXTMEM_06d5);
    common_15b4(cVar3 + '1');
  }
  return;
}



/* FUNCTION common_1fe7 | CPU 0x1fe7 | body 0x01fe7 | file 0x01feb
 */

void common_1fe7(void)

{
  byte bVar1;
  char cVar2;
  byte bVar3;
  undefined1 *puVar4;
  
  DAT_EXTMEM_0a89 = '\0';
  common_5256();
  call_bank0_cdd7();
  common_gpio_initialize_5196();
  call_bank0_e8a2();
  common_4b7e();
  puVar4 = &DAT_EXTMEM_e795;
  bVar3 = DAT_EXTMEM_e795;
  if ((bVar3 >> 1 & 1) != 0) {
    common_5260();
    *puVar4 = 5;
    call_bank0_e4fb();
  }
  call_bank0_b457();
  if ((DAT_EXTMEM_0a29 & 0x83) != 0) {
    if ((DAT_EXTMEM_0a29 & 0x81) != 0) {
      call_bank1_e572();
    }
    call_bank1_b0fa();
    call_bank0_d268();
    call_bank0_bb5b();
  }
  PX0 = 0;
  PX1 = 0;
  EX0 = 1;
  EX1 = 1;
  EA = 1;
  do {
    do {
      EA = 0;
      if (DAT_EXTMEM_0b27 != '\0') {
        if (DAT_EXTMEM_0a89 == '\0') {
          if ((DAT_EXTMEM_0b2d == '\0') && (DAT_EXTMEM_0a2a == '\x04')) {
            DAT_EXTMEM_0a89 = '\x01';
            DAT_EXTMEM_0b8a = 0;
            uEXTMEM0002 = 0xff;
            call_bank0_e725();
          }
          else {
            DAT_EXTMEM_0a89 = '\x02';
          }
        }
        if ((DAT_EXTMEM_0a89 == '\x01') && (bVar3 = DAT_EXTMEM_cc5d, (bVar3 & 1) != 1)) {
          bVar3 = DAT_EXTMEM_cc5d;
          if ((bVar3 >> 1 & 1) == 1) {
            cVar2 = common_2223();
            if (cVar2 != '\0') {
              DAT_EXTMEM_0a89 = '\x02';
              DAT_EXTMEM_09a4 = 1;
              call_bank0_c76f();
            }
          }
          else {
            DAT_EXTMEM_cc5d = 4;
            DAT_EXTMEM_cc5d = 1;
          }
        }
        if ((DAT_EXTMEM_0a89 == '\x02') && (bVar3 = DAT_EXTMEM_92c2, (bVar3 & 0x40) != 0)) {
          puVar4 = &DAT_EXTMEM_91c0;
          bVar3 = DAT_EXTMEM_91c0;
          if ((bVar3 & 2) != 0) {
            common_5260(bVar3 & 2);
            *puVar4 = 5;
            call_bank0_cb53();
          }
        }
      }
      EA = 1;
      call_bank0_c639();
      if (((DAT_EXTMEM_0a29 & 0x83) != 0) && (DAT_EXTMEM_070d != '\0')) {
        EA = 0;
        call_bank1_cb20();
        if (DAT_EXTMEM_07db != '\0') {
          call_bank1_ee89();
        }
        EA = 1;
      }
      if (DAT_EXTMEM_0ae3 != '\0') {
        EA = 0;
        call_bank0_e14d();
        EA = 1;
      }
      bVar3 = DAT_EXTMEM_92f7;
      if (bVar3 >> 4 == 10) {
        EA = 0;
        do {
          cVar2 = common_526e();
        } while (cVar2 == '\n');
        EA = 1;
      }
      else {
        cVar2 = common_526e();
        if (cVar2 == '\v') {
          EA = 0;
          bVar3 = DAT_EXTMEM_92c2;
          DAT_EXTMEM_92c2 = bVar3 & 0xbf | 0x40;
          DAT_EXTMEM_92e1 = 0x10;
          do {
            cVar2 = common_526e();
          } while (cVar2 == '\v');
          EA = 1;
        }
      }
      EA = 0;
      common_48d3();
      EA = 1;
      if ((DAT_EXTMEM_0b92 != '\0') && (bVar3 = DAT_EXTMEM_cc17, (bVar3 >> 1 & 1) != 0)) {
        EA = 0;
        DAT_EXTMEM_cc17 = 2;
        cVar2 = common_5242();
        if ((cVar2 == '\0') &&
           ((DAT_EXTMEM_09a9 != 0 && (bVar3 = DAT_EXTMEM_b480, (bVar3 & 1) != 0)))) {
          if (((DAT_EXTMEM_09a9 >> 1 & 1) != 0) && ((DAT_EXTMEM_0b36 >> 3 & 1) != 0)) {
            DAT_EXTMEM_05d8 = 1;
            call_bank0_ca92(1);
          }
          bVar3 = DAT_EXTMEM_b480;
          DAT_EXTMEM_b480 = bVar3 & 0xfe;
          DAT_EXTMEM_0b3d = '\0';
        }
        cVar2 = common_5242();
        if ((cVar2 == '\0') && (DAT_EXTMEM_0b2a == '\0')) {
          common_5259(0x92c4);
        }
        EA = 1;
      }
      if (DAT_EXTMEM_0b2e != '\x0f') {
        EA = 0;
        call_bank0_e29b();
        EA = 1;
      }
      bVar3 = DAT_INTMEM_6a ^ 0xb;
    } while (bVar3 != 0);
    EA = 0;
    if (DAT_EXTMEM_0b3d == '\0') {
      bVar1 = DAT_EXTMEM_cc1d;
      DAT_EXTMEM_0a8a = bVar3;
      if ((bVar1 & 1) == 1) {
        bVar3 = DAT_EXTMEM_cc5d;
        if ((bVar3 & 1) != 1) {
          bVar3 = DAT_EXTMEM_cc5d;
          if ((bVar3 >> 1 & 1) == 1) {
            cVar2 = common_2223();
            if (cVar2 != '\0') goto LAB_CODE_21fa;
          }
          else {
            DAT_EXTMEM_cc5d = 4;
            DAT_EXTMEM_cc5d = 1;
          }
        }
      }
      else {
        bVar3 = DAT_EXTMEM_cc1d;
        if ((bVar3 >> 1 & 1) == 1) {
          if (DAT_EXTMEM_05b5 == '\0') {
            DAT_EXTMEM_05b6 = 1;
          }
          call_bank0_8fff();
          goto LAB_CODE_21fa;
        }
        call_bank0_e5a7();
        DAT_EXTMEM_cc1d = 1;
        DAT_EXTMEM_0b8a = 0;
      }
    }
    else {
LAB_CODE_21fa:
      DAT_EXTMEM_0a8a = 1;
    }
    if (DAT_EXTMEM_0a8a != 0) {
      DAT_INTMEM_6a = 0;
      bVar3 = DAT_EXTMEM_9000;
      if ((bVar3 & 1) == 0) {
        common_34f2();
      }
      else {
        common_1846(0);
      }
      call_bank0_e5a7();
    }
    EA = 1;
  } while( true );
}



