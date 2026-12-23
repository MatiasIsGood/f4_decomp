// src/f4staging/f4blk_141720000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141728c20
namespace f4m_141728c20 {
// src: PC_PDB_2019 0x141728c20
class hkVector4f
{
public:
    void add(const hkVector4f& a) { m_quad = _mm_add_ps(a.m_quad, m_quad); }
    __m128 m_quad;
};

class hkbFootIkDriver
{
private:
    void calcCentroid(const hkVector4f* const points, int numPoints, hkVector4f& centroid);
};

void hkbFootIkDriver::calcCentroid(const hkVector4f* const points, int numPoints, hkVector4f& centroid)
{
    centroid.m_quad = points[0].m_quad;
    for (int i = 1; i < numPoints; i++)
        centroid.add(points[i]);
    __m128 inv = _mm_set1_ps(1.0f / (float)numPoints);
    centroid.m_quad = _mm_mul_ps(inv, centroid.m_quad);
}
}   // namespace f4m_141728c20

// @f4 0x141728c80
namespace f4m_141728c80 {
// src: PC_PDB_2019 0x141728c80
extern "C" { extern float DAT_142c48d60; }
struct Leg { char pad[0x28]; float field; char pad2[4]; };
struct Arr { Leg* data; int size; int cap; };
class hkbFootIkDriver { char pad[16]; Arr m_legs; float computeError(float); };

static inline float mn2(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_load_ss(&b), _mm_load_ss(&a))); }
static inline float mx2(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_load_ss(&b), _mm_load_ss(&a))); }
float hkbFootIkDriver::computeError(float bias) {
    Leg* d = m_legs.data;
    int n = m_legs.size;
    float hi = d[0].field;
    float lo = hi;
    for (int i = 1; i < n; ++i) {
        float v = d[i].field;
        lo = mn2(lo, v);
        hi = mx2(hi, v);
    }
    return (DAT_142c48d60 - bias) * hi + lo * bias;
}
}   // namespace f4m_141728c80

// @f4 0x141728d00
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141728d00 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

class hkbFootIkDriver
{
    static void computeAxis(hkFloat32 alignFraction, const hkVector4f& referenceAxis, hkVector4f& axisInOut);
};

// src: PC_PDB_2019 0x141728d00
void hkbFootIkDriver::computeAxis(hkFloat32 alignFraction, const hkVector4f& referenceAxis, hkVector4f& axisInOut)
{
    if (alignFraction >= 1.0f) {
        return;
    }

    hkQuaternionf rotation;
    const hkSimdFloat32 dot = axisInOut.dot<3>(referenceAxis);
    const hkSimdFloat32 parallel = hkSimdFloat32::fromFloat(0.99999f);
    if (dot.isGreater(parallel)) {
        rotation.setIdentity();
    } else if (dot.isLess(-parallel)) {
        rotation.setFlippedRotation(referenceAxis);
    } else {
        const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
        const hkSimdFloat32 cosHalfSquared = half * dot + half;
        const hkSimdFloat32 invCosHalf = cosHalfSquared.sqrtInverse();
        hkVector4f cross;
        cross.setCross(referenceAxis, axisInOut);
        hkSimdFloat32 imagScale = invCosHalf * half;

        // Close to antiparallel, recover the imaginary magnitude independently of the cross length.
        if (dot.isLess(hkSimdFloat32::fromFloat(-0.999f))) {
            const hkSimdFloat32 sinHalfSquared = cosHalfSquared - dot;
            const hkSimdFloat32 invCrossLength = cross.lengthInverse<3>();
            const hkSimdFloat32 sinHalf = sinHalfSquared.sqrtInverse() * sinHalfSquared;
            imagScale = sinHalf * invCrossLength;
        }

        cross.mul(imagScale);
        rotation.m_vec.setXYZ_W(cross, invCosHalf * cosHalfSquared);
    }

    const hkFloat32 angle = alignFraction * rotation.getAngle();
    if (rotation.getAngle() > 0.0f) {
        hkVector4f rotationAxis;
        rotation.getAxis(rotationAxis);
        rotation.setAxisAngle(rotationAxis, angle);
        axisInOut.setRotatedDir(rotation, referenceAxis);
        axisInOut.normalize<3>();
    } else {
        axisInOut = referenceAxis;
    }
}
}   // namespace f4m_141728d00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
