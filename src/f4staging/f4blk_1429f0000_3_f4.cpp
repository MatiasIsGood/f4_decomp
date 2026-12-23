// src/f4staging/f4blk_1429f0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429f3380
namespace f4m_1429f3380 {
// src: PC_PDB_2019 0x1429f3380: fCombatChargingFlipThrowPopUpSpeed. One definition, two functions: its dynamic initializer 0x1429f3380 and its atexit
// destructor 0x142b7f0d0.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpSpeed("fCombatChargingfFlipThrowPopUpSpeed", 400.0f);
}   // namespace f4m_1429f3380

// @f4 0x1429f33f0
namespace f4m_1429f33f0 {
// src: PC_PDB_2019 0x1429f33f0: fCombatChargingFlipThrowPopUpTime. One definition, two functions: its dynamic initializer 0x1429f33f0 and its atexit
// destructor 0x142b7f110.
SettingT<GameSettingCollection> fCombatChargingFlipThrowPopUpTime("fCombatChargingfFlipThrowPopUpTime", 0.1f);
}   // namespace f4m_1429f33f0

// @f4 0x1429f3620
namespace f4m_1429f3620 {
// src: PC_PDB_2019 0x1429f3620: fCombatChargingFlipThrowRecheckPathTime. One definition, two functions: its dynamic initializer 0x1429f3620 and its atexit
// destructor 0x142b7f250.
SettingT<GameSettingCollection> fCombatChargingFlipThrowRecheckPathTime("fCombatChargingFlipThrowRecheckPathTime", 1.0f);
}   // namespace f4m_1429f3620

// @f4 0x1429f3770
namespace f4m_1429f3770 {
// src: PC_PDB_2019 0x1429f3770: fCombatChargingGoCloseIfNotHittingTime. One definition, two functions: its dynamic initializer 0x1429f3770 and its atexit
// destructor 0x142b7f310.
SettingT<GameSettingCollection> fCombatChargingGoCloseIfNotHittingTime("fCombatChargingGoCloseIfNotHittingTime", 6.0f);
}   // namespace f4m_1429f3770

// @f4 0x1429f37e0
namespace f4m_1429f37e0 {
// src: PC_PDB_2019 0x1429f37e0: fCombatChargingGoalAngleFarMax. One definition, two functions: its dynamic initializer 0x1429f37e0 and its atexit
// destructor 0x142b7f350.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMax("fCombatChargingGoalAngleFarMax", 30.0f);
}   // namespace f4m_1429f37e0

// @f4 0x1429f3850
namespace f4m_1429f3850 {
// src: PC_PDB_2019 0x1429f3850: fCombatChargingGoalAngleFarMaxDistance. One definition, two functions: its dynamic initializer 0x1429f3850 and its atexit
// destructor 0x142b7f390.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMaxDistance("fCombatChargingGoalAngleFarMaxDistance", 1024.0f);
}   // namespace f4m_1429f3850

// @f4 0x1429f38c0
namespace f4m_1429f38c0 {
// src: PC_PDB_2019 0x1429f38c0: fCombatChargingGoalAngleFarMin. One definition, two functions: its dynamic initializer 0x1429f38c0 and its atexit
// destructor 0x142b7f3d0.
SettingT<GameSettingCollection> fCombatChargingGoalAngleFarMin("fCombatChargingGoalAngleFarMin", 10.0f);
}   // namespace f4m_1429f38c0

// @f4 0x1429f3af0
namespace f4m_1429f3af0 {
// src: PC_PDB_2019 0x1429f3af0: fCombatChargingGoalCheckDistanceMult. One definition, two functions: its dynamic initializer 0x1429f3af0 and its atexit
// destructor 0x142b7f510.
SettingT<GameSettingCollection> fCombatChargingGoalCheckDistanceMult("fCombatChargingGoalCheckDistanceMult", 0.75f);
}   // namespace f4m_1429f3af0

// @f4 0x1429f3bd0
namespace f4m_1429f3bd0 {
// src: PC_PDB_2019 0x1429f3bd0: fCombatChargingLocationGridSize. One definition, two functions: its dynamic initializer 0x1429f3bd0 and its atexit
// destructor 0x142b7f590.
SettingT<GameSettingCollection> fCombatChargingLocationGridSize("fCombatChargingLocationGridSize", 32.0f);
}   // namespace f4m_1429f3bd0

// @f4 0x1429f3d90
namespace f4m_1429f3d90 {
// src: PC_PDB_2019 0x1429f3d90: fCombatChargingProblematicTargetIgnoreSeconds. One definition, two functions: its dynamic initializer 0x1429f3d90 and its atexit
// destructor 0x142b7f690.
SettingT<GameSettingCollection> fCombatChargingProblematicTargetIgnoreSeconds("fCombatChargingProblematicTargetIgnoreSeconds", 5.0f);
}   // namespace f4m_1429f3d90
