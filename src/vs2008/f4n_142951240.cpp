// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct _NV_RECT;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467356d8;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x142951240
extern "C" _NvAPI_Status NvAPI_Mosaic_GetDisplayViewportsByResolution(unsigned long displayId, unsigned long srcWidth, unsigned long srcHeight, _NV_RECT* viewports, unsigned char* bezelCorrected)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467356d8 == 0 && DAT_146734da8 != 0)
        DAT_1467356d8 = DAT_146734da8(0xDC6DC8D3);
    if (DAT_1467356d8 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(unsigned long, unsigned long, unsigned long, _NV_RECT*, unsigned char*) = (_NvAPI_Status (*)(unsigned long, unsigned long, unsigned long, _NV_RECT*, unsigned char*))DAT_1467356d8;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xDC6DC8D3, &callStart);
    retCode = cast(displayId, srcWidth, srcHeight, viewports, bezelCorrected);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xDC6DC8D3, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
