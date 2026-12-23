// src/f4staging/f4blk_1424c0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3A.h"
#include <xmmintrin.h>

// @f4 0x1424c6ea0
namespace f4m_1424c6ea0 {
class NiPoint2 {
public:
    float x, y;
};

class BSNavmeshMath {
public:
    static bool Find2DIntersection(
        const NiPoint2& arP0,
        const NiPoint2& arP1,
        const NiPoint2& arQ0,
        const NiPoint2& arQ1);
};

bool BSNavmeshMath::Find2DIntersection(
    const NiPoint2& arP0,
    const NiPoint2& arP1,
    const NiPoint2& arQ0,
    const NiPoint2& arQ1)
{
    float a1 = (arP0.x - arQ1.x) * (arP1.y - arQ1.y) - (arP1.x - arQ1.x) * (arP0.y - arQ1.y);
    float a2 = (arP0.x - arQ0.x) * (arP1.y - arQ0.y) - (arP1.x - arQ0.x) * (arP0.y - arQ0.y);
    if (!(a2 * a1 > 0.0f)) {
        float a3 = (arQ0.x - arP0.x) * (arQ1.y - arP0.y) - (arQ1.x - arP0.x) * (arQ0.y - arP0.y);
        if (!((a3 + a2 - a1) * a3 >= 0.0f)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1424c6ea0

// @f4 0x1424c6fb0
namespace f4m_1424c6fb0 {
// src: reasoned (the unit's zero vector, read from a dynamically set global)
extern const __m128 DAT_146593ed0;

// src: PC_PDB_2019 BSNavmeshMath (static methods from the map)
class BSNavmeshMath {
public:
    static bool Find2DIntersection(const NiPoint3A& arSegmentAStart, const NiPoint3A& arSegmentAEnd, const NiPoint3A& arSegmentBStart, const NiPoint3A& arSegmentBEnd, NiPoint3A& arOutIntersection);
};

// src: reasoned (the 2D cross product a.x*b.y - a.y*b.x, splatted to all lanes)
static inline __m128 Cross2D(__m128 a, __m128 b)
{
    __m128 v = _mm_mul_ps(_mm_shuffle_ps(b, b, 0x11), a);
    v = _mm_sub_ss(v, _mm_shuffle_ps(v, v, 0x55));
    return _mm_shuffle_ps(v, v, 0);
}

// src: reasoned (true when x, y and z of a are all less than or equal to b)
static inline bool LessOrEqual3(__m128 a, __m128 b)
{
    return (_mm_movemask_ps(_mm_cmple_ps(a, b)) & 7) == 7;
}

// src: PC_PDB_2019 0x1424c6fb0
bool BSNavmeshMath::Find2DIntersection(const NiPoint3A& arSegmentAStart, const NiPoint3A& arSegmentAEnd, const NiPoint3A& arSegmentBStart, const NiPoint3A& arSegmentBEnd, NiPoint3A& arOutIntersection)
{
    static const __m128 vEpsilon = { 0.001f, 0.001f, 0.001f, 0.0f };   // src: reasoned (constant in the image)
    static const __m128 vOne = { 1.0f, 1.0f, 1.0f, 0.0f };             // src: reasoned (constant in the image)

    __m128 vAStart = _mm_load_ps(&arSegmentAStart.x);   // src: reasoned
    __m128 vA = _mm_sub_ps(_mm_load_ps(&arSegmentAEnd.x), vAStart);   // src: reasoned
    __m128 vBStart = _mm_load_ps(&arSegmentBStart.x);   // src: reasoned
    NiPoint3A kB;   // src: reasoned (segment B's direction)
    _mm_store_ps(&kB.x, _mm_sub_ps(_mm_load_ps(&arSegmentBEnd.x), vBStart));   // Q14: B's direction kept in a NiPoint3A and read again for each cross product, so its yxyx shuffle is done twice as in the game

    __m128 vDenom = Cross2D(vA, _mm_load_ps(&kB.x));   // src: reasoned
    __m128 vAbs = _mm_max_ps(_mm_sub_ps(_mm_setzero_ps(), vDenom), vDenom);   // src: reasoned
    if ((_mm_movemask_ps(_mm_cmpgt_ps(vAbs, vEpsilon)) & 7) != 7)
        return false;

    __m128 vDiff = _mm_sub_ps(vBStart, vAStart);   // src: reasoned
    __m128 vT = _mm_div_ps(Cross2D(vDiff, _mm_load_ps(&kB.x)), vDenom);   // src: reasoned
    __m128 vS = _mm_div_ps(Cross2D(vDiff, vA), vDenom);   // src: reasoned
    if (LessOrEqual3(DAT_146593ed0, vT) && LessOrEqual3(DAT_146593ed0, vS) && LessOrEqual3(vT, vOne) && LessOrEqual3(vS, vOne)) {
        _mm_store_ps(&arOutIntersection.x, _mm_add_ps(_mm_mul_ps(vT, vA), vAStart));
        return true;
    }
    return false;
}


}   // namespace f4m_1424c6fb0
