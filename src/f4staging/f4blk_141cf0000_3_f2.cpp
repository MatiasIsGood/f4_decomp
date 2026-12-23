// src/f4staging/f4blk_141cf0000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <smmintrin.h>

// @f4 0x141cf34e0
namespace f4m_141cf34e0 {
struct BoundingSphere {
    float x, y, z, radius;
};
struct Plane {
    float x, y, z, constant;

    int side(const BoundingSphere &sphere) const {
        const float distance = x * sphere.x + y * sphere.y + z * sphere.z - constant;
        if (distance <= -sphere.radius)
            return -1;
        if (distance >= sphere.radius)
            return 1;
        return 0;
    }
};

struct FrustumPlanes {
    __declspec(align(16)) Plane planes[6];
    unsigned activeMask;
};
struct VectorFeatures {
    unsigned char precedingFeatures[6];
    bool sse3;
    unsigned char ssse3;
    bool sse41;
};
struct CullContext {
    unsigned char cullState[0xb8];
    const VectorFeatures *features;
};

template <bool useTestZero>
static bool clipsPlane(const Plane &plane, __m128 center, __m128 radius) {
    __m128 product = _mm_mul_ps(_mm_load_ps(&plane.x), center);
    product = _mm_hadd_ps(product, product);
    product = _mm_hadd_ps(product, product);
    __m128i outside = _mm_castps_si128(_mm_cmplt_ps(product, radius));
    if (useTestZero)
        return !_mm_testz_si128(outside, outside);
    return _mm_movemask_epi8(_mm_cmpeq_epi8(outside, _mm_setzero_si128())) != 0xffff;
}

// src: reasoned from the active frustum planes and sphere radius
bool SphereRequiresFrustumClipping(const CullContext &context, const BoundingSphere &sphere,
                                   const FrustumPlanes &frustum) {
    bool clipped = false;
    if (frustum.activeMask) {
        if (context.features->sse41) {
            __m128 center = _mm_set_ps(-1.0f, sphere.z, sphere.y, sphere.x);
            __m128 radius = _mm_set1_ps(sphere.radius);
            if (((frustum.activeMask & 1u) &&
                 clipsPlane<true>(frustum.planes[0], center, radius)) ||
                ((frustum.activeMask & 2u) &&
                 clipsPlane<true>(frustum.planes[1], center, radius)) ||
                ((frustum.activeMask & 4u) &&
                 clipsPlane<true>(frustum.planes[2], center, radius)) ||
                ((frustum.activeMask & 8u) &&
                 clipsPlane<true>(frustum.planes[3], center, radius)) ||
                ((frustum.activeMask & 16u) &&
                 clipsPlane<true>(frustum.planes[4], center, radius)) ||
                ((frustum.activeMask & 32u) && clipsPlane<true>(frustum.planes[5], center, radius)))
                return true;
        } else if (context.features->sse3) {
            __m128 center = _mm_set_ps(-1.0f, sphere.z, sphere.y, sphere.x);
            __m128 radius = _mm_set1_ps(sphere.radius);
            if (((frustum.activeMask & 1u) &&
                 clipsPlane<false>(frustum.planes[0], center, radius)) ||
                ((frustum.activeMask & 2u) &&
                 clipsPlane<false>(frustum.planes[1], center, radius)) ||
                ((frustum.activeMask & 4u) &&
                 clipsPlane<false>(frustum.planes[2], center, radius)) ||
                ((frustum.activeMask & 8u) &&
                 clipsPlane<false>(frustum.planes[3], center, radius)) ||
                ((frustum.activeMask & 16u) &&
                 clipsPlane<false>(frustum.planes[4], center, radius)) ||
                ((frustum.activeMask & 32u) &&
                 clipsPlane<false>(frustum.planes[5], center, radius)))
                return true;
        } else {
            int i;
            for (i = 0; i < 6; ++i)
                if ((frustum.activeMask & (1u << i)) && frustum.planes[i].side(sphere) != 1)
                    break;
            clipped = i != 6;
        }
    }
    return clipped;
}
}   // namespace f4m_141cf34e0
