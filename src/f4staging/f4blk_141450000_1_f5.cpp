// src/f4staging/f4blk_141450000_1_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x141451d10
namespace f4m_141451d10 {
// src: PC_PDB_2019 (BSFixedString)
class BSFixedString
{
public:
    BSFixedString(const char* apString);

    void* pData;
};

enum CALENDAR_MONTH
{
    CM_JANUARY = 0
};

// src: PC_PDB_2019 (Date)
class Date
{
public:
    Date();
    ~Date();
    unsigned short GetYear() const;
    unsigned short GetDay() const;
    CALENDAR_MONTH GetMonth() const;

    unsigned int uiData;
};

// src: PC_PDB_2019 (Calendar)
class Calendar
{
public:
    static void GetDateFromDaysPassed(Date& arDate, float afDaysPassed);
    static float GetHourFromDaysPassed(float afDaysPassed);
    static float GetMinutesFromDaysPassed(float afDaysPassed);
};

int FormatTextBuffer(char* apBuffer, size_t auiBufferSize, const char* apFormat, ...);

namespace BSScript
{
class IVirtualMachine;
} // namespace BSScript

// GameScript::`anonymous namespace'::st_Utility_GameTimeToString
// src: PC_PDB_2019 0x141451d10
BSFixedString FUN_141451d10(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, void*, float arg1)
{
    Date kdate;
    Calendar::GetDateFromDaysPassed(kdate, arg1);
    float fHour = Calendar::GetHourFromDaysPassed(arg1);
    float fMinutes = Calendar::GetMinutesFromDaysPassed(arg1);
    char sbuffer[120] = {0};
    FormatTextBuffer(sbuffer, sizeof(sbuffer), "%02u/%02hu/%04hu %02u:%02u", kdate.GetMonth(), kdate.GetDay(), kdate.GetYear(), (unsigned int)floorf(fHour), (unsigned int)floorf(fMinutes));
    return BSFixedString(sbuffer);
}
}   // namespace f4m_141451d10
