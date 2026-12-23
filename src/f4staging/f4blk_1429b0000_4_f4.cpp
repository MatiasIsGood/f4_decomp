// src/f4staging/f4blk_1429b0000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b4230
namespace f4m_1429b4230 {
// src: PC_PDB_2019 0x1429b4230: sDayFriday. One definition, two functions: its dynamic initializer 0x1429b4230 and its atexit
// destructor 0x142b5b820.
SettingT<GameSettingCollection> sDayFriday("sDayFriday", "Fredas");
}   // namespace f4m_1429b4230

// @f4 0x1429b4290
namespace f4m_1429b4290 {
// src: PC_PDB_2019 0x1429b4290: sDayMonday. One definition, two functions: its dynamic initializer 0x1429b4290 and its atexit
// destructor 0x142b5b860.
SettingT<GameSettingCollection> sDayMonday("sDayMonday", "Morndas");
}   // namespace f4m_1429b4290

// @f4 0x1429b42f0
namespace f4m_1429b42f0 {
// src: PC_PDB_2019 0x1429b42f0: sDaySaturday. One definition, two functions: its dynamic initializer 0x1429b42f0 and its atexit
// destructor 0x142b5b8a0.
SettingT<GameSettingCollection> sDaySaturday("sDaySaturday", "Loredas");
}   // namespace f4m_1429b42f0

// @f4 0x1429b4350
namespace f4m_1429b4350 {
// src: PC_PDB_2019 0x1429b4350: sDaySunday. One definition, two functions: its dynamic initializer 0x1429b4350 and its atexit
// destructor 0x142b5b8e0.
SettingT<GameSettingCollection> sDaySunday("sDaySunday", "Sundas");
}   // namespace f4m_1429b4350

// @f4 0x1429b43b0
namespace f4m_1429b43b0 {
// src: PC_PDB_2019 0x1429b43b0: sDayThursday. One definition, two functions: its dynamic initializer 0x1429b43b0 and its atexit
// destructor 0x142b5b920.
SettingT<GameSettingCollection> sDayThursday("sDayThursday", "Turdas");
}   // namespace f4m_1429b43b0

// @f4 0x1429b4410
namespace f4m_1429b4410 {
// src: PC_PDB_2019 0x1429b4410: sDayTuesday. One definition, two functions: its dynamic initializer 0x1429b4410 and its atexit
// destructor 0x142b5b960.
SettingT<GameSettingCollection> sDayTuesday("sDayTuesday", "Tirdas");
}   // namespace f4m_1429b4410

// @f4 0x1429b4470
namespace f4m_1429b4470 {
// src: PC_PDB_2019 0x1429b4470: sDayWednesday. One definition, two functions: its dynamic initializer 0x1429b4470 and its atexit
// destructor 0x142b5b9a0.
SettingT<GameSettingCollection> sDayWednesday("sDayWednesday", "Middas");
}   // namespace f4m_1429b4470

// @f4 0x1429b44d0
namespace f4m_1429b44d0 {
// src: PC_PDB_2019 0x1429b44d0: sDefaultOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b44d0 and its atexit
// destructor 0x142b5b9e0.
SettingT<GameSettingCollection> sDefaultOrdSuffix("sDefaultOrdSuffix", "th");
}   // namespace f4m_1429b44d0

// @f4 0x1429b4530
namespace f4m_1429b4530 {
// src: PC_PDB_2019 0x1429b4530: sFirstOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b4530 and its atexit
// destructor 0x142b5ba20.
SettingT<GameSettingCollection> sFirstOrdSuffix("sFirstOrdSuffix", "st");
}   // namespace f4m_1429b4530

// @f4 0x1429b4590
namespace f4m_1429b4590 {
// src: PC_PDB_2019 0x1429b4590: sHolidayEmperorsBirthday. One definition, two functions: its dynamic initializer 0x1429b4590 and its atexit
// destructor 0x142b5ba60.
SettingT<GameSettingCollection> sHolidayEmperorsBirthday("sHolidayEmperorsBirthday", "Emperor's Birthday");
}   // namespace f4m_1429b4590

