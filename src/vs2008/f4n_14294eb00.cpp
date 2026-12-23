#include "f4_common.h"

struct NV_DISPLAYCONFIG_PATH_INFO;
typedef unsigned long NvU32;
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern "C" int DAT_146734df0[];
extern "C" void* DAT_1467355f8;
extern "C" void* (*DAT_146734da8)(NvU32);
extern "C" void (*DAT_146734db8)(NvU32, uint64_t*);
extern "C" void (*DAT_146734dc0)(NvU32, uint64_t, _NvAPI_Status);

// src: PC_PDB_2019 0x14294eb00
extern "C" _NvAPI_Status NvAPI_DISP_SetDisplayConfig(NvU32 pathInfoCount, NV_DISPLAYCONFIG_PATH_INFO *pathInfo, NvU32 flags) {
    typedef _NvAPI_Status (*Entry)(NvU32 pathInfoCount, NV_DISPLAYCONFIG_PATH_INFO *pathInfo, NvU32 flags);
    enum { interfaceId = 0x5d8cf8de };
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    ++DAT_146734df0[nvapiModuleId];
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        --DAT_146734df0[nvapiModuleId];
        return retCode;
    }
    if (!DAT_1467355f8 && DAT_146734da8)
        DAT_1467355f8 = DAT_146734da8(interfaceId);
    if (!DAT_1467355f8) {
        --DAT_146734df0[nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }
    Entry cast = reinterpret_cast<Entry>(DAT_1467355f8);
    uint64_t callStart = 0;
    if (DAT_146734db8)
        DAT_146734db8(interfaceId, &callStart);
    retCode = cast(pathInfoCount, pathInfo, flags);
    if (DAT_146734dc0)
        DAT_146734dc0(interfaceId, callStart, retCode);
    --DAT_146734df0[nvapiModuleId];
    return retCode;
}
