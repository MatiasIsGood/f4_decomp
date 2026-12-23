// Written from the game's code with the shared map's names; NVIDIA's NVAPI source was not used.

enum _NvAPI_Status { };

struct HINSTANCE__;
struct _RTL_CRITICAL_SECTION;

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION* criticalSection);
extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE__* module);

void InitCriticalSection();
void DeInitCriticalSection();

extern _RTL_CRITICAL_SECTION DAT_146734d80;
extern void* (*DAT_146734db0)(unsigned int id);
extern HINSTANCE__* DAT_146734dc8[];
extern bool DAT_146734de8[];
extern int DAT_146734df0[];
extern unsigned long DAT_146734e00[];

// src: PC_PDB_2019 0x142938590
extern "C" _NvAPI_Status NvAPI_Power_Unload()
{
    InitCriticalSection();
    _NvAPI_Status (*nvapiUnload)() = 0;
    DAT_146734de8[1] = true;
    if (DAT_146734dc8[1] == 0 || DAT_146734db0 == 0)
    {
        DAT_146734de8[1] = false;
        return (_NvAPI_Status)-4;
    }
    if (DAT_146734df0[1] != 0)
    {
        DAT_146734de8[1] = false;
        return (_NvAPI_Status)-1;
    }
    EnterCriticalSection(&DAT_146734d80);
    DAT_146734e00[1]--;
    if (DAT_146734e00[1] != 0)
    {
        LeaveCriticalSection(&DAT_146734d80);
        return (_NvAPI_Status)0;
    }
    DAT_146734db0 = 0;
    FreeLibrary(DAT_146734dc8[1]);
    DAT_146734dc8[1] = 0;
    DAT_146734df0[1] = 0;
    DAT_146734e00[1] = 0;
    LeaveCriticalSection(&DAT_146734d80);
    DeInitCriticalSection();
    DAT_146734de8[1] = false;
    return (_NvAPI_Status)0;
}