// @f4 0x1429b45f0
namespace f4m_1429b45f0 {
// src: PC_PDB_2019 0x1429b45f0: sHolidayFirstPlanting. One definition, two functions: its dynamic initializer 0x1429b45f0 and its atexit
// destructor 0x142b5baa0.
SettingT<GameSettingCollection> sHolidayFirstPlanting("sHolidayFirstPlanting", "First Planting");
}   // namespace f4m_1429b45f0

// @f4 0x1429b4650
namespace f4m_1429b4650 {
// src: PC_PDB_2019 0x1429b4650: sHolidayHarvestsEnd. One definition, two functions: its dynamic initializer 0x1429b4650 and its atexit
// destructor 0x142b5bae0.
SettingT<GameSettingCollection> sHolidayHarvestsEnd("sHolidayHarvestsEnd", "Harvest's End");
}   // namespace f4m_1429b4650

// @f4 0x1429b46b0
namespace f4m_1429b46b0 {
// src: PC_PDB_2019 0x1429b46b0: sHolidayJestersDay. One definition, two functions: its dynamic initializer 0x1429b46b0 and its atexit
// destructor 0x142b5bb20.
SettingT<GameSettingCollection> sHolidayJestersDay("sHolidayJestersDay", "Jester's Day");
}   // namespace f4m_1429b46b0

// @f4 0x1429b4710
namespace f4m_1429b4710 {
// src: PC_PDB_2019 0x1429b4710: sHolidayMerchantsFestival. One definition, two functions: its dynamic initializer 0x1429b4710 and its atexit
// destructor 0x142b5bb60.
SettingT<GameSettingCollection> sHolidayMerchantsFestival("sHolidayMerchantsFestival", "Merchant's Festival");
}   // namespace f4m_1429b4710

// @f4 0x1429b4770
namespace f4m_1429b4770 {
// src: PC_PDB_2019 0x1429b4770: sHolidayMidYearCelebration. One definition, two functions: its dynamic initializer 0x1429b4770 and its atexit
// destructor 0x142b5bba0.
SettingT<GameSettingCollection> sHolidayMidYearCelebration("sHolidayMidYearCelebration", "Mid Year Celebration");
}   // namespace f4m_1429b4770

// @f4 0x1429b47d0
namespace f4m_1429b47d0 {
// src: PC_PDB_2019 0x1429b47d0: sHolidayNewLifeFestival. One definition, two functions: its dynamic initializer 0x1429b47d0 and its atexit
// destructor 0x142b5bbe0.
SettingT<GameSettingCollection> sHolidayNewLifeFestival("sHolidayNewLifeFestival", "New Life Festival");
}   // namespace f4m_1429b47d0

// @f4 0x1429b4830
namespace f4m_1429b4830 {
// src: PC_PDB_2019 0x1429b4830: sHolidayNorthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4830 and its atexit
// destructor 0x142b5bc20.
SettingT<GameSettingCollection> sHolidayNorthWindsPrayer("sHolidayNorthWindsPrayer", "North Wind's Prayer");
}   // namespace f4m_1429b4830

// @f4 0x1429b4890
namespace f4m_1429b4890 {
// src: PC_PDB_2019 0x1429b4890: sHolidayOldLifeFestival. One definition, two functions: its dynamic initializer 0x1429b4890 and its atexit
// destructor 0x142b5bc60.
SettingT<GameSettingCollection> sHolidayOldLifeFestival("sHolidayOldLifeFestival", "Old Life Festival");
}   // namespace f4m_1429b4890

