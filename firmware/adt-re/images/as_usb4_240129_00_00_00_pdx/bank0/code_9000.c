/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_927b | CPU 0x927b | body 0x0927b | file 0x0927f
 */

undefined1 bank0_927b(undefined1 param_1)

{
  bank0_e5d7();
  DAT_INTMEM_24 = param_1;
  return param_1;
}



/* FUNCTION bank0_9283 | CPU 0x9283 | body 0x09283 | file 0x09287
 */

void bank0_9283(void)

{
  DAT_EXTMEM_09a4 = 1;
  bank0_c76f();
  return;
}



/* FUNCTION bank0_928d | CPU 0x928d | body 0x0928d | file 0x09291
 */

void bank0_928d(void)

{
  char cVar1;
  char cVar2;
  byte bVar3;
  byte bVar4;
  undefined1 *puVar5;
  
  DAT_EXTMEM_0213 = 0;
  DAT_EXTMEM_0b2f = 1;
  DAT_EXTMEM_0b28 = '\x01';
  DAT_EXTMEM_0b29 = '\x01';
  DAT_EXTMEM_0b35 = 1;
  DAT_EXTMEM_0b2a = 1;
  DAT_EXTMEM_0b2b = '\x01';
  DAT_EXTMEM_0b2c = 1;
  DAT_EXTMEM_0b2d = 1;
  DAT_EXTMEM_0b2e = 0xf;
  DAT_EXTMEM_0b33 = 3;
  DAT_EXTMEM_0b34 = 3;
  DAT_EXTMEM_0b30 = 3;
  DAT_EXTMEM_0b31 = 3;
  DAT_EXTMEM_0b32 = 3;
  DAT_EXTMEM_0ab3 = 0;
  do {
    if (5 < DAT_EXTMEM_0ab3) goto LAB_CODE_948d;
    bVar3 = DAT_EXTMEM_0ab3;
    bank0_e888(DAT_EXTMEM_0ab3 - 6);
    if ((bVar3 != 0) && (DAT_EXTMEM_707e == 'Z')) {
      cVar1 = '\x04';
      cVar2 = '\0';
      do {
        cVar2 = *(char *)CONCAT11(0x70,cVar1) + cVar2;
        cVar1 = cVar1 + '\x01';
      } while (cVar1 != '\x7f');
      puVar5 = &DAT_EXTMEM_707f;
      if (DAT_EXTMEM_707f == cVar2) {
        cVar2 = '\0';
        do {
          cVar1 = bank0_bf31(4);
          if (cVar1 == -1) {
            *puVar5 = 0;
          }
          puVar5 = (undefined1 *)CONCAT11(10,cVar2 + ']');
          cVar1 = bank0_bf71(DAT_EXTMEM_0ab4);
        } while (cVar1 != '\x14');
        cVar2 = '\0';
        do {
          cVar1 = bank0_bf31(0x18);
          if (cVar1 == -1) {
            *puVar5 = 0;
          }
          puVar5 = (undefined1 *)CONCAT11(10,cVar2 + 'r');
          cVar1 = bank0_bf71(DAT_EXTMEM_0ab4);
        } while (cVar1 != '$');
        puVar5 = &UNK_CODE_703c;
        if (DAT_EXTMEM_703c != -1) {
          cVar2 = '\0';
          do {
            cVar1 = bank0_bf31(0x3c);
            if (cVar1 == -1) {
              *puVar5 = 0x20;
            }
            puVar5 = (undefined1 *)CONCAT11(10,cVar2 + -0x43);
            cVar1 = bank0_bf71(DAT_EXTMEM_0ab4);
          } while (cVar1 != '\b');
        }
        cVar2 = '\0';
        do {
          cVar1 = bank0_bf31(0x44);
          if (cVar1 == -1) {
            *puVar5 = 0;
          }
          puVar5 = (undefined1 *)CONCAT11(10,cVar2 + -0x69);
          cVar1 = bank0_bf71(DAT_EXTMEM_0ab4);
        } while (cVar1 != ' ');
        puVar5 = &DAT_EXTMEM_7064;
        if (DAT_EXTMEM_7064 != -1) {
          cVar2 = '\0';
          do {
            cVar1 = bank0_bf31(100);
            if (cVar1 == -1) {
              *puVar5 = 0x20;
            }
            puVar5 = (undefined1 *)CONCAT11(10,cVar2 + -0x3b);
            cVar1 = bank0_bf71(DAT_EXTMEM_0ab4);
          } while (cVar1 != '\x10');
        }
        if ((DAT_EXTMEM_7074 != -1) || (DAT_EXTMEM_7075 != -1)) {
          DAT_EXTMEM_0453 = DAT_EXTMEM_7074;
          DAT_EXTMEM_0454 = DAT_EXTMEM_7075;
        }
        if ((DAT_EXTMEM_7076 != -1) || (DAT_EXTMEM_7077 != -1)) {
          DAT_EXTMEM_0455 = DAT_EXTMEM_7076;
          DAT_EXTMEM_0456 = DAT_EXTMEM_7077;
        }
        if ((DAT_EXTMEM_7078 != -1) || (DAT_EXTMEM_7079 != -1)) {
          DAT_EXTMEM_0457 = DAT_EXTMEM_7078;
          DAT_EXTMEM_0458 = DAT_EXTMEM_7079;
        }
        bank0_bf82(DAT_EXTMEM_707d,0xb2f);
        bVar4 = 0;
        bank0_bf57(0xb28);
        bVar3 = bank0_bf40(0xb29);
        bVar3 = bank0_bf40(bVar3 >> 1 | bVar4 & 0x80,&UNK_CODE_0b35);
        bVar3 = bank0_bf82(bVar3 >> 4 | bVar3 << 4,0xb2a);
        bVar3 = bank0_bf57(bVar3 >> 4 | bVar3 << 4,0xb2b);
        DAT_EXTMEM_0b2c = bVar3 >> 6 & 1;
        DAT_EXTMEM_0b2d = DAT_EXTMEM_707d >> 7;
        DAT_EXTMEM_0b2e = DAT_EXTMEM_707a & 0xf;
        DAT_EXTMEM_0b33 = DAT_EXTMEM_707a >> 4 & 3;
        bVar3 = bank0_bf78(DAT_EXTMEM_707a >> 4 | DAT_EXTMEM_707a << 4,&UNK_CODE_0b34);
        DAT_EXTMEM_0b30 = bVar3 & 3;
        bVar3 = bank0_bf78(DAT_EXTMEM_707b,0xb31);
        DAT_EXTMEM_0b32 = bVar3 >> 4 & 3;
        DAT_EXTMEM_07f7 = DAT_EXTMEM_07f7 | 1;
LAB_CODE_948d:
        DAT_EXTMEM_0b30 = DAT_EXTMEM_0b30 | 1;
        DAT_EXTMEM_0b2d = 1;
        if (DAT_EXTMEM_0b2b == '\0') {
          DAT_EXTMEM_0b36 = 0x3f;
        }
        else {
          DAT_EXTMEM_0b36 = 0;
        }
        cVar2 = DAT_EXTMEM_0b2b;
        if (DAT_EXTMEM_0b29 == '\0') {
          bank0_bf91(0xc655);
          bank0_bf91(0xc65a);
        }
        else {
          bVar3 = DAT_EXTMEM_c65a;
          DAT_EXTMEM_c65a = bVar3 & 0xf7;
        }
        cVar1 = DAT_EXTMEM_0b28;
        if ((DAT_EXTMEM_0b28 == '\0') || (cVar2 == '\0')) {
          bank0_bf50(0xcc35);
        }
        else {
          bVar3 = DAT_EXTMEM_cc35;
          DAT_EXTMEM_cc35 = bVar3 & 0xfb;
        }
        if (cVar1 == '\0') {
          bank0_e52e();
        }
        if ((DAT_EXTMEM_0b36 & 1) != 0) {
          bank0_db30();
        }
        if ((DAT_EXTMEM_0b36 >> 2 & 1) != 0) {
          call_bank1_ecd9();
        }
        bVar3 = DAT_EXTMEM_905f;
        DAT_EXTMEM_905f = bVar3 & 0xef;
        return;
      }
    }
    DAT_EXTMEM_0ab3 = DAT_EXTMEM_0ab3 + 1;
  } while( true );
}



