// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735df8;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142965820
extern "C" _NvAPI_Status NvAPI_Stereo_GetPixelShaderConstantI(void* hStereoHandle, unsigned int StartRegister, int* pConstantDataMono, int* pConstantDataLeft, int* pConstantDataRight, unsigned int Vector4iCount)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735df8 == 0 && DAT_146734da8 != 0)
        DAT_146735df8 = DAT_146734da8(0xECD8F8CF);
    if (DAT_146735df8 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(void*, unsigned int, int*, int*, int*, unsigned int) = (_NvAPI_Status (*)(void*, unsigned int, int*, int*, int*, unsigned int))DAT_146735df8;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xECD8F8CF, &callStart);
    retCode = cast(hStereoHandle, StartRegister, pConstantDataMono, pConstantDataLeft, pConstantDataRight, Vector4iCount);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xECD8F8CF, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
