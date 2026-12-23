// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735900;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142957440
extern "C" _NvAPI_Status NvAPI_D3D9_CreateTexture(unsigned long* pDev, unsigned long Width, unsigned long Height, unsigned long Level, unsigned long Flags, unsigned long Format, unsigned long** ppTexture, NVDX_ObjectHandle__** pHandle)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735900 == 0 && DAT_146734da8 != 0)
        DAT_146735900 = DAT_146734da8(0xD5E13573);
    if (DAT_146735900 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long**, NVDX_ObjectHandle__**) = (_NvAPI_Status (*)(unsigned long*, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long**, NVDX_ObjectHandle__**))DAT_146735900;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xD5E13573, &callStart);
    retCode = cast(pDev, Width, Height, Level, Flags, Format, ppTexture, pHandle);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xD5E13573, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
