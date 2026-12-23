#include "f4_common.h"

struct NVVIOPCIINFO;
typedef unsigned int NvU32;
struct NvVioHandle__;
typedef NvVioHandle__* NvVioHandle;
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern "C" int DAT_146734df0[];
extern "C" void* DAT_146735c10;
extern "C" void* (*DAT_146734da8)(NvU32);
extern "C" void (*DAT_146734db8)(NvU32, uint64_t*);
extern "C" void (*DAT_146734dc0)(NvU32, uint64_t, _NvAPI_Status);

// src: PC_PDB_2019 0x1429601d0
extern "C" _NvAPI_Status NvAPI_VIO_GetPCIInfo(NvVioHandle hVioHandle, NVVIOPCIINFO *pVioPCIInfo) {
    typedef _NvAPI_Status (*Entry)(NvVioHandle hVioHandle, NVVIOPCIINFO *pVioPCIInfo);
    enum { interfaceId = 0xb981d935 };
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    ++DAT_146734df0[nvapiModuleId];
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        --DAT_146734df0[nvapiModuleId];
        return retCode;
    }
    if (!DAT_146735c10 && DAT_146734da8)
        DAT_146735c10 = DAT_146734da8(interfaceId);
    if (!DAT_146735c10) {
        --DAT_146734df0[nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }
    Entry cast = reinterpret_cast<Entry>(DAT_146735c10);
    uint64_t callStart = 0;
    if (DAT_146734db8)
        DAT_146734db8(interfaceId, &callStart);
    retCode = cast(hVioHandle, pVioPCIInfo);
    if (DAT_146734dc0)
        DAT_146734dc0(interfaceId, callStart, retCode);
    --DAT_146734df0[nvapiModuleId];
    return retCode;
}
