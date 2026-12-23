// src/f4staging/f4blk_142a10000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a14050
namespace f4m_142a14050 {
// src: PC_PDB_2019 0x142a14050: iCombatFlankingDirectionOffsetCount. One definition, two functions: its dynamic initializer 0x142a14050 and its atexit
// destructor 0x142b91d10.
SettingT<GameSettingCollection> iCombatFlankingDirectionOffsetCount("iCombatFlankingDirectionOffsetCount", 2);
}   // namespace f4m_142a14050

// @f4 0x142a140b0
namespace f4m_142a140b0 {
// src: PC_PDB_2019 0x142a140b0: iCombatFollowTargetGoalLocationCount. One definition, two functions: its dynamic initializer 0x142a140b0 and its atexit
// destructor 0x142b91d50.
SettingT<GameSettingCollection> iCombatFollowTargetGoalLocationCount("iCombatFollowTargetGoalLocationCount", 24);
}   // namespace f4m_142a140b0

// @f4 0x142a14110
namespace f4m_142a14110 {
// src: PC_PDB_2019 0x142a14110: iCombatGroupMemberKilledGlanceCount. One definition, two functions: its dynamic initializer 0x142a14110 and its atexit
// destructor 0x142b91d90.
SettingT<GameSettingCollection> iCombatGroupMemberKilledGlanceCount("iCombatGroupMemberKilledGlanceCount", 2);
}   // namespace f4m_142a14110

// @f4 0x142a14170
namespace f4m_142a14170 {
// src: PC_PDB_2019 0x142a14170: iCombatHoverLocationCheckCount. One definition, two functions: its dynamic initializer 0x142a14170 and its atexit
// destructor 0x142b91dd0.
SettingT<GameSettingCollection> iCombatHoverLocationCheckCount("iCombatHoverLocationCheckCount", 8);
}   // namespace f4m_142a14170

// @f4 0x142a141d0
namespace f4m_142a141d0 {
// src: PC_PDB_2019 0x142a141d0: iCombatMaintainOptimalRangeLocationCount. One definition, two functions: its dynamic initializer 0x142a141d0 and its atexit
// destructor 0x142b91e10.
SettingT<GameSettingCollection> iCombatMaintainOptimalRangeLocationCount("iCombatMaintainOptimalRangeLocationCount", 5);
}   // namespace f4m_142a141d0

// @f4 0x142a14230
namespace f4m_142a14230 {
// src: PC_PDB_2019 0x142a14230: iCombatOptimalRangeTargetVisibilityGroupCount. One definition, two functions: its dynamic initializer 0x142a14230 and its atexit
// destructor 0x142b91e50.
SettingT<GameSettingCollection> iCombatOptimalRangeTargetVisibilityGroupCount("iCombatOptimalRangeTargetVisibilityGroupCount", 2);
}   // namespace f4m_142a14230

// @f4 0x142a14290
namespace f4m_142a14290 {
// src: PC_PDB_2019 0x142a14290: iCombatPathingSplineSubSegmentCount. One definition, two functions: its dynamic initializer 0x142a14290 and its atexit
// destructor 0x142b91e90.
SettingT<GameSettingCollection> iCombatPathingSplineSubSegmentCount("iCombatPathingSplineSubSegmentCount", 10);
}   // namespace f4m_142a14290

// @f4 0x142a142f0
namespace f4m_142a142f0 {
// src: PC_PDB_2019 0x142a142f0: iCombatPathingStraightPathIntervalMaxCount. One definition, two functions: its dynamic initializer 0x142a142f0 and its atexit
// destructor 0x142b91ed0.
SettingT<GameSettingCollection> iCombatPathingStraightPathIntervalMaxCount("iCombatPathingStraightPathIntervalMaxCount", 4);
}   // namespace f4m_142a142f0

// @f4 0x142a14350
namespace f4m_142a14350 {
// src: PC_PDB_2019 0x142a14350: iCombatRangedGrenadeThrowAtGroupTargetCountMax. One definition, two functions: its dynamic initializer 0x142a14350 and its atexit
// destructor 0x142b91f10.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMax("iCombatRangedGrenadeThrowAtGroupTargetCountMax", 3);
}   // namespace f4m_142a14350

// @f4 0x142a143b0
namespace f4m_142a143b0 {
// src: PC_PDB_2019 0x142a143b0: iCombatRangedGrenadeThrowAtGroupTargetCountMin. One definition, two functions: its dynamic initializer 0x142a143b0 and its atexit
// destructor 0x142b91f50.
SettingT<GameSettingCollection> iCombatRangedGrenadeThrowAtGroupTargetCountMin("iCombatRangedGrenadeThrowAtGroupTargetCountMin", 2);
}   // namespace f4m_142a143b0

// @f4 0x142a14410
namespace f4m_142a14410 {
// src: PC_PDB_2019 0x142a14410: iCombatRetargetAttackMinimumTargetCount. One definition, two functions: its dynamic initializer 0x142a14410 and its atexit
// destructor 0x142b91f90.
SettingT<GameSettingCollection> iCombatRetargetAttackMinimumTargetCount("iCombatRetargetAttackMinimumTargetCount", 2);
}   // namespace f4m_142a14410

