// src/f4staging/f4blk_142a70000_0_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a70050
namespace f4m_142a70050 {
// src: PC_PDB_2019 0x142a70050: fWorldCameraNearDepthBlurScale. One definition, two functions: its dynamic initializer 0x142a70050 and its atexit
// destructor 0x142bc4570.
SettingT<INISettingCollection> fWorldCameraNearDepthBlurScale("fWorldCameraNearDepthBlurScale:Camera", 4.0f);
}   // namespace f4m_142a70050

// @f4 0x142a700c0
namespace f4m_142a700c0 {
// src: PC_PDB_2019 0x142a700c0: fWorldTransitionHeight. One definition, two functions: its dynamic initializer 0x142a700c0 and its atexit
// destructor 0x142bc45b0.
SettingT<INISettingCollection> fWorldTransitionHeight("fWorldTransitionHeight:Camera", 10000.0f);
}   // namespace f4m_142a700c0

// @f4 0x142a70440
namespace f4m_142a70440 {
// src: PC_PDB_2019 0x142a70440: fAimModelAIAccuracyConeMaxExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70440 and its atexit
// destructor 0x142bc47d0.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMax("fAimModelAIAccuracyConeMaxExtentOffsetMax", 0.0f);
}   // namespace f4m_142a70440

// @f4 0x142a704b0
namespace f4m_142a704b0 {
// src: PC_PDB_2019 0x142a704b0: fAimModelAIAccuracyConeMaxExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a704b0 and its atexit
// destructor 0x142bc4810.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMaxExtentOffsetMin("fAimModelAIAccuracyConeMaxExtentOffsetMin", 10.0f);
}   // namespace f4m_142a704b0

// @f4 0x142a70520
namespace f4m_142a70520 {
// src: PC_PDB_2019 0x142a70520: fAimModelAIAccuracyConeMinExtentOffsetMax. One definition, two functions: its dynamic initializer 0x142a70520 and its atexit
// destructor 0x142bc4850.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMax("fAimModelAIAccuracyConeMinExtentOffsetMax", 0.0f);
}   // namespace f4m_142a70520

// @f4 0x142a70590
namespace f4m_142a70590 {
// src: PC_PDB_2019 0x142a70590: fAimModelAIAccuracyConeMinExtentOffsetMin. One definition, two functions: its dynamic initializer 0x142a70590 and its atexit
// destructor 0x142bc4890.
SettingT<GameSettingCollection> fAimModelAIAccuracyConeMinExtentOffsetMin("fAimModelAIAccuracyConeMinExtentOffsetMin", 5.0f);
}   // namespace f4m_142a70590

// @f4 0x142a70600
namespace f4m_142a70600 {
// src: PC_PDB_2019 0x142a70600: fAimModelAIIronSightsConeMult. One definition, two functions: its dynamic initializer 0x142a70600 and its atexit
// destructor 0x142bc48d0.
SettingT<GameSettingCollection> fAimModelAIIronSightsConeMult("fAimModelAIIronSightsConeMult", 0.3f);
}   // namespace f4m_142a70600

// @f4 0x142a70670
namespace f4m_142a70670 {
// src: PC_PDB_2019 0x142a70670: fAimModelFireConeAngleLimitMax. One definition, two functions: its dynamic initializer 0x142a70670 and its atexit
// destructor 0x142bc4910.
SettingT<GameSettingCollection> fAimModelFireConeAngleLimitMax("fAimModelFireConeAngleLimitMax", 30.0f);
}   // namespace f4m_142a70670

// @f4 0x142a70750
namespace f4m_142a70750 {
// src: PC_PDB_2019 0x142a70750: fAimModelPlayer3rdSightsConeMultMin. One definition, two functions: its dynamic initializer 0x142a70750 and its atexit
// destructor 0x142bc4990.
SettingT<GameSettingCollection> fAimModelPlayer3rdSightsConeMultMin("fAimModelPlayer3rdSightsConeMultMin", 0.2f);
}   // namespace f4m_142a70750

