// src/f4staging/f4blk_142a10000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a161f0
namespace f4m_142a161f0 {
// src: PC_PDB_2019 0x142a161f0: fAimCrippleWobbleIronSightMult. One definition, two functions: its dynamic initializer 0x142a161f0 and its atexit
// destructor 0x142b92eb0.
SettingT<GameSettingCollection> fAimCrippleWobbleIronSightMult("fAimCrippleWobbleIronSightMult", 1.0f);
}   // namespace f4m_142a161f0

// @f4 0x142a16260
namespace f4m_142a16260 {
// src: PC_PDB_2019 0x142a16260: fAimCrippleWobbleMultipleLimbs. One definition, two functions: its dynamic initializer 0x142a16260 and its atexit
// destructor 0x142b92ef0.
SettingT<GameSettingCollection> fAimCrippleWobbleMultipleLimbs("fAimCrippleWobbleMultipleLimbs", 1.0f);
}   // namespace f4m_142a16260

// @f4 0x142a16340
namespace f4m_142a16340 {
// src: PC_PDB_2019 0x142a16340: fAimCrippleWobbleSingleLimb. One definition, two functions: its dynamic initializer 0x142a16340 and its atexit
// destructor 0x142b92f70.
SettingT<GameSettingCollection> fAimCrippleWobbleSingleLimb("fAimCrippleWobbleSingleLimb", 0.5f);
}   // namespace f4m_142a16340

// @f4 0x142a16500
namespace f4m_142a16500 {
// src: PC_PDB_2019 0x142a16500: fAimModelMaxConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16500 and its atexit
// destructor 0x142b93070.
SettingT<GameSettingCollection> fAimModelMaxConeMultipleCrippledLimbMult("fAimModelMaxConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16500

// @f4 0x142a165e0
namespace f4m_142a165e0 {
// src: PC_PDB_2019 0x142a165e0: fAimModelMinConeMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a165e0 and its atexit
// destructor 0x142b930f0.
SettingT<GameSettingCollection> fAimModelMinConeMultipleCrippledLimbMult("fAimModelMinConeMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a165e0

// @f4 0x142a16650
namespace f4m_142a16650 {
// src: PC_PDB_2019 0x142a16650: fAimModelMinConeSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16650 and its atexit
// destructor 0x142b93130.
SettingT<GameSettingCollection> fAimModelMinConeSingleCrippledLimbMult("fAimModelMinConeSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16650

// @f4 0x142a166c0
namespace f4m_142a166c0 {
// src: PC_PDB_2019 0x142a166c0: fAimModelPlayerMovementIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a166c0 and its atexit
// destructor 0x142b93170.
SettingT<GameSettingCollection> fAimModelPlayerMovementIronSightsConeMult("fAimModelPlayerMovementIronSightsConeMult", 0.0f);
}   // namespace f4m_142a166c0

// @f4 0x142a16730
namespace f4m_142a16730 {
// src: PC_PDB_2019 0x142a16730: fAimModelRecoilArcDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16730 and its atexit
// destructor 0x142b931b0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegMultipleCrippledLimbMult("fAimModelRecoilArcDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16730

// @f4 0x142a167a0
namespace f4m_142a167a0 {
// src: PC_PDB_2019 0x142a167a0: fAimModelRecoilArcDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a167a0 and its atexit
// destructor 0x142b931f0.
SettingT<GameSettingCollection> fAimModelRecoilArcDegSingleCrippledLimbMult("fAimModelRecoilArcDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a167a0

// @f4 0x142a16810
namespace f4m_142a16810 {
// src: PC_PDB_2019 0x142a16810: fAimModelRecoilMaxDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16810 and its atexit
// destructor 0x142b93230.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult("fAimModelRecoilMaxDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a16810

// @f4 0x142a16880
namespace f4m_142a16880 {
// src: PC_PDB_2019 0x142a16880: fAimModelRecoilMaxDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16880 and its atexit
// destructor 0x142b93270.
SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult("fAimModelRecoilMaxDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16880

// @f4 0x142a168f0
namespace f4m_142a168f0 {
// src: PC_PDB_2019 0x142a168f0: fAimModelRecoilMinDegMultipleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a168f0 and its atexit
// destructor 0x142b932b0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegMultipleCrippledLimbMult("fAimModelRecoilMinDegMultipleCrippledLimbMult", 3.0f);
}   // namespace f4m_142a168f0

// @f4 0x142a16960
namespace f4m_142a16960 {
// src: PC_PDB_2019 0x142a16960: fAimModelRecoilMinDegSingleCrippledLimbMult. One definition, two functions: its dynamic initializer 0x142a16960 and its atexit
// destructor 0x142b932f0.
SettingT<GameSettingCollection> fAimModelRecoilMinDegSingleCrippledLimbMult("fAimModelRecoilMinDegSingleCrippledLimbMult", 2.0f);
}   // namespace f4m_142a16960

// @f4 0x142a169d0
namespace f4m_142a169d0 {
// src: PC_PDB_2019 0x142a169d0: fAimStabilityCrippledArmPenalty. One definition, two functions: its dynamic initializer 0x142a169d0 and its atexit
// destructor 0x142b93330.
SettingT<GameSettingCollection> fAimStabilityCrippledArmPenalty("fAimStabilityCrippledArmPenalty", -0.2f);
}   // namespace f4m_142a169d0

// @f4 0x142a16a40
namespace f4m_142a16a40 {
// src: PC_PDB_2019 0x142a16a40: fAimStabilityCrouchedScopeMult. One definition, two functions: its dynamic initializer 0x142a16a40 and its atexit
// destructor 0x142b93370.
SettingT<GameSettingCollection> fAimStabilityCrouchedScopeMult("fAimStabilityCrouchedScopeMult", 1.0f);
}   // namespace f4m_142a16a40

// @f4 0x142a16ab0
namespace f4m_142a16ab0 {
// src: PC_PDB_2019 0x142a16ab0: fAimStabilityHoldBreathSpeed. One definition, two functions: its dynamic initializer 0x142a16ab0 and its atexit
// destructor 0x142b933b0.
SettingT<GameSettingCollection> fAimStabilityHoldBreathSpeed("fAimStabilityHoldBreathSpeed", 1.33f);
}   // namespace f4m_142a16ab0
