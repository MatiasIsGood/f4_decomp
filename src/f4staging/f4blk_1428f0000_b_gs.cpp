// src/f4staging/f4blk_1428f0000_b_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <fvec.h>
#include <emmintrin.h>
#include <float.h>

// @f4 0x1428fbe00
namespace f4m_1428fbe00 {
// A list of plane indices: how many, then the indices.
struct PlaneIndexList
{
    int32_t iCount;
    int32_t aiPlanes[22];
};

// A set of up to 22 planes kept as SIMD vectors, with the active subset listed by index.
class SIMDPlaneVolume
{
public:
    enum
    {
        MAX_PLANES = 22
    };

    bool FUN_1428fbe00(PlaneIndexList* apOutside, const PlaneIndexList* apSubset, const __m128& arPositiveCorner, const __m128& arNegativeCorner) const;

    uint8_t ucVolumeHeader[0x1e0];
    __m128 PlaneA[MAX_PLANES];
    __m128 PositiveMaskA[MAX_PLANES];
    uint8_t ucBounds[0xc];
    int32_t iActivePlanes;
    uint8_t ucActiveHeader[0x24];
    int32_t aiActivePlanes[MAX_PLANES];
};

static inline __m128 SelectVector(const __m128& arMask, const __m128& arTrue, const __m128& arFalse)
{
    return _mm_or_ps(_mm_and_ps(arMask, arTrue), _mm_andnot_ps(arMask, arFalse));
}

static inline __m128 HorizontalSum(const __m128& arVector)
{
    __m128 vY = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 vX = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 vZ = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(2, 2, 2, 2));
    __m128 vW = _mm_shuffle_ps(arVector, arVector, _MM_SHUFFLE(3, 3, 3, 3));
    return _mm_add_ps(_mm_add_ps(_mm_add_ps(vY, vX), vZ), vW);
}

// Collects the planes the box (given by its two corners) lies entirely behind; returns true if there are any.
bool SIMDPlaneVolume::FUN_1428fbe00(PlaneIndexList* apOutside, const PlaneIndexList* apSubset, const __m128& arPositiveCorner, const __m128& arNegativeCorner) const
{
    float afDistances[MAX_PLANES];

    int32_t iPlaneCount = iActivePlanes;
    const int32_t* piPlanes = aiActivePlanes;
    if (apSubset)
    {
        iPlaneCount = apSubset->iCount;
        piPlanes = apSubset->aiPlanes;
    }

    int32_t iDistance = 0;
    for (int32_t i = 0; i < iPlaneCount; ++i)
    {
        int32_t iPlane = piPlanes[i];
        __m128 vCorner = SelectVector(PositiveMaskA[iPlane], arPositiveCorner, arNegativeCorner);
        _mm_store_ss(&afDistances[iDistance++], HorizontalSum(_mm_mul_ps(vCorner, PlaneA[iPlane])));
    }

    int32_t iOutside = 0;
    for (int32_t i = 0; i < iPlaneCount; ++i)
    {
        if (afDistances[i] <= 0.0f)
            apOutside->aiPlanes[iOutside++] = static_cast<uint8_t>(i);
    }

    apOutside->iCount = iOutside;
    return iOutside > 0;
}
}   // namespace f4m_1428fbe00

// @f4 0x1428fbf10
namespace f4m_1428fbf10 {
extern "C" {
extern const F32vec4 DAT_146733730; // DAT_146733730
extern const F32vec4 DAT_146733750; // DAT_146733750
extern const F32vec4 DAT_146733760; // DAT_146733760
extern const F32vec4 DAT_146733770; // DAT_146733770
extern const F32vec4 DAT_146733780; // DAT_146733780
}
static const __m128 DAT_146733740 = _mm_castsi128_ps(_mm_set_epi32(0, 0, 0, -1)); // x-lane select mask, set up at load time (the game keeps it in writable data)

namespace Umbra
{
    struct ActivePlaneSet
    {
        int count;
        int indices[32];
    };

    class Transformer
    {
        unsigned char unknown000[0x1e0];
        __m128 planes[32];
        unsigned char unknown03e0[0xcc];
        int planeCount;
        unsigned char unknown04b0[0x24];
        int planeIndices[23];
        __m128 frustumMin;
        __m128 frustumMax;

    public:
        void frustumShrinkBox(const ActivePlaneSet* pActivePlanes, __m128 minCorner, __m128 maxCorner, __m128& shrunkMin, __m128& shrunkMax) const;
    };

