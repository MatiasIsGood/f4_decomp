// src/f4staging/f4blk_140660000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "Setting.h"
#include <stdint.h>

// @f4 0x140664180
namespace f4m_140664180 {
extern float DAT_14372b250;  // fPotionT1MagMult
extern float DAT_14372de38;  // fMagicCostScale
extern float DAT_14372d358;  // fMagicDurMagBaseCostMult
extern float DAT_14372b268;  // fPotionT1RetMagMult
extern float DAT_14372b280;  // fPotionT1RetDurMult
extern float DAT_14372b2c8;  // fPotionT1AleMagMult
extern float DAT_14372b2e0;  // fPotionT1AleDurMult
extern float DAT_14372b298;  // fPotionT1CalMagMult

enum ApparatusMode { Retort = 1, Alembic, Calcinator, RetortAndCalcinator, AlembicAndCalcinator };

void FUN_140664180(float& magnitude, float& duration, float baseCost, float potionValue,
    int apparatus, bool harmful, float retort, float alembic, float calcinator, bool suppress)
{
    magnitude = powf(DAT_14372b250 * potionValue / baseCost, 1.0f / (DAT_14372de38 + 1.0f));
    duration = magnitude / DAT_14372b250 / DAT_14372d358;
    switch (apparatus) {
    case RetortAndCalcinator:
        if (!harmful && !suppress) {
            magnitude += magnitude * retort * DAT_14372b268 + duration * calcinator * DAT_14372b298;
            duration += duration * retort * DAT_14372b280 + duration * calcinator * DAT_14372b298;
        } else {
            magnitude += DAT_14372b298 * calcinator * magnitude;
            duration += DAT_14372b298 * calcinator * duration;
        }
        break;
    case Retort:
        if (!harmful && !suppress) {
            magnitude *= DAT_14372b268 * retort + 1.0f;
            duration *= DAT_14372b280 * retort + 1.0f;
        }
        // A harmful effect also receives the alembic adjustment.
    case Alembic:
        if (harmful && !suppress) {
            magnitude *= DAT_14372b2c8 * alembic + 1.0f;
            duration *= DAT_14372b2e0 * alembic + 1.0f;
        }
        break;
    case AlembicAndCalcinator:
        if (harmful && !suppress) {
            float magnitudeAdjustment = DAT_14372b298 * calcinator * magnitude;
            magnitudeAdjustment += DAT_14372b2c8 * alembic * magnitude;
            magnitude += magnitudeAdjustment;
            float durationAdjustment = DAT_14372b298 * calcinator * duration;
            durationAdjustment += DAT_14372b2e0 * alembic * duration;
            duration += durationAdjustment;
        } else {
            magnitude += DAT_14372b298 * calcinator * magnitude;
            duration += DAT_14372b298 * calcinator * duration;
        }
        // Apply the standalone calcinator adjustment after the combined one.
    case Calcinator:
        magnitude += DAT_14372b298 * calcinator * magnitude;
        duration += DAT_14372b298 * calcinator * duration;
        break;
    }
}
}   // namespace f4m_140664180

// @f4 0x140664580
namespace f4m_140664580 {
extern float DAT_14372d358;   // the ratio divisor setting
extern float DAT_14372de38;   // the curve exponent setting (its reciprocal is used)
extern float DAT_14372b340;   // the first bonus factor setting
extern float DAT_14372b358;   // the extra bonus factor setting
extern float DAT_14372b370;   // the second bonus factor setting

// src: reasoned name (a scaled chance; the real name is not known yet).
// The base value is (value / scale / divisor) ^ (1 / exponent); kinds 1-5 add bonuses from the given factors
// unless excluded.
void FUN_140664580(float* result, float scale, float value, int32_t kind, bool second, float first, float secondValue,
                   float extra, bool excluded)
{
    const float base = powf(value / scale / DAT_14372d358, 1.0f / DAT_14372de38);
    *result = base;
    switch (kind) {
    case 1:
        if (!second) {
            if (!excluded) {
                *result = base * first * DAT_14372b340 + base;
            }
            break;
        }
        // fall through
    case 2:
        if (second && !excluded) {
            *result = base * secondValue * DAT_14372b370 + base;
        }
        break;
    case 4:
        if (!second && !excluded) {
            *result = base * first * DAT_14372b340 * extra * DAT_14372b358 + base;
            break;
        }
        // fall through
    case 3:
        *result = base * extra * DAT_14372b358 + base;
        break;
    case 5:
        if (second && !excluded) {
            *result = base * secondValue * DAT_14372b370 * extra * DAT_14372b358 + base;
        } else {
            *result = base * extra * DAT_14372b358 + base;
        }
        break;
    }
}
}   // namespace f4m_140664580

