// src/f4staging/f4blk_140d10000_d_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <math.h>
#include "TESForm.h"
#include "Setting.h"

// @f4 0x140d1d850
namespace f4m_140d1d850 {
class BSTEventSource_140d1e620;
class BSTEventSource_140d1e6f0;
class Calendar;
BSTEventSource_140d1e620 * GetEventSource_140d1e620();
BSTEventSource_140d1e6f0 * GetEventSource_140d1e6f0();
class Calendar {
public:
    void Update(float afSeconds);
};

uint16_t FUN_1401ce7c0(int);

void FUN_140d1f220(uint8_t *, uint8_t *);
void FUN_140d1f520(uint8_t *, uint8_t *);

// src: PC_PDB_2019 0x140d1d850
void Calendar::Update(float afSeconds)
{
    uint8_t *self = (uint8_t *)this;
    float v1;
    uint16_t v2;
    uint8_t *this_00;
    uint8_t *this_01;
    float v3;
    float v4;
    float v5;
    uint32_t home_10;

    v3 = afSeconds * *(float *)(*(int64_t *)(self + 0x30) + 0x30) * 0.00027777778f + *(float *)(*(int64_t *)(self + 0x20) + 0x30);
    if (v3 > 24.0f) {
        v4 = *(float *)(*(int64_t *)(self + 0x18) + 0x30);
        v5 = *(float *)(*(int64_t *)(self + 0x10) + 0x30);
        v1 = *(float *)(*(int64_t *)(self + 8) + 0x30);
        v2 = FUN_1401ce7c0((int)(char)(int)v5);
        do {
            v3 = v3 + -24.0f;
            v4 = v4 + 1.0f;
        } while (24.0f < v3);
        if (v4 > (float)v2) {
            v5 = v5 + 1.0f;
            v4 = v4 - (float)v2;
            if (v5 >= 13.0f) {
                v5 = v5 + -12.0f;
                *(float *)(*(int64_t *)(self + 8) + 0x30) = v1 + 1.0f;
            }
            *(float *)(*(int64_t *)(self + 0x10) + 0x30) = v5;
        }
        home_10 = 1;
        *(float *)(*(int64_t *)(self + 0x18) + 0x30) = v4;
        *(int *)(self + 0x38) = *(int *)(self + 0x38) + 1;
        this_00 = ((uint8_t *)(GetEventSource_140d1e620()));
        FUN_140d1f220((uint8_t *)this_00,(uint8_t *)&home_10);
        *(float *)(self + 0x3c) = *(float *)(self + 0x3c) + 1.0f;
    }
    *(float *)(*(int64_t *)(self + 0x28) + 0x30) = v3 * 0.041666668f + *(float *)(self + 0x3c);
    *(float *)(*(int64_t *)(self + 0x20) + 0x30) = v3;
    this_01 = ((uint8_t *)(GetEventSource_140d1e6f0()));
    FUN_140d1f520((uint8_t *)this_01,(uint8_t *)&home_10);
    return;
}
}   // namespace f4m_140d1d850

// @f4 0x140d1db40
namespace f4m_140d1db40 {
// src: PC_PDB_2019 0x140d1db40
struct GlobalVar { char pad[0x30]; float value; };
class Calendar {
    char pad[0x28];
    GlobalVar* pDaysPassed;
public:
    unsigned int GetHoursPassed() const;
};
unsigned int Calendar::GetHoursPassed() const
{
    float days = pDaysPassed ? pDaysPassed->value : 1.0f;
    return (unsigned int)floorf(days * 24.0f);
}
}   // namespace f4m_140d1db40

// @f4 0x140d1dca0
namespace f4m_140d1dca0 {
struct BSStringT {
    char* pString;             // +0x00
    uint16_t sLen;             // +0x08
    uint16_t sMaxLen;          // +0x0a
};

class TESGlobal : public TESForm {
public:
    BSStringT sFormula;        // +0x20
    float value;               // +0x30
};

class Calendar {
public:
    uint8_t unk00;                // +0x0 (BSTSingletonSDM base state)
    TESGlobal* pGameYear;         // +0x8
    TESGlobal* pGameMonth;        // +0x10
    TESGlobal* pGameDay;          // +0x18
    TESGlobal* pGameHour;         // +0x20
    TESGlobal* pGameDaysPassed;   // +0x28
    TESGlobal* pTimeScale;        // +0x30
    uint32_t iMidnightsPassed;    // +0x38
    float fRawDaysPassed;         // +0x3c

