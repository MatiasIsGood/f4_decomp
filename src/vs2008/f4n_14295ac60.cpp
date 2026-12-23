// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum NVAPI_DEVICE_FEATURE_LEVEL { };

struct HINSTANCE__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735a38;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295ac60
extern "C" _NvAPI_Status NvAPI_D3D10_CreateDeviceAndSwapChain(unsigned long* pAdapter, unsigned long DriverType, HINSTANCE__* Software, unsigned int Flags, unsigned long HardwareLevel, unsigned int SDKVersion, unsigned long* pSwapChainDesc, unsigned long** ppSwapChain, unsigned long** ppDevice, NVAPI_DEVICE_FEATURE_LEVEL* pLevel)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735a38 == 0 && DAT_146734da8 != 0)
        DAT_146735a38 = DAT_146734da8(0x5B803DAF);
    if (DAT_146735a38 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long, HINSTANCE__*, unsigned int, unsigned long, unsigned int, unsigned long*, unsigned long**, unsigned long**, NVAPI_DEVICE_FEATURE_LEVEL*) = (_NvAPI_Status (*)(unsigned long*, unsigned long, HINSTANCE__*, unsigned int, unsigned long, unsigned int, unsigned long*, unsigned long**, unsigned long**, NVAPI_DEVICE_FEATURE_LEVEL*))DAT_146735a38;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x5B803DAF, &callStart);
    retCode = cast(pAdapter, DriverType, Software, Flags, HardwareLevel, SDKVersion, pSwapChainDesc, ppSwapChain, ppDevice, pLevel);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x5B803DAF, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
