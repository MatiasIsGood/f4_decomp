// twin propagate: copied from matched 0x1429391e0 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x142941280 (_NvAPI_Status NvAPI_GPU_ClientThermalPoliciesSetStatus(NvPhysicalGpuHandle__* hPhysicalGpu, _NV_GPU_CLIENT_THERMAL_POLICIES_STATUS_V2* pClientThermalPoliciesStatus))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };

struct NvDisplayHandle__;
struct _NV_HDCP_INFO_V2;

extern int DAT_146734df0[];
extern void* DAT_146735130;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status FUN_142941280(NvDisplayHandle__* hNvDisplay, _NV_HDCP_INFO_V2* pNvHdcpInfo)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(NvDisplayHandle__*, _NV_HDCP_INFO_V2*);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_146735130 == 0 && DAT_146734da8 != 0)
        DAT_146735130 = DAT_146734da8(0x34C0B13D);
    if (DAT_146735130 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(NvDisplayHandle__*, _NV_HDCP_INFO_V2*))DAT_146735130;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x34C0B13D, &callStart);
    retCode = cast(hNvDisplay, pNvHdcpInfo);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x34C0B13D, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}