// @f4 0x1429b48f0
namespace f4m_1429b48f0 {
// src: PC_PDB_2019 0x1429b48f0: sHolidaySecondPlanting. One definition, two functions: its dynamic initializer 0x1429b48f0 and its atexit
// destructor 0x142b5bca0.
SettingT<GameSettingCollection> sHolidaySecondPlanting("sHolidaySecondPlanting", "Second Planting");
}   // namespace f4m_1429b48f0

// @f4 0x1429b4950
namespace f4m_1429b4950 {
// src: PC_PDB_2019 0x1429b4950: sHolidaySouthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4950 and its atexit
// destructor 0x142b5bce0.
SettingT<GameSettingCollection> sHolidaySouthWindsPrayer("sHolidaySouthWindsPrayer", "South Wind's Prayer");
}   // namespace f4m_1429b4950

// @f4 0x1429b49b0
namespace f4m_1429b49b0 {
// src: PC_PDB_2019 0x1429b49b0: sHolidaySunsRest. One definition, two functions: its dynamic initializer 0x1429b49b0 and its atexit
// destructor 0x142b5bd20.
SettingT<GameSettingCollection> sHolidaySunsRest("sHolidaySunsRest", "Sun's Rest");
}   // namespace f4m_1429b49b0

// @f4 0x1429b4a10
namespace f4m_1429b4a10 {
// src: PC_PDB_2019 0x1429b4a10: sHolidayTalesAndTallows. One definition, two functions: its dynamic initializer 0x1429b4a10 and its atexit
// destructor 0x142b5bd60.
SettingT<GameSettingCollection> sHolidayTalesAndTallows("sHolidayTalesAndTallows", "Tales and Tallows");
}   // namespace f4m_1429b4a10

// @f4 0x1429b4a70
namespace f4m_1429b4a70 {
// src: PC_PDB_2019 0x1429b4a70: sHolidayWarriorsFestival. One definition, two functions: its dynamic initializer 0x1429b4a70 and its atexit
// destructor 0x142b5bda0.
SettingT<GameSettingCollection> sHolidayWarriorsFestival("sHolidayWarriorsFestival", "Warrior's Festival");
}   // namespace f4m_1429b4a70

// @f4 0x1429b4ad0
namespace f4m_1429b4ad0 {
// src: PC_PDB_2019 0x1429b4ad0: sHolidayWitchesFestival. One definition, two functions: its dynamic initializer 0x1429b4ad0 and its atexit
// destructor 0x142b5bde0.
SettingT<GameSettingCollection> sHolidayWitchesFestival("sHolidayWitchesFestival", "Witches' Festival");
}   // namespace f4m_1429b4ad0

// @f4 0x1429b4b30
namespace f4m_1429b4b30 {
// src: PC_PDB_2019 0x1429b4b30: sMonthApril. One definition, two functions: its dynamic initializer 0x1429b4b30 and its atexit
// destructor 0x142b5be20.
SettingT<GameSettingCollection> sMonthApril("sMonthApril", "Rains Hand");
}   // namespace f4m_1429b4b30

// @f4 0x1429b4b90
namespace f4m_1429b4b90 {
// src: PC_PDB_2019 0x1429b4b90: sMonthAugust. One definition, two functions: its dynamic initializer 0x1429b4b90 and its atexit
// destructor 0x142b5be60.
SettingT<GameSettingCollection> sMonthAugust("sMonthAugust", "Last Seed");
}   // namespace f4m_1429b4b90

// @f4 0x1429b4bf0
namespace f4m_1429b4bf0 {
// src: PC_PDB_2019 0x1429b4bf0: sMonthDecember. One definition, two functions: its dynamic initializer 0x1429b4bf0 and its atexit
// destructor 0x142b5bea0.
SettingT<GameSettingCollection> sMonthDecember("sMonthDecember", "Evening Star");
}   // namespace f4m_1429b4bf0

// @f4 0x1429b4c50
namespace f4m_1429b4c50 {
// src: PC_PDB_2019 0x1429b4c50: sMonthFebruary. One definition, two functions: its dynamic initializer 0x1429b4c50 and its atexit
// destructor 0x142b5bee0.
SettingT<GameSettingCollection> sMonthFebruary("sMonthFebruary", "Sun's Dawn");
}   // namespace f4m_1429b4c50

