// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_146734e88;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142939b80
extern "C" _NvAPI_Status NvAPI_OGL_ExpertModeSet(unsigned long expertDetailLevel, unsigned long expertReportMask, unsigned long expertOutputMask, void (*expertCallback)(unsigned int, unsigned int, unsigned int, int, const char*))
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_146734e88 == 0 && DAT_146734da8 != 0)
        DAT_146734e88 = DAT_146734da8(0x3805EF7A);
    if (DAT_146734e88 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long, unsigned long, void (*)(unsigned int, unsigned int, unsigned int, int, const char*)) = (_NvAPI_Status (*)(unsigned long, unsigned long, unsigned long, void (*)(unsigned int, unsigned int, unsigned int, int, const char*)))DAT_146734e88;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0x3805EF7A, &callStart);
    retCode = cast(expertDetailLevel, expertReportMask, expertOutputMask, expertCallback);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0x3805EF7A, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
