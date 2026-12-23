// src/f4staging/f4blk_1429e0000_7_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e7050
namespace f4m_1429e7050 {
// src: PC_PDB_2019 0x1429e7050: fRadsRegenDelayMax. One definition, two functions: its dynamic initializer 0x1429e7050 and its atexit
// destructor 0x142b77ed0.
SettingT<GameSettingCollection> fRadsRegenDelayMax("fRadsRegenDelayMax", 5.0f);
}   // namespace f4m_1429e7050

// @f4 0x1429e70c0
namespace f4m_1429e70c0 {
// src: PC_PDB_2019 0x1429e70c0: fRandomSceneAgainMaxTime. One definition, two functions: its dynamic initializer 0x1429e70c0 and its atexit
// destructor 0x142b77f10.
SettingT<GameSettingCollection> fRandomSceneAgainMaxTime("fRandomSceneAgainMaxTime", 10.0f);
}   // namespace f4m_1429e70c0

// @f4 0x1429e7130
namespace f4m_1429e7130 {
// src: PC_PDB_2019 0x1429e7130: fRandomSceneAgainMinTime. One definition, two functions: its dynamic initializer 0x1429e7130 and its atexit
// destructor 0x142b77f50.
SettingT<GameSettingCollection> fRandomSceneAgainMinTime("fRandomSceneAgainMinTime", 5.0f);
}   // namespace f4m_1429e7130

// @f4 0x1429e71a0
namespace f4m_1429e71a0 {
// src: PC_PDB_2019 0x1429e71a0: fReEquipArmorTime. One definition, two functions: its dynamic initializer 0x1429e71a0 and its atexit
// destructor 0x142b77f90.
SettingT<GameSettingCollection> fReEquipArmorTime("fReEquipArmorTime", 1.0f);
}   // namespace f4m_1429e71a0

// @f4 0x1429e7210
namespace f4m_1429e7210 {
// src: PC_PDB_2019 0x1429e7210: fRelationshipBase. One definition, two functions: its dynamic initializer 0x1429e7210 and its atexit
// destructor 0x142b77fd0.
SettingT<GameSettingCollection> fRelationshipBase("fRelationshipBase", 15.0f);
}   // namespace f4m_1429e7210

// @f4 0x1429e7280
namespace f4m_1429e7280 {
// src: PC_PDB_2019 0x1429e7280: fRelationshipMult. One definition, two functions: its dynamic initializer 0x1429e7280 and its atexit
// destructor 0x142b78010.
SettingT<GameSettingCollection> fRelationshipMult("fRelationshipMult", 0.05f);
}   // namespace f4m_1429e7280

// @f4 0x1429e72f0
namespace f4m_1429e72f0 {
// src: PC_PDB_2019 0x1429e72f0: fRemoteCombatMissedAttack. One definition, two functions: its dynamic initializer 0x1429e72f0 and its atexit
// destructor 0x142b78050.
SettingT<GameSettingCollection> fRemoteCombatMissedAttack("fRemoteCombatMissedAttack", 4.0f);
}   // namespace f4m_1429e72f0

// @f4 0x1429e7360
namespace f4m_1429e7360 {
// src: PC_PDB_2019 0x1429e7360: fReservationExpirationSeconds. One definition, two functions: its dynamic initializer 0x1429e7360 and its atexit
// destructor 0x142b78090.
SettingT<GameSettingCollection> fReservationExpirationSeconds("fReservationExpirationSeconds", 5.0f);
}   // namespace f4m_1429e7360

// @f4 0x1429e73d0
namespace f4m_1429e73d0 {
// src: PC_PDB_2019 0x1429e73d0: fResistArrestTimer. One definition, two functions: its dynamic initializer 0x1429e73d0 and its atexit
// destructor 0x142b780d0.
SettingT<GameSettingCollection> fResistArrestTimer("fResistArrestTimer", 300.0f);
}   // namespace f4m_1429e73d0

