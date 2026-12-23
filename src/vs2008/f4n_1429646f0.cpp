// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735da0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429646f0
extern "C" _NvAPI_Status NvAPI_Stereo_SetVertexShaderConstantF(void* hStereoHandle, unsigned int StartRegister, float* pConstantDataMono, float* pConstantDataLeft, float* pConstantDataRight, unsigned int Vector4fCount)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735da0 == 0 && DAT_146734da8 != 0)
        DAT_146735da0 = DAT_146734da8(0x416C07B3);
    if (DAT_146735da0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(void*, unsigned int, float*, float*, float*, unsigned int) = (_NvAPI_Status (*)(void*, unsigned int, float*, float*, float*, unsigned int))DAT_146735da0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x416C07B3, &callStart);
    retCode = cast(hStereoHandle, StartRegister, pConstantDataMono, pConstantDataLeft, pConstantDataRight, Vector4fCount);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x416C07B3, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
