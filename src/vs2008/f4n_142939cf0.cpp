#include "f4_common.h"

enum _NvAPI_Status
{
    NVAPI_OK = 0
};

enum _NVAPI_MODULE_ID
{
    NVAPI_MODULE_GPU = 0
};

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

typedef unsigned __int64 (*QueryInterfaceFunction)(unsigned int);
typedef void (*EnterHook)(unsigned int, unsigned __int64*);
typedef void (*LeaveHook)(unsigned int, unsigned __int64, _NvAPI_Status);
typedef _NvAPI_Status (*ExpertModeGetFn)(void*, void*, void*, void*);

extern QueryInterfaceFunction DAT_146734da8;
extern EnterHook DAT_146734db8;
extern LeaveHook DAT_146734dc0;
extern int DAT_146734df0[];
extern unsigned __int64 DAT_146734e90;

// src: PC_PDB_2019 0x142939cf0
extern "C" _NvAPI_Status NvAPI_OGL_ExpertModeGet(void* pExpertDetailLevel,
    void* pExpertReportMask, void* pExpertOutputMask, void* pExpertCallback)
{
    _NVAPI_MODULE_ID nvapiModuleId;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    ExpertModeGetFn cast;

    nvapiModuleId = NVAPI_MODULE_GPU;
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }

    if (DAT_146734e90 == 0 && DAT_146734da8 != 0)
        DAT_146734e90 = DAT_146734da8(0x22ed9516u);
    if (DAT_146734e90 == 0)
    {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return (_NvAPI_Status)-3;
    }

    cast = (ExpertModeGetFn)DAT_146734e90;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x22ed9516u, &callStart);
    retCode = cast(pExpertDetailLevel, pExpertReportMask, pExpertOutputMask, pExpertCallback);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x22ed9516u, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
