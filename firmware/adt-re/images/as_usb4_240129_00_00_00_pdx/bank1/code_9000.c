/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank1_926c | CPU 0x926c | body 0x111d7 | file 0x111db
 */

void bank1_926c(char param_1)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = common_0c0b(0x85);
  common_0c29(bVar2 & 0xfb | 4);
  cVar1 = '4';
  bVar2 = common_0c0b(0x34,param_1 + '\x01');
  common_0c29(bVar2 & 0xf0 | 7);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xf0 | 0xd);
  bVar2 = common_0c0b(0x26);
  common_0c29(bVar2 & 0xf0 | 10);
  bVar2 = common_0c0b(0x36);
  common_0c29(bVar2 & 0xf0 | 7);
  bVar2 = common_0c0b(6);
  common_0c29(bVar2 & 0xf | 0x70);
  bVar2 = common_0c0b(0x16);
  common_0c29(bVar2 & 0xf | 0x70);
  bVar2 = common_0c0b(0x26);
  common_0c29(bVar2 & 0xf | 0x70);
  cVar1 = '6';
  bVar2 = common_0c0b(0x36);
  common_0c29(bVar2 & 0xf | 0x70);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xe0 | 0xf);
  bVar2 = common_0c0b(0x46);
  common_0c29(bVar2 & 0xf7);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xef);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xdf);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xbf);
  bVar2 = common_0c0b(0x1d);
  common_0c29(bVar2 & 0xf0);
  bVar2 = common_0c0b(0x2d);
  common_0c29(bVar2 & 0xf0);
  bVar2 = common_0c0b(0x3d);
  common_0c29(bVar2 & 0xf0 | 10);
  bVar2 = common_0c0b(0x1a);
  common_0c29(bVar2 & 0xf0 | 4);
  bVar2 = common_0c0b(0x2a);
  common_0c29(bVar2 & 0xf0 | 0xf);
  bVar2 = common_0c0b(0x3a);
  common_0c29(bVar2 & 0xf0 | 0xd);
  bVar2 = common_0c0b(0x1b);
  common_0c29(bVar2 & 0xc0 | 10);
  bVar2 = common_0c0b(0x3b);
  common_0c29(bVar2 & 0xc0 | 0xf);
  bVar2 = common_0c0b(0xc);
  common_0c29(bVar2 & 0xf8 | 7);
  bVar2 = common_0c0b(0x1c);
  common_0c29(bVar2 & 0xf8 | 7);
  bVar2 = common_0c0b(2);
  common_0c29(bVar2 & 0x1f | 0xe0);
  bVar2 = common_0c0b(0x22);
  common_0c29(bVar2 & 0x1f | 0x20);
  bVar2 = common_0c0b(0x32);
  common_0c29(bVar2 & 0x1f | 0x20);
  bVar2 = common_0c0b(0x6c);
  common_0c29(bVar2 & 0xf1 | 0xc);
  common_0c0b();
  return;
}



/* FUNCTION bank1_9279 | CPU 0x9279 | body 0x111e4 | file 0x111e8
 */

void bank1_9279(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = '4';
  bVar2 = common_0c0b(0x34);
  common_0c29(bVar2 & 0xf0 | 7);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xf0 | 0xd);
  bVar2 = common_0c0b(0x26);
  common_0c29(bVar2 & 0xf0 | 10);
  bVar2 = common_0c0b(0x36);
  common_0c29(bVar2 & 0xf0 | 7);
  bVar2 = common_0c0b(6);
  common_0c29(bVar2 & 0xf | 0x70);
  bVar2 = common_0c0b(0x16);
  common_0c29(bVar2 & 0xf | 0x70);
  bVar2 = common_0c0b(0x26);
  common_0c29(bVar2 & 0xf | 0x70);
  cVar1 = '6';
  bVar2 = common_0c0b(0x36);
  common_0c29(bVar2 & 0xf | 0x70);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xe0 | 0xf);
  bVar2 = common_0c0b(0x46);
  common_0c29(bVar2 & 0xf7);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xef);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xdf);
  bVar2 = common_0c0b();
  common_0c29(bVar2 & 0xbf);
  bVar2 = common_0c0b(0x1d);
  common_0c29(bVar2 & 0xf0);
  bVar2 = common_0c0b(0x2d);
  common_0c29(bVar2 & 0xf0);
  bVar2 = common_0c0b(0x3d);
  common_0c29(bVar2 & 0xf0 | 10);
  bVar2 = common_0c0b(0x1a);
  common_0c29(bVar2 & 0xf0 | 4);
  bVar2 = common_0c0b(0x2a);
  common_0c29(bVar2 & 0xf0 | 0xf);
  bVar2 = common_0c0b(0x3a);
  common_0c29(bVar2 & 0xf0 | 0xd);
  bVar2 = common_0c0b(0x1b);
  common_0c29(bVar2 & 0xc0 | 10);
  bVar2 = common_0c0b(0x3b);
  common_0c29(bVar2 & 0xc0 | 0xf);
  bVar2 = common_0c0b(0xc);
  common_0c29(bVar2 & 0xf8 | 7);
  bVar2 = common_0c0b(0x1c);
  common_0c29(bVar2 & 0xf8 | 7);
  bVar2 = common_0c0b(2);
  common_0c29(bVar2 & 0x1f | 0xe0);
  bVar2 = common_0c0b(0x22);
  common_0c29(bVar2 & 0x1f | 0x20);
  bVar2 = common_0c0b(0x32);
  common_0c29(bVar2 & 0x1f | 0x20);
  bVar2 = common_0c0b(0x6c);
  common_0c29(bVar2 & 0xf1 | 0xc);
  common_0c0b();
  return;
}



/* FUNCTION bank1_93a4 | CPU 0x93a4 | body 0x1130f | file 0x11313
 */

void bank1_93a4(byte param_1)

{
  common_0c29(param_1 | 0xc);
  common_0c0b();
  return;
}



/* FUNCTION bank1_93a6 | CPU 0x93a6 | body 0x11311 | file 0x11315
 */

void bank1_93a6(void)

{
  common_0c29();
  common_0c0b();
  return;
}



/* FUNCTION bank1_93ac | CPU 0x93ac | body 0x11317 | file 0x1131b
 */

void bank1_93ac(char param_1)

{
  char cVar1;
  byte bVar2;
  
  bVar2 = common_0c0b(7);
  common_0c29(bVar2 & 0x1f | 0x40);
  bVar2 = common_0c0b(0xd);
  common_0c29(bVar2 & 0xf0 | 8);
  cVar1 = '\n';
  bVar2 = common_0c0b(10);
  common_0c29(bVar2 & 0xf0 | 0xf);
  bVar2 = common_0c0b(cVar1 + '\x01');
  common_0c29(bVar2 & 0xc0 | 0x1e);
  bVar2 = common_0c0b(0x1b);
  common_0c29(bVar2 & 0xc0 | 0x1a);
  bVar2 = common_0c0b(0x12);
  common_0c29(bVar2 & 0x1f | 0xc0);
  bVar2 = common_0c0b(0x1a);
  common_0c29(bVar2 & 0xf0 | 0xf);
  bVar2 = common_0c0b(7,param_1 + '\x01');
  common_0c29(bVar2 & 0x1f | 0x40);
  bVar2 = common_0c0b(0xd);
  common_0c29(bVar2 & 0xf0 | 8);
  cVar1 = '\n';
  bVar2 = common_0c0b(10);
  common_0c29(bVar2 & 0xf0 | 0xf);
  common_0c0b(cVar1 + '\x01');
  return;
}



