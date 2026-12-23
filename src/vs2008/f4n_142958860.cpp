// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NVAPI_SETRESOURCEHINT_CATEGORY { };

struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735970;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142958860
extern "C" _NvAPI_Status NvAPI_D3D9_SetResourceHint(unsigned long* pDev, NVDX_ObjectHandle__* obj, _NVAPI_SETRESOURCEHINT_CATEGORY dwHintCategory, unsigned long dwHintName, unsigned long* pdwHintValue)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735970 == 0 && DAT_146734da8 != 0)
        DAT_146735970 = DAT_146734da8(0x905F5C27);
    if (DAT_146735970 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, NVDX_ObjectHandle__*, _NVAPI_SETRESOURCEHINT_CATEGORY, unsigned long, unsigned long*) = (_NvAPI_Status (*)(unsigned long*, NVDX_ObjectHandle__*, _NVAPI_SETRESOURCEHINT_CATEGORY, unsigned long, unsigned long*))DAT_146735970;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x905F5C27, &callStart);
    retCode = cast(pDev, obj, dwHintCategory, dwHintName, pdwHintValue);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x905F5C27, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
