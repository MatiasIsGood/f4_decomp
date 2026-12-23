#include "f4_common.h"

enum NVAPI_MODULE_ID : int32_t
{
    NVAPI_MODULE_DEFAULT = 0
};

enum _NvAPI_Status : int32_t
{
    NVAPI_OK = 0
};

_NvAPI_Status FUN_142938300(NVAPI_MODULE_ID moduleId);

extern int32_t DAT_146734df0[];
extern void* DAT_1467356f0;
extern void* DAT_146734da8;
extern void* DAT_146734db8;
extern void* DAT_146734dc0;

_NvAPI_Status FUN_1429516d0(void* pGpuTopologies, void* pGridTopologies, void* pTopoStatus, uint32_t gridCount)
{
    NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    _NvAPI_Status retCode;
    void* callStart;
    void* cast;

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = FUN_142938300(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }

    if (DAT_1467356f0 == 0 && DAT_146734da8 != 0)
        DAT_1467356f0 = ((void* (*)(uint32_t))DAT_146734da8)(0x1ecfd263u);

    if (DAT_1467356f0 == 0)
    {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return (_NvAPI_Status)-3;
    }

    cast = DAT_1467356f0;
    callStart = 0;
    if (DAT_146734db8 != 0)
        ((void (*)(uint32_t, void**))DAT_146734db8)(0x1ecfd263u, &callStart);

    retCode = ((_NvAPI_Status (*)(void*, void*, void*, uint32_t))cast)(pGpuTopologies, pGridTopologies, pTopoStatus, gridCount);

    if (DAT_146734dc0 != 0)
        ((void (*)(uint32_t, void*, _NvAPI_Status))DAT_146734dc0)(0x1ecfd263u, callStart, retCode);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
