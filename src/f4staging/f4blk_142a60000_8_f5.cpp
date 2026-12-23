// src/f4staging/f4blk_142a60000_8_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a68040
namespace f4m_142a68040 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bbf3e0();
extern "C" uint8_t DAT_143749f68[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a68040() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143749f68);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bbf3e0);
}
}   // namespace f4m_142a68040

// @f4 0x142a682f0
namespace f4m_142a682f0 {
// src: PC_PDB_2019 0x142a682f0: fFloatingObjectBobbingForceMultiplier. One definition, two functions: its dynamic initializer 0x142a682f0 and its atexit
// destructor 0x142bbf5b0.
SettingT<INISettingCollection> fFloatingObjectBobbingForceMultiplier("fFloatingObjectBobbingForceMultiplier:Havok", 0.1f);
}   // namespace f4m_142a682f0

// @f4 0x142a68360
namespace f4m_142a68360 {
// src: PC_PDB_2019 0x142a68360: fFloatingObjectClampOffsetForceDistanceFromCenter. One definition, two functions: its dynamic initializer 0x142a68360 and its atexit
// destructor 0x142bbf5f0.
SettingT<INISettingCollection> fFloatingObjectClampOffsetForceDistanceFromCenter("fFloatingObjectClampOffsetForceDistanceFromCenter:Havok", 0.1f);
}   // namespace f4m_142a68360

// @f4 0x142a683d0
namespace f4m_142a683d0 {
// src: PC_PDB_2019 0x142a683d0: fFloatingObjectFlattenedPrecisionMod. One definition, two functions: its dynamic initializer 0x142a683d0 and its atexit
// destructor 0x142bbf630.
SettingT<INISettingCollection> fFloatingObjectFlattenedPrecisionMod("fFloatingObjectFlattenedPrecisionMod:Havok", 0.01f);
}   // namespace f4m_142a683d0

// @f4 0x142a68440
namespace f4m_142a68440 {
// src: PC_PDB_2019 0x142a68440: fFloatingObjectStartBobAtSubmergedPercent. One definition, two functions: its dynamic initializer 0x142a68440 and its atexit
// destructor 0x142bbf670.
SettingT<INISettingCollection> fFloatingObjectStartBobAtSubmergedPercent("fFloatingObjectStartBobAtSubmergedPercent:Havok", 0.25f);
}   // namespace f4m_142a68440

// @f4 0x142a68510
namespace f4m_142a68510 {
// src: PC_PDB_2019 0x142a68510: fWaterGravityFactor. One definition, two functions: its dynamic initializer 0x142a68510 and its atexit
// destructor 0x142bbf6b0.
SettingT<INISettingCollection> fWaterGravityFactor("fWaterGravityFactor:Havok", 0.1f);
}   // namespace f4m_142a68510

// @f4 0x142a68ed0
namespace f4m_142a68ed0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bbfd40();
extern "C" uint8_t DAT_14374a708[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a68ed0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374a708);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bbfd40);
}
}   // namespace f4m_142a68ed0

// @f4 0x142a68f40
namespace f4m_142a68f40 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_145edb528;
extern uint8_t DAT_14374a840;

void FUN_140024120();
void DestroyINISetting_fExteriorWaterReflectionThreshold_Water();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a68f40()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_140024120();
	DAT_145edb528->Register(&DAT_14374a840);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(DestroyINISetting_fExteriorWaterReflectionThreshold_Water);
}
}   // namespace f4m_142a68f40

// @f4 0x142a68fb0
namespace f4m_142a68fb0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bbfdc0();
extern "C" uint8_t DAT_14374a858[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a68fb0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_14374a858);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bbfdc0);
}
}   // namespace f4m_142a68fb0
