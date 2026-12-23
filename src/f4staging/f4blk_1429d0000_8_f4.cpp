// src/f4staging/f4blk_1429d0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429d84f0
namespace f4m_1429d84f0 {
// src: PC_PDB_2019 0x1429d84f0: bUseSeparatePlayerAddressTitle. One definition, two functions: its dynamic initializer 0x1429d84f0 and its atexit
// destructor 0x142b6fa30.
SettingT<INISettingCollection> bUseSeparatePlayerAddressTitle("bUseSeparatePlayerAddressTitle:General", false);
}   // namespace f4m_1429d84f0

// @f4 0x1429d8770
namespace f4m_1429d8770 {
// src: PC_PDB_2019 0x1429d8770: sTestTopicSetting. One definition, two functions: its dynamic initializer 0x1429d8770 and its atexit
// destructor 0x142b6fc30.
SettingT<GameSettingCollection> sTestTopicSetting("sTestTopicSetting", "");
}   // namespace f4m_1429d8770

// @f4 0x1429d8af0
namespace f4m_1429d8af0 {
// src: PC_PDB_2019 0x1429d8af0: iSpeechChallengeDifficultyAverage. One definition, two functions: its dynamic initializer 0x1429d8af0 and its atexit
// destructor 0x142b6fe00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
}   // namespace f4m_1429d8af0

// @f4 0x1429d8b50
namespace f4m_1429d8b50 {
// src: PC_PDB_2019 0x1429d8b50: iSpeechChallengeDifficultyEasy. One definition, two functions: its dynamic initializer 0x1429d8b50 and its atexit
// destructor 0x142b6fe40.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
}   // namespace f4m_1429d8b50

// @f4 0x1429d8bb0
namespace f4m_1429d8bb0 {
// src: PC_PDB_2019 0x1429d8bb0: iSpeechChallengeDifficultyHard. One definition, two functions: its dynamic initializer 0x1429d8bb0 and its atexit
// destructor 0x142b6fe80.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
}   // namespace f4m_1429d8bb0

// @f4 0x1429d8c10
namespace f4m_1429d8c10 {
// src: PC_PDB_2019 0x1429d8c10: iSpeechChallengeDifficultyVeryEasy. One definition, two functions: its dynamic initializer 0x1429d8c10 and its atexit
// destructor 0x142b6fec0.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
}   // namespace f4m_1429d8c10

// @f4 0x1429d8c70
namespace f4m_1429d8c70 {
// src: PC_PDB_2019 0x1429d8c70: iSpeechChallengeDifficultyVeryHard. One definition, two functions: its dynamic initializer 0x1429d8c70 and its atexit
// destructor 0x142b6ff00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
}   // namespace f4m_1429d8c70

// @f4 0x1429d8cd0
namespace f4m_1429d8cd0 {
// src: PC_PDB_2019 0x1429d8cd0: sDefaultPlayerAddressDisplayFemale. One definition, two functions: its dynamic initializer 0x1429d8cd0 and its atexit
// destructor 0x142b6ff40.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
}   // namespace f4m_1429d8cd0

// @f4 0x1429d8d30
namespace f4m_1429d8d30 {
// src: PC_PDB_2019 0x1429d8d30: sDefaultPlayerAddressDisplayMale. One definition, two functions: its dynamic initializer 0x1429d8d30 and its atexit
// destructor 0x142b6ff80.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
}   // namespace f4m_1429d8d30

// @f4 0x1429d8d90
namespace f4m_1429d8d90 {
// src: PC_PDB_2019 0x1429d8d90: sDefaultPlayerAddressFileFemale. One definition, two functions: its dynamic initializer 0x1429d8d90 and its atexit
// destructor 0x142b6ffc0.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");
}   // namespace f4m_1429d8d90

// @f4 0x1429d8df0
namespace f4m_1429d8df0 {
// src: PC_PDB_2019 0x1429d8df0: sDefaultPlayerAddressFileMale. One definition, two functions: its dynamic initializer 0x1429d8df0 and its atexit
// destructor 0x142b70000.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
}   // namespace f4m_1429d8df0
