// src/f4staging/f4blk_142a30000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a32020
namespace f4m_142a32020 {
// src: PC_PDB_2019 0x142a32020: fPersuasionMinSelect. One definition, two functions: its dynamic initializer 0x142a32020 and its atexit
// destructor 0x142ba2f70.
SettingT<GameSettingCollection> fPersuasionMinSelect("fPersuasionMinSelect", 0.0f);
}   // namespace f4m_142a32020

// @f4 0x142a32090
namespace f4m_142a32090 {
// src: PC_PDB_2019 0x142a32090: fPersuasionShape. One definition, two functions: its dynamic initializer 0x142a32090 and its atexit
// destructor 0x142ba2fb0.
SettingT<GameSettingCollection> fPersuasionShape("fPersuasionShape", 10.0f);
}   // namespace f4m_142a32090

// @f4 0x142a32100
namespace f4m_142a32100 {
// src: PC_PDB_2019 0x142a32100: fPickpocketSkillUsesCurve. One definition, two functions: its dynamic initializer 0x142a32100 and its atexit
// destructor 0x142ba2ff0.
SettingT<GameSettingCollection> fPickpocketSkillUsesCurve("fPickpocketSkillUsesCurve", 1.0f);
}   // namespace f4m_142a32100

// @f4 0x142a32170
namespace f4m_142a32170 {
// src: PC_PDB_2019 0x142a32170: fPlayerDetectActorValue. One definition, two functions: its dynamic initializer 0x142a32170 and its atexit
// destructor 0x142ba3030.
SettingT<GameSettingCollection> fPlayerDetectActorValue("fPlayerDetectActorValue", -35.0f);
}   // namespace f4m_142a32170

// @f4 0x142a321e0
namespace f4m_142a321e0 {
// src: PC_PDB_2019 0x142a321e0: fPlayerDropDistance. One definition, two functions: its dynamic initializer 0x142a321e0 and its atexit
// destructor 0x142ba3070.
SettingT<GameSettingCollection> fPlayerDropDistance("fPlayerDropDistance", 100.0f);
}   // namespace f4m_142a321e0

// @f4 0x142a32250
namespace f4m_142a32250 {
// src: PC_PDB_2019 0x142a32250: fPlayerFireWeaponEvent. One definition, two functions: its dynamic initializer 0x142a32250 and its atexit
// destructor 0x142ba30b0.
SettingT<GameSettingCollection> fPlayerFireWeaponEvent("fPlayerFireWeaponEvent", 10.0f);
}   // namespace f4m_142a32250

// @f4 0x142a322c0
namespace f4m_142a322c0 {
// src: PC_PDB_2019 0x142a322c0: fPlayerFlyingMountMaxPitch. One definition, two functions: its dynamic initializer 0x142a322c0 and its atexit
// destructor 0x142ba30f0.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxPitch("fPlayerFlyingMountMaxPitch", 30.0f);
}   // namespace f4m_142a322c0

// @f4 0x142a32330
namespace f4m_142a32330 {
// src: PC_PDB_2019 0x142a32330: fPlayerFlyingMountMaxRoll. One definition, two functions: its dynamic initializer 0x142a32330 and its atexit
// destructor 0x142ba3130.
SettingT<GameSettingCollection> fPlayerFlyingMountMaxRoll("fPlayerFlyingMountMaxRoll", 45.0f);
}   // namespace f4m_142a32330

// @f4 0x142a323a0
namespace f4m_142a323a0 {
// src: PC_PDB_2019 0x142a323a0: fPlayerHealthHeartbeatFast. One definition, two functions: its dynamic initializer 0x142a323a0 and its atexit
// destructor 0x142ba3170.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatFast("fPlayerHealthHeartbeatFast", 0.1f);
}   // namespace f4m_142a323a0

// @f4 0x142a32410
namespace f4m_142a32410 {
// src: PC_PDB_2019 0x142a32410: fPlayerHealthHeartbeatSlow. One definition, two functions: its dynamic initializer 0x142a32410 and its atexit
// destructor 0x142ba31b0.
SettingT<GameSettingCollection> fPlayerHealthHeartbeatSlow("fPlayerHealthHeartbeatSlow", 0.2f);
}   // namespace f4m_142a32410

