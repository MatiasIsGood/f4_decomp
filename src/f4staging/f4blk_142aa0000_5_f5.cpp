// src/f4staging/f4blk_142aa0000_5_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa5a00
namespace f4m_142aa5a00 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bdde90();
extern "C" uint8_t DAT_143792c08[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa5a00() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143792c08);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bdde90);
}
}   // namespace f4m_142aa5a00

// @f4 0x142aa5aa0
namespace f4m_142aa5aa0 {
// src: PC_PDB_2019 0x142aa5aa0: fElevatorFadeStartTime. One definition, two functions: its dynamic initializer 0x142aa5aa0 and its atexit
// destructor 0x142bdded0.
SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);
}   // namespace f4m_142aa5aa0

// @f4 0x142aa5b10
namespace f4m_142aa5b10 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bddf10();
extern "C" uint8_t DAT_143792c20[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa5b10() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143792c20);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bddf10);
}
}   // namespace f4m_142aa5b10

// @f4 0x142aa5b80
namespace f4m_142aa5b80 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143792b78;

void FUN_140024120();
void DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142aa5b80()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143792b78);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding);
}
}   // namespace f4m_142aa5b80

// @f4 0x142aa5bf0
namespace f4m_142aa5bf0 {
// src: PC_PDB_2019 0x142aa5bf0: fFootIKDistance. One definition, two functions: its dynamic initializer 0x142aa5bf0 and its atexit
// destructor 0x142bddf90.
SettingT<INISettingCollection> fFootIKDistance("fFootIKDistance:GamePlay", 1024.0f);
}   // namespace f4m_142aa5bf0

// @f4 0x142aa5c60
namespace f4m_142aa5c60 {
// src: PC_PDB_2019 0x142aa5c60: fHardLandingDamageThreshold. One definition, two functions: its dynamic initializer 0x142aa5c60 and its atexit
// destructor 0x142bddfd0.
SettingT<INISettingCollection> fHardLandingDamageThreshold("fHardLandingDamageThreshold:Audio", 500.0f);
}   // namespace f4m_142aa5c60

// @f4 0x142aa5cd0
namespace f4m_142aa5cd0 {
// src: PC_PDB_2019 0x142aa5cd0: fHitEffectThresholdMod. One definition, two functions: its dynamic initializer 0x142aa5cd0 and its atexit
// destructor 0x142bde010.
SettingT<INISettingCollection> fHitEffectThresholdMod("fHitEffectThresholdMod:Combat", 0.04f);
}   // namespace f4m_142aa5cd0

// @f4 0x142aa5d40
namespace f4m_142aa5d40 {
// src: PC_PDB_2019 0x142aa5d40: fHitEffectThresholdSevere. One definition, two functions: its dynamic initializer 0x142aa5d40 and its atexit
// destructor 0x142bde050.
SettingT<INISettingCollection> fHitEffectThresholdSevere("fHitEffectThresholdSevere:Combat", 0.043f);
}   // namespace f4m_142aa5d40

// @f4 0x142aa5db0
namespace f4m_142aa5db0 {
// src: PC_PDB_2019 0x142aa5db0: fHitVectorDelay. One definition, two functions: its dynamic initializer 0x142aa5db0 and its atexit
// destructor 0x142bde090.
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);
}   // namespace f4m_142aa5db0

// @f4 0x142aa5e20
namespace f4m_142aa5e20 {
// src: PC_PDB_2019 0x142aa5e20: fJumpAnimDelay. One definition, two functions: its dynamic initializer 0x142aa5e20 and its atexit
// destructor 0x142bde0d0.
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);
}   // namespace f4m_142aa5e20

// @f4 0x142aa5e90
namespace f4m_142aa5e90 {
// src: PC_PDB_2019 0x142aa5e90: fLookAtPointZOffsetS. One definition, two functions: its dynamic initializer 0x142aa5e90 and its atexit
// destructor 0x142bde110.
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);
}   // namespace f4m_142aa5e90

// @f4 0x142aa5f40
namespace f4m_142aa5f40 {
// src: PC_PDB_2019 0x142aa5f40: fMaxFrameCounterDifferenceToConsiderVisibleS. One definition, two functions: its dynamic initializer 0x142aa5f40 and its atexit
// destructor 0x142bde150.
SettingT<INISettingCollection> fMaxFrameCounterDifferenceToConsiderVisibleS("fMaxFrameCounterDifferenceToConsiderVisible:Animation", 0.06666667f);
}   // namespace f4m_142aa5f40

// @f4 0x142aa5fb0
namespace f4m_142aa5fb0 {
// src: PC_PDB_2019 0x142aa5fb0: fMaxPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa5fb0 and its atexit
// destructor 0x142bde190.
SettingT<INISettingCollection> fMaxPathLookAtPointDistSC("fMaxPathLookAtPointDist:HeadTracking", 512.0f);
}   // namespace f4m_142aa5fb0
