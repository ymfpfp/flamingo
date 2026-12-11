/* Ghidra 8051 C-like reconstruction. Types/ABI are inferred.
 * This is analysis pseudocode, not a buildable replacement firmware.
 * See functions.json and instructions.asm for original bytes and ranges. */
#include "../../../decompiler_types.h"

/* FUNCTION bank0_call_dispatch | CPU 0x0300 | body 0x00300 | file 0x00304
 */

void bank0_call_dispatch(void)

{
  BANK1_R0 = 10;
  DAT_SFR_96 = 0;
  return;
}



/* FUNCTION common_030a | CPU 0x030a | body 0x0030a | file 0x0030e
 */

void common_030a(void)

{
  BANK1_R0 = 10;
  DAT_SFR_96 = 0;
  return;
}



/* FUNCTION bank1_call_dispatch | CPU 0x0311 | body 0x00311 | file 0x00315
 */

void bank1_call_dispatch(void)

{
  BANK1_R0 = 0x1b;
  DAT_SFR_96 = 1;
  return;
}



/* FUNCTION call_bank0_cb53 | CPU 0x0322 | body 0x00322 | file 0x00326
 * Bank trampoline: call bank0 CPU 0xcb53 through synthetic RET.
 */

void call_bank0_cb53(void)

{
  bank0_call_dispatch(bank0_cb53);
  return;
}



/* FUNCTION call_bank0_b457 | CPU 0x0327 | body 0x00327 | file 0x0032b
 * Bank trampoline: call bank0 CPU 0xb457 through synthetic RET.
 */

void call_bank0_b457(void)

{
  bank0_call_dispatch(bank0_b457);
  return;
}



/* FUNCTION call_bank0_928d | CPU 0x032c | body 0x0032c | file 0x00330
 * Bank trampoline: call bank0 CPU 0x928d through synthetic RET.
 */

void call_bank0_928d(void)

{
  bank0_call_dispatch(bank0_928d);
  return;
}



/* FUNCTION call_bank0_c2db | CPU 0x0331 | body 0x00331 | file 0x00335
 * Bank trampoline: call bank0 CPU 0xc2db through synthetic RET.
 */

void call_bank0_c2db(void)

{
  bank0_call_dispatch(bank0_c2db);
  return;
}



/* FUNCTION call_bank0_be9a | CPU 0x0336 | body 0x00336 | file 0x0033a
 * Bank trampoline: call bank0 CPU 0xbe9a through synthetic RET.
 */

void call_bank0_be9a(void)

{
  bank0_call_dispatch(bank0_be9a);
  return;
}



/* FUNCTION call_bank0_ce86 | CPU 0x033b | body 0x0033b | file 0x0033f
 * Bank trampoline: call bank0 CPU 0xce86 through synthetic RET.
 */

void call_bank0_ce86(void)

{
  bank0_call_dispatch(bank0_ce86);
  return;
}



/* FUNCTION call_bank0_be18 | CPU 0x0340 | body 0x00340 | file 0x00344
 * Bank trampoline: call bank0 CPU 0xbe18 through synthetic RET.
 */

void call_bank0_be18(void)

{
  bank0_call_dispatch(bank0_be18);
  return;
}



/* FUNCTION call_bank0_9a9c | CPU 0x0345 | body 0x00345 | file 0x00349
 * Bank trampoline: call bank0 CPU 0x9a9c through synthetic RET.
 */

void call_bank0_9a9c(void)

{
  bank0_call_dispatch(bank0_9a9c);
  return;
}



/* FUNCTION call_bank0_c4fd | CPU 0x034a | body 0x0034a | file 0x0034e
 * Bank trampoline: call bank0 CPU 0xc4fd through synthetic RET.
 */

void call_bank0_c4fd(void)

{
  bank0_call_dispatch(bank0_c4fd);
  return;
}



/* FUNCTION call_bank0_e87e | CPU 0x034f | body 0x0034f | file 0x00353
 * Bank trampoline: call bank0 CPU 0xe87e through synthetic RET.
 */

void call_bank0_e87e(void)

{
  bank0_call_dispatch(bank0_e87e);
  return;
}



/* FUNCTION call_bank0_e810 | CPU 0x0354 | body 0x00354 | file 0x00358
 * Bank trampoline: call bank0 CPU 0xe810 through synthetic RET.
 */

void call_bank0_e810(void)

{
  bank0_call_dispatch(bank0_e810);
  return;
}



/* FUNCTION call_bank0_e5ed | CPU 0x0359 | body 0x00359 | file 0x0035d
 * Bank trampoline: call bank0 CPU 0xe5ed through synthetic RET.
 */

void call_bank0_e5ed(void)

{
  bank0_call_dispatch(bank0_e5ed);
  return;
}



/* FUNCTION call_bank0_e89a | CPU 0x035e | body 0x0035e | file 0x00362
 * Bank trampoline: call bank0 CPU 0xe89a through synthetic RET.
 */

void call_bank0_e89a(void)

{
  bank0_call_dispatch(bank0_e89a);
  return;
}



/* FUNCTION call_bank0_dcb7 | CPU 0x0363 | body 0x00363 | file 0x00367
 * Bank trampoline: call bank0 CPU 0xdcb7 through synthetic RET.
 */

void call_bank0_dcb7(void)

{
  bank0_call_dispatch(bank0_dcb7);
  return;
}



/* FUNCTION call_bank0_e8a0 | CPU 0x0368 | body 0x00368 | file 0x0036c
 * Bank trampoline: call bank0 CPU 0xe8a0 through synthetic RET.
 */

void call_bank0_e8a0(void)

{
  bank0_call_dispatch(bank0_e8a0);
  return;
}



/* FUNCTION call_bank0_e8a1 | CPU 0x036d | body 0x0036d | file 0x00371
 * Bank trampoline: call bank0 CPU 0xe8a1 through synthetic RET.
 */

void call_bank0_e8a1(void)

{
  bank0_call_dispatch(bank0_e8a1);
  return;
}



/* FUNCTION call_bank0_e883 | CPU 0x0372 | body 0x00372 | file 0x00376
 * Bank trampoline: call bank0 CPU 0xe883 through synthetic RET.
 */

