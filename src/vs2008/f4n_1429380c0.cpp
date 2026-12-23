// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.
#include <string.h>

enum _NvAPI_Status { };
enum _NVAPI_MODULE_ID { };

struct HINSTANCE__;

extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(HINSTANCE__* module, const char* procName);

extern void* (*DAT_146734da8)(unsigned int id);
extern void* (*DAT_146734db0)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);
extern void* DAT_146734e10[];

// src: PC_PDB_2019 0x1429380c0
_NvAPI_Status Module_InitializeHelper(HINSTANCE__* hMod, _NVAPI_MODULE_ID moduleId)
{
    if (moduleId == 0)
    {
        _NvAPI_Status (*initInterface)() = 0;
        _NvAPI_Status status;
        DAT_146734da8 = (void* (*)(unsigned int))GetProcAddress(hMod, "nvapi_QueryInterface");
        if (DAT_146734da8 == 0)
            return (_NvAPI_Status)-1;
        initInterface = (_NvAPI_Status (*)())DAT_146734da8(0x150E828);
        if (initInterface == 0)
        {
            DAT_146734da8 = 0;
            return (_NvAPI_Status)-1;
        }
        status = initInterface();
        if (status != 0)
        {
            DAT_146734da8 = 0;
            return status;
        }
        DAT_146734db8 = (void (*)(unsigned int, unsigned __int64*))DAT_146734da8(0x33C7358C);
        DAT_146734dc0 = (void (*)(unsigned int, unsigned __int64, _NvAPI_Status))DAT_146734da8(0x593E8644);
        if (DAT_146734db8 == 0 || DAT_146734dc0 != 0)
        {
            DAT_146734db8 = 0;
            DAT_146734dc0 = 0;
        }
    }
    else if (moduleId == 1)
    {
        DAT_146734db0 = (void* (*)(unsigned int))GetProcAddress(hMod, "nvapi_pepQueryInterface");
        if (DAT_146734db0 == 0)
            return (_NvAPI_Status)-1;
    }
    memset(DAT_146734e10, 0, 0x1200);
    return (_NvAPI_Status)0;
}
