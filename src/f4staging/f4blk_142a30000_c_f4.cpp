// src/f4staging/f4blk_142a30000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a3c020
namespace f4m_142a3c020 {
// src: PC_PDB_2019 0x142a3c020: iGrandSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c020 and its atexit
// destructor 0x142ba8da0.
SettingT<GameSettingCollection> iGrandSoulActorLevel("iGrandSoulActorLevel", 19);
}   // namespace f4m_142a3c020

// @f4 0x142a3c080
namespace f4m_142a3c080 {
// src: PC_PDB_2019 0x142a3c080: iGreaterSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c080 and its atexit
// destructor 0x142ba8de0.
SettingT<GameSettingCollection> iGreaterSoulActorLevel("iGreaterSoulActorLevel", 14);
}   // namespace f4m_142a3c080

// @f4 0x142a3c0e0
namespace f4m_142a3c0e0 {
// src: PC_PDB_2019 0x142a3c0e0: iLesserSoulActorLevel. One definition, two functions: its dynamic initializer 0x142a3c0e0 and its atexit
// destructor 0x142ba8e20.
SettingT<GameSettingCollection> iLesserSoulActorLevel("iLesserSoulActorLevel", 2);
}   // namespace f4m_142a3c0e0

// @f4 0x142a3c140
namespace f4m_142a3c140 {
// src: PC_PDB_2019 0x142a3c140: iMagicGuideWaypoints. One definition, two functions: its dynamic initializer 0x142a3c140 and its atexit
// destructor 0x142ba8e60.
SettingT<GameSettingCollection> iMagicGuideWaypoints("iMagicGuideWaypoints", 10);
}   // namespace f4m_142a3c140

// @f4 0x142a3c1a0
namespace f4m_142a3c1a0 {
// src: PC_PDB_2019 0x142a3c1a0: iMagicLightMaxCount. One definition, two functions: its dynamic initializer 0x142a3c1a0 and its atexit
// destructor 0x142ba8ea0.
SettingT<GameSettingCollection> iMagicLightMaxCount("iMagicLightMaxCount", 4);
}   // namespace f4m_142a3c1a0

// @f4 0x142a3c200
namespace f4m_142a3c200 {
// src: PC_PDB_2019 0x142a3c200: iMaxPlayerRunes. One definition, two functions: its dynamic initializer 0x142a3c200 and its atexit
// destructor 0x142ba8ee0.
SettingT<GameSettingCollection> iMaxPlayerRunes("iMaxPlayerRunes", 6);
}   // namespace f4m_142a3c200

// @f4 0x142a3c260
namespace f4m_142a3c260 {
// src: PC_PDB_2019 0x142a3c260: iMaxSummonedCreatures. One definition, two functions: its dynamic initializer 0x142a3c260 and its atexit
// destructor 0x142ba8f20.
SettingT<GameSettingCollection> iMaxSummonedCreatures("iMaxSummonedCreatures", 1);
}   // namespace f4m_142a3c260

// @f4 0x142a3c2c0
namespace f4m_142a3c2c0 {
// src: PC_PDB_2019 0x142a3c2c0: iShockBranchNumBolts. One definition, two functions: its dynamic initializer 0x142a3c2c0 and its atexit
// destructor 0x142ba8f60.
SettingT<GameSettingCollection> iShockBranchNumBolts("iShockBranchNumBolts", 3);
}   // namespace f4m_142a3c2c0

// @f4 0x142a3c320
namespace f4m_142a3c320 {
// src: PC_PDB_2019 0x142a3c320: iShockBranchSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c320 and its atexit
// destructor 0x142ba8fa0.
SettingT<GameSettingCollection> iShockBranchSegmentsPerBolt("iShockBranchSegmentsPerBolt", 50);
}   // namespace f4m_142a3c320

// @f4 0x142a3c380
namespace f4m_142a3c380 {
// src: PC_PDB_2019 0x142a3c380: iShockDebug. One definition, two functions: its dynamic initializer 0x142a3c380 and its atexit
// destructor 0x142ba8fe0.
SettingT<GameSettingCollection> iShockDebug("iShockDebug", 0);
}   // namespace f4m_142a3c380

// @f4 0x142a3c3e0
namespace f4m_142a3c3e0 {
// src: PC_PDB_2019 0x142a3c3e0: iShockNumBolts. One definition, two functions: its dynamic initializer 0x142a3c3e0 and its atexit
// destructor 0x142ba9020.
SettingT<GameSettingCollection> iShockNumBolts("iShockNumBolts", 8);
}   // namespace f4m_142a3c3e0

// @f4 0x142a3c440
namespace f4m_142a3c440 {
// src: PC_PDB_2019 0x142a3c440: iShockSegmentsPerBolt. One definition, two functions: its dynamic initializer 0x142a3c440 and its atexit
// destructor 0x142ba9060.
SettingT<GameSettingCollection> iShockSegmentsPerBolt("iShockSegmentsPerBolt", 25);
}   // namespace f4m_142a3c440

// @f4 0x142a3c4a0
namespace f4m_142a3c4a0 {
// src: PC_PDB_2019 0x142a3c4a0: iShockSubSegments. One definition, two functions: its dynamic initializer 0x142a3c4a0 and its atexit
// destructor 0x142ba90a0.
SettingT<GameSettingCollection> iShockSubSegments("iShockSubSegments", 1);
}   // namespace f4m_142a3c4a0

// @f4 0x142a3c500
namespace f4m_142a3c500 {
// src: PC_PDB_2019 0x142a3c500: sMagicGuideNoMarker. One definition, two functions: its dynamic initializer 0x142a3c500 and its atexit
// destructor 0x142ba90e0.
SettingT<GameSettingCollection> sMagicGuideNoMarker("sMagicGuideNoMarker", "You must have an active quest or have placed a marker on the map.");
}   // namespace f4m_142a3c500

// @f4 0x142a3c560
namespace f4m_142a3c560 {
// src: PC_PDB_2019 0x142a3c560: sMagicGuideNoPath. One definition, two functions: its dynamic initializer 0x142a3c560 and its atexit
// destructor 0x142ba9120.
SettingT<GameSettingCollection> sMagicGuideNoPath("sMagicGuideNoPath", "There's no way to get to the nearest active quest location or map marker.");
}   // namespace f4m_142a3c560

// @f4 0x142a3c5c0
namespace f4m_142a3c5c0 {
// src: PC_PDB_2019 0x142a3c5c0: sMagicSlowTimeNoRecast. One definition, two functions: its dynamic initializer 0x142a3c5c0 and its atexit
// destructor 0x142ba9160.
SettingT<GameSettingCollection> sMagicSlowTimeNoRecast("sMagicSlowTimeNoRecast", "Time is already slowed.");
}   // namespace f4m_142a3c5c0

// @f4 0x142a3c620
namespace f4m_142a3c620 {
// src: PC_PDB_2019 0x142a3c620: sMagicTelekinesisNoRecast. One definition, two functions: its dynamic initializer 0x142a3c620 and its atexit
// destructor 0x142ba91a0.
SettingT<GameSettingCollection> sMagicTelekinesisNoRecast("sMagicTelekinesisNoRecast", "You're already holding something.");
}   // namespace f4m_142a3c620
