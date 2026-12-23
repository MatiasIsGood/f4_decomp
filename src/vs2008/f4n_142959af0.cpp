// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467359d8;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142959af0
extern "C" _NvAPI_Status NvAPI_D3D9_CreateRenderTarget(unsigned long* pDev, unsigned int Width, unsigned int Height, unsigned long Format, unsigned long MultiSample, unsigned long MultisampleQuality, int Lockable, unsigned long** ppSurface, NVDX_ObjectHandle__** pHandle)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467359d8 == 0 && DAT_146734da8 != 0)
        DAT_1467359d8 = DAT_146734da8(0xB3827C8);
    if (DAT_1467359d8 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned int, unsigned int, unsigned long, unsigned long, unsigned long, int, unsigned long**, NVDX_ObjectHandle__**) = (_NvAPI_Status (*)(unsigned long*, unsigned int, unsigned int, unsigned long, unsigned long, unsigned long, int, unsigned long**, NVDX_ObjectHandle__**))DAT_1467359d8;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xB3827C8, &callStart);
    retCode = cast(pDev, Width, Height, Format, MultiSample, MultisampleQuality, Lockable, ppSurface, pHandle);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xB3827C8, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
