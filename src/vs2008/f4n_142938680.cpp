#include "f4_common.h"

enum _NvAPI_Status
{
    NVAPI_OK = 0,
    NVAPI_NO_IMPLEMENTATION = -3
};

enum _NVAPI_MODULE_ID
{
    NVAPI_MODULE_CORE = 0
};

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

typedef _NvAPI_Status (*GetErrorMessageFunc)(_NvAPI_Status nr, char* szDesc);
typedef GetErrorMessageFunc (*GetEntryFunc)(unsigned id);
typedef void (*CallStartFunc)(unsigned id, uint64_t* callStart);
typedef void (*CallEndFunc)(unsigned id, uint64_t callStart, _NvAPI_Status retCode);

extern "C" int DAT_146734df0[];
extern "C" GetErrorMessageFunc DAT_146734e10;
extern "C" GetEntryFunc DAT_146734da8;
extern "C" CallStartFunc DAT_146734db8;
extern "C" CallEndFunc DAT_146734dc0;

// src: PC_PDB_2019 0x142938680
extern "C" _NvAPI_Status NvAPI_GetErrorMessage(_NvAPI_Status nr, char* szDesc)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_CORE;
    _NvAPI_Status retCode;
    uint64_t callStart;
    GetErrorMessageFunc cast;

    DAT_146734df0[nvapiModuleId] += 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK)
    {
        DAT_146734df0[nvapiModuleId] -= 1;
        return retCode;
    }

    if (!DAT_146734e10)
    {
        if (DAT_146734da8)
            DAT_146734e10 = DAT_146734da8(0x6c2d048c);
    }

    if (!DAT_146734e10)
    {
        DAT_146734df0[nvapiModuleId] -= 1;
        return NVAPI_NO_IMPLEMENTATION;
    }

    cast = DAT_146734e10;
    callStart = 0;
    if (DAT_146734db8)
        DAT_146734db8(0x6c2d048c, &callStart);

    retCode = cast(nr, szDesc);

    if (DAT_146734dc0)
        DAT_146734dc0(0x6c2d048c, callStart, retCode);

    DAT_146734df0[nvapiModuleId] -= 1;
    return retCode;
}

