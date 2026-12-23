// twin propagate: copied from matched 0x142939fe0 (imm-masked-identical body), references renamed positionally; constants substituted
// src: PC_PDB_2019 0x14295d620 (_NvAPI_Status NvAPI_D3D11_CreateRasterizerState(unsigned long* pDevice, const NvAPI_D3D11_RASTERIZER_DESC_EX* pRasterizerDesc, unsigned long** ppRasterizerState))
// NVIDIA generated API entry stub: counts the call per module, validates the module, looks up the
// interface by ID once, calls through it and reports the call to the optional tracing hooks.
enum _NvAPI_Status { NVAPI_OK = 0, NVAPI_NO_IMPLEMENTATION = -3 };
enum _NVAPI_MODULE_ID { NVAPI_MODULE_ID_0 = 0 };


extern int DAT_146734df0[];
extern void* DAT_146735b18;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* start);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 start, int status);

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID moduleId);

_NvAPI_Status FUN_14295d620(unsigned long* pExpertDetailLevel, unsigned long* pExpertReportMask, unsigned long* pExpertOutputMask)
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
    if (DAT_146735b18 == 0 && DAT_146734da8 != 0)
        DAT_146735b18 = DAT_146734da8(0xDB8D28AF);
    if (DAT_146735b18 == 0) {
        DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
        return NVAPI_NO_IMPLEMENTATION;
    }
    cast = (_NvAPI_Status (*)(unsigned long*, unsigned long*, unsigned long*))DAT_146735b18;
    callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xDB8D28AF, &callStart);
    retCode = cast(pExpertDetailLevel, pExpertReportMask, pExpertOutputMask);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xDB8D28AF, callStart, retCode);
    DAT_146734df0[nvapiModuleId] = DAT_146734df0[nvapiModuleId] - 1;
    return retCode;
}
