// src/f4staging/f4blk_142a10000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a16030
namespace f4m_142a16030 {
// src: PC_PDB_2019 0x142a16030: fActionPointsBlockDmgMult. One definition, two functions: its dynamic initializer 0x142a16030 and its atexit
// destructor 0x142b92db0.
SettingT<GameSettingCollection> fActionPointsBlockDmgMult("fActionPointsBlockDmgMult", 0.25f);
}   // namespace f4m_142a16030

// @f4 0x142a160a0
namespace f4m_142a160a0 {
// src: PC_PDB_2019 0x142a160a0: fActionPointsBlockStaggerMult. One definition, two functions: its dynamic initializer 0x142a160a0 and its atexit
// destructor 0x142b92df0.
SettingT<GameSettingCollection> fActionPointsBlockStaggerMult("fActionPointsBlockStaggerMult", 5.0f);
}   // namespace f4m_142a160a0

// @f4 0x142a16110
namespace f4m_142a16110 {
// src: PC_PDB_2019 0x142a16110: fActionPointsPowerBashBase. One definition, two functions: its dynamic initializer 0x142a16110 and its atexit
// destructor 0x142b92e30.
SettingT<GameSettingCollection> fActionPointsPowerBashBase("fActionPointsPowerBashBase", 10.0f);
}   // namespace f4m_142a16110

// @f4 0x142a16180
namespace f4m_142a16180 {
// src: PC_PDB_2019 0x142a16180: fAimCrippleWobbleHipMult. One definition, two functions: its dynamic initializer 0x142a16180 and its atexit
// destructor 0x142b92e70.
SettingT<GameSettingCollection> fAimCrippleWobbleHipMult("fAimCrippleWobbleHipMult", 1.0f);
}   // namespace f4m_142a16180

// @f4 0x142a162d0
namespace f4m_142a162d0 {
// src: PC_PDB_2019 0x142a162d0: fAimCrippleWobbleScopeMult. One definition, two functions: its dynamic initializer 0x142a162d0 and its atexit
// destructor 0x142b92f30.
SettingT<GameSettingCollection> fAimCrippleWobbleScopeMult("fAimCrippleWobbleScopeMult", 1.0f);
}   // namespace f4m_142a162d0

