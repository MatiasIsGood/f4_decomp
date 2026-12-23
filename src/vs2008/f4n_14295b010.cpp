// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum NVAPI_DEVICE_FEATURE_LEVEL { };

struct HINSTANCE__;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735a48;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295b010
extern "C" _NvAPI_Status NvAPI_D3D11_CreateDeviceAndSwapChain(unsigned long* pAdapter, unsigned long DriverType, HINSTANCE__* Software, unsigned int Flags, const unsigned long* pFeatureLevels, unsigned int FeatureLevels, unsigned int SDKVersion, const unsigned long* pSwapChainDesc, unsigned long** ppSwapChain, unsigned long** ppDevice, unsigned long* pFeatureLevel, unsigned long** ppImmediateContext, NVAPI_DEVICE_FEATURE_LEVEL* pSupportedLevel)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735a48 == 0 && DAT_146734da8 != 0)
        DAT_146735a48 = DAT_146734da8(0xBB939EE5);
    if (DAT_146735a48 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long, HINSTANCE__*, unsigned int, const unsigned long*, unsigned int, unsigned int, const unsigned long*, unsigned long**, unsigned long**, unsigned long*, unsigned long**, NVAPI_DEVICE_FEATURE_LEVEL*) = (_NvAPI_Status (*)(unsigned long*, unsigned long, HINSTANCE__*, unsigned int, const unsigned long*, unsigned int, unsigned int, const unsigned long*, unsigned long**, unsigned long**, unsigned long*, unsigned long**, NVAPI_DEVICE_FEATURE_LEVEL*))DAT_146735a48;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xBB939EE5, &callStart);
    retCode = cast(pAdapter, DriverType, Software, Flags, pFeatureLevels, FeatureLevels, SDKVersion, pSwapChainDesc, ppSwapChain, ppDevice, pFeatureLevel, ppImmediateContext, pSupportedLevel);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xBB939EE5, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
