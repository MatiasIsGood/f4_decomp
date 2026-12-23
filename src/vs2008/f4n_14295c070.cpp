// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct tagRECT;
struct HWND__;
struct _RGNDATA;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735aa0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14295c070
extern "C" _NvAPI_Status NvAPI_D3D9_Present(unsigned long* pDevice, unsigned long* pSwapChain, const tagRECT* pSourceRect, const tagRECT* pDestRect, HWND__* hDestWindowOverride, const _RGNDATA* pDirtyRegion)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735aa0 == 0 && DAT_146734da8 != 0)
        DAT_146735aa0 = DAT_146734da8(0x5650BEB);
    if (DAT_146735aa0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long*, const tagRECT*, const tagRECT*, HWND__*, const _RGNDATA*) = (_NvAPI_Status (*)(unsigned long*, unsigned long*, const tagRECT*, const tagRECT*, HWND__*, const _RGNDATA*))DAT_146735aa0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x5650BEB, &callStart);
    retCode = cast(pDevice, pSwapChain, pSourceRect, pDestRect, hDestWindowOverride, pDirtyRegion);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x5650BEB, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
