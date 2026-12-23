// src/f4staging/f4blk_1429a0000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429a6070
namespace f4m_1429a6070 {
// src: PC_PDB_2019 0x1429a6070: iMaxAttachedArrows. One definition, two functions: its dynamic initializer 0x1429a6070 and its atexit
// destructor 0x142b54400.
SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);
}   // namespace f4m_1429a6070

// @f4 0x1429a6510
namespace f4m_1429a6510 {
// src: PC_PDB_2019 0x1429a6510: fDestructionMassHealthMult. One definition, two functions: its dynamic initializer 0x1429a6510 and its atexit
// destructor 0x142b546c0.
SettingT<GameSettingCollection> fDestructionMassHealthMult("fDestructionMassHealthMult", 4.0f);
}   // namespace f4m_1429a6510

// @f4 0x1429a6580
namespace f4m_1429a6580 {
// src: PC_PDB_2019 0x1429a6580: fHealthDataValue1. One definition, two functions: its dynamic initializer 0x1429a6580 and its atexit
// destructor 0x142b54700.
SettingT<GameSettingCollection> fHealthDataValue1("fHealthDataValue1", 1.1f);
}   // namespace f4m_1429a6580

// @f4 0x1429a65f0
namespace f4m_1429a65f0 {
// src: PC_PDB_2019 0x1429a65f0: fHealthDataValue2. One definition, two functions: its dynamic initializer 0x1429a65f0 and its atexit
// destructor 0x142b54740.
SettingT<GameSettingCollection> fHealthDataValue2("fHealthDataValue2", 1.2f);
}   // namespace f4m_1429a65f0

// @f4 0x1429a6660
namespace f4m_1429a6660 {
// src: PC_PDB_2019 0x1429a6660: fHealthDataValue3. One definition, two functions: its dynamic initializer 0x1429a6660 and its atexit
// destructor 0x142b54780.
SettingT<GameSettingCollection> fHealthDataValue3("fHealthDataValue3", 1.3f);
}   // namespace f4m_1429a6660

// @f4 0x1429a66d0
namespace f4m_1429a66d0 {
// src: PC_PDB_2019 0x1429a66d0: fHealthDataValue4. One definition, two functions: its dynamic initializer 0x1429a66d0 and its atexit
// destructor 0x142b547c0.
SettingT<GameSettingCollection> fHealthDataValue4("fHealthDataValue4", 1.4f);
}   // namespace f4m_1429a66d0

// @f4 0x1429a6740
namespace f4m_1429a6740 {
// src: PC_PDB_2019 0x1429a6740: fHealthDataValue5. One definition, two functions: its dynamic initializer 0x1429a6740 and its atexit
// destructor 0x142b54800.
SettingT<GameSettingCollection> fHealthDataValue5("fHealthDataValue5", 1.5f);
}   // namespace f4m_1429a6740

// @f4 0x1429a67b0
namespace f4m_1429a67b0 {
// src: PC_PDB_2019 0x1429a67b0: fHealthDataValue6. One definition, two functions: its dynamic initializer 0x1429a67b0 and its atexit
// destructor 0x142b54840.
SettingT<GameSettingCollection> fHealthDataValue6("fHealthDataValue6", 1.6f);
}   // namespace f4m_1429a67b0

// @f4 0x1429a6820
namespace f4m_1429a6820 {
// src: PC_PDB_2019 0x1429a6820: fLeveledActorMultEasy. One definition, two functions: its dynamic initializer 0x1429a6820 and its atexit
// destructor 0x142b54880.
SettingT<GameSettingCollection> fLeveledActorMultEasy("fLeveledActorMultEasy", 0.25f);
}   // namespace f4m_1429a6820

// @f4 0x1429a6890
namespace f4m_1429a6890 {
// src: PC_PDB_2019 0x1429a6890: fLeveledActorMultHard. One definition, two functions: its dynamic initializer 0x1429a6890 and its atexit
// destructor 0x142b548c0.
SettingT<GameSettingCollection> fLeveledActorMultHard("fLeveledActorMultHard", 0.75f);
}   // namespace f4m_1429a6890

