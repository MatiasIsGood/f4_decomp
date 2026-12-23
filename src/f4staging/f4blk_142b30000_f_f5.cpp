// src/f4staging/f4blk_142b30000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142b3f900
namespace f4m_142b3f900 {
// dynamic initializer for 'fMaxAngleDeltaToTurnInPlaceS'  // src: PDB 1.10.155

extern unsigned DAT_1467347b4;                        // _tls_index
extern unsigned __int64 DAT_145edb528;                // INISettingCollection instance
extern unsigned char DAT_1438ac5e0[];                 // fMaxAngleDeltaToTurnInPlaceS setting
extern "C" __declspec(thread) int DAT_146a8c9c0;      // dynamic-initialization guard

void FUN_140024120();                    // initialize the INI settings collection
__int64 FUN_142936bcc(__int64);          // register an atexit callback
void FUN_142c03db0();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 FUN_142b3f900()
{
    int savedGuard = DAT_146a8c9c0;
    DAT_146a8c9c0 = 99;

    FUN_140024120();

    void* collection = (void*)DAT_145edb528;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1438ac5e0);

    DAT_146a8c9c0 = savedGuard;

    return FUN_142936bcc((__int64)FUN_142c03db0);
}
}   // namespace f4m_142b3f900

// @f4 0x142b3f970
namespace f4m_142b3f970 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142c03df0();
extern "C" uint8_t DAT_1438ac5f8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3f970() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_1438ac5f8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142c03df0);
}
}   // namespace f4m_142b3f970

// @f4 0x142b3fa00
namespace f4m_142b3fa00 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_1438ac610;

void FUN_140024120();
void DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142b3fa00()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_1438ac610);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding);
}
}   // namespace f4m_142b3fa00
