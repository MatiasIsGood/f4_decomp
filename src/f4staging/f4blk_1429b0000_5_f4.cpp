// src/f4staging/f4blk_1429b0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b5010
namespace f4m_1429b5010 {
// src: PC_PDB_2019 0x1429b5010: sSeasonSpring. One definition, two functions: its dynamic initializer 0x1429b5010 and its atexit
// destructor 0x142b5c160.
SettingT<GameSettingCollection> sSeasonSpring("sSeasonSpring", "Spring");
}   // namespace f4m_1429b5010

// @f4 0x1429b5070
namespace f4m_1429b5070 {
// src: PC_PDB_2019 0x1429b5070: sSeasonSummer. One definition, two functions: its dynamic initializer 0x1429b5070 and its atexit
// destructor 0x142b5c1a0.
SettingT<GameSettingCollection> sSeasonSummer("sSeasonSummer", "Summer");
}   // namespace f4m_1429b5070

// @f4 0x1429b50d0
namespace f4m_1429b50d0 {
// src: PC_PDB_2019 0x1429b50d0: sSeasonWinter. One definition, two functions: its dynamic initializer 0x1429b50d0 and its atexit
// destructor 0x142b5c1e0.
SettingT<GameSettingCollection> sSeasonWinter("sSeasonWinter", "Winter");
}   // namespace f4m_1429b50d0

// @f4 0x1429b5130
namespace f4m_1429b5130 {
// src: PC_PDB_2019 0x1429b5130: sSecondOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5130 and its atexit
// destructor 0x142b5c220.
SettingT<GameSettingCollection> sSecondOrdSuffix("sSecondOrdSuffix", "nd");
}   // namespace f4m_1429b5130

// @f4 0x1429b5190
namespace f4m_1429b5190 {
// src: PC_PDB_2019 0x1429b5190: sThirdOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b5190 and its atexit
// destructor 0x142b5c260.
SettingT<GameSettingCollection> sThirdOrdSuffix("sThirdOrdSuffix", "rd");
}   // namespace f4m_1429b5190

// @f4 0x1429b51f0
namespace f4m_1429b51f0 {
// src: PC_PDB_2019 0x1429b51f0: sTimeAM. One definition, two functions: its dynamic initializer 0x1429b51f0 and its atexit
// destructor 0x142b5c2a0.
SettingT<GameSettingCollection> sTimeAM("sTimeAM", "AM");
}   // namespace f4m_1429b51f0

// @f4 0x1429b5250
namespace f4m_1429b5250 {
// src: PC_PDB_2019 0x1429b5250: sTimeHours. One definition, two functions: its dynamic initializer 0x1429b5250 and its atexit
// destructor 0x142b5c2e0.
SettingT<GameSettingCollection> sTimeHours("sTimeHours", "Hours");
}   // namespace f4m_1429b5250

// @f4 0x1429b52b0
namespace f4m_1429b52b0 {
// src: PC_PDB_2019 0x1429b52b0: sTimeMinutes. One definition, two functions: its dynamic initializer 0x1429b52b0 and its atexit
// destructor 0x142b5c320.
SettingT<GameSettingCollection> sTimeMinutes("sTimeMinutes", "Minutes");
}   // namespace f4m_1429b52b0

// @f4 0x1429b5310
namespace f4m_1429b5310 {
// src: PC_PDB_2019 0x1429b5310: sTimePM. One definition, two functions: its dynamic initializer 0x1429b5310 and its atexit
// destructor 0x142b5c360.
SettingT<GameSettingCollection> sTimePM("sTimePM", "PM");
}   // namespace f4m_1429b5310

// @f4 0x1429b5370
namespace f4m_1429b5370 {
// src: PC_PDB_2019 0x1429b5370: sTimeSpanAfternoon. One definition, two functions: its dynamic initializer 0x1429b5370 and its atexit
// destructor 0x142b5c3a0.
SettingT<GameSettingCollection> sTimeSpanAfternoon("sTimeSpanAfternoon", "afternoon");
}   // namespace f4m_1429b5370

// @f4 0x1429b53d0
namespace f4m_1429b53d0 {
// src: PC_PDB_2019 0x1429b53d0: sTimeSpanEvening. One definition, two functions: its dynamic initializer 0x1429b53d0 and its atexit
// destructor 0x142b5c3e0.
SettingT<GameSettingCollection> sTimeSpanEvening("sTimeSpanEvening", "evening");
}   // namespace f4m_1429b53d0

// @f4 0x1429b5430
namespace f4m_1429b5430 {
// src: PC_PDB_2019 0x1429b5430: sTimeSpanMidnight. One definition, two functions: its dynamic initializer 0x1429b5430 and its atexit
// destructor 0x142b5c420.
SettingT<GameSettingCollection> sTimeSpanMidnight("sTimeSpanMidnight", "midnight");
}   // namespace f4m_1429b5430

// @f4 0x1429b5490
namespace f4m_1429b5490 {
// src: PC_PDB_2019 0x1429b5490: sTimeSpanMorning. One definition, two functions: its dynamic initializer 0x1429b5490 and its atexit
// destructor 0x142b5c460.
SettingT<GameSettingCollection> sTimeSpanMorning("sTimeSpanMorning", "morning");
}   // namespace f4m_1429b5490

// @f4 0x1429b54f0
namespace f4m_1429b54f0 {
// src: PC_PDB_2019 0x1429b54f0: sTimeSpanNight. One definition, two functions: its dynamic initializer 0x1429b54f0 and its atexit
// destructor 0x142b5c4a0.
SettingT<GameSettingCollection> sTimeSpanNight("sTimeSpanNight", "night");
}   // namespace f4m_1429b54f0

// @f4 0x1429b5550
namespace f4m_1429b5550 {
// src: PC_PDB_2019 0x1429b5550: sTimeSpanSunrise. One definition, two functions: its dynamic initializer 0x1429b5550 and its atexit
// destructor 0x142b5c4e0.
SettingT<GameSettingCollection> sTimeSpanSunrise("sTimeSpanSunrise", "sunrise");
}   // namespace f4m_1429b5550
