#include "f4_common.h"

enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_API_NOT_INITIALIZED = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_DEFAULT = 0 };

extern "C" int DAT_146734df0[];
extern "C" void* DAT_146735188;
extern "C" void* DAT_146734da8;
extern "C" void* DAT_146734db8;
extern "C" void* DAT_146734dc0;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

int NvAPI_SetGpuTopologies(void* pTopology, int flags)
{
    void* cast;
    uint64_t callStart;
    int retCode;
    int nvapiModuleId;

    nvapiModuleId = 0;
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = (int)ValidateModuleHandle((_NVAPI_MODULE_ID)nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_146735188 == 0 && DAT_146734da8 != 0) {
        DAT_146735188 = ((void* (*)(int))DAT_146734da8)(0x25201f3d);
    }
    if (DAT_146735188 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_API_NOT_INITIALIZED;
    }
    cast = DAT_146735188;
    callStart = 0;
    if (DAT_146734db8 != 0) {
        ((void (*)(int, void*))DAT_146734db8)(0x25201f3d, &callStart);
    }
    retCode = ((int (*)(void*, int))cast)(pTopology, flags);
    if (DAT_146734dc0 != 0) {
        ((void (*)(int, uint64_t, int))DAT_146734dc0)(0x25201f3d, callStart, retCode);
    }
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
