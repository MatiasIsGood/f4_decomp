// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_DISPLAY_MODE_INFO;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146735428;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142949790
extern "C" _NvAPI_Status NvAPI_DISP_OverrideDisplayModeList(unsigned long displayId, unsigned long modeCount, _NV_DISPLAY_MODE_INFO* modeList, unsigned long enableOutput)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146735428 == 0 && DAT_146734da8 != 0)
        DAT_146735428 = DAT_146734da8(0x291BFF2);
    if (DAT_146735428 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long, _NV_DISPLAY_MODE_INFO*, unsigned long) = (_NvAPI_Status (*)(unsigned long, unsigned long, _NV_DISPLAY_MODE_INFO*, unsigned long))DAT_146735428;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x291BFF2, &callStart);
    retCode = cast(displayId, modeCount, modeList, enableOutput);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x291BFF2, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
