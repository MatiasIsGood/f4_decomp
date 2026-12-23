// src/f4staging/f4blk_142010000_3_o2_mhkdisablemathconstructors-hkmasktocmpfdat142ead2c0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142ead2c0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int HK_MASKTOCMP_F[16 * 4];

// @f4 0x142013da0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
#pragma push_macro("hkVector4Comparison_maskToLastIndex")
namespace f4m_142013da0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142ead2c0
#define hkVector4Comparison_maskToLastIndex DAT_142dcab90
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0


extern "C" const float DAT_142ead3c0;

// src: PC_PDB_2019 0x142013da0
class hkaParameterizeAnimationUtil
{
protected:
    static hkResult fitCircle(const hkVector4f* points, int numPoints,
                              const hkVector4f& sideAxis, const hkVector4f& forwardAxis,
                              hkVector4f& centerOut, float& radiusOut);
};

hkResult hkaParameterizeAnimationUtil::fitCircle(const hkVector4f* points, int numPoints,
                                                const hkVector4f& sideAxis,
                                                const hkVector4f& forwardAxis,
                                                hkVector4f& centerOut, float& radiusOut)
{
    // src: reasoned names for the centroid and centered coordinate moments.
    hkVector4f centroid;
    centroid.setZero();
    for (int i = 0; i < numPoints; ++i)
    {
        centroid.add(points[i]);
    }

    hkSimdFloat32 inverseCount;
    inverseCount.setFromInt32(numPoints);
    inverseCount.setReciprocal(inverseCount);
    centroid.mul(inverseCount);

    const int sideIndex = sideAxis.getIndexOfMaxAbsComponent<3>();
    const int forwardIndex = forwardAxis.getIndexOfMaxAbsComponent<3>();

    hkSimdFloat32 sumXX, sumXY, sumYY, sumXXX, sumYYY, sumXYY, sumXXY;
    sumXX.setZero();
    sumXY.setZero();
    sumYY.setZero();
    sumXXX.setZero();
    sumYYY.setZero();
    sumXYY.setZero();
    sumXXY.setZero();

    for (int i = 0; i < numPoints; ++i)
    {
        hkVector4f offset;
        offset.setSub(points[i], centroid);
        const hkSimdFloat32 x = offset.getComponent(sideIndex);
        const hkSimdFloat32 y = offset.getComponent(forwardIndex);
        const hkSimdFloat32 xxx = x * (x * x);
        const hkSimdFloat32 xx = x * x;
        const hkSimdFloat32 yyy = y * (y * y);
        const hkSimdFloat32 yy = y * y;
        sumXXX.add(xxx);
        sumXY.add(y * x);
        sumYYY.add(yyy);
        sumYY.add(yy);
        sumXX.add(xx);
        sumXYY.add(y * (y * x));
        sumXXY.add(x * (y * x));
    }

    // src: reasoned name for the determinant of the circle fit's normal equations.
    const hkSimdFloat32 determinant = sumYY * sumXX - sumXY * sumXY;
    const float determinantTolerance = DAT_142ead3c0;
    hkResult result;
    if (!determinant.isGreaterEqual(hkSimdFloat32::fromFloat(determinantTolerance)))
    {
        result = HK_FAILURE;
        radiusOut = 3.40282e+38f;
        centerOut.setZero();
        return result;
    }

    result = HK_SUCCESS;
    const hkSimdFloat32 half = hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
    const hkSimdFloat32 sideMoment = (sumXYY + sumXXX) * half;
    const hkSimdFloat32 forwardMoment = (sumXXY + sumYYY) * half;

    hkSimdFloat32 inverseDeterminant;
    inverseDeterminant.setReciprocal(determinant);
    const hkSimdFloat32 centerX = (sumYY * sideMoment - sumXY * forwardMoment) * inverseDeterminant;
    const hkSimdFloat32 centerY = (sumXX * forwardMoment - sumXY * sideMoment) * inverseDeterminant;
    hkVector4f center;
    center.set(centerX, centerY, centerX, centerY);
    center.add(centroid);
    center.zeroComponent<2>();
    centerOut = center;
    centerOut.zeroComponent<3>();
    const hkSimdFloat32 radiusSquared = centerY * centerY + centerX * centerX +
                                        (sumYY + sumXX) * inverseCount;
    radiusOut = radiusSquared.sqrt().getReal();
    return result;
}
}   // namespace f4m_142013da0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
#pragma pop_macro("hkVector4Comparison_maskToLastIndex")