// @f4 0x1429b4cb0
namespace f4m_1429b4cb0 {
// src: PC_PDB_2019 0x1429b4cb0: sMonthJanuary. One definition, two functions: its dynamic initializer 0x1429b4cb0 and its atexit
// destructor 0x142b5bf20.
SettingT<GameSettingCollection> sMonthJanuary("sMonthJanuary", "Morning Star");
}   // namespace f4m_1429b4cb0

// @f4 0x1429b4d10
namespace f4m_1429b4d10 {
// src: PC_PDB_2019 0x1429b4d10: sMonthJuly. One definition, two functions: its dynamic initializer 0x1429b4d10 and its atexit
// destructor 0x142b5bf60.
SettingT<GameSettingCollection> sMonthJuly("sMonthJuly", "Sun's Height");
}   // namespace f4m_1429b4d10

// @f4 0x1429b4d70
namespace f4m_1429b4d70 {
// src: PC_PDB_2019 0x1429b4d70: sMonthJune. One definition, two functions: its dynamic initializer 0x1429b4d70 and its atexit
// destructor 0x142b5bfa0.
SettingT<GameSettingCollection> sMonthJune("sMonthJune", "Mid Year");
}   // namespace f4m_1429b4d70

// @f4 0x1429b4dd0
namespace f4m_1429b4dd0 {
// src: PC_PDB_2019 0x1429b4dd0: sMonthMarch. One definition, two functions: its dynamic initializer 0x1429b4dd0 and its atexit
// destructor 0x142b5bfe0.
SettingT<GameSettingCollection> sMonthMarch("sMonthMarch", "First Seed");
}   // namespace f4m_1429b4dd0

// @f4 0x1429b4e30
namespace f4m_1429b4e30 {
// src: PC_PDB_2019 0x1429b4e30: sMonthMay. One definition, two functions: its dynamic initializer 0x1429b4e30 and its atexit
// destructor 0x142b5c020.
SettingT<GameSettingCollection> sMonthMay("sMonthMay", "Second Seed");
}   // namespace f4m_1429b4e30

// @f4 0x1429b4e90
namespace f4m_1429b4e90 {
// src: PC_PDB_2019 0x1429b4e90: sMonthNovember. One definition, two functions: its dynamic initializer 0x1429b4e90 and its atexit
// destructor 0x142b5c060.
SettingT<GameSettingCollection> sMonthNovember("sMonthNovember", "Sun's Dusk");
}   // namespace f4m_1429b4e90

// @f4 0x1429b4ef0
namespace f4m_1429b4ef0 {
// src: PC_PDB_2019 0x1429b4ef0: sMonthOctober. One definition, two functions: its dynamic initializer 0x1429b4ef0 and its atexit
// destructor 0x142b5c0a0.
SettingT<GameSettingCollection> sMonthOctober("sMonthOctober", "Frost Fall");
}   // namespace f4m_1429b4ef0

// @f4 0x1429b4f50
namespace f4m_1429b4f50 {
// src: PC_PDB_2019 0x1429b4f50: sMonthSeptember. One definition, two functions: its dynamic initializer 0x1429b4f50 and its atexit
// destructor 0x142b5c0e0.
SettingT<GameSettingCollection> sMonthSeptember("sMonthSeptember", "Heart Fire");
}   // namespace f4m_1429b4f50

// @f4 0x1429b4fb0
namespace f4m_1429b4fb0 {
// src: PC_PDB_2019 0x1429b4fb0: sSeasonFall. One definition, two functions: its dynamic initializer 0x1429b4fb0 and its atexit
// destructor 0x142b5c120.
SettingT<GameSettingCollection> sSeasonFall("sSeasonFall", "Fall");
}   // namespace f4m_1429b4fb0