void call_bank0_e883(void)

{
  bank0_call_dispatch(bank0_e883);
  return;
}



/* FUNCTION call_bank0_e872 | CPU 0x0377 | body 0x00377 | file 0x0037b
 * Bank trampoline: call bank0 CPU 0xe872 through synthetic RET.
 */

void call_bank0_e872(void)

{
  bank0_call_dispatch(bank0_e872);
  return;
}



/* FUNCTION call_bank0_e878 | CPU 0x037c | body 0x0037c | file 0x00380
 * Bank trampoline: call bank0 CPU 0xe878 through synthetic RET.
 */

void call_bank0_e878(void)

{
  bank0_call_dispatch(bank0_e878);
  return;
}



/* FUNCTION call_bank0_e81a | CPU 0x0381 | body 0x00381 | file 0x00385
 * Bank trampoline: call bank0 CPU 0xe81a through synthetic RET.
 */

void call_bank0_e81a(void)

{
  bank0_call_dispatch(bank0_e81a);
  return;
}



/* FUNCTION call_bank0_d88a | CPU 0x0386 | body 0x00386 | file 0x0038a
 * Bank trampoline: call bank0 CPU 0xd88a through synthetic RET.
 */

void call_bank0_d88a(void)

{
  bank0_call_dispatch(bank0_d88a);
  return;
}



/* FUNCTION call_bank0_c8a3 | CPU 0x038b | body 0x0038b | file 0x0038f
 * Bank trampoline: call bank0 CPU 0xc8a3 through synthetic RET.
 */

void call_bank0_c8a3(void)

{
  bank0_call_dispatch(bank0_c8a3);
  return;
}



/* FUNCTION call_bank0_da04 | CPU 0x0390 | body 0x00390 | file 0x00394
 * Bank trampoline: call bank0 CPU 0xda04 through synthetic RET.
 */

void call_bank0_da04(void)

{
  bank0_call_dispatch(bank0_da04);
  return;
}



/* FUNCTION call_bank0_d784 | CPU 0x0395 | body 0x00395 | file 0x00399
 * Bank trampoline: call bank0 CPU 0xd784 through synthetic RET.
 */

void call_bank0_d784(void)

{
  bank0_call_dispatch(bank0_d784);
  return;
}



/* FUNCTION call_bank0_d8ca | CPU 0x039a | body 0x0039a | file 0x0039e
 * Bank trampoline: call bank0 CPU 0xd8ca through synthetic RET.
 */

void call_bank0_d8ca(void)

{
  bank0_call_dispatch(bank0_d8ca);
  return;
}



/* FUNCTION call_bank0_ca31 | CPU 0x039f | body 0x0039f | file 0x003a3
 * Bank trampoline: call bank0 CPU 0xca31 through synthetic RET.
 */

void call_bank0_ca31(void)

{
  bank0_call_dispatch(bank0_ca31);
  return;
}



/* FUNCTION call_bank1_89db | CPU 0x03a4 | body 0x003a4 | file 0x003a8
 * Bank trampoline: call bank1 CPU 0x89db through synthetic RET.
 */

void call_bank1_89db(void)

{
  bank1_call_dispatch(0x89db);
  return;
}



/* FUNCTION call_bank1_ef22 | CPU 0x03a9 | body 0x003a9 | file 0x003ad
 * Bank trampoline: call bank1 CPU 0xef22 through synthetic RET.
 */

void call_bank1_ef22(void)

{
  bank1_call_dispatch(&UNK_CODE_ef22);
  return;
}



/* FUNCTION call_bank1_a335 | CPU 0x03ae | body 0x003ae | file 0x003b2
 * Bank trampoline: call bank1 CPU 0xa335 through synthetic RET.
 */

void call_bank1_a335(void)

{
  bank1_call_dispatch(0xa335);
  return;
}



/* FUNCTION call_bank1_bdac | CPU 0x03b3 | body 0x003b3 | file 0x003b7
 * Bank trampoline: call bank1 CPU 0xbdac through synthetic RET.
 */

void call_bank1_bdac(void)

{
  bank1_call_dispatch(0xbdac);
  return;
}



/* FUNCTION call_bank1_de24 | CPU 0x03b8 | body 0x003b8 | file 0x003bc
 * Bank trampoline: call bank1 CPU 0xde24 through synthetic RET.
 */

void call_bank1_de24(void)

{
  bank1_call_dispatch(0xde24);
  return;
}



/* FUNCTION call_bank1_e16c | CPU 0x03bd | body 0x003bd | file 0x003c1
 * Bank trampoline: call bank1 CPU 0xe16c through synthetic RET.
 */

void call_bank1_e16c(void)

{
  bank1_call_dispatch(0xe16c);
  return;
}



/* FUNCTION call_bank1_ef26 | CPU 0x03c2 | body 0x003c2 | file 0x003c6
 * Bank trampoline: call bank1 CPU 0xef26 through synthetic RET.
 */

void call_bank1_ef26(void)

{
  bank1_call_dispatch(&UNK_CODE_ef26);
  return;
}



/* FUNCTION call_bank1_e635 | CPU 0x03c7 | body 0x003c7 | file 0x003cb
 * Bank trampoline: call bank1 CPU 0xe635 through synthetic RET.
 */

void call_bank1_e635(void)

{
  bank1_call_dispatch(0xe635);
  return;
}



/* FUNCTION call_bank1_d507 | CPU 0x03cc | body 0x003cc | file 0x003d0
 * Bank trampoline: call bank1 CPU 0xd507 through synthetic RET.
 */

void call_bank1_d507(void)

{
  bank1_call_dispatch(0xd507);
  return;
}



/* FUNCTION call_bank1_c5b9 | CPU 0x03d1 | body 0x003d1 | file 0x003d5
 * Bank trampoline: call bank1 CPU 0xc5b9 through synthetic RET.
 */

void call_bank1_c5b9(void)

{
  bank1_call_dispatch(0xc5b9);
  return;
}



/* FUNCTION call_bank1_ef2a | CPU 0x03d6 | body 0x003d6 | file 0x003da
 * Bank trampoline: call bank1 CPU 0xef2a through synthetic RET.
 */

void call_bank1_ef2a(void)

