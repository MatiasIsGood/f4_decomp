// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NVAPI_DITHER_TYPE { };
enum _NVAPI_DITHER_BITS { };
enum _NVAPI_DITHER_MODE { };

struct NvPhysicalGpuHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735138;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429413e0
extern "C" _NvAPI_Status NvAPI_GPU_SetDitherControl(NvPhysicalGpuHandle__* hPhysicalGpu, unsigned long outputId, _NVAPI_DITHER_TYPE type, _NVAPI_DITHER_BITS bits, _NVAPI_DITHER_MODE mode)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735138 == 0 && DAT_146734da8 != 0)
        DAT_146735138 = DAT_146734da8(0xDF0DFCDD);
    if (DAT_146735138 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvPhysicalGpuHandle__*, unsigned long, _NVAPI_DITHER_TYPE, _NVAPI_DITHER_BITS, _NVAPI_DITHER_MODE) = (_NvAPI_Status (*)(NvPhysicalGpuHandle__*, unsigned long, _NVAPI_DITHER_TYPE, _NVAPI_DITHER_BITS, _NVAPI_DITHER_MODE))DAT_146735138;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xDF0DFCDD, &callStart);
    retCode = cast(hPhysicalGpu, outputId, type, bits, mode);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xDF0DFCDD, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
