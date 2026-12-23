// src/f4staging/f4blk_1418a0000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <math.h>

// @f4 0x1418a98f0
namespace f4m_1418a98f0 {
class hkbGenerator;
class hkbContext;

// Havok 4-float vector.  src: Havok SDK (hkVector4f)
class hkVector4f {
public:
    float& operator()(int i) { return reinterpret_cast<float*>(&m_quad)[i]; }
    __m128 m_quad;
};

namespace hkMath {
    // src: Havok SDK (hkMath::sqrt, SSE path)
    __forceinline float sqrt(const float r)
    {
        const __m128 s = _mm_sqrt_ss(_mm_load_ss(&r));
        return _mm_cvtss_f32(s);
    }
}

// src: PC_PDB_2019 0x1418a98f0
class hkbPhysicsUtils {
public:
    static void computeComVelocity(hkbGenerator* generator, hkbContext& context, float time, float deltaTimeForFiniteDifference, hkVector4f& comVelOut);
    static void computeRadialComVelocity(hkbGenerator* generator, hkbContext& context, float time, float deltaTimeForFiniteDifference, int xAxisMS, int yAxisMS, float& angle, float& radialSpeed);
};

void hkbPhysicsUtils::computeRadialComVelocity(hkbGenerator* generator, hkbContext& context, float time, float deltaTimeForFiniteDifference, int xAxisMS, int yAxisMS, float& angle, float& radialSpeed)
{
    hkVector4f comVel;
    computeComVelocity(generator, context, time, deltaTimeForFiniteDifference, comVel);

    float x = comVel(xAxisMS);
    float y = comVel(yAxisMS);
    float lengthSquared = x * x + y * y;
    if (lengthSquared < 1e-5f) {
        angle = 0.0f;
        radialSpeed = 0.0f;
    } else {
        float length = hkMath::sqrt(lengthSquared);
        float invLength = 1.0f / length;
        radialSpeed = length;
        angle = atan2f(y * invLength, x * invLength);
    }
}
}   // namespace f4m_1418a98f0