// @f4 0x1406646f0
namespace f4m_1406646f0 {
extern float DAT_14372ad70;

void FUN_140560d00(void* unused, void* object, float* outValue);

struct FormWithType_1406646f0 {
    uint8_t unk00[0x1a];
    uint8_t typeCode;
};

float FUN_1406646f0(FormWithType_1406646f0* form)
{
    float value;
    FormWithType_1406646f0* target = 0;
    if (form->typeCode == 0x41)
        target = form;
    value = DAT_14372ad70;

    if (target != 0)
        FUN_140560d00(0, target, &value);

    return value;
}
}   // namespace f4m_1406646f0

// @f4 0x140664730
namespace f4m_140664730 {
extern "C" float DAT_14372ad88;

float FUN_140664730(int32_t scalar)
{
    float factor = DAT_14372ad88;
    float val = (float)scalar;
    return val * factor;
}
}   // namespace f4m_140664730

// @f4 0x140664750
namespace f4m_140664750 {
extern "C" float DAT_14372c7e0;
extern "C" float DAT_142c48d60;
extern "C" float DAT_14372c810;
extern "C" float DAT_14372c7f8;

extern "C" float FUN_140664750(float x)
{
    float limit = DAT_14372c7e0;
    if (x > limit) {
        return 0.0f;
    }
    float t = x / limit;
    float result = (DAT_142c48d60 - t) * (DAT_14372c810 - DAT_14372c7f8) + DAT_14372c7f8;
    return result;
}
}   // namespace f4m_140664750

// @f4 0x1406647a0
namespace f4m_1406647a0 {
extern "C" float DAT_14372cd38;
extern "C" float DAT_14372cd20;
extern "C" float DAT_14372cd50;
extern "C" float DAT_142c4b198;
extern "C" float DAT_14372cd68;

extern "C" float FUN_1406647a0(float xmm0, int edx)
{
    float v = DAT_14372cd38 * xmm0;
    v = v + DAT_14372cd20;
    v = v - static_cast<float>(edx);
    v = v * DAT_142c4b198;
    if (v >= DAT_14372cd50) {
        v = DAT_14372cd50;
    }
    float result = DAT_14372cd68;
    if (v > result) {
        result = v;
    }
    return result;
}
}   // namespace f4m_1406647a0

// @f4 0x1406647f0
namespace f4m_1406647f0 {
extern float DAT_142c4b1f0;
extern void* DAT_145aa4388;

void FUN_140560d00(uint32_t id, void* context, float* value);

bool FUN_1406647f0(uint32_t threshold)
{
    float value = DAT_142c4b1f0;
    FUN_140560d00(0x3e, DAT_145aa4388, &value);
    return value >= (float)(int)threshold;
}
}   // namespace f4m_1406647f0

// @f4 0x1406648d0
namespace f4m_1406648d0 {
// Returns 4 + 2 * index, plus one when the flag is set, capped at 12.  src: reasoned name
unsigned int GetClampedSlot(unsigned int index, bool flag)
{
    unsigned int slot = index * 2 + (flag ? 1 : 0) + 4;
    return slot > 12 ? 12 : slot;
}
}   // namespace f4m_1406648d0

// @f4 0x1406648f0
namespace f4m_1406648f0 {
extern "C" void FUN_140560d00(int id, void* param, float* out);
extern "C" float DAT_142c4b1f0;
extern "C" void* DAT_145aa4388;

extern "C" bool FUN_1406648f0(int value)
{
    float result = DAT_142c4b1f0;
    FUN_140560d00(0x62, DAT_145aa4388, &result);
    return result >= static_cast<float>(value);
}
}   // namespace f4m_1406648f0

// @f4 0x140664940
namespace f4m_140664940 {
float FUN_140664940(unsigned int auiArg0)
{
	float uResult = 0.0f;
	switch (auiArg0)
	{
	case 0:
		uResult = 30.0f;
		break;
	case 1:
		uResult = 40.0f;
		break;
	case 2:
		uResult = 50.0f;
		break;
	case 3:
		uResult = 60.0f;
		break;
	}
	return uResult;
}
}   // namespace f4m_140664940

