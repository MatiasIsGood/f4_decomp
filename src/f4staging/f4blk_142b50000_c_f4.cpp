// src/f4staging/f4blk_142b50000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b5c020
namespace f4m_142b5c020 {
// src: PC_PDB_2019 0x1429b4e30: sMonthMay. One definition, two functions: its dynamic initializer 0x1429b4e30 and its atexit
// destructor 0x142b5c020.
SettingT<GameSettingCollection> sMonthMay("sMonthMay", "Second Seed");
}   // namespace f4m_142b5c020

// @f4 0x142b5c060
namespace f4m_142b5c060 {
// src: PC_PDB_2019 0x1429b4e90: sMonthNovember. One definition, two functions: its dynamic initializer 0x1429b4e90 and its atexit
// destructor 0x142b5c060.
SettingT<GameSettingCollection> sMonthNovember("sMonthNovember", "Sun's Dusk");
}   // namespace f4m_142b5c060

// @f4 0x142b5c0a0
namespace f4m_142b5c0a0 {
// src: PC_PDB_2019 0x1429b4ef0: sMonthOctober. One definition, two functions: its dynamic initializer 0x1429b4ef0 and its atexit
// destructor 0x142b5c0a0.
SettingT<GameSettingCollection> sMonthOctober("sMonthOctober", "Frost Fall");
}   // namespace f4m_142b5c0a0

// @f4 0x142b5c0e0
namespace f4m_142b5c0e0 {
// src: PC_PDB_2019 0x1429b4f50: sMonthSeptember. One definition, two functions: its dynamic initializer 0x1429b4f50 and its atexit
// destructor 0x142b5c0e0.
SettingT<GameSettingCollection> sMonthSeptember("sMonthSeptember", "Heart Fire");
}   // namespace f4m_142b5c0e0

// @f4 0x142b5c120
namespace f4m_142b5c120 {
// src: PC_PDB_2019 0x1429b4fb0: sSeasonFall. One definition, two functions: its dynamic initializer 0x1429b4fb0 and its atexit
// destructor 0x142b5c120.
SettingT<GameSettingCollection> sSeasonFall("sSeasonFall", "Fall");
}   // namespace f4m_142b5c120

// @f4 0x142b5c160
namespace f4m_142b5c160 {
// src: PC_PDB_2019 0x1429b5010: sSeasonSpring. One definition, two functions: its dynamic initializer 0x1429b5010 and its atexit
// destructor 0x142b5c160.
SettingT<GameSettingCollection> sSeasonSpring("sSeasonSpring", "Spring");
}   // namespace f4m_142b5c160

// @f4 0x142b5c1a0
namespace f4m_142b5c1a0 {
// src: PC_PDB_2019 0x1429b5070: sSeasonSummer. One definition, two functions: its dynamic initializer 0x1429b5070 and its atexit
// destructor 0x142b5c1a0.
SettingT<GameSettingCollection> sSeasonSummer("sSeasonSummer", "Summer");
}   // namespace f4m_142b5c1a0

// @f4 0x142b5c1e0
namespace f4m_142b5c1e0 {
// src: PC_PDB_2019 0x1429b50d0: sSeasonWinter. One definition, two functions: its dynamic initializer 0x1429b50d0 and its atexit
// destructor 0x142b5c1e0.
SettingT<GameSettingCollection> sSeasonWinter("sSeasonWinter", "Winter");
}   // namespace f4m_142b5c1e0

// @f4 0x142b5c220
namespace f4m_142b5c220 {
// src: PC_PDB_2019 0x1429b5130: sSecondOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5130 and its atexit
// destructor 0x142b5c220.
SettingT<GameSettingCollection> sSecondOrdSuffix("sSecondOrdSuffix", "nd");
}   // namespace f4m_142b5c220

// @f4 0x142b5c260
namespace f4m_142b5c260 {
// src: PC_PDB_2019 0x1429b5190: sThirdOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5190 and its atexit
// destructor 0x142b5c260.
SettingT<GameSettingCollection> sThirdOrdSuffix("sThirdOrdSuffix", "rd");
}   // namespace f4m_142b5c260

