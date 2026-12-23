// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NVDX_ObjectHandle__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735978;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429589f0
extern "C" _NvAPI_Status NvAPI_D3D9_Lock(unsigned long* pDev, NVDX_ObjectHandle__* obj, unsigned long dwLockFlags, void** ppAddress, unsigned long* pPitch)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735978 == 0 && DAT_146734da8 != 0)
        DAT_146735978 = DAT_146734da8(0x6317345C);
    if (DAT_146735978 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, NVDX_ObjectHandle__*, unsigned long, void**, unsigned long*) = (_NvAPI_Status (*)(unsigned long*, NVDX_ObjectHandle__*, unsigned long, void**, unsigned long*))DAT_146735978;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x6317345C, &callStart);
    retCode = cast(pDev, obj, dwLockFlags, ppAddress, pPitch);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x6317345C, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
