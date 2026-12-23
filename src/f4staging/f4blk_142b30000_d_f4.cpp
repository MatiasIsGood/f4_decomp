// src/f4staging/f4blk_142b30000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b3da80
namespace f4m_142b3da80 {
// dynamic initializer for 'fAvoidNodeRadiusAddSC'  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                        // _tls_index
extern unsigned __int64 DAT_145edb528;                // INISettingCollection instance
extern unsigned char DAT_1438aa400[];                 // fAvoidNodeRadiusAddSC setting
extern "C" __declspec(thread) int DAT_146a8c9c0;      // dynamic-initialization guard

void FUN_140024120();                    // initialize the INI settings collection
__int64 FUN_142936bcc(__int64);          // register an atexit callback
void FUN_142c03700();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 FUN_142b3da80()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();

    void* collection = (void*)DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1438aa400);

    DAT_146a8c9c0 = savedGuard;

    return FUN_142936bcc((__int64)FUN_142c03700);
}
}   // namespace f4m_142b3da80