// @f4 0x1429a6900
namespace f4m_1429a6900 {
// src: PC_PDB_2019 0x1429a6900: fLeveledActorMultMedium. One definition, two functions: its dynamic initializer 0x1429a6900 and its atexit
// destructor 0x142b54900.
SettingT<GameSettingCollection> fLeveledActorMultMedium("fLeveledActorMultMedium", 0.5f);
}   // namespace f4m_1429a6900

// @f4 0x1429a6970
namespace f4m_1429a6970 {
// src: PC_PDB_2019 0x1429a6970: fLeveledActorMultVeryHard. One definition, two functions: its dynamic initializer 0x1429a6970 and its atexit
// destructor 0x142b54940.
SettingT<GameSettingCollection> fLeveledActorMultVeryHard("fLeveledActorMultVeryHard", 1.0f);
}   // namespace f4m_1429a6970

// @f4 0x1429a69e0
namespace f4m_1429a69e0 {
// src: PC_PDB_2019 0x1429a69e0: fLeveledLockMult. One definition, two functions: its dynamic initializer 0x1429a69e0 and its atexit
// destructor 0x142b54980.
SettingT<GameSettingCollection> fLeveledLockMult("fLeveledLockMult", 1.5f);
}   // namespace f4m_1429a69e0

// @f4 0x1429a6a90
namespace f4m_1429a6a90 {
// src: PC_PDB_2019 0x1429a6a90: fRefTranslationAlmostDonePercentSC. One definition, two functions: its dynamic initializer 0x1429a6a90 and its atexit
// destructor 0x142b549c0.
SettingT<GameSettingCollection> fRefTranslationAlmostDonePercentSC("fRefTranslationAlmostDonePercent", 0.9f);
}   // namespace f4m_1429a6a90

// @f4 0x1429a6b40
namespace f4m_1429a6b40 {
// src: PC_PDB_2019 0x1429a6b40: iLockLevelMaxAverage. One definition, two functions: its dynamic initializer 0x1429a6b40 and its atexit
// destructor 0x142b54a00.
SettingT<GameSettingCollection> iLockLevelMaxAverage("iLockLevelMaxAverage", 50);
}   // namespace f4m_1429a6b40

// @f4 0x1429a6ba0
namespace f4m_1429a6ba0 {
// src: PC_PDB_2019 0x1429a6ba0: iLockLevelMaxBarred. One definition, two functions: its dynamic initializer 0x1429a6ba0 and its atexit
// destructor 0x142b54a40.
SettingT<GameSettingCollection> iLockLevelMaxBarred("iLockLevelMaxBarred", 251);
}   // namespace f4m_1429a6ba0

// @f4 0x1429a6c00
namespace f4m_1429a6c00 {
// src: PC_PDB_2019 0x1429a6c00: iLockLevelMaxChained. One definition, two functions: its dynamic initializer 0x1429a6c00 and its atexit
// destructor 0x142b54a80.
SettingT<GameSettingCollection> iLockLevelMaxChained("iLockLevelMaxChained", 252);
}   // namespace f4m_1429a6c00

// @f4 0x1429a6c60
namespace f4m_1429a6c60 {
// src: PC_PDB_2019 0x1429a6c60: iLockLevelMaxEasy. One definition, two functions: its dynamic initializer 0x1429a6c60 and its atexit
// destructor 0x142b54ac0.
SettingT<GameSettingCollection> iLockLevelMaxEasy("iLockLevelMaxEasy", 25);
}   // namespace f4m_1429a6c60

