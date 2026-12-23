// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NvPhysicalGpuHandle__;
struct NV_GPU_COOLER_POLICY_TABLE;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735098;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14293f7e0
extern "C" _NvAPI_Status NvAPI_GPU_SetCoolerPolicyTable(NvPhysicalGpuHandle__* hPhysicalGpu, unsigned long coolerIndex, NV_GPU_COOLER_POLICY_TABLE* pCoolerTable, unsigned long count)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735098 == 0 && DAT_146734da8 != 0)
        DAT_146735098 = DAT_146734da8(0x987947CD);
    if (DAT_146735098 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, unsigned long, NV_GPU_COOLER_POLICY_TABLE*, unsigned long) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, unsigned long, NV_GPU_COOLER_POLICY_TABLE*, unsigned long))DAT_146735098;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x987947CD, &callStart);
    retCode = cast(hPhysicalGpu, coolerIndex, pCoolerTable, count);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x987947CD, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