// @f4 0x142a707c0
namespace f4m_142a707c0 {
// src: PC_PDB_2019 0x142a707c0: fAimModelRecoilMaxYawDeg. One definition, two functions: its dynamic initializer 0x142a707c0 and its atexit
// destructor 0x142bc49d0.
SettingT<GameSettingCollection> fAimModelRecoilMaxYawDeg("fAimModelRecoilMaxYawDeg", 5.0f);
}   // namespace f4m_142a707c0

// @f4 0x142a70830
namespace f4m_142a70830 {
// src: PC_PDB_2019 0x142a70830: fAimModelRecoilRunawayExp. One definition, two functions: its dynamic initializer 0x142a70830 and its atexit
// destructor 0x142bc4a10.
SettingT<GameSettingCollection> fAimModelRecoilRunawayExp("fAimModelRecoilRunawayExp", 3.0f);
}   // namespace f4m_142a70830

// @f4 0x142a708a0
namespace f4m_142a708a0 {
// src: PC_PDB_2019 0x142a708a0: fAimModelRecoilSpringForce. One definition, two functions: its dynamic initializer 0x142a708a0 and its atexit
// destructor 0x142bc4a50.
SettingT<GameSettingCollection> fAimModelRecoilSpringForce("fAimModelRecoilSpringForce", 3000.0f);
}   // namespace f4m_142a708a0

// @f4 0x142a70bc0
namespace f4m_142a70bc0 {
// src: PC_PDB_2019 0x142a70bc0: fAimModelPlayerSnapCapsuleRadius. One definition, two functions: its dynamic initializer 0x142a70bc0 and its atexit
// destructor 0x142bc4bd0.
SettingT<INISettingCollection> fAimModelPlayerSnapCapsuleRadius("fAimModelPlayerSnapCapsuleRadius:Combat", 85.0f);
}   // namespace f4m_142a70bc0

// @f4 0x142a70c30
namespace f4m_142a70c30 {
// src: PC_PDB_2019 0x142a70c30: fAimModelPlayerSnapHeightPercent. One definition, two functions: its dynamic initializer 0x142a70c30 and its atexit
// destructor 0x142bc4c10.
SettingT<INISettingCollection> fAimModelPlayerSnapHeightPercent("fAimModelPlayerSnapHeightPercent:Combat", 0.7f);
}   // namespace f4m_142a70c30

// @f4 0x142a70ca0
namespace f4m_142a70ca0 {
// src: PC_PDB_2019 0x142a70ca0: fAimModelPlayerSnapMaxDist. One definition, two functions: its dynamic initializer 0x142a70ca0 and its atexit
// destructor 0x142bc4c50.
SettingT<INISettingCollection> fAimModelPlayerSnapMaxDist("fAimModelPlayerSnapMaxDist:Combat", 2000.0f);
}   // namespace f4m_142a70ca0

// @f4 0x142a70d10
namespace f4m_142a70d10 {
// src: PC_PDB_2019 0x142a70d10: fAimModelPlayerSnapSpeedDeg. One definition, two functions: its dynamic initializer 0x142a70d10 and its atexit
// destructor 0x142bc4c90.
SettingT<INISettingCollection> fAimModelPlayerSnapSpeedDeg("fAimModelPlayerSnapSpeedDeg:Combat", 80.0f);
}   // namespace f4m_142a70d10

// @f4 0x142a70d80
namespace f4m_142a70d80 {
// src: PC_PDB_2019 0x142a70d80: fAimModelPlayerSnapTimeSec. One definition, two functions: its dynamic initializer 0x142a70d80 and its atexit
// destructor 0x142bc4cd0.
SettingT<INISettingCollection> fAimModelPlayerSnapTimeSec("fAimModelPlayerSnapTimeSec:Combat", 0.4f);
}   // namespace f4m_142a70d80
