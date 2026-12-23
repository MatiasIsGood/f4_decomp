// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_ENUM_DIRECTMODE_DISPLAY_FLAG { };

struct _NV_DIRECT_MODE_DISPLAY_HANDLE;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735660;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294fd00
extern "C" _NvAPI_Status NvAPI_DISP_EnumerateDirectModeDisplays(unsigned long vendorId, unsigned long* pNumDisplays, _NV_DIRECT_MODE_DISPLAY_HANDLE* phDisplay, _NV_ENUM_DIRECTMODE_DISPLAY_FLAG flag)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735660 == 0 && DAT_146734da8 != 0)
        DAT_146735660 = DAT_146734da8(0x602F60D8);
    if (DAT_146735660 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long*, _NV_DIRECT_MODE_DISPLAY_HANDLE*, _NV_ENUM_DIRECTMODE_DISPLAY_FLAG) = (_NvAPI_Status (*)(unsigned long, unsigned long*, _NV_DIRECT_MODE_DISPLAY_HANDLE*, _NV_ENUM_DIRECTMODE_DISPLAY_FLAG))DAT_146735660;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x602F60D8, &callStart);
    retCode = cast(vendorId, pNumDisplays, phDisplay, flag);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x602F60D8, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
