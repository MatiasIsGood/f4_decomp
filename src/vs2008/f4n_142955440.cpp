#include "f4_common.h"

typedef int NvAPI_Status;
typedef int NVAPI_MODULE_ID;
typedef NvAPI_Status (*PathMatrixFn)(int, int, void*);

extern int DAT_146734df0[];
extern void* DAT_146735848;
extern void* (*DAT_146734da8)(unsigned int);
extern void (*DAT_146734db8)(unsigned int, unsigned long long*);
extern void (*DAT_146734dc0)(unsigned int, unsigned long long, int);
NvAPI_Status FUN_142938300(NVAPI_MODULE_ID id);

// src: PC_PDB_2019 0x142955440
NvAPI_Status NvAPI_D3D9_PathMatrixNV(int context, int paramType, void* value)
{
    NVAPI_MODULE_ID nvapiModuleId = 0;
    DAT_146734df0[nvapiModuleId] += 1;
    NvAPI_Status retCode = FUN_142938300(nvapiModuleId);
    if (retCode != 0) {
        DAT_146734df0[nvapiModuleId] -= 1;
        return retCode;
    }
    if (DAT_146735848 == 0 && DAT_146734da8 != 0)
        DAT_146735848 = DAT_146734da8(0xd2f6c499);
    if (DAT_146735848 == 0) {
        DAT_146734df0[nvapiModuleId] -= 1;
        return -3;
    }
    PathMatrixFn cast = (PathMatrixFn)DAT_146735848;
    unsigned long long callStart = 0;
    if (DAT_146734db8)
        DAT_146734db8(0xd2f6c499, &callStart);
    retCode = cast(context, paramType, value);
    if (DAT_146734dc0)
        DAT_146734dc0(0xd2f6c499, callStart, retCode);
    DAT_146734df0[nvapiModuleId] -= 1;
    return retCode;
}
