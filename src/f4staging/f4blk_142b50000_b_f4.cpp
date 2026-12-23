// src/f4staging/f4blk_142b50000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b5b340
namespace f4m_142b5b340 {
// src: PC_PDB_2019 0x1429b3910: bBloodSplatterEnabled. One definition, two functions: its dynamic initializer 0x1429b3910 and its atexit
// destructor 0x142b5b340.
SettingT<INISettingCollection> bBloodSplatterEnabled("bBloodSplatterEnabled:ScreenSplatter", true);
}   // namespace f4m_142b5b340

// @f4 0x142b5b380
namespace f4m_142b5b380 {
class NiTexture;
template <class T> class NiPointer { public: T* m_pObject; };

namespace BSTextureDB { struct DBTraits {}; }

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> TexEntry;

namespace BSResource {
    template <> class EntryDB<BSTextureDB::DBTraits> {
    public:
        uint8_t unk000[0x22700];
        EntryQueue<TexEntry> aQueues[64];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSTextureDB::DBTraits>* DAT_1458d0800;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            TexEntry* pEnt = pEntry;
            if (pEnt) {
                EntryDB<BSTextureDB::DBTraits>* pDB = DAT_1458d0800;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)pEnt)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 63;
                    pDB->aQueues[ruiPrev & 63].Push(pEnt);
                }
            }
        }
    };
}

class ScreenSplatterTextureManager {
public:
    BSResource::RHandleType<TexEntry, BSResource::EntryDB<BSTextureDB::DBTraits> > Handles[3];
};

extern ScreenSplatterTextureManager DAT_1458defa0;

// Q14: the compiler-generated atexit destructor of QInstance's static instance, written by hand.
// src: PC_PDB_2019 0x142b5b380
void FUN_142b5b380()
{
    DAT_1458defa0.~ScreenSplatterTextureManager();
}
}   // namespace f4m_142b5b380

// @f4 0x142b5b4a0
namespace f4m_142b5b4a0 {
// src: PC_PDB_2019 0x1429b3c10: fTimeSpanAfternoonEnd. One definition, two functions: its dynamic initializer 0x1429b3c10 and its atexit
// destructor 0x142b5b4a0.
SettingT<GameSettingCollection> fTimeSpanAfternoonEnd("fTimeSpanAfternoonEnd", 16.0f);
}   // namespace f4m_142b5b4a0

// @f4 0x142b5b4e0
namespace f4m_142b5b4e0 {
// src: PC_PDB_2019 0x1429b3c80: fTimeSpanAfternoonStart. One definition, two functions: its dynamic initializer 0x1429b3c80 and its atexit
// destructor 0x142b5b4e0.
SettingT<GameSettingCollection> fTimeSpanAfternoonStart("fTimeSpanAfternoonStart", 12.0f);
}   // namespace f4m_142b5b4e0

// @f4 0x142b5b520
namespace f4m_142b5b520 {
// src: PC_PDB_2019 0x1429b3cf0: fTimeSpanEveningEnd. One definition, two functions: its dynamic initializer 0x1429b3cf0 and its atexit
// destructor 0x142b5b520.
SettingT<GameSettingCollection> fTimeSpanEveningEnd("fTimeSpanEveningEnd", 18.5f);
}   // namespace f4m_142b5b520

// @f4 0x142b5b560
namespace f4m_142b5b560 {
// src: PC_PDB_2019 0x1429b3d60: fTimeSpanEveningStart. One definition, two functions: its dynamic initializer 0x1429b3d60 and its atexit
// destructor 0x142b5b560.
SettingT<GameSettingCollection> fTimeSpanEveningStart("fTimeSpanEveningStart", 16.0f);
}   // namespace f4m_142b5b560

// @f4 0x142b5b5a0
namespace f4m_142b5b5a0 {
// src: PC_PDB_2019 0x1429b3dd0: fTimeSpanMidnightEnd. One definition, two functions: its dynamic initializer 0x1429b3dd0 and its atexit
// destructor 0x142b5b5a0.
SettingT<GameSettingCollection> fTimeSpanMidnightEnd("fTimeSpanMidnightEnd", 6.0f);
}   // namespace f4m_142b5b5a0

