// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum NV_COOLER_POLICY { };

struct NvPhysicalGpuHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467350a0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14293f960
extern "C" _NvAPI_Status NvAPI_GPU_RestoreCoolerPolicyTable(NvPhysicalGpuHandle__* hPhysicalGpu, unsigned long* pCoolerIndex, unsigned long coolerCount, NV_COOLER_POLICY policy)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467350a0 == 0 && DAT_146734da8 != 0)
        DAT_1467350a0 = DAT_146734da8(0xD8C4FE63);
    if (DAT_1467350a0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, unsigned long*, unsigned long, NV_COOLER_POLICY) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, unsigned long*, unsigned long, NV_COOLER_POLICY))DAT_1467350a0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xD8C4FE63, &callStart);
    retCode = cast(hPhysicalGpu, pCoolerIndex, coolerCount, policy);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xD8C4FE63, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