{
  bank1_call_dispatch(&UNK_CODE_ef2a);
  return;
}



/* FUNCTION call_bank1_e063 | CPU 0x03db | body 0x003db | file 0x003df
 * Bank trampoline: call bank1 CPU 0xe063 through synthetic RET.
 */

void call_bank1_e063(void)

{
  bank1_call_dispatch(0xe063);
  return;
}



/* FUNCTION call_bank1_c9a6 | CPU 0x03e0 | body 0x003e0 | file 0x003e4
 * Bank trampoline: call bank1 CPU 0xc9a6 through synthetic RET.
 */

void call_bank1_c9a6(void)

{
  bank1_call_dispatch(0xc9a6);
  return;
}



/* FUNCTION call_bank1_ec93 | CPU 0x03e5 | body 0x003e5 | file 0x003e9
 * Bank trampoline: call bank1 CPU 0xec93 through synthetic RET.
 */

void call_bank1_ec93(void)

{
  bank1_call_dispatch(&UNK_CODE_ec93);
  return;
}



/* FUNCTION call_bank1_c8e1 | CPU 0x03ea | body 0x003ea | file 0x003ee
 * Bank trampoline: call bank1 CPU 0xc8e1 through synthetic RET.
 */

void call_bank1_c8e1(void)

{
  bank1_call_dispatch(0xc8e1);
  return;
}



/* FUNCTION call_bank1_dcfb | CPU 0x03ef | body 0x003ef | file 0x003f3
 * Bank trampoline: call bank1 CPU 0xdcfb through synthetic RET.
 */

void call_bank1_dcfb(void)

{
  bank1_call_dispatch(0xdcfb);
  return;
}



/* FUNCTION call_bank1_ddc2 | CPU 0x03f4 | body 0x003f4 | file 0x003f8
 * Bank trampoline: call bank1 CPU 0xddc2 through synthetic RET.
 */

void call_bank1_ddc2(void)

{
  bank1_call_dispatch(0xddc2);
  return;
}



/* FUNCTION call_bank1_da7f | CPU 0x03f9 | body 0x003f9 | file 0x003fd
 * Bank trampoline: call bank1 CPU 0xda7f through synthetic RET.
 */

void call_bank1_da7f(void)

{
  bank1_call_dispatch(0xda7f);
  return;
}



/* FUNCTION call_bank1_bc94 | CPU 0x03fe | body 0x003fe | file 0x00402
 * Bank trampoline: call bank1 CPU 0xbc94 through synthetic RET.
 */

void call_bank1_bc94(void)

{
  bank1_call_dispatch(0xbc94);
  return;
}



/* FUNCTION call_bank1_e861 | CPU 0x0403 | body 0x00403 | file 0x00407
 * Bank trampoline: call bank1 CPU 0xe861 through synthetic RET.
 */

void call_bank1_e861(void)

{
  bank1_call_dispatch(0xe861);
  return;
}



/* FUNCTION call_bank1_dbc8 | CPU 0x0408 | body 0x00408 | file 0x0040c
 * Bank trampoline: call bank1 CPU 0xdbc8 through synthetic RET.
 */

void call_bank1_dbc8(void)

{
  bank1_call_dispatch(0xdbc8);
  return;
}



/* FUNCTION call_bank0_e547 | CPU 0x040d | body 0x0040d | file 0x00411
 * Bank trampoline: call bank0 CPU 0xe547 through synthetic RET.
 */

void call_bank0_e547(void)

{
  bank0_call_dispatch(bank0_e547);
  return;
}



/* FUNCTION call_bank0_e55f | CPU 0x0412 | body 0x00412 | file 0x00416
 * Bank trampoline: call bank0 CPU 0xe55f through synthetic RET.
 */

void call_bank0_e55f(void)

{
  bank0_call_dispatch(bank0_e55f);
  return;
}



/* FUNCTION call_bank0_e577 | CPU 0x0417 | body 0x00417 | file 0x0041b
 * Bank trampoline: call bank0 CPU 0xe577 through synthetic RET.
 */

void call_bank0_e577(void)

{
  bank0_call_dispatch(bank0_e577);
  return;
}



/* FUNCTION call_bank0_e58f | CPU 0x041c | body 0x0041c | file 0x00420
 * Bank trampoline: call bank0 CPU 0xe58f through synthetic RET.
 */

void call_bank0_e58f(void)

{
  bank0_call_dispatch(bank0_e58f);
  return;
}



/* FUNCTION call_bank0_e67d | CPU 0x0421 | body 0x00421 | file 0x00425
 * Bank trampoline: call bank0 CPU 0xe67d through synthetic RET.
 */

void call_bank0_e67d(void)

{
  bank0_call_dispatch(bank0_e67d);
  return;
}



/* FUNCTION call_bank0_e43a | CPU 0x0426 | body 0x00426 | file 0x0042a
 * Bank trampoline: call bank0 CPU 0xe43a through synthetic RET.
 */

void call_bank0_e43a(void)

{
  bank0_call_dispatch(bank0_e43a);
  return;
}



/* FUNCTION call_bank0_8fff | CPU 0x042b | body 0x0042b | file 0x0042f
 * Bank trampoline: call bank0 CPU 0x8fff through synthetic RET.
 */

void call_bank0_8fff(void)

{
  bank0_call_dispatch(0x8fff);
  return;
}



/* FUNCTION call_bank0_ca92 | CPU 0x0430 | body 0x00430 | file 0x00434
 * Bank trampoline: call bank0 CPU 0xca92 through synthetic RET.
 */

void call_bank0_ca92(void)

{
  bank0_call_dispatch(bank0_ca92);
  return;
}



/* FUNCTION call_bank0_d02e | CPU 0x0435 | body 0x00435 | file 0x00439
 * Bank trampoline: call bank0 CPU 0xd02e through synthetic RET.
 */

void call_bank0_d02e(void)

{
  bank0_call_dispatch(bank0_d02e);
  return;
}



/* FUNCTION call_bank0_e5a7 | CPU 0x043a | body 0x0043a | file 0x0043e
 * Bank trampoline: call bank0 CPU 0xe5a7 through synthetic RET.
 */

void call_bank0_e5a7(void)

