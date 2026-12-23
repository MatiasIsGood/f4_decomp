// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_PWR_SOURCE_INFO { };
enum _NV_SELECT_INFO { };
enum _NV_LEVEL_INFO { };

struct NvPhysicalGpuHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735338;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142946d60
extern "C" _NvAPI_Status NvAPI_GPU_SetPowerMizerInfo(NvPhysicalGpuHandle__* hPhysicalGpu, _NV_PWR_SOURCE_INFO powerSourceInfo, _NV_SELECT_INFO select, _NV_LEVEL_INFO levelInfo)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735338 == 0 && DAT_146734da8 != 0)
        DAT_146735338 = DAT_146734da8(0x50016C78);
    if (DAT_146735338 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, _NV_PWR_SOURCE_INFO, _NV_SELECT_INFO, _NV_LEVEL_INFO) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, _NV_PWR_SOURCE_INFO, _NV_SELECT_INFO, _NV_LEVEL_INFO))DAT_146735338;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x50016C78, &callStart);
    retCode = cast(hPhysicalGpu, powerSourceInfo, select, levelInfo);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x50016C78, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