/* FUNCTION bank0_9504 | CPU 0x9504 | body 0x09504 | file 0x09508
 */

void bank0_9504(void)

{
  byte bVar1;
  
  DAT_EXTMEM_e40f = 0xff;
  DAT_EXTMEM_e410 = 0xff;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xfd;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xfb;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xf7;
  bVar1 = DAT_EXTMEM_cc88;
  DAT_EXTMEM_cc88 = bVar1 & 0xf8 | 2;
  DAT_EXTMEM_cc8a = 0;
  UNK_EXTMEM_cc8b = 199;
  DAT_EXTMEM_cc89 = 1;
  return;
}



/* FUNCTION bank0_952b | CPU 0x952b | body 0x0952b | file 0x0952f
 */

void bank0_952b(undefined1 param_1,short param_2)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  DAT_EXTMEM_cc89 = 1;
  return;
}



/* FUNCTION bank0_952c | CPU 0x952c | body 0x0952c | file 0x09530
 */

void bank0_952c(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_cc89 = 1;
  return;
}



/* FUNCTION bank0_9534 | CPU 0x9534 | body 0x09534 | file 0x09538
 */

char bank0_9534(void)

{
  byte bVar1;
  
  bVar1 = (byte)((ushort)DAT_EXTMEM_0aed * 0x20);
  DAT_EXTMEM_0aec = bVar1 + 0x42;
  DAT_EXTMEM_0aeb =
       (char)((ushort)DAT_EXTMEM_0aed * 0x20 >> 8) + (-0x1c - (((0xbd < bVar1) << 7) >> 7));
  return DAT_EXTMEM_0aec;
}



/* FUNCTION bank0_9538 | CPU 0x9538 | body 0x09538 | file 0x0953c
 */

char bank0_9538(byte param_1)

{
  byte bVar1;
  
  bVar1 = (byte)((ushort)param_1 * 0x20);
  DAT_EXTMEM_0aec = bVar1 + 0x42;
  DAT_EXTMEM_0aeb = (char)((ushort)param_1 * 0x20 >> 8) + (-0x1c - (((0xbd < bVar1) << 7) >> 7));
  return DAT_EXTMEM_0aec;
}



/* FUNCTION bank0_9549 | CPU 0x9549 | body 0x09549 | file 0x0954d
 */

undefined1 bank0_9549(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return DAT_EXTMEM_0aec;
}



/* FUNCTION bank0_954a | CPU 0x954a | body 0x0954a | file 0x0954e
 */

undefined1 bank0_954a(void)

{
  return DAT_EXTMEM_0aec;
}



/* FUNCTION bank0_9552 | CPU 0x9552 | body 0x09552 | file 0x09556
 */

void bank0_9552(void)

{
  byte bVar1;
  
  DAT_EXTMEM_cc89 = 2;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xfd | 2;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xfb | 4;
  bVar1 = DAT_EXTMEM_e40b;
  DAT_EXTMEM_e40b = bVar1 & 0xf7 | 8;
  return;
}



/* FUNCTION bank0_956e | CPU 0x956e | body 0x0956e | file 0x09572
 */

void bank0_956e(undefined1 param_1)

{
  bank0_dfd9(2);
  DAT_EXTMEM_e424 = param_1;
  DAT_EXTMEM_e425 = BANK0_R3;
  DAT_EXTMEM_0af0 = 6;
  return;
}



/* FUNCTION bank0_9570 | CPU 0x9570 | body 0x09570 | file 0x09574
 */

void bank0_9570(undefined1 param_1)

{
  bank0_dfd9();
  DAT_EXTMEM_e424 = param_1;
  DAT_EXTMEM_e425 = BANK0_R3;
  DAT_EXTMEM_0af0 = 6;
  return;
}



/* FUNCTION bank0_9576 | CPU 0x9576 | body 0x09576 | file 0x0957a
 */

void bank0_9576(undefined1 param_1,undefined1 param_2)

{
  DAT_EXTMEM_e424 = param_1;
  DAT_EXTMEM_e425 = param_2;
  DAT_EXTMEM_0af0 = 6;
  return;
}



/* FUNCTION bank0_9579 | CPU 0x9579 | body 0x09579 | file 0x0957d
 */

void bank0_9579(undefined1 param_1,undefined1 *param_2,undefined1 param_3)

{
  *param_2 = param_1;
  param_2[1] = param_3;
  DAT_EXTMEM_0af0 = 6;
  return;
}



/* FUNCTION bank0_957d | CPU 0x957d | body 0x0957d | file 0x09581
 */

void bank0_957d(void)

{
  DAT_EXTMEM_0af0 = 6;
  return;
}



/* FUNCTION bank0_9584 | CPU 0x9584 | body 0x09584 | file 0x09588
 */

void bank0_9584(void)

{
  DAT_EXTMEM_cc9a = 0;
  DAT_EXTMEM_cc9b = 0x50;
  DAT_EXTMEM_cc99 = 4;
  DAT_EXTMEM_cc99 = 2;
  return;
}



/* FUNCTION bank0_958d | CPU 0x958d | body 0x0958d | file 0x09591
 */

void bank0_958d(void)

{
  DAT_EXTMEM_cc99 = 4;
  DAT_EXTMEM_cc99 = 2;
  return;
}



/* FUNCTION bank0_9590 | CPU 0x9590 | body 0x09590 | file 0x09594
 */

void bank0_9590(undefined1 *param_1)

{
  *param_1 = 4;
  *param_1 = 2;
  return;
}



/* FUNCTION bank0_9597 | CPU 0x9597 | body 0x09597 | file 0x0959b
 */

char bank0_9597(undefined1 param_1,undefined1 *param_2,char param_3,byte param_4,byte param_5)

{
  *param_2 = param_1;
  return param_3 + ((char)((ushort)param_5 * 4 >> 8) -
                   ((CARRY1(param_4,(byte)((ushort)param_5 * 4)) << 7) >> 7));
}



/* FUNCTION bank0_9598 | CPU 0x9598 | body 0x09598 | file 0x0959c
 */

char bank0_9598(char param_1,byte param_2,byte param_3)

{
  return param_1 + ((char)((ushort)param_3 * 4 >> 8) -
                   ((CARRY1(param_2,(byte)((ushort)param_3 * 4)) << 7) >> 7));
}



/* FUNCTION bank0_959f | CPU 0x959f | body 0x0959f | file 0x095a3
 */

char bank0_959f(byte param_1,char param_2,char param_3,byte param_4)

{
  return param_3 + (param_2 - ((CARRY1(param_1,param_4) << 7) >> 7));
}



/* FUNCTION bank0_95a8 | CPU 0x95a8 | body 0x095a8 | file 0x095ac
 */

void bank0_95a8(void)

{
  bank0_e655();
  bank0_dc87(0,3);
  DAT_EXTMEM_0af0 = 2;
  return;
}



/* FUNCTION bank0_95ad | CPU 0x95ad | body 0x095ad | file 0x095b1
 */

void bank0_95ad(void)

{
  bank0_dc87(0);
  DAT_EXTMEM_0af0 = 2;
  return;
}



/* FUNCTION bank0_95af | CPU 0x95af | body 0x095af | file 0x095b3
 */

void bank0_95af(void)

{
  bank0_dc87();
  DAT_EXTMEM_0af0 = 2;
  return;
}



/* FUNCTION bank0_95b2 | CPU 0x95b2 | body 0x095b2 | file 0x095b6
 */

void bank0_95b2(void)

{
  DAT_EXTMEM_0af0 = 2;
  return;
}



/* FUNCTION bank0_95b9 | CPU 0x95b9 | body 0x095b9 | file 0x095bd
 */

byte bank0_95b9(undefined1 param_1,undefined1 param_2)

{
  return *(byte *)(CONCAT11(param_2,param_1) + 1) >> 7;
}



/* FUNCTION bank0_95ba | CPU 0x95ba | body 0x095ba | file 0x095be
 */

byte bank0_95ba(undefined1 param_1,undefined1 param_2)