// @f4 0x142a32480
namespace f4m_142a32480 {
// src: PC_PDB_2019 0x142a32480: fPlayerMaxBlockResistance. One definition, two functions: its dynamic initializer 0x142a32480 and its atexit
// destructor 0x142ba31f0.
SettingT<GameSettingCollection> fPlayerMaxBlockResistance("fPlayerMaxBlockResistance", 100.0f);
}   // namespace f4m_142a32480

// @f4 0x142a324f0
namespace f4m_142a324f0 {
// src: PC_PDB_2019 0x142a324f0: fPotionGoldValueMult. One definition, two functions: its dynamic initializer 0x142a324f0 and its atexit
// destructor 0x142ba3230.
SettingT<GameSettingCollection> fPotionGoldValueMult("fPotionGoldValueMult", 1.0f);
}   // namespace f4m_142a324f0

// @f4 0x142a32560
namespace f4m_142a32560 {
// src: PC_PDB_2019 0x142a32560: fPotionMortPestleMult. One definition, two functions: its dynamic initializer 0x142a32560 and its atexit
// destructor 0x142ba3270.
SettingT<GameSettingCollection> fPotionMortPestleMult("fPotionMortPestleMult", 0.25f);
}   // namespace f4m_142a32560

// @f4 0x142a325d0
namespace f4m_142a325d0 {
// src: PC_PDB_2019 0x142a325d0: fPotionT1AleDurMult. One definition, two functions: its dynamic initializer 0x142a325d0 and its atexit
// destructor 0x142ba32b0.
SettingT<GameSettingCollection> fPotionT1AleDurMult("fPotionT1AleDurMult", -0.01f);
}   // namespace f4m_142a325d0

// @f4 0x142a32640
namespace f4m_142a32640 {
// src: PC_PDB_2019 0x142a32640: fPotionT1AleMagMult. One definition, two functions: its dynamic initializer 0x142a32640 and its atexit
// destructor 0x142ba32f0.
SettingT<GameSettingCollection> fPotionT1AleMagMult("fPotionT1AleMagMult", -0.01f);
}   // namespace f4m_142a32640

// @f4 0x142a326b0
namespace f4m_142a326b0 {
// src: PC_PDB_2019 0x142a326b0: fPotionT1CalDurMult. One definition, two functions: its dynamic initializer 0x142a326b0 and its atexit
// destructor 0x142ba3330.
SettingT<GameSettingCollection> fPotionT1CalDurMult("fPotionT1CalDurMult", 0.0025f);
}   // namespace f4m_142a326b0

// @f4 0x142a32720
namespace f4m_142a32720 {
// src: PC_PDB_2019 0x142a32720: fPotionT1CalMagMult. One definition, two functions: its dynamic initializer 0x142a32720 and its atexit
// destructor 0x142ba3370.
SettingT<GameSettingCollection> fPotionT1CalMagMult("fPotionT1CalMagMult", 0.0035f);
}   // namespace f4m_142a32720

// @f4 0x142a32790
namespace f4m_142a32790 {
// src: PC_PDB_2019 0x142a32790: fPotionT1MagMult. One definition, two functions: its dynamic initializer 0x142a32790 and its atexit
// destructor 0x142ba33b0.
SettingT<GameSettingCollection> fPotionT1MagMult("fPotionT1MagMult", 2.5f);
}   // namespace f4m_142a32790

// @f4 0x142a32800
namespace f4m_142a32800 {
// src: PC_PDB_2019 0x142a32800: fPotionT1RetDurMult. One definition, two functions: its dynamic initializer 0x142a32800 and its atexit
// destructor 0x142ba33f0.
SettingT<GameSettingCollection> fPotionT1RetDurMult("fPotionT1RetDurMult", 0.003f);
}   // namespace f4m_142a32800

