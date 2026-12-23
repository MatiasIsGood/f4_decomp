// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.
#include <string.h>

enum _NvAPI_Status { };

struct HINSTANCE__;
struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

void InitCriticalSection();
void DeInitCriticalSection();

extern _RTL_CRITICAL_SECTION DAT_146734d80;
extern void* (*DAT_146734da8)(unsigned int id);
extern void (*DAT_146734db8)(unsigned int id, unsigned __int64* callStart);
extern void (*DAT_146734dc0)(unsigned int id, unsigned __int64 callStart, _NvAPI_Status retCode);
extern HINSTANCE__* DAT_146734dc8[];
extern bool DAT_146734de8[];
extern int DAT_146734df0[];
extern unsigned long DAT_146734e00[];
extern void* DAT_146734e10[];

// src: PC_PDB_2019 0x142938400
extern "C" _NvAPI_Status NvAPI_Unload()
{
    InitCriticalSection();
    _NvAPI_Status (*nvapiUnload)() = 0;
    DAT_146734de8[0] = true;
    if (DAT_146734dc8[0] == 0 || DAT_146734da8 == 0)
    {
        DAT_146734de8[0] = false;
        return (_NvAPI_Status)-4;
    }
    if (DAT_146734df0[0] != 0)
    {
        DAT_146734de8[0] = false;
        return (_NvAPI_Status)-1;
    }
    EnterCriticalSection(&DAT_146734d80);
    DAT_146734e00[0]--;
    if (DAT_146734e00[0] != 0)
    {
        DAT_146734de8[0] = false;
        LeaveCriticalSection(&DAT_146734d80);
        return (_NvAPI_Status)0;
    }
    nvapiUnload = (_NvAPI_Status (*)())DAT_146734da8(0xD22BDD7E);
    if (nvapiUnload == 0)
    {
        DAT_146734de8[0] = false;
        LeaveCriticalSection(&DAT_146734d80);
        return (_NvAPI_Status)-3;
    }
    if (nvapiUnload() != 0)
    {
        DAT_146734e00[0]++;
        DAT_146734de8[0] = false;
        LeaveCriticalSection(&DAT_146734d80);
        return (_NvAPI_Status)-1;
    }
    DAT_146734da8 = 0;
    FreeLibrary(DAT_146734dc8[0]);
    DAT_146734dc8[0] = 0;
    DAT_146734db8 = 0;
    DAT_146734dc0 = 0;
    DAT_146734df0[0] = 0;
    DAT_146734e00[0] = 0;
    memset(DAT_146734e10, 0, 0x1200);
    DAT_146734de8[0] = false;
    LeaveCriticalSection(&DAT_146734d80);
    DeInitCriticalSection();
    return (_NvAPI_Status)0;
}
