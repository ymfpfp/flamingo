/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION reset_vector | CPU 0x0000 | body 0x00000 | file 0x00004
 */

void reset_vector(void)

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



/* FUNCTION common_0003 | CPU 0x0003 | body 0x00003 | file 0x00007
 */

undefined1 common_0003(undefined1 param_1)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 *puVar11;
  
  uVar10 = BANK0_R7;
  uVar9 = BANK0_R6;
  uVar8 = BANK0_R5;
  uVar7 = BANK0_R4;
  uVar6 = BANK0_R3;
  uVar5 = BANK0_R2;
  uVar4 = BANK0_R1;
  uVar3 = BANK0_R0;
  bVar1 = DAT_EXTMEM_c802;
  if ((bVar1 & 1) != 1) goto LAB_CODE_1123;
  bVar1 = DAT_EXTMEM_9101;
  if ((bVar1 >> 5 & 1) == 1) {
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) == 1) {
      DAT_INTMEM_37 = 0;
      do {
        bVar1 = DAT_EXTMEM_9118;
        DAT_EXTMEM_0aab = (&DAT_CODE_5bb8)[bVar1];
        if ((7 < DAT_EXTMEM_0aab) ||
           (DAT_EXTMEM_0aac =
                 (&DAT_CODE_5bb8)
                 [*(byte *)CONCAT11(-0x70 - (((0x69 < DAT_EXTMEM_0aab) << 7) >> 7),
                                    DAT_EXTMEM_0aab + 0x96)], 7 < DAT_EXTMEM_0aac)) break;
        DAT_EXTMEM_0b3a = DAT_EXTMEM_0aac + (&DAT_CODE_5cc0)[DAT_EXTMEM_0aab];
        common_5590();
        *(undefined1 *)
         CONCAT11(-0x70 - (((0x69 < DAT_EXTMEM_0aab) << 7) >> 7),DAT_EXTMEM_0aab + 0x96) =
             (&DAT_CODE_5cb8)[DAT_EXTMEM_0aac];
        DAT_INTMEM_37 = DAT_INTMEM_37 + 1;
      } while ((DAT_INTMEM_37 < 0x20) << 7 < '\0');
      bVar1 = DAT_EXTMEM_909e;
      if ((bVar1 & 1) == 1) {
        DAT_EXTMEM_0b3a = '@';
        common_5590();
        DAT_EXTMEM_909e = 1;
        DAT_EXTMEM_90e3 = 2;
      }
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_9096;
    if ((bVar1 & 1) != 1) goto LAB_CODE_1123;
    common_5422();
    puVar11 = &DAT_EXTMEM_9096;
    goto LAB_CODE_1078;
  }
  bVar1 = DAT_EXTMEM_9101;
  if ((bVar1 >> 3 & 1) != 0) {
    bVar1 = DAT_EXTMEM_9301;
    if ((bVar1 >> 6 & 1) == 0) {
      cVar2 = DAT_EXTMEM_9301;
      if (cVar2 < '\0') {
        DAT_EXTMEM_9301 = 0x80;
        bVar1 = DAT_EXTMEM_92e0;
        DAT_EXTMEM_92e0 = bVar1 & 0xfd | 2;
        call_bank0_e89a();
      }
      else {
        cVar2 = DAT_EXTMEM_9302;
        if (cVar2 < '\0') {
          DAT_EXTMEM_9302 = 0x80;
        }
      }
    }
    else {
      call_bank0_e5ed();
      DAT_EXTMEM_9301 = 0x40;
    }
    goto LAB_CODE_1123;
  }
  bVar1 = DAT_EXTMEM_9101;
  if ((bVar1 & 1) == 0) {
    bVar1 = DAT_EXTMEM_9101;
    if ((bVar1 >> 1 & 1) != 0) {
      call_bank0_ce86();
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_9101;
    if ((bVar1 >> 2 & 1) == 0) {
      bVar1 = DAT_EXTMEM_9101;
      if ((bVar1 >> 6 & 1) != 0) {
        bVar1 = DAT_EXTMEM_90e2;
        if ((bVar1 & 1) != 1) goto LAB_CODE_1123;
        bVar1 = DAT_EXTMEM_9000;
        if ((bVar1 & 1) == 0) {
          DAT_EXTMEM_90e2 = 1;
          common_34f2();
          goto LAB_CODE_1123;
        }
        cVar2 = DAT_EXTMEM_c47b;
        if (cVar2 != '\0') {
          bVar1 = DAT_EXTMEM_c471;
          if ((bVar1 & 1) == 1) {
            common_11d9();
          }
          goto LAB_CODE_1123;
        }
        common_1846(2);
        puVar11 = &DAT_EXTMEM_90e2;
LAB_CODE_1078:
        *puVar11 = 1;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9101;
      if ((bVar1 >> 4 & 1) != 1) goto LAB_CODE_1123;
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 3 & 1) != 0) {
        call_bank0_e872();
        puVar11 = &DAT_EXTMEM_9302;
        goto LAB_CODE_10b1;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 4 & 1) != 0) {
        call_bank0_e878();
        DAT_EXTMEM_9302 = 0x10;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 5 & 1) != 0) {
        call_bank0_e81a();
        DAT_EXTMEM_9302 = 0x20;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 & 1) != 0) {
        DAT_EXTMEM_9302 = 1;
        call_bank0_e8a0();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 1 & 1) != 0) {
        DAT_EXTMEM_9302 = 2;
        call_bank0_e8a1();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9302;
      if ((bVar1 >> 2 & 1) != 0) {
        DAT_EXTMEM_9302 = 4;
        call_bank0_e883();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9300;
      if ((bVar1 >> 2 & 1) == 0) {
        bVar1 = DAT_EXTMEM_9300;
        if ((bVar1 >> 3 & 1) != 0) {
          call_bank0_d88a();
        }
        goto LAB_CODE_1123;
      }
      call_bank0_dcb7();
      puVar11 = &DAT_EXTMEM_9300;
    }
    else {
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 >> 1 & 1) != 0) {
        DAT_EXTMEM_9093 = 2;
        common_337e();
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 >> 3 & 1) != 0) {
        common_4e6f();
        puVar11 = &DAT_EXTMEM_9093;
LAB_CODE_10b1:
        *puVar11 = 8;
        goto LAB_CODE_1123;
      }
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 & 1) != 0) {
        common_55a3();
        puVar11 = &DAT_EXTMEM_9093;
        goto LAB_CODE_1078;
      }
      bVar1 = DAT_EXTMEM_9093;
      if ((bVar1 >> 2 & 1) != 1) goto LAB_CODE_1123;
      common_55a3();
      puVar11 = &DAT_EXTMEM_9093;
    }
  }
  else {
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 >> 3 & 1) != 0) {
      DAT_EXTMEM_91d1 = 8;
      call_bank0_9a9c();
    }
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 & 1) != 0) {
      DAT_EXTMEM_91d1 = 1;
      call_bank0_c4fd();
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 >> 1 & 1) != 0) {
      DAT_EXTMEM_91d1 = 2;
      call_bank0_e87e();
      goto LAB_CODE_1123;
    }
    bVar1 = DAT_EXTMEM_91d1;
    if ((bVar1 >> 2 & 1) != 1) goto LAB_CODE_1123;
    call_bank0_e810();
    puVar11 = &DAT_EXTMEM_91d1;
  }
  *puVar11 = 4;
