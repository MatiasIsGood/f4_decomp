// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_PIVOT_V1;
struct _NV_CLUSTER_V1;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467355e0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294e6b0
extern "C" _NvAPI_Status NvAPI_GPU_EnumClusterTopologies(unsigned long rootDisplayId, _NV_PIVOT_V1* pPivot, unsigned long thisEnum, _NV_CLUSTER_V1* pClusterTopology)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467355e0 == 0 && DAT_146734da8 != 0)
        DAT_1467355e0 = DAT_146734da8(0x995CD4EB);
    if (DAT_1467355e0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, _NV_PIVOT_V1*, unsigned long, _NV_CLUSTER_V1*) = (_NvAPI_Status (*)(unsigned long, _NV_PIVOT_V1*, unsigned long, _NV_CLUSTER_V1*))DAT_1467355e0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x995CD4EB, &callStart);
    retCode = cast(rootDisplayId, pPivot, thisEnum, pClusterTopology);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x995CD4EB, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