    float GetHour() const { return pGameHour ? pGameHour->value : 12.0f; }
    float GetDay() const { return pGameDay ? pGameDay->value : 17.0f; }
    unsigned int GetYear() const { return pGameYear ? (unsigned int)pGameYear->value : 77; }
    void GetTimeDateString(char* apDest, unsigned int auiMax, bool) const;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern SettingT<GameSettingCollection> sTimeAM;
extern SettingT<GameSettingCollection> sTimePM;

// src: PC_PDB_2019 0x140d1dca0
void Calendar::GetTimeDateString(char* apDest, unsigned int auiMax, bool) const
{
    float fHour = GetHour();
    unsigned char ucHour = (unsigned char)floorf(fHour);
    unsigned char ucMinutes = (unsigned char)floorf((fHour - ucHour) * 60.0f);
    char cDay = (char)GetDay();
    unsigned char ucHour12 = ucHour % 12;
    if (!ucHour12)
        ucHour12 = 12;
    const char* pSuffix = fHour < 12.0f ? sTimeAM.uValue.str : sTimePM.uValue.str;
    FormatTextBuffer(apDest, auiMax, "%d.%02d.2%u    %u:%02u%s", (char)pGameMonth->value, cDay, GetYear(),
        ucHour12, ucMinutes, pSuffix);
}
}   // namespace f4m_140d1dca0

// @f4 0x140d1de20
namespace f4m_140d1de20 {
struct Setting_140d1de20
{
    char pad00[8];
    float value;            // 0x08
};

struct Range_140d1de20
{
    void* name;                     // 0x00
    Setting_140d1de20* start;       // 0x08
    Setting_140d1de20* end;         // 0x10
};

extern Range_140d1de20 DAT_1436da910[7];
extern Setting_140d1de20* DAT_1436da918;
extern Setting_140d1de20* DAT_1436da950;

bool FUN_140d1de20(int index, float value)
{
    if (index >= 0)
    {
        float start = 0.0f;
        float end = 0.0f;
        if (index < 7)
        {
            start = DAT_1436da910[index].start->value;
            end = DAT_1436da910[index].end->value;
        }
        else if (index == 8)
        {
            start = DAT_1436da918->value;
            end = DAT_1436da950->value;
        }
        else if (index == 9)
        {
            start = DAT_1436da950->value;
            end = DAT_1436da918->value;
        }
        if (end > start)
        {
            if (value >= start && !(value >= end))
                return true;
            return false;
        }
        if (value >= start || value < end)
            return true;
        return false;
    }
    return false;
}
}   // namespace f4m_140d1de20

// @f4 0x140d1dff0
namespace f4m_140d1dff0 {
class BSString;
struct FormatToken {
  const char *name;
};
struct PackedDate {
  unsigned value;
};
struct SettingString {
  void *methods;
  const char *value;
};
struct DayPart {
  SettingString *label;
  void *startHour;
  void *endHour;
};
extern int FormatBSString(BSString *, const char *, ...);
extern void FUN_140044040(BSString *, const char *, unsigned);
extern void FUN_1401ce2e0(PackedDate *);
extern void FUN_1401ce3a0(PackedDate *);
extern void FUN_140d1deb0(PackedDate *, float);
extern unsigned short FUN_1401ce440(PackedDate *);
extern int FUN_1401ce460(PackedDate *);
extern unsigned short FUN_1401ce3c0(PackedDate *);
extern unsigned short FUN_1401ce470(PackedDate *);
extern int FUN_140d1e7c0(float);
extern const char *DAT_1436da9c0, *DAT_1436da9d8, *DAT_1436daa50,
    *DAT_1436daa68;
extern SettingString *DAT_1436da838[7];
extern SettingString *DAT_1436da7d0[13];
extern DayPart DAT_1436da910[7];
extern const char *DAT_145a73be8;
extern const char *DAT_145a73bf0;
extern const char *DAT_145a73c00;
extern const char *DAT_145a73be0;
extern const char *DAT_145a73bf8;
extern const char *DAT_145a73c08;
extern const char *DAT_145a73c10;
extern const char *DAT_145a73c20;
extern const char *DAT_145a73c18;
extern const char *DAT_145a73c28;
extern const char *DAT_145a73c30;

// Formats a calendar value or elapsed duration for the requested display token.
void FUN_140d1dff0(const FormatToken &token, float days, BSString *out) {
  if (token.name == DAT_145a73be8) {
    PackedDate date;
    FUN_1401ce2e0(&date);
    FUN_140d1deb0(&date, days);
    FormatBSString(out, "%u", unsigned(FUN_1401ce440(&date)));
    FUN_1401ce3a0(&date);
  } else if (token.name == DAT_145a73bf0) {
    PackedDate date;
    FUN_1401ce2e0(&date);
    FUN_140d1deb0(&date, days);
    FormatBSString(out, "%i", FUN_1401ce460(&date));
    FUN_1401ce3a0(&date);
  } else if (token.name == DAT_145a73c00) {
    PackedDate date;
    FUN_1401ce2e0(&date);
    FUN_140d1deb0(&date, days);
    FormatBSString(out, "%u", unsigned(FUN_1401ce3c0(&date)));
    FUN_1401ce3a0(&date);
  } else if (token.name == DAT_145a73be0) {
    PackedDate date;
    FUN_1401ce2e0(&date);
    FUN_140d1deb0(&date, days);
    unsigned short day = FUN_1401ce470(&date);
    if (day < 7)
      FUN_140044040(out, DAT_1436da838[day]->value, 0);
    FUN_1401ce3a0(&date);
  } else if (token.name == DAT_145a73bf8) {
    PackedDate date;
    FUN_1401ce2e0(&date);
    FUN_140d1deb0(&date, days);
    unsigned short month = static_cast<unsigned short>(FUN_1401ce460(&date));
    if (month >= 1 && month <= 12)
      FUN_140044040(out, DAT_1436da7d0[month]->value, 0);
    FUN_1401ce3a0(&date);
  } else if (token.name == DAT_145a73c08) {
    int hour = static_cast<int>(fmodf(days, 1.f) * 24.f);
    FormatBSString(out, "%i", hour);
  } else if (token.name == DAT_145a73c10) {
    int hour = static_cast<int>(fmodf(days, 1.f) * 24.f);
    if (hour > 12)
      hour -= 12;
    if (hour == 0)
      hour = 12;
    FormatBSString(out, "%i", hour);
  } else if (token.name == DAT_145a73c20) {
    float hours = fmodf(days, 1.f) * 24.f;
    FormatBSString(out, "%02i", static_cast<int>(fmodf(hours, 1.f) * 60.f));
  } else if (token.name == DAT_145a73c18) {
    int hour = static_cast<int>(fmodf(days, 1.f) * 24.f);
    if (hour < 12)
      FUN_140044040(out, DAT_1436da9c0, 0);
    else
      FUN_140044040(out, DAT_1436da9d8, 0);
  } else if (token.name == DAT_145a73c28) {
    int period = FUN_140d1e7c0(fmodf(days, 1.f) * 24.f);
    if (period != -1)
      FUN_140044040(out, DAT_1436da910[period].label->value, 0);
  } else if (token.name == DAT_145a73c30) {
    if (days <= 0.f)
      FormatBSString(out, "0 %s", DAT_1436daa68);
    else if (days >= 1.f)
      FormatBSString(out, "%.1f %s", double(days), DAT_1436daa50);
    else
      FormatBSString(out, "%.0f %s", double(days * 60.f), DAT_1436daa68);
  }
}
}   // namespace f4m_140d1dff0
