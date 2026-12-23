// twin propagate: copied from matched 0x142939fe0 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x1429433e0 (_NvAPI_Status NvAPI_GPU_QueryActiveApps(NvPhysicalGpuHandle__* hPhysicalGpu, NV_3D_APP_INFO_V2* apps, unsigned long* total))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };


extern int DAT_146734df0[];
extern void* DAT_1467351f0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status FUN_1429433e0(unsigned long* pExpertDetailLevel, unsigned long* pExpertReportMask, unsigned long* pExpertOutputMask)
{
    _NVAPI_MODULE_ID nvapiModuleId = NVAPI_MODULE_ID_0;
    _NvAPI_Status retCode;
    unsigned __int64 callStart;
    _NvAPI_Status (*cast)(unsigned long*, unsigned long*, unsigned long*);

    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] + 1;
    retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != NVAPI_OK) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return retCode;
    }
    if (DAT_1467351f0 == 0 && DAT_146734da8 != 0)
        DAT_1467351f0 = DAT_146734da8(0x65B1C5F5);
    if (DAT_1467351f0 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(unsigned long*, unsigned long*, unsigned long*))DAT_1467351f0;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x65B1C5F5, &callStart);
    retCode = cast(pExpertDetailLevel, pExpertReportMask, pExpertOutputMask);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x65B1C5F5, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
