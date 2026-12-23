#include "f4_common.h"

struct NV_GSYNC_DISPLAY;
struct NV_GSYNC_GPU;
struct NvGSyncDeviceHandle__;
typedef NvGSyncDeviceHandle__* NvGSyncDeviceHandle;
typedef unsigned int NvU32;
enum _NVAPI_MODULE_ID { NVAPI_MODULE_DEFAULT = 0 };
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);
extern "C" int DAT_146734df0[];
extern "C" void* DAT_146735748;
extern "C" void* (*DAT_146734da8)(NvU32);
extern "C" void (*DAT_146734db8)(NvU32, uint64_t*);
extern "C" void (*DAT_146734dc0)(NvU32, uint64_t, _NvAPI_Status);

// src: PC_PDB_2019 0x142952660
extern "C" _NvAPI_Status NvAPI_GSync_GetTopology(NvGSyncDeviceHandle hNvGSyncDevice, NvU32 *gsyncGpuCount, NV_GSYNC_GPU *gsyncGPUs, NvU32 *gsyncDisplayCount, NV_GSYNC_DISPLAY *gsyncDisplays) {
    typedef _NvAPI_Status (*Entry)(NvGSyncDeviceHandle hNvGSyncDevice, NvU32 *gsyncGpuCount, NV_GSYNC_GPU *gsyncGPUs, NvU32 *gsyncDisplayCount, NV_GSYNC_DISPLAY *gsyncDisplays);
    enum { interfaceId = 0x4562bc38 };
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_DEFAULT;
    ++DAT_146734df0[nvapiModuleId];
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        --DAT_146734df0[nvapiModuleId];
        return retCode;
    }
    if (!DAT_146735748 && DAT_146734da8)
        DAT_146735748 = DAT_146734da8(interfaceId);
    if (!DAT_146735748) {
        --DAT_146734df0[nvapiModuleId];
        return NVAPI_NO_IMPLEMENTATION;
    }
    Entry cast = reinterpret_cast<Entry>(DAT_146735748);
    uint64_t callStart = 0;
    if (DAT_146734db8)
        DAT_146734db8(interfaceId, &callStart);
    retCode = cast(hNvGSyncDevice, gsyncGpuCount, gsyncGPUs, gsyncDisplayCount, gsyncDisplays);
    if (DAT_146734dc0)
        DAT_146734dc0(interfaceId, callStart, retCode);
    --DAT_146734df0[nvapiModuleId];
    return retCode;
}