// @f4 0x142a163b0
namespace f4m_142a163b0 {
// src: PC_PDB_2019 0x142a163b0: fAimModelConeIronSightsSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a163b0 and its atexit
// destructor 0x142b92fb0.
SettingT<GameSettingCollection> fAimModelConeIronSightsSingleCrippledLimbMult("fAimModelConeIronSightsSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a163b0

// @f4 0x142a16420
namespace f4m_142a16420 {
// src: PC_PDB_2019 0x142a16420: fAimModelConeIronsightsMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16420 and its atexit
// destructor 0x142b92ff0.
SettingT<GameSettingCollection> fAimModelConeIronsightsMultipleCrippledLimbMult("fAimModelConeIronsightsMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16420

// @f4 0x142a16490
namespace f4m_142a16490 {
// src: PC_PDB_2019 0x142a16490: fAimModelConePerceptionCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16490 and its atexit
// destructor 0x142b93030.
SettingT<GameSettingCollection> fAimModelConePerceptionCrippledLimbMult("fAimModelConePerceptionCrippledLimbMult", 1.5f);
}   // namespace f4m_142a16490

// @f4 0x142a16570
namespace f4m_142a16570 {
// src: PC_PDB_2019 0x142a16570: fAimModelMaxConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16570 and its atexit
// destructor 0x142b930b0.
SettingT<GameSettingCollection> fAimModelMaxConeSingleCrippledLimbMult("fAimModelMaxConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16570

// @f4 0x142a16b20
namespace f4m_142a16b20 {
// src: PC_PDB_2019 0x142a16b20: fArmorBaseFactor. One definition, two functions: its dynamic initializer 0x142a16b20 and its atexit
// destructor 0x142b933f0.
SettingT<GameSettingCollection> fArmorBaseFactor("fArmorBaseFactor", 0.02f);
}   // namespace f4m_142a16b20

// @f4 0x142a16b90
namespace f4m_142a16b90 {
// src: PC_PDB_2019 0x142a16b90: fArmorRatingBase. One definition, two functions: its dynamic initializer 0x142a16b90 and its atexit
// destructor 0x142b93430.
SettingT<GameSettingCollection> fArmorRatingBase("fArmorRatingBase", 1.0f);
}   // namespace f4m_142a16b90

// @f4 0x142a16c00
namespace f4m_142a16c00 {
// src: PC_PDB_2019 0x142a16c00: fArmorRatingMax. One definition, two functions: its dynamic initializer 0x142a16c00 and its atexit
// destructor 0x142b93470.
SettingT<GameSettingCollection> fArmorRatingMax("fArmorRatingMax", 2.5f);
}   // namespace f4m_142a16c00

// @f4 0x142a16c70
namespace f4m_142a16c70 {
// src: PC_PDB_2019 0x142a16c70: fArmorRatingPCBase. One definition, two functions: its dynamic initializer 0x142a16c70 and its atexit
// destructor 0x142b934b0.
SettingT<GameSettingCollection> fArmorRatingPCBase("fArmorRatingPCBase", 1.0f);
}   // namespace f4m_142a16c70

// @f4 0x142a16ce0
namespace f4m_142a16ce0 {
// src: PC_PDB_2019 0x142a16ce0: fArmorRatingPCMax. One definition, two functions: its dynamic initializer 0x142a16ce0 and its atexit
// destructor 0x142b934f0.
SettingT<GameSettingCollection> fArmorRatingPCMax("fArmorRatingPCMax", 2.5f);
}   // namespace f4m_142a16ce0

// @f4 0x142a16d50
namespace f4m_142a16d50 {
// src: PC_PDB_2019 0x142a16d50: fArrowBounceBlockPercentage. One definition, two functions: its dynamic initializer 0x142a16d50 and its atexit
// destructor 0x142b93530.
SettingT<GameSettingCollection> fArrowBounceBlockPercentage("fArrowBounceBlockPercentage", 0.95f);
}   // namespace f4m_142a16d50

// @f4 0x142a16dc0
namespace f4m_142a16dc0 {
// src: PC_PDB_2019 0x142a16dc0: fArrowBounceLinearSpeed. One definition, two functions: its dynamic initializer 0x142a16dc0 and its atexit
// destructor 0x142b93570.
SettingT<GameSettingCollection> fArrowBounceLinearSpeed("fArrowBounceLinearSpeed", 0.1f);
}   // namespace f4m_142a16dc0

// @f4 0x142a16e30
namespace f4m_142a16e30 {
// src: PC_PDB_2019 0x142a16e30: fArrowBounceRotateSpeed. One definition, two functions: its dynamic initializer 0x142a16e30 and its atexit
// destructor 0x142b935b0.
SettingT<GameSettingCollection> fArrowBounceRotateSpeed("fArrowBounceRotateSpeed", 7.5f);
}   // namespace f4m_142a16e30

// @f4 0x142a16ea0
namespace f4m_142a16ea0 {
// src: PC_PDB_2019 0x142a16ea0: fArrowBowFastMult. One definition, two functions: its dynamic initializer 0x142a16ea0 and its atexit
// destructor 0x142b935f0.
SettingT<GameSettingCollection> fArrowBowFastMult("fArrowBowFastMult", 1.0f);
}   // namespace f4m_142a16ea0

// @f4 0x142a16f10
namespace f4m_142a16f10 {
// src: PC_PDB_2019 0x142a16f10: fArrowBowMinTime. One definition, two functions: its dynamic initializer 0x142a16f10 and its atexit
// destructor 0x142b93630.
SettingT<GameSettingCollection> fArrowBowMinTime("fArrowBowMinTime", 0.8f);
}   // namespace f4m_142a16f10

// @f4 0x142a16f80
namespace f4m_142a16f80 {
// src: PC_PDB_2019 0x142a16f80: fArrowBowSlowMult. One definition, two functions: its dynamic initializer 0x142a16f80 and its atexit
// destructor 0x142b93670.
SettingT<GameSettingCollection> fArrowBowSlowMult("fArrowBowSlowMult", 0.5f);
}   // namespace f4m_142a16f80

// @f4 0x142a16ff0
namespace f4m_142a16ff0 {
// src: PC_PDB_2019 0x142a16ff0: fArrowFakeMass. One definition, two functions: its dynamic initializer 0x142a16ff0 and its atexit
// destructor 0x142b936b0.
SettingT<GameSettingCollection> fArrowFakeMass("fArrowFakeMass", 0.25f);
}   // namespace f4m_142a16ff0