{
  return *(byte *)(CONCAT11(param_2,param_1) + 1) >> 7;
}



/* FUNCTION bank0_95c0 | CPU 0x95c0 | body 0x095c0 | file 0x095c4
 */

byte bank0_95c0(byte param_1)

{
  return param_1 >> 7;
}



/* FUNCTION bank0_95c7 | CPU 0x95c7 | body 0x095c7 | file 0x095cb
 */

void bank0_95c7(undefined1 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  param_1[3] = 0;
  param_1[4] = 0;
  return;
}



/* FUNCTION bank0_95d3 | CPU 0x95d3 | body 0x095d3 | file 0x095d7
 */

void bank0_95d3(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e41c;
  DAT_EXTMEM_e41c = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_95d6 | CPU 0x95d6 | body 0x095d6 | file 0x095da
 */

void bank0_95d6(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_95dd | CPU 0x95dd | body 0x095dd | file 0x095e1
 */

void bank0_95dd(byte *param_1,byte param_2)

{
  *param_1 = param_2 >> 6;
  return;
}



/* FUNCTION bank0_95e5 | CPU 0x95e5 | body 0x095e5 | file 0x095e9
 */

void bank0_95e5(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c801;
  DAT_EXTMEM_c801 = bVar1 & 0xef | 0x10;
  return;
}



/* FUNCTION bank0_95ef | CPU 0x95ef | body 0x095ef | file 0x095f3
 */

void bank0_95ef(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc88;
  DAT_EXTMEM_cc88 = bVar1 & 0xf8;
  DAT_EXTMEM_cc8a = 0;
  return;
}



/* FUNCTION bank0_95f5 | CPU 0x95f5 | body 0x095f5 | file 0x095f9
 */

void bank0_95f5(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_cc8a = 0;
  return;
}



/* FUNCTION bank0_95fc | CPU 0x95fc | body 0x095fc | file 0x09600
 */

byte bank0_95fc(void)

{
  return DAT_EXTMEM_0ae9 ^ 5;
}



/* FUNCTION bank0_9603 | CPU 0x9603 | body 0x09603 | file 0x09607
 */

void bank0_9603(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e405;
  DAT_EXTMEM_e405 = bVar1 & 0xf8;
  DAT_EXTMEM_e421 = (BANK0_R5 & 7) << 4;
  return;
}



/* FUNCTION bank0_9615 | CPU 0x9615 | body 0x09615 | file 0x09619
 */

byte bank0_9615(byte *param_1)

{
  *param_1 = *param_1 & 0xef;
  return *param_1 & 0xf8;
}



/* FUNCTION bank0_961d | CPU 0x961d | body 0x0961d | file 0x09621
 */

void bank0_961d(void)

{
  DAT_EXTMEM_cc89 = 2;
  return;
}



/* FUNCTION bank0_9624 | CPU 0x9624 | body 0x09624 | file 0x09628
 */

void bank0_9624(byte param_1,byte *param_2)

{
  *param_2 = param_1 >> 6;
  return;
}



/* FUNCTION bank0_962b | CPU 0x962b | body 0x0962b | file 0x0962f
 */

void bank0_962b(void)

{
  DAT_EXTMEM_0ae9 = 5;
  return;
}



/* FUNCTION bank0_9632 | CPU 0x9632 | body 0x09632 | file 0x09636
 */

void bank0_9632(void)

{
  bank0_dc87(0,0x10);
  return;
}



/* FUNCTION bank0_9639 | CPU 0x9639 | body 0x09639 | file 0x0963d
 */

undefined1 bank0_9639(byte param_1,char param_2)

{
  return *(undefined1 *)CONCAT11(param_2 - (((0xf9 < param_1) << 7) >> 7),param_1 + 6);
}



/* FUNCTION bank0_9643 | CPU 0x9643 | body 0x09643 | file 0x09647
 */

byte bank0_9643(byte *param_1)

{
  return *param_1 | DAT_EXTMEM_0b09 * '\x04';
}



/* FUNCTION bank0_9652 | CPU 0x9652 | body 0x09652 | file 0x09656
 */

void bank0_9652(void)

{
  DAT_EXTMEM_0ae9 = 1;
  return;
}



/* FUNCTION bank0_9655 | CPU 0x9655 | body 0x09655 | file 0x09659
 */

void bank0_9655(undefined1 *param_1)

{
  *param_1 = 1;
  return;
}



/* FUNCTION bank0_965d | CPU 0x965d | body 0x0965d | file 0x09661
 */

byte bank0_965d(byte *param_1)

{
  return *param_1 | DAT_EXTMEM_0b08 * '\x04';
}



/* FUNCTION bank0_966b | CPU 0x966b | body 0x0966b | file 0x0966f
 */

undefined1 bank0_966b(undefined1 param_1,undefined1 param_2)

{
  DAT_EXTMEM_0ae9 = param_1;
  bank0_e14d();
  return param_2;
}



/* FUNCTION bank0_9674 | CPU 0x9674 | body 0x09674 | file 0x09678
 */

void bank0_9674(void)

{
  return;
}



/* FUNCTION bank0_9675 | CPU 0x9675 | body 0x09675 | file 0x09679
 */

void bank0_9675(void)

{
  return;
}



/* FUNCTION bank0_967c | CPU 0x967c | body 0x0967c | file 0x09680
 */

undefined1 bank0_967c(void)

{
  undefined1 uVar1;
  
  uVar1 = BANK0_R7;
  bank0_e655(BANK0_R6,BANK0_R7);
  return uVar1;
}



/* FUNCTION bank0_9685 | CPU 0x9685 | body 0x09685 | file 0x09689
 */

undefined1 bank0_9685(undefined1 param_1,undefined1 param_2)

{
  return *(undefined1 *)(CONCAT11(param_1,param_2) + 1);
}



/* FUNCTION bank0_9686 | CPU 0x9686 | body 0x09686 | file 0x0968a
 */

undefined1 bank0_9686(undefined1 param_1,undefined1 param_2)

{
  return *(undefined1 *)(CONCAT11(param_1,param_2) + 1);
}



/* FUNCTION bank0_968d | CPU 0x968d | body 0x0968d | file 0x09691
 */

void bank0_968d(void)

{
  DAT_EXTMEM_0aed = DAT_EXTMEM_0aed + 1 & DAT_EXTMEM_0b01 - 1U;
  return;
}



/* FUNCTION bank0_969b | CPU 0x969b | body 0x0969b | file 0x0969f
 */

void bank0_969b(void)

{
  DAT_EXTMEM_0b0a = 1;
  return;
}



/* FUNCTION bank0_96a2 | CPU 0x96a2 | body 0x096a2 | file 0x096a6
 */

void bank0_96a2(undefined1 param_1,char param_2)

{
  char in_PSW;
  
  DAT_EXTMEM_0aeb = param_2 + (-0x1c - (in_PSW >> 7));
  DAT_EXTMEM_0aec = param_1;
  return;
}



/* FUNCTION bank0_96af | CPU 0x96af | body 0x096af | file 0x096b3
 */

undefined1 bank0_96af(void)

{
  return DAT_EXTMEM_0aec;
}



/* FUNCTION bank0_96bc | CPU 0x96bc | body 0x096bc | file 0x096c0
 */

char bank0_96bc(void)

{
  return DAT_EXTMEM_0aef * '\x02';
}



/* FUNCTION bank0_96be | CPU 0x96be | body 0x096be | file 0x096c2
 */

char bank0_96be(void)

{
  return DAT_EXTMEM_0aef * '\x02';
}



/* FUNCTION bank0_96c5 | CPU 0x96c5 | body 0x096c5 | file 0x096c9
 */

void bank0_96c5(undefined1 param_1,undefined1 *param_2,byte param_3)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_e420;
  DAT_EXTMEM_e420 = bVar1 & 0xc0;
  bVar1 = DAT_EXTMEM_e420;
  DAT_EXTMEM_e420 = bVar1 | param_3;
  return;
}



/* FUNCTION bank0_96d1 | CPU 0x96d1 | body 0x096d1 | file 0x096d5
 */

undefined1 bank0_96d1(void)

{
  return DAT_EXTMEM_0aec;
}



/* FUNCTION bank0_96d9 | CPU 0x96d9 | body 0x096d9 | file 0x096dd
 */

void bank0_96d9(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return;
}



/* FUNCTION bank0_96e1 | CPU 0x96e1 | body 0x096e1 | file 0x096e5
 */

byte bank0_96e1(undefined1 param_1)

{
  byte bVar1;
  
  DAT_EXTMEM_e420 = param_1;
  bVar1 = DAT_EXTMEM_e409;
  return bVar1 & 0xf1;
}



/* FUNCTION bank0_96ec | CPU 0x96ec | body 0x096ec | file 0x096f0
 */

char bank0_96ec(void)

{
  return DAT_EXTMEM_0aed * ' ' + 'B';
}



/* FUNCTION bank0_96f7 | CPU 0x96f7 | body 0x096f7 | file 0x096fb
 */

void bank0_96f7(byte *param_1)

{
  *param_1 = *param_1 & 0xbf | 0x40;
  return;
}



/* FUNCTION bank0_96fe | CPU 0x96fe | body 0x096fe | file 0x09702
 */

void bank0_96fe(void)

{
  DAT_EXTMEM_0a2a = 4;
  return;
}



/* FUNCTION bank0_9708 | CPU 0x9708 | body 0x09708 | file 0x0970c
 */

void bank0_9708(void)

{
  bank0_dc87(2,0xf);
  return;
}



/* FUNCTION bank0_9712 | CPU 0x9712 | body 0x09712 | file 0x09716
 */

void bank0_9712(byte param_1,byte *param_2)

{
  *param_2 = param_1 >> 6;
  return;
}



/* FUNCTION bank0_9719 | CPU 0x9719 | body 0x09719 | file 0x0971d
 */

void bank0_9719(undefined1 *param_1,byte param_2,byte param_3)

{
  undefined1 *puVar1;
  char cVar2;
  char cVar3;
  byte bVar4;
  byte bVar5;
  byte in_PSW;
  undefined *puVar6;
  byte *pbVar7;
  undefined1 *puVar8;
  
  DAT_EXTMEM_0a8e = 0;
  DAT_EXTMEM_0a8f = 0;
  DAT_EXTMEM_0a90 = '\0';
  puVar6 = &UNK_CODE_0a8c;
  bank0_999e(0x1f);
  while (bank0_9942(), (char)in_PSW < '\0') {
    param_3 = puVar6[1];
    pbVar7 = &DAT_EXTMEM_0884;
    bank0_99e1();
    param_2 = *pbVar7;
    DAT_EXTMEM_0a8c = param_3 & param_2;
    in_PSW = in_PSW & 0xdd;
    puVar6 = &UNK_CODE_0a8c;
    bank0_99a6();
  }
  if ((DAT_EXTMEM_0a8c >> 4 & 1) == 1) {
    in_PSW = in_PSW & 0xdd;
    bank0_999e();
    while (bank0_9942(), (char)in_PSW < '\0') {
      pbVar7 = &DAT_EXTMEM_0864;
      DAT_EXTMEM_0864 = param_2;
      bank0_e695(param_2);
      bank0_98fb();
      param_2 = *pbVar7;
      DAT_INTMEM_64 = pbVar7[1];
      DAT_INTMEM_63 = BANK0_R6;
      param_1 = &DAT_INTMEM_64;
      cVar3 = '\x04';
      bank0_cf31();
      if (cVar3 != '\0') {
        return;
      }
      bVar5 = DAT_EXTMEM_8006;
      if (DAT_EXTMEM_0a90 + 1U <= bVar5) {
        DAT_EXTMEM_0a90 = DAT_EXTMEM_8006;
      }
      bVar5 = DAT_EXTMEM_8005;
      DAT_EXTMEM_0a8d = bVar5 & 3;
      bVar5 = DAT_EXTMEM_8005;
      bank0_dfad(bVar5 >> 3,DAT_EXTMEM_0a8e,DAT_EXTMEM_0a8f);
      puVar8 = &DAT_EXTMEM_0a8d;
      cVar3 = BANK0_R6;
      cVar2 = BANK0_R7;
      param_3 = DAT_EXTMEM_0a8d;
      bank0_dfad(BANK0_R1);
      bVar5 = cVar3 - (((param_3 < cVar2 + 1U) << 7) >> 7);
      in_PSW = (param_2 < bVar5) << 7;
      bVar4 = param_2 - bVar5;
      if (param_2 >= bVar5) {
        DAT_EXTMEM_0a8f = *puVar8;
        DAT_EXTMEM_0a8e = BANK0_R1;
        param_3 = BANK0_R1;
        bVar4 = BANK0_R1;
      }
      bank0_99a6(bVar4);
    }
    bank0_9966(1,&UNK_CODE_0864);
    *param_1 = 2;
    bank0_98fb();
    bank0_9987();
    pbVar7 = &UNK_CODE_0a90;
    bank0_9a8b();
    puVar1 = &BANK1_R0;
    common_0d89();
    bank0_9926();
    bank0_e85c();
    if (param_3 == 0) {
      bank0_999f();
      while (bank0_9942(), (char)in_PSW < '\0') {
        bank0_9962();
        *puVar1 = 0xc;
        bank0_98fb();
        bank0_9987();
        param_2 = 0;
        cVar3 = bank0_98da(0x40,0xa0,0);
        if (cVar3 != '\0') {
          return;
        }
        bank0_99a6();
      }
      bank0_999f();
      while (bank0_9942(), (char)in_PSW < '\0') {
        bank0_98ee();
        param_2 = *pbVar7;
        in_PSW = (0xfc < pbVar7[1]) << 7;
        bank0_998d();
        puVar6 = &UNK_CODE_0a8e;
        puVar1 = &BANK0_R3;
        bVar5 = DAT_EXTMEM_0a8e;
        bank0_99f8();
        pbVar7 = puVar6 + 1;
        bank0_9a8b();
        common_0d4b();
        bank0_9926();
        bank0_e85c();
        if (bVar5 != 0) {
          return;
        }
        bank0_99a6();
      }
      bank0_999f();
      while (bank0_9942(), (char)in_PSW < '\0') {
        bank0_98ee();
        bank0_9987();
        bank0_9a8b(&UNK_CODE_0a8c);
        cVar3 = bank0_98da();
        if (cVar3 != '\0') {
          return;
        }
        bank0_99a6();
      }
      bank0_999f();
      while (bank0_9942(), (char)in_PSW < '\0') {
        bank0_9962();
        *puVar1 = 0xf;
        bank0_9932();
        bVar5 = bank0_99e8();
        in_PSW = (0xf5 < bVar5) << 7;
        bank0_99da();
        param_2 = 4;
        cVar3 = bank0_98e4(0,0,0);
        if (cVar3 != '\0') {
          return;
        }
        bank0_99a6();
      }
      bank0_999f();
      while (bank0_9942(), (char)in_PSW < '\0') {
        DAT_EXTMEM_0864 = param_2;
        cVar3 = bank0_9a13(0x22);
        if (cVar3 != '\0' || param_2 != 0) {
          bank0_9967(DAT_EXTMEM_0864);
          *puVar1 = 0xf;
          bank0_9932();
          bVar5 = bank0_9a13();
          in_PSW = (0xfe < bVar5) << 7;
          bank0_998d();
          param_2 = 0x10;
          cVar3 = bank0_98e4(0x10,3,3);
          if (cVar3 != '\0') {
            return;
          }
        }
        bank0_99a6();
      }
    }
  }
  return;
}



/* FUNCTION bank0_98da | CPU 0x98da | body 0x098da | file 0x098de
 */

undefined1 bank0_98da(undefined1 param_1)

{
  common_0dfc(0x66);
  bank0_de29();
  return param_1;
}



/* FUNCTION bank0_98e4 | CPU 0x98e4 | body 0x098e4 | file 0x098e8
 */

undefined1 bank0_98e4(undefined1 param_1)

{
  common_0dfc(0x66);
  bank0_de29();
  return param_1;
}



/* FUNCTION bank0_98ee | CPU 0x98ee | body 0x098ee | file 0x098f2
 */

void bank0_98ee(undefined1 param_1)

{
  DAT_EXTMEM_0864 = param_1;
  bank0_e695(param_1);
  DAT_INTMEM_65 = 1;
  common_0e14(DAT_EXTMEM_0864,&UNK_CODE_087e,0x22);
  return;
}



/* FUNCTION bank0_98fb | CPU 0x98fb | body 0x098fb | file 0x098ff
 */

void bank0_98fb(void)

{
  common_0e14(DAT_EXTMEM_0864,&UNK_CODE_087e,0x22);
  return;
}



/* FUNCTION bank0_9902 | CPU 0x9902 | body 0x09902 | file 0x09906
 */

void bank0_9902(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_9908 | CPU 0x9908 | body 0x09908 | file 0x0990c
 */

void bank0_9908(void)

{
  byte *pbVar1;
  
  pbVar1 = &DAT_EXTMEM_087b;
  common_0e14(DAT_EXTMEM_0864,0x22);
  DAT_INTMEM_63 = 0xfb < *pbVar1;
  DAT_INTMEM_64 = *pbVar1 + 4;
  common_0e08(0xb220,0,0,1,0x40);
  return;
}



/* FUNCTION bank0_9923 | CPU 0x9923 | body 0x09923 | file 0x09927
 */

void bank0_9923(void)

{
  common_0e08(0xb220,0,0);
  return;
}



/* FUNCTION bank0_9924 | CPU 0x9924 | body 0x09924 | file 0x09928
 */

void bank0_9924(undefined1 param_1)

{
  common_0e08(0xb220,param_1,param_1);
  return;
}



/* FUNCTION bank0_9925 | CPU 0x9925 | body 0x09925 | file 0x09929
 */

void bank0_9925(undefined1 param_1)

{
  common_0e08(0xb220,param_1);
  return;
}



/* FUNCTION bank0_9926 | CPU 0x9926 | body 0x09926 | file 0x0992a
 */

void bank0_9926(void)

{
  common_0e08(0xb220);
  return;
}



/* FUNCTION bank0_992c | CPU 0x992c | body 0x0992c | file 0x09930
 */

undefined1 bank0_992c(void)

{
  return DAT_EXTMEM_0864;
}



/* FUNCTION bank0_9932 | CPU 0x9932 | body 0x09932 | file 0x09936
 */

undefined1 bank0_9932(void)

{
  return DAT_EXTMEM_0864;
}



/* FUNCTION bank0_993a | CPU 0x993a | body 0x0993a | file 0x0993e
 */

void bank0_993a(void)

{
  common_0e14(DAT_INTMEM_26,0x22);
  return;
}



/* FUNCTION bank0_993c | CPU 0x993c | body 0x0993c | file 0x09940
 */

void bank0_993c(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_9942 | CPU 0x9942 | body 0x09942 | file 0x09946
 */

char bank0_9942(void)

{
  return DAT_EXTMEM_0a8b - DAT_EXTMEM_0865;
}



/* FUNCTION bank0_994f | CPU 0x994f | body 0x0994f | file 0x09953
 */

void bank0_994f(void)

{
  common_0e14(&UNK_CODE_0874,0x22);
  return;
}



/* FUNCTION bank0_9952 | CPU 0x9952 | body 0x09952 | file 0x09956
 */

void bank0_9952(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_9958 | CPU 0x9958 | body 0x09958 | file 0x0995c
 */

void bank0_9958(undefined1 param_1)

{
  common_0e14(param_1,&UNK_CODE_0876,0x22);
  return;
}



/* FUNCTION bank0_995b | CPU 0x995b | body 0x0995b | file 0x0995f
 */

void bank0_995b(undefined1 param_1)

{
  common_0e14(param_1,0x22);
  return;
}



/* FUNCTION bank0_995c | CPU 0x995c | body 0x0995c | file 0x09960
 */

void bank0_995c(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_9962 | CPU 0x9962 | body 0x09962 | file 0x09966
 */

void bank0_9962(undefined1 param_1)

{
  DAT_EXTMEM_0864 = param_1;
  bank0_e695(param_1);
  return;
}



/* FUNCTION bank0_9963 | CPU 0x9963 | body 0x09963 | file 0x09967
 */

void bank0_9963(undefined1 param_1)

{
  DAT_EXTMEM_0864 = param_1;
  bank0_e695(param_1);
  return;
}



/* FUNCTION bank0_9966 | CPU 0x9966 | body 0x09966 | file 0x0996a
 */

void bank0_9966(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  bank0_e695(param_1);
  return;
}



/* FUNCTION bank0_9967 | CPU 0x9967 | body 0x09967 | file 0x0996b
 */

void bank0_9967(undefined1 param_1)

{
  bank0_e695(param_1);
  return;
}



/* FUNCTION bank0_996e | CPU 0x996e | body 0x0996e | file 0x09972
 */

void bank0_996e(undefined1 param_1)

{
  common_0e14(param_1,0x22);
  return;
}



/* FUNCTION bank0_996f | CPU 0x996f | body 0x0996f | file 0x09973
 */

void bank0_996f(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_9975 | CPU 0x9975 | body 0x09975 | file 0x09979
 */

void bank0_9975(void)

{
  DAT_EXTMEM_b296 = 1;
  DAT_EXTMEM_b296 = 2;
  DAT_EXTMEM_b296 = 4;
  DAT_EXTMEM_b254 = 0xf;
  return;
}



/* FUNCTION bank0_9987 | CPU 0x9987 | body 0x09987 | file 0x0998b
 */

void bank0_9987(char *param_1,char param_2)

{
  *(byte *)(param_2 + -1) = param_1[1] + 2;
  *(char *)(param_2 + -2) = *param_1 - (((0xfdU < (byte)param_1[1]) << 7) >> 7);
  return;
}



/* FUNCTION bank0_998d | CPU 0x998d | body 0x0998d | file 0x09991
 */

void bank0_998d(undefined1 param_1,char param_2,char param_3)

{
  char in_PSW;
  
  *(undefined1 *)(param_2 + -1) = param_1;
  *(char *)(param_2 + -2) = param_3 - (in_PSW >> 7);
  return;
}



/* FUNCTION bank0_9994 | CPU 0x9994 | body 0x09994 | file 0x09998
 */

void bank0_9994(undefined1 param_1)

{
  common_0e14(param_1,&UNK_CODE_0875,0x22);
  return;
}



/* FUNCTION bank0_9997 | CPU 0x9997 | body 0x09997 | file 0x0999b
 */

void bank0_9997(undefined1 param_1)

{
  common_0e14(param_1,0x22);
  return;
}



/* FUNCTION bank0_9998 | CPU 0x9998 | body 0x09998 | file 0x0999c
 */

void bank0_9998(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_999e | CPU 0x999e | body 0x0999e | file 0x099a2
 */

void bank0_999e(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_0a8b = 1;
  return;
}



/* FUNCTION bank0_999f | CPU 0x999f | body 0x0999f | file 0x099a3
 */

void bank0_999f(void)

{
  DAT_EXTMEM_0a8b = 1;
  return;
}



/* FUNCTION bank0_99a6 | CPU 0x99a6 | body 0x099a6 | file 0x099aa
 */

void bank0_99a6(void)

{
  DAT_EXTMEM_0a8b = DAT_EXTMEM_0a8b + '\x01';
  return;
}



/* FUNCTION bank0_99ad | CPU 0x99ad | body 0x099ad | file 0x099b1
 */

void bank0_99ad(undefined1 *param_1)

{
  common_0e14();
  DAT_INTMEM_63 = 0;
  DAT_INTMEM_64 = *param_1;
  return;
}



/* FUNCTION bank0_99b0 | CPU 0x99b0 | body 0x099b0 | file 0x099b4
 */

void bank0_99b0(undefined1 *param_1)

{
  DAT_INTMEM_63 = 0;
  DAT_INTMEM_64 = *param_1;
  return;
}



/* FUNCTION bank0_99b1 | CPU 0x99b1 | body 0x099b1 | file 0x099b5
 */

void bank0_99b1(undefined1 param_1)

{
  DAT_INTMEM_63 = 0;
  DAT_INTMEM_64 = param_1;
  return;
}



/* FUNCTION bank0_99b8 | CPU 0x99b8 | body 0x099b8 | file 0x099bc
 */

void bank0_99b8(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_b480;
  DAT_EXTMEM_b480 = bVar1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_99bc | CPU 0x99bc | body 0x099bc | file 0x099c0
 */

void bank0_99bc(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION bank0_99c3 | CPU 0x99c3 | body 0x099c3 | file 0x099c7
 */

byte bank0_99c3(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_b296;
  return (bVar1 & 4) >> 2;
}



/* FUNCTION bank0_99ce | CPU 0x99ce | body 0x099ce | file 0x099d2
 */

void bank0_99ce(void)

{
  DAT_INTMEM_65 = 0xf;
  DAT_INTMEM_63 = 0;
  return;
}



/* FUNCTION bank0_99d0 | CPU 0x99d0 | body 0x099d0 | file 0x099d4
 */

void bank0_99d0(undefined1 *param_1)

{
  *param_1 = 0xf;
  DAT_INTMEM_63 = 0;
  return;
}



/* FUNCTION bank0_99d8 | CPU 0x99d8 | body 0x099d8 | file 0x099dc
 */

void bank0_99d8(byte param_1,char param_2)

{
  *(byte *)(param_2 + -1) = param_1 + 2;
  *(bool *)(param_2 + -2) = 0xfd < param_1;
  return;
}



/* FUNCTION bank0_99da | CPU 0x99da | body 0x099da | file 0x099de
 */

void bank0_99da(undefined1 param_1,char param_2)

{
  byte in_PSW;
  
  *(undefined1 *)(param_2 + -1) = param_1;
  *(byte *)(param_2 + -2) = in_PSW >> 7;
  return;
}



/* FUNCTION bank0_99e1 | CPU 0x99e1 | body 0x099e1 | file 0x099e5
 */

void bank0_99e1(undefined1 param_1)

{
  common_0e14(param_1,0x22);
  return;
}



/* FUNCTION bank0_99e2 | CPU 0x99e2 | body 0x099e2 | file 0x099e6
 */

void bank0_99e2(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_99e8 | CPU 0x99e8 | body 0x099e8 | file 0x099ec
 */

undefined1 bank0_99e8(void)

{
  undefined1 *puVar1;
  
  puVar1 = &DAT_EXTMEM_087b;
  common_0e14();
  return *puVar1;
}



/* FUNCTION bank0_99f0 | CPU 0x99f0 | body 0x099f0 | file 0x099f4
 */

void bank0_99f0(undefined1 *param_1)

{
  *param_1 = 0x34;
  param_1[1] = 4;
  return;
}



/* FUNCTION bank0_99f8 | CPU 0x99f8 | body 0x099f8 | file 0x099fc
 */

void bank0_99f8(void)

{
  common_0d89(0,0,0);
  return;
}



/* FUNCTION bank0_9a08 | CPU 0x9a08 | body 0x09a08 | file 0x09a0c
 */

void bank0_9a08(undefined1 param_1)

{
  DAT_EXTMEM_b217 = param_1;
  DAT_EXTMEM_b216 = 0x20;
  return;
}



/* FUNCTION bank0_9a0b | CPU 0x9a0b | body 0x09a0b | file 0x09a0f
 */

void bank0_9a0b(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_b216 = 0x20;
  return;
}



/* FUNCTION bank0_9a13 | CPU 0x9a13 | body 0x09a13 | file 0x09a17
 */

undefined1 bank0_9a13(void)

{
  short sVar1;
  
  sVar1 = 0x880;
  common_0e14();
  return *(undefined1 *)(sVar1 + 1);
}



/* FUNCTION bank0_9a16 | CPU 0x9a16 | body 0x09a16 | file 0x09a1a
 */

undefined1 bank0_9a16(short param_1)

{
  common_0e14();
  return *(undefined1 *)(param_1 + 1);
}



/* FUNCTION bank0_9a1e | CPU 0x9a1e | body 0x09a1e | file 0x09a22
 */

byte bank0_9a1e(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = common_0c0b(0xb0,0x40,2);
  return bVar1 & 0xf0;
}



/* FUNCTION bank0_9a2b | CPU 0x9a2b | body 0x09a2b | file 0x09a2f
 */

void bank0_9a2b(byte param_1)

{
  *(undefined1 *)CONCAT11(-0x4e - (((0xef < param_1) << 7) >> 7),param_1 + 0x10) = 0;
  return;
}



/* FUNCTION bank0_9a38 | CPU 0x9a38 | body 0x09a38 | file 0x09a3c
 */

byte bank0_9a38(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_b22a;
  return bVar1 >> 5;
}



/* FUNCTION bank0_9a44 | CPU 0x9a44 | body 0x09a44 | file 0x09a48
 */

undefined1 bank0_9a44(void)

{
  return DAT_INTMEM_64;
}



/* FUNCTION bank0_9a4c | CPU 0x9a4c | body 0x09a4c | file 0x09a50
 */

undefined1 bank0_9a4c(void)

{
  undefined1 uVar1;
  
  DAT_EXTMEM_b296 = 2;
  uVar1 = DAT_EXTMEM_b22c;
  return uVar1;
}



/* FUNCTION bank0_9a57 | CPU 0x9a57 | body 0x09a57 | file 0x09a5b
 */

void bank0_9a57(undefined1 *param_1)

{
  *param_1 = 8;
  return;
}



/* FUNCTION bank0_9a62 | CPU 0x9a62 | body 0x09a62 | file 0x09a66
 */

void bank0_9a62(void)

{
  DAT_EXTMEM_0864 = DAT_EXTMEM_0864 + '\x01';
  DAT_EXTMEM_0865 = DAT_EXTMEM_0865 + '\x01';
  return;
}



/* FUNCTION bank0_9a6d | CPU 0x9a6d | body 0x09a6d | file 0x09a71
 */

void bank0_9a6d(void)

{
  DAT_EXTMEM_b296 = 4;
  return;
}



/* FUNCTION bank0_9a74 | CPU 0x9a74 | body 0x09a74 | file 0x09a78
 */

void bank0_9a74(void)

{
  DAT_INTMEM_63 = 0;
  DAT_INTMEM_64 = 0;
  return;
}



/* FUNCTION bank0_9a7b | CPU 0x9a7b | body 0x09a7b | file 0x09a7f
 */

void bank0_9a7b(void)

{
  common_0e14(0x22);
  return;
}



/* FUNCTION bank0_9a81 | CPU 0x9a81 | body 0x09a81 | file 0x09a85
 */

char bank0_9a81(void)

{
  return DAT_INTMEM_25 - DAT_EXTMEM_0865;
}



/* FUNCTION bank0_9a8b | CPU 0x9a8b | body 0x09a8b | file 0x09a8f
 */

undefined1 bank0_9a8b(void)

{
  return 0;
}



/* FUNCTION bank0_9a92 | CPU 0x9a92 | body 0x09a92 | file 0x09a96
 */

char bank0_9a92(void)

{
  return DAT_INTMEM_26 - DAT_EXTMEM_0865;
}



/* FUNCTION bank0_9a9c | CPU 0x9a9c | body 0x09a9c | file 0x09aa0
 */

void bank0_9a9c(void)

{
  bool bVar1;
  byte bVar2;
  byte bVar3;
  code cVar4;
  char cVar5;
  code *pcVar6;
  byte *pbVar7;
  
  DAT_EXTMEM_0b80 = 0;
  bVar2 = DAT_EXTMEM_cc3b;
  DAT_EXTMEM_cc3b = bVar2 & 0xfd;
  pcVar6 = (code *)0xb12;
  if ((DAT_EXTMEM_0b12 >> 1 & 1) != 1) {
    pcVar6 = bank0_e795;
    bVar2 = DAT_EXTMEM_e795;
    if ((bVar2 >> 1 & 1) != 1) {
      pcVar6 = (code *)0x92c2;
      bVar2 = DAT_EXTMEM_92c2;
      if ((bVar2 >> 6 & 1) != 0) {
        bVar2 = DAT_EXTMEM_92f8;
        if ((bVar2 & 0xc) != 0) {
          if ((DAT_EXTMEM_0b36 >> 1 & 1) != 0) {
            DAT_EXTMEM_c20f = 0;
          }
          bVar2 = DAT_EXTMEM_92cf;
          DAT_EXTMEM_92cf = bVar2 & 0xfc;
          bVar2 = DAT_EXTMEM_92cf;
          DAT_EXTMEM_92cf = bVar2 & 0xfb | 4;
          bVar2 = DAT_EXTMEM_92c1;
          DAT_EXTMEM_92c1 = bVar2 & 0xef | 0x10;
          bank0_e736(0,10,0);
          do {
            do {
              bVar2 = DAT_EXTMEM_e712;
            } while ((bVar2 & 1) == 0);
            bVar2 = DAT_EXTMEM_e712;
          } while ((bVar2 & 2) == 0);
          bVar3 = DAT_EXTMEM_92c1;
          DAT_EXTMEM_92c1 = bVar3 & 0xef;
          pbVar7 = &DAT_EXTMEM_92cf;
          bank0_c9af(bVar2 & 2);
          *pbVar7 = *pbVar7 & 0xfb;
          if ((DAT_EXTMEM_0b36 >> 1 & 1) != 0) {
            DAT_EXTMEM_c20f = 200;
          }
        }
        pcVar6 = (code *)0xb27;
        DAT_EXTMEM_0b27 = 1;
        bank0_cb53();
      }
    }
  }
  DAT_INTMEM_3b = 0;
  DAT_INTMEM_3a = '\0';
  DAT_INTMEM_39 = 0;
  DAT_INTMEM_38 = 0;
  while( true ) {
    cVar5 = '\0';
    common_0d65(DAT_INTMEM_38,DAT_INTMEM_39,DAT_INTMEM_3a,DAT_INTMEM_3b,0,5,0xd0,0);
    if (-1 < cVar5) goto LAB_CODE_9be9;
    cVar5 = DAT_EXTMEM_92fb;
    if (cVar5 == '\x01') {
      bank0_c9a2();
      DAT_EXTMEM_91d1 = 1;
      bank0_c99b(0xcc30);
      bVar2 = DAT_EXTMEM_e710;
      bank0_c972(bVar2 & 0xe0 | 4);
      bank0_be18();
      return;
    }
    bVar2 = DAT_EXTMEM_91d1;
    if ((bVar2 & 1) != 0) {
      return;
    }
    pcVar6 = (code *)0xe750;
    bVar2 = DAT_EXTMEM_e750;
    if ((bVar2 >> 2 & 1) != 0) break;
    pcVar6 = (code *)0xb28;
    if (DAT_EXTMEM_0b28 == '\0') {
      pcVar6 = bank0_cc2f + 4;
      bVar2 = DAT_EXTMEM_cc33;
      if ((bVar2 >> 2 & 1) == 1) {
        return;
      }
    }
    bVar1 = 0xfe < DAT_INTMEM_3b;
    DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
    DAT_INTMEM_3a = DAT_INTMEM_3a - ((bVar1 << 7) >> 7);
  }
  DAT_INTMEM_3f = 0;
  DAT_INTMEM_3e = '\0';
  DAT_INTMEM_3d = 0;
  DAT_INTMEM_3c = 0;
  while( true ) {
    cVar5 = '\0';
    common_0d65(DAT_INTMEM_3c,DAT_INTMEM_3d,DAT_INTMEM_3e,DAT_INTMEM_3f,0,0,2,0);
    if (-1 < cVar5) break;
    pcVar6 = (code *)0x91d1;
    bVar2 = DAT_EXTMEM_91d1;
    if ((bVar2 & 1) == 1) {
      return;
    }
    bVar1 = 0xfe < DAT_INTMEM_3f;
    DAT_INTMEM_3f = DAT_INTMEM_3f + 1;
    DAT_INTMEM_3e = DAT_INTMEM_3e - ((bVar1 << 7) >> 7);
  }
LAB_CODE_9be9:
  cVar4 = (code)bank0_c982();
  *pcVar6 = cVar4;
  bank0_c9a2();
  *pcVar6 = (code)((byte)*pcVar6 & 0xfd);
  DAT_EXTMEM_91d1 = 1;
  DAT_EXTMEM_9300 = 4;
  bank0_c9a5(0xcc3b);
  return;
}



/* FUNCTION bank0_9c07 | CPU 0x9c07 | body 0x09c07 | file 0x09c0b
 */

void bank0_9c07(undefined1 param_1)

{
  byte bVar1;
  undefined1 uVar2;
  undefined1 *puVar3;
  short sVar4;
  
  bank0_9534();
  bank0_95b9();
  bVar1 = bank0_9685();
  DAT_EXTMEM_0ad3 = bVar1 & 7;
  uVar2 = bank0_96d1();
  bank0_9712(*(undefined1 *)CONCAT11(param_1,uVar2),&UNK_CODE_0ad4);
  DAT_EXTMEM_0ad5 = *(byte *)CONCAT11(param_1,uVar2) & 0x1f;
  puVar3 = &DAT_EXTMEM_0ad5;
  bank0_954a();
  bank0_9675();
  DAT_EXTMEM_0ad6 = *puVar3;
  DAT_EXTMEM_0ad7 = puVar3[1];
  if (BANK0_R5 == '\0') {
    if (DAT_EXTMEM_0af6 == '\x01') {
      return;
    }
    bank0_9632();
  }
  else {
    if (DAT_EXTMEM_0ae8 == 0) {
      if (DAT_EXTMEM_0ad5 == 2) {
        bank0_9d4b(0x92,0x25,0);
        bank0_dd58();
      }
      else if (DAT_EXTMEM_0ad5 == 3) {
        bank0_9d59(0xa2,0x25);
        bank0_d7c6();
      }
      else if (DAT_EXTMEM_0ad5 == 4) {
        bank0_9d59(0xb3,0x25);
        bank0_b8ef(DAT_EXTMEM_0ad3);
      }
      else if (DAT_EXTMEM_0ad5 == 5) {
        bank0_c908(DAT_EXTMEM_0ad3,DAT_EXTMEM_0ad6,DAT_EXTMEM_0ad7);
      }
      else if (DAT_EXTMEM_0ad5 == 6) {
        bank0_e8a4();
      }
      else if (DAT_EXTMEM_0ad5 == 1) {
        bank0_9d4b(0x84,0x25,0);
        bank0_a9c5();
      }
      sVar4 = -0x3378;
      bVar1 = DAT_EXTMEM_cc88;
      bank0_95f5(bVar1 & 0xf8 | 3);
      bank0_952c(0x50,sVar4 + 1);
      do {
        bVar1 = DAT_EXTMEM_cc89;
      } while ((bVar1 >> 1 & 1) == 0);
      bank0_961d();
      if (DAT_EXTMEM_0ad5 == 6) {
        return;
      }
      bVar1 = DAT_EXTMEM_e40f;
      if ((bVar1 & 1) == 1) {
        return;
      }
      bank0_e14d();
      if (DAT_EXTMEM_0ae5 == '\0') {
        return;
      }
      if (DAT_EXTMEM_0b60 == '\0') {
        common_54e9(0xc0,0x25,0xff);
        bank0_a3d7();
        return;
      }
      DAT_EXTMEM_0b60 = 0;
      return;
    }
    if (1 < DAT_EXTMEM_0ae8) {
      bank0_dc80(DAT_EXTMEM_0ae8 - 2);
      bank0_dfd9(2,1);
      DAT_EXTMEM_e424 = DAT_EXTMEM_0ad6;
      DAT_EXTMEM_e425 = DAT_EXTMEM_0ad7;
      DAT_EXTMEM_0af0 = 6;
      goto LAB_CODE_9c9c;
    }
    if (DAT_EXTMEM_0af6 == '\x01') {
      uVar2 = 4;
    }
    else {
      uVar2 = 0x10;
    }
    bank0_dc87(0,uVar2);
  }
  DAT_EXTMEM_0af0 = 2;
LAB_CODE_9c9c:
  bank0_e14d();
  return;
}



/* FUNCTION bank0_9d4b | CPU 0x9d4b | body 0x09d4b | file 0x09d4f
 */

undefined1 bank0_9d4b(void)

{
  common_54e9(0xff);
  return DAT_EXTMEM_0ad7;
}



/* FUNCTION bank0_9d59 | CPU 0x9d59 | body 0x09d59 | file 0x09d5d
 */

undefined1 bank0_9d59(void)

{
  common_54e9(0xff);
  return DAT_EXTMEM_0ad7;
}



/* FUNCTION bank0_9d67 | CPU 0x9d67 | body 0x09d67 | file 0x09d6b
 */

void bank0_9d67(undefined1 param_1)

{
  bool bVar1;
  byte bVar2;
  undefined1 uVar3;
  byte *pbVar4;
  byte *pbVar5;
  undefined1 *puVar6;
  undefined *puVar7;
  
  uVar3 = bank0_9534();
  bVar2 = (*(byte *)(CONCAT11(param_1,uVar3) + 1) & 0x20) >> 5;
  bank0_9686(uVar3);
  bank0_9624(&UNK_CODE_0ad5);
  uVar3 = bank0_954a();
  bank0_95c0(uVar3);
  pbVar4 = &DAT_EXTMEM_0ad4;
  bank0_96d9();
  DAT_EXTMEM_0aea = *pbVar4 & 1;
  pbVar4 = &DAT_EXTMEM_0aec;
  bank0_9674(DAT_EXTMEM_0aec,DAT_EXTMEM_0aeb);
  pbVar5 = &DAT_EXTMEM_0ad3;
  bank0_96d9((*pbVar4 & 6) >> 1);
  DAT_EXTMEM_0af7 = (*pbVar5 & 0x18) >> 3;
  pbVar4 = &DAT_EXTMEM_0af7;
  bank0_954a();
  bank0_9674();
  puVar6 = &DAT_EXTMEM_0af8;
  bank0_96d9(*pbVar4 & 0xe0);
  DAT_EXTMEM_0ad6 = (puVar6[1] & 0x70) >> 4;
  bank0_e86b(puVar6[1] & 0x70);
  bank0_e655();
  puVar7 = &UNK_CODE_0a29;
  if ((DAT_EXTMEM_0a29 & 3) == 0) {
    bank0_9632();
    bank0_96fe();
  }
  else {
    if ((DAT_EXTMEM_0af8 == '\0') && (-1 < (DAT_EXTMEM_0ad6 == 0) << 7)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
    if (2 < DAT_EXTMEM_0ad6 || bVar1) {
      bank0_dc87(0,4);
      goto LAB_CODE_9e91;
    }
    if ((DAT_EXTMEM_0ad6 == 2) && (DAT_EXTMEM_0ae8 == '\0')) {
      bank0_dc87(0,3);
      if (bVar2 == 0) goto LAB_CODE_9e91;
      DAT_EXTMEM_0ae7 = 1;
      common_54e9(0x21,0x25,0xff,BANK0_R4);
      puVar7 = &DAT_EXTMEM_0ae6;
    }
    else {
      bank0_9632();
      puVar7 = &DAT_EXTMEM_0ad6;
      if (DAT_EXTMEM_0ad6 == 1) {
        bank0_9eb3(0x2f,0x25,0xff);
      }
      else {
        puVar7 = &UNK_CODE_0ad6;
        if (DAT_EXTMEM_0ad6 == 0) {
          uVar3 = bank0_9eb3(0x3f,0x25);
          *puVar7 = uVar3;
          goto LAB_CODE_9e91;
        }
        common_54e9(0x4f,0x25,0xff);
        bank0_96fe();
      }
    }
  }
  *puVar7 = 1;
LAB_CODE_9e91:
  bank0_95b2();
  bank0_e14d();
  if (DAT_EXTMEM_0ae6 != '\0') {
    common_54e9(0x66,0x25,0xff);
    if (DAT_EXTMEM_0b60 != '\0') {
      DAT_EXTMEM_0b60 = 0;
      return;
    }
    bank0_a3d7();
  }
  return;
}



/* FUNCTION bank0_9eb3 | CPU 0x9eb3 | body 0x09eb3 | file 0x09eb7
 */

void bank0_9eb3(void)

{
  common_54e9();
  DAT_EXTMEM_0a2a = 4;
  return;
}



/* FUNCTION bank0_9ec0 | CPU 0x9ec0 | body 0x09ec0 | file 0x09ec4
 */

void bank0_9ec0(void)

{
  byte bVar1;
  char cVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  undefined2 uVar5;
  
  if (DAT_EXTMEM_0b16 == '\x02') {
    bank0_disable_e4fb();
    common_55aa();
    bank0_e0fd();
    if (DAT_EXTMEM_0b19 == 2) {
      DAT_EXTMEM_91c6 = 2;
      return;
    }
    if (DAT_EXTMEM_0b19 == 3) {
      bVar1 = DAT_EXTMEM_e742;
      DAT_EXTMEM_e742 = bVar1 & 0xf7 | 8;
      DAT_EXTMEM_91c6 = 4;
      return;
    }
    if (DAT_EXTMEM_0b19 == 4) {
      DAT_EXTMEM_91c6 = 8;
      bVar1 = 0;
      do {
        puVar4 = &DAT_EXTMEM_5e3b;
        uVar3 = (&DAT_CODE_5e3b)[bVar1];
        bank0_a6dd(bVar1);
        *puVar4 = uVar3;
        bVar1 = bVar1 + 1;
      } while (bVar1 != 0x37);
      DAT_EXTMEM_91c4 = 0;
      DAT_EXTMEM_91c5 = 0x34;
      return;
    }
    if (DAT_EXTMEM_0b19 == 1) {
      DAT_EXTMEM_91c6 = 1;
      return;
    }
    return;
  }
  if (DAT_EXTMEM_0b16 == '0') {
    cVar2 = DAT_EXTMEM_9090;
    if (-1 < cVar2) {
      return;
    }
    uVar5 = 0x92c8;
  }
  else if (DAT_EXTMEM_0b16 == '1') {
    cVar2 = DAT_EXTMEM_9090;
    if (-1 < cVar2) {
      return;
    }
    bVar1 = DAT_EXTMEM_92c8;
    DAT_EXTMEM_92c8 = bVar1 & 0xfd | 2;
    if (DAT_EXTMEM_0b2a != '\0') {
      return;
    }
    bVar1 = DAT_EXTMEM_9000;
    if ((bVar1 & 1) == 0) {
      bVar1 = DAT_EXTMEM_9101;
      if ((bVar1 >> 6 & 1) == 1) {
        return;
      }
      if (DAT_INTMEM_6a != '\0') {
        return;
      }
      uVar5 = 0x92c4;
    }
    else {
      bVar1 = DAT_EXTMEM_c471;
      if ((bVar1 & 1) == 1) {
        return;
      }
      if (DAT_EXTMEM_000a != '\0') {
        return;
      }
      uVar5 = 0x92c4;
    }
  }
  else {
    if (DAT_EXTMEM_0b16 == '2') {
      cVar2 = DAT_EXTMEM_9090;
      if (cVar2 < '\0') {
        return;
      }
      return;
    }
    if (DAT_EXTMEM_0b16 != '\0') {
      return;
    }
    cVar2 = bank0_a6b7();
    if (cVar2 != '\x02') {
      cVar2 = bank0_a6b7();
      if (cVar2 != '\x01') {
        return;
      }
      cVar2 = DAT_EXTMEM_9090;
      if (-1 < cVar2) {
        return;
      }
      if ((DAT_EXTMEM_0b19 >> 1 & 1) == 1) {
        DAT_EXTMEM_0b11 = 1;
        return;
      }
      return;
    }
    if (DAT_EXTMEM_0b18 == '\x04') {
      uVar5 = 0x905f;
    }
    else if (DAT_EXTMEM_0b18 == -0x7f) {
      uVar5 = 0x9006;
    }
    else {
      if (DAT_EXTMEM_0b18 != -0x7d) {
        if (DAT_EXTMEM_0b18 == '\x02') {
          bVar1 = DAT_EXTMEM_9006;
          DAT_EXTMEM_9006 = bVar1 & 0x7f | 0x80;
          return;
        }
        return;
      }
      uVar5 = 0x905d;
    }
  }
  bank0_a6e5(uVar5);
  return;
}