LAB_CODE_1123:
  bVar1 = DAT_EXTMEM_c806;
  if ((bVar1 >> 5 & 1) != 0) {
    bVar1 = DAT_EXTMEM_cef3;
    if ((bVar1 >> 3 & 1) == 0) {
      cVar2 = DAT_EXTMEM_cef2;
      if (cVar2 < '\0') {
        DAT_EXTMEM_cef2 = 0x80;
        common_3ba2(0);
      }
    }
    else {
      DAT_EXTMEM_05ce = 0;
      DAT_EXTMEM_cef3 = 8;
      common_288b();
    }
  }
  bVar1 = DAT_EXTMEM_c802;
  if ((bVar1 >> 2 & 1) != 0) {
    DAT_INTMEM_37 = 0;
    do {
      bVar1 = DAT_EXTMEM_c471;
      if ((bVar1 & 1) == 0) break;
      if ((DAT_EXTMEM_0055 == '\0') && (bVar1 = DAT_EXTMEM_c520, (bVar1 >> 1 & 1) != 0)) {
        common_494e();
      }
      common_11d9();
      DAT_INTMEM_37 = DAT_INTMEM_37 + 1;
    } while ((DAT_INTMEM_37 < 0x20) << 7 < '\0');
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) == 0) {
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 >> 1 & 1) != 0) {
        common_484b();
      }
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 & 1) != 0) {
        common_4aa8();
      }
    }
    else {
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 & 1) != 0) {
        common_3f48();
      }
      bVar1 = DAT_EXTMEM_c520;
      if ((bVar1 >> 1 & 1) != 0) {
        common_494e();
      }
    }
    bVar1 = DAT_EXTMEM_c42c;
    if ((bVar1 & 1) != 0) {
      common_484b();
      DAT_EXTMEM_c42c = 1;
    }
  }
  BANK0_R7 = uVar10;
  BANK0_R6 = uVar9;
  BANK0_R5 = uVar8;
  BANK0_R4 = uVar7;
  BANK0_R3 = uVar6;
  BANK0_R2 = uVar5;
  BANK0_R1 = uVar4;
  BANK0_R0 = uVar3;
  return param_1;
}



