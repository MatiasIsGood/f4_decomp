// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;
struct tagRECT;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467359d0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142959960
extern "C" _NvAPI_Status NvAPI_D3D9_StretchRect(unsigned long* pDev, NVDX_ObjectHandle__* hSrcObj, const tagRECT* pSourceRect, NVDX_ObjectHandle__* hDstObj, const tagRECT* pDestRect, unsigned long Filter)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467359d0 == 0 && DAT_146734da8 != 0)
        DAT_1467359d0 = DAT_146734da8(0xAEAECD41);
    if (DAT_1467359d0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, NVDX_ObjectHandle__*, const tagRECT*, NVDX_ObjectHandle__*, const tagRECT*, unsigned long) = (_NvAPI_Status (*)(unsigned long*, NVDX_ObjectHandle__*, const tagRECT*, NVDX_ObjectHandle__*, const tagRECT*, unsigned long))DAT_1467359d0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xAEAECD41, &callStart);
    retCode = cast(pDev, hSrcObj, pSourceRect, hDstObj, pDestRect, Filter);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xAEAECD41, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
