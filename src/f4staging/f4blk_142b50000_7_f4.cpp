// src/f4staging/f4blk_142b50000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b57030
namespace f4m_142b57030 {
// src: PC_PDB_2019 0x1429aa5d0: fMasterFilePreLoadMB. One definition, two functions: its dynamic initializer 0x1429aa5d0 and its atexit
// destructor 0x142b57030.
SettingT<INISettingCollection> fMasterFilePreLoadMB("fMasterFilePreLoadMB:General", 40.0f);
}   // namespace f4m_142b57030

// @f4 0x142b57070
namespace f4m_142b57070 {
// src: PC_PDB_2019 0x1429aa640: iESMFileStreamerPriority. One definition, two functions: its dynamic initializer 0x1429aa640 and its atexit
// destructor 0x142b57070.
SettingT<INISettingCollection> iESMFileStreamerPriority("iESMFileStreamerPriority:General", 1);
}   // namespace f4m_142b57070

// @f4 0x142b574c0
namespace f4m_142b574c0 {
// src: PC_PDB_2019 0x1429aafe0: bAnimateDoorPhysics. One definition, two functions: its dynamic initializer 0x1429aafe0 and its atexit
// destructor 0x142b574c0.
SettingT<INISettingCollection> bAnimateDoorPhysics("bAnimateDoorPhysics:General", false);
}   // namespace f4m_142b574c0

// @f4 0x142b57500
namespace f4m_142b57500 {
// src: PC_PDB_2019 0x1429ab040: fAutoCloseDelay. One definition, two functions: its dynamic initializer 0x1429ab040 and its atexit
// destructor 0x142b57500.
SettingT<INISettingCollection> fAutoCloseDelay("fAutoCloseDelay:General", 0.5f);
}   // namespace f4m_142b57500

// @f4 0x142b577d0
namespace f4m_142b577d0 {
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
}   // namespace f4m_142b577d0

// @f4 0x142b57810
namespace f4m_142b57810 {
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
}   // namespace f4m_142b57810

// @f4 0x142b57850
namespace f4m_142b57850 {
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
}   // namespace f4m_142b57850

// @f4 0x142b578e0
namespace f4m_142b578e0 {
// src: PC_PDB_2019 0x1429ab820: fConfidenceAverage. One definition, two functions: its dynamic initializer 0x1429ab820 and its atexit
// destructor 0x142b578e0.
SettingT<GameSettingCollection> fConfidenceAverage("fConfidenceAverage", 1.0f);
}   // namespace f4m_142b578e0

// @f4 0x142b57920
namespace f4m_142b57920 {
// src: PC_PDB_2019 0x1429ab890: fConfidenceBrave. One definition, two functions: its dynamic initializer 0x1429ab890 and its atexit
// destructor 0x142b57920.
SettingT<GameSettingCollection> fConfidenceBrave("fConfidenceBrave", 0.5f);
}   // namespace f4m_142b57920

// @f4 0x142b57960
namespace f4m_142b57960 {
// src: PC_PDB_2019 0x1429ab900: fConfidenceCautious. One definition, two functions: its dynamic initializer 0x1429ab900 and its atexit
// destructor 0x142b57960.
SettingT<GameSettingCollection> fConfidenceCautious("fConfidenceCautious", 2.0f);
}   // namespace f4m_142b57960

// @f4 0x142b579a0
namespace f4m_142b579a0 {
// src: PC_PDB_2019 0x1429ab970: fConfidenceCowardly. One definition, two functions: its dynamic initializer 0x1429ab970 and its atexit
// destructor 0x142b579a0.
SettingT<GameSettingCollection> fConfidenceCowardly("fConfidenceCowardly", 1000.0f);
}   // namespace f4m_142b579a0

// @f4 0x142b579e0
namespace f4m_142b579e0 {
// src: PC_PDB_2019 0x1429ab9e0: fConfidenceFoolhardy. One definition, two functions: its dynamic initializer 0x1429ab9e0 and its atexit
// destructor 0x142b579e0.
SettingT<GameSettingCollection> fConfidenceFoolhardy("fConfidenceFoolhardy", 0.0f);
}   // namespace f4m_142b579e0

// @f4 0x142b57cd0
namespace f4m_142b57cd0 {
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
}   // namespace f4m_142b57cd0

// @f4 0x142b57e80
namespace f4m_142b57e80 {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace f4m_142b57e80

// @f4 0x142b57ec0
namespace f4m_142b57ec0 {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace f4m_142b57ec0

// @f4 0x142b57f00
namespace f4m_142b57f00 {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace f4m_142b57f00

// @f4 0x142b57f40
namespace f4m_142b57f40 {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace f4m_142b57f40

// @f4 0x142b57f80
namespace f4m_142b57f80 {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace f4m_142b57f80

// @f4 0x142b57fc0
namespace f4m_142b57fc0 {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace f4m_142b57fc0
