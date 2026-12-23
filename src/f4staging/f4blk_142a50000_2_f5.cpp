// src/f4staging/f4blk_142a50000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a52060
namespace f4m_142a52060 {
extern __declspec(thread) uint32_t DAT_146a8c9c0;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
	~MemoryContextScope() { DAT_146a8c9c0 = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* DAT_1458e1030;   // the singleton
extern unsigned char DAT_1437334b0[];         // the setting object
void FUN_1400240b0();                          // creates the singleton on first use
void DestroyGameSetting_fDefaultEmotionTransitionTime();
int FUN_142936bcc(void (*function)());         // atexit

// src: STRING "fDefaultEmotionTransitionTime" (the key of the setting at DAT_1437334b0)
void InitGameSetting_fDefaultEmotionTransitionTime()
{
	{
		MemoryContextScope scope(0x63);
		FUN_1400240b0();
		DAT_1458e1030->Add(DAT_1437334b0);
	}
	FUN_142936bcc(DestroyGameSetting_fDefaultEmotionTransitionTime);
}
}   // namespace f4m_142a52060

// @f4 0x142a520d0
namespace f4m_142a520d0 {
// src: PC_PDB_2019 0x142a520d0: fEyeAnimDownMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a520d0 and its atexit
// destructor 0x142bb6590.
SettingT<GameSettingCollection> fEyeAnimDownMaxTexCoordOffset("fEyeAnimDownMaxTexCoordOffset", -0.1f);
}   // namespace f4m_142a520d0

// @f4 0x142a52140
namespace f4m_142a52140 {
// src: PC_PDB_2019 0x142a52140: fEyeAnimLeftRightMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52140 and its atexit
// destructor 0x142bb65d0.
SettingT<GameSettingCollection> fEyeAnimLeftRightMaxTexCoordOffset("fEyeAnimLeftRightMaxTexCoordOffset", 0.2f);
}   // namespace f4m_142a52140

// @f4 0x142a521b0
namespace f4m_142a521b0 {
// src: PC_PDB_2019 0x142a521b0: fEyeAnimUpMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a521b0 and its atexit
// destructor 0x142bb6610.
SettingT<GameSettingCollection> fEyeAnimUpMaxTexCoordOffset("fEyeAnimUpMaxTexCoordOffset", 0.1f);
}   // namespace f4m_142a521b0

// @f4 0x142a52220
namespace f4m_142a52220 {
// src: PC_PDB_2019 0x142a52220: fEyeDownMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52220 and its atexit
// destructor 0x142bb6650.
SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees("fEyeDownMaximumAngleDegrees", -24.0f);
}   // namespace f4m_142a52220

// @f4 0x142a52290
namespace f4m_142a52290 {
// src: PC_PDB_2019 0x142a52290: fEyeDownMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52290 and its atexit
// destructor 0x142bb6690.
SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset("fEyeDownMaximumSaccadeCoordOffset", -0.03f);
}   // namespace f4m_142a52290

// @f4 0x142a52300
namespace f4m_142a52300 {
// src: PC_PDB_2019 0x142a52300: fEyeDownMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52300 and its atexit
// destructor 0x142bb66d0.
SettingT<GameSettingCollection> fEyeDownMaximumTexCoordOffset("fEyeDownMaximumTexCoordOffset", -0.1f);
}   // namespace f4m_142a52300

// @f4 0x142a52370
namespace f4m_142a52370 {
// src: PC_PDB_2019 0x142a52370: fEyeDownReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52370 and its atexit
// destructor 0x142bb6710.
SettingT<GameSettingCollection> fEyeDownReleaseOnExtents("fEyeDownReleaseOnExtents", -0.08f);
}   // namespace f4m_142a52370

// @f4 0x142a523e0
namespace f4m_142a523e0 {
// src: PC_PDB_2019 0x142a523e0: fEyeForceBlinkMaxTime. One definition, two functions: its dynamic initializer 0x142a523e0 and its atexit
// destructor 0x142bb6750.
SettingT<GameSettingCollection> fEyeForceBlinkMaxTime("fEyeForceBlinkMaxTime", 6.0f);
}   // namespace f4m_142a523e0

// @f4 0x142a52450
namespace f4m_142a52450 {
// src: PC_PDB_2019 0x142a52450: fEyeForceBlinkMinTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52450 and its atexit
// destructor 0x142bb6790.
SettingT<GameSettingCollection> fEyeForceBlinkMinTexCoordOffset("fEyeForceBlinkMinTexCoordOffset", 0.04f);
}   // namespace f4m_142a52450

// @f4 0x142a524c0
namespace f4m_142a524c0 {
// src: PC_PDB_2019 0x142a524c0: fEyeHoldTimeDuringSpeaking. One definition, two functions: its dynamic initializer 0x142a524c0 and its atexit
// destructor 0x142bb67d0.
SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking("fEyeHoldTimeDuringSpeaking", 3.5f);
}   // namespace f4m_142a524c0

// @f4 0x142a525a0
namespace f4m_142a525a0 {
// src: PC_PDB_2019 0x142a525a0: fEyeLeftRightMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a525a0 and its atexit
// destructor 0x142bb6850.
SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset("fEyeLeftRightMaximumSaccadeCoordOffset", 0.07f);
}   // namespace f4m_142a525a0

// @f4 0x142a52610
namespace f4m_142a52610 {
// src: PC_PDB_2019 0x142a52610: fEyeLeftRightMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52610 and its atexit
// destructor 0x142bb6890.
SettingT<GameSettingCollection> fEyeLeftRightMaximumTexCoordOffset("fEyeLeftRightMaximumTexCoordOffset", 0.2f);
}   // namespace f4m_142a52610

// @f4 0x142a52680
namespace f4m_142a52680 {
// src: PC_PDB_2019 0x142a52680: fEyeLeftRightReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52680 and its atexit
// destructor 0x142bb68d0.
SettingT<GameSettingCollection> fEyeLeftRightReleaseOnExtents("fEyeLeftRightReleaseOnExtents", 0.16f);
}   // namespace f4m_142a52680

// @f4 0x142a526f0
namespace f4m_142a526f0 {
// src: PC_PDB_2019 0x142a526f0: fEyeMaxTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a526f0 and its atexit
// destructor 0x142bb6910.
SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition("fEyeMaxTimeOnSaccadeBeforeTransition", 0.9f);
}   // namespace f4m_142a526f0

// @f4 0x142a52840
namespace f4m_142a52840 {
// src: PC_PDB_2019 0x142a52840: fEyeMinTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52840 and its atexit
// destructor 0x142bb69d0.
SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade("fEyeMinTimeOnTargetBeforeSaccade", 1.2f);
}   // namespace f4m_142a52840

// @f4 0x142a52920
namespace f4m_142a52920 {
// src: PC_PDB_2019 0x142a52920: fEyeProjectionMult. One definition, two functions: its dynamic initializer 0x142a52920 and its atexit
// destructor 0x142bb6a50.
SettingT<GameSettingCollection> fEyeProjectionMult("fEyeProjectionMult", 0.25f);
}   // namespace f4m_142a52920

// @f4 0x142a52990
namespace f4m_142a52990 {
// src: PC_PDB_2019 0x142a52990: fEyeTrackTimeToDiscomfort. One definition, two functions: its dynamic initializer 0x142a52990 and its atexit
// destructor 0x142bb6a90.
SettingT<GameSettingCollection> fEyeTrackTimeToDiscomfort("fEyeTrackTimeToDiscomfort", 0.25f);
}   // namespace f4m_142a52990

// @f4 0x142a52a00
namespace f4m_142a52a00 {
// src: PC_PDB_2019 0x142a52a00: fEyeTrackTimeToRestAfterDiscomfort. One definition, two functions: its dynamic initializer 0x142a52a00 and its atexit
// destructor 0x142bb6ad0.
SettingT<GameSettingCollection> fEyeTrackTimeToRestAfterDiscomfort("fEyeTrackTimeToRestAfterDiscomfort", 0.5f);
}   // namespace f4m_142a52a00

// @f4 0x142a52b50
namespace f4m_142a52b50 {
// src: PC_PDB_2019 0x142a52b50: fEyeUpMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52b50 and its atexit
// destructor 0x142bb6b90.
SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset("fEyeUpMaximumSaccadeCoordOffset", 0.0f);
}   // namespace f4m_142a52b50

// @f4 0x142a52c30
namespace f4m_142a52c30 {
// src: PC_PDB_2019 0x142a52c30: fEyeUpReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52c30 and its atexit
// destructor 0x142bb6c10.
SettingT<GameSettingCollection> fEyeUpReleaseOnExtents("fEyeUpReleaseOnExtents", 0.07f);
}   // namespace f4m_142a52c30

// @f4 0x142a52ca0
namespace f4m_142a52ca0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6c50();
extern "C" uint8_t DAT_1437333d8[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52ca0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_1437333d8);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6c50);
}
}   // namespace f4m_142a52ca0