{
  bank0_call_dispatch(bank0_e5a7);
  return;
}



/* FUNCTION call_bank0_e255 | CPU 0x043f | body 0x0043f | file 0x00443
 * Bank trampoline: call bank0 CPU 0xe255 through synthetic RET.
 */

void call_bank0_e255(void)

{
  bank0_call_dispatch(bank0_e255);
  return;
}



/* FUNCTION call_bank0_a8e2 | CPU 0x0444 | body 0x00444 | file 0x00448
 * Bank trampoline: call bank0 CPU 0xa8e2 through synthetic RET.
 */

void call_bank0_a8e2(void)

{
  bank0_call_dispatch(bank0_a8e2);
  return;
}



/* FUNCTION call_bank0_dd23 | CPU 0x0449 | body 0x00449 | file 0x0044d
 * Bank trampoline: call bank0 CPU 0xdd23 through synthetic RET.
 */

void call_bank0_dd23(void)

{
  bank0_call_dispatch(bank0_dd23);
  return;
}



/* FUNCTION call_bank0_e85c | CPU 0x044e | body 0x0044e | file 0x00452
 * Bank trampoline: call bank0 CPU 0xe85c through synthetic RET.
 */

void call_bank0_e85c(void)

{
  bank0_call_dispatch(bank0_e85c);
  return;
}



/* FUNCTION call_bank0_e841 | CPU 0x0453 | body 0x00453 | file 0x00457
 * Bank trampoline: call bank0 CPU 0xe841 through synthetic RET.
 */

void call_bank0_e841(void)

{
  bank0_call_dispatch(bank0_e841);
  return;
}



/* FUNCTION call_bank0_e695 | CPU 0x0458 | body 0x00458 | file 0x0045c
 * Bank trampoline: call bank0 CPU 0xe695 through synthetic RET.
 */

void call_bank0_e695(void)

{
  bank0_call_dispatch(bank0_e695);
  return;
}



/* FUNCTION call_bank0_c76f | CPU 0x045d | body 0x0045d | file 0x00461
 * Bank trampoline: call bank0 CPU 0xc76f through synthetic RET.
 */

void call_bank0_c76f(void)

{
  bank0_call_dispatch(bank0_c76f);
  return;
}



/* FUNCTION call_bank0_ccca | CPU 0x0462 | body 0x00462 | file 0x00466
 * Bank trampoline: call bank0 CPU 0xccca through synthetic RET.
 */

void call_bank0_ccca(void)

{
  bank0_call_dispatch(bank0_ccca);
  return;
}



/* FUNCTION call_bank0_e4c7 | CPU 0x0467 | body 0x00467 | file 0x0046b
 * Bank trampoline: call bank0 CPU 0xe4c7 through synthetic RET.
 */

void call_bank0_e4c7(void)

{
  bank0_call_dispatch(bank0_e4c7);
  return;
}



/* FUNCTION call_bank0_cd24 | CPU 0x046c | body 0x0046c | file 0x00470
 * Bank trampoline: call bank0 CPU 0xcd24 through synthetic RET.
 */

void call_bank0_cd24(void)

{
  bank0_call_dispatch(bank0_cd24);
  return;
}



/* FUNCTION call_bank0_e7d5 | CPU 0x0471 | body 0x00471 | file 0x00475
 * Bank trampoline: call bank0 CPU 0xe7d5 through synthetic RET.
 */

void call_bank0_e7d5(void)

{
  bank0_call_dispatch(bank0_e7d5);
  return;
}



/* FUNCTION call_bank0_e805 | CPU 0x0476 | body 0x00476 | file 0x0047a
 * Bank trampoline: call bank0 CPU 0xe805 through synthetic RET.
 */

void call_bank0_e805(void)

{
  bank0_call_dispatch(bank0_e805);
  return;
}



/* FUNCTION call_bank0_e779 | CPU 0x047b | body 0x0047b | file 0x0047f
 * Bank trampoline: call bank0 CPU 0xe779 through synthetic RET.
 */

void call_bank0_e779(void)

{
  bank0_call_dispatch(bank0_e779);
  return;
}



/* FUNCTION call_bank0_e788 | CPU 0x0480 | body 0x00480 | file 0x00484
 * Bank trampoline: call bank0 CPU 0xe788 through synthetic RET.
 */

void call_bank0_e788(void)

{
  bank0_call_dispatch(bank0_e788);
  return;
}



/* FUNCTION call_bank1_ecd9 | CPU 0x0485 | body 0x00485 | file 0x00489
 * Bank trampoline: call bank1 CPU 0xecd9 through synthetic RET.
 */

void call_bank1_ecd9(void)

{
  bank1_call_dispatch(&UNK_CODE_ecd9);
  return;
}



/* FUNCTION call_bank1_ef02 | CPU 0x048a | body 0x0048a | file 0x0048e
 * Bank trampoline: call bank1 CPU 0xef02 through synthetic RET.
 */

void call_bank1_ef02(void)

{
  bank1_call_dispatch(&UNK_CODE_ef02);
  return;
}



/* FUNCTION call_bank1_e572 | CPU 0x048f | body 0x0048f | file 0x00493
 * Bank trampoline: call bank1 CPU 0xe572 through synthetic RET.
 */

void call_bank1_e572(void)

{
  bank1_call_dispatch(0xe572);
  return;
}



/* FUNCTION call_bank1_c0db | CPU 0x0494 | body 0x00494 | file 0x00498
 * Bank trampoline: call bank1 CPU 0xc0db through synthetic RET.
 */

void call_bank1_c0db(void)

{
  bank1_call_dispatch(0xc0db);
  return;
}



/* FUNCTION call_bank0_e888 | CPU 0x0499 | body 0x00499 | file 0x0049d
 * Bank trampoline: call bank0 CPU 0xe888 through synthetic RET.
 */

void call_bank0_e888(void)

{
  bank0_call_dispatch(bank0_e888);
  return;
}



/* FUNCTION call_bank0_e88c | CPU 0x049e | body 0x0049e | file 0x004a2
 * Bank trampoline: call bank0 CPU 0xe88c through synthetic RET.
 */

void call_bank0_e88c(void)

{
  bank0_call_dispatch(bank0_e88c);
  return;
}



