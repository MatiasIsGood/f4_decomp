// src/f4staging/f4blk_142b50000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b58000
namespace f4m_142b58000 {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace f4m_142b58000

// @f4 0x142b58040
namespace f4m_142b58040 {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace f4m_142b58040

// @f4 0x142b58080
namespace f4m_142b58080 {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace f4m_142b58080

// @f4 0x142b580c0
namespace f4m_142b580c0 {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace f4m_142b580c0

// @f4 0x142b58100
namespace f4m_142b58100 {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace f4m_142b58100

// @f4 0x142b58170
namespace f4m_142b58170 {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace f4m_142b58170

// @f4 0x142b581b0
namespace f4m_142b581b0 {
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
}   // namespace f4m_142b581b0

// @f4 0x142b58d00
namespace f4m_142b58d00 {
// src: PC_PDB_2019 0x1429adef0: fSprayDecalsDistance. One definition, two functions: its dynamic initializer 0x1429adef0 and its atexit
// destructor 0x142b58d00.
SettingT<GameSettingCollection> fSprayDecalsDistance("fSprayDecalsDistance", 64.0f);
}   // namespace f4m_142b58d00

// @f4 0x142b58d40
namespace f4m_142b58d40 {
// src: PC_PDB_2019 0x1429adf60: fSprayDecalsGravity. One definition, two functions: its dynamic initializer 0x1429adf60 and its atexit
// destructor 0x142b58d40.
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);
}   // namespace f4m_142b58d40

// @f4 0x142b58d80
namespace f4m_142b58d80 {
// src: PC_PDB_2019 0x1429adfd0: iSprayDecalsDebug. One definition, two functions: its dynamic initializer 0x1429adfd0 and its atexit
// destructor 0x142b58d80.
SettingT<GameSettingCollection> iSprayDecalsDebug("iSprayDecalsDebug", 0);
}   // namespace f4m_142b58d80

// @f4 0x142b58fd0
namespace f4m_142b58fd0 {
// src: PC_PDB_2019 0x1429ae3e0: bAllowCreateGrass. One definition, two functions: its dynamic initializer 0x1429ae3e0 and its atexit
// destructor 0x142b58fd0.
SettingT<INISettingCollection> bAllowCreateGrass("bAllowCreateGrass:Grass", true);
}   // namespace f4m_142b58fd0