// @f4 0x142b5b5e0
namespace f4m_142b5b5e0 {
// src: PC_PDB_2019 0x1429b3e40: fTimeSpanMidnightStart. One definition, two functions: its dynamic initializer 0x1429b3e40 and its atexit
// destructor 0x142b5b5e0.
SettingT<GameSettingCollection> fTimeSpanMidnightStart("fTimeSpanMidnightStart", 0.0f);
}   // namespace f4m_142b5b5e0

// @f4 0x142b5b620
namespace f4m_142b5b620 {
// src: PC_PDB_2019 0x1429b3eb0: fTimeSpanMorningEnd. One definition, two functions: its dynamic initializer 0x1429b3eb0 and its atexit
// destructor 0x142b5b620.
SettingT<GameSettingCollection> fTimeSpanMorningEnd("fTimeSpanMorningEnd", 12.0f);
}   // namespace f4m_142b5b620

// @f4 0x142b5b660
namespace f4m_142b5b660 {
// src: PC_PDB_2019 0x1429b3f20: fTimeSpanMorningStart. One definition, two functions: its dynamic initializer 0x1429b3f20 and its atexit
// destructor 0x142b5b660.
SettingT<GameSettingCollection> fTimeSpanMorningStart("fTimeSpanMorningStart", 9.0f);
}   // namespace f4m_142b5b660

// @f4 0x142b5b6a0
namespace f4m_142b5b6a0 {
// src: PC_PDB_2019 0x1429b3f90: fTimeSpanNightEnd. One definition, two functions: its dynamic initializer 0x1429b3f90 and its atexit
// destructor 0x142b5b6a0.
SettingT<GameSettingCollection> fTimeSpanNightEnd("fTimeSpanNightEnd", 0.0f);
}   // namespace f4m_142b5b6a0

// @f4 0x142b5b6e0
namespace f4m_142b5b6e0 {
// src: PC_PDB_2019 0x1429b4000: fTimeSpanNightStart. One definition, two functions: its dynamic initializer 0x1429b4000 and its atexit
// destructor 0x142b5b6e0.
SettingT<GameSettingCollection> fTimeSpanNightStart("fTimeSpanNightStart", 21.0f);
}   // namespace f4m_142b5b6e0

// @f4 0x142b5b720
namespace f4m_142b5b720 {
// src: PC_PDB_2019 0x1429b4070: fTimeSpanSunriseEnd. One definition, two functions: its dynamic initializer 0x1429b4070 and its atexit
// destructor 0x142b5b720.
SettingT<GameSettingCollection> fTimeSpanSunriseEnd("fTimeSpanSunriseEnd", 9.0f);
}   // namespace f4m_142b5b720

// @f4 0x142b5b760
namespace f4m_142b5b760 {
// src: PC_PDB_2019 0x1429b40e0: fTimeSpanSunriseStart. One definition, two functions: its dynamic initializer 0x1429b40e0 and its atexit
// destructor 0x142b5b760.
SettingT<GameSettingCollection> fTimeSpanSunriseStart("fTimeSpanSunriseStart", 6.0f);
}   // namespace f4m_142b5b760

// @f4 0x142b5b7a0
namespace f4m_142b5b7a0 {
// src: PC_PDB_2019 0x1429b4150: fTimeSpanSunsetEnd. One definition, two functions: its dynamic initializer 0x1429b4150 and its atexit
// destructor 0x142b5b7a0.
SettingT<GameSettingCollection> fTimeSpanSunsetEnd("fTimeSpanSunsetEnd", 21.0f);
}   // namespace f4m_142b5b7a0

// @f4 0x142b5b7e0
namespace f4m_142b5b7e0 {
// src: PC_PDB_2019 0x1429b41c0: fTimeSpanSunsetStart. One definition, two functions: its dynamic initializer 0x1429b41c0 and its atexit
// destructor 0x142b5b7e0.
SettingT<GameSettingCollection> fTimeSpanSunsetStart("fTimeSpanSunsetStart", 18.0f);
}   // namespace f4m_142b5b7e0

// @f4 0x142b5b820
namespace f4m_142b5b820 {
// src: PC_PDB_2019 0x1429b4230: sDayFriday. One definition, two functions: its dynamic initializer 0x1429b4230 and its atexit
// destructor 0x142b5b820.
SettingT<GameSettingCollection> sDayFriday("sDayFriday", "Fredas");
}   // namespace f4m_142b5b820