/* FUNCTION bank1_9421 | CPU 0x9421 | body 0x1138c | file 0x11390
 */

void bank1_9421(char param_1)

{
  common_0c29();
  common_0c0b(param_1 + '\x01');
  return;
}



/* FUNCTION bank1_9428 | CPU 0x9428 | body 0x11393 | file 0x11397
 */

void bank1_9428(char param_1)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x40);
  common_0c29(bVar1 & 0xf7);
  bVar1 = common_0c0b(1);
  common_0c29(bVar1 & 0xe0 | 0x1c);
  bVar1 = common_0c0b(0x11);
  common_0c29(bVar1 & 0xe0 | 0x1c);
  bVar1 = common_0c0b(0x21);
  common_0c29(bVar1 & 0xe0 | 0x10);
  bVar1 = common_0c0b(0x31);
  common_0c29(bVar1 & 0xe0 | 0x10);
  bVar1 = common_0c0b(0x40,param_1 + '\x01');
  common_0c29(bVar1 & 0xf7);
  bVar1 = common_0c0b(1);
  common_0c29(bVar1 & 0xe0 | 0x1c);
  bVar1 = common_0c0b(0x11);
  common_0c29(bVar1 & 0xe0 | 0x1c);
  bVar1 = common_0c0b(0x21);
  common_0c29(bVar1 & 0xe0 | 0x10);
  bVar1 = common_0c0b(0x31);
  common_0c29(bVar1 & 0xe0 | 0x10);
  return;
}



/* FUNCTION bank1_949d | CPU 0x949d | body 0x11408 | file 0x1140c
 */

void bank1_949d(char param_1)

{
  char cVar1;
  
  cVar1 = -0x5f;
  common_0c29(0xfc,0xa1);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xe8,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xfc,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xbf,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(200,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xfc,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(8,cVar1);
  common_0c29(0xbc,cVar1 + '\x01');
  cVar1 = -0x5f;
  common_0c29(0xfc,0xa1,param_1 + '\x01');
  cVar1 = cVar1 + '\x01';
  common_0c29(0xe8,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xfc,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(0xbf,cVar1);
  cVar1 = cVar1 + '\x01';
  common_0c29(200,cVar1);
  common_0c29(0xfc,cVar1 + '\x01');
  return;
}



/* FUNCTION bank1_9506 | CPU 0x9506 | body 0x11471 | file 0x11475
 */

void bank1_9506(char param_1)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0xd);
  common_0c29(bVar1 & 0xef | 0x10);
  bVar1 = common_0c0b(0x1d);
  common_0c29(bVar1 & 0xef | 0x10);
  bVar1 = common_0c0b(0x2d);
  common_0c29(bVar1 & 0xef | 0x10);
  bVar1 = common_0c0b(0x3d);
  common_0c29(bVar1 & 0xef | 0x10);
  bVar1 = common_0c0b(0xd,param_1 + '\x01');
  common_0c29(bVar1 & 0xef | 0x10);
  bVar1 = common_0c0b(0x1d);
  common_0c29(bVar1 & 0xef | 0x10);
  bVar1 = common_0c0b(0x2d);
  common_0c29(bVar1 & 0xef | 0x10);
  return;
}



/* FUNCTION bank1_9551 | CPU 0x9551 | body 0x114bc | file 0x114c0
 */

void bank1_9551(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xef | 0x10);
  return;
}



/* FUNCTION bank1_955b | CPU 0x955b | body 0x114c6 | file 0x114ca
 */

void bank1_955b(byte param_1)

{
  byte bVar1;
  
  common_0c29(param_1 & 0xe0 | 8);
  bVar1 = common_0c0b(7);
  common_0c29(bVar1 & 0x1f | 0xe0);
  bVar1 = common_0c0b(0x17);
  common_0c29(bVar1 & 0x1f | 0xe0);
  bVar1 = common_0c0b(0x27);
  common_0c29(bVar1 & 0x1f | 0xe0);
  bVar1 = common_0c0b(0x37);
  common_0c29(bVar1 & 0x1f | 0x40);
  bVar1 = common_0c0b(0x12);
  common_0c29(bVar1 & 0x1f | 0xa0);
  bVar1 = common_0c0b(0x2c);
  common_0c29(bVar1 & 0xf8 | 7);
  return;
}



/* FUNCTION bank1_95aa | CPU 0x95aa | body 0x11515 | file 0x11519
 */

void bank1_95aa(byte param_1)

{
  byte bVar1;
  
  common_0c29(param_1 & 0xe0);
  bVar1 = common_0c0b(10);
  common_0c29(bVar1 | 0x11);
  bVar1 = common_0c0b(0x42);
  common_0c29(bVar1 | 3);
  bVar1 = common_0c0b(5);
  common_0c29(bVar1 & 0xf9 | 2);
  return;
}



/* FUNCTION bank1_95cf | CPU 0x95cf | body 0x1153a | file 0x1153e
 */

byte bank1_95cf(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0);
  common_0c29(bVar1 & 0x3f | 0xc0);
  bVar1 = common_0c0b(4);
  common_0c29(bVar1 | 1);
  bVar1 = common_0c0b(6);
  return bVar1 & 0xf | 0x40;
}



/* FUNCTION bank1_95ef | CPU 0x95ef | body 0x1155a | file 0x1155e
 */

byte bank1_95ef(byte param_1,char param_2)

{
  byte bVar1;
  
  common_0c29(param_1 & 0x7f);
  bVar1 = common_0c0b(0x67);
  common_0c29(bVar1 & 0x3f | 0xc0);
  bVar1 = common_0c0b(100,param_2 + '\x01');
  common_0c29(bVar1 & 0xf3 | 0xc);
  bVar1 = common_0c0b(0xbf);
  return bVar1 & 0xbf;
}



/* FUNCTION bank1_9601 | CPU 0x9601 | body 0x1156c | file 0x11570
 */

byte bank1_9601(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(100);
  common_0c29(bVar1 & 0xf3 | 0xc);
  bVar1 = common_0c0b(0xbf);
  return bVar1 & 0xbf;
}



/* FUNCTION bank1_9615 | CPU 0x9615 | body 0x11580 | file 0x11584
 */

void bank1_9615(byte param_1)

{
  byte bVar1;
  
  common_0c29(param_1 & 0xc0 | 0x1e);
  bVar1 = common_0c0b(0x1b);
  common_0c29(bVar1 & 0xc0 | 0x1a);
  bVar1 = common_0c0b(0x12);
  common_0c29(bVar1 & 0x1f | 0xc0);
  bVar1 = common_0c0b(0x1a);
  common_0c29(bVar1 & 0xf0 | 0xf);
  return;
}



/* FUNCTION bank1_9640 | CPU 0x9640 | body 0x115ab | file 0x115af
 */

byte bank1_9640(byte param_1)

{
  byte bVar1;
  
  common_0c29(param_1 & 0x80 | 1);
  bVar1 = common_0c0b(0x59);
  return bVar1 & 3 | 0x40;
}



/* FUNCTION bank1_9651 | CPU 0x9651 | body 0x115bc | file 0x115c0
 */

void bank1_9651(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x26);
  common_0c29(bVar1 & 0xe0 | 0x11);
  return;
}



/* FUNCTION bank1_965d | CPU 0x965d | body 0x115c8 | file 0x115cc
 */

byte bank1_965d(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x87);
  return bVar1 & 0xe0 | 0x10;
}