/* FUNCTION call_bank0_e6b6 | CPU 0x04a3 | body 0x004a3 | file 0x004a7
 * Bank trampoline: call bank0 CPU 0xe6b6 through synthetic RET.
 */

void call_bank0_e6b6(void)

{
  bank0_call_dispatch(bank0_program_length_forwarder_e6b6);
  return;
}



/* FUNCTION call_bank0_e6c9 | CPU 0x04a8 | body 0x004a8 | file 0x004ac
 * Bank trampoline: call bank0 CPU 0xe6c9 through synthetic RET.
 */

void call_bank0_e6c9(void)

{
  bank0_call_dispatch(bank0_e6c9);
  return;
}



/* FUNCTION call_bank0_e8a2 | CPU 0x04ad | body 0x004ad | file 0x004b1
 * Bank trampoline: call bank0 CPU 0xe8a2 through synthetic RET.
 */

void call_bank0_e8a2(void)

{
  bank0_call_dispatch(bank0_e8a2);
  return;
}



/* FUNCTION call_bank0_e4e1 | CPU 0x04b2 | body 0x004b2 | file 0x004b6
 * Bank trampoline: call bank0 CPU 0xe4e1 through synthetic RET.
 */

void call_bank0_e4e1(void)

{
  bank0_call_dispatch(bank0_e4e1);
  return;
}



/* FUNCTION call_bank0_e004 | CPU 0x04b7 | body 0x004b7 | file 0x004bb
 * Bank trampoline: call bank0 CPU 0xe004 through synthetic RET.
 */

void call_bank0_e004(void)

{
  bank0_call_dispatch(bank0_e004);
  return;
}



/* FUNCTION call_bank0_bd0b | CPU 0x04bc | body 0x004bc | file 0x004c0
 * Bank trampoline: call bank0 CPU 0xbd0b through synthetic RET.
 */

void call_bank0_bd0b(void)

{
  bank0_call_dispatch(bank0_bd0b);
  return;
}



/* FUNCTION call_bank0_db6a | CPU 0x04c1 | body 0x004c1 | file 0x004c5
 * Bank trampoline: call bank0 CPU 0xdb6a through synthetic RET.
 */

void call_bank0_db6a(void)

{
  bank0_call_dispatch(bank0_program_image_offset_db6a);
  return;
}



/* FUNCTION call_bank0_e6dc | CPU 0x04c6 | body 0x004c6 | file 0x004ca
 * Bank trampoline: call bank0 CPU 0xe6dc through synthetic RET.
 */

void call_bank0_e6dc(void)

{
  bank0_call_dispatch(bank0_e6dc);
  return;
}



/* FUNCTION call_bank0_cdd7 | CPU 0x04cb | body 0x004cb | file 0x004cf
 * Bank trampoline: call bank0 CPU 0xcdd7 through synthetic RET.
 */

void call_bank0_cdd7(void)

{
  bank0_call_dispatch(bank0_cdd7);
  return;
}



/* FUNCTION call_bank0_e125 | CPU 0x04d0 | body 0x004d0 | file 0x004d4
 * Bank trampoline: call bank0 CPU 0xe125 through synthetic RET.
 */

void call_bank0_e125(void)

{
  bank0_call_dispatch(bank0_e125);
  return;
}



/* FUNCTION call_bank0_e29b | CPU 0x04d5 | body 0x004d5 | file 0x004d9
 * Bank trampoline: call bank0 CPU 0xe29b through synthetic RET.
 */

void call_bank0_e29b(void)

{
  bank0_call_dispatch(bank0_e29b);
  return;
}



/* FUNCTION call_bank0_e725 | CPU 0x04da | body 0x004da | file 0x004de
 * Bank trampoline: call bank0 CPU 0xe725 through synthetic RET.
 */

void call_bank0_e725(void)

{
  bank0_call_dispatch(bank0_enable_e725);
  return;
}



/* FUNCTION call_bank0_e4fb | CPU 0x04df | body 0x004df | file 0x004e3
 * Bank trampoline: call bank0 CPU 0xe4fb through synthetic RET.
 */

void call_bank0_e4fb(void)

{
  bank0_call_dispatch(bank0_disable_e4fb);
  return;
}



/* FUNCTION call_bank0_8a75 | CPU 0x04e4 | body 0x004e4 | file 0x004e8
 * Bank trampoline: call bank0 CPU 0x8a75 through synthetic RET.
 */

void call_bank0_8a75(void)

{
  bank0_call_dispatch(bank0_8a75);
  return;
}



/* FUNCTION call_bank0_ddc1 | CPU 0x04e9 | body 0x004e9 | file 0x004ed
 * Bank trampoline: call bank0 CPU 0xddc1 through synthetic RET.
 */

void call_bank0_ddc1(void)

{
  bank0_call_dispatch(bank0_ddc1);
  return;
}



/* FUNCTION call_bank0_e89d | CPU 0x04ee | body 0x004ee | file 0x004f2
 * Bank trampoline: call bank0 CPU 0xe89d through synthetic RET.
 */

void call_bank0_e89d(void)

{
  bank0_call_dispatch(bank0_e89d);
  return;
}



/* FUNCTION call_bank0_d741 | CPU 0x04f3 | body 0x004f3 | file 0x004f7
 * Bank trampoline: call bank0 CPU 0xd741 through synthetic RET.
 */

void call_bank0_d741(void)

{
  bank0_call_dispatch(bank0_d741);
  return;
}



/* FUNCTION call_bank0_c639 | CPU 0x04f8 | body 0x004f8 | file 0x004fc
 * Bank trampoline: call bank0 CPU 0xc639 through synthetic RET.
 */

void call_bank0_c639(void)

{
  bank0_call_dispatch(bank0_c639);
  return;
}



/* FUNCTION call_bank0_e824 | CPU 0x04fd | body 0x004fd | file 0x00501
 * Bank trampoline: call bank0 CPU 0xe824 through synthetic RET.
 */

void call_bank0_e824(void)

{
  bank0_call_dispatch(bank0_e824);
  return;
}



/* FUNCTION call_bank0_e457 | CPU 0x0502 | body 0x00502 | file 0x00506
 * Bank trampoline: call bank0 CPU 0xe457 through synthetic RET.
 */

