#include "f4_common.h"

struct IUnknown;
struct NVDX_ObjectHandle__;
typedef NVDX_ObjectHandle__* NVDX_ObjectHandle;
typedef unsigned long NvU32;
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern "C" int DAT_146734df0[];
extern "C" void* DAT_1467357c0;
extern "C" void* (*DAT_146734da8)(NvU32);
extern "C" void (*DAT_146734db8)(NvU32, uint64_t*);
extern "C" void (*DAT_146734dc0)(NvU32, uint64_t, _NvAPI_Status);

// src: PC_PDB_2019 0x142953c50
extern "C" _NvAPI_Status NvAPI_D3D_BeginResourceRendering(IUnknown *pDev, NVDX_ObjectHandle obj, NvU32 Flags) {
    typedef _NvAPI_Status (*Entry)(IUnknown *pDev, NVDX_ObjectHandle obj, NvU32 Flags);
    enum { interfaceId = 0x91123d6a };
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    ++DAT_146734df0[nvapiModuleId];
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        --DAT_146734df0[nvapiModuleId];
        return retCode;
    }
    if (!DAT_1467357c0 && DAT_146734da8)
        DAT_1467357c0 = DAT_146734da8(interfaceId);
    if (!DAT_1467357c0) {
        --DAT_146734df0[nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }
    Entry cast = reinterpret_cast<Entry>(DAT_1467357c0);
    uint64_t callStart = 0;
    if (DAT_146734db8)
        DAT_146734db8(interfaceId, &callStart);
    retCode = cast(pDev, obj, Flags);
    if (DAT_146734dc0)
        DAT_146734dc0(interfaceId, callStart, retCode);
    --DAT_146734df0[nvapiModuleId];
    return retCode;
}
