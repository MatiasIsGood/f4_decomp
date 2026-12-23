// src/f4staging/f4blk_142aa0000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa6020
namespace f4m_142aa6020 {
// src: PC_PDB_2019 0x142aa6020: fMaxSpeedPercentageDifferenceToAttemptFootSyncS. One definition, two functions: its dynamic initializer 0x142aa6020 and its atexit
// destructor 0x142bde1d0.
SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding", 0.05f);
}   // namespace f4m_142aa6020

// @f4 0x142aa6090
namespace f4m_142aa6090 {
// src: PC_PDB_2019 0x142aa6090: fMinBloodDamage. One definition, two functions: its dynamic initializer 0x142aa6090 and its atexit
// destructor 0x142bde210.
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);
}   // namespace f4m_142aa6090

// @f4 0x142aa6100
namespace f4m_142aa6100 {
// src: PC_PDB_2019 0x142aa6100: fMinPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa6100 and its atexit
// destructor 0x142bde250.
SettingT<INISettingCollection> fMinPathLookAtPointDistSC("fMinPathLookAtPointDist:HeadTracking", 128.0f);
}   // namespace f4m_142aa6100

// @f4 0x142aa6170
namespace f4m_142aa6170 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_143792bd8;

void FUN_140024120();
void DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142aa6170()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_143792bd8);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor);
}
}   // namespace f4m_142aa6170

// @f4 0x142aa61e0
namespace f4m_142aa61e0 {
// src: PC_PDB_2019 0x142aa61e0: fPathLookAtPointTimeSC. One definition, two functions: its dynamic initializer 0x142aa61e0 and its atexit
// destructor 0x142bde2d0.
SettingT<INISettingCollection> fPathLookAtPointTimeSC("fPathLookAtPointTime:HeadTracking", 2.0f);
}   // namespace f4m_142aa61e0

// @f4 0x142aa6250
namespace f4m_142aa6250 {
// src: PC_PDB_2019 0x142aa6250: fPlayerFlyingMountBaseTargetSpeed. One definition, two functions: its dynamic initializer 0x142aa6250 and its atexit
// destructor 0x142bde310.
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);
}   // namespace f4m_142aa6250

// @f4 0x142aa62c0
namespace f4m_142aa62c0 {
// src: PC_PDB_2019 0x142aa62c0: fPlayerMaxLookDown. One definition, two functions: its dynamic initializer 0x142aa62c0 and its atexit
// destructor 0x142bde350.
SettingT<INISettingCollection> fPlayerMaxLookDown("fPlayerMaxLookDown:Controls", -80.0f);
}   // namespace f4m_142aa62c0

// @f4 0x142aa6330
namespace f4m_142aa6330 {
// src: PC_PDB_2019 0x142aa6330: fPlayerMaxLookUp. One definition, two functions: its dynamic initializer 0x142aa6330 and its atexit
// destructor 0x142bde390.
SettingT<INISettingCollection> fPlayerMaxLookUp("fPlayerMaxLookUp:Controls", 80.0f);
}   // namespace f4m_142aa6330

// @f4 0x142aa63a0
namespace f4m_142aa63a0 {
// src: PC_PDB_2019 0x142aa63a0: fQuadrupedPitchMult. One definition, two functions: its dynamic initializer 0x142aa63a0 and its atexit
// destructor 0x142bde3d0.
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);
}   // namespace f4m_142aa63a0

// @f4 0x142aa6410
namespace f4m_142aa6410 {
// src: PC_PDB_2019 0x142aa6410: fRotSpeedCondScaleMinSC. One definition, two functions: its dynamic initializer 0x142aa6410 and its atexit
// destructor 0x142bde410.
SettingT<INISettingCollection> fRotSpeedCondScaleMinSC("fRotSpeedCondScaleMin:Pathfinding", 0.5f);
}   // namespace f4m_142aa6410

// @f4 0x142aa64c0
namespace f4m_142aa64c0 {
// src: PC_PDB_2019 0x142aa64c0: fUpdateDelaySecondsMax. One definition, two functions: its dynamic initializer 0x142aa64c0 and its atexit
// destructor 0x142bde450.
SettingT<INISettingCollection> fUpdateDelaySecondsMax("fUpdateDelaySecondsMax:HeadTracking", 1.5f);
}   // namespace f4m_142aa64c0

// @f4 0x142aa6530
namespace f4m_142aa6530 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bde490();
extern "C" uint8_t DAT_143792998[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa6530() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143792998);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bde490);
}
}   // namespace f4m_142aa6530

// @f4 0x142aa65a0
namespace f4m_142aa65a0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bde4d0();
extern "C" uint8_t DAT_143792bf0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa65a0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143792bf0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bde4d0);
}
}   // namespace f4m_142aa65a0