/* FUNCTION common_0006 | CPU 0x0006 | body 0x00006 | file 0x0000a
 */

void common_0006(void)

{
  common_5279();
  if (DAT_EXTMEM_000a != '\0') {
    DAT_EXTMEM_000a = DAT_EXTMEM_000a + -1;
  }
  return;
}



/* FUNCTION common_0013 | CPU 0x0013 | body 0x00013 | file 0x00017
 */

undefined1 common_0013(undefined1 param_1)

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



/* FUNCTION common_0016 | CPU 0x0016 | body 0x00016 | file 0x0001a
 */

void common_0016(char param_1,char param_2,char param_3,char param_4)

{
  char cVar1;
  byte *pbVar2;
  
  bEXTMEM0001 = 0;
  common_0dbb(0x6b);
  if (((param_1 == '\0' && param_2 == '\0') && param_3 == '\0') && param_4 == '\0') {
    common_0dbb(9);
    if (((param_1 != '\0' || param_2 != '\0') || param_3 != '\0') || param_4 != '\0') {
      bEXTMEM0001 = 1;
    }
    goto LAB_CODE_0104;
  }
  if (DAT_EXTMEM_0b38 != -0x80) {
    if (DAT_INTMEM_6a != '\x01') {
      if (DAT_INTMEM_6a == '\x02') {
LAB_CODE_00ca:
        if ((((DAT_INTMEM_6b == BANK1_R1) && (DAT_INTMEM_6c == BANK1_R2)) &&
            (DAT_INTMEM_6d == BANK1_R3)) && (DAT_INTMEM_6e == BANK1_R4)) goto LAB_CODE_0104;
        common_1bb7();
        cVar1 = -0x80;
        common_0d65();
        if (-1 < cVar1) {
          bEXTMEM0001 = 7;
          goto LAB_CODE_0104;
        }
        common_1bb7();
        cVar1 = '\0';
        common_0d65();
        if (-1 < cVar1) goto LAB_CODE_0104;
      }
      else if (DAT_INTMEM_6a != '\x03') {
        if (DAT_INTMEM_6a == '\x04') goto LAB_CODE_00ca;
        if (DAT_INTMEM_6a != '\b') {
          if (DAT_INTMEM_6a == '\x05') {
            bEXTMEM0001 = 5;
          }
          goto LAB_CODE_0104;
        }
      }
    }
    bEXTMEM0001 = 6;
    goto LAB_CODE_0104;
  }
  if (DAT_INTMEM_6a == '\x01') {
LAB_CODE_0068:
    if (((DAT_INTMEM_6b == BANK1_R1) && (DAT_INTMEM_6c == BANK1_R2)) &&
       ((DAT_INTMEM_6d == BANK1_R3 && (DAT_INTMEM_6e == BANK1_R4)))) goto LAB_CODE_0104;
    common_1bb7();
    cVar1 = -0x80;
    common_0d65();
    if (-1 < cVar1) {
      bEXTMEM0001 = 3;
      goto LAB_CODE_0104;
    }
    common_1bb7();
    cVar1 = '\0';
    common_0d65();
    if (-1 < cVar1) goto LAB_CODE_0104;
  }
  else if (DAT_INTMEM_6a != '\x02') {
    if (DAT_INTMEM_6a != '\x03') {
      if (DAT_INTMEM_6a == '\x04') goto LAB_CODE_00a1;
      if (DAT_INTMEM_6a != '\b') {
        if (DAT_INTMEM_6a == '\x05') {
          bEXTMEM0001 = 2;
        }
        goto LAB_CODE_0104;
      }
    }
    goto LAB_CODE_0068;
  }
LAB_CODE_00a1:
  bEXTMEM0001 = 4;
LAB_CODE_0104:
  for (pbVar2 = BYTE_ARRAY_CODE_010b; (*pbVar2 != 0 || (pbVar2[1] != 0)); pbVar2 = pbVar2 + 3) {
    if (pbVar2[2] == bEXTMEM0001) goto LAB_CODE_0e42;
  }
  pbVar2 = pbVar2 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  (**(code **)pbVar2)();
  return;
}



