// src/f4staging/f4blk_1429a0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429ab040
namespace f4m_1429ab040 {
// src: PC_PDB_2019 0x1429ab040: fAutoCloseDelay. One definition, two functions: its dynamic initializer 0x1429ab040 and its atexit
// destructor 0x142b57500.
SettingT<INISettingCollection> fAutoCloseDelay("fAutoCloseDelay:General", 0.5f);
}   // namespace f4m_1429ab040

// @f4 0x1429ab590
namespace f4m_1429ab590 {
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
}   // namespace f4m_1429ab590

// @f4 0x1429ab600
namespace f4m_1429ab600 {
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
}   // namespace f4m_1429ab600

// @f4 0x1429ab6f0
namespace f4m_1429ab6f0 {
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
}   // namespace f4m_1429ab6f0

// @f4 0x1429ab820
namespace f4m_1429ab820 {
// src: PC_PDB_2019 0x1429ab820: fConfidenceAverage. One definition, two functions: its dynamic initializer 0x1429ab820 and its atexit
// destructor 0x142b578e0.
SettingT<GameSettingCollection> fConfidenceAverage("fConfidenceAverage", 1.0f);
}   // namespace f4m_1429ab820

// @f4 0x1429ab890
namespace f4m_1429ab890 {
// src: PC_PDB_2019 0x1429ab890: fConfidenceBrave. One definition, two functions: its dynamic initializer 0x1429ab890 and its atexit
// destructor 0x142b57920.
SettingT<GameSettingCollection> fConfidenceBrave("fConfidenceBrave", 0.5f);
}   // namespace f4m_1429ab890

// @f4 0x1429ab900
namespace f4m_1429ab900 {
// src: PC_PDB_2019 0x1429ab900: fConfidenceCautious. One definition, two functions: its dynamic initializer 0x1429ab900 and its atexit
// destructor 0x142b57960.
SettingT<GameSettingCollection> fConfidenceCautious("fConfidenceCautious", 2.0f);
}   // namespace f4m_1429ab900

// @f4 0x1429ab970
namespace f4m_1429ab970 {
// src: PC_PDB_2019 0x1429ab970: fConfidenceCowardly. One definition, two functions: its dynamic initializer 0x1429ab970 and its atexit
// destructor 0x142b579a0.
SettingT<GameSettingCollection> fConfidenceCowardly("fConfidenceCowardly", 1000.0f);
}   // namespace f4m_1429ab970

// @f4 0x1429ab9e0
namespace f4m_1429ab9e0 {
// src: PC_PDB_2019 0x1429ab9e0: fConfidenceFoolhardy. One definition, two functions: its dynamic initializer 0x1429ab9e0 and its atexit
// destructor 0x142b579e0.
SettingT<GameSettingCollection> fConfidenceFoolhardy("fConfidenceFoolhardy", 0.0f);
}   // namespace f4m_1429ab9e0

// @f4 0x1429abf20
namespace f4m_1429abf20 {
// src: PC_PDB_2019 0x1429abf20: bBackgroundLoadVMData. One definition, two functions: its dynamic initializer 0x1429abf20 and its atexit
// destructor 0x142b57cd0.
SettingT<INISettingCollection> bBackgroundLoadVMData("bBackgroundLoadVMData:General", true);
}   // namespace f4m_1429abf20
