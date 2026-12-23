// src/f4staging/f4blk_142a30000_a_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3a050
namespace f4m_142a3a050 {
// src: PC_PDB_2019 0x142a3a050: fMagicTelekinesisComplexMaxForce. One definition, two functions: its dynamic initializer 0x142a3a050 and its atexit
// destructor 0x142ba7ba0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexMaxForce("fMagicTelekinesisComplexMaxForce", 1000.0f);
}   // namespace f4m_142a3a050

// @f4 0x142a3a0c0
namespace f4m_142a3a0c0 {
// src: PC_PDB_2019 0x142a3a0c0: fMagicTelekinesisComplexObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a0c0 and its atexit
// destructor 0x142ba7be0.
SettingT<GameSettingCollection> fMagicTelekinesisComplexObjectDamping("fMagicTelekinesisComplexObjectDamping", 0.7f);
}   // namespace f4m_142a3a0c0

// @f4 0x142a3a130
namespace f4m_142a3a130 {
// src: PC_PDB_2019 0x142a3a130: fMagicTelekinesisComplexSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a130 and its atexit
// destructor 0x142ba7c20.
SettingT<GameSettingCollection> fMagicTelekinesisComplexSpringDamping("fMagicTelekinesisComplexSpringDamping", 0.9f);
}   // namespace f4m_142a3a130

// @f4 0x142a3a280
namespace f4m_142a3a280 {
// src: PC_PDB_2019 0x142a3a280: fMagicTelekinesisDamageMult. One definition, two functions: its dynamic initializer 0x142a3a280 and its atexit
// destructor 0x142ba7ce0.
SettingT<GameSettingCollection> fMagicTelekinesisDamageMult("fMagicTelekinesisDamageMult", 1.0f);
}   // namespace f4m_142a3a280

// @f4 0x142a3a4b0
namespace f4m_142a3a4b0 {
// src: PC_PDB_2019 0x142a3a4b0: fMagicTelekinesisMaxForce. One definition, two functions: its dynamic initializer 0x142a3a4b0 and its atexit
// destructor 0x142ba7e20.
SettingT<GameSettingCollection> fMagicTelekinesisMaxForce("fMagicTelekinesisMaxForce", 1000.0f);
}   // namespace f4m_142a3a4b0

// @f4 0x142a3a520
namespace f4m_142a3a520 {
// src: PC_PDB_2019 0x142a3a520: fMagicTelekinesisMoveAccelerate. One definition, two functions: its dynamic initializer 0x142a3a520 and its atexit
// destructor 0x142ba7e60.
SettingT<GameSettingCollection> fMagicTelekinesisMoveAccelerate("fMagicTelekinesisMoveAccelerate", 400.0f);
}   // namespace f4m_142a3a520

// @f4 0x142a3a590
namespace f4m_142a3a590 {
// src: PC_PDB_2019 0x142a3a590: fMagicTelekinesisMoveBase. One definition, two functions: its dynamic initializer 0x142a3a590 and its atexit
// destructor 0x142ba7ea0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveBase("fMagicTelekinesisMoveBase", 50.0f);
}   // namespace f4m_142a3a590

// @f4 0x142a3a600
namespace f4m_142a3a600 {
// src: PC_PDB_2019 0x142a3a600: fMagicTelekinesisMoveMax. One definition, two functions: its dynamic initializer 0x142a3a600 and its atexit
// destructor 0x142ba7ee0.
SettingT<GameSettingCollection> fMagicTelekinesisMoveMax("fMagicTelekinesisMoveMax", 1000.0f);
}   // namespace f4m_142a3a600

// @f4 0x142a3a670
namespace f4m_142a3a670 {
// src: PC_PDB_2019 0x142a3a670: fMagicTelekinesisObjectDamping. One definition, two functions: its dynamic initializer 0x142a3a670 and its atexit
// destructor 0x142ba7f20.
SettingT<GameSettingCollection> fMagicTelekinesisObjectDamping("fMagicTelekinesisObjectDamping", 0.95f);
}   // namespace f4m_142a3a670

// @f4 0x142a3a6e0
namespace f4m_142a3a6e0 {
// src: PC_PDB_2019 0x142a3a6e0: fMagicTelekinesisSpringDamping. One definition, two functions: its dynamic initializer 0x142a3a6e0 and its atexit
// destructor 0x142ba7f60.
SettingT<GameSettingCollection> fMagicTelekinesisSpringDamping("fMagicTelekinesisSpringDamping", 0.5f);
}   // namespace f4m_142a3a6e0

// @f4 0x142a3a750
namespace f4m_142a3a750 {
// src: PC_PDB_2019 0x142a3a750: fMagicTelekinesisSpringElasticity. One definition, two functions: its dynamic initializer 0x142a3a750 and its atexit
// destructor 0x142ba7fa0.
SettingT<GameSettingCollection> fMagicTelekinesisSpringElasticity("fMagicTelekinesisSpringElasticity", 0.075f);
}   // namespace f4m_142a3a750

// @f4 0x142a3a7c0
namespace f4m_142a3a7c0 {
// src: PC_PDB_2019 0x142a3a7c0: fMagicTelekinesisThrow. One definition, two functions: its dynamic initializer 0x142a3a7c0 and its atexit
// destructor 0x142ba7fe0.
SettingT<GameSettingCollection> fMagicTelekinesisThrow("fMagicTelekinesisThrow", 1000.0f);
}   // namespace f4m_142a3a7c0