// @f4 0x1429e7440
namespace f4m_1429e7440 {
// src: PC_PDB_2019 0x1429e7440: fSandBoxDelayEvalSeconds. One definition, two functions: its dynamic initializer 0x1429e7440 and its atexit
// destructor 0x142b78110.
SettingT<GameSettingCollection> fSandBoxDelayEvalSeconds("fSandBoxDelayEvalSeconds", 5.0f);
}   // namespace f4m_1429e7440

// @f4 0x1429e74b0
namespace f4m_1429e74b0 {
// src: PC_PDB_2019 0x1429e74b0: fSandBoxExtraDialogueRange. One definition, two functions: its dynamic initializer 0x1429e74b0 and its atexit
// destructor 0x142b78150.
SettingT<GameSettingCollection> fSandBoxExtraDialogueRange("fSandBoxExtraDialogueRange", 384.0f);
}   // namespace f4m_1429e74b0

// @f4 0x1429e7520
namespace f4m_1429e7520 {
// src: PC_PDB_2019 0x1429e7520: fSandBoxInterMarkerMinDist. One definition, two functions: its dynamic initializer 0x1429e7520 and its atexit
// destructor 0x142b78190.
SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist("fSandBoxInterMarkerMinDist", 100.0f);
}   // namespace f4m_1429e7520

// @f4 0x1429e7590
namespace f4m_1429e7590 {
// src: PC_PDB_2019 0x1429e7590: fSandBoxRadiusHysteresis. One definition, two functions: its dynamic initializer 0x1429e7590 and its atexit
// destructor 0x142b781d0.
SettingT<GameSettingCollection> fSandBoxRadiusHysteresis("fSandBoxRadiusHysteresis", 250.0f);
}   // namespace f4m_1429e7590

// @f4 0x1429e7600
namespace f4m_1429e7600 {
// src: PC_PDB_2019 0x1429e7600: fSandBoxSearchRadius. One definition, two functions: its dynamic initializer 0x1429e7600 and its atexit
// destructor 0x142b78210.
SettingT<GameSettingCollection> fSandBoxSearchRadius("fSandBoxSearchRadius", 6000.0f);
}   // namespace f4m_1429e7600

// @f4 0x1429e7670
namespace f4m_1429e7670 {
// src: PC_PDB_2019 0x1429e7670: fSandboxBreakfastMax. One definition, two functions: its dynamic initializer 0x1429e7670 and its atexit
// destructor 0x142b78250.
SettingT<GameSettingCollection> fSandboxBreakfastMax("fSandboxBreakfastMax", 9.0f);
}   // namespace f4m_1429e7670

// @f4 0x1429e76e0
namespace f4m_1429e76e0 {
// src: PC_PDB_2019 0x1429e76e0: fSandboxBreakfastMin. One definition, two functions: its dynamic initializer 0x1429e76e0 and its atexit
// destructor 0x142b78290.
SettingT<GameSettingCollection> fSandboxBreakfastMin("fSandboxBreakfastMin", 6.0f);
}   // namespace f4m_1429e76e0

// @f4 0x1429e7750
namespace f4m_1429e7750 {
// src: PC_PDB_2019 0x1429e7750: fSandboxCylinderBottom. One definition, two functions: its dynamic initializer 0x1429e7750 and its atexit
// destructor 0x142b782d0.
SettingT<GameSettingCollection> fSandboxCylinderBottom("fSandboxCylinderBottom", -50.0f);
}   // namespace f4m_1429e7750

// @f4 0x1429e77c0
namespace f4m_1429e77c0 {
// src: PC_PDB_2019 0x1429e77c0: fSandboxCylinderTop. One definition, two functions: its dynamic initializer 0x1429e77c0 and its atexit
// destructor 0x142b78310.
SettingT<GameSettingCollection> fSandboxCylinderTop("fSandboxCylinderTop", 150.0f);
}   // namespace f4m_1429e77c0

