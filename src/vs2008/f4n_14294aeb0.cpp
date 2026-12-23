// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };
enum _NV_TIMING_OVERRIDE { };

struct NvDisplayHandle__;
// src: PDB 1.10.155 (member layout)
struct NV_TIMING_FLAG
{
    unsigned long isInterlaced : 4;
    unsigned long reserved0 : 12;
    union
    {
        unsigned long tvFormat : 8;
        unsigned long ceaId : 8;
        unsigned long nvPsfId : 8;
    };
    unsigned long scaling : 8;
};

struct _NV_TIMING;

_NvAPI_Status ValidateModuleHandle(_NVAPI_MODULE_ID nvapiModuleId);

extern int DAT_146734df0[];
extern void* DAT_1467354a8;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);

// src: PC_PDB_2019 0x14294aeb0
extern "C" _NvAPI_Status NvAPI_GetTiming(NvDisplayHandle__* hNvDisplay, unsigned long width, unsigned long height, float rr, NV_TIMING_FLAG flag, unsigned long outputId, _NV_TIMING_OVERRIDE type, _NV_TIMING* pT)
{
    _NVAPI_MODULE_ID nvapiModuleId = (_NVAPI_MODULE_ID)0;
    DAT_146734df0[nvapiModuleId]++;
    _NvAPI_Status retCode = ValidateModuleHandle(nvapiModuleId);
    if (retCode != 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return retCode;
    }
    if (DAT_1467354a8 == 0 && DAT_146734da8 != 0)
        DAT_1467354a8 = DAT_146734da8(0xAFC4833E);
    if (DAT_1467354a8 == 0)
    {
        DAT_146734df0[nvapiModuleId]--;
        return (_NvAPI_Status)-3;
    }
    _NvAPI_Status (*cast)(NvDisplayHandle__*, unsigned long, unsigned long, float, NV_TIMING_FLAG, unsigned long, _NV_TIMING_OVERRIDE, _NV_TIMING*) = (_NvAPI_Status (*)(NvDisplayHandle__*, unsigned long, unsigned long, float, NV_TIMING_FLAG, unsigned long, _NV_TIMING_OVERRIDE, _NV_TIMING*))DAT_1467354a8;
    unsigned __int64 callStart = 0;
    if (DAT_146734db8 != 0)
        DAT_146734db8(0xAFC4833E, &callStart);
    retCode = cast(hNvDisplay, width, height, rr, flag, outputId, type, pT);
    if (DAT_146734dc0 != 0)
        DAT_146734dc0(0xAFC4833E, callStart, retCode);
    DAT_146734df0[nvapiModuleId]--;
    return retCode;
}