// @f4 0x142a3a830
namespace f4m_142a3a830 {
// src: PC_PDB_2019 0x142a3a830: fMagicTelekinesisThrowAccelerate. One definition, two functions: its dynamic initializer 0x142a3a830 and its atexit
// destructor 0x142ba8020.
SettingT<GameSettingCollection> fMagicTelekinesisThrowAccelerate("fMagicTelekinesisThrowAccelerate", 10.0f);
}   // namespace f4m_142a3a830

// @f4 0x142a3a8a0
namespace f4m_142a3a8a0 {
// src: PC_PDB_2019 0x142a3a8a0: fMagicTelekinesisThrowMax. One definition, two functions: its dynamic initializer 0x142a3a8a0 and its atexit
// destructor 0x142ba8060.
SettingT<GameSettingCollection> fMagicTelekinesisThrowMax("fMagicTelekinesisThrowMax", 30.0f);
}   // namespace f4m_142a3a8a0

// @f4 0x142a3a910
namespace f4m_142a3a910 {
// src: PC_PDB_2019 0x142a3a910: fMagicTrackingLimit. One definition, two functions: its dynamic initializer 0x142a3a910 and its atexit
// destructor 0x142ba80a0.
SettingT<GameSettingCollection> fMagicTrackingLimit("fMagicTrackingLimit", 3.0f);
}   // namespace f4m_142a3a910

// @f4 0x142a3a980
namespace f4m_142a3a980 {
// src: PC_PDB_2019 0x142a3a980: fMagicTrackingLimitComplex. One definition, two functions: its dynamic initializer 0x142a3a980 and its atexit
// destructor 0x142ba80e0.
SettingT<GameSettingCollection> fMagicTrackingLimitComplex("fMagicTrackingLimitComplex", 1.0f);
}   // namespace f4m_142a3a980

// @f4 0x142a3a9f0
namespace f4m_142a3a9f0 {
// src: PC_PDB_2019 0x142a3a9f0: fMagicTrackingMultBall. One definition, two functions: its dynamic initializer 0x142a3a9f0 and its atexit
// destructor 0x142ba8120.
SettingT<GameSettingCollection> fMagicTrackingMultBall("fMagicTrackingMultBall", 1.0f);
}   // namespace f4m_142a3a9f0

// @f4 0x142a3aa60
namespace f4m_142a3aa60 {
// src: PC_PDB_2019 0x142a3aa60: fMagicTrackingMultBolt. One definition, two functions: its dynamic initializer 0x142a3aa60 and its atexit
// destructor 0x142ba8160.
SettingT<GameSettingCollection> fMagicTrackingMultBolt("fMagicTrackingMultBolt", 0.5f);
}   // namespace f4m_142a3aa60

// @f4 0x142a3abb0
namespace f4m_142a3abb0 {
// src: PC_PDB_2019 0x142a3abb0: fMagicVACNoPartTargetedMult. One definition, two functions: its dynamic initializer 0x142a3abb0 and its atexit
// destructor 0x142ba8220.
SettingT<GameSettingCollection> fMagicVACNoPartTargetedMult("fMagicVACNoPartTargetedMult", 0.1f);
}   // namespace f4m_142a3abb0

// @f4 0x142a3ad70
namespace f4m_142a3ad70 {
// src: PC_PDB_2019 0x142a3ad70: fMagickaReturnBase. One definition, two functions: its dynamic initializer 0x142a3ad70 and its atexit
// destructor 0x142ba8320.
SettingT<GameSettingCollection> fMagickaReturnBase("fMagickaReturnBase", 0.75f);
}   // namespace f4m_142a3ad70

// @f4 0x142a3ade0
namespace f4m_142a3ade0 {
// src: PC_PDB_2019 0x142a3ade0: fMagickaReturnMult. One definition, two functions: its dynamic initializer 0x142a3ade0 and its atexit
// destructor 0x142ba8360.
SettingT<GameSettingCollection> fMagickaReturnMult("fMagickaReturnMult", 0.02f);
}   // namespace f4m_142a3ade0

// @f4 0x142a3ae70
namespace f4m_142a3ae70 {
// src: PC_PDB_2019 0x142a3ae70: fModelReferenceEffectMaxWaitTime. One definition, two functions: its dynamic initializer 0x142a3ae70 and its atexit
// destructor 0x142ba83a0.
SettingT<GameSettingCollection> fModelReferenceEffectMaxWaitTime("fModelReferenceEffectMaxWaitTime", 3.0f);
}   // namespace f4m_142a3ae70

// @f4 0x142a3aee0
namespace f4m_142a3aee0 {
// src: PC_PDB_2019 0x142a3aee0: fReflectedAbsorbChanceReduction. One definition, two functions: its dynamic initializer 0x142a3aee0 and its atexit
// destructor 0x142ba83e0.
SettingT<GameSettingCollection> fReflectedAbsorbChanceReduction("fReflectedAbsorbChanceReduction", 0.5f);
}   // namespace f4m_142a3aee0

// @f4 0x142a3af50
namespace f4m_142a3af50 {
// src: PC_PDB_2019 0x142a3af50: fScrollCostMult. One definition, two functions: its dynamic initializer 0x142a3af50 and its atexit
// destructor 0x142ba8420.
SettingT<GameSettingCollection> fScrollCostMult("fScrollCostMult", 0.5f);
}   // namespace f4m_142a3af50

// @f4 0x142a3afc0
namespace f4m_142a3afc0 {
// src: PC_PDB_2019 0x142a3afc0: fShockBoltGrowWidth. One definition, two functions: its dynamic initializer 0x142a3afc0 and its atexit
// destructor 0x142ba8460.
SettingT<GameSettingCollection> fShockBoltGrowWidth("fShockBoltGrowWidth", 1.0f);
}   // namespace f4m_142a3afc0