// @f4 0x142a52d10
namespace f4m_142a52d10 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6c90();
extern "C" uint8_t DAT_1437333c0[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52d10() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_1437333c0);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6c90);
}
}   // namespace f4m_142a52d10

// @f4 0x142a52dc0
namespace f4m_142a52dc0 {
// src: PC_PDB_2019 0x142a52dc0: fMaxEyeSaccadePerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52dc0 and its atexit
// destructor 0x142bb6cd0.
SettingT<GameSettingCollection> fMaxEyeSaccadePerSecondTexCoords("fMaxEyeSaccadePerSecondTexCoords", 1.6f);
}   // namespace f4m_142a52dc0

// @f4 0x142a52e30
namespace f4m_142a52e30 {
// src: PC_PDB_2019 0x142a52e30: fMaxLeftRightEyeMovementPerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52e30 and its atexit
// destructor 0x142bb6d10.
SettingT<GameSettingCollection> fMaxLeftRightEyeMovementPerSecondTexCoords("fMaxLeftRightEyeMovementPerSecondTexCoords", 2.0f);
}   // namespace f4m_142a52e30

// @f4 0x142a52ea0
namespace f4m_142a52ea0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6d50();
extern "C" uint8_t DAT_143733120[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52ea0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733120);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6d50);
}
}   // namespace f4m_142a52ea0

// @f4 0x142a52f50
namespace f4m_142a52f50 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6d90();
extern "C" uint8_t DAT_143733348[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52f50() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733348);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6d90);
}
}   // namespace f4m_142a52f50

// @f4 0x142a52fc0
namespace f4m_142a52fc0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142bb6dd0();
extern "C" uint8_t DAT_143733270[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52fc0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_143733270);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142bb6dd0);
}
}   // namespace f4m_142a52fc0
