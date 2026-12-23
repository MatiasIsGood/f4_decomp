// src/f4staging/f4blk_1429a0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ac360
namespace f4m_1429ac360 {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace f4m_1429ac360

// @f4 0x1429ac3d0
namespace f4m_1429ac3d0 {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace f4m_1429ac3d0

// @f4 0x1429ac440
namespace f4m_1429ac440 {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace f4m_1429ac440

// @f4 0x1429ac4b0
namespace f4m_1429ac4b0 {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace f4m_1429ac4b0

// @f4 0x1429ac520
namespace f4m_1429ac520 {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace f4m_1429ac520

// @f4 0x1429ac590
namespace f4m_1429ac590 {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace f4m_1429ac590

// @f4 0x1429ac600
namespace f4m_1429ac600 {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace f4m_1429ac600

// @f4 0x1429ac670
namespace f4m_1429ac670 {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace f4m_1429ac670

// @f4 0x1429ac6e0
namespace f4m_1429ac6e0 {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace f4m_1429ac6e0

// @f4 0x1429ac750
namespace f4m_1429ac750 {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace f4m_1429ac750

// @f4 0x1429ac7b0
namespace f4m_1429ac7b0 {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace f4m_1429ac7b0

// @f4 0x1429ac8b0
namespace f4m_1429ac8b0 {
// src: PC_PDB_2019 0x1429ac8b0: bUseOptimizedTextureLoading. One definition, two functions: its dynamic initializer 0x1429ac8b0 and its atexit
// destructor 0x142b58170.
SettingT<INISettingCollection> bUseOptimizedTextureLoading("bUseOptimizedTextureLoading:General", true);
}   // namespace f4m_1429ac8b0

// @f4 0x1429ac910
namespace f4m_1429ac910 {
// src: PC_PDB_2019 0x1429ac910: bWarnOnMissingFileEntry. One definition, two functions: its dynamic initializer 0x1429ac910 and its atexit
// destructor 0x142b581b0.
SettingT<INISettingCollection> bWarnOnMissingFileEntry("bWarnOnMissingFileEntry:General", false);
}   // namespace f4m_1429ac910
