/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank1_c001 | CPU 0xc001 | body 0x13f6c | file 0x13f70
 */

void bank1_c001(void)

{
  common_0c0b(0x34,0x12,2);
  return;
}



/* FUNCTION bank1_c003 | CPU 0xc003 | body 0x13f6e | file 0x13f72
 */

void bank1_c003(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank1_c00a | CPU 0xc00a | body 0x13f75 | file 0x13f79
 */

void bank1_c00a(byte param_1)

{
  DAT_EXTMEM_0acf = DAT_EXTMEM_0acf & 0xf7 | (param_1 & 1) << 3;
  common_0c29(0x3c,0x12,2);
  return;
}



/* FUNCTION bank1_c01c | CPU 0xc01c | body 0x13f87 | file 0x13f8b
 */

void bank1_c01c(void)

{
  common_0c29(0x3c,0x12);
  return;
}



/* FUNCTION bank1_c023 | CPU 0xc023 | body 0x13f8e | file 0x13f92
 */

char bank1_c023(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return (DAT_INTMEM_24 - (((0xbe < DAT_INTMEM_25) << 7) >> 7)) + '\x02';
}



/* FUNCTION bank1_c024 | CPU 0xc024 | body 0x13f8f | file 0x13f93
 */

char bank1_c024(void)

{
  return (DAT_INTMEM_24 - (((0xbe < DAT_INTMEM_25) << 7) >> 7)) + '\x02';
}



/* FUNCTION bank1_c031 | CPU 0xc031 | body 0x13f9c | file 0x13fa0
 */

char bank1_c031(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  return (DAT_INTMEM_24 - (((0xbd < DAT_INTMEM_25) << 7) >> 7)) + '\x02';
}



/* FUNCTION bank1_c032 | CPU 0xc032 | body 0x13f9d | file 0x13fa1
 */

char bank1_c032(void)

{
  return (DAT_INTMEM_24 - (((0xbd < DAT_INTMEM_25) << 7) >> 7)) + '\x02';
}



/* FUNCTION bank1_c03f | CPU 0xc03f | body 0x13faa | file 0x13fae
 */

undefined1 bank1_c03f(undefined1 param_1)

{
  bank1_e4a5();
  return param_1;
}



/* FUNCTION bank1_c051 | CPU 0xc051 | body 0x13fbc | file 0x13fc0
 */

void bank1_c051(undefined1 param_1,char param_2,char param_3)

{
  char in_PSW;
  
  common_0c29(*(undefined1 *)CONCAT11(param_3 - (in_PSW >> 7),param_1),param_2 + '\x01');
  return;
}



/* FUNCTION bank1_c056 | CPU 0xc056 | body 0x13fc1 | file 0x13fc5
 */

void bank1_c056(undefined1 param_1,undefined1 param_2,char param_3)

{
  common_0c29(*(undefined1 *)CONCAT11(param_1,param_2),param_3 + '\x01');
  return;
}



/* FUNCTION bank1_c05d | CPU 0xc05d | body 0x13fc8 | file 0x13fcc
 */

void bank1_c05d(byte param_1)

{
  bool bVar1;
  
  bVar1 = CARRY1(param_1,DAT_INTMEM_25);
  DAT_INTMEM_25 = param_1 + DAT_INTMEM_25;
  DAT_INTMEM_24 = DAT_INTMEM_24 - ((bVar1 << 7) >> 7);
  return;
}



/* FUNCTION bank1_c067 | CPU 0xc067 | body 0x13fd2 | file 0x13fd6
 */

char bank1_c067(undefined1 param_1,undefined1 param_2,undefined1 param_3)

{
  *(undefined1 *)CONCAT11(param_1,param_2) = param_3;
  DAT_INTMEM_28 = DAT_INTMEM_28 + '\x01';
  return DAT_INTMEM_28;
}



/* FUNCTION bank1_c070 | CPU 0xc070 | body 0x13fdb | file 0x13fdf
 */

undefined1 bank1_c070(void)

{
  return *(undefined1 *)CONCAT11('\n' - (((0xd3 < DAT_INTMEM_28) << 7) >> 7),DAT_INTMEM_28 + 0x2c);
}



/* FUNCTION bank1_c07d | CPU 0xc07d | body 0x13fe8 | file 0x13fec
 */

undefined1 bank1_c07d(void)

{
  return *(undefined1 *)CONCAT11('\n' - (((0xb3 < DAT_INTMEM_28) << 7) >> 7),DAT_INTMEM_28 + 0x4c);
}



/* FUNCTION bank1_c08a | CPU 0xc08a | body 0x13ff5 | file 0x13ff9
 */

char bank1_c08a(void)

{
  return (DAT_INTMEM_24 - (((0xb6 < DAT_INTMEM_25) << 7) >> 7)) + '\x02';
}



/* FUNCTION bank1_c097 | CPU 0xc097 | body 0x14002 | file 0x14006
 */

char bank1_c097(char param_1,byte param_2)

{
  char in_PSW;
  
  return ((param_1 + (DAT_INTMEM_24 - (in_PSW >> 7))) - (((0xbd < param_2) << 7) >> 7)) + '\x02';
}



/* FUNCTION bank1_c0a3 | CPU 0xc0a3 | body 0x1400e | file 0x14012
 */

void bank1_c0a3(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank1_c0aa | CPU 0xc0aa | body 0x14015 | file 0x14019
 */

void bank1_c0aa(void)

{
  common_0c29(1,0x3c);
  return;
}



/* FUNCTION bank1_c0b1 | CPU 0xc0b1 | body 0x1401c | file 0x14020
 */

void bank1_c0b1(undefined1 param_1)

{
  common_0e08(&UNK_CODE_0ad8,param_1);
  return;
}



/* FUNCTION bank1_c0b2 | CPU 0xc0b2 | body 0x1401d | file 0x14021
 */

void bank1_c0b2(void)

{
  common_0e08(&UNK_CODE_0ad8);
  return;
}



/* FUNCTION bank1_c0b8 | CPU 0xc0b8 | body 0x14023 | file 0x14027
 */

void bank1_c0b8(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  DAT_EXTMEM_0445 = DAT_EXTMEM_0445 + '\x01';
  return;
}



/* FUNCTION bank1_c0b9 | CPU 0xc0b9 | body 0x14024 | file 0x14028
 */

void bank1_c0b9(void)

{
  DAT_EXTMEM_0445 = DAT_EXTMEM_0445 + '\x01';
  return;
}



/* FUNCTION bank1_c0c0 | CPU 0xc0c0 | body 0x1402b | file 0x1402f
 */

char bank1_c0c0(void)

{
  return '\x02' - (((0x8a < DAT_INTMEM_28) << 7) >> 7);
}



/* FUNCTION bank1_c0ca | CPU 0xc0ca | body 0x14035 | file 0x14039
 */

void bank1_c0ca(byte param_1)

{
  bool bVar1;
  
  bVar1 = CARRY1(param_1,DAT_INTMEM_27);
  DAT_INTMEM_27 = param_1 + DAT_INTMEM_27;
  DAT_INTMEM_26 = DAT_INTMEM_26 - ((bVar1 << 7) >> 7);
  return;
}



/* FUNCTION bank1_c0d4 | CPU 0xc0d4 | body 0x1403f | file 0x14043
 */

void bank1_c0d4(void)

{
  return;
}



/* FUNCTION bank1_c0db | CPU 0xc0db | body 0x14046 | file 0x1404a
 */

void bank1_c0db(char param_1)

{
  char cVar1;
  byte *pbVar2;
  
  cVar1 = DAT_EXTMEM_ea90;
  if (cVar1 == 'Z') {
    if (DAT_EXTMEM_0b47 == '\0') {
      DAT_EXTMEM_0b48 = DAT_EXTMEM_ea80;
      for (pbVar2 = BYTE_ARRAY_CODE_c0fb; (*pbVar2 != 0 || (pbVar2[1] != 0)); pbVar2 = pbVar2 + 3) {
        if (pbVar2[2] == DAT_EXTMEM_0b48) goto LAB_CODE_0e42;
      }
      pbVar2 = pbVar2 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      (**(code **)pbVar2)();
      return;
    }
    if (DAT_EXTMEM_0b47 == '\x01') {
      if (DAT_EXTMEM_0b48 == -0x1e) {
        bank1_d994();
        cVar1 = bank1_cf75();
        if (cVar1 == '\0') {
          DAT_EXTMEM_0b47 = '\0';
        }
LAB_CODE_c1d8:
        DAT_EXTMEM_ea90 = 0xa5;
        return;
      }
    }
    else {
      if (DAT_EXTMEM_0b47 != '\x02') {
        return;
      }
      if ((DAT_EXTMEM_0b48 == -0x1d) && (bank1_d027(), param_1 != '\0')) {
        cVar1 = bank1_cf75();
        if (cVar1 == '\0') {
          DAT_EXTMEM_0b47 = '\0';
        }
        goto LAB_CODE_c1d8;
      }
    }
    DAT_EXTMEM_0b47 = '\0';
  }
  return;
}



/* FUNCTION bank1_c1e5 | CPU 0xc1e5 | body 0x14150 | file 0x14154
 */

void bank1_c1e5(byte param_1,byte param_2,char param_3)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  
  bVar2 = (byte)((ushort)param_1 * 4);
  bVar3 = bVar2 + 1;
  cVar1 = (char)((ushort)param_1 * 4 >> 8) - (((0xfe < bVar2) << 7) >> 7);
  common_0e20(&UNK_CODE_0a18,cVar1,bVar3);
  common_0c0b(param_2 + bVar3,param_3 + (cVar1 - ((CARRY1(param_2,bVar3) << 7) >> 7)));
  return;
}



/* FUNCTION bank1_c1eb | CPU 0xc1eb | body 0x14156 | file 0x1415a
 */

void bank1_c1eb(byte param_1,char param_2,byte param_3,char param_4)

{
  char in_PSW;
  
  param_2 = param_2 - (in_PSW >> 7);
  common_0e20(&UNK_CODE_0a18,param_2,param_1);
  common_0c0b(param_3 + param_1,param_4 + (param_2 - ((CARRY1(param_3,param_1) << 7) >> 7)));
  return;
}



/* FUNCTION bank1_c1ff | CPU 0xc1ff | body 0x1416a | file 0x1416e
 */

void bank1_c1ff(char param_1)

{
  byte bVar1;
  
  bVar1 = common_0c0b();
  common_0c29(DAT_EXTMEM_0acf | bVar1 & 0xc0);
  bVar1 = common_0c0b();
  common_0c29(bVar1 & 0x3f | 0x40);
  param_1 = param_1 + '\x01';
  common_0c29(0x81,param_1);
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank1_c214 | CPU 0xc214 | body 0x1417f | file 0x14183
 */

void bank1_c214(char param_1)

{
  byte bVar1;
  
  common_0c29();
  param_1 = param_1 + '\x01';
  common_0c29(0x81,param_1);
  bVar1 = common_0c0b(param_1 + '\x01');
  common_0c29(bVar1 & 0xe0);
  return;
}



/* FUNCTION bank1_c226 | CPU 0xc226 | body 0x14191 | file 0x14195
 */

undefined1 bank1_c226(undefined1 param_1)

{
  common_0c29();
  DAT_EXTMEM_09aa = 0x42;
  common_0e20(&UNK_CODE_09bb);
  return param_1;
}



/* FUNCTION bank1_c22f | CPU 0xc22f | body 0x1419a | file 0x1419e
 */

undefined1 bank1_c22f(undefined1 param_1)

{
  common_0e20(&UNK_CODE_09bb);
  return param_1;
}



/* FUNCTION bank1_c237 | CPU 0xc237 | body 0x141a2 | file 0x141a6
 */

void bank1_c237(void)

{
  bank1_e825(0);
  common_0c0b(0x91,0x12,2);
  return;
}



/* FUNCTION bank1_c23c | CPU 0xc23c | body 0x141a7 | file 0x141ab
 */

void bank1_c23c(void)

{
  common_0c0b(0x91,0x12,2);
  return;
}



/* FUNCTION bank1_c23e | CPU 0xc23e | body 0x141a9 | file 0x141ad
 */

void bank1_c23e(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank1_c245 | CPU 0xc245 | body 0x141b0 | file 0x141b4
 */

undefined1 bank1_c245(void)

{
  return DAT_EXTMEM_09c0;
}



/* FUNCTION bank1_c24f | CPU 0xc24f | body 0x141ba | file 0x141be
 */

void bank1_c24f(char param_1,char param_2)

{
  common_0c0b();
  param_2 = param_2 + '\x01';
  common_0c29(param_2);
  param_2 = param_2 + -1;
  common_0c0b(param_1 + '\x01',param_2);
  common_0c29(param_2 + '\x01');
  return;
}



/* FUNCTION bank1_c25f | CPU 0xc25f | body 0x141ca | file 0x141ce
 */

char bank1_c25f(byte param_1,char param_2,byte param_3)

{
  return (DAT_EXTMEM_09bf - ((CARRY1(DAT_EXTMEM_09c0,param_1) << 7) >> 7)) -
         ((param_2 - (((0xfe < param_3) << 7) >> 7)) -
         (((DAT_EXTMEM_09c0 + param_1 < param_3 + 2) << 7) >> 7));
}



/* FUNCTION bank1_c27a | CPU 0xc27a | body 0x141e5 | file 0x141e9
 */

char bank1_c27a(byte param_1,char param_2,byte param_3)

{
  common_0e20(&UNK_CODE_0a18);
  return param_2 - ((CARRY1(param_1,param_3) << 7) >> 7);
}



/* FUNCTION bank1_c27d | CPU 0xc27d | body 0x141e8 | file 0x141ec
 */

char bank1_c27d(byte param_1,char param_2,byte param_3)

{
  common_0e20();
  return param_2 - ((CARRY1(param_1,param_3) << 7) >> 7);
}



/* FUNCTION bank1_c287 | CPU 0xc287 | body 0x141f2 | file 0x141f6
 */

void bank1_c287(void)

{
  common_0c29(1,0x12,2);
  return;
}



/* FUNCTION bank1_c290 | CPU 0xc290 | body 0x141fb | file 0x141ff
 */

void bank1_c290(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank1_c297 | CPU 0xc297 | body 0x14202 | file 0x14206
 */

void bank1_c297(void)

{
  common_0c0b(0x8f,0x28,2);
  return;
}



/* FUNCTION bank1_c2a0 | CPU 0xc2a0 | body 0x1420b | file 0x1420f
 */

char bank1_c2a0(byte param_1)

{
  return '\t' - (((0x54 < param_1) << 7) >> 7);
}



/* FUNCTION bank1_c2a3 | CPU 0xc2a3 | body 0x1420e | file 0x14212
 */

char bank1_c2a3(void)

{
  char in_PSW;
  
  return '\t' - (in_PSW >> 7);
}



/* FUNCTION bank1_c2ab | CPU 0xc2ab | body 0x14216 | file 0x1421a
 */

byte bank1_c2ab(byte param_1)

{
  DAT_EXTMEM_0acf = 0;
  DAT_EXTMEM_0ad0 = param_1 & 0x3f;
  return param_1 & 0x3f;
}



/* FUNCTION bank1_c2b8 | CPU 0xc2b8 | body 0x14223 | file 0x14227
 */

void bank1_c2b8(void)

{
  common_0c0b(0x12,2);
  return;
}



/* FUNCTION bank1_c2bf | CPU 0xc2bf | body 0x1422a | file 0x1422e
 */

char bank1_c2bf(byte param_1)

{
  return '\n' - (((0xdd < param_1) << 7) >> 7);
}



/* FUNCTION bank1_c2ca | CPU 0xc2ca | body 0x14235 | file 0x14239
 */

undefined1 bank1_c2ca(undefined1 param_1,short param_2)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  return DAT_EXTMEM_0ad0;
}



/* FUNCTION bank1_c2d4 | CPU 0xc2d4 | body 0x1423f | file 0x14243
 */

void bank1_c2d4(void)

{
  return;
}



/* FUNCTION bank1_c2db | CPU 0xc2db | body 0x14246 | file 0x1424a
 */

char bank1_c2db(byte param_1,char param_2)

{
  return param_2 - (((0xfe < param_1) << 7) >> 7);
}



/* FUNCTION bank1_c2e2 | CPU 0xc2e2 | body 0x1424d | file 0x14251
 */

byte bank1_c2e2(void)

{
  return DAT_EXTMEM_0ad1 ^ 9;
}



/* FUNCTION bank1_c2e9 | CPU 0xc2e9 | body 0x14254 | file 0x14258
 */

void bank1_c2e9(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c293;
  DAT_EXTMEM_c293 = bVar1 & 0xfc | 2;
  bVar1 = DAT_EXTMEM_c313;
  DAT_EXTMEM_c313 = bVar1 & 0xfc | 2;
  return;
}



/* FUNCTION bank1_c2f1 | CPU 0xc2f1 | body 0x1425c | file 0x14260
 */

void bank1_c2f1(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_c313;
  DAT_EXTMEM_c313 = bVar1 & 0xfc | 2;
  return;
}



/* FUNCTION bank1_c2f5 | CPU 0xc2f5 | body 0x14260 | file 0x14264
 */

void bank1_c2f5(byte *param_1)

{
  *param_1 = *param_1 & 0xfc | 2;
  return;
}



/* FUNCTION bank1_c2fc | CPU 0xc2fc | body 0x14267 | file 0x1426b
 */

void bank1_c2fc(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c294;
  DAT_EXTMEM_c294 = bVar1 & 0xf0 | 2;
  bVar1 = DAT_EXTMEM_c314;
  DAT_EXTMEM_c314 = bVar1 & 0xf0 | 2;
  return;
}



/* FUNCTION bank1_c304 | CPU 0xc304 | body 0x1426f | file 0x14273
 */

void bank1_c304(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_c314;
  DAT_EXTMEM_c314 = bVar1 & 0xf0 | 2;
  return;
}



/* FUNCTION bank1_c308 | CPU 0xc308 | body 0x14273 | file 0x14277
 */

void bank1_c308(byte *param_1)

{
  *param_1 = *param_1 & 0xf0 | 2;
  return;
}



/* FUNCTION bank1_c30f | CPU 0xc30f | body 0x1427a | file 0x1427e
 */

void bank1_c30f(byte *param_1)

{
  *param_1 = *param_1 & 0xf | 0x60;
  param_1[1] = param_1[1] & 0xf0 | 7;
  return;
}



/* FUNCTION bank1_c316 | CPU 0xc316 | body 0x14281 | file 0x14285
 */

void bank1_c316(byte *param_1)

{
  *param_1 = *param_1 & 0xf0 | 7;
  return;
}



/* FUNCTION bank1_c31d | CPU 0xc31d | body 0x14288 | file 0x1428c
 */

void bank1_c31d(byte *param_1)

{
  *param_1 = *param_1 & 0xf0 | 0xf;
  return;
}



/* FUNCTION bank1_c324 | CPU 0xc324 | body 0x1428f | file 0x14293
 */

void bank1_c324(void)

{
  byte bVar1;
  
  bVar1 = UNK_EXTMEM_c316;
  UNK_EXTMEM_c316 = bVar1 & 0xf0 | 0xb;
  return;
}



/* FUNCTION bank1_c327 | CPU 0xc327 | body 0x14292 | file 0x14296
 */

void bank1_c327(byte *param_1)

{
  *param_1 = *param_1 & 0xf0 | 0xb;
  return;
}



/* FUNCTION bank1_c32e | CPU 0xc32e | body 0x14299 | file 0x1429d
 */

void bank1_c32e(byte *param_1)

{
  *param_1 = *param_1 & 0xfe | 1;
  return;
}



/* FUNCTION bank1_c335 | CPU 0xc335 | body 0x142a0 | file 0x142a4
 */

void bank1_c335(byte *param_1)

{
  *param_1 = *param_1 & 0xf3 | 4;
  return;
}



/* FUNCTION bank1_c33c | CPU 0xc33c | body 0x142a7 | file 0x142ab
 */

void bank1_c33c(byte *param_1)

{
  *param_1 = *param_1 & 0xfe;
  *param_1 = *param_1 & 0xfd;
  *param_1 = *param_1 & 0xfb;
  *param_1 = *param_1 & 0xf7;
  return;
}



/* FUNCTION bank1_c34d | CPU 0xc34d | body 0x142b8 | file 0x142bc
 */

byte bank1_c34d(byte *param_1)

{
  return *param_1 & 0x80;
}



/* FUNCTION bank1_c35b | CPU 0xc35b | body 0x142c6 | file 0x142ca
 */

byte bank1_c35b(undefined1 param_1,undefined1 *param_2)

{
  byte bVar1;
  
  *param_2 = param_1;
  bVar1 = DAT_EXTMEM_c328;
  return bVar1 & 0x3f;
}



/* FUNCTION bank1_c363 | CPU 0xc363 | body 0x142ce | file 0x142d2
 */

void bank1_c363(byte *param_1)

{
  *param_1 = *param_1 & 0xf | 0xe0;
  param_1[1] = param_1[1] & 0xf | 0x70;
  return;
}



/* FUNCTION bank1_c371 | CPU 0xc371 | body 0x142dc | file 0x142e0
 */

void bank1_c371(undefined1 *param_1)

{
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  return;
}



/* FUNCTION bank1_c372 | CPU 0xc372 | body 0x142dd | file 0x142e1
 */

void bank1_c372(undefined1 param_1,undefined1 *param_2)

{
  *param_2 = param_1;
  param_2[1] = param_1;
  param_2[2] = param_1;
  return;
}



/* FUNCTION bank1_c379 | CPU 0xc379 | body 0x142e4 | file 0x142e8
 */

byte bank1_c379(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c2a8;
  return bVar1 & 0x3f;
}



/* FUNCTION bank1_c380 | CPU 0xc380 | body 0x142eb | file 0x142ef
 */

void bank1_c380(byte *param_1)

{
  *param_1 = *param_1 & 0x8f | 0x70;
  return;
}



/* FUNCTION bank1_c387 | CPU 0xc387 | body 0x142f2 | file 0x142f6
 */

void bank1_c387(byte *param_1)

{
  *param_1 = *param_1 & 0xfd | 2;
  return;
}



/* FUNCTION bank1_c38e | CPU 0xc38e | body 0x142f9 | file 0x142fd
 */

void bank1_c38e(byte *param_1)

{
  *param_1 = *param_1 & 0x1f | 0x60;
  return;
}



/* FUNCTION bank1_c395 | CPU 0xc395 | body 0x14300 | file 0x14304
 */

void bank1_c395(byte *param_1)

{
  *param_1 = *param_1 & 0xe0 | 10;
  return;
}



/* FUNCTION bank1_c39c | CPU 0xc39c | body 0x14307 | file 0x1430b
 */

void bank1_c39c(byte *param_1)

{
  *param_1 = *param_1 & 0xe0 | 3;
  return;
}



/* FUNCTION bank1_c3a3 | CPU 0xc3a3 | body 0x1430e | file 0x14312
 */

void bank1_c3a3(byte *param_1)

{
  *param_1 = *param_1 & 0xe0 | 8;
  return;
}



/* FUNCTION bank1_c3aa | CPU 0xc3aa | body 0x14315 | file 0x14319
 */

void bank1_c3aa(byte *param_1)

{
  *param_1 = *param_1 & 0xe0 | 0x11;
  return;
}



/* FUNCTION bank1_c3b1 | CPU 0xc3b1 | body 0x1431c | file 0x14320
 */

void bank1_c3b1(byte *param_1)

{
  *param_1 = *param_1 & 0xf | 0x80;
  return;
}



/* FUNCTION bank1_c3b8 | CPU 0xc3b8 | body 0x14323 | file 0x14327
 */

void bank1_c3b8(byte *param_1)

{
  *param_1 = *param_1 & 0xf0 | 0xd;
  return;
}



/* FUNCTION bank1_c3bf | CPU 0xc3bf | body 0x1432a | file 0x1432e
 */

void bank1_c3bf(byte *param_1)

{
  *param_1 = *param_1 & 0x1f | 0x40;
  return;
}



/* FUNCTION bank1_c3c6 | CPU 0xc3c6 | body 0x14331 | file 0x14335
 */

void bank1_c3c6(byte *param_1)

{
  *param_1 = *param_1 & 0xfb | 4;
  return;
}



/* FUNCTION bank1_c3cd | CPU 0xc3cd | body 0x14338 | file 0x1433c
 */

void bank1_c3cd(byte *param_1)

{
  *param_1 = *param_1 & 0xf1 | 0xe;
  param_1[1] = 0;
  return;
}



/* FUNCTION bank1_c3d7 | CPU 0xc3d7 | body 0x14342 | file 0x14346
 */

void bank1_c3d7(undefined1 param_1,short param_2)

{
  *(undefined1 *)(param_2 + 1) = param_1;
  *(undefined1 *)(param_2 + 2) = 0;
  return;
}



/* FUNCTION bank1_c3de | CPU 0xc3de | body 0x14349 | file 0x1434d
 */

byte bank1_c3de(byte *param_1)

{
  return (*param_1 & 0x40) >> 6;
}



/* FUNCTION bank1_c3e8 | CPU 0xc3e8 | body 0x14353 | file 0x14357
 */

void bank1_c3e8(void)

{
  undefined1 uVar1;
  byte bVar2;
  byte *pbVar3;
  
  bank1_edce();
  if (DAT_EXTMEM_0712 == '\x01') {
    DAT_INTMEM_4e = bank1_973d(0x21);
    DAT_INTMEM_4f = common_0c0b(0x23);
    uVar1 = 0x21;
  }
  else if (DAT_EXTMEM_0712 == '\x02') {
    DAT_INTMEM_4e = bank1_977d(0xa4);
    DAT_INTMEM_4f = common_0c0b(0xa6);
    uVar1 = 0xa4;
  }
  else if (DAT_EXTMEM_0712 == '\x03') {
    DAT_INTMEM_4e = bank1_978f(0xa5);
    DAT_INTMEM_4f = common_0c0b(0xa7);
    uVar1 = 0xa5;
  }
  else {
    if (DAT_EXTMEM_0712 != '\0') goto LAB_CODE_c44e;
    DAT_INTMEM_4e = bank1_9734(0x20);
    DAT_INTMEM_4f = common_0c0b(0x22);
    uVar1 = 0x20;
  }
  bVar2 = common_0c0b(uVar1);
  DAT_INTMEM_50 = (bVar2 & 0x20) >> 5;
LAB_CODE_c44e:
  if (~DAT_INTMEM_4f != DAT_INTMEM_4e) {
    common_54e9(0x70,0x22,0xff);
    return;
  }
  bVar2 = DAT_INTMEM_4e & 0xf;
  if (bVar2 == 1) {
    DAT_EXTMEM_0787 = 1;
    return;
  }
  if (bVar2 == 3) {
    if (DAT_EXTMEM_0b6d != '\0') {
      common_0c29(0x40,0x50);
      common_0c29(0x5a);
      bank1_97fd(9);
      bank1_9720(0x83,0x15,0x28);
      bank1_d6a1();
      return;
    }
    bank1_9720(0x83,0x15,0x28,2);
    bank1_d6a1();
  }
  else {
    if (bVar2 == 5) {
      DAT_EXTMEM_0787 = 1;
      return;
    }
    if (bVar2 != 0) {
      return;
    }
    pbVar3 = (byte *)&DAT_EXTMEM_070e;
    if (DAT_EXTMEM_070e == '\x03') {
      if (DAT_EXTMEM_07ff == 'i') {
        return;
      }
      call_bank0_e48f();
      return;
    }
    if (DAT_INTMEM_50 != 0) {
      bank1_9744(0x40);
      bVar2 = bank1_9a40();
      *pbVar3 = bVar2;
      if (((*pbVar3 & 1) == 0) || (bVar2 = common_0c0b(0xa0), (bVar2 & 0xf) == 2)) {
        bank1_988e();
        return;
      }
      return;
    }
  }
  bank1_e2ab();
  return;
}



/* FUNCTION bank1_c4e0 | CPU 0xc4e0 | body 0x1444b | file 0x1444f
 */

void bank1_c4e0(void)

{
  char cVar1;
  char cVar2;
  undefined1 uVar3;
  byte bVar4;
  
  uVar3 = (undefined1)((ushort)DAT_EXTMEM_076a * 0x20 >> 8);
  bVar4 = (byte)((ushort)DAT_EXTMEM_076a * 0x20) | DAT_EXTMEM_075a;
  common_0cbd(uVar3,bVar4,0x6a,0x28,2);
  common_0cbd(uVar3,bVar4,0x6c);
  if (DAT_EXTMEM_0771 == '\x02') {
    uVar3 = 0x1f;
  }
  else {
    uVar3 = 0xf;
  }
  cVar2 = DAT_EXTMEM_0771;
  common_0cbd(0,uVar3,0x74);
  cVar1 = DAT_EXTMEM_c8ff;
  if (cVar1 == '\x04') {
    if (DAT_EXTMEM_0ae6 != '\0') {
      bank1_c2fc();
      return;
    }
    bVar4 = DAT_EXTMEM_c294;
    DAT_EXTMEM_c294 = bVar4 & 0xf0 | 3;
    bank1_c2f5(0xc293);
    bVar4 = DAT_EXTMEM_c314;
    bank1_c2f1(bVar4 & 0xf0 | 3);
  }
  else {
    cVar1 = DAT_EXTMEM_c8ff;
    if (cVar1 == '\x05') {
      bank1_c308(0xc294);
      bVar4 = DAT_EXTMEM_c296;
      bank1_c304(bVar4 & 0xf0 | 0xb);
      bank1_c324();
      if (DAT_EXTMEM_0ae6 != '\0') {
        return;
      }
      bank1_c2e9();
      cVar2 = DAT_EXTMEM_0771;
    }
    else {
      bVar4 = DAT_EXTMEM_c8ff;
      if ((bVar4 < 6) << 7 < '\0') {
        return;
      }
      bank1_c2fc(bVar4 - 6);
      if (DAT_EXTMEM_0ae6 != '\0') {
        bank1_c327(0xc296);
        bank1_c324();
        return;
      }
      bank1_c2e9();
      cVar2 = DAT_EXTMEM_0771;
    }
  }
  if (cVar2 == '\x01') {
    bank1_c31d(0xc2c5);
    bank1_c31d(0xc345);
  }
  return;
}



/* FUNCTION bank1_c5b9 | CPU 0xc5b9 | body 0x14524 | file 0x14528
 */

undefined1 bank1_c5b9(void)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined1 *puVar4;
  
  cVar1 = '1';
  common_449a();
  if (cVar1 != '\0') {
    return DAT_EXTMEM_0214;
  }
  cVar1 = bank1_aa24();
  bVar2 = bank1_a9ef(cVar1 + '\x1d');
  DAT_EXTMEM_0ab3 = bVar2 & 1;
  bVar2 = bank1_a9e6();
  bank1_aa23(bVar2 & 0x1f,&UNK_CODE_0ab4);
  bank1_aa98();
  common_0dc7();
  common_0e08(&UNK_CODE_0ab5);
  cVar1 = bank1_aa24();
  bank1_aa9a(cVar1 + '\x15');
  common_0dc7();
  common_0e08(&UNK_CODE_0ab9);
  if ((DAT_EXTMEM_0ab4 != '\x10') && (DAT_EXTMEM_0ab4 != '\0')) {
    uVar3 = bank1_e460();
    return uVar3;
  }
  if (DAT_EXTMEM_0ab3 != 0) {
LAB_CODE_c629:
    uVar3 = DAT_EXTMEM_05cf;
    bank1_aa18(DAT_EXTMEM_05cf);
    cVar1 = bank1_aae8();
    if (cVar1 == '\0') {
      bank1_aa44(DAT_EXTMEM_05cf);
      bank1_aaa2();
      bank1_ab9f();
      uVar3 = 0xff;
    }
    else {
      bank1_aa44(uVar3);
      common_0dc7();
      bank1_aba0();
      bank1_aa18(uVar3);
      uVar3 = bank1_aaa2();
    }
    common_0e08(0x8004,uVar3);
    bank1_aaf2(DAT_EXTMEM_05cf,
               "tps://support.microsoft.com/en-us/windows/fix-usb-c-problems-in-windows-f4e0e529-74f5-cdae-3194-43743f30eed2"
              );
    bank1_ab50();
    puVar4 = (undefined1 *)0x8008;
    common_0e08();
    cVar1 = '\f';
    do {
      bank1_ab84(cVar1);
      *puVar4 = 0;
      cVar1 = cVar1 + '\x01';
    } while (cVar1 != ' ');
    bank1_aa3b(0,0x20);
    uVar3 = common_4326(0);
    return uVar3;
  }
  cVar1 = bank1_aae8(&UNK_CODE_0ab5);
  if (cVar1 == '\0') {
    cVar1 = bank1_aae8(&UNK_CODE_0ab9);
    if (cVar1 == '\0') goto LAB_CODE_c629;
  }
  common_559a();
  uVar3 = bank1_aa0a();
  return uVar3;
}



/* FUNCTION bank1_c68f | CPU 0xc68f | body 0x145fa | file 0x145fe
 */

void bank1_c68f(void)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  
  common_0ca7(0,&UNK_CODE_0b93,1);
  if (((DAT_EXTMEM_0b94 != 1 || DAT_EXTMEM_0b93 != 0) &&
      (DAT_EXTMEM_0b94 != 0xe || DAT_EXTMEM_0b93 != 0)) &&
     (DAT_EXTMEM_0b94 != 0x14 || DAT_EXTMEM_0b93 != 0)) {
    bVar2 = DAT_EXTMEM_0b94 ^ 0x90;
    if (bVar2 == 0) {
      bVar2 = DAT_EXTMEM_0b93 ^ 1;
    }
    if (bVar2 == 0) {
      if (DAT_EXTMEM_07ff != 'i') {
        bank1_d34e(2);
        call_bank0_e7bc();
        bVar2 = bank1_d3bc();
        DAT_EXTMEM_0ace = bVar2 >> 1 & 0xf;
        if ((DAT_EXTMEM_0ace == 0) || (DAT_EXTMEM_0ace == 1)) {
          bank1_eee7(DAT_EXTMEM_0ace);
          common_54e9(0xf0,0x3a,0xff);
          call_bank0_e48f();
        }
      }
      DAT_EXTMEM_07ff = 'i';
    }
    else {
      bVar2 = DAT_EXTMEM_0b93 ^ 3;
      if (bVar2 == 0) {
        bVar2 = DAT_EXTMEM_0b94 ^ 0xe8;
      }
      if (bVar2 == 0) {
        call_bank0_e779();
        cVar3 = bank1_d395();
        if (cVar3 == '\0') {
          bank1_eee7();
          common_54e9(0xff,0x3a,0xff);
          call_bank0_e48f();
        }
        call_bank0_e788();
        bank1_d388(0xb402);
      }
    }
  }
  if ((DAT_EXTMEM_0b94 == 200 && DAT_EXTMEM_0b93 == 0) ||
     ((DAT_EXTMEM_0b93 == 2 && (DAT_EXTMEM_0b94 == 0x58)))) {
    bank1_cbdc();
  }
  bVar2 = 4 - (((DAT_EXTMEM_0b94 < 0xb0) << 7) >> 7);
  if (DAT_EXTMEM_0b93 < bVar2) {
    uVar1 = 3;
  }
  else {
    uVar1 = 4;
  }
  call_bank0_d125(DAT_EXTMEM_0b93 - bVar2,uVar1);
  return;
}



/* FUNCTION bank1_c81b | CPU 0xc81b | body 0x14786 | file 0x1478a
 */

void bank1_c81b(undefined1 *param_1)

{
  char cVar1;
  char cVar2;
  char cVar3;
  undefined1 uVar4;
  byte bVar5;
  
  cVar1 = '\0';
  do {
    cVar2 = cVar1;
    cVar3 = cVar2;
    uVar4 = common_0c0b(cVar2,2,2);
    bank1_c2a0();
    *param_1 = uVar4;
    cVar1 = cVar3 + '\x01';
  } while (cVar3 + '\x01' != '\x10');
  DAT_EXTMEM_09be = DAT_EXTMEM_09ae >> 4;
  DAT_EXTMEM_09bf = DAT_EXTMEM_09b8 & 0x1f;
  DAT_EXTMEM_09c0 = DAT_EXTMEM_09b7;
  DAT_EXTMEM_0acf = DAT_EXTMEM_09b9;
  uVar4 = DAT_EXTMEM_09b9;
  bank1_c2ca(DAT_EXTMEM_09b8,DAT_EXTMEM_09b9,DAT_EXTMEM_09ae);
  cVar1 = '\x05';
  do {
    cVar1 = cVar1 + -1;
  } while (cVar1 != '\0');
  DAT_EXTMEM_09c1 = bank1_c2ab();
  DAT_EXTMEM_0acf = DAT_EXTMEM_09ba;
  bVar5 = DAT_EXTMEM_09ba;
  bank1_c2ca(uVar4);
  cVar1 = '\x03';
  do {
    cVar1 = cVar1 + -1;
  } while (cVar1 != '\0');
  DAT_EXTMEM_09c2 = bank1_c2ab();
  DAT_EXTMEM_09c3 = bVar5 >> 1 & 3;
  bVar5 = bank1_c23c();
  if (((bVar5 >> 6 & 1) == 0) || ((DAT_EXTMEM_09ae >> 2 & 1) == 1)) {
    cVar1 = bank1_c287(2);
    cVar2 = cVar2 + '\x01';
    cVar1 = cVar1 + -1;
  }
  else {
    bank1_e5f4();
    if ((DAT_EXTMEM_09aa >> 6 & 1) == 0) {
      bank1_c2d4();
      common_0c29(0x80);
      cVar2 = '\x01';
      cVar1 = common_0c29(2,1);
      cVar2 = cVar2 + '\x01';
      cVar1 = cVar1 + -1;
    }
    else {
      bVar5 = DAT_EXTMEM_09aa;
      cVar1 = bank1_c287(0);
      common_0c29(cVar1 + '\x01',cVar2 + '\x01');
      if ((bVar5 >> 1 & 1) == 0) {
        return;
      }
      cVar2 = '\n';
      cVar1 = '\x01';
    }
  }
  common_0c29(cVar1,cVar2);
  return;
}



/* FUNCTION bank1_c8e1 | CPU 0xc8e1 | body 0x1484c | file 0x14850
 */

char bank1_c8e1(char *param_1)

{
  char cVar1;
  undefined1 uVar2;
  byte bVar3;
  byte bVar4;
  byte *pbVar5;
  
  bank1_aa24();
  cVar1 = bank1_a9ef();
  if ((cVar1 != 'P') && (cVar1 != 'Q')) {
    bank1_ab14();
    cVar1 = common_53da();
    return cVar1;
  }
  call_bank0_e6dc(1);
  uVar2 = bank1_a9e6();
  common_0dfc(9,0,0,0,uVar2);
  bank1_aa24();
  bank1_aa9a();
  DAT_INTMEM_3e = *param_1;
  DAT_INTMEM_3f = param_1[1];
  DAT_INTMEM_3d = 0;
  DAT_INTMEM_3c = 0;
  bVar3 = bank1_a9e6();
  DAT_EXTMEM_9007 = 0;
  bank1_aa23(bVar3,0x9008);
  bVar4 = bank1_a9ef();
  DAT_EXTMEM_0215 = bVar4 & 1;
  bVar4 = DAT_EXTMEM_9000;
  if ((bVar4 & 1) != 0) {
    bVar3 = bank1_a9e6();
    common_0dfc(0x6b,0,0,0);
  }
  DAT_INTMEM_3b = 0;
  while( true ) {
    common_0dbb(9);
    if (bVar3 <= DAT_INTMEM_3b) break;
    pbVar5 = (byte *)0x215;
    if (DAT_EXTMEM_0215 == 0) {
      pbVar5 = (byte *)CONCAT11(DAT_INTMEM_3e - ((CARRY1(DAT_INTMEM_3f,DAT_INTMEM_3b) << 7) >> 7),
                                DAT_INTMEM_3f + DAT_INTMEM_3b);
      bVar3 = *pbVar5;
    }
    else {
      common_0ce1(DAT_INTMEM_3c,DAT_INTMEM_3d | 2,DAT_INTMEM_3e,DAT_INTMEM_3f,0,0,0,DAT_INTMEM_3b);
      bVar3 = common_0c0b(BANK0_R7,BANK0_R6,BANK0_R5);
    }
    bank1_ab84();
    *pbVar5 = bVar3;
    DAT_INTMEM_3b = DAT_INTMEM_3b + 1;
  }
  return DAT_INTMEM_3b - bVar3;
}



/* FUNCTION bank1_c9a6 | CPU 0xc9a6 | body 0x14911 | file 0x14915
 */

undefined1 bank1_c9a6(byte *param_1)

{
  char cVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  char in_PSW;
  undefined1 *puVar4;
  
  cVar1 = '%';
  common_449a();
  if (cVar1 != '\0') {
    return DAT_EXTMEM_0214;
  }
  bank1_aa7d();
  if ((*param_1 >> 2 & 1) != 1) {
    uVar2 = common_53da(0,0x20,5);
    return uVar2;
  }
  bank1_aac2(0,2,0);
  if (in_PSW < '\0') {
    DAT_EXTMEM_0b7f = 1;
    uVar2 = 0;
    common_547d();
    common_4f07();
    puVar4 = &UNK_CODE_7003;
    if (DAT_EXTMEM_7003 == '\x10' && DAT_EXTMEM_7002 == '\0') {
      bank1_ab74();
      DAT_INTMEM_3b = '\0';
      do {
        bank1_aace(DAT_INTMEM_3b);
        *puVar4 = 0;
        DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
      } while (DAT_INTMEM_3b != ' ');
      DAT_INTMEM_3b = '\0';
      do {
        bank1_ab00(0x13);
        bank1_aace(DAT_INTMEM_3b + '\x04');
        *puVar4 = uVar2;
        DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
      } while (DAT_INTMEM_3b != '\x04');
      DAT_INTMEM_3b = '\0';
      do {
        bank1_ab00(0xf);
        bank1_aace(DAT_INTMEM_3b + '\b');
        *puVar4 = uVar2;
        DAT_INTMEM_3b = DAT_INTMEM_3b + '\x01';
      } while (DAT_INTMEM_3b != '\b');
      cVar1 = '\t';
      common_3c94();
      if (cVar1 != '\0') {
        bank1_abaf();
        common_53da();
      }
      uVar3 = 0;
      uVar2 = 0x6b;
    }
    else {
      common_559a();
      uVar3 = 0;
      uVar2 = 0x6b;
    }
  }
  else {
    common_559a();
    uVar3 = common_0dbb(0x6b);
    uVar2 = 0x6f;
  }
  uVar2 = common_0dfc(uVar3,uVar2);
  return uVar2;
}



/* FUNCTION bank1_ca64 | CPU 0xca64 | body 0x149cf | file 0x149d3
 */

void bank1_ca64(undefined1 *param_1)

{
  undefined1 uVar1;
  byte bVar2;
  char cVar3;
  byte *pbVar4;
  
  bVar2 = bank1_d375();
  if ((bVar2 >> 4 & 1) != 0) {
    cVar3 = bank1_d37e(0x10);
    if (cVar3 == '\0') {
      return;
    }
    bank1_e52f();
    return;
  }
  bVar2 = bank1_d375();
  if ((bVar2 >> 3 & 1) == 0) {
    bVar2 = bank1_d375();
    if ((bVar2 >> 2 & 1) == 0) {
      bVar2 = bank1_d375();
      if ((bVar2 >> 1 & 1) == 0) {
        return;
      }
      bank1_d34b(2);
      call_bank0_e7bc();
      cVar3 = bank1_d3bc();
      if (-1 < cVar3) {
        return;
      }
      bVar2 = bank1_d39e();
      bank1_cb13(bVar2 | 0x40);
      uVar1 = bank1_d3c5();
      *param_1 = uVar1;
      call_bank0_e7d5(0xf);
      bank1_d38e(0xb402);
      bank1_eee7();
      uVar1 = 0xce;
    }
    else {
      bank1_d34b(4);
      call_bank0_e7bc();
      cVar3 = bank1_d3bc();
      if (-1 < cVar3) {
        return;
      }
      bVar2 = bank1_d39e();
      bank1_cb13(bVar2 & 0xbf);
      bank1_d3ac();
      pbVar4 = &DAT_EXTMEM_c659;
      bVar2 = DAT_EXTMEM_c659;
      if ((bVar2 & 1) != 1) {
        bVar2 = bank1_d3c5();
        *pbVar4 = bVar2;
        bank1_eeab(1);
        bVar2 = bank1_d3c5();
        *pbVar4 = bVar2 | 1;
      }
      bank1_d38e(0xb402);
      bank1_eee7();
      uVar1 = 0xbc;
    }
  }
  else {
    cVar3 = bank1_d37e(8);
    if (cVar3 == '\0') {
      return;
    }
    bank1_ee1e();
    bank1_eee7();
    uVar1 = 0xb3;
  }
  common_54e9(uVar1,0x3a,0xff);
  return;
}



/* FUNCTION bank1_cb13 | CPU 0xcb13 | body 0x14a7e | file 0x14a82
 */

void bank1_cb13(void)

{
  common_0c29();
  call_bank0_e736(0,99,1);
  return;
}



/* FUNCTION bank1_cb20 | CPU 0xcb20 | body 0x14a8b | file 0x14a8f
 */

void bank1_cb20(void)

{
  char cVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  
  bVar3 = bank1_9732();
  DAT_EXTMEM_0a8b = bVar3 & 0xf;
  if (DAT_EXTMEM_0a8b != DAT_EXTMEM_074c) {
    if (DAT_EXTMEM_0a8b != 2) {
      bank1_cbce(0x87,0x23);
    }
    DAT_EXTMEM_074c = DAT_EXTMEM_0a8b;
  }
  bVar3 = bank1_973b();
  DAT_EXTMEM_0a8b = bVar3 & 0xf;
  if (DAT_EXTMEM_0a8b != DAT_EXTMEM_074d) {
    if (DAT_EXTMEM_0a8b != 2) {
      bank1_cbce(0x92,0x23);
    }
    DAT_EXTMEM_074d = DAT_EXTMEM_0a8b;
  }
  bVar3 = DAT_EXTMEM_076f;
  bVar2 = DAT_EXTMEM_0770;
  if (DAT_EXTMEM_0770 != 0 || DAT_EXTMEM_076f != 0) {
    bank1_9835();
    bVar4 = 0x13 - (((bVar2 < 0x89) << 7) >> 7);
    if (bVar4 <= bVar3) {
      common_54e9(bVar3 - bVar4,0x9d,0x23,0xff);
      bank1_e2ab();
    }
  }
  if (DAT_EXTMEM_070e != '\0') {
    bank1_ee4c();
    bVar4 = DAT_EXTMEM_078c - bVar2;
    bVar3 = DAT_EXTMEM_078b - (bVar3 - (((DAT_EXTMEM_078c < bVar2) << 7) >> 7));
    cVar1 = ((bVar4 < 3) << 7) >> 7;
    if ((byte)-cVar1 <= bVar3) {
      bank1_e675(bVar3 + cVar1);
      bank1_ee4c();
      DAT_EXTMEM_078b = bVar3;
      DAT_EXTMEM_078c = bVar4;
    }
  }
  if (DAT_EXTMEM_074b != '\0') {
    bank1_cebf();
  }
  return;
}



/* FUNCTION bank1_cbce | CPU 0xcbce | body 0x14b39 | file 0x14b3d
 */

void bank1_cbce(void)

{
  common_54e9(0xff);
  common_5365(DAT_EXTMEM_0a8b);
  return;
}



/* FUNCTION bank1_cbdc | CPU 0xcbdc | body 0x14b47 | file 0x14b4b
 */

void bank1_cbdc(void)

{
  undefined1 uVar1;
  byte bVar2;
  
  common_54e9(0x1b,0x3b,0xff);
  if (DAT_EXTMEM_0ae5 == '\0') {
    uVar1 = 0x28;
  }
  else {
    uVar1 = 0x22;
  }
  common_54e9(uVar1,0x3b,0xff);
  common_54e9(0x2e,0x3b,0xff);
  if (DAT_EXTMEM_0771 == '\x01') {
    uVar1 = 0x33;
  }
  else {
    uVar1 = 0x35;
  }
  common_54e9(uVar1,0x3b,0xff);
  if (((DAT_EXTMEM_0819 & 1) == 0) || ((DAT_EXTMEM_0819 >> 1 & 1) == 0)) {
    uVar1 = 0x3b;
  }
  else {
    uVar1 = 0x37;
  }
  common_54e9(uVar1,0x3b,0xff);
  bank1_d3de();
  common_54e9();
  call_bank0_e779();
  bVar2 = DAT_EXTMEM_e765;
  if ((bVar2 >> 1 & 1) != 0) {
    bVar2 = bank1_cc89(0x47,0x3b,0xff);
    common_5365(bVar2 & 0xf);
    bVar2 = bank1_cc89(0x55,0x3b,0xff);
    common_5365(bVar2 >> 4);
    bank1_d3de();
  }
  common_54e9();
  common_54e9(0x70,0x3b,0xff);
  uVar1 = bank1_d395();
  common_5365(uVar1);
  bank1_d3de();
  common_54e9();
  call_bank0_e788();
  return;
}



/* FUNCTION bank1_cc89 | CPU 0xcc89 | body 0x14bf4 | file 0x14bf8
 */

void bank1_cc89(void)

{
  common_54e9();
  common_0c0b(0x92,0x40,2);
  return;
}



/* FUNCTION bank1_cc96 | CPU 0xcc96 | body 0x14c01 | file 0x14c05
 */

void bank1_cc96(char param_1)

{
  char cVar1;
  byte bVar2;
  byte *pbVar3;
  
  if (DAT_EXTMEM_023f == '\0') {
    bank1_c0d4();
    bank1_bfe1();
    bank1_bfee(0x1a,param_1 + '\x01');
    call_bank0_e7bc();
    cVar1 = 'A';
    DAT_EXTMEM_0acf = bank1_c003(0x41);
    DAT_EXTMEM_0ad0 = common_0c0b(cVar1 + -1);
    bVar2 = common_0c0b(0x43);
    if ((bVar2 & 0x80) != 0) {
      if (DAT_EXTMEM_0acf == '\0') {
        for (pbVar3 = BYTE_ARRAY_CODE_ccda; (*pbVar3 != 0 || (pbVar3[1] != 0)); pbVar3 = pbVar3 + 3)
        {
          if (pbVar3[2] == DAT_EXTMEM_0ad0) goto LAB_CODE_0e42;
        }
        pbVar3 = pbVar3 + 2;
LAB_CODE_0e42:
                    /* WARNING: Could not recover jumptable at 0x0e4c. Too many branches */
                    /* WARNING: Treating indirect jump as call */
        (**(code **)pbVar3)();
        return;
      }
      bank1_ef1d();
    }
  }
  return;
}



/* FUNCTION bank1_ce09 | CPU 0xce09 | body 0x14d74 | file 0x14d78
 */

void bank1_ce09(undefined2 param_1)

{
  char cVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined2 uVar4;
  
  uVar3 = (undefined1)((ushort)param_1 >> 8);
  bank1_edce();
  cVar1 = bank1_9a4d();
  uVar4 = CONCAT11(uVar3,cVar1 + -0x48);
  bank1_97c3(uVar4);
  uVar3 = (undefined1)((ushort)uVar4 >> 8);
  bank1_9a54();
  DAT_INTMEM_4e = common_0c0b();
  cVar1 = bank1_9a4d();
  bank1_97c3(CONCAT11(uVar3,cVar1 + -0x58));
  bank1_9a54();
  DAT_EXTMEM_0773 = common_0c0b();
  uVar3 = 7;
  cVar1 = bank1_9a4d();
  bVar2 = 0;
  bank1_97c3(CONCAT11(uVar3,cVar1 + -0x50));
  bank1_9a54(bVar2 >> 7);
  common_0e29(".com.tw/zh-Hant/contactus");
  if ((((DAT_EXTMEM_0786 == '\0') || ((DAT_EXTMEM_0773 & 0x60) != 0x60)) &&
      ((DAT_INTMEM_4e >> 4 & 1) != 0)) &&
     (((DAT_EXTMEM_0773 & 0xc0) == 0x40 ||
      ((((DAT_EXTMEM_0773 >> 2 & 1) != 0 &&
        (((DAT_EXTMEM_0711 != '\0' && (DAT_EXTMEM_0711 != '\x01')) ||
         ((DAT_EXTMEM_0773 >> 4 & 1) != 1)))) &&
       (((DAT_EXTMEM_0711 != '\x02' && (DAT_EXTMEM_0711 != '\x03')) ||
        ((DAT_EXTMEM_0773 >> 4 & 1) != 0)))))))) {
    if ((DAT_EXTMEM_0773 & 0x60) == 0x60) {
      bank1_eb85();
      return;
    }
    if ((DAT_EXTMEM_0773 & 1) == 0) {
      bank1_eaa9();
    }
    else if (((DAT_EXTMEM_0773 >> 6 & 1) == 0) || ((DAT_EXTMEM_0773 >> 1 & 0xf) == 0)) {
      bank1_b270(DAT_EXTMEM_0773);
      return;
    }
  }
  return;
}



/* FUNCTION bank1_cebf | CPU 0xcebf | body 0x14e2a | file 0x14e2e
 */

void bank1_cebf(void)

{
  byte bVar1;
  byte bVar2;
  undefined1 uVar3;
  undefined *puVar4;
  
  bank1_ed79();
  if (BANK0_R7 != '\x01') {
    DAT_EXTMEM_074b = 0;
    DAT_EXTMEM_0a8c = DAT_EXTMEM_09c8;
    DAT_EXTMEM_0a8e = DAT_EXTMEM_09ca;
    DAT_EXTMEM_0a8d = DAT_EXTMEM_0799 & 0x7f;
    if (BANK0_R7 == '\x02') {
      DAT_EXTMEM_0a8f = DAT_EXTMEM_09cb | 2;
    }
    else {
      DAT_EXTMEM_0a8f = DAT_EXTMEM_09cb & 0xfb;
      if ((DAT_EXTMEM_09cb & 1) == 0) {
        if (DAT_EXTMEM_0a8d == 0) {
          DAT_EXTMEM_0a8f = DAT_EXTMEM_0a8f | 4;
        }
        puVar4 = &UNK_CODE_0a8d;
        bVar2 = DAT_EXTMEM_0a8d;
        if (0x40 < DAT_EXTMEM_0a8d) {
          bVar2 = 0x40;
        }
        for (bVar1 = 0; bVar1 < bVar2; bVar1 = bVar1 + 1) {
          uVar3 = bank1_9849();
          bank1_98c2();
          *puVar4 = uVar3;
        }
      }
      else if (DAT_EXTMEM_079a != '\0') {
        DAT_EXTMEM_0a8f = DAT_EXTMEM_0a8f | 4;
      }
    }
    DAT_EXTMEM_0a8f = DAT_EXTMEM_0a8f & 0x7f;
    DAT_EXTMEM_09c8 = DAT_EXTMEM_0a8c;
    DAT_EXTMEM_09c9 = DAT_EXTMEM_0a8d;
    bank1_994e(&UNK_CODE_0a8e,DAT_EXTMEM_0a8f);
    common_0c29();
  }
  return;
}



/* FUNCTION bank1_cf75 | CPU 0xcf75 | body 0x14ee0 | file 0x14ee4
 */

void bank1_cf75(void)

{
  common_0dc7(&UNK_CODE_0b49);
  common_0de0(&UNK_CODE_0b4f);
  common_0d65();
  return;
}



/* FUNCTION bank1_cf85 | CPU 0xcf85 | body 0x14ef0 | file 0x14ef4
 */

void bank1_cf85(undefined1 param_1,short param_2)

{
  byte *pbVar1;
  
  *(undefined1 *)(param_2 + 1) = param_1;
  *(undefined1 *)(param_2 + 2) = 0;
  *(undefined1 *)(param_2 + 3) = 0;
  *(undefined1 *)(param_2 + 4) = 0x7f;
  pbVar1 = (byte *)(param_2 + 5);
  *pbVar1 = 0;
  *pbVar1 = *pbVar1 & 0xef | 0x10;
  DAT_EXTMEM_c8b8 = 1;
  return;
}



/* FUNCTION bank1_cf8e | CPU 0xcf8e | body 0x14ef9 | file 0x14efd
 */

void bank1_cf8e(undefined1 param_1,short param_2)

{
  byte *pbVar1;
  
  *(undefined1 *)(param_2 + 1) = param_1;
  pbVar1 = (byte *)(param_2 + 2);
  *pbVar1 = 0;
  *pbVar1 = *pbVar1 & 0xef | 0x10;
  DAT_EXTMEM_c8b8 = 1;
  return;
}



/* FUNCTION bank1_cf8f | CPU 0xcf8f | body 0x14efa | file 0x14efe
 */

void bank1_cf8f(undefined1 param_1,undefined1 *param_2)

{
  byte *pbVar1;
  
  *param_2 = param_1;
  pbVar1 = param_2 + 1;
  *pbVar1 = 0;
  *pbVar1 = *pbVar1 & 0xef | 0x10;
  DAT_EXTMEM_c8b8 = 1;
  return;
}



/* FUNCTION bank1_cfa0 | CPU 0xcfa0 | body 0x14f0b | file 0x14f0f
 */

void bank1_cfa0(void)

{
  common_0de0(&UNK_CODE_0b4f);
  common_0dc7(&UNK_CODE_0b49);
  common_0cee();
  common_0d65(0,0,0,0x80);
  return;
}



/* FUNCTION bank1_cfb9 | CPU 0xcfb9 | body 0x14f24 | file 0x14f28
 */

undefined1 bank1_cfb9(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_ea81;
  DAT_EXTMEM_0004 = bVar1 & 1;
  common_0dc7(0xea82);
  common_0e08(&UNK_CODE_0b49);
  return 0;
}



/* FUNCTION bank1_cfd1 | CPU 0xcfd1 | body 0x14f3c | file 0x14f40
 */

void bank1_cfd1(void)

{
  DAT_EXTMEM_c8b0 = 0xea;
  DAT_EXTMEM_c8b1 = 0;
  return;
}



/* FUNCTION bank1_cfd3 | CPU 0xcfd3 | body 0x14f3e | file 0x14f42
 */

void bank1_cfd3(undefined1 param_1)

{
  DAT_EXTMEM_c8b0 = param_1;
  DAT_EXTMEM_c8b1 = 0;
  return;
}



/* FUNCTION bank1_cfdb | CPU 0xcfdb | body 0x14f46 | file 0x14f4a
 */

char bank1_cfdb(char param_1)

{
  char cVar1;
  
  common_0dc7(&UNK_CODE_0b4f);
  cVar1 = BANK0_R7;
  common_0dc7(&UNK_CODE_0b49,BANK0_R7);
  return param_1 - cVar1;
}



/* FUNCTION bank1_cfed | CPU 0xcfed | body 0x14f58 | file 0x14f5c
 */

char bank1_cfed(char param_1)

{
  common_0dc7();
  return param_1 + '\x01';
}



/* FUNCTION bank1_cff8 | CPU 0xcff8 | body 0x14f63 | file 0x14f67
 */

void bank1_cff8(undefined1 param_1)

{
  common_0e08(param_1,param_1,param_1,param_1);
  return;
}



/* FUNCTION bank1_cfff | CPU 0xcfff | body 0x14f6a | file 0x14f6e
 */

void bank1_cfff(void)

{
  byte bVar1;
  
  bVar1 = DAT_EXTMEM_c805;
  DAT_EXTMEM_c805 = bVar1 & 0xf9 | 2;
  return;
}