// @f4 0x140664980
namespace f4m_140664980 {
extern "C" float DAT_14372d1b8;
extern "C" float DAT_14372d1a0;
extern "C" float DAT_14372d1e8;
extern "C" float DAT_14372d1d0;
extern "C" float DAT_14372acf8;

extern "C" float FUN_140664980(float x, float y, float z)
{
    float a = DAT_14372d1b8 * x + DAT_14372d1a0;
    a *= y;
    float b = DAT_14372d1e8 * z + DAT_14372d1d0;
    return a * b * DAT_14372acf8;
}
}   // namespace f4m_140664980

// @f4 0x1406649d0
namespace f4m_1406649d0 {
extern uint32_t DAT_1459dc308;

// Stores the value globally.
void FUN_1406649d0(const uint32_t* value)
{
    DAT_1459dc308 = *value;
}
}   // namespace f4m_1406649d0

// @f4 0x1406649e0
namespace f4m_1406649e0 {
// mov byte ptr [rip -> DAT_1459dc2e0], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_1459dc2e0; }

void FUN_1406649e0(char v)
{
    DAT_1459dc2e0 = v;
}
}   // namespace f4m_1406649e0

// @f4 0x140664b30
namespace f4m_140664b30 {
extern int DAT_14372c840;
extern int DAT_14372c828;
extern float DAT_142c4b1a0;

// src: reasoned name - quadratic response curve
float FUN_140664b30(unsigned int x) {
    float base = (float)DAT_14372c840;
    float x1 = (float)(x - 1);
    float x2 = (float)(x - 2);
    unsigned int product = (x - 1) * DAT_14372c828;
    float extra = (float)product;
    return base * DAT_142c4b1a0 * x1 * x2 + extra;
}
}   // namespace f4m_140664b30

// @f4 0x140664c50
namespace f4m_140664c50 {
extern void** FUN_14006b1f0();
extern Setting* DAT_143729f18[];
extern Setting* DAT_143729f50[];
extern Setting* DAT_143729f88[];
extern float DAT_142c48d60;

float FUN_140664c50(int index, void* key, bool flag)
{
    if (key == FUN_14006b1f0()[27]) {
        if (flag)
            return DAT_143729f18[index]->uValue.f;
        return DAT_143729f50[index]->uValue.f;
    }
    if (key == FUN_14006b1f0()[26])
        return DAT_143729f88[index]->uValue.f;
    return DAT_142c48d60;
}
}   // namespace f4m_140664c50

// @f4 0x140664d10
namespace f4m_140664d10 {
struct Entry
{
    uint8_t unknown000[8];
    uint32_t value;
};

struct Table
{
    uint8_t unknown000[0x3729fc0];
    Entry* entries[11];
};

extern Table DAT_140000000;

void FUN_140664d10(int index, uint32_t* firstOut, uint32_t* secondOut)
{
    firstOut[0] = DAT_140000000.entries[index]->value;
    secondOut[0] = DAT_140000000.entries[index + 10]->value;
}
}   // namespace f4m_140664d10

// @f4 0x140664db0
namespace f4m_140664db0 {
extern "C" float DAT_14372cd08;

bool FUN_140664db0(float val, float scalar)
{
    float threshold = DAT_14372cd08;
    float limit = scalar * threshold;
    return val >= limit;
}
}   // namespace f4m_140664db0

// @f4 0x140664dd0
namespace f4m_140664dd0 {
float FUN_140664dd0(unsigned int auiArg0)
{
	float uResult = 0.0f;
	switch (auiArg0)
	{
	case 0:
		uResult = 2.0f;
		break;
	case 1:
		uResult = 3.0f;
		break;
	case 2:
		uResult = 4.0f;
		break;
	case 3:
		uResult = 5.0f;
		break;
	}
	return uResult;
}
}   // namespace f4m_140664dd0

// @f4 0x140664e10
namespace f4m_140664e10 {
extern float DAT_14372ce70;

float FUN_140664e10()
{
    return DAT_14372ce70;
}
}   // namespace f4m_140664e10