/* FUNCTION bank1_9667 | CPU 0x9667 | body 0x115d2 | file 0x115d6
 */

byte bank1_9667(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x9b);
  return bVar1 & 0xcf | 0x10;
}



/* FUNCTION bank1_9671 | CPU 0x9671 | body 0x115dc | file 0x115e0
 */

byte bank1_9671(byte param_1,char param_2)

{
  byte bVar1;
  
  common_0c29(param_1 | 0x16);
  bVar1 = common_0c0b(param_2 + '\x01');
  return bVar1 & 0xc0;
}



/* FUNCTION bank1_9673 | CPU 0x9673 | body 0x115de | file 0x115e2
 */

byte bank1_9673(char param_1)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(param_1 + '\x01');
  return bVar1 & 0xc0;
}



/* FUNCTION bank1_967d | CPU 0x967d | body 0x115e8 | file 0x115ec
 */

void bank1_967d(byte param_1)

{
  common_0c29(param_1 & 0x8f | 0x60);
  return;
}



/* FUNCTION bank1_9684 | CPU 0x9684 | body 0x115ef | file 0x115f3
 */

byte bank1_9684(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x20);
  return bVar1 & 0xf0;
}



/* FUNCTION bank1_968c | CPU 0x968c | body 0x115f7 | file 0x115fb
 */

void bank1_968c(byte param_1)

{
  common_0c29(param_1 & 0xf | 0xc0);
  return;
}



/* FUNCTION bank1_9693 | CPU 0x9693 | body 0x115fe | file 0x11602
 */

void bank1_9693(byte param_1)

{
  common_0c29(param_1 & 0x7f | 0x80);
  return;
}



/* FUNCTION bank1_969a | CPU 0x969a | body 0x11605 | file 0x11609
 */

void bank1_969a(void)

{
  common_0c0b(0,2);
  return;
}



/* FUNCTION bank1_96a1 | CPU 0x96a1 | body 0x1160c | file 0x11610
 */

void bank1_96a1(void)

{
  common_0c0b(1,2);
  return;
}



/* FUNCTION bank1_96a8 | CPU 0x96a8 | body 0x11613 | file 0x11617
 */

void bank1_96a8(void)

{
  common_0c0b(0x65,0x28,2);
  return;
}



/* FUNCTION bank1_96aa | CPU 0x96aa | body 0x11615 | file 0x11619
 */

void bank1_96aa(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_96b1 | CPU 0x96b1 | body 0x1161c | file 0x11620
 */

void bank1_96b1(void)

{
  common_0c0b(0xc,0x28,2);
  return;
}



/* FUNCTION bank1_96b3 | CPU 0x96b3 | body 0x1161e | file 0x11622
 */

void bank1_96b3(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_96ba | CPU 0x96ba | body 0x11625 | file 0x11629
 */

undefined1 bank1_96ba(void)

{
  return *(undefined1 *)CONCAT11(8,DAT_INTMEM_21 + '\x1c');
}



/* FUNCTION bank1_96c3 | CPU 0x96c3 | body 0x1162e | file 0x11632
 */

undefined1 bank1_96c3(undefined1 param_1)

{
  return *(undefined1 *)CONCAT11(8,param_1);
}



/* FUNCTION bank1_96c5 | CPU 0x96c5 | body 0x11630 | file 0x11634
 */

undefined1 bank1_96c5(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\b' - (in_PSW >> 7),param_1);
}



/* FUNCTION bank1_96ce | CPU 0x96ce | body 0x11639 | file 0x1163d
 */

void bank1_96ce(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xef);
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xdf);
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xbf);
  common_0c0b();
  return;
}



/* FUNCTION bank1_96d3 | CPU 0x96d3 | body 0x1163e | file 0x11642
 */

void bank1_96d3(void)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xdf);
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xbf);
  common_0c0b();
  return;
}



/* FUNCTION bank1_96db | CPU 0x96db | body 0x11646 | file 0x1164a
 */

void bank1_96db(void)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xbf);
  common_0c0b();
  return;
}



/* FUNCTION bank1_96de | CPU 0x96de | body 0x11649 | file 0x1164d
 */

void bank1_96de(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xbf);
  common_0c0b();
  return;
}



/* FUNCTION bank1_96e3 | CPU 0x96e3 | body 0x1164e | file 0x11652
 */

void bank1_96e3(void)

{
  common_0c29();
  common_0c0b();
  return;
}



/* FUNCTION bank1_96e9 | CPU 0x96e9 | body 0x11654 | file 0x11658
 */

void bank1_96e9(void)

{
  common_0c0b(0x66,0x28,2);
  return;
}



/* FUNCTION bank1_96eb | CPU 0x96eb | body 0x11656 | file 0x1165a
 */

