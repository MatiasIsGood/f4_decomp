// src: PC_PDB_2019 0x142943c50 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NV_DISPLAY_PATH_INFO;
struct NvLogicalGpuHandle__;
enum _NV_TARGET_VIEW_MODE { _NV_TARGET_VIEW_MODE_zero = 0 };

extern int DAT_146734df0[];
extern void* DAT_146735220;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_SetTopologyFocusDisplayAndView(NvLogicalGpuHandle__* hLogicalGPU, unsigned long focusDisplayOutputId, NV_DISPLAY_PATH_INFO* pPathInfo, _NV_TARGET_VIEW_MODE displayView)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvLogicalGpuHandle__*, unsigned long, NV_DISPLAY_PATH_INFO*, _NV_TARGET_VIEW_MODE);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_146735220 == 0 && DAT_146734da8 != 0)
        DAT_146735220 = DAT_146734da8(0xa8064f9);
    if (DAT_146735220 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvLogicalGpuHandle__*, unsigned long, NV_DISPLAY_PATH_INFO*, _NV_TARGET_VIEW_MODE))DAT_146735220;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xa8064f9, &callStart);
    retCode = cast(hLogicalGPU, focusDisplayOutputId, pPathInfo, displayView);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xa8064f9, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