// @f4 0x142a14470
namespace f4m_142a14470 {
// src: PC_PDB_2019 0x142a14470: iCombatSearchDoorFailureMax. One definition, two functions: its dynamic initializer 0x142a14470 and its atexit
// destructor 0x142b91fd0.
SettingT<GameSettingCollection> iCombatSearchDoorFailureMax("iCombatSearchDoorFailureMax", 3);
}   // namespace f4m_142a14470

// @f4 0x142a144d0
namespace f4m_142a144d0 {
// src: PC_PDB_2019 0x142a144d0: iCombatStealthPointDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a144d0 and its atexit
// destructor 0x142b92010.
SettingT<GameSettingCollection> iCombatStealthPointDetectionSoundThreshold("iCombatStealthPointDetectionSoundThreshold", 30);
}   // namespace f4m_142a144d0

// @f4 0x142a14530
namespace f4m_142a14530 {
// src: PC_PDB_2019 0x142a14530: iCombatStealthPointDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a14530 and its atexit
// destructor 0x142b92050.
SettingT<GameSettingCollection> iCombatStealthPointDetectionVisualThreshold("iCombatStealthPointDetectionVisualThreshold", 25);
}   // namespace f4m_142a14530

// @f4 0x142a14590
namespace f4m_142a14590 {
// src: PC_PDB_2019 0x142a14590: iCombatStealthPointSneakDetectionSoundThreshold. One definition, two functions: its dynamic initializer 0x142a14590 and its atexit
// destructor 0x142b92090.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionSoundThreshold("iCombatStealthPointSneakDetectionSoundThreshold", 40);
}   // namespace f4m_142a14590

// @f4 0x142a145f0
namespace f4m_142a145f0 {
// src: PC_PDB_2019 0x142a145f0: iCombatStealthPointSneakDetectionVisualThreshold. One definition, two functions: its dynamic initializer 0x142a145f0 and its atexit
// destructor 0x142b920d0.
SettingT<GameSettingCollection> iCombatStealthPointSneakDetectionVisualThreshold("iCombatStealthPointSneakDetectionVisualThreshold", 70);
}   // namespace f4m_142a145f0

// @f4 0x142a14650
namespace f4m_142a14650 {
// src: PC_PDB_2019 0x142a14650: iCombatTargetLocationCount. One definition, two functions: its dynamic initializer 0x142a14650 and its atexit
// destructor 0x142b92110.
SettingT<GameSettingCollection> iCombatTargetLocationCount("iCombatTargetLocationCount", 24);
}   // namespace f4m_142a14650

// @f4 0x142a146b0
namespace f4m_142a146b0 {
// src: PC_PDB_2019 0x142a146b0: iCombatTargetSelectorFocusTargetMinLevel. One definition, two functions: its dynamic initializer 0x142a146b0 and its atexit
// destructor 0x142b92150.
SettingT<GameSettingCollection> iCombatTargetSelectorFocusTargetMinLevel("iCombatTargetSelectorFocusTargetMinLevel", 25);
}   // namespace f4m_142a146b0

// @f4 0x142a14710
namespace f4m_142a14710 {
// src: PC_PDB_2019 0x142a14710: iCombatTargetSelectorTargetSharedPenaltyThreshold. One definition, two functions: its dynamic initializer 0x142a14710 and its atexit
// destructor 0x142b92190.
SettingT<GameSettingCollection> iCombatTargetSelectorTargetSharedPenaltyThreshold("iCombatTargetSelectorTargetSharedPenaltyThreshold", 2);
}   // namespace f4m_142a14710

// @f4 0x142a14770
namespace f4m_142a14770 {
// src: PC_PDB_2019 0x142a14770: iCombatUnloadedActorLastSeenTimeLimit. One definition, two functions: its dynamic initializer 0x142a14770 and its atexit
// destructor 0x142b921d0.
SettingT<GameSettingCollection> iCombatUnloadedActorLastSeenTimeLimit("iCombatUnloadedActorLastSeenTimeLimit", 6);
}   // namespace f4m_142a14770

// @f4 0x142a147d0
namespace f4m_142a147d0 {
// src: PC_PDB_2019 0x142a147d0: uiCombatChargingRepathThresholdFail. One definition, two functions: its dynamic initializer 0x142a147d0 and its atexit
// destructor 0x142b92210.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdFail("uiCombatChargingRepathThresholdFail", 6u);
}   // namespace f4m_142a147d0

// @f4 0x142a14830
namespace f4m_142a14830 {
// src: PC_PDB_2019 0x142a14830: uiCombatChargingRepathThresholdGoDirect. One definition, two functions: its dynamic initializer 0x142a14830 and its atexit
// destructor 0x142b92250.
SettingT<GameSettingCollection> uiCombatChargingRepathThresholdGoDirect("uiCombatChargingRepathThresholdGoDirect", 3u);
}   // namespace f4m_142a14830