// @f4 0x142a32870
namespace f4m_142a32870 {
// src: PC_PDB_2019 0x142a32870: fPotionT1RetMagMult. One definition, two functions: its dynamic initializer 0x142a32870 and its atexit
// destructor 0x142ba3430.
SettingT<GameSettingCollection> fPotionT1RetMagMult("fPotionT1RetMagMult", 0.005f);
}   // namespace f4m_142a32870

// @f4 0x142a328e0
namespace f4m_142a328e0 {
// src: PC_PDB_2019 0x142a328e0: fPotionT2AleDurMult. One definition, two functions: its dynamic initializer 0x142a328e0 and its atexit
// destructor 0x142ba3470.
SettingT<GameSettingCollection> fPotionT2AleDurMult("fPotionT2AleDurMult", -0.02f);
}   // namespace f4m_142a328e0

// @f4 0x142a32950
namespace f4m_142a32950 {
// src: PC_PDB_2019 0x142a32950: fPotionT2CalDurMult. One definition, two functions: its dynamic initializer 0x142a32950 and its atexit
// destructor 0x142ba34b0.
SettingT<GameSettingCollection> fPotionT2CalDurMult("fPotionT2CalDurMult", 0.0025f);
}   // namespace f4m_142a32950

// @f4 0x142a329c0
namespace f4m_142a329c0 {
// src: PC_PDB_2019 0x142a329c0: fPotionT2RetDurMult. One definition, two functions: its dynamic initializer 0x142a329c0 and its atexit
// destructor 0x142ba34f0.
SettingT<GameSettingCollection> fPotionT2RetDurMult("fPotionT2RetDurMult", 0.0035f);
}   // namespace f4m_142a329c0

// @f4 0x142a32a30
namespace f4m_142a32a30 {
// src: PC_PDB_2019 0x142a32a30: fPotionT3AleMagMult. One definition, two functions: its dynamic initializer 0x142a32a30 and its atexit
// destructor 0x142ba3530.
SettingT<GameSettingCollection> fPotionT3AleMagMult("fPotionT3AleMagMult", -0.01f);
}   // namespace f4m_142a32a30

// @f4 0x142a32aa0
namespace f4m_142a32aa0 {
// src: PC_PDB_2019 0x142a32aa0: fPotionT3CalMagMult. One definition, two functions: its dynamic initializer 0x142a32aa0 and its atexit
// destructor 0x142ba3570.
SettingT<GameSettingCollection> fPotionT3CalMagMult("fPotionT3CalMagMult", 0.003f);
}   // namespace f4m_142a32aa0

// @f4 0x142a32b10
namespace f4m_142a32b10 {
// src: PC_PDB_2019 0x142a32b10: fPotionT3RetMagMult. One definition, two functions: its dynamic initializer 0x142a32b10 and its atexit
// destructor 0x142ba35b0.
SettingT<GameSettingCollection> fPotionT3RetMagMult("fPotionT3RetMagMult", 0.005f);
}   // namespace f4m_142a32b10

// @f4 0x142a32b80
namespace f4m_142a32b80 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142ba35f0();
extern "C" uint8_t DAT_14372c658[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a32b80() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_14372c658);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142ba35f0);
}
}   // namespace f4m_142a32b80

// @f4 0x142a32bf0
namespace f4m_142a32bf0 {
extern "C" __declspec(thread) uint32_t DAT_146a8c9c0;
extern "C" void FUN_1400240b0();
extern "C" int FUN_142936bcc(void (*fn)());
extern "C" void __cdecl FUN_142ba3630();
extern "C" uint8_t DAT_14372a858[];
extern "C" void** DAT_1458e1030;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a32bf0() {
    uint32_t prev = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x63;
    FUN_1400240b0();
    ((void (__fastcall *)(void*, void*))((void**)DAT_1458e1030[0])[1])(DAT_1458e1030, &DAT_14372a858);
    DAT_146a8c9c0 = prev;
    FUN_142936bcc(FUN_142ba3630);
}
}   // namespace f4m_142a32bf0

