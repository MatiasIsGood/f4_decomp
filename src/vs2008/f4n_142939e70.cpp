// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146734e98;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142939e70
extern "C" _NvAPI_Status NvAPI_OGL_ExpertModeDefaultsSet(unsigned long expertDetailLevel, unsigned long expertReportMask, unsigned long expertOutputMask)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146734e98 == 0 && DAT_146734da8 != 0)
        DAT_146734e98 = DAT_146734da8(0xB47A657E);
    if (DAT_146734e98 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long, unsigned long) = (_NvAPI_Status (*)(unsigned long, unsigned long, unsigned long))DAT_146734e98;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xB47A657E, &callStart);
    retCode = cast(expertDetailLevel, expertReportMask, expertOutputMask);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xB47A657E, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