void call_bank0_e457(void)

{
  bank0_call_dispatch(bank0_e457);
  return;
}



/* FUNCTION call_bank0_e736 | CPU 0x0507 | body 0x00507 | file 0x0050b
 * Bank trampoline: call bank0 CPU 0xe736 through synthetic RET.
 */

void call_bank0_e736(void)

{
  bank0_call_dispatch(bank0_e736);
  return;
}



/* FUNCTION call_bank0_a7f0 | CPU 0x050c | body 0x0050c | file 0x00510
 * Bank trampoline: call bank0 CPU 0xa7f0 through synthetic RET.
 */

void call_bank0_a7f0(void)

{
  bank0_call_dispatch(bank0_a7f0);
  return;
}



/* FUNCTION call_bank0_bb5b | CPU 0x0511 | body 0x00511 | file 0x00515
 * Bank trampoline: call bank0 CPU 0xbb5b through synthetic RET.
 */

void call_bank0_bb5b(void)

{
  bank0_call_dispatch(bank0_bb5b);
  return;
}



/* FUNCTION call_bank0_e14d | CPU 0x0516 | body 0x00516 | file 0x0051a
 * Bank trampoline: call bank0 CPU 0xe14d through synthetic RET.
 */

void call_bank0_e14d(void)

{
  bank0_call_dispatch(bank0_e14d);
  return;
}



/* FUNCTION call_bank0_afc2 | CPU 0x051b | body 0x0051b | file 0x0051f
 * Bank trampoline: call bank0 CPU 0xafc2 through synthetic RET.
 */

void call_bank0_afc2(void)

{
  bank0_call_dispatch(bank0_afc2);
  return;
}



/* FUNCTION call_bank0_d672 | CPU 0x0520 | body 0x00520 | file 0x00524
 * Bank trampoline: call bank0 CPU 0xd672 through synthetic RET.
 */

void call_bank0_d672(void)

{
  bank0_call_dispatch(bank0_d672);
  return;
}



/* FUNCTION call_bank0_8d62 | CPU 0x0525 | body 0x00525 | file 0x00529
 * Bank trampoline: call bank0 CPU 0x8d62 through synthetic RET.
 */

void call_bank0_8d62(void)

{
  bank0_call_dispatch(bank0_8d62);
  return;
}



/* FUNCTION call_bank1_eee7 | CPU 0x052a | body 0x0052a | file 0x0052e
 * Bank trampoline: call bank1 CPU 0xeee7 through synthetic RET.
 */

void call_bank1_eee7(void)

{
  bank1_call_dispatch(&UNK_CODE_eee7);
  return;
}



/* FUNCTION call_bank1_e90f | CPU 0x052f | body 0x0052f | file 0x00533
 * Bank trampoline: call bank1 CPU 0xe90f through synthetic RET.
 */

void call_bank1_e90f(void)

{
  bank1_call_dispatch(&UNK_CODE_e90f);
  return;
}



/* FUNCTION call_bank1_ca64 | CPU 0x0534 | body 0x00534 | file 0x00538
 * Bank trampoline: call bank1 CPU 0xca64 through synthetic RET.
 */

void call_bank1_ca64(void)

{
  bank1_call_dispatch(0xca64);
  return;
}



/* FUNCTION call_bank1_eeab | CPU 0x0539 | body 0x00539 | file 0x0053d
 * Bank trampoline: call bank1 CPU 0xeeab through synthetic RET.
 */

void call_bank1_eeab(void)

{
  bank1_call_dispatch(&UNK_CODE_eeab);
  return;
}



/* FUNCTION call_bank1_ed96 | CPU 0x053e | body 0x0053e | file 0x00542
 * Bank trampoline: call bank1 CPU 0xed96 through synthetic RET.
 */

void call_bank1_ed96(void)

{
  bank1_call_dispatch(&UNK_CODE_ed96);
  return;
}



/* FUNCTION call_bank1_ee77 | CPU 0x0543 | body 0x00543 | file 0x00547
 * Bank trampoline: call bank1 CPU 0xee77 through synthetic RET.
 */

void call_bank1_ee77(void)

{
  bank1_call_dispatch(&UNK_CODE_ee77);
  return;
}



/* FUNCTION call_bank1_c68f | CPU 0x0548 | body 0x00548 | file 0x0054c
 * Bank trampoline: call bank1 CPU 0xc68f through synthetic RET.
 */

void call_bank1_c68f(void)

{
  bank1_call_dispatch(0xc68f);
  return;
}



/* FUNCTION call_bank1_ee1e | CPU 0x054d | body 0x0054d | file 0x00551
 * Bank trampoline: call bank1 CPU 0xee1e through synthetic RET.
 */

void call_bank1_ee1e(void)

{
  bank1_call_dispatch(&UNK_CODE_ee1e);
  return;
}



/* FUNCTION call_bank1_dd5f | CPU 0x0552 | body 0x00552 | file 0x00556
 * Bank trampoline: call bank1 CPU 0xdd5f through synthetic RET.
 */

void call_bank1_dd5f(void)

{
  bank1_call_dispatch(0xdd5f);
  return;
}



/* FUNCTION call_bank1_e9b2 | CPU 0x0557 | body 0x00557 | file 0x0055b
 * Bank trampoline: call bank1 CPU 0xe9b2 through synthetic RET.
 */

void call_bank1_e9b2(void)

{
  bank1_call_dispatch(&UNK_CODE_e9b2);
  return;
}



/* FUNCTION call_bank1_e8d7 | CPU 0x055c | body 0x0055c | file 0x00560
 * Bank trampoline: call bank1 CPU 0xe8d7 through synthetic RET.
 */

void call_bank1_e8d7(void)

{
  bank1_call_dispatch(&UNK_CODE_e8d7);
  return;
}



/* FUNCTION call_bank1_edb2 | CPU 0x0561 | body 0x00561 | file 0x00565
 * Bank trampoline: call bank1 CPU 0xedb2 through synthetic RET.
 */

void call_bank1_edb2(void)

{
  bank1_call_dispatch(&UNK_CODE_edb2);
  return;
}



