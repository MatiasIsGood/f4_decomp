// src: PC_PDB_2019 0x142938f00 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NV_VIEW_TARGET_INFO;
struct NvDisplayHandle__;
enum _NV_TARGET_VIEW_MODE { _NV_TARGET_VIEW_MODE_zero = 0 };

extern int DAT_146734df0[];
extern void* DAT_146734e40;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_SetView(NvDisplayHandle__* hNvDisplay, NV_VIEW_TARGET_INFO* pTargetInfo, _NV_TARGET_VIEW_MODE targetView)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvDisplayHandle__*, NV_VIEW_TARGET_INFO*, _NV_TARGET_VIEW_MODE);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_146734e40 == 0 && DAT_146734da8 != 0)
        DAT_146734e40 = DAT_146734da8(0x957d7b6);
    if (DAT_146734e40 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvDisplayHandle__*, NV_VIEW_TARGET_INFO*, _NV_TARGET_VIEW_MODE))DAT_146734e40;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x957d7b6, &callStart);
    retCode = cast(hNvDisplay, pTargetInfo, targetView);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x957d7b6, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