// @f4 0x142b5c2a0
namespace f4m_142b5c2a0 {
// src: PC_PDB_2019 0x1429b51f0: sTimeAM. One definition, two functions: its dynamic initializer 0x1429b51f0 and its atexit
// destructor 0x142b5c2a0.
SettingT<GameSettingCollection> sTimeAM("sTimeAM", "AM");
}   // namespace f4m_142b5c2a0

// @f4 0x142b5c2e0
namespace f4m_142b5c2e0 {
// src: PC_PDB_2019 0x1429b5250: sTimeHours. One definition, two functions: its dynamic initializer 0x1429b5250 and its atexit
// destructor 0x142b5c2e0.
SettingT<GameSettingCollection> sTimeHours("sTimeHours", "Hours");
}   // namespace f4m_142b5c2e0

// @f4 0x142b5c320
namespace f4m_142b5c320 {
// src: PC_PDB_2019 0x1429b52b0: sTimeMinutes. One definition, two functions: its dynamic initializer 0x1429b52b0 and its atexit
// destructor 0x142b5c320.
SettingT<GameSettingCollection> sTimeMinutes("sTimeMinutes", "Minutes");
}   // namespace f4m_142b5c320

// @f4 0x142b5c360
namespace f4m_142b5c360 {
// src: PC_PDB_2019 0x1429b5310: sTimePM. One definition, two functions: its dynamic initializer 0x1429b5310 and its atexit
// destructor 0x142b5c360.
SettingT<GameSettingCollection> sTimePM("sTimePM", "PM");
}   // namespace f4m_142b5c360

// @f4 0x142b5c3a0
namespace f4m_142b5c3a0 {
// src: PC_PDB_2019 0x1429b5370: sTimeSpanAfternoon. One definition, two functions: its dynamic initializer 0x1429b5370 and its atexit
// destructor 0x142b5c3a0.
SettingT<GameSettingCollection> sTimeSpanAfternoon("sTimeSpanAfternoon", "afternoon");
}   // namespace f4m_142b5c3a0

// @f4 0x142b5c3e0
namespace f4m_142b5c3e0 {
// src: PC_PDB_2019 0x1429b53d0: sTimeSpanEvening. One definition, two functions: its dynamic initializer 0x1429b53d0 and its atexit
// destructor 0x142b5c3e0.
SettingT<GameSettingCollection> sTimeSpanEvening("sTimeSpanEvening", "evening");
}   // namespace f4m_142b5c3e0

// @f4 0x142b5c420
namespace f4m_142b5c420 {
// src: PC_PDB_2019 0x1429b5430: sTimeSpanMidnight. One definition, two functions: its dynamic initializer 0x1429b5430 and its atexit
// destructor 0x142b5c420.
SettingT<GameSettingCollection> sTimeSpanMidnight("sTimeSpanMidnight", "midnight");
}   // namespace f4m_142b5c420

// @f4 0x142b5c460
namespace f4m_142b5c460 {
// src: PC_PDB_2019 0x1429b5490: sTimeSpanMorning. One definition, two functions: its dynamic initializer 0x1429b5490 and its atexit
// destructor 0x142b5c460.
SettingT<GameSettingCollection> sTimeSpanMorning("sTimeSpanMorning", "morning");
}   // namespace f4m_142b5c460

// @f4 0x142b5c4a0
namespace f4m_142b5c4a0 {
// src: PC_PDB_2019 0x1429b54f0: sTimeSpanNight. One definition, two functions: its dynamic initializer 0x1429b54f0 and its atexit
// destructor 0x142b5c4a0.
SettingT<GameSettingCollection> sTimeSpanNight("sTimeSpanNight", "night");
}   // namespace f4m_142b5c4a0

// @f4 0x142b5c4e0
namespace f4m_142b5c4e0 {
// src: PC_PDB_2019 0x1429b5550: sTimeSpanSunrise. One definition, two functions: its dynamic initializer 0x1429b5550 and its atexit
// destructor 0x142b5c4e0.
SettingT<GameSettingCollection> sTimeSpanSunrise("sTimeSpanSunrise", "sunrise");
}   // namespace f4m_142b5c4e0