/* FUNCTION call_bank1_e0c1 | CPU 0x0566 | body 0x00566 | file 0x0056a
 * Bank trampoline: call bank1 CPU 0xe0c1 through synthetic RET.
 */

void call_bank1_e0c1(void)

{
  bank1_call_dispatch(0xe0c1);
  return;
}



/* FUNCTION call_bank1_b911 | CPU 0x056b | body 0x0056b | file 0x0056f
 * Bank trampoline: call bank1 CPU 0xb911 through synthetic RET.
 */

void call_bank1_b911(void)

{
  bank1_call_dispatch(0xb911);
  return;
}



/* FUNCTION call_bank1_ef08 | CPU 0x0570 | body 0x00570 | file 0x00574
 * Bank trampoline: call bank1 CPU 0xef08 through synthetic RET.
 */

void call_bank1_ef08(void)

{
  bank1_call_dispatch(&UNK_CODE_ef08);
  return;
}



/* FUNCTION call_bank0_d268 | CPU 0x0575 | body 0x00575 | file 0x00579
 * Bank trampoline: call bank0 CPU 0xd268 through synthetic RET.
 */

void call_bank0_d268(void)

{
  bank0_call_dispatch(bank0_d268);
  return;
}



/* FUNCTION call_bank0_e175 | CPU 0x057a | body 0x0057a | file 0x0057e
 * Bank trampoline: call bank0 CPU 0xe175 through synthetic RET.
 */

void call_bank0_e175(void)

{
  bank0_call_dispatch(bank0_e175);
  return;
}



/* FUNCTION call_bank0_c014 | CPU 0x057f | body 0x0057f | file 0x00583
 * Bank trampoline: call bank0 CPU 0xc014 through synthetic RET.
 */

void call_bank0_c014(void)

{
  bank0_call_dispatch(bank0_c014);
  return;
}



/* FUNCTION call_bank0_e082 | CPU 0x0584 | body 0x00584 | file 0x00588
 * Bank trampoline: call bank0 CPU 0xe082 through synthetic RET.
 */

void call_bank0_e082(void)

{
  bank0_call_dispatch(bank0_e082);
  return;
}



/* FUNCTION call_bank0_e48f | CPU 0x0589 | body 0x00589 | file 0x0058d
 * Bank trampoline: call bank0 CPU 0xe48f through synthetic RET.
 */

void call_bank0_e48f(void)

{
  bank0_call_dispatch(bank0_e48f);
  return;
}



/* FUNCTION call_bank0_c34b | CPU 0x058e | body 0x0058e | file 0x00592
 * Bank trampoline: call bank0 CPU 0xc34b through synthetic RET.
 */

void call_bank0_c34b(void)

{
  bank0_call_dispatch(bank0_c34b);
  return;
}



/* FUNCTION call_bank0_d0d3 | CPU 0x0593 | body 0x00593 | file 0x00597
 * Bank trampoline: call bank0 CPU 0xd0d3 through synthetic RET.
 */

void call_bank0_d0d3(void)

{
  bank0_call_dispatch(bank0_d0d3);
  return;
}



/* FUNCTION call_bank0_e669 | CPU 0x0598 | body 0x00598 | file 0x0059c
 * Bank trampoline: call bank0 CPU 0xe669 through synthetic RET.
 */

void call_bank0_e669(void)

{
  bank0_call_dispatch(bank0_e669);
  return;
}



/* FUNCTION call_bank0_d125 | CPU 0x059d | body 0x0059d | file 0x005a1
 * Bank trampoline: call bank0 CPU 0xd125 through synthetic RET.
 */

void call_bank0_d125(void)

{
  bank0_call_dispatch(bank0_d125);
  return;
}



/* FUNCTION call_bank0_e4ab | CPU 0x05a2 | body 0x005a2 | file 0x005a6
 * Bank trampoline: call bank0 CPU 0xe4ab through synthetic RET.
 */

void call_bank0_e4ab(void)

{
  bank0_call_dispatch(bank0_e4ab);
  return;
}



/* FUNCTION call_bank0_d557 | CPU 0x05a7 | body 0x005a7 | file 0x005ab
 * Bank trampoline: call bank0 CPU 0xd557 through synthetic RET.
 */

void call_bank0_d557(void)

{
  bank0_call_dispatch(bank0_d557);
  return;
}



/* FUNCTION call_bank0_c3bb | CPU 0x05ac | body 0x005ac | file 0x005b0
 * Bank trampoline: call bank0 CPU 0xc3bb through synthetic RET.
 */

void call_bank0_c3bb(void)

{
  bank0_call_dispatch(bank0_c3bb);
  return;
}



/* FUNCTION call_bank0_e716 | CPU 0x05b1 | body 0x005b1 | file 0x005b5
 * Bank trampoline: call bank0 CPU 0xe716 through synthetic RET.
 */

void call_bank0_e716(void)

{
  bank0_call_dispatch(bank0_e716);
  return;
}



/* FUNCTION call_bank0_e7bc | CPU 0x05b6 | body 0x005b6 | file 0x005ba
 * Bank trampoline: call bank0 CPU 0xe7bc through synthetic RET.
 */

void call_bank0_e7bc(void)

{
  bank0_call_dispatch(bank0_e7bc);
  return;
}



/* FUNCTION call_bank0_c08e | CPU 0x05bb | body 0x005bb | file 0x005bf
 * Bank trampoline: call bank0 CPU 0xc08e through synthetic RET.
 */

void call_bank0_c08e(void)

{
  bank0_call_dispatch(bank0_c08e);
  return;
}



/* FUNCTION call_bank0_b095 | CPU 0x05c0 | body 0x005c0 | file 0x005c4
 * Bank trampoline: call bank0 CPU 0xb095 through synthetic RET.
 */

void call_bank0_b095(void)

{
  bank0_call_dispatch(bank0_b095);
  return;
}



/* FUNCTION call_bank0_e0ac | CPU 0x05c5 | body 0x005c5 | file 0x005c9
 * Bank trampoline: call bank0 CPU 0xe0ac through synthetic RET.
 */

void call_bank0_e0ac(void)

{
  bank0_call_dispatch(bank0_e0ac);
  return;
}



