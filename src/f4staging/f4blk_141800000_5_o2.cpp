// src/f4staging/f4blk_141800000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141805a80
namespace f4m_141805a80 {
class hkGeometryProcessing
{
public:
    static void normalizeAspectRatio(hkAabb& aabb);
};

extern const __m128 DAT_143828570;

// src: PC_PDB_2019 0x141805a80
void hkGeometryProcessing::normalizeAspectRatio(hkAabb& aabb)
{
    const hkSimdFloat32 half = hkSimdFloat32::convert(DAT_143828570);
    hkVector4f center;
    center.setAdd(aabb.m_min, aabb.m_max);
    center.mul(half);

    hkVector4f halfExtents;
    halfExtents.setSub(aabb.m_max, aabb.m_min);
    halfExtents.mul(half);
    halfExtents.setAbs(halfExtents);

    hkVector4f cubeExtent;
    cubeExtent.setAll(halfExtents.horizontalMax<3>());
    cubeExtent.zeroComponent<3>();
    aabb.m_min.setSub(center, cubeExtent);
    aabb.m_max.setAdd(center, cubeExtent);
}
}   // namespace f4m_141805a80

// @f4 0x141805ae0
namespace f4m_141805ae0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)


struct hkVector4f
{
    __m128 value;
};

struct hkAabb
{
    hkVector4f min;
    hkVector4f max;
};

hkVector4f FUN_141805ae0(const hkAabb& aabb, const hkVector4f& weights)
{
    hkVector4f result;
    result.value = _mm_add_ps(
        _mm_mul_ps(
            _mm_sub_ps(aabb.max.value, aabb.min.value),
            weights.value),
        aabb.min.value);
    return result;
}
}   // namespace f4m_141805ae0

// @f4 0x141805b00
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_DP1")
#pragma push_macro("hkSse_DP2")
#pragma push_macro("hkSse_DP3")
#pragma push_macro("hkSse_cosCoeff0")
#pragma push_macro("hkSse_cosCoeff1")
#pragma push_macro("hkSse_cosCoeff2")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatOne")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkSse_floatTwo")
#pragma push_macro("hkSse_fourOverPi")
#pragma push_macro("hkSse_intOne")
#pragma push_macro("hkSse_signMask")
#pragma push_macro("hkSse_sinCoeff0")
#pragma push_macro("hkSse_sinCoeff1")
#pragma push_macro("hkSse_sinCoeff2")
namespace f4m_141805b00 {
// Bind the shared inline math to this unit's constant tables.
#define g_vectorfConstants DAT_143828450
#define hkSse_sinCoeff0 DAT_142db9da0
#define hkSse_sinCoeff1 DAT_142db9db0
#define hkSse_sinCoeff2 DAT_142db9dc0
#define hkSse_cosCoeff0 DAT_142db9dd0
#define hkSse_cosCoeff1 DAT_142db9de0
#define hkSse_cosCoeff2 DAT_142db9df0
#define hkSse_signMask DAT_142db9e00
#define hkSse_fourOverPi DAT_142db9e40
#define hkSse_DP1 DAT_142db9e50
#define hkSse_DP2 DAT_142db9e60
#define hkSse_DP3 DAT_142db9e70
#define hkSse_floatOne DAT_142db9e80
#define hkSse_floatTwo DAT_142db9e90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define hkSse_intOne DAT_142db9ec0

class hkGeometryProcessing {
public:
    static void octahedronToNormal(const hkVector4f& octahedron, hkVector4f& normal);
};

// src: PC_PDB_2019 0x141805b00
void hkGeometryProcessing::octahedronToNormal(const hkVector4f& octahedron, hkVector4f& normal)
{
    const hkSimdFloat32 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    const hkSimdFloat32 minusOne = hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdFloat32 two = hkSimdFloat32::getConstant<HK_QUADREAL_2>();
    const hkSimdFloat32 three = hkSimdFloat32::getConstant<HK_QUADREAL_3>();
    const hkSimdFloat32 piOverTwo = hkSimdFloat32::getConstant<HK_QUADREAL_PI_HALF>();
    const hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();

    const hkSimdFloat32 x = octahedron.getComponent<0>() * two - one;
    const hkSimdFloat32 y = octahedron.getComponent<1>() * two - one;
    const hkSimdFloat32 sum = y + x;
    const hkSimdFloat32 difference = y - x;
    hkSimdFloat32 radius, elevationSign, sector;

    // The inner diamond and the folded corners represent opposite hemispheres.
    if (y.isGreaterEqualZero()) {
        if (x.isGreaterEqualZero()) {
            const hkVector4fComparison upper = sum.lessEqual(one);
            radius.setSelect(upper, sum, two - sum);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, one - x);
            sector.div(radius);
        } else {
            const hkVector4fComparison upper = difference.lessEqual(one);
            radius.setSelect(upper, difference, two - difference);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, one - y);
            sector.div(radius);
            sector.setSelect(upper, one - sector, sector + one);
        }
    } else {
        if (x.isLessZero()) {
            const hkVector4fComparison upper = sum.greaterEqual(minusOne);
            radius.setSelect(upper, -sum, sum + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, y, x + one);
            sector.div(radius);
            sector.setSelect(upper, two - sector, sector + two);
        } else {
            const hkVector4fComparison upper = difference.greaterEqual(minusOne);
            radius.setSelect(upper, -difference, difference + two);
            elevationSign.setSelect(upper, one, minusOne);
            sector.setSelect(upper, x, y + one);
            sector.div(radius);
            sector.add(three);
        }
    }

    // At a pole the azimuth is undefined; use zero before evaluating sine and cosine.
    sector.mul(piOverTwo);
    sector.zeroIfTrue(radius.equalZero());
    const hkSimdFloat32 radiusSquared = radius * radius;
    const hkSimdFloat32 horizontal = radius * (two - radiusSquared).sqrt();
    hkSimdFloat32 sine, cosine;
    hkVector4Util::sinCos(sector, sine, cosine);
    normal.set(cosine * horizontal, sine * horizontal, (one - radiusSquared) * elevationSign, zero);
}
}   // namespace f4m_141805b00
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_DP1")
#pragma pop_macro("hkSse_DP2")
#pragma pop_macro("hkSse_DP3")
#pragma pop_macro("hkSse_cosCoeff0")
#pragma pop_macro("hkSse_cosCoeff1")
#pragma pop_macro("hkSse_cosCoeff2")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatOne")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkSse_floatTwo")
#pragma pop_macro("hkSse_fourOverPi")
#pragma pop_macro("hkSse_intOne")
#pragma pop_macro("hkSse_signMask")
#pragma pop_macro("hkSse_sinCoeff0")
#pragma pop_macro("hkSse_sinCoeff1")
#pragma pop_macro("hkSse_sinCoeff2")

