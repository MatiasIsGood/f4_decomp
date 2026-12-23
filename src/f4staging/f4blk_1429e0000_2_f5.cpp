// src/f4staging/f4blk_1429e0000_2_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429e2240
namespace f4m_1429e2240 {
// src: PC_PDB_2019 0x1429e2240: fDetectionCheckShouldHelpTargetDistance. One definition, two functions: its dynamic initializer 0x1429e2240 and its atexit
// destructor 0x142b75250.
SettingT<GameSettingCollection> fDetectionCheckShouldHelpTargetDistance("fDetectionCheckShouldHelpTargetDistance", 8192.0f);
}   // namespace f4m_1429e2240

// @f4 0x1429e25c0
namespace f4m_1429e25c0 {
// src: PC_PDB_2019 0x1429e25c0: fDetectionDistanceHeightMult. One definition, two functions: its dynamic initializer 0x1429e25c0 and its atexit
// destructor 0x142b75450.
SettingT<GameSettingCollection> fDetectionDistanceHeightMult("fDetectionDistanceHeightMult", 0.25f);
}   // namespace f4m_1429e25c0

// @f4 0x1429e27f0
namespace f4m_1429e27f0 {
// src: PC_PDB_2019 0x1429e27f0: fDetectionMaxDistance. One definition, two functions: its dynamic initializer 0x1429e27f0 and its atexit
// destructor 0x142b75590.
SettingT<GameSettingCollection> fDetectionMaxDistance("fDetectionMaxDistance", 4096.0f);
}   // namespace f4m_1429e27f0

// @f4 0x1429e2860
namespace f4m_1429e2860 {
// src: PC_PDB_2019 0x1429e2860: fDetectionMaxDistancePlayer. One definition, two functions: its dynamic initializer 0x1429e2860 and its atexit
// destructor 0x142b755d0.
SettingT<GameSettingCollection> fDetectionMaxDistancePlayer("fDetectionMaxDistancePlayer", 8192.0f);
}   // namespace f4m_1429e2860

// @f4 0x1429e28d0
namespace f4m_1429e28d0 {
// src: PC_PDB_2019 0x1429e28d0: fDetectionMaxDistanceVisible. One definition, two functions: its dynamic initializer 0x1429e28d0 and its atexit
// destructor 0x142b75610.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisible("fDetectionMaxDistanceVisible", 6144.0f);
}   // namespace f4m_1429e28d0

// @f4 0x1429e2940
namespace f4m_1429e2940 {
// src: PC_PDB_2019 0x1429e2940: fDetectionMaxDistanceVisiblePlayer. One definition, two functions: its dynamic initializer 0x1429e2940 and its atexit
// destructor 0x142b75650.
SettingT<GameSettingCollection> fDetectionMaxDistanceVisiblePlayer("fDetectionMaxDistanceVisiblePlayer", 16384.0f);
}   // namespace f4m_1429e2940

// @f4 0x1429e29b0
namespace f4m_1429e29b0 {
// src: PC_PDB_2019 0x1429e29b0: fDetectionObjectVisibilityMult. One definition, two functions: its dynamic initializer 0x1429e29b0 and its atexit
// destructor 0x142b75690.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMult("fDetectionObjectVisibilityMult", 0.4f);
}   // namespace f4m_1429e29b0

// @f4 0x1429e2a20
namespace f4m_1429e2a20 {
// src: PC_PDB_2019 0x1429e2a20: fDetectionObjectVisibilityMultMin. One definition, two functions: its dynamic initializer 0x1429e2a20 and its atexit
// destructor 0x142b756d0.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultMin("fDetectionObjectVisibilityMultMin", 0.15f);
}   // namespace f4m_1429e2a20

// @f4 0x1429e2a90
namespace f4m_1429e2a90 {
// src: PC_PDB_2019 0x1429e2a90: fDetectionObjectVisibilityMultOffset. One definition, two functions: its dynamic initializer 0x1429e2a90 and its atexit
// destructor 0x142b75710.
SettingT<GameSettingCollection> fDetectionObjectVisibilityMultOffset("fDetectionObjectVisibilityMultOffset", 0.15f);
}   // namespace f4m_1429e2a90

// @f4 0x1429e2b00
namespace f4m_1429e2b00 {
// src: PC_PDB_2019 0x1429e2b00: fDetectionSneakLightMod. One definition, two functions: its dynamic initializer 0x1429e2b00 and its atexit
// destructor 0x142b75750.
SettingT<GameSettingCollection> fDetectionSneakLightMod("fDetectionSneakLightMod", 15.0f);
}   // namespace f4m_1429e2b00

