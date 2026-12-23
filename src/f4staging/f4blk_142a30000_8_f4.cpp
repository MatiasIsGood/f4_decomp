// src/f4staging/f4blk_142a30000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a38bc0
namespace f4m_142a38bc0 {
// src: PC_PDB_2019 0x142a38bc0: fMagicCloudSpeedScale. One definition, two functions: its dynamic initializer 0x142a38bc0 and its atexit
// destructor 0x142ba6fe0.
SettingT<GameSettingCollection> fMagicCloudSpeedScale("fMagicCloudSpeedScale", 0.75f);
}   // namespace f4m_142a38bc0

// @f4 0x142a38c30
namespace f4m_142a38c30 {
// src: PC_PDB_2019 0x142a38c30: fMagicConcentrationNotCasterMaintainedTimer. One definition, two functions: its dynamic initializer 0x142a38c30 and its atexit
// destructor 0x142ba7020.
SettingT<GameSettingCollection> fMagicConcentrationNotCasterMaintainedTimer("fMagicConcentrationNotCasterMaintainedTimer", 1.0f);
}   // namespace f4m_142a38c30

// @f4 0x142a38d10
namespace f4m_142a38d10 {
// src: PC_PDB_2019 0x142a38d10: fMagicDefaultAccumulatingModifierEffectRate. One definition, two functions: its dynamic initializer 0x142a38d10 and its atexit
// destructor 0x142ba70a0.
SettingT<GameSettingCollection> fMagicDefaultAccumulatingModifierEffectRate("fMagicDefaultAccumulatingModifierEffectRate", 1.0f);
}   // namespace f4m_142a38d10

// @f4 0x142a38df0
namespace f4m_142a38df0 {
// src: PC_PDB_2019 0x142a38df0: fMagicDiseaseTransferBase. One definition, two functions: its dynamic initializer 0x142a38df0 and its atexit
// destructor 0x142ba7120.
SettingT<GameSettingCollection> fMagicDiseaseTransferBase("fMagicDiseaseTransferBase", 0.0f);
}   // namespace f4m_142a38df0

// @f4 0x142a38e60
namespace f4m_142a38e60 {
// src: PC_PDB_2019 0x142a38e60: fMagicDiseaseTransferMult. One definition, two functions: its dynamic initializer 0x142a38e60 and its atexit
// destructor 0x142ba7160.
SettingT<GameSettingCollection> fMagicDiseaseTransferMult("fMagicDiseaseTransferMult", 1.0f);
}   // namespace f4m_142a38e60

// @f4 0x142a38f40
namespace f4m_142a38f40 {
// src: PC_PDB_2019 0x142a38f40: fMagicDualCastingCostBase. One definition, two functions: its dynamic initializer 0x142a38f40 and its atexit
// destructor 0x142ba71e0.
SettingT<GameSettingCollection> fMagicDualCastingCostBase("fMagicDualCastingCostBase", 0.0f);
}   // namespace f4m_142a38f40