    // src: PDB 1.10.155
    void Transformer::frustumShrinkBox(const ActivePlaneSet* pActivePlanes, __m128 minCorner, __m128 maxCorner, __m128& shrunkMin, __m128& shrunkMax) const
    {
        int count = planeCount;
        const int* indices = planeIndices;
        if (pActivePlanes)
        {
            count = pActivePlanes->count;
            indices = pActivePlanes->indices;
        }
        while (count > 0 && *indices <= 1)
        {
            --count;
            ++indices;
        }
        minCorner = _mm_max_ps(minCorner, frustumMin);
        maxCorner = _mm_min_ps(maxCorner, frustumMax);
        __m128 corners[8] = {
            minCorner,
            _mm_or_ps(_mm_and_ps(maxCorner, DAT_146733740), _mm_andnot_ps(DAT_146733740, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, DAT_146733760), _mm_andnot_ps(DAT_146733760, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, DAT_146733770), _mm_andnot_ps(DAT_146733770, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, DAT_146733730), _mm_andnot_ps(DAT_146733730, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, DAT_146733780), _mm_andnot_ps(DAT_146733780, minCorner)),
            _mm_or_ps(_mm_and_ps(maxCorner, DAT_146733750), _mm_andnot_ps(DAT_146733750, minCorner)),
            maxCorner};
        int outside[8];
        __m128 distances[22][8];
        const ptrdiff_t numPlanes = count; // widened plane count shared by both plane loops
        const __m128 zero = _mm_setzero_ps();
        for (int i = 0; i < 8; ++i)
        {
            __m128 mask = zero;
            for (ptrdiff_t j = 0; j < numPlanes; ++j)
            {
                __m128 v = _mm_mul_ps(planes[indices[j]], corners[i]);
                __m128 d = _mm_add_ps(_mm_shuffle_ps(v, v, 0), _mm_shuffle_ps(v, v, 0x55));
                d = _mm_add_ps(d, _mm_shuffle_ps(v, v, 0xaa));
                d = _mm_add_ps(d, _mm_shuffle_ps(v, v, 0xff));
                distances[j][i] = d;
                mask = _mm_or_ps(mask, _mm_cmplt_ps(d, _mm_set1_ps(-0.001f)));
            }
            outside[i] = _mm_movemask_ps(mask);
        }
        __m128 minPoint = _mm_set1_ps(FLT_MAX), maxPoint = _mm_set1_ps(-FLT_MAX);
        for (int i = 0; i < 8; ++i)
        {
            if (outside[i])
            {
                for (int axis = 0; axis < 3; ++axis)
                {
                    int other = (1 << axis) ^ i;
                    const __m128 one = _mm_set1_ps(1);
                    __m128 t = one;
                    for (ptrdiff_t j = 0; j < numPlanes; ++j)
                    {
                        __m128 start = distances[j][i], end = distances[j][other];
                        if (_mm_movemask_ps(_mm_andnot_ps(_mm_cmplt_ps(zero, start), _mm_cmplt_ps(zero, end))))
                        {
                            __m128 delta = _mm_sub_ps(end, start);
                            const __m128 ones = _mm_set1_ps(1); // Q14: the guard's one, kept for the bytes (the PDB lists no such local): 873 vs 868 bytes, 505 differing bytes without it
                            const __m128 isZero = _mm_cmpeq_ps(delta, zero);
                            const __m128 nonzero = _mm_andnot_ps(isZero, delta);
                            const __m128 reciprocal = _mm_rcp_ps(_mm_or_ps(nonzero, _mm_and_ps(ones, isZero)));
                            t = _mm_min_ps(t, _mm_mul_ps(reciprocal, end));
                        }
                    }
                    if (_mm_movemask_ps(_mm_cmplt_ps(t, one)))
                    {
                        __m128 point = _mm_add_ps(corners[other], _mm_mul_ps(_mm_sub_ps(corners[i], corners[other]), t));
                        minPoint = _mm_min_ps(minPoint, point);
                        maxPoint = _mm_max_ps(maxPoint, point);
                    }
                }
            }
            else
            {
                minPoint = _mm_min_ps(minPoint, corners[i]);
                maxPoint = _mm_max_ps(maxPoint, corners[i]);
            }
        }
        if (_mm_movemask_ps(_mm_cmplt_ps(maxPoint, minPoint)))
        {
            shrunkMin = corners[0];
            shrunkMax = corners[7];
        }
        else
        {
            shrunkMin = minPoint;
            shrunkMax = maxPoint;
        }
    }
}
}   // namespace f4m_1428fbf10
