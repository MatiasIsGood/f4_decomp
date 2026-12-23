// src/f4staging/f4blk_1404d0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404de550
namespace f4m_1404de550 {
extern const float DAT_142c5b73c;
extern const float DAT_142c66f24;
extern const float DAT_142c4b194;

struct Node {
    uint8_t pad0[0xa72];
    uint8_t b72;
    uint8_t b73;
    uint8_t pada74[0x3];
    uint8_t flags;
};

struct Owner {
    uint8_t pad0[0x48];
    Node* first;
    Node* second;
    uint8_t pad58[0x308];
    float value;

    bool Check();
};

bool Owner::Check()
{
    if (first && (first->flags & 4)) {
        float a = (float)first->b72 * DAT_142c5b73c * DAT_142c66f24;
        if (a < value)
            goto yes;
    }
    if (second && (second->flags & 4)) {
        float b = (float)second->b73 * DAT_142c5b73c * DAT_142c66f24 + DAT_142c4b194;
        if (b > value)
            goto yes;
    }
    return false;
yes:
    return true;
}
}   // namespace f4m_1404de550

// @f4 0x1404de670
namespace f4m_1404de670 {
extern const float DAT_142c5b73c;
extern const float DAT_142c66f24;
extern const float DAT_142c4b194;

// Source of the two byte values checked below.
struct RangeSource
{
    uint8_t unk000[0xa72];
    uint8_t nearValue;  // 0xa72
    uint8_t farValue;   // 0xa73
    uint8_t unka74[3];
    uint8_t flags;      // 0xa77
};

struct RangeChecker
{
    uint8_t unk000[0x48];
    RangeSource* nearSource;  // 0x48
    RangeSource* farSource;   // 0x50
    uint8_t unk058[0x308];
    float distance;           // 0x360
};

// Returns whether the distance is beyond the near source's scaled value or within the far source's.
bool FUN_1404de670(RangeChecker* checker)
{
    RangeSource* nearSource = checker->nearSource;
    return (nearSource && (nearSource->flags & 8) &&
            nearSource->nearValue * DAT_142c5b73c * DAT_142c66f24 < checker->distance) ||
           (checker->farSource && (checker->farSource->flags & 8) &&
            checker->farSource->farValue * DAT_142c5b73c * DAT_142c66f24 + DAT_142c4b194 > checker->distance);
}
}   // namespace f4m_1404de670

// @f4 0x1404de750
namespace f4m_1404de750 {
extern const float DAT_142c4b1f0;
extern const float DAT_142c48d60;
extern const float DAT_142c49dd8;
float FUN_142936e28(float x);

// Reasoned: piecewise: a constant up to the lower limit, the curve below the upper limit, 0 above.
float NiACos(float x)
{
    if (x > DAT_142c4b1f0)
    {
        if (x < DAT_142c48d60)
            return FUN_142936e28(x);
        return 0.0f;
    }
    return DAT_142c49dd8;
}
}   // namespace f4m_1404de750
