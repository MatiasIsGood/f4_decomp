// src/f4staging/f4blk_141230000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x14123c2e0
namespace f4m_14123c2e0 {
class TESCombatStyle {
public:
    char pad[0x7c];
    float fAngleFactor;
};

class Actor {
public:
    TESCombatStyle* GetCombatStyle() const;
    char pad[0xd0];
    __m128 location;
};

namespace BSRandom {
    float Float(float arMin, float arMax);
}

float LerpByFactor(float aflValue, float aflMin, float aflMax);
float FUN_140d86590(Actor* apActor);

extern const float DAT_14371e908;
extern const float DAT_14371e8f0;
extern const float DAT_14371e920;
extern const float DAT_14371e998;
extern const float DAT_14371e9b0;
extern Actor* DAT_1459d6fd0;
extern const __m128 DAT_142c4a520;
extern const float DAT_143804410;
extern const float DAT_145adac48;

class CombatAIFormulas {
public:
    static float CalcCircleAngle(Actor* apActor, Actor* apTarget);
};

// src: PC_PDB_2019 0x14123c2e0
float CombatAIFormulas::CalcCircleAngle(Actor* apActor, Actor* apTarget)
{
    TESCombatStyle* pCombatStyle = apActor->GetCombatStyle();
    float fRandomLimit = LerpByFactor(pCombatStyle->fAngleFactor, DAT_14371e8f0, DAT_14371e908);
    float fRandomAngle = BSRandom::Float(DAT_14371e8f0, fRandomLimit);
    if (apTarget && apTarget == DAT_1459d6fd0)
        fRandomAngle *= DAT_14371e920;
    float fMinWidth = DAT_14371e998;
    float fWidthScale = DAT_14371e9b0;

    float fWidth = FUN_140d86590(apActor) * fWidthScale;
    float fClampedWidth = (fWidth > fMinWidth) ? fWidth : fMinWidth;

    __m128 posA = _mm_load_ps(reinterpret_cast<const float*>(&apActor->location));
    __m128 posB = _mm_load_ps(reinterpret_cast<const float*>(&apTarget->location));
    __m128 delta = _mm_sub_ps(posA, posB);
    __m128 sq = _mm_mul_ps(delta, delta);
    __m128 sh = _mm_shuffle_ps(sq, sq, 0x66);
    sq = _mm_add_ss(sq, sh);
    sh = _mm_shuffle_ps(sh, sh, 0x55);
    sq = _mm_add_ss(sq, sh);
    __m128 distance = _mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0));
    __m128 limited = _mm_and_ps(_mm_cmpneq_ps(DAT_142c4a520, distance), distance);
    float fAngle = fClampedWidth / _mm_cvtss_f32(limited);
    fAngle *= DAT_143804410;
    fAngle = (fAngle > fRandomAngle) ? fAngle : fRandomAngle;
    float fMaxAngle = DAT_14371e908;
    fAngle = (fAngle < fMaxAngle) ? fAngle : fMaxAngle;
    return DAT_145adac48 * fAngle;
}
}   // namespace f4m_14123c2e0

// @f4 0x14123cc10
namespace f4m_14123cc10 {
extern const float DAT_1437206c0;
extern const float DAT_1437206f0;
extern const float DAT_1437206a8;
extern const float DAT_1437206d8;
extern const float DAT_143720738;

struct LimitData
{
    uint8_t unk000[0x1b0];
    float limit;  // 0x1b0
};

struct LimitOwner
{
    uint8_t unk00[0x50];
    LimitData* data;  // 0x50
};

// A pair of floats (x, y).
struct FloatPair
{
    float x;
    float y;
};

struct RangeSource
{
    uint8_t unk000[0x328];
    LimitOwner* limits;  // 0x328
};

void FUN_1412416b0(RangeSource* source, void* context, FloatPair* values);

// Maps the source's two values to a range: the upper end is clamped to [0, limit], the lower end to [minimum, upper].
void FUN_14123cc10(RangeSource* source, void* context, FloatPair* range)
{
    if (source->limits) {
        FloatPair values = {0.0f, 0.0f};
        FUN_1412416b0(source, context, &values);
        float limit = source->limits->data->limit;
        float upper = values.y * DAT_1437206c0 + DAT_1437206f0;
        upper = upper > 0.0f ? upper : 0.0f;
        upper = upper < limit ? upper : limit;
        range->y = upper;
        float lower = values.x * DAT_1437206a8 + DAT_1437206d8;
        lower = lower > DAT_143720738 ? lower : DAT_143720738;
        lower = lower < upper ? lower : upper;
        range->x = lower;
    }
}
}   // namespace f4m_14123cc10

// @f4 0x14123cea0
namespace f4m_14123cea0 {
// Computes a value from FUN_14123b770, reshapes it with FUN_14123ba90 and three settings, and scales it down when
// the linked record's timestamp (+0x328 -> +0x48 -> +0x5c) is more recent than a settings window. Real name unknown.

extern float DAT_143720b88;   // setting
extern float DAT_143720ba0;   // setting
extern float DAT_143720bb8;   // setting
extern float DAT_143720bd0;   // recent window
extern float DAT_143720be8;   // recent multiplier
extern float DAT_145ac7a08;   // current game time

struct TimeStamp
{
    float time;
};

struct TimedRecord
{
    char unk00[0x5c];
    TimeStamp stamp;      // 5c
};

struct TimedLink
{
    char unk00[0x48];
    TimedRecord* record;  // 48
};

float FUN_14123ba90(float value, float a, float b, float c);

struct Scored14123cea0
{
    float FUN_14123b770();
    float FUN_14123cea0();

    char unk000[0x328];
    TimedLink* link;      // 328
};

float Scored14123cea0::FUN_14123cea0()
{
    float result = FUN_14123ba90(FUN_14123b770(), DAT_143720b88, DAT_143720ba0, DAT_143720bb8);
    if (link) {
        TimeStamp stamp = link->record->stamp;
        if (DAT_145ac7a08 - stamp.time < DAT_143720bd0)
            result *= DAT_143720be8;
    }
    return result;
}
}   // namespace f4m_14123cea0
