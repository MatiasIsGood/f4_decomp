// src/f4staging/f4blk_140650000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <algorithm>

// @f4 0x140656270
namespace f4m_140656270 {
// src: PC_PDB_2019 0x140656270
// Shared/Sky/Sky.cpp

class TESClimate;
class TESWeather;

class Sky
{
public:
    float GetCurrentWeatherDuration() const;

    uint8_t unk00[0x40];          // 0x00
    TESClimate* pCurrentClimate;  // 0x40
    TESWeather* pCurrentWeather;  // 0x48
};

class TESClimate
{
public:
    uint8_t unk00[0x84];  // 0x00
    uint8_t unk84;        // 0x84
};

class TESWeather
{
public:
    uint8_t unk00[0xFB0];  // 0x00
    float unkFB0;          // 0xFB0
};

extern const float DAT_143719008;  // 23.0f
extern const float DAT_143718ff0;  // 1.0f
extern const float DAT_142c5b73c;  // 1/255

float Sky::GetCurrentWeatherDuration() const
{
    float fResult = 0.1f;
    if (pCurrentClimate && pCurrentWeather)
    {
        float fWeatherPct = (float)pCurrentClimate->unk84 * pCurrentWeather->unkFB0;
        if (fWeatherPct > 255.0f)
            fWeatherPct = 255.0f;
        else if (fWeatherPct < 0.0f)
            fWeatherPct = 0.0f;

        fResult = (DAT_143719008 - DAT_143718ff0) * (255.0f - fWeatherPct) * DAT_142c5b73c + DAT_143718ff0;
    }

    if (fResult < 0.1f)
        return 0.1f;
    return fResult;
}
}   // namespace f4m_140656270

// @f4 0x140656300
namespace f4m_140656300 {
// Hours in a day.
extern const float DAT_142cb8f90;

// Start and end hour of a daily window.
struct HourWindow {
    float startHour;   // 0x00
    float endHour;     // 0x04
};

struct ScheduledObject {
    const HourWindow& GetWindow() const { return *reinterpret_cast<const HourWindow*>(reinterpret_cast<const uint8_t*>(this) + 0x358); }

    float FUN_140656300() const;
};

// Hours from the end hour to the start hour, wrapping past midnight.
float ScheduledObject::FUN_140656300() const
{
    const HourWindow& window = GetWindow();
    float wrap = window.startHour < window.endHour ? DAT_142cb8f90 : 0.0f;
    return window.startHour + wrap - window.endHour;
}
}   // namespace f4m_140656300

// @f4 0x140656340
namespace f4m_140656340 {
// src: PC_PDB_2019 0x140656340
class TESWeather {
public:
	enum ColorTime {
		kTime0 = 0,
		kTime1 = 1,
		kTime2 = 2,
		kTime3 = 3,
		kTime4 = 4,
		kTime5 = 5,
		kTime6 = 6,
		kTime7 = 7
	};
};

void GetTimes(float afGameHour, TESWeather::ColorTime& aeTime1, TESWeather::ColorTime& aeTime2, float& afWeight1, float& afWeight2, float afSunriseBegin, float afSunriseEnd, float afSunsetBegin, float afSunsetEnd)
{
	if (!(afSunriseBegin >= afGameHour) && !(afGameHour >= afSunriseEnd)) {
		float half = (afSunriseEnd - afSunriseBegin) * 0.5f;
		float quarter = half * 0.5f;
		float mid = half + afSunriseBegin;
		float third = mid + quarter;
		float first = quarter + afSunriseBegin;
		if (afGameHour < first) {
			aeTime1 = TESWeather::kTime3;
			aeTime2 = TESWeather::kTime4;
			afWeight1 = (first - afGameHour) / quarter;
		} else if (afGameHour < mid) {
			aeTime1 = TESWeather::kTime4;
			aeTime2 = TESWeather::kTime0;
			afWeight1 = (mid - afGameHour) / quarter;
		} else if (afGameHour < third) {
			aeTime1 = TESWeather::kTime0;
			aeTime2 = TESWeather::kTime5;
			afWeight1 = (third - afGameHour) / quarter;
		} else {
			aeTime1 = TESWeather::kTime5;
			aeTime2 = TESWeather::kTime1;
			afWeight1 = (afSunriseEnd - afGameHour) / quarter;
		}
	} else if (!(afSunriseEnd > afGameHour) && !(afGameHour > afSunsetBegin)) {
		aeTime1 = TESWeather::kTime1;
		aeTime2 = TESWeather::kTime1;
		afWeight1 = 1.0f;
	} else if (!(afSunsetBegin >= afGameHour) && !(afGameHour >= afSunsetEnd)) {
		float half = (afSunsetEnd - afSunsetBegin) * 0.5f;
		float quarter = half * 0.5f;
		float mid = half + afSunsetBegin;
		float third = mid + quarter;
		float first = quarter + afSunsetBegin;
		if (afGameHour < first) {
			aeTime1 = TESWeather::kTime1;
			aeTime2 = TESWeather::kTime6;
			afWeight1 = (first - afGameHour) / quarter;
		} else if (afGameHour < mid) {
			aeTime1 = TESWeather::kTime6;
			aeTime2 = TESWeather::kTime2;
			afWeight1 = (mid - afGameHour) / quarter;
		} else if (afGameHour < third) {
			aeTime1 = TESWeather::kTime2;
			aeTime2 = TESWeather::kTime7;
			afWeight1 = (third - afGameHour) / quarter;
		} else {
			aeTime1 = TESWeather::kTime7;
			aeTime2 = TESWeather::kTime3;
			afWeight1 = (afSunsetEnd - afGameHour) / quarter;
		}
	} else {
		aeTime1 = TESWeather::kTime3;
		aeTime2 = TESWeather::kTime3;
		afWeight1 = 1.0f;
	}
	afWeight2 = 1.0f - afWeight1;
}
}   // namespace f4m_140656340