// @f4 0x142b5b860
namespace f4m_142b5b860 {
// src: PC_PDB_2019 0x1429b4290: sDayMonday. One definition, two functions: its dynamic initializer 0x1429b4290 and its atexit
// destructor 0x142b5b860.
SettingT<GameSettingCollection> sDayMonday("sDayMonday", "Morndas");
}   // namespace f4m_142b5b860

// @f4 0x142b5b8a0
namespace f4m_142b5b8a0 {
// src: PC_PDB_2019 0x1429b42f0: sDaySaturday. One definition, two functions: its dynamic initializer 0x1429b42f0 and its atexit
// destructor 0x142b5b8a0.
SettingT<GameSettingCollection> sDaySaturday("sDaySaturday", "Loredas");
}   // namespace f4m_142b5b8a0

// @f4 0x142b5b8e0
namespace f4m_142b5b8e0 {
// src: PC_PDB_2019 0x1429b4350: sDaySunday. One definition, two functions: its dynamic initializer 0x1429b4350 and its atexit
// destructor 0x142b5b8e0.
SettingT<GameSettingCollection> sDaySunday("sDaySunday", "Sundas");
}   // namespace f4m_142b5b8e0

// @f4 0x142b5b920
namespace f4m_142b5b920 {
// src: PC_PDB_2019 0x1429b43b0: sDayThursday. One definition, two functions: its dynamic initializer 0x1429b43b0 and its atexit
// destructor 0x142b5b920.
SettingT<GameSettingCollection> sDayThursday("sDayThursday", "Turdas");
}   // namespace f4m_142b5b920

// @f4 0x142b5b960
namespace f4m_142b5b960 {
// src: PC_PDB_2019 0x1429b4410: sDayTuesday. One definition, two functions: its dynamic initializer 0x1429b4410 and its atexit
// destructor 0x142b5b960.
SettingT<GameSettingCollection> sDayTuesday("sDayTuesday", "Tirdas");
}   // namespace f4m_142b5b960

// @f4 0x142b5b9a0
namespace f4m_142b5b9a0 {
// src: PC_PDB_2019 0x1429b4470: sDayWednesday. One definition, two functions: its dynamic initializer 0x1429b4470 and its atexit
// destructor 0x142b5b9a0.
SettingT<GameSettingCollection> sDayWednesday("sDayWednesday", "Middas");
}   // namespace f4m_142b5b9a0

// @f4 0x142b5b9e0
namespace f4m_142b5b9e0 {
// src: PC_PDB_2019 0x1429b44d0: sDefaultOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b44d0 and its atexit
// destructor 0x142b5b9e0.
SettingT<GameSettingCollection> sDefaultOrdSuffix("sDefaultOrdSuffix", "th");
}   // namespace f4m_142b5b9e0

// @f4 0x142b5ba20
namespace f4m_142b5ba20 {
// src: PC_PDB_2019 0x1429b4530: sFirstOrdSuffix. One definition, two functions: its dynamic initializer 0x1429b4530 and its atexit
// destructor 0x142b5ba20.
SettingT<GameSettingCollection> sFirstOrdSuffix("sFirstOrdSuffix", "st");
}   // namespace f4m_142b5ba20

// @f4 0x142b5ba60
namespace f4m_142b5ba60 {
// src: PC_PDB_2019 0x1429b4590: sHolidayEmperorsBirthday. One definition, two functions: its dynamic initializer 0x1429b4590 and its atexit
// destructor 0x142b5ba60.
SettingT<GameSettingCollection> sHolidayEmperorsBirthday("sHolidayEmperorsBirthday", "Emperor's Birthday");
}   // namespace f4m_142b5ba60

// @f4 0x142b5baa0
namespace f4m_142b5baa0 {
// src: PC_PDB_2019 0x1429b45f0: sHolidayFirstPlanting. One definition, two functions: its dynamic initializer 0x1429b45f0 and its atexit
// destructor 0x142b5baa0.
SettingT<GameSettingCollection> sHolidayFirstPlanting("sHolidayFirstPlanting", "First Planting");
}   // namespace f4m_142b5baa0

// @f4 0x142b5bae0
namespace f4m_142b5bae0 {
// src: PC_PDB_2019 0x1429b4650: sHolidayHarvestsEnd. One definition, two functions: its dynamic initializer 0x1429b4650 and its atexit
// destructor 0x142b5bae0.
SettingT<GameSettingCollection> sHolidayHarvestsEnd("sHolidayHarvestsEnd", "Harvest's End");
}   // namespace f4m_142b5bae0