// @f4 0x1429a6cc0
namespace f4m_1429a6cc0 {
// src: PC_PDB_2019 0x1429a6cc0: iLockLevelMaxHard. One definition, two functions: its dynamic initializer 0x1429a6cc0 and its atexit
// destructor 0x142b54b00.
SettingT<GameSettingCollection> iLockLevelMaxHard("iLockLevelMaxHard", 75);
}   // namespace f4m_1429a6cc0

// @f4 0x1429a6d20
namespace f4m_1429a6d20 {
// src: PC_PDB_2019 0x1429a6d20: iLockLevelMaxImpossible. One definition, two functions: its dynamic initializer 0x1429a6d20 and its atexit
// destructor 0x142b54b40.
SettingT<GameSettingCollection> iLockLevelMaxImpossible("iLockLevelMaxImpossible", 255);
}   // namespace f4m_1429a6d20

// @f4 0x1429a6d80
namespace f4m_1429a6d80 {
// src: PC_PDB_2019 0x1429a6d80: iLockLevelMaxInaccessible. One definition, two functions: its dynamic initializer 0x1429a6d80 and its atexit
// destructor 0x142b54b80.
SettingT<GameSettingCollection> iLockLevelMaxInaccessible("iLockLevelMaxInaccessible", 254);
}   // namespace f4m_1429a6d80

// @f4 0x1429a6de0
namespace f4m_1429a6de0 {
// src: PC_PDB_2019 0x1429a6de0: iLockLevelMaxTerminal. One definition, two functions: its dynamic initializer 0x1429a6de0 and its atexit
// destructor 0x142b54bc0.
SettingT<GameSettingCollection> iLockLevelMaxTerminal("iLockLevelMaxTerminal", 253);
}   // namespace f4m_1429a6de0

// @f4 0x1429a6e40
namespace f4m_1429a6e40 {
// src: PC_PDB_2019 0x1429a6e40: iLockLevelMaxVeryHard. One definition, two functions: its dynamic initializer 0x1429a6e40 and its atexit
// destructor 0x142b54c00.
SettingT<GameSettingCollection> iLockLevelMaxVeryHard("iLockLevelMaxVeryHard", 100);
}   // namespace f4m_1429a6e40

// @f4 0x1429a6ea0
namespace f4m_1429a6ea0 {
// src: PC_PDB_2019 0x1429a6ea0: sHealthDataPrefixArmo1. One definition, two functions: its dynamic initializer 0x1429a6ea0 and its atexit
// destructor 0x142b54c40.
SettingT<GameSettingCollection> sHealthDataPrefixArmo1("sHealthDataPrefixArmo1", "Fine");
}   // namespace f4m_1429a6ea0

// @f4 0x1429a6f00
namespace f4m_1429a6f00 {
// src: PC_PDB_2019 0x1429a6f00: sHealthDataPrefixArmo2. One definition, two functions: its dynamic initializer 0x1429a6f00 and its atexit
// destructor 0x142b54c80.
SettingT<GameSettingCollection> sHealthDataPrefixArmo2("sHealthDataPrefixArmo2", "Very Fine");
}   // namespace f4m_1429a6f00

// @f4 0x1429a6f60
namespace f4m_1429a6f60 {
// src: PC_PDB_2019 0x1429a6f60: sHealthDataPrefixArmo3. One definition, two functions: its dynamic initializer 0x1429a6f60 and its atexit
// destructor 0x142b54cc0.
SettingT<GameSettingCollection> sHealthDataPrefixArmo3("sHealthDataPrefixArmo3", "Extra Fine");
}   // namespace f4m_1429a6f60

// @f4 0x1429a6fc0
namespace f4m_1429a6fc0 {
// src: PC_PDB_2019 0x1429a6fc0: sHealthDataPrefixArmo4. One definition, two functions: its dynamic initializer 0x1429a6fc0 and its atexit
// destructor 0x142b54d00.
SettingT<GameSettingCollection> sHealthDataPrefixArmo4("sHealthDataPrefixArmo4", "Super Fine");
}   // namespace f4m_1429a6fc0
