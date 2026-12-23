// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735db0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142964a10
extern "C" _NvAPI_Status NvAPI_Stereo_SetVertexShaderConstantI(void* hStereoHandle, unsigned int StartRegister, int* pConstantDataMono, int* pConstantDataLeft, int* pConstantDataRight, unsigned int Vector4iCount)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735db0 == 0 && DAT_146734da8 != 0)
        DAT_146735db0 = DAT_146734da8(0x7923BA0E);
    if (DAT_146735db0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(void*, unsigned int, int*, int*, int*, unsigned int) = (_NvAPI_Status (*)(void*, unsigned int, int*, int*, int*, unsigned int))DAT_146735db0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x7923BA0E, &callStart);
    retCode = cast(hStereoHandle, StartRegister, pConstantDataMono, pConstantDataLeft, pConstantDataRight, Vector4iCount);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x7923BA0E, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
