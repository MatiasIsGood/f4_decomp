// twin propagate: copied from matched 0x142938ab0 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x14293cf40 (_NvAPI_Status NvAPI_GPU_GetFlatPanelInfo(NvPhysicalGpuHandle__* hPhysicalGpu, unsigned long outputId, NV_GPU_FLAT_PANEL_INFO* pFlatPanelInfo))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NvPhysicalGpuHandle__;
struct _NV_GPU_CONNECTOR_INFO_V1;

extern int DAT_146734df0[];
extern void* DAT_146734fb0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status FUN_14293cf40(NvPhysicalGpuHandle__* hPhysicalGpu, unsigned long outputId, _NV_GPU_CONNECTOR_INFO_V1* pConnectorInfo)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, unsigned long, _NV_GPU_CONNECTOR_INFO_V1*);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_146734fb0 == 0 && DAT_146734da8 != 0)
        DAT_146734fb0 = DAT_146734da8(0x36CFF969);
    if (DAT_146734fb0 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, unsigned long, _NV_GPU_CONNECTOR_INFO_V1*))DAT_146734fb0;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x36CFF969, &callStart);
    retCode = cast(hPhysicalGpu, outputId, pConnectorInfo);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x36CFF969, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