// @f4 0x141805f50
namespace f4m_141805f50 {
// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (normalToOctahedron declaration)
struct hkGeometryProcessing
{
    static void normalToOctahedron(const hkVector4f& normal, hkVector4f& uv);
};

// src: PC_PDB_2019 0x141805f50
void hkGeometryProcessing::normalToOctahedron(const hkVector4f& normal, hkVector4f& uv)
{
    const hkSimdReal two = hkSimdReal::getConstant<HK_QUADREAL_2>();
    const hkSimdReal minusOne = hkSimdReal::getConstant<HK_QUADREAL_MINUS1>();
    const hkSimdReal angle = hkVector4Util::atan2(normal.getComponent<1>(), normal.getComponent<0>()) * two / hkSimdReal::getConstant<HK_QUADREAL_PI>();
    const hkSimdReal one = hkSimdReal::getConstant<HK_QUADREAL_1>();
    hkSimdReal zero;
    zero.setZero();

    hkSimdReal u;
    hkSimdReal v;
    if (normal.getComponent<2>().isLessZero())
    {
        const hkSimdReal sq = (one + normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            u.setSelect(angle.lessEqual(one), one - angle * sq, (two - angle) * sq - one);
            v.setSelect(angle.lessEqual(one), two - sq - u, two - sq + u);
        }
        else
        {
            u.setSelect(minusOne.lessEqual(angle), one + angle * sq, (angle + two) * sq - one);
            v.setSelect(minusOne.lessEqual(angle), sq - two + u, sq - two - u);
        }
    }
    else
    {
        const hkSimdReal sq = (one - normal.getComponent<2>()).sqrt();
        if (!angle.isLessZero())
        {
            v.setSelect(angle.less(one), angle * sq, (two - angle) * sq);
            u.setSelect(angle.less(one), sq - v, v - sq);
        }
        else
        {
            v.setSelect(minusOne.less(angle), angle * sq, (angle + two) * -sq);
            u.setSelect(minusOne.less(angle), v + sq, -(v + sq));
        }
    }

    uv.set(u + one, v + one, zero, zero);
    uv.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_2>());
}
}   // namespace f4m_141805f50
