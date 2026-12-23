#include "f4_common.h"

enum _NVAPI_MODULE_ID
{
    NvapiDefaultModule = 0
};

enum _NvAPI_Status
{
    NVAPI_OK = 0,
    NVAPI_NO_IMPLEMENTATION = -3
};

typedef _NvAPI_Status (*DisplaySettingsFn)(uint64_t, uint64_t, uint32_t);

extern void* (*DAT_146734da8)(uint32_t);
extern void (*DAT_146734db8)(uint32_t, uint64_t*);
extern void (*DAT_146734dc0)(uint32_t, uint64_t, _NvAPI_Status);
extern int32_t DAT_146734df0[];
extern DisplaySettingsFn DAT_146735568;

_NvAPI_Status FUN_142938300(_NVAPI_MODULE_ID);

_NvAPI_Status FUN_14294d1a0(uint64_t a1, uint64_t a2, uint32_t a3)
{
    DisplaySettingsFn cast;
    uint64_t callStart;
    _NvAPI_Status retCode;
    _NVAPI_MODULE_ID nvapiModuleId;

    nvapiModuleId = NvapiDefaultModule;
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = FUN_142938300(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }

    if (DAT_146735568 == 0 && DAT_146734da8 != 0)
        DAT_146735568 = reinterpret_cast<DisplaySettingsFn>(DAT_146734da8(0x8eb56969u));

    if (DAT_146735568 == 0)
    {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }

    cast = DAT_146735568;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x8eb56969u, &callStart);

    retCode = cast(a1, a2, a3);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x8eb56969u, callStart, retCode);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