// @f4 0x142b5bb20
namespace f4m_142b5bb20 {
// src: PC_PDB_2019 0x1429b46b0: sHolidayJestersDay. One definition, two functions: its dynamic initializer 0x1429b46b0 and its atexit
// destructor 0x142b5bb20.
SettingT<GameSettingCollection> sHolidayJestersDay("sHolidayJestersDay", "Jester's Day");
}   // namespace f4m_142b5bb20

// @f4 0x142b5bb60
namespace f4m_142b5bb60 {
// src: PC_PDB_2019 0x1429b4710: sHolidayMerchantsFestival. One definition, two functions: its dynamic initializer 0x1429b4710 and its atexit
// destructor 0x142b5bb60.
SettingT<GameSettingCollection> sHolidayMerchantsFestival("sHolidayMerchantsFestival", "Merchant's Festival");
}   // namespace f4m_142b5bb60

// @f4 0x142b5bba0
namespace f4m_142b5bba0 {
// src: PC_PDB_2019 0x1429b4770: sHolidayMidYearCelebration. One definition, two functions: its dynamic initializer 0x1429b4770 and its atexit
// destructor 0x142b5bba0.
SettingT<GameSettingCollection> sHolidayMidYearCelebration("sHolidayMidYearCelebration", "Mid Year Celebration");
}   // namespace f4m_142b5bba0

// @f4 0x142b5bbe0
namespace f4m_142b5bbe0 {
// src: PC_PDB_2019 0x1429b47d0: sHolidayNewLifeFestival. One definition, two functions: its dynamic initializer 0x1429b47d0 and its atexit
// destructor 0x142b5bbe0.
SettingT<GameSettingCollection> sHolidayNewLifeFestival("sHolidayNewLifeFestival", "New Life Festival");
}   // namespace f4m_142b5bbe0

// @f4 0x142b5bc20
namespace f4m_142b5bc20 {
// src: PC_PDB_2019 0x1429b4830: sHolidayNorthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4830 and its atexit
// destructor 0x142b5bc20.
SettingT<GameSettingCollection> sHolidayNorthWindsPrayer("sHolidayNorthWindsPrayer", "North Wind's Prayer");
}   // namespace f4m_142b5bc20

// @f4 0x142b5bc60
namespace f4m_142b5bc60 {
// src: PC_PDB_2019 0x1429b4890: sHolidayOldLifeFestival. One definition, two functions: its dynamic initializer 0x1429b4890 and its atexit
// destructor 0x142b5bc60.
SettingT<GameSettingCollection> sHolidayOldLifeFestival("sHolidayOldLifeFestival", "Old Life Festival");
}   // namespace f4m_142b5bc60

// @f4 0x142b5bca0
namespace f4m_142b5bca0 {
// src: PC_PDB_2019 0x1429b48f0: sHolidaySecondPlanting. One definition, two functions: its dynamic initializer 0x1429b48f0 and its atexit
// destructor 0x142b5bca0.
SettingT<GameSettingCollection> sHolidaySecondPlanting("sHolidaySecondPlanting", "Second Planting");
}   // namespace f4m_142b5bca0

// @f4 0x142b5bce0
namespace f4m_142b5bce0 {
// src: PC_PDB_2019 0x1429b4950: sHolidaySouthWindsPrayer. One definition, two functions: its dynamic initializer 0x1429b4950 and its atexit
// destructor 0x142b5bce0.
SettingT<GameSettingCollection> sHolidaySouthWindsPrayer("sHolidaySouthWindsPrayer", "South Wind's Prayer");
}   // namespace f4m_142b5bce0

// @f4 0x142b5bd20
namespace f4m_142b5bd20 {
// src: PC_PDB_2019 0x1429b49b0: sHolidaySunsRest. One definition, two functions: its dynamic initializer 0x1429b49b0 and its atexit
// destructor 0x142b5bd20.
SettingT<GameSettingCollection> sHolidaySunsRest("sHolidaySunsRest", "Sun's Rest");
}   // namespace f4m_142b5bd20

// @f4 0x142b5bd60
namespace f4m_142b5bd60 {
// src: PC_PDB_2019 0x1429b4a10: sHolidayTalesAndTallows. One definition, two functions: its dynamic initializer 0x1429b4a10 and its atexit
// destructor 0x142b5bd60.
SettingT<GameSettingCollection> sHolidayTalesAndTallows("sHolidayTalesAndTallows", "Tales and Tallows");
}   // namespace f4m_142b5bd60

