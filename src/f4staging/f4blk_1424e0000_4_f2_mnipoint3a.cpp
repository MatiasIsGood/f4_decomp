// src/f4staging/f4blk_1424e0000_4_f2_mnipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3A.h"
#include <math.h>

// @f4 0x1424e4db0
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_1424e4db0 {
#define NIPOINT3A_SPECIAL_MEMBERS

namespace {
static inline float Dot3(__m128 a, __m128 b)
{
    __m128 m = _mm_mul_ps(a, b);
    __m128 s = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, s);
    s = _mm_shuffle_ps(s, s, 0x55);
    m = _mm_add_ss(m, s);
    return _mm_cvtss_f32(_mm_shuffle_ps(m, m, 0));
}

static inline float SqrLen3(__m128 a)
{
    __m128 m = _mm_mul_ps(a, a);
    __m128 s = _mm_shuffle_ps(m, m, 0x99);
    m = _mm_add_ss(m, s);
    s = _mm_shuffle_ps(s, s, 0x55);
    m = _mm_add_ss(m, s);
    return _mm_cvtss_f32(m);
}

// src: PC_PDB_2019 0x1424e4db0
bool CanBreakEdgeNearPoint(const NiPoint3A& arPoint, const NiPoint3A& arSegmentStart,
    const NiPoint3A& arSegmentEnd, NiPoint3A& arOUTNewVertLoc)
{
    const __m128 toPoint = arPoint - arSegmentStart;
    const NiPoint3A segment = arSegmentEnd - arSegmentStart;
    const float t = Dot3(toPoint, segment) / SqrLen3(segment);
    if (!(t > 0.0f) || t >= 1.0f)
        return false;

    const __m128 closest = _mm_add_ps(_mm_mul_ps(_mm_loadu_ps(&segment.x), _mm_set1_ps(t)), arSegmentStart);
    const __m128 closestPointOnSegment = closest;
    if (!(SqrLen3(_mm_sub_ps(closest, arSegmentStart)) > 25.0f)
        || !(SqrLen3(_mm_sub_ps(closest, arSegmentEnd)) > 25.0f)
        || fabsf(closestPointOnSegment.m128_f32[2] - arPoint.z) >= 32.0f)
        return false;

    const __m128 delta = _mm_sub_ps(closest, arPoint);
    const float dx = _mm_cvtss_f32(delta);
    const float dy = _mm_cvtss_f32(_mm_shuffle_ps(delta, delta, _MM_SHUFFLE(1, 1, 1, 1)));
    if (dy * dy + dx * dx >= 1024.0f)
        return false;

    _mm_store_ps(&arOUTNewVertLoc.x, closest);
    return true;
}
}
}   // namespace f4m_1424e4db0
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