/* FUNCTION common_01ea | CPU 0x01ea | body 0x001ea | file 0x001ee
 */

void common_01ea(void)

{
  common_551c();
  DAT_EXTMEM_90a1 = 1;
  return;
}



/* FUNCTION common_0206 | CPU 0x0206 | body 0x00206 | file 0x0020a
 */

void common_0206(byte param_1,byte param_2)

{
  undefined1 uVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  byte *pbVar5;
  
  if ((param_1 & 6) == 0) {
    DAT_EXTMEM_c8d4 = param_2 | 0x80;
    bVar3 = DAT_EXTMEM_c4ed;
    DAT_EXTMEM_c4ed = bVar3 & 0xc0 | param_2;
    uVar1 = DAT_EXTMEM_c4ee;
    uVar2 = DAT_EXTMEM_c4ef;
    DAT_EXTMEM_d802 = uVar1;
    DAT_EXTMEM_d803 = uVar2;
  }
  else {
    DAT_EXTMEM_c8d4 = 0xa0;
    DAT_EXTMEM_905b = DAT_EXTMEM_0056;
    DAT_EXTMEM_905c = DAT_EXTMEM_0057;
    DAT_EXTMEM_d802 = DAT_EXTMEM_0056;
    DAT_EXTMEM_d803 = DAT_EXTMEM_0057;
  }
  DAT_EXTMEM_d804 = 0;
  DAT_EXTMEM_d805 = 0;
  DAT_EXTMEM_d806 = 0;
  DAT_EXTMEM_d807 = 0;
  DAT_EXTMEM_d80f = 0;
  if ((param_1 >> 4 & 1) == 0) {
    DAT_EXTMEM_d800 = 3;
    if (DAT_EXTMEM_0b58 == '\0') {
      bVar3 = 0x10;
      if ((param_1 >> 2 & 1) != 0) {
        DAT_EXTMEM_c8d4 = 0xa0;
        DAT_EXTMEM_d806 = 0x28;
      }
    }
    else {
      bVar3 = 0x22;
      bVar4 = 0;
      do {
        *(undefined1 *)CONCAT11(-0x28 - (((0xef < bVar4) << 7) >> 7),bVar4 + 0x10) =
             *(undefined1 *)CONCAT11('\x02' - (((0xfe < bVar4) << 7) >> 7),bVar4 + 1);
        bVar4 = bVar4 + 1;
      } while (bVar4 != 0x12);
      DAT_EXTMEM_d806 = 2;
      DAT_EXTMEM_d80f = 0x12;
      DAT_EXTMEM_0b58 = '\0';
    }
  }
  else {
    DAT_EXTMEM_d800 = 4;
    DAT_EXTMEM_d807 = DAT_EXTMEM_0054;
    bVar3 = 8;
  }
  pbVar5 = &DAT_EXTMEM_c509;
  if ((param_1 & 6) == 0) {
    common_320c();
    common_329e(param_2 + 0x1a);
    *pbVar5 = bVar3;
    common_329e(param_2 + 0xa1);
    common_3322();
  }
  else {
    common_320c();
    DAT_EXTMEM_905a = bVar3;
    pbVar5 = &DAT_EXTMEM_90e1;
    common_3322();
    param_2 = 0x40;
  }
  *pbVar5 = param_2;
  common_0006();
  DAT_EXTMEM_c8d4 = 0;
  return;
}