/* FUNCTION call_bank0_e231 | CPU 0x05ca | body 0x005ca | file 0x005ce
 * Bank trampoline: call bank0 CPU 0xe231 through synthetic RET.
 */

void call_bank0_e231(void)

{
  bank0_call_dispatch(bank0_e231);
  return;
}



/* FUNCTION call_bank0_daf5 | CPU 0x05cf | body 0x005cf | file 0x005d3
 * Bank trampoline: call bank0 CPU 0xdaf5 through synthetic RET.
 */

void call_bank0_daf5(void)

{
  bank0_call_dispatch(bank0_daf5);
  return;
}



/* FUNCTION call_bank1_9d9e | CPU 0x05d4 | body 0x005d4 | file 0x005d8
 * Bank trampoline: call bank1 CPU 0x9d9e through synthetic RET.
 */

void call_bank1_9d9e(void)

{
  bank1_call_dispatch(0x9d9e);
  return;
}



/* FUNCTION call_bank1_d61d | CPU 0x05d9 | body 0x005d9 | file 0x005dd
 * Bank trampoline: call bank1 CPU 0xd61d through synthetic RET.
 */

void call_bank1_d61d(void)

{
  bank1_call_dispatch(0xd61d);
  return;
}



/* FUNCTION call_bank1_dc95 | CPU 0x05de | body 0x005de | file 0x005e2
 * Bank trampoline: call bank1 CPU 0xdc95 through synthetic RET.
 */

void call_bank1_dc95(void)

{
  bank1_call_dispatch(0xdc95);
  return;
}



/* FUNCTION call_bank1_cc96 | CPU 0x05e3 | body 0x005e3 | file 0x005e7
 * Bank trampoline: call bank1 CPU 0xcc96 through synthetic RET.
 */

void call_bank1_cc96(void)

{
  bank1_call_dispatch(0xcc96);
  return;
}



/* FUNCTION call_bank1_bebe | CPU 0x05e8 | body 0x005e8 | file 0x005ec
 * Bank trampoline: call bank1 CPU 0xbebe through synthetic RET.
 */

void call_bank1_bebe(void)

{
  bank1_call_dispatch(0xbebe);
  return;
}



/* FUNCTION call_bank1_ee89 | CPU 0x05ed | body 0x005ed | file 0x005f1
 * Bank trampoline: call bank1 CPU 0xee89 through synthetic RET.
 */

void call_bank1_ee89(void)

{
  bank1_call_dispatch(&UNK_CODE_ee89);
  return;
}



/* FUNCTION call_bank1_b0fa | CPU 0x05f2 | body 0x005f2 | file 0x005f6
 * Bank trampoline: call bank1 CPU 0xb0fa through synthetic RET.
 */

void call_bank1_b0fa(void)

{
  bank1_call_dispatch(0xb0fa);
  return;
}



/* FUNCTION call_bank1_bb6d | CPU 0x05f7 | body 0x005f7 | file 0x005fb
 * Bank trampoline: call bank1 CPU 0xbb6d through synthetic RET.
 */

void call_bank1_bb6d(void)

{
  bank1_call_dispatch(0xbb6d);
  return;
}



/* FUNCTION call_bank1_ecfa | CPU 0x05fc | body 0x005fc | file 0x00600
 * Bank trampoline: call bank1 CPU 0xecfa through synthetic RET.
 */

void call_bank1_ecfa(void)

{
  bank1_call_dispatch(&UNK_CODE_ecfa);
  return;
}



/* FUNCTION call_bank1_a074 | CPU 0x0601 | body 0x00601 | file 0x00605
 * Bank trampoline: call bank1 CPU 0xa074 through synthetic RET.
 */

void call_bank1_a074(void)

{
  bank1_call_dispatch(0xa074);
  return;
}



/* FUNCTION call_bank1_cb20 | CPU 0x0606 | body 0x00606 | file 0x0060a
 * Bank trampoline: call bank1 CPU 0xcb20 through synthetic RET.
 */

void call_bank1_cb20(void)

{
  bank1_call_dispatch(52000);
  return;
}



/* FUNCTION call_bank1_e5b3 | CPU 0x060b | body 0x0060b | file 0x0060f
 * Bank trampoline: call bank1 CPU 0xe5b3 through synthetic RET.
 */

void call_bank1_e5b3(void)

{
  bank1_call_dispatch(0xe5b3);
  return;
}



/* FUNCTION call_bank1_e89c | CPU 0x0610 | body 0x00610 | file 0x00614
 * Bank trampoline: call bank1 CPU 0xe89c through synthetic RET.
 */

void call_bank1_e89c(void)

{
  bank1_call_dispatch(0xe89c);
  return;
}



/* FUNCTION call_bank1_eec6 | CPU 0x0615 | body 0x00615 | file 0x00619
 * Bank trampoline: call bank1 CPU 0xeec6 through synthetic RET.
 */

void call_bank1_eec6(void)

{
  bank1_call_dispatch(&UNK_CODE_eec6);
  return;
}



/* FUNCTION call_bank1_c81b | CPU 0x061a | body 0x0061a | file 0x0061e
 * Bank trampoline: call bank1 CPU 0xc81b through synthetic RET.
 */

void call_bank1_c81b(void)

{
  bank1_call_dispatch(0xc81b);
  return;
}



/* FUNCTION call_bank1_ead8 | CPU 0x061f | body 0x0061f | file 0x00623
 * Bank trampoline: call bank1 CPU 0xead8 through synthetic RET.
 */

void call_bank1_ead8(void)

{
  bank1_call_dispatch(&UNK_CODE_ead8);
  return;
}



/* FUNCTION call_bank1_eedd | CPU 0x0624 | body 0x00624 | file 0x00628
 * Bank trampoline: call bank1 CPU 0xeedd through synthetic RET.
 */

void call_bank1_eedd(void)

{
  bank1_call_dispatch(&UNK_CODE_eedd);
  return;
}



/* FUNCTION call_bank1_ef30 | CPU 0x0629 | body 0x00629 | file 0x0062d
 * Bank trampoline: call bank1 CPU 0xef30 through synthetic RET.
 */

void call_bank1_ef30(void)

{
  bank1_call_dispatch(&UNK_CODE_ef30);
  return;
}