// @f4 0x1429e7830
namespace f4m_1429e7830 {
// src: PC_PDB_2019 0x1429e7830: fSandboxDinnerMax. One definition, two functions: its dynamic initializer 0x1429e7830 and its atexit
// destructor 0x142b78350.
SettingT<GameSettingCollection> fSandboxDinnerMax("fSandboxDinnerMax", 19.0f);
}   // namespace f4m_1429e7830

// @f4 0x1429e78a0
namespace f4m_1429e78a0 {
// src: PC_PDB_2019 0x1429e78a0: fSandboxDinnerMin. One definition, two functions: its dynamic initializer 0x1429e78a0 and its atexit
// destructor 0x142b78390.
SettingT<GameSettingCollection> fSandboxDinnerMin("fSandboxDinnerMin", 18.0f);
}   // namespace f4m_1429e78a0

// @f4 0x1429e7910
namespace f4m_1429e7910 {
// src: PC_PDB_2019 0x1429e7910: fSandboxDurationBase. One definition, two functions: its dynamic initializer 0x1429e7910 and its atexit
// destructor 0x142b783d0.
SettingT<GameSettingCollection> fSandboxDurationBase("fSandboxDurationBase", 0.02f);
}   // namespace f4m_1429e7910

// @f4 0x1429e7980
namespace f4m_1429e7980 {
// src: PC_PDB_2019 0x1429e7980: fSandboxDurationMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7980 and its atexit
// destructor 0x142b78410.
SettingT<GameSettingCollection> fSandboxDurationMultEatSitting("fSandboxDurationMultEatSitting", 0.75f);
}   // namespace f4m_1429e7980

// @f4 0x1429e79f0
namespace f4m_1429e79f0 {
// src: PC_PDB_2019 0x1429e79f0: fSandboxDurationMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e79f0 and its atexit
// destructor 0x142b78450.
SettingT<GameSettingCollection> fSandboxDurationMultEatStanding("fSandboxDurationMultEatStanding", 0.75f);
}   // namespace f4m_1429e79f0

// @f4 0x1429e7a60
namespace f4m_1429e7a60 {
// src: PC_PDB_2019 0x1429e7a60: fSandboxDurationMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7a60 and its atexit
// destructor 0x142b78490.
SettingT<GameSettingCollection> fSandboxDurationMultFurniture("fSandboxDurationMultFurniture", 2.0f);
}   // namespace f4m_1429e7a60

// @f4 0x1429e7ad0
namespace f4m_1429e7ad0 {
// src: PC_PDB_2019 0x1429e7ad0: fSandboxDurationMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ad0 and its atexit
// destructor 0x142b784d0.
SettingT<GameSettingCollection> fSandboxDurationMultIdleMarker("fSandboxDurationMultIdleMarker", 1.0f);
}   // namespace f4m_1429e7ad0

// @f4 0x1429e7b40
namespace f4m_1429e7b40 {
// src: PC_PDB_2019 0x1429e7b40: fSandboxDurationMultSitting. One definition, two functions: its dynamic initializer 0x1429e7b40 and its atexit
// destructor 0x142b78510.
SettingT<GameSettingCollection> fSandboxDurationMultSitting("fSandboxDurationMultSitting", 2.0f);
}   // namespace f4m_1429e7b40

// @f4 0x1429e7bb0
namespace f4m_1429e7bb0 {
// src: PC_PDB_2019 0x1429e7bb0: fSandboxDurationMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7bb0 and its atexit
// destructor 0x142b78550.
SettingT<GameSettingCollection> fSandboxDurationMultSleeping("fSandboxDurationMultSleeping", 2.0f);
}   // namespace f4m_1429e7bb0

// @f4 0x1429e7c20
namespace f4m_1429e7c20 {
// src: PC_PDB_2019 0x1429e7c20: fSandboxDurationMultWandering. One definition, two functions: its dynamic initializer 0x1429e7c20 and its atexit
// destructor 0x142b78590.
SettingT<GameSettingCollection> fSandboxDurationMultWandering("fSandboxDurationMultWandering", 0.5f);
}   // namespace f4m_1429e7c20

