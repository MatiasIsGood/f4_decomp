// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_PERF_PSTATE_CLIENT_LIMIT_ID { };
enum _NV_GPU_PERF_PSTATE_ID { };

struct NvPhysicalGpuHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467350e0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429404a0
extern "C" _NvAPI_Status NvAPI_GPU_SetPstateClientLimits(NvPhysicalGpuHandle__* hPhysicalGpu, _NV_PERF_PSTATE_CLIENT_LIMIT_ID limitId, _NV_GPU_PERF_PSTATE_ID PstateLimit)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467350e0 == 0 && DAT_146734da8 != 0)
        DAT_1467350e0 = DAT_146734da8(0xFDFC7D49);
    if (DAT_1467350e0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, _NV_PERF_PSTATE_CLIENT_LIMIT_ID, _NV_GPU_PERF_PSTATE_ID) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, _NV_PERF_PSTATE_CLIENT_LIMIT_ID, _NV_GPU_PERF_PSTATE_ID))DAT_1467350e0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xFDFC7D49, &callStart);
    retCode = cast(hPhysicalGpu, limitId, PstateLimit);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xFDFC7D49, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
