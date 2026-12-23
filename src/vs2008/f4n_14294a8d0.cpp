// src: PC_PDB_2019 0x14294a8d0 (names and layout from the PDB facts)
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NvDisplayHandle__;
enum NV_TV_BORDER_COLOR { NV_TV_BORDER_COLOR_zero = 0 };

extern int DAT_146734df0[];
extern void* DAT_146735488;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status NvAPI_SetTVOutputBorderColor(NvDisplayHandle__* hNvDisplay, unsigned long outputId, NV_TV_BORDER_COLOR borderColor)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvDisplayHandle__*, unsigned long, NV_TV_BORDER_COLOR);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_146735488 == 0 && DAT_146734da8 != 0)
        DAT_146735488 = DAT_146734da8(0xaed02700);
    if (DAT_146735488 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvDisplayHandle__*, unsigned long, NV_TV_BORDER_COLOR))DAT_146735488;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xaed02700, &callStart);
    retCode = cast(hNvDisplay, outputId, borderColor);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xaed02700, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
