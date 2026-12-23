// src/f4staging/f4blk_142a10000_9_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a19000
namespace f4m_142a19000 {
// src: PC_PDB_2019 0x142a19000: fCombatDamageBonusSneakingMult. One definition, two functions: its dynamic initializer 0x142a19000 and its atexit
// destructor 0x142b948f0.
SettingT<GameSettingCollection> fCombatDamageBonusSneakingMult("fCombatDamageBonusSneakingMult", 1.0f);
}   // namespace f4m_142a19000

// @f4 0x142a19070
namespace f4m_142a19070 {
// src: PC_PDB_2019 0x142a19070: fCombatDamageMeleeCrippledMultipleMult. One definition, two functions: its dynamic initializer 0x142a19070 and its atexit
// destructor 0x142b94930.
SettingT<GameSettingCollection> fCombatDamageMeleeCrippledMultipleMult("fCombatDamageMeleeCrippledMultipleMult", 0.33f);
}   // namespace f4m_142a19070

// @f4 0x142a19380
namespace f4m_142a19380 {
// src: PC_PDB_2019 0x142a19380: fCombatDetectionDialogueLostAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19380 and its atexit
// destructor 0x142b94af0.
SettingT<GameSettingCollection> fCombatDetectionDialogueLostAttackMinElapsedTime("fCombatDetectionDialogueLostAttackMinElapsedTime", 5.0f);
}   // namespace f4m_142a19380

// @f4 0x142a193f0
namespace f4m_142a193f0 {
// src: PC_PDB_2019 0x142a193f0: fCombatDetectionDialogueMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a193f0 and its atexit
// destructor 0x142b94b30.
SettingT<GameSettingCollection> fCombatDetectionDialogueMaxElapsedTime("fCombatDetectionDialogueMaxElapsedTime", 3.0f);
}   // namespace f4m_142a193f0

// @f4 0x142a19460
namespace f4m_142a19460 {
// src: PC_PDB_2019 0x142a19460: fCombatDetectionDialogueMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19460 and its atexit
// destructor 0x142b94b70.
SettingT<GameSettingCollection> fCombatDetectionDialogueMinElapsedTime("fCombatDetectionDialogueMinElapsedTime", 1.0f);
}   // namespace f4m_142a19460

// @f4 0x142a19540
namespace f4m_142a19540 {
// src: PC_PDB_2019 0x142a19540: fCombatDialogueAllyKilledMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19540 and its atexit
// destructor 0x142b94bf0.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMaxElapsedTime("fCombatDialogueAllyKilledMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19540

// @f4 0x142a195b0
namespace f4m_142a195b0 {
// src: PC_PDB_2019 0x142a195b0: fCombatDialogueAllyKilledMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a195b0 and its atexit
// destructor 0x142b94c30.
SettingT<GameSettingCollection> fCombatDialogueAllyKilledMinElapsedTime("fCombatDialogueAllyKilledMinElapsedTime", 3.0f);
}   // namespace f4m_142a195b0

// @f4 0x142a19690
namespace f4m_142a19690 {
// src: PC_PDB_2019 0x142a19690: fCombatDialogueAttackMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19690 and its atexit
// destructor 0x142b94cb0.
SettingT<GameSettingCollection> fCombatDialogueAttackMaxElapsedTime("fCombatDialogueAttackMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19690

// @f4 0x142a19700
namespace f4m_142a19700 {
// src: PC_PDB_2019 0x142a19700: fCombatDialogueAttackMinElapsedTime. One definition, two functions: its dynamic initializer 0x142a19700 and its atexit
// destructor 0x142b94cf0.
SettingT<GameSettingCollection> fCombatDialogueAttackMinElapsedTime("fCombatDialogueAttackMinElapsedTime", 1.0f);
}   // namespace f4m_142a19700

// @f4 0x142a19770
namespace f4m_142a19770 {
// src: PC_PDB_2019 0x142a19770: fCombatDialogueAvoidThreatDistanceMult. One definition, two functions: its dynamic initializer 0x142a19770 and its atexit
// destructor 0x142b94d30.
SettingT<GameSettingCollection> fCombatDialogueAvoidThreatDistanceMult("fCombatDialogueAvoidThreatDistanceMult", 1.0f);
}   // namespace f4m_142a19770

// @f4 0x142a19930
namespace f4m_142a19930 {
// src: PC_PDB_2019 0x142a19930: fCombatDialogueBleedOutMaxElapsedTime. One definition, two functions: its dynamic initializer 0x142a19930 and its atexit
// destructor 0x142b94e30.
SettingT<GameSettingCollection> fCombatDialogueBleedOutMaxElapsedTime("fCombatDialogueBleedOutMaxElapsedTime", 5.0f);
}   // namespace f4m_142a19930

// @f4 0x142a19a10
namespace f4m_142a19a10 {
// src: PC_PDB_2019 0x142a19a10: fCombatDialogueBleedoutDistanceMult. One definition, two functions: its dynamic initializer 0x142a19a10 and its atexit
// destructor 0x142b94eb0.
SettingT<GameSettingCollection> fCombatDialogueBleedoutDistanceMult("fCombatDialogueBleedoutDistanceMult", 0.75f);
}   // namespace f4m_142a19a10

// @f4 0x142a19af0
namespace f4m_142a19af0 {
// src: PC_PDB_2019 0x142a19af0: fCombatDialogueDeathDistanceMult. One definition, two functions: its dynamic initializer 0x142a19af0 and its atexit
// destructor 0x142b94f30.
SettingT<GameSettingCollection> fCombatDialogueDeathDistanceMult("fCombatDialogueDeathDistanceMult", 1.0f);
}   // namespace f4m_142a19af0

// @f4 0x142a19d90
namespace f4m_142a19d90 {
// src: PC_PDB_2019 0x142a19d90: fCombatDialogueStandardDistanceMult. One definition, two functions: its dynamic initializer 0x142a19d90 and its atexit
// destructor 0x142b950b0.
SettingT<GameSettingCollection> fCombatDialogueStandardDistanceMult("fCombatDialogueStandardDistanceMult", 1.0f);
}   // namespace f4m_142a19d90