// @f4 0x1429e7c90
namespace f4m_1429e7c90 {
// src: PC_PDB_2019 0x1429e7c90: fSandboxDurationRangeMult. One definition, two functions: its dynamic initializer 0x1429e7c90 and its atexit
// destructor 0x142b785d0.
SettingT<GameSettingCollection> fSandboxDurationRangeMult("fSandboxDurationRangeMult", 0.25f);
}   // namespace f4m_1429e7c90

// @f4 0x1429e7d00
namespace f4m_1429e7d00 {
// src: PC_PDB_2019 0x1429e7d00: fSandboxEnergyMult. One definition, two functions: its dynamic initializer 0x1429e7d00 and its atexit
// destructor 0x142b78610.
SettingT<GameSettingCollection> fSandboxEnergyMult("fSandboxEnergyMult", 0.05f);
}   // namespace f4m_1429e7d00

// @f4 0x1429e7d70
namespace f4m_1429e7d70 {
// src: PC_PDB_2019 0x1429e7d70: fSandboxEnergyMultEatSitting. One definition, two functions: its dynamic initializer 0x1429e7d70 and its atexit
// destructor 0x142b78650.
SettingT<GameSettingCollection> fSandboxEnergyMultEatSitting("fSandboxEnergyMultEatSitting", -0.05f);
}   // namespace f4m_1429e7d70

// @f4 0x1429e7de0
namespace f4m_1429e7de0 {
// src: PC_PDB_2019 0x1429e7de0: fSandboxEnergyMultEatStanding. One definition, two functions: its dynamic initializer 0x1429e7de0 and its atexit
// destructor 0x142b78690.
SettingT<GameSettingCollection> fSandboxEnergyMultEatStanding("fSandboxEnergyMultEatStanding", -0.05f);
}   // namespace f4m_1429e7de0

// @f4 0x1429e7e50
namespace f4m_1429e7e50 {
// src: PC_PDB_2019 0x1429e7e50: fSandboxEnergyMultFurniture. One definition, two functions: its dynamic initializer 0x1429e7e50 and its atexit
// destructor 0x142b786d0.
SettingT<GameSettingCollection> fSandboxEnergyMultFurniture("fSandboxEnergyMultFurniture", -0.1f);
}   // namespace f4m_1429e7e50

// @f4 0x1429e7ec0
namespace f4m_1429e7ec0 {
// src: PC_PDB_2019 0x1429e7ec0: fSandboxEnergyMultIdleMarker. One definition, two functions: its dynamic initializer 0x1429e7ec0 and its atexit
// destructor 0x142b78710.
SettingT<GameSettingCollection> fSandboxEnergyMultIdleMarker("fSandboxEnergyMultIdleMarker", 0.05f);
}   // namespace f4m_1429e7ec0

// @f4 0x1429e7f30
namespace f4m_1429e7f30 {
// src: PC_PDB_2019 0x1429e7f30: fSandboxEnergyMultSitting. One definition, two functions: its dynamic initializer 0x1429e7f30 and its atexit
// destructor 0x142b78750.
SettingT<GameSettingCollection> fSandboxEnergyMultSitting("fSandboxEnergyMultSitting", -0.1f);
}   // namespace f4m_1429e7f30

// @f4 0x1429e7fa0
namespace f4m_1429e7fa0 {
// src: PC_PDB_2019 0x1429e7fa0: fSandboxEnergyMultSleeping. One definition, two functions: its dynamic initializer 0x1429e7fa0 and its atexit
// destructor 0x142b78790.
SettingT<GameSettingCollection> fSandboxEnergyMultSleeping("fSandboxEnergyMultSleeping", -0.1f);
}   // namespace f4m_1429e7fa0
