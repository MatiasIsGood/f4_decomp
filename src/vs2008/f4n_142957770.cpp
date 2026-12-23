// src: PC_PDB_2019 0x142957770 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NVDX_ObjectHandle__;

extern int DAT_146734df0[];
extern void* DAT_146735910;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_D3D9_PresentSurfaceToDesktop(unsigned long* pDev, NVDX_ObjectHandle__* surfaceHandle, unsigned long dwFlipFlags, unsigned long dwExcludeDevices)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(unsigned long*, NVDX_ObjectHandle__*, unsigned long, unsigned long);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_146735910 == 0 && DAT_146734da8 != 0)
        DAT_146735910 = DAT_146734da8(0xf7029c5);
    if (DAT_146735910 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(unsigned long*, NVDX_ObjectHandle__*, unsigned long, unsigned long))DAT_146735910;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xf7029c5, &callStart);
    retCode = cast(pDev, surfaceHandle, dwFlipFlags, dwExcludeDevices);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xf7029c5, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
