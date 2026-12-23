#include "f4_common.h"

typedef int (*fn_api)(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
typedef fn_api (*fn_getproc)(int);
typedef void (*fn_before)(int, void*);
typedef void (*fn_after)(int, void*, int);

extern fn_getproc DAT_146734da8;
extern fn_before DAT_146734db8;
extern fn_after DAT_146734dc0;
extern int DAT_146734df0[];
extern fn_api DAT_146735b28;

extern "C" int FUN_142938300(int);

int FUN_14295d900(uint64_t a1, uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5)
{
  fn_api cast;
  void* callStart;
  int retCode;
  int nvapiModuleId;

  nvapiModuleId = 0;
  DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
  retCode = FUN_142938300(nvapiModuleId);
  if (retCode != 0) {
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
  }
  if ((DAT_146735b28 == 0) && (DAT_146734da8 != 0)) {
    DAT_146735b28 = DAT_146734da8(0x525d43be);
  }
  if (DAT_146735b28 == 0) {
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return -3;
  }
  cast = DAT_146735b28;
  callStart = 0;
  if (DAT_146734db8 != 0) {
    DAT_146734db8(0x525d43be, &callStart);
  }
  retCode = cast(a1, a2, a3, a4, a5);
  if (DAT_146734dc0 != 0) {
    DAT_146734dc0(0x525d43be, callStart, retCode);
  }
  DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
  return retCode;
}