// @f4 0x142b5bda0
namespace f4m_142b5bda0 {
// src: PC_PDB_2019 0x1429b4a70: sHolidayWarriorsFestival. One definition, two functions: its dynamic initializer 0x1429b4a70 and its atexit
// destructor 0x142b5bda0.
SettingT<GameSettingCollection> sHolidayWarriorsFestival("sHolidayWarriorsFestival", "Warrior's Festival");
}   // namespace f4m_142b5bda0

// @f4 0x142b5bde0
namespace f4m_142b5bde0 {
// src: PC_PDB_2019 0x1429b4ad0: sHolidayWitchesFestival. One definition, two functions: its dynamic initializer 0x1429b4ad0 and its atexit
// destructor 0x142b5bde0.
SettingT<GameSettingCollection> sHolidayWitchesFestival("sHolidayWitchesFestival", "Witches' Festival");
}   // namespace f4m_142b5bde0

// @f4 0x142b5be20
namespace f4m_142b5be20 {
// src: PC_PDB_2019 0x1429b4b30: sMonthApril. One definition, two functions: its dynamic initializer 0x1429b4b30 and its atexit
// destructor 0x142b5be20.
SettingT<GameSettingCollection> sMonthApril("sMonthApril", "Rains Hand");
}   // namespace f4m_142b5be20

// @f4 0x142b5be60
namespace f4m_142b5be60 {
// src: PC_PDB_2019 0x1429b4b90: sMonthAugust. One definition, two functions: its dynamic initializer 0x1429b4b90 and its atexit
// destructor 0x142b5be60.
SettingT<GameSettingCollection> sMonthAugust("sMonthAugust", "Last Seed");
}   // namespace f4m_142b5be60

// @f4 0x142b5bea0
namespace f4m_142b5bea0 {
// src: PC_PDB_2019 0x1429b4bf0: sMonthDecember. One definition, two functions: its dynamic initializer 0x1429b4bf0 and its atexit
// destructor 0x142b5bea0.
SettingT<GameSettingCollection> sMonthDecember("sMonthDecember", "Evening Star");
}   // namespace f4m_142b5bea0

// @f4 0x142b5bee0
namespace f4m_142b5bee0 {
// src: PC_PDB_2019 0x1429b4c50: sMonthFebruary. One definition, two functions: its dynamic initializer 0x1429b4c50 and its atexit
// destructor 0x142b5bee0.
SettingT<GameSettingCollection> sMonthFebruary("sMonthFebruary", "Sun's Dawn");
}   // namespace f4m_142b5bee0

// @f4 0x142b5bf20
namespace f4m_142b5bf20 {
// src: PC_PDB_2019 0x1429b4cb0: sMonthJanuary. One definition, two functions: its dynamic initializer 0x1429b4cb0 and its atexit
// destructor 0x142b5bf20.
SettingT<GameSettingCollection> sMonthJanuary("sMonthJanuary", "Morning Star");
}   // namespace f4m_142b5bf20

// @f4 0x142b5bf60
namespace f4m_142b5bf60 {
// src: PC_PDB_2019 0x1429b4d10: sMonthJuly. One definition, two functions: its dynamic initializer 0x1429b4d10 and its atexit
// destructor 0x142b5bf60.
SettingT<GameSettingCollection> sMonthJuly("sMonthJuly", "Sun's Height");
}   // namespace f4m_142b5bf60

// @f4 0x142b5bfa0
namespace f4m_142b5bfa0 {
// src: PC_PDB_2019 0x1429b4d70: sMonthJune. One definition, two functions: its dynamic initializer 0x1429b4d70 and its atexit
// destructor 0x142b5bfa0.
SettingT<GameSettingCollection> sMonthJune("sMonthJune", "Mid Year");
}   // namespace f4m_142b5bfa0

// @f4 0x142b5bfe0
namespace f4m_142b5bfe0 {
// src: PC_PDB_2019 0x1429b4dd0: sMonthMarch. One definition, two functions: its dynamic initializer 0x1429b4dd0 and its atexit
// destructor 0x142b5bfe0.
SettingT<GameSettingCollection> sMonthMarch("sMonthMarch", "First Seed");
}   // namespace f4m_142b5bfe0
