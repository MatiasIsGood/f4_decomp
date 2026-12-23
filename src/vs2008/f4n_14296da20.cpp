#include "f4_common.h"

struct HINSTANCE_14296da20;

extern "C" __declspec(dllimport) int __stdcall FreeLibrary(HINSTANCE_14296da20* hLibModule);

// The system modules the secure-load wrappers load on first use, and the entry points cached from each
extern HINSTANCE_14296da20* DAT_146736018;   // shell32
extern void* DAT_146736020;
extern void* DAT_1467360c8;
extern void* DAT_1467360d0;
extern void* DAT_1467360d8;
extern void* DAT_1467360e0;
extern HINSTANCE_14296da20* DAT_146736028;
extern void* DAT_146736038;
extern void* DAT_146736030;
extern HINSTANCE_14296da20* DAT_146736088;   // advapi32
extern void* DAT_146736090;
extern void* DAT_146736098;
extern void* DAT_1467360a0;
extern void* DAT_1467360b8;
extern void* DAT_1467360c0;
extern HINSTANCE_14296da20* DAT_1467360a8;
extern void* DAT_1467360b0;
extern HINSTANCE_14296da20* DAT_146736040;
extern void* DAT_146736048;
extern void* DAT_146736050;
extern void* DAT_146736058;
extern void* DAT_146736060;
extern void* DAT_146736068;
extern void* DAT_146736070;
extern void* DAT_146736078;
extern void* DAT_146736080;

// src: PC_PDB_2019 0x14296da20 (frees the modules and cached entry points of the secure-load wrappers)
extern "C" void __cdecl nvReleaseSecureLoadLibraryResources()
{
    if (DAT_146736018 != 0)
    {
        DAT_146736020 = 0;
        DAT_1467360c8 = 0;
        DAT_1467360d0 = 0;
        DAT_1467360d8 = 0;
        DAT_1467360e0 = 0;
        FreeLibrary(DAT_146736018);
        DAT_146736018 = 0;
    }

    if (DAT_146736028 != 0)
    {
        DAT_146736038 = 0;
        DAT_146736030 = 0;
        FreeLibrary(DAT_146736028);
        DAT_146736028 = 0;
    }

    if (DAT_146736088 != 0)
    {
        DAT_146736090 = 0;
        DAT_146736098 = 0;
        DAT_1467360a0 = 0;
        DAT_1467360b8 = 0;
        DAT_1467360c0 = 0;
        FreeLibrary(DAT_146736088);
        DAT_146736088 = 0;
    }

    if (DAT_1467360a8 != 0)
    {
        DAT_1467360b0 = 0;
        FreeLibrary(DAT_1467360a8);
        DAT_1467360a8 = 0;
    }

    if (DAT_146736040 != 0)
    {
        DAT_146736048 = 0;
        DAT_146736050 = 0;
        DAT_146736058 = 0;
        DAT_146736060 = 0;
        DAT_146736068 = 0;
        DAT_146736070 = 0;
        DAT_146736078 = 0;
        DAT_146736080 = 0;
        FreeLibrary(DAT_146736040);
        DAT_146736040 = 0;
    }
}