// @f4 0x142a32c60
namespace f4m_142a32c60 {
extern __declspec(thread) int32_t DAT_146a8c9c0;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* DAT_1458e1030;
extern uint8_t DAT_14372a870;

void FUN_1400240b0();
void SettingDestructor_fPowerArmorPCArmorDamageMultiplier();  // src: symbol name
int FUN_142936bcc(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int FUN_142a32c60()
{
	int32_t saved = DAT_146a8c9c0;
	DAT_146a8c9c0 = 99;
	FUN_1400240b0();
	DAT_1458e1030->Register(&DAT_14372a870);
	DAT_146a8c9c0 = saved;
	return FUN_142936bcc(SettingDestructor_fPowerArmorPCArmorDamageMultiplier);
}
}   // namespace f4m_142a32c60

// @f4 0x142a32cd0
namespace f4m_142a32cd0 {
// src: PC_PDB_2019 0x142a32cd0: fPowerArmorPowerDrainPerActionPoint. One definition, two functions: its dynamic initializer 0x142a32cd0 and its atexit
// destructor 0x142ba36b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerActionPoint("fPowerArmorPowerDrainPerActionPoint", 0.5f);
}   // namespace f4m_142a32cd0

// @f4 0x142a32d40
namespace f4m_142a32d40 {
// src: PC_PDB_2019 0x142a32d40: fPowerArmorPowerDrainPerImpactLand. One definition, two functions: its dynamic initializer 0x142a32d40 and its atexit
// destructor 0x142ba36f0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerImpactLand("fPowerArmorPowerDrainPerImpactLand", 10.0f);
}   // namespace f4m_142a32d40

// @f4 0x142a32db0
namespace f4m_142a32db0 {
// src: PC_PDB_2019 0x142a32db0: fPowerArmorPowerDrainPerJump. One definition, two functions: its dynamic initializer 0x142a32db0 and its atexit
// destructor 0x142ba3730.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerJump("fPowerArmorPowerDrainPerJump", 5.0f);
}   // namespace f4m_142a32db0

// @f4 0x142a32e20
namespace f4m_142a32e20 {
// src: PC_PDB_2019 0x142a32e20: fPowerArmorPowerDrainPerMeleeAttack. One definition, two functions: its dynamic initializer 0x142a32e20 and its atexit
// destructor 0x142ba3770.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerMeleeAttack("fPowerArmorPowerDrainPerMeleeAttack", 5.0f);
}   // namespace f4m_142a32e20

// @f4 0x142a32e90
namespace f4m_142a32e90 {
// src: PC_PDB_2019 0x142a32e90: fPowerArmorPowerDrainPerSecondRunning. One definition, two functions: its dynamic initializer 0x142a32e90 and its atexit
// destructor 0x142ba37b0.
SettingT<GameSettingCollection> fPowerArmorPowerDrainPerSecondRunning("fPowerArmorPowerDrainPerSecondRunning", 0.5f);
}   // namespace f4m_142a32e90

// @f4 0x142a32f00
namespace f4m_142a32f00 {
// src: PC_PDB_2019 0x142a32f00: fReFocusOnDialogueActor. One definition, two functions: its dynamic initializer 0x142a32f00 and its atexit
// destructor 0x142ba37f0.
SettingT<GameSettingCollection> fReFocusOnDialogueActor("fReFocusOnDialogueActor", 1.0f);
}   // namespace f4m_142a32f00

// @f4 0x142a32f70
namespace f4m_142a32f70 {
// src: PC_PDB_2019 0x142a32f70: fRechargeGoldMult. One definition, two functions: its dynamic initializer 0x142a32f70 and its atexit
// destructor 0x142ba3830.
SettingT<GameSettingCollection> fRechargeGoldMult("fRechargeGoldMult", 2.0f);
}   // namespace f4m_142a32f70

// @f4 0x142a32fe0
namespace f4m_142a32fe0 {
// src: PC_PDB_2019 0x142a32fe0: fRemoveExcessDeadComplexTime. One definition, two functions: its dynamic initializer 0x142a32fe0 and its atexit
// destructor 0x142ba3870.
SettingT<GameSettingCollection> fRemoveExcessDeadComplexTime("fRemoveExcessComplexDeadTime", 2.5f);
}   // namespace f4m_142a32fe0
