// src/f4staging/f4blk_142a30000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a33050
namespace f4m_142a33050 {
// src: PC_PDB_2019 0x142a33050: fRemoveExcessDeadTime. One definition, two functions: its dynamic initializer 0x142a33050 and its atexit
// destructor 0x142ba38b0.
SettingT<GameSettingCollection> fRemoveExcessDeadTime("fRemoveExcessDeadTime", 10.0f);
}   // namespace f4m_142a33050

// @f4 0x142a330c0
namespace f4m_142a330c0 {
// src: PC_PDB_2019 0x142a330c0: fRepairMax. One definition, two functions: its dynamic initializer 0x142a330c0 and its atexit
// destructor 0x142ba38f0.
SettingT<GameSettingCollection> fRepairMax("fRepairMax", 2.0f);
}   // namespace f4m_142a330c0

// @f4 0x142a33130
namespace f4m_142a33130 {
// src: PC_PDB_2019 0x142a33130: fRepairMin. One definition, two functions: its dynamic initializer 0x142a33130 and its atexit
// destructor 0x142ba3930.
SettingT<GameSettingCollection> fRepairMin("fRepairMin", 0.5f);
}   // namespace f4m_142a33130

// @f4 0x142a331a0
namespace f4m_142a331a0 {
// src: PC_PDB_2019 0x142a331a0: fRepairScavengeMult. One definition, two functions: its dynamic initializer 0x142a331a0 and its atexit
// destructor 0x142ba3970.
SettingT<GameSettingCollection> fRepairScavengeMult("fRepairScavengeMult", 0.05f);
}   // namespace f4m_142a331a0

// @f4 0x142a33210
namespace f4m_142a33210 {
// src: PC_PDB_2019 0x142a33210: fRepairSkillBase. One definition, two functions: its dynamic initializer 0x142a33210 and its atexit
// destructor 0x142ba39b0.
SettingT<GameSettingCollection> fRepairSkillBase("fRepairSkillBase", 4.0f);
}   // namespace f4m_142a33210

// @f4 0x142a33280
namespace f4m_142a33280 {
// src: PC_PDB_2019 0x142a33280: fRepairSkillMax. One definition, two functions: its dynamic initializer 0x142a33280 and its atexit
// destructor 0x142ba39f0.
SettingT<GameSettingCollection> fRepairSkillMax("fRepairSkillMax", 9.0f);
}   // namespace f4m_142a33280

// @f4 0x142a332f0
namespace f4m_142a332f0 {
// src: PC_PDB_2019 0x142a332f0: fRumbleBlockStrength. One definition, two functions: its dynamic initializer 0x142a332f0 and its atexit
// destructor 0x142ba3a30.
SettingT<GameSettingCollection> fRumbleBlockStrength("fRumbleBlockStrength", 0.5f);
}   // namespace f4m_142a332f0

// @f4 0x142a33360
namespace f4m_142a33360 {
// src: PC_PDB_2019 0x142a33360: fRumbleBlockTime. One definition, two functions: its dynamic initializer 0x142a33360 and its atexit
// destructor 0x142ba3a70.
SettingT<GameSettingCollection> fRumbleBlockTime("fRumbleBlockTime", 0.3f);
}   // namespace f4m_142a33360

// @f4 0x142a333d0
namespace f4m_142a333d0 {
// src: PC_PDB_2019 0x142a333d0: fRumbleHitBlockedStrength. One definition, two functions: its dynamic initializer 0x142a333d0 and its atexit
// destructor 0x142ba3ab0.
SettingT<GameSettingCollection> fRumbleHitBlockedStrength("fRumbleHitBlockedStrength", 1.0f);
}   // namespace f4m_142a333d0

// @f4 0x142a33440
namespace f4m_142a33440 {
// src: PC_PDB_2019 0x142a33440: fRumbleHitBlockedTime. One definition, two functions: its dynamic initializer 0x142a33440 and its atexit
// destructor 0x142ba3af0.
SettingT<GameSettingCollection> fRumbleHitBlockedTime("fRumbleHitBlockedTime", 0.3f);
}   // namespace f4m_142a33440

// @f4 0x142a334b0
namespace f4m_142a334b0 {
// src: PC_PDB_2019 0x142a334b0: fRumbleHitStrength. One definition, two functions: its dynamic initializer 0x142a334b0 and its atexit
// destructor 0x142ba3b30.
SettingT<GameSettingCollection> fRumbleHitStrength("fRumbleHitStrength", 0.5f);
}   // namespace f4m_142a334b0

// @f4 0x142a33520
namespace f4m_142a33520 {
// src: PC_PDB_2019 0x142a33520: fRumbleHitTime. One definition, two functions: its dynamic initializer 0x142a33520 and its atexit
// destructor 0x142ba3b70.
SettingT<GameSettingCollection> fRumbleHitTime("fRumbleHitTime", 0.3f);
}   // namespace f4m_142a33520