// @f4 0x140664e20
namespace f4m_140664e20 {
// FUN_140664e20: computes a scaled value: (rate * a_value + offset) * a_scale times the
// multiplier for a_kind (0..3, none otherwise), plus a_count times the per-unit bonus.

extern float DAT_14372ceb8;
extern float DAT_14372cea0;
extern float DAT_14372ce88;
extern float DAT_14372ced0;
extern float DAT_14372cee8;
extern float DAT_14372cf00;
extern float DAT_14372cf18;

float FUN_140664e20(float a_value, int a_kind, unsigned int a_count, float a_scale)
{
    float base = (DAT_14372ceb8 * a_value + DAT_14372cea0) * a_scale;
    float bonus = static_cast<float>(a_count) * DAT_14372ce88;
    float multiplier = 0.0f;
    switch (a_kind) {
    case 0:
        multiplier = DAT_14372ced0;
        break;
    case 1:
        multiplier = DAT_14372cee8;
        break;
    case 2:
        multiplier = DAT_14372cf00;
        break;
    case 3:
        multiplier = DAT_14372cf18;
        break;
    }
    return multiplier * base + bonus;
}
}   // namespace f4m_140664e20

// @f4 0x140664eb0
namespace f4m_140664eb0 {
extern float DAT_14372cf30;  // fLockpickSkillPartialPickBase
extern float DAT_14372cf48;  // fLockpickSkillPartialPickMult
extern float DAT_14372cf60;  // fPartialPickEasy
extern float DAT_14372cf78;  // fPartialPickAverage
extern float DAT_14372cf90;  // fPartialPickHard
extern float DAT_14372cfa8;  // fPartialPickVeryHard

// src: PDB 1.10.155
// GamePlayFormulas::GetPartialPickAngle
float FUN_140664eb0(float afPlayerSkill, unsigned int auiLockLevel)
{
    float v2 = DAT_14372cf48 * afPlayerSkill;
    float v4 = v2 + DAT_14372cf30;
    float f = 0.0f;
    if (auiLockLevel != 0)
    {
        switch (auiLockLevel)
        {
        case 1:
            return DAT_14372cf78 * v4;
        case 2:
            return DAT_14372cf90 * v4;
        case 3:
            return DAT_14372cfa8 * v4;
        default:
            break;
        }
    }
    else
    {
        f = DAT_14372cf60;
    }
    return f * v4;
}
}   // namespace f4m_140664eb0

// @f4 0x140664f20
namespace f4m_140664f20 {
extern const float DAT_14372cfc0;
extern const float DAT_14372cfd8;
extern const float DAT_14372cff0;
extern const float DAT_14372d008;
extern const float DAT_14372d020;
extern const float DAT_14372d038;

float FUN_140664f20(float input, int32_t level, float scale)
{
    float levelScale = 0.0f;
    switch (level)
    {
    case 0: levelScale = DAT_14372cff0; break;
    case 1: levelScale = DAT_14372d008; break;
    case 2: levelScale = DAT_14372d020; break;
    case 3: levelScale = DAT_14372d038; break;
    }

    return (DAT_14372cfd8 * input + DAT_14372cfc0) * (levelScale * scale);
}
}   // namespace f4m_140664f20

// @f4 0x140664f80
namespace f4m_140664f80 {
extern int DAT_14372d068;
extern float DAT_14372d080;

float FUN_140664f80(int a1) {
    if (a1 == 0 || a1 >= DAT_14372d068 || a1 == -1000)
        return 0.0f;
    return DAT_14372d080;
}
}   // namespace f4m_140664f80

// @f4 0x140664fb0
namespace f4m_140664fb0 {
extern "C" float DAT_14372d0b0;

float FUN_140664fb0(float scalar)
{
    float factor = DAT_14372d0b0;
    return scalar * factor;
}
}   // namespace f4m_140664fb0

// @f4 0x140664fd0
namespace f4m_140664fd0 {
extern SettingT<GameSettingCollection> fEnchantingSkillFactor;

namespace GamePlayFormulas {
float CalculateEnchantingPower(float basePower, float skill)  // src: PC_PDB_2019 0x140664fd0
{
    const float skillPower = (skill * 0.01f) * (fEnchantingSkillFactor.uValue.f - 1.0f) + 1.0f;
    const float skillScale = (skill - 14.0f) * (1.0f / 85.0f);
    const float scale = skillScale > 0.01f ? skillScale : 0.01f;
    return ((skillPower - 1.0f) * scale + 1.0f) * basePower;
}
}
}   // namespace f4m_140664fd0