void bank1_96eb(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_96f2 | CPU 0x96f2 | body 0x1165d | file 0x11661
 */

char bank1_96f2(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return '\a' - (((0x85 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_96f3 | CPU 0x96f3 | body 0x1165e | file 0x11662
 */

char bank1_96f3(void)

{
  return '\a' - (((0x85 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_96f5 | CPU 0x96f5 | body 0x11660 | file 0x11664
 */

char bank1_96f5(byte param_1)

{
  return '\a' - ((CARRY1(param_1,DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_96ff | CPU 0x96ff | body 0x1166a | file 0x1166e
 */

void bank1_96ff(void)

{
  common_0c0b(0x9e,0x28,2);
  return;
}



/* FUNCTION bank1_9701 | CPU 0x9701 | body 0x1166c | file 0x11670
 */

void bank1_9701(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_9708 | CPU 0x9708 | body 0x11673 | file 0x11677
 */

void bank1_9708(void)

{
  common_0c0b(0x26,0x28,2);
  return;
}



/* FUNCTION bank1_970a | CPU 0x970a | body 0x11675 | file 0x11679
 */

void bank1_970a(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_9711 | CPU 0x9711 | body 0x1167c | file 0x11680
 */

void bank1_9711(void)

{
  common_0c29(0x2c,0x28,2);
  return;
}



/* FUNCTION bank1_9713 | CPU 0x9713 | body 0x1167e | file 0x11682
 */

void bank1_9713(void)

{
  common_0c29(0x28,2);
  return;
}



/* FUNCTION bank1_971a | CPU 0x971a | body 0x11685 | file 0x11689
 */

void bank1_971a(void)

{
  byte bVar1;
  
  common_0c29(0x15,0x28,2);
  bVar1 = common_0c0b(0xc);
  common_0c29(bVar1 & 0x80 | 3);
  return;
}



/* FUNCTION bank1_9720 | CPU 0x9720 | body 0x1168b | file 0x1168f
 */

void bank1_9720(void)

{
  byte bVar1;
  
  common_0c29();
  bVar1 = common_0c0b(0xc);
  common_0c29(bVar1 & 0x80 | 3);
  return;
}



/* FUNCTION bank1_9728 | CPU 0x9728 | body 0x11693 | file 0x11697
 */

void bank1_9728(byte param_1)

{
  common_0c29(param_1 & 0x80 | 3);
  return;
}



/* FUNCTION bank1_9732 | CPU 0x9732 | body 0x1169d | file 0x116a1
 */

void bank1_9732(void)

{
  common_0c0b(0xa0,0x28,2);
  return;
}



/* FUNCTION bank1_9734 | CPU 0x9734 | body 0x1169f | file 0x116a3
 */

void bank1_9734(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_973b | CPU 0x973b | body 0x116a6 | file 0x116aa
 */

void bank1_973b(void)

{
  common_0c0b(0xa1,0x28,2);
  return;
}



/* FUNCTION bank1_973d | CPU 0x973d | body 0x116a8 | file 0x116ac
 */

void bank1_973d(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_9744 | CPU 0x9744 | body 0x116af | file 0x116b3
 */

void bank1_9744(void)

{
  common_0c29(0x5a,0x28,2);
  return;
}



/* FUNCTION bank1_9746 | CPU 0x9746 | body 0x116b1 | file 0x116b5
 */

void bank1_9746(void)

{
  common_0c29(0x28,2);
  return;
}



/* FUNCTION bank1_974d | CPU 0x974d | body 0x116b8 | file 0x116bc
 */

char bank1_974d(void)

{
  return '\a' - (((0x83 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_9759 | CPU 0x9759 | body 0x116c4 | file 0x116c8
 */

void bank1_9759(void)

{
  common_0c29(2,0xd8,0x28);
  return;
}



/* FUNCTION bank1_975b | CPU 0x975b | body 0x116c6 | file 0x116ca
 */

void bank1_975b(void)

{
  common_0c29(2,0x28);
  return;
}



/* FUNCTION bank1_9762 | CPU 0x9762 | body 0x116cd | file 0x116d1
 */

void bank1_9762(void)

{
  common_0c29(0x10,0x28,2);
  common_0c29(0x20);
  common_0c29(0x40);
  common_0c29(8);
  return;
}



/* FUNCTION bank1_9766 | CPU 0x9766 | body 0x116d1 | file 0x116d5
 */

void bank1_9766(void)

{
  common_0c29(0x10);
  common_0c29(0x20);
  common_0c29(0x40);
  common_0c29(8);
  return;
}



/* FUNCTION bank1_9772 | CPU 0x9772 | body 0x116dd | file 0x116e1
 */

void bank1_9772(void)

{
  common_0c29();
  common_0c29(8);
  return;
}



/* FUNCTION bank1_977a | CPU 0x977a | body 0x116e5 | file 0x116e9
 */

void bank1_977a(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  common_0c0b(5,0x28,2);
  return;
}



/* FUNCTION bank1_977d | CPU 0x977d | body 0x116e8 | file 0x116ec
 */

void bank1_977d(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_9784 | CPU 0x9784 | body 0x116ef | file 0x116f3
 */

void bank1_9784(void)

{
  common_0c0b(0,1,2);
  return;
}



/* FUNCTION bank1_9786 | CPU 0x9786 | body 0x116f1 | file 0x116f5
 */

void bank1_9786(void)

{
  common_0c0b(1,2);
  return;
}



/* FUNCTION bank1_978d | CPU 0x978d | body 0x116f8 | file 0x116fc
 */

void bank1_978d(void)

{
  common_0c0b(0x2d,0x28,2);
  return;
}



/* FUNCTION bank1_978f | CPU 0x978f | body 0x116fa | file 0x116fe
 */

void bank1_978f(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_9796 | CPU 0x9796 | body 0x11701 | file 0x11705
 */

undefined1 bank1_9796(void)

{
  return *(undefined1 *)CONCAT11('\a' - (((0xec < DAT_INTMEM_50) << 7) >> 7),DAT_INTMEM_50 + 0x13);
}



/* FUNCTION bank1_979a | CPU 0x979a | body 0x11705 | file 0x11709
 */

undefined1 bank1_979a(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\a' - (in_PSW >> 7),param_1);
}



/* FUNCTION bank1_97a3 | CPU 0x97a3 | body 0x1170e | file 0x11712
 */

void bank1_97a3(void)

{
  common_0c29(1,0x2c,0x28);
  return;
}



/* FUNCTION bank1_97a5 | CPU 0x97a5 | body 0x11710 | file 0x11714
 */

void bank1_97a5(void)

{
  common_0c29(0x2c,0x28);
  return;
}



/* FUNCTION bank1_97ac | CPU 0x97ac | body 0x11717 | file 0x1171b
 */

void bank1_97ac(void)

{
  common_0c0b(100,0x28,2);
  return;
}



/* FUNCTION bank1_97ae | CPU 0x97ae | body 0x11719 | file 0x1171d
 */

void bank1_97ae(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_97b5 | CPU 0x97b5 | body 0x11720 | file 0x11724
 */

void bank1_97b5(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_e716;
  DAT_EXTMEM_e716 = bVar1 & 0xfc;
  bVar1 = DAT_EXTMEM_e716;
  DAT_EXTMEM_e716 = bVar1 & 0xfc | 3;
  return;
}



/* FUNCTION bank1_97bc | CPU 0x97bc | body 0x11727 | file 0x1172b
 */

void bank1_97bc(byte *param_1)

{
  *param_1 = *param_1 & 0xfc | 3;
  return;
}



/* FUNCTION bank1_97c3 | CPU 0x97c3 | body 0x1172e | file 0x11732
 */

undefined1 bank1_97c3(void)

{
  return 2;
}



/* FUNCTION bank1_97d7 | CPU 0x97d7 | body 0x11742 | file 0x11746
 */

char bank1_97d7(void)

{
  return '\a' - (((0x7f < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_97e3 | CPU 0x97e3 | body 0x1174e | file 0x11752
 */

char bank1_97e3(void)

{
  return '\a' - (((0x7d < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_97ef | CPU 0x97ef | body 0x1175a | file 0x1175e
 */

char bank1_97ef(void)

{
  return '\a' - (((0x72U < (byte)(DAT_INTMEM_21 * '\x02')) << 7) >> 7);
}



/* FUNCTION bank1_97fd | CPU 0x97fd | body 0x11768 | file 0x1176c
 */

void bank1_97fd(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(1);
  common_0c29(bVar1 & 0xfe | 1);
  return;
}



/* FUNCTION bank1_97ff | CPU 0x97ff | body 0x1176a | file 0x1176e
 */

void bank1_97ff(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xfe | 1);
  return;
}



/* FUNCTION bank1_9802 | CPU 0x9802 | body 0x1176d | file 0x11771
 */

void bank1_9802(byte param_1)

{
  common_0c29(param_1 & 0xfe | 1);
  return;
}



/* FUNCTION bank1_9809 | CPU 0x9809 | body 0x11774 | file 0x11778
 */

void bank1_9809(void)

{
  UNK_EXTMEM_ccd9 = 4;
  UNK_EXTMEM_ccd9 = 2;
  return;
}



/* FUNCTION bank1_980c | CPU 0x980c | body 0x11777 | file 0x1177b
 */

void bank1_980c(undefined1 *param_1)

{
  *param_1 = 4;
  *param_1 = 2;
  return;
}



/* FUNCTION bank1_9813 | CPU 0x9813 | body 0x1177e | file 0x11782
 */

void bank1_9813(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xfd | 2);
  return;
}



/* FUNCTION bank1_9816 | CPU 0x9816 | body 0x11781 | file 0x11785
 */

void bank1_9816(byte param_1)

{
  common_0c29(param_1 & 0xfd | 2);
  return;
}



/* FUNCTION bank1_981d | CPU 0x981d | body 0x11788 | file 0x1178c
 */

char bank1_981d(byte param_1)

{
  return '\b' - (((0xfd < param_1) << 7) >> 7);
}



/* FUNCTION bank1_981f | CPU 0x981f | body 0x1178a | file 0x1178e
 */

char bank1_981f(void)

{
  char in_PSW;
  
  return '\b' - (in_PSW >> 7);
}



/* FUNCTION bank1_9827 | CPU 0x9827 | body 0x11792 | file 0x11796
 */

void bank1_9827(byte param_1)

{
  common_0c29(param_1 & 0x7f | 0x80);
  return;
}



/* FUNCTION bank1_982e | CPU 0x982e | body 0x11799 | file 0x1179d
 */

void bank1_982e(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_9835 | CPU 0x9835 | body 0x117a0 | file 0x117a4
 */

char bank1_9835(char param_1,byte param_2)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = DAT_EXTMEM_cce4;
  bVar2 = DAT_EXTMEM_cce5;
  return param_1 - (cVar1 - (((param_2 < bVar2) << 7) >> 7));
}



/* FUNCTION bank1_9845 | CPU 0x9845 | body 0x117b0 | file 0x117b4
 */

undefined1 bank1_9845(void)

{
  return *(undefined1 *)CONCAT11('\a' - (((0x65 < DAT_INTMEM_21) << 7) >> 7),DAT_INTMEM_21 + 0x9a);
}



/* FUNCTION bank1_9849 | CPU 0x9849 | body 0x117b4 | file 0x117b8
 */

undefined1 bank1_9849(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\a' - (in_PSW >> 7),param_1);
}



/* FUNCTION bank1_9852 | CPU 0x9852 | body 0x117bd | file 0x117c1
 */

void bank1_9852(void)

{
  common_0c29(0x28,2);
  return;
}



/* FUNCTION bank1_9859 | CPU 0x9859 | body 0x117c4 | file 0x117c8
 */

char bank1_9859(void)

{
  return '\a' - (((0x6eU < (byte)(DAT_INTMEM_21 * '\x02')) << 7) >> 7);
}



/* FUNCTION bank1_9867 | CPU 0x9867 | body 0x117d2 | file 0x117d6
 */

byte bank1_9867(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_cc37;
  return bVar1 & 0xfb;
}



/* FUNCTION bank1_986e | CPU 0x986e | body 0x117d9 | file 0x117dd
 */

byte bank1_986e(void)

{
  return DAT_EXTMEM_0819 & 2;
}



/* FUNCTION bank1_9875 | CPU 0x9875 | body 0x117e0 | file 0x117e4
 */

undefined1 bank1_9875(void)

{
  return *(undefined1 *)CONCAT11('\a' - (((99 < DAT_INTMEM_21) << 7) >> 7),DAT_INTMEM_21 + 0x9c);
}



/* FUNCTION bank1_9882 | CPU 0x9882 | body 0x117ed | file 0x117f1
 */

void bank1_9882(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0xd4);
  common_0c29(bVar1 & 0xdf | 0x20);
  return;
}



/* FUNCTION bank1_9887 | CPU 0x9887 | body 0x117f2 | file 0x117f6
 */

void bank1_9887(byte param_1)

{
  common_0c29(param_1 & 0xdf | 0x20);
  return;
}



/* FUNCTION bank1_988e | CPU 0x988e | body 0x117f9 | file 0x117fd
 */

void bank1_988e(void)

{
  DAT_EXTMEM_076f = 0;
  DAT_EXTMEM_0770 = 0;
  return;
}



/* FUNCTION bank1_9896 | CPU 0x9896 | body 0x11801 | file 0x11805
 */

undefined1 bank1_9896(void)

{
  return DAT_EXTMEM_0771;
}



/* FUNCTION bank1_989a | CPU 0x989a | body 0x11805 | file 0x11809
 */

void bank1_989a(void)

{
  return;
}



/* FUNCTION bank1_98a1 | CPU 0x98a1 | body 0x1180c | file 0x11810
 */

char bank1_98a1(void)

{
  return DAT_INTMEM_21 + '\x1c';
}



/* FUNCTION bank1_98a9 | CPU 0x98a9 | body 0x11814 | file 0x11818
 */

char bank1_98a9(void)

{
  return '\a' - (((0x81 < DAT_INTMEM_21) << 7) >> 7);
}



/* FUNCTION bank1_98b5 | CPU 0x98b5 | body 0x11820 | file 0x11824
 */

void bank1_98b5(void)

{
  common_0c0b(9,1,2);
  return;
}



/* FUNCTION bank1_98b7 | CPU 0x98b7 | body 0x11822 | file 0x11826
 */

void bank1_98b7(void)

{
  common_0c0b(9,1);
  return;
}



/* FUNCTION bank1_98be | CPU 0x98be | body 0x11829 | file 0x1182d
 */

char bank1_98be(byte *param_1)

{
  return '\t' - (((0x33 < *param_1) << 7) >> 7);
}



/* FUNCTION bank1_98c2 | CPU 0x98c2 | body 0x1182d | file 0x11831
 */

char bank1_98c2(void)

{
  char in_PSW;
  
  return '\t' - (in_PSW >> 7);
}



/* FUNCTION bank1_98ca | CPU 0x98ca | body 0x11835 | file 0x11839
 */

void bank1_98ca(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_98d1 | CPU 0x98d1 | body 0x1183c | file 0x11840
 */

void bank1_98d1(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xfe);
  return;
}



/* FUNCTION bank1_98d9 | CPU 0x98d9 | body 0x11844 | file 0x11848
 */

void bank1_98d9(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xf7);
  return;
}



/* FUNCTION bank1_98e1 | CPU 0x98e1 | body 0x1184c | file 0x11850
 */

void bank1_98e1(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0xfd);
  return;
}



/* FUNCTION bank1_98e9 | CPU 0x98e9 | body 0x11854 | file 0x11858
 */

undefined1 bank1_98e9(byte param_1,char param_2,byte param_3,undefined1 param_4)

{
  common_0c29(param_4,param_1 + param_3,param_2 + (')' - ((CARRY1(param_1,param_3) << 7) >> 7)));
  return DAT_EXTMEM_0ad1;
}



/* FUNCTION bank1_98f0 | CPU 0x98f0 | body 0x1185b | file 0x1185f
 */

undefined1 bank1_98f0(void)

{
  common_0c29();
  return DAT_EXTMEM_0ad1;
}



/* FUNCTION bank1_98f8 | CPU 0x98f8 | body 0x11863 | file 0x11867
 */

byte bank1_98f8(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ca70;
  DAT_EXTMEM_ca70 = bVar1 & 0xfc;
  bVar1 = DAT_EXTMEM_e780;
  return bVar1 & 0xf9;
}



/* FUNCTION bank1_98fe | CPU 0x98fe | body 0x11869 | file 0x1186d
 */

byte bank1_98fe(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_e780;
  return bVar1 & 0xf9;
}



/* FUNCTION bank1_9906 | CPU 0x9906 | body 0x11871 | file 0x11875
 */

void bank1_9906(undefined1 param_1,undefined1 param_2)

{
  DAT_EXTMEM_0779 = 0x10;
  bank1_ee4c();
  DAT_EXTMEM_0789 = param_1;
  DAT_EXTMEM_078a = param_2;
  return;
}



/* FUNCTION bank1_9918 | CPU 0x9918 | body 0x11883 | file 0x11887
 */

undefined1 bank1_9918(void)

{
  return 8;
}



/* FUNCTION bank1_991a | CPU 0x991a | body 0x11885 | file 0x11889
 */

char bank1_991a(void)

{
  char in_PSW;
  
  return '\b' - (in_PSW >> 7);
}



/* FUNCTION bank1_9922 | CPU 0x9922 | body 0x1188d | file 0x11891
 */

byte bank1_9922(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ca81;
  DAT_EXTMEM_ca81 = bVar1 & 0xfe;
  bVar1 = DAT_EXTMEM_ca06;
  return bVar1 & 0x1f;
}



/* FUNCTION bank1_9928 | CPU 0x9928 | body 0x11893 | file 0x11897
 */

byte bank1_9928(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_ca06;
  return bVar1 & 0x1f;
}



/* FUNCTION bank1_9930 | CPU 0x9930 | body 0x1189b | file 0x1189f
 */

undefined1 bank1_9930(undefined1 param_1,undefined1 *param_2,byte param_3)

{
  *param_2 = param_1;
  return *(undefined1 *)CONCAT11('\b' - (((0xfe < param_3) << 7) >> 7),param_3 + 1);
}



/* FUNCTION bank1_9934 | CPU 0x9934 | body 0x1189f | file 0x118a3
 */

undefined1 bank1_9934(undefined1 param_1)

{
  char in_PSW;
  
  return *(undefined1 *)CONCAT11('\b' - (in_PSW >> 7),param_1);
}



/* FUNCTION bank1_993d | CPU 0x993d | body 0x118a8 | file 0x118ac
 */

char bank1_993d(char param_1,byte *param_2,char param_3)

{
  common_0c29(*param_2 | param_1 << 7,param_3 + '\x01',*param_2,param_1);
  return param_1;
}



/* FUNCTION bank1_994e | CPU 0x994e | body 0x118b9 | file 0x118bd
 */

undefined1 bank1_994e(undefined1 *param_1,undefined1 param_2)

{
  DAT_EXTMEM_09ca = *param_1;
  DAT_EXTMEM_09cb = param_2;
  return 1;
}



/* FUNCTION bank1_995f | CPU 0x995f | body 0x118ca | file 0x118ce
 */

void bank1_995f(void)

{
  char cVar1;
  
  cVar1 = common_0c29(1);
  common_0c29(cVar1 + '\x01');
  return;
}



/* FUNCTION bank1_9968 | CPU 0x9968 | body 0x118d3 | file 0x118d7
 */

void bank1_9968(void)

{
  common_0c29(0x10);
  common_0c29(0x20);
  return;
}



/* FUNCTION bank1_996a | CPU 0x996a | body 0x118d5 | file 0x118d9
 */

void bank1_996a(void)

{
  common_0c29();
  common_0c29(0x20);
  return;
}



/* FUNCTION bank1_9972 | CPU 0x9972 | body 0x118dd | file 0x118e1
 */

byte bank1_9972(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  return bVar1 & 0xfe | 1;
}



/* FUNCTION bank1_997a | CPU 0x997a | body 0x118e5 | file 0x118e9
 */

void bank1_997a(void)

{
  DAT_EXTMEM_0adb = 0;
  return;
}



/* FUNCTION bank1_9980 | CPU 0x9980 | body 0x118eb | file 0x118ef
 */

void bank1_9980(undefined1 *param_1)

{
  *param_1 = 0;
  return;
}



/* FUNCTION bank1_9987 | CPU 0x9987 | body 0x118f2 | file 0x118f6
 */

undefined1 bank1_9987(undefined1 param_1)

{
  bank1_ed79();
  DAT_INTMEM_22 = param_1;
  return param_1;
}



/* FUNCTION bank1_998e | CPU 0x998e | body 0x118f9 | file 0x118fd
 */

undefined1 bank1_998e(void)

{
  return DAT_EXTMEM_0ad1;
}



/* FUNCTION bank1_9998 | CPU 0x9998 | body 0x11903 | file 0x11907
 */

void bank1_9998(undefined1 *param_1)

{
  common_0c29(*param_1,0,0x29,2);
  return;
}



/* FUNCTION bank1_999b | CPU 0x999b | body 0x11906 | file 0x1190a
 */

void bank1_999b(void)

{
  common_0c29(0x29,2);
  return;
}



/* FUNCTION bank1_99a2 | CPU 0x99a2 | body 0x1190d | file 0x11911
 */

void bank1_99a2(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(1,0x29,2);
  common_0c29(bVar1 & 0x80);
  return;
}



/* FUNCTION bank1_99b0 | CPU 0x99b0 | body 0x1191b | file 0x1191f
 */

undefined1 bank1_99b0(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return 0x1c;
}



/* FUNCTION bank1_99b1 | CPU 0x99b1 | body 0x1191c | file 0x11920
 */

undefined1 bank1_99b1(void)

{
  return 0x1c;
}



/* FUNCTION bank1_99b8 | CPU 0x99b8 | body 0x11923 | file 0x11927
 */

void bank1_99b8(void)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0x24);
  DAT_EXTMEM_0712 = (bVar1 & 6) >> 1;
  return;
}



/* FUNCTION bank1_99c6 | CPU 0x99c6 | body 0x11931 | file 0x11935
 */

byte bank1_99c6(char param_1)

{
  byte bVar1;
  
  bVar1 = common_0c0b(0xc,param_1 + -1);
  return bVar1 & 0x80;
}



/* FUNCTION bank1_99cf | CPU 0x99cf | body 0x1193a | file 0x1193e
 */

char bank1_99cf(char param_1)

{
  DAT_INTMEM_4f = param_1 + -5;
  return DAT_INTMEM_50 + -0x13;
}



/* FUNCTION bank1_99dd | CPU 0x99dd | body 0x11948 | file 0x1194c
 */

undefined1 bank1_99dd(void)

{
  return DAT_EXTMEM_0ad5;
}



/* FUNCTION bank1_99eb | CPU 0x99eb | body 0x11956 | file 0x1195a
 */

undefined1 bank1_99eb(void)

{
  return DAT_INTMEM_21;
}



/* FUNCTION bank1_99f2 | CPU 0x99f2 | body 0x1195d | file 0x11961
 */

char bank1_99f2(void)

{
  char in_PSW;
  
  return '\a' - (in_PSW >> 7);
}



/* FUNCTION bank1_99fa | CPU 0x99fa | body 0x11965 | file 0x11969
 */

void bank1_99fa(byte param_1)

{
  common_0c29(param_1 & 0xef | 0x10);
  return;
}



/* FUNCTION bank1_9a01 | CPU 0x9a01 | body 0x1196c | file 0x11970
 */

char bank1_9a01(byte param_1)

{
  return ')' - (((0xfd < param_1) << 7) >> 7);
}



/* FUNCTION bank1_9a0d | CPU 0x9a0d | body 0x11978 | file 0x1197c
 */

byte bank1_9a0d(void)

{
  return (DAT_EXTMEM_081a & 0x40) >> 6;
}



/* FUNCTION bank1_9a19 | CPU 0x9a19 | body 0x11984 | file 0x11988
 */

void bank1_9a19(void)

{
  common_0c0b(0x28,2);
  return;
}



/* FUNCTION bank1_9a20 | CPU 0x9a20 | body 0x1198b | file 0x1198f
 */

byte bank1_9a20(void)

{
  return DAT_EXTMEM_0784 | DAT_EXTMEM_0785;
}



/* FUNCTION bank1_9a2b | CPU 0x9a2b | body 0x11996 | file 0x1199a
 */

undefined1 bank1_9a2b(void)

{
  return 1;
}



/* FUNCTION bank1_9a36 | CPU 0x9a36 | body 0x119a1 | file 0x119a5
 */

void bank1_9a36(undefined1 *param_1)

{
  *param_1 = 0xff;
  return;
}



/* FUNCTION bank1_9a40 | CPU 0x9a40 | body 0x119ab | file 0x119af
 */

byte bank1_9a40(void)

{
  return DAT_EXTMEM_0819 & 0xfd;
}



/* FUNCTION bank1_9a47 | CPU 0x9a47 | body 0x119b2 | file 0x119b6
 */

void bank1_9a47(void)

{
  common_0e20(".com.tw/zh-Hant/contactus");
  return;
}



/* FUNCTION bank1_9a4d | CPU 0x9a4d | body 0x119b8 | file 0x119bc
 */

char bank1_9a4d(void)

{
  return DAT_EXTMEM_0711 * '\x02';
}



/* FUNCTION bank1_9a54 | CPU 0x9a54 | body 0x119bf | file 0x119c3
 */

void bank1_9a54(void)

{
  return;
}



/* FUNCTION bank1_9a5b | CPU 0x9a5b | body 0x119c6 | file 0x119ca
 */

undefined1 bank1_9a5b(void)

{
  undefined1 uVar1;
  
  uVar1 = DAT_INTMEM_21;
  bank1_ee63(DAT_INTMEM_21);
  return uVar1;
}



/* FUNCTION bank1_9a62 | CPU 0x9a62 | body 0x119cd | file 0x119d1
 */

undefined1 bank1_9a62(byte param_1,byte *param_2,undefined1 param_3)

{
  *param_2 = param_1 | 0x10;
  return param_3;
}



/* FUNCTION bank1_9a69 | CPU 0x9a69 | body 0x119d4 | file 0x119d8
 */

char bank1_9a69(void)

{
  return DAT_EXTMEM_0ad2 + '\x13';
}



/* FUNCTION bank1_9a70 | CPU 0x9a70 | body 0x119db | file 0x119df
 */

void bank1_9a70(void)

{
  common_0c29(0xc9,0x28,2);
  return;
}



/* FUNCTION bank1_9a79 | CPU 0x9a79 | body 0x119e4 | file 0x119e8
 */

void bank1_9a79(void)

{
  char cVar1;
  byte bVar2;
  
  cVar1 = 'x';
  bank1_9428(0x78,2);
  bank1_9428(cVar1 + '\x01');
  bank1_9279(0x78);
  bank1_967d();
  bank1_9684(0x60);
  bVar2 = bank1_93a6();
  bVar2 = bank1_9421(bVar2 & 0xf | 0x10);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 2);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x40);
  bVar2 = bank1_93a6(bVar2 & 0xe0 | 6);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0x20);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x28);
  bVar2 = bank1_93a4(bVar2 & 0xe0);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x40);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 2);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x5c);
  bVar2 = bank1_93a6(bVar2 & 0xf0);
  bVar2 = bank1_9421(bVar2 & 0xf);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 1);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x30);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 4);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x70);
  bank1_93a6(bVar2 & 0xf0 | 9);
  bank1_968c();
  bank1_926c(0x78);
  bank1_967d();
  bank1_9684(100);
  bVar2 = bank1_93a6();
  bVar2 = bank1_9421(bVar2 & 0xf | 0x10);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 2);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x40);
  bVar2 = bank1_93a6(bVar2 & 0xe0 | 6);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0x20);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x28);
  bVar2 = bank1_93a4(bVar2 & 0xe0);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x40);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 2);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x5c);
  bVar2 = bank1_93a6(bVar2 & 0xf0);
  bVar2 = bank1_9421(bVar2 & 0xf);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 1);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x30);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 4);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x70);
  bank1_93a6(bVar2 & 0xf0 | 9);
  bank1_968c();
  bank1_926c(0x79);
  bank1_967d();
  bank1_9684(0x68);
  bVar2 = bank1_93a6();
  bVar2 = bank1_9421(bVar2 & 0xf | 0x10);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 2);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x40);
  bVar2 = bank1_93a6(bVar2 & 0xe0 | 6);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0x20);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x28);
  bVar2 = bank1_93a4(bVar2 & 0xe0);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x40);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 2);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x5c);
  bVar2 = bank1_93a6(bVar2 & 0xf0);
  bVar2 = bank1_9421(bVar2 & 0xf);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 1);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x30);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 4);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x70);
  bank1_93a6(bVar2 & 0xf0 | 9);
  bank1_968c();
  bank1_926c(0x7a);
  bank1_967d();
  bank1_9684(0x6c);
  bVar2 = bank1_93a6();
  bVar2 = bank1_9421(bVar2 & 0xf | 0x10);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 2);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x40);
  bVar2 = bank1_93a6(bVar2 & 0xe0 | 6);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0x20);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x28);
  bVar2 = bank1_93a4(bVar2 & 0xe0);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 1);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x40);
  bVar2 = bank1_9421(bVar2 & 0x1f | 0xc0);
  bVar2 = bank1_93a6(bVar2 & 0xfc | 2);
  bVar2 = bank1_9421(bVar2 & 0x83 | 0x5c);
  bVar2 = bank1_93a6(bVar2 & 0xf0);
  bVar2 = bank1_9421(bVar2 & 0xf);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 1);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x30);
  bVar2 = bank1_93a6(bVar2 & 0xf0 | 4);
  bVar2 = bank1_9421(bVar2 & 0xf | 0x70);
  bank1_93a6(bVar2 & 0xf0 | 9);
  bank1_968c();
  bVar2 = common_0c0b(0x85,0x7b);
  common_0c29(bVar2 & 0xfb | 4);
  bank1_965d(0x78);
  bank1_9421();
  bank1_955b();
  bank1_9651(0x60);
  bank1_965d(0x79);
  bank1_9421();
  bank1_955b();
  bank1_9651(100);
  bank1_965d(0x7a);
  bank1_9421();
  bank1_955b();
  bank1_9651(0x68);
  bank1_965d(0x7b);
  bank1_9421();
  bank1_955b();
  bank1_9651(0x6c);
  bVar2 = common_0c0b(0xb,0x78);
  bank1_9671(bVar2 & 0xc0);
  bVar2 = bank1_9671();
  bVar2 = bank1_9673(bVar2 | 0x1a);
  common_0c29(bVar2 | 0x1a);
  cVar1 = DAT_EXTMEM_c8ff;
  if (cVar1 == '\x05') {
    cVar1 = 'x';
    bank1_93ac(0x78);
    bank1_9615();
    bank1_93ac(cVar1 + '\x01');
    bank1_9615();
  }
  cVar1 = 'x';
  bank1_9506(0x78,2);
  bank1_9551(0x3d);
  bank1_9506(cVar1 + '\x01');
  bVar2 = common_0c0b(0x3d);
  common_0c29(bVar2 & 0xef | 0x10);
  return;
}