// @f4 0x142a33590
namespace f4m_142a33590 {
// src: PC_PDB_2019 0x142a33590: fRumblePainStrength. One definition, two functions: its dynamic initializer 0x142a33590 and its atexit
// destructor 0x142ba3bb0.
SettingT<GameSettingCollection> fRumblePainStrength("fRumblePainStrength", 0.75f);
}   // namespace f4m_142a33590

// @f4 0x142a33600
namespace f4m_142a33600 {
// src: PC_PDB_2019 0x142a33600: fRumblePainTime. One definition, two functions: its dynamic initializer 0x142a33600 and its atexit
// destructor 0x142ba3bf0.
SettingT<GameSettingCollection> fRumblePainTime("fRumblePainTime", 0.5f);
}   // namespace f4m_142a33600

// @f4 0x142a33670
namespace f4m_142a33670 {
// src: PC_PDB_2019 0x142a33670: fRumbleShakeRadiusMult. One definition, two functions: its dynamic initializer 0x142a33670 and its atexit
// destructor 0x142ba3c30.
SettingT<GameSettingCollection> fRumbleShakeRadiusMult("fRumbleShakeRadiusMult", 1.0f);
}   // namespace f4m_142a33670

// @f4 0x142a336e0
namespace f4m_142a336e0 {
// src: PC_PDB_2019 0x142a336e0: fRumbleShakeTimeMult. One definition, two functions: its dynamic initializer 0x142a336e0 and its atexit
// destructor 0x142ba3c70.
SettingT<GameSettingCollection> fRumbleShakeTimeMult("fRumbleShakeTimeMult", 1.0f);
}   // namespace f4m_142a336e0

// @f4 0x142a33750
namespace f4m_142a33750 {
// src: PC_PDB_2019 0x142a33750: fRumbleStruckStrength. One definition, two functions: its dynamic initializer 0x142a33750 and its atexit
// destructor 0x142ba3cb0.
SettingT<GameSettingCollection> fRumbleStruckStrength("fRumbleStruckStrength", 0.75f);
}   // namespace f4m_142a33750

// @f4 0x142a337c0
namespace f4m_142a337c0 {
// src: PC_PDB_2019 0x142a337c0: fRumbleStruckTime. One definition, two functions: its dynamic initializer 0x142a337c0 and its atexit
// destructor 0x142ba3cf0.
SettingT<GameSettingCollection> fRumbleStruckTime("fRumbleStruckTime", 0.3f);
}   // namespace f4m_142a337c0

// @f4 0x142a33830
namespace f4m_142a33830 {
// src: PC_PDB_2019 0x142a33830: fSayOncePerDayInfoTimer. One definition, two functions: its dynamic initializer 0x142a33830 and its atexit
// destructor 0x142ba3d30.
SettingT<GameSettingCollection> fSayOncePerDayInfoTimer("fSayOncePerDayInfoTimer", 12.0f);
}   // namespace f4m_142a33830

// @f4 0x142a338a0
namespace f4m_142a338a0 {
// src: PC_PDB_2019 0x142a338a0: fShouldersUnderwaterThreshold. One definition, two functions: its dynamic initializer 0x142a338a0 and its atexit
// destructor 0x142ba3d70.
SettingT<GameSettingCollection> fShouldersUnderwaterThreshold("fShouldersUnderwaterThreshold", 0.7f);
}   // namespace f4m_142a338a0

// @f4 0x142a33910
namespace f4m_142a33910 {
// src: PC_PDB_2019 0x142a33910: fSkillUsageLockPickAverage. One definition, two functions: its dynamic initializer 0x142a33910 and its atexit
// destructor 0x142ba3db0.
SettingT<GameSettingCollection> fSkillUsageLockPickAverage("fSkillUsageLockPickAverage", 3.0f);
}   // namespace f4m_142a33910

// @f4 0x142a33980
namespace f4m_142a33980 {
// src: PC_PDB_2019 0x142a33980: fSkillUsageLockPickBroken. One definition, two functions: its dynamic initializer 0x142a33980 and its atexit
// destructor 0x142ba3df0.
SettingT<GameSettingCollection> fSkillUsageLockPickBroken("fSkillUsageLockPickBroken", 1.0f);
}   // namespace f4m_142a33980

// @f4 0x142a339f0
namespace f4m_142a339f0 {
// src: PC_PDB_2019 0x142a339f0: fSkillUsageLockPickEasy. One definition, two functions: its dynamic initializer 0x142a339f0 and its atexit
// destructor 0x142ba3e30.
SettingT<GameSettingCollection> fSkillUsageLockPickEasy("fSkillUsageLockPickEasy", 2.0f);
}   // namespace f4m_142a339f0

// @f4 0x142a33a60
namespace f4m_142a33a60 {
// src: PC_PDB_2019 0x142a33a60: fSkillUsageLockPickHard. One definition, two functions: its dynamic initializer 0x142a33a60 and its atexit
// destructor 0x142ba3e70.
SettingT<GameSettingCollection> fSkillUsageLockPickHard("fSkillUsageLockPickHard", 4.0f);
}   // namespace f4m_142a33a60