// @f4 0x1429e2b70
namespace f4m_1429e2b70 {
// src: PC_PDB_2019 0x1429e2b70: fDetectionStateExpireTime. One definition, two functions: its dynamic initializer 0x1429e2b70 and its atexit
// destructor 0x142b75790.
SettingT<GameSettingCollection> fDetectionStateExpireTime("fDetectionStateExpireTime", 30.0f);
}   // namespace f4m_1429e2b70

// @f4 0x1429e2be0
namespace f4m_1429e2be0 {
// src: PC_PDB_2019 0x1429e2be0: fDetectionUpdateTimeMax. One definition, two functions: its dynamic initializer 0x1429e2be0 and its atexit
// destructor 0x142b757d0.
SettingT<GameSettingCollection> fDetectionUpdateTimeMax("fDetectionUpdateTimeMax", 2.0f);
}   // namespace f4m_1429e2be0

// @f4 0x1429e2c50
namespace f4m_1429e2c50 {
// src: PC_PDB_2019 0x1429e2c50: fDetectionUpdateTimeMaxComplex. One definition, two functions: its dynamic initializer 0x1429e2c50 and its atexit
// destructor 0x142b75810.
SettingT<GameSettingCollection> fDetectionUpdateTimeMaxComplex("fDetectionUpdateTimeMaxComplex", 5.0f);
}   // namespace f4m_1429e2c50

// @f4 0x1429e2cc0
namespace f4m_1429e2cc0 {
// src: PC_PDB_2019 0x1429e2cc0: fDetectionUpdateTimeMin. One definition, two functions: its dynamic initializer 0x1429e2cc0 and its atexit
// destructor 0x142b75850.
SettingT<GameSettingCollection> fDetectionUpdateTimeMin("fDetectionUpdateTimeMin", 1.0f);
}   // namespace f4m_1429e2cc0

// @f4 0x1429e2d30
namespace f4m_1429e2d30 {
// src: PC_PDB_2019 0x1429e2d30: fDetectionUpdateTimeMinComplex. One definition, two functions: its dynamic initializer 0x1429e2d30 and its atexit
// destructor 0x142b75890.
SettingT<GameSettingCollection> fDetectionUpdateTimeMinComplex("fDetectionUpdateTimeMinComplex", 2.5f);
}   // namespace f4m_1429e2d30

// @f4 0x1429e2da0
namespace f4m_1429e2da0 {
// src: PC_PDB_2019 0x1429e2da0: fDetectionViewCone. One definition, two functions: its dynamic initializer 0x1429e2da0 and its atexit
// destructor 0x142b758d0.
SettingT<GameSettingCollection> fDetectionViewCone("fDetectionViewCone", 190.0f);
}   // namespace f4m_1429e2da0

// @f4 0x1429e2e10
namespace f4m_1429e2e10 {
// src: PC_PDB_2019 0x1429e2e10: fDetectionVisualDistanceAngle. One definition, two functions: its dynamic initializer 0x1429e2e10 and its atexit
// destructor 0x142b75910.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngle("fDetectionVisualDistanceAngle", 30.0f);
}   // namespace f4m_1429e2e10

// @f4 0x1429e2e80
namespace f4m_1429e2e80 {
// src: PC_PDB_2019 0x1429e2e80: fDetectionVisualDistanceAngleDownMax. One definition, two functions: its dynamic initializer 0x1429e2e80 and its atexit
// destructor 0x142b75950.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMax("fDetectionVisualDistanceAngleDownMax", 60.0f);
}   // namespace f4m_1429e2e80

// @f4 0x1429e2ef0
namespace f4m_1429e2ef0 {
// src: PC_PDB_2019 0x1429e2ef0: fDetectionVisualDistanceAngleDownMin. One definition, two functions: its dynamic initializer 0x1429e2ef0 and its atexit
// destructor 0x142b75990.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleDownMin("fDetectionVisualDistanceAngleDownMin", 15.0f);
}   // namespace f4m_1429e2ef0

// @f4 0x1429e2f60
namespace f4m_1429e2f60 {
// src: PC_PDB_2019 0x1429e2f60: fDetectionVisualDistanceAngleUpMax. One definition, two functions: its dynamic initializer 0x1429e2f60 and its atexit
// destructor 0x142b759d0.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMax("fDetectionVisualDistanceAngleUpMax", 45.0f);
}   // namespace f4m_1429e2f60

// @f4 0x1429e2fd0
namespace f4m_1429e2fd0 {
// src: PC_PDB_2019 0x1429e2fd0: fDetectionVisualDistanceAngleUpMin. One definition, two functions: its dynamic initializer 0x1429e2fd0 and its atexit
// destructor 0x142b75a10.
SettingT<GameSettingCollection> fDetectionVisualDistanceAngleUpMin("fDetectionVisualDistanceAngleUpMin", 15.0f);
}   // namespace f4m_1429e2fd0