/* FUNCTION bank1_9d9e | CPU 0x9d9e | body 0x11d09 | file 0x11d0d
 */

void bank1_9d9e(void)

{
  bool bVar1;
  byte bVar2;
  char cVar3;
  char cVar4;
  undefined1 uVar5;
  byte bVar6;
  undefined1 uVar11;
  undefined2 uVar7;
  byte *pbVar8;
  undefined1 *puVar9;
  char *pcVar10;
  
  DAT_INTMEM_26 = 0;
  DAT_INTMEM_27 = 0;
  DAT_EXTMEM_0440 = 0;
  DAT_EXTMEM_0441 = 0;
  DAT_INTMEM_28 = 0;
  do {
    cVar4 = '\v' - (((0x9b < DAT_INTMEM_28) << 7) >> 7);
    cVar4 = bank1_c067(CONCAT11(cVar4,DAT_INTMEM_28 + 0x41),
                       *(undefined1 *)CONCAT11(cVar4,DAT_INTMEM_28 + 100));
  } while (cVar4 != '\x06');
  DAT_EXTMEM_0250 = DAT_EXTMEM_0a7d;
  DAT_EXTMEM_0251 = DAT_EXTMEM_0a7e;
  DAT_EXTMEM_0252 = DAT_EXTMEM_0a7f;
  DAT_EXTMEM_0253 = DAT_EXTMEM_0a80;
  DAT_EXTMEM_0254 = DAT_EXTMEM_0a81;
  DAT_EXTMEM_0255 = 2;
  DAT_EXTMEM_0256 = 2;
  DAT_EXTMEM_0257 = 0xc4;
  DAT_INTMEM_28 = 0;
  do {
    cVar4 = bank1_c070();
    if (cVar4 == -1) break;
    uVar5 = bank1_c070();
    bank1_c0c0(uVar5);
    cVar4 = bank1_c067();
  } while (cVar4 != ' ');
  DAT_EXTMEM_0273 = DAT_INTMEM_28 + 3;
  uVar11 = 0x74;
  DAT_EXTMEM_0274 = 1;
  uVar5 = bank1_c0c0();
  *(undefined1 *)CONCAT11(uVar5,uVar11) = 0;
  DAT_INTMEM_26 = 0xfc < DAT_INTMEM_28;
  DAT_INTMEM_27 = DAT_INTMEM_28 + 3;
  uVar7 = 0x273;
  DAT_INTMEM_24 = 0xcc < DAT_EXTMEM_0273;
  DAT_INTMEM_25 = DAT_EXTMEM_0273 + 0x33;
  DAT_INTMEM_28 = 0;
  do {
    cVar4 = bank1_c07d();
    uVar5 = (undefined1)((ushort)uVar7 >> 8);
    if (cVar4 == -1) break;
    uVar5 = bank1_c07d();
    bank1_c097(0,DAT_INTMEM_28 + DAT_INTMEM_25,uVar5);
    cVar4 = bank1_c067();
    uVar5 = (undefined1)((ushort)uVar7 >> 8);
  } while (cVar4 != ' ');
  puVar9 = (undefined1 *)CONCAT11(uVar5,DAT_INTMEM_25 + 0x40);
  bank1_bffa(2,DAT_INTMEM_28 + 3);
  bank1_c024();
  *puVar9 = 2;
  cVar4 = '\0';
  bVar2 = DAT_INTMEM_28;
  uVar5 = bank1_c097(0,DAT_INTMEM_25 + DAT_INTMEM_28);
  *(undefined1 *)CONCAT11(uVar5,(char)puVar9) = 0;
  bVar1 = CARRY1(bVar2 + 3,DAT_INTMEM_27);
  DAT_INTMEM_27 = bVar2 + 3 + DAT_INTMEM_27;
  DAT_INTMEM_26 = (cVar4 << 1 | 0xfc < bVar2) + (DAT_INTMEM_26 - ((bVar1 << 7) >> 7));
  bank1_c05d(*(undefined1 *)
              CONCAT11('\x02' - (((0x8c < DAT_EXTMEM_0273) << 7) >> 7),DAT_EXTMEM_0273 + 0x73));
  common_0c0b(2,0,2);
  common_0c29();
  common_0c0b();
  common_0c29();
  pbVar8 = (byte *)CONCAT11((DAT_INTMEM_24 - (((0xbf < DAT_INTMEM_25) << 7) >> 7)) + '\x02',
                            DAT_INTMEM_25 + 0x40);
  bank1_c023(3);
  bank1_c031(8);
  bVar2 = *pbVar8;
  bVar6 = common_0c0b();
  *pbVar8 = bVar2 | bVar6 & 3;
  bank1_c032();
  bVar2 = *pbVar8;
  bVar6 = common_0c0b();
  *pbVar8 = bVar2 | bVar6 & 0xc;
  bank1_c0ca(3);
  DAT_EXTMEM_0440 = bank1_c05d(3);
  DAT_EXTMEM_0441 = DAT_INTMEM_25;
  puVar9 = (undefined1 *)
           CONCAT11((DAT_INTMEM_24 - (((0xbf < DAT_INTMEM_25) << 7) >> 7)) + '\x02',
                    DAT_INTMEM_25 + 0x40);
  bank1_c023(0xf);
  bank1_c031(9);
  *puVar9 = 0x10;
  *(undefined1 *)
   CONCAT11((DAT_INTMEM_24 - (((0xbc < DAT_INTMEM_25) << 7) >> 7)) + '\x02',DAT_INTMEM_25 + 0x43) =
       4;
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x44),DAT_EXTMEM_0a72);
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x45),DAT_EXTMEM_0a73);
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x46),DAT_EXTMEM_0a74);
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x47),DAT_EXTMEM_0a75);
  cVar3 = DAT_EXTMEM_0a7a;
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x48));
  pcVar10 = &DAT_EXTMEM_0a7b;
  cVar4 = DAT_EXTMEM_0a7b;
  bank1_c08a();
  *pcVar10 = cVar4;
  if ((cVar3 == -1) && (cVar4 == -1)) {
    puVar9 = (undefined1 *)
             CONCAT11((DAT_INTMEM_24 - (((0xb7 < DAT_INTMEM_25) << 7) >> 7)) + '\x02',
                      DAT_INTMEM_25 + 0x48);
    *puVar9 = 0x29;
    bank1_c08a();
    *puVar9 = 0x41;
  }
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x4a),DAT_EXTMEM_0a76);
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x4b),DAT_EXTMEM_0a77);
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x4c),DAT_EXTMEM_0a78);
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x4d),DAT_EXTMEM_0a79);
  bank1_bffa(2,CONCAT11(10,DAT_INTMEM_25 + 0x4e),DAT_EXTMEM_0a7c);
  bank1_c0ca(0xf);
  bank1_c05d(0xf);
  DAT_EXTMEM_024e = DAT_INTMEM_25 - 0xd;
  if (-1 < DAT_EXTMEM_0a29) {
    DAT_INTMEM_28 = 0;
    do {
      *(undefined1 *)CONCAT11('\x02' - (((0xbf < DAT_INTMEM_28) << 7) >> 7),DAT_INTMEM_28 + 0x40) =
           0;
      DAT_INTMEM_28 = DAT_INTMEM_28 + 1;
    } while (DAT_INTMEM_28 != 9);
    DAT_EXTMEM_024d = 3;
    DAT_EXTMEM_0250 = 2;
    DAT_EXTMEM_0251 = 0xc4;
    for (DAT_INTMEM_28 = 0; DAT_INTMEM_26 != ((DAT_INTMEM_28 < DAT_INTMEM_27) << 7) >> 7;
        DAT_INTMEM_28 = DAT_INTMEM_28 + 1) {
      *(undefined1 *)CONCAT11('\x02' - (((0xad < DAT_INTMEM_28) << 7) >> 7),DAT_INTMEM_28 + 0x52) =
           *(undefined1 *)
            CONCAT11('\x02' - (((0x8c < DAT_INTMEM_28) << 7) >> 7),DAT_INTMEM_28 + 0x73);
    }
    DAT_EXTMEM_024e = DAT_INTMEM_27 + 5;
    DAT_EXTMEM_024f = 0;
  }
  return;
}