// @f4 0x142a33ad0
namespace f4m_142a33ad0 {
// src: PC_PDB_2019 0x142a33ad0: fSkillUsageLockPickVeryHard. One definition, two functions: its dynamic initializer 0x142a33ad0 and its atexit
// destructor 0x142ba3eb0.
SettingT<GameSettingCollection> fSkillUsageLockPickVeryHard("fSkillUsageLockPickVeryHard", 5.0f);
}   // namespace f4m_142a33ad0

// @f4 0x142a33b40
namespace f4m_142a33b40 {
// src: PC_PDB_2019 0x142a33b40: fSkillUsageRechargeMult. One definition, two functions: its dynamic initializer 0x142a33b40 and its atexit
// destructor 0x142ba3ef0.
SettingT<GameSettingCollection> fSkillUsageRechargeMult("fSkillUsageRechargeMult", 1.0f);
}   // namespace f4m_142a33b40

// @f4 0x142a33bb0
namespace f4m_142a33bb0 {
// src: PC_PDB_2019 0x142a33bb0: fSkillUsageSneakHidden. One definition, two functions: its dynamic initializer 0x142a33bb0 and its atexit
// destructor 0x142ba3f30.
SettingT<GameSettingCollection> fSkillUsageSneakHidden("fSkillUsageSneakHidden", 2.5f);
}   // namespace f4m_142a33bb0

// @f4 0x142a33c20
namespace f4m_142a33c20 {
// src: PC_PDB_2019 0x142a33c20: fSkillUsageSneakPerSecond. One definition, two functions: its dynamic initializer 0x142a33c20 and its atexit
// destructor 0x142ba3f70.
SettingT<GameSettingCollection> fSkillUsageSneakPerSecond("fSkillUsageSneakPerSecond", 0.5f);
}   // namespace f4m_142a33c20

// @f4 0x142a33cd0
namespace f4m_142a33cd0 {
// src: PC_PDB_2019 0x142a33cd0: fSmithingArmorMax. One definition, two functions: its dynamic initializer 0x142a33cd0 and its atexit
// destructor 0x142ba3fb0.
SettingT<GameSettingCollection> fSmithingArmorMax("fSmithingArmorMax", 10.0f);
}   // namespace f4m_142a33cd0

// @f4 0x142a33d40
namespace f4m_142a33d40 {
// src: PC_PDB_2019 0x142a33d40: fSmithingWeaponMax. One definition, two functions: its dynamic initializer 0x142a33d40 and its atexit
// destructor 0x142ba3ff0.
SettingT<GameSettingCollection> fSmithingWeaponMax("fSmithingWeaponMax", 10.0f);
}   // namespace f4m_142a33d40

// @f4 0x142a33db0
namespace f4m_142a33db0 {
// src: PC_PDB_2019 0x142a33db0: fSpeechCraftBase. One definition, two functions: its dynamic initializer 0x142a33db0 and its atexit
// destructor 0x142ba4030.
SettingT<GameSettingCollection> fSpeechCraftBase("fSpeechCraftBase", 100.0f);
}   // namespace f4m_142a33db0

// @f4 0x142a33e20
namespace f4m_142a33e20 {
// src: PC_PDB_2019 0x142a33e20: fSpeechCraftMult. One definition, two functions: its dynamic initializer 0x142a33e20 and its atexit
// destructor 0x142ba4070.
SettingT<GameSettingCollection> fSpeechCraftMult("fSpeechCraftMult", 1.0f);
}   // namespace f4m_142a33e20

// @f4 0x142a33e90
namespace f4m_142a33e90 {
// src: PC_PDB_2019 0x142a33e90: fSplashScale1. One definition, two functions: its dynamic initializer 0x142a33e90 and its atexit
// destructor 0x142ba40b0.
SettingT<GameSettingCollection> fSplashScale1("fSplashScale1", 1.0f);
}   // namespace f4m_142a33e90

// @f4 0x142a33f00
namespace f4m_142a33f00 {
// src: PC_PDB_2019 0x142a33f00: fSplashScale2. One definition, two functions: its dynamic initializer 0x142a33f00 and its atexit
// destructor 0x142ba40f0.
SettingT<GameSettingCollection> fSplashScale2("fSplashScale2", 0.75f);
}   // namespace f4m_142a33f00

// @f4 0x142a33f70
namespace f4m_142a33f70 {
// src: PC_PDB_2019 0x142a33f70: fSplashScale3. One definition, two functions: its dynamic initializer 0x142a33f70 and its atexit
// destructor 0x142ba4130.
SettingT<GameSettingCollection> fSplashScale3("fSplashScale3", 0.4f);
}   // namespace f4m_142a33f70

// @f4 0x142a33fe0
namespace f4m_142a33fe0 {
// src: PC_PDB_2019 0x142a33fe0: fSplashSoundHeavy. One definition, two functions: its dynamic initializer 0x142a33fe0 and its atexit
// destructor 0x142ba4170.
SettingT<GameSettingCollection> fSplashSoundHeavy("fSplashSoundHeavy", 50.0f);
}   // namespace f4m_142a33fe0
