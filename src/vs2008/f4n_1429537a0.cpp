// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct tagRECT;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467357a8;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x1429537a0
extern "C" _NvAPI_Status NvAPI_D3D9_ClearRT(unsigned long* pDevice, unsigned long dwNumRects, const tagRECT* pRects, float r, float g, float b, float a)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467357a8 == 0 && DAT_146734da8 != 0)
        DAT_1467357a8 = DAT_146734da8(0x332D3942);
    if (DAT_1467357a8 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long*, unsigned long, const tagRECT*, float, float, float, float) = (_NvAPI_Status (*)(unsigned long*, unsigned long, const tagRECT*, float, float, float, float))DAT_1467357a8;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x332D3942, &callStart);
    retCode = cast(pDevice, dwNumRects, pRects, r, g, b, a);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x332D3942, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
