// src/f4staging/f4blk_1429d0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d6400
namespace f4m_1429d6400 {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace f4m_1429d6400

// @f4 0x1429d6460
namespace f4m_1429d6460 {
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
}   // namespace f4m_1429d6460

// @f4 0x1429d64f0
namespace f4m_1429d64f0 {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace f4m_1429d64f0

// @f4 0x1429d6560
namespace f4m_1429d6560 {
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
}   // namespace f4m_1429d6560

// @f4 0x1429d65f0
namespace f4m_1429d65f0 {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace f4m_1429d65f0

// @f4 0x1429d6660
namespace f4m_1429d6660 {
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
}   // namespace f4m_1429d6660

// @f4 0x1429d6750
namespace f4m_1429d6750 {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace f4m_1429d6750

// @f4 0x1429d67b0
namespace f4m_1429d67b0 {
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);
}   // namespace f4m_1429d67b0

// @f4 0x1429d6810
namespace f4m_1429d6810 {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace f4m_1429d6810

// @f4 0x1429d6870
namespace f4m_1429d6870 {
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
}   // namespace f4m_1429d6870

// @f4 0x1429d68d0
namespace f4m_1429d68d0 {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace f4m_1429d68d0

// @f4 0x1429d6930
namespace f4m_1429d6930 {
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
}   // namespace f4m_1429d6930

// @f4 0x1429d6990
namespace f4m_1429d6990 {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace f4m_1429d6990

// @f4 0x1429d69f0
namespace f4m_1429d69f0 {
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
}   // namespace f4m_1429d69f0
