// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct NvDisplayHandle__;
struct NV_CUSTOM_DISPLAY;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467354d0;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294b640
extern "C" _NvAPI_Status NvAPI_TryCustomDisplay(NvDisplayHandle__* hNvDisplay, unsigned long* pDispOutputId, NV_CUSTOM_DISPLAY* pCustDisp, unsigned long count, unsigned long hwModeSetOnly)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467354d0 == 0 && DAT_146734da8 != 0)
        DAT_1467354d0 = DAT_146734da8(0xBF6C1762);
    if (DAT_1467354d0 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvDisplayHandle__*, unsigned long*, NV_CUSTOM_DISPLAY*, unsigned long, unsigned long) = (_NvAPI_Status (*)(NvDisplayHandle__*, unsigned long*, NV_CUSTOM_DISPLAY*, unsigned long, unsigned long))DAT_1467354d0;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xBF6C1762, &callStart);
    retCode = cast(hNvDisplay, pDispOutputId, pCustDisp, count, hwModeSetOnly);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xBF6C1762, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
