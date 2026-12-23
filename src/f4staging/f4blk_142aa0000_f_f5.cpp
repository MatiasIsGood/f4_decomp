// src/f4staging/f4blk_142aa0000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaf180
namespace f4m_142aaf180 {
// src: PC_PDB_2019 0x142aaf180: fSprintAccelerationMultSC. One definition, two functions: its dynamic initializer 0x142aaf180 and its atexit
// destructor 0x142be52f0.
SettingT<INISettingCollection> fSprintAccelerationMultSC("fSprintAccelerationMult:Pathfinding", 10.0f);
}   // namespace f4m_142aaf180

// @f4 0x142aaf1f0
namespace f4m_142aaf1f0 {
// src: PC_PDB_2019 0x142aaf1f0: fSprintAngleToPathThresholdSC. One definition, two functions: its dynamic initializer 0x142aaf1f0 and its atexit
// destructor 0x142be5330.
SettingT<INISettingCollection> fSprintAngleToPathThresholdSC("fSprintAngleToPathThreshold:Pathfinding", 5.0f);
}   // namespace f4m_142aaf1f0

// @f4 0x142aaf260
namespace f4m_142aaf260 {
// src: PC_PDB_2019 0x142aaf260: fSprintDistToPathThresholdRadiusMultSC. One definition, two functions: its dynamic initializer 0x142aaf260 and its atexit
// destructor 0x142be5370.
SettingT<INISettingCollection> fSprintDistToPathThresholdRadiusMultSC("fSprintDistToPathThresholdRadiusMult:Pathfinding", 0.5f);
}   // namespace f4m_142aaf260

// @f4 0x142aaf550
namespace f4m_142aaf550 {
// src: PC_PDB_2019 0x142aaf550: fMinStairSpeedSC. One definition, two functions: its dynamic initializer 0x142aaf550 and its atexit
// destructor 0x142be5460.
SettingT<INISettingCollection> fMinStairSpeedSC("fMinStairSpeed:Pathfinding", 80.0f);
}   // namespace f4m_142aaf550

// @f4 0x142aafb30
namespace f4m_142aafb30 {
// InitINISetting_fMinFailureDistance_Pathfinding: start-up: registers the INI setting fMinFailureDistance_Pathfinding with its collection and queues its exit handler.
// src: reasoned (its exit handler is the registry's DestroyINISetting_fMinFailureDistance_Pathfinding; the registry names its siblings InitINISetting_*)

struct Setting_142aafb30;

struct SettingCollection_142aafb30
{
	virtual void Unk00();
	virtual void AddSetting(Setting_142aafb30* a_setting);  // 08
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // per-thread memory context id
extern SettingCollection_142aafb30* DAT_145edb528;  // the setting collection
extern Setting_142aafb30 DAT_143799f10;          // the setting

void FUN_140024120();
int FUN_142936bcc(void (*a_func)());  // atexit
void DestroyINISetting_fMinFailureDistance_Pathfinding();

void InitINISetting_fMinFailureDistance_Pathfinding()
{
	uint32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 0x63;
	FUN_140024120();
	DAT_145edb528->AddSetting(&DAT_143799f10);
	DAT_146a8c9c0 = saved;
	FUN_142936bcc(DestroyINISetting_fMinFailureDistance_Pathfinding);
}
}   // namespace f4m_142aafb30

// @f4 0x142aafbe0
namespace f4m_142aafbe0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be5610();
extern "C" uint8_t DAT_143799ef8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aafbe0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143799ef8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be5610);
}
}   // namespace f4m_142aafbe0

// @f4 0x142aafc50
namespace f4m_142aafc50 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be5650();
extern "C" uint8_t DAT_143799ee0[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aafc50() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143799ee0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be5650);
}
}   // namespace f4m_142aafc50

// @f4 0x142aafcc0
namespace f4m_142aafcc0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_140024120();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142be5690();
extern "C" uint8_t DAT_143799ec8[];
extern "C" void** DAT_145edb528;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aafcc0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_140024120();
    ((void (__fastcall *)(void*, void*))((void**)DAT_145edb528[0])[1])(DAT_145edb528, &DAT_143799ec8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142be5690);
}
}   // namespace f4m_142aafcc0
