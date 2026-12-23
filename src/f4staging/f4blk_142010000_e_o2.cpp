// src/f4staging/f4blk_142010000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14201e420
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14201e420 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

class hkaIndividualBlenderUtilities
{
public:
    static void computeBlendFactorAndWeights1(float& alphaOut, float& weightOut, float alpha, float weightL, float weightR);
};

// src: PC_PDB_2019 0x14201e420
void hkaIndividualBlenderUtilities::computeBlendFactorAndWeights1(float& alphaOut, float& weightOut, float alpha, float weightL, float weightR)
{
    hkSimdFloat32 blend; blend.setFromFloat(alpha);
    hkSimdFloat32 left; left.setFromFloat(weightL);
    hkSimdFloat32 right; right.setFromFloat(weightR);

    const hkVector4fComparison rightPositive = right.greaterZero();
    const hkVector4fComparison leftPositive = left.greaterZero();
    const hkVector4fComparison rightLess = right.less(left);

    // Blend factor when the right weight dominates.
    hkSimdFloat32 leftOverRight; leftOverRight.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(left, right);
    hkSimdFloat32 factorRight; factorRight.setSub(hkSimdFloat32::getConstant<HK_QUADREAL_1>(), (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - blend) * leftOverRight);
    // Blend factor when the left weight dominates.
    hkSimdFloat32 rightOverLeft; rightOverLeft.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(right, left);
    hkSimdFloat32 factorLeft; factorLeft.setMul(rightOverLeft, blend);

    hkSimdFloat32 factor; factor.setSelect(rightLess, factorLeft, factorRight);

    hkSimdFloat32 weight; weight.setAdd((hkSimdFloat32::getConstant<HK_QUADREAL_1>() - factor) * left, factor * right);

    hkSimdFloat32 alphaBoth; alphaBoth.setSelect(rightPositive, factor, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 alphaRightOnly; alphaRightOnly.setSelect(rightPositive, hkSimdFloat32::getConstant<HK_QUADREAL_1>(), blend);
    hkSimdFloat32 weightBoth; weightBoth.setSelect(rightPositive, weight, left);
    hkSimdFloat32 weightRightOnly; weightRightOnly.setSelect(rightPositive, right, hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkSimdFloat32 resultAlpha; resultAlpha.setSelect(leftPositive, alphaBoth, alphaRightOnly);
    hkSimdFloat32 resultWeight; resultWeight.setSelect(leftPositive, weightBoth, weightRightOnly);

    resultAlpha.store<1>(&alphaOut);
    resultWeight.store<1>(&weightOut);
}
}   // namespace f4m_14201e420
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14201eb70
namespace f4m_14201eb70 {

extern const __m128 DAT_142ead800;   // src: PC_PDB_2019 SMALLEST_MIN, -sqrt(1/2)
extern const __m128 DAT_142ead810;   // src: PC_PDB_2019 SMALLEST_RNG_INV, sqrt(2)/32766
extern const hkIntVector DAT_142dccd00;  // src: reasoned name, lanes equal to zero
extern const hkIntVector DAT_142dccd10;  // src: reasoned name, lanes equal to one
extern const hkIntVector DAT_142dccd20;  // src: reasoned name, lanes equal to two
extern const hkIntVector DAT_142dccd60;  // src: reasoned name, lanes equal to three

// src: PC_PDB_2019 0x14201eb70
class hkaQuantizedQuaternion
{
public:
    // Q14. Keep the masked values as raw lanes until both halves are combined.
    static __forceinline hkQuadFloat32 insertBits(hkVector4fComparisonParameter omitted,
        const hkQuadFloat32& component, const hkQuadFloat32& packed)
    {
        hkVector4fComparison keep;
        keep.setAndNot(hkVector4fComparison::convert(packed), omitted);
        hkVector4fComparison value;
        value.setAnd(omitted, hkVector4fComparison::convert(component));
        keep.setOr(value, keep);
        return keep.m_mask;
    }

    static void unpackQuaternions48(hkVector4f& dst0, hkVector4f& dst1, hkVector4f& dst2,
        hkVector4f& dst3, unsigned short const* const qq);
};

void hkaQuantizedQuaternion::unpackQuaternions48(hkVector4f& dst0, hkVector4f& dst1,
    hkVector4f& dst2, hkVector4f& dst3, unsigned short const* const qq)
{
    // Each load spans two packed rotations. Interleave matching 16-bit components.
    hkIntVector zero;
    zero.setZero();
    hkIntVector stream0;
    stream0.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(qq));
    hkIntVector stream1;
    stream1.loadNotAligned<4>(reinterpret_cast<const hkUint32*>(qq + 6));
    hkIntVector high1;
    high1.setMergeTail16(stream1, zero);
    hkIntVector high0;
    high0.setMergeTail16(stream0, zero);
    hkIntVector low0;
    low0.setMergeHead16(stream0, zero);
    hkIntVector group0;
    group0.setSelect<hkVector4ComparisonMask::MASK_XY>(high0, low0);
    hkIntVector rotated0;
    rotated0.setPermutation<hkVectorPermutation::WXYZ>(group0);
    hkVector4f one; one = g_vectorfConstants[HK_QUADREAL_1];
    hkIntVector low1;
    low1.setMergeHead16(stream1, zero);
    hkIntVector group1;
    group1.setSelect<hkVector4ComparisonMask::MASK_XY>(high1, low1);
    hkIntVector pairLow;
    pairLow.setMergeHead32(low0, low1);
    hkIntVector pairHigh;
    pairHigh.setMergeTail32(low0, low1);
    hkIntVector rotated1;
    rotated1.setPermutation<hkVectorPermutation::WXYZ>(group1);
    hkIntVector rotationLow;
    rotationLow.setMergeHead32(rotated0, rotated1);
    hkIntVector rotationHigh;
    rotationHigh.setMergeTail32(rotated0, rotated1);
    hkIntVector packedFirst;
    packedFirst.setMergeHead32(pairLow, rotationLow);
    hkIntVector packedThird;
    packedThird.setMergeHead32(pairHigh, rotationHigh);
    hkVector4f step; step = DAT_142ead810;
    hkIntVector packedSecond;
    packedSecond.setMergeTail32(pairLow, rotationLow);

    // The lower 15 bits of each word encode a component in [-1/sqrt(2), 1/sqrt(2)].
    hkIntVector slotLowBit;
    slotLowBit.setShiftRight16<15>(packedFirst);
    hkIntVector firstBits;
    firstBits.setShiftLeft16<1>(packedFirst);
    firstBits.setShiftRight16<1>(firstBits);
    hkVector4f first;
    firstBits.convertS32ToF32(first);
    hkVector4f bias; bias = DAT_142ead800;
    first.mul(step); first.add(bias);
    hkIntVector secondBits;
    secondBits.setShiftLeft16<1>(packedSecond);
    secondBits.setShiftRight16<1>(secondBits);
    hkVector4f second;
    secondBits.convertS32ToF32(second);
    second.mul(step); second.add(bias);

    // The top bits store a two-bit index and the sign of the missing component.
    hkIntVector slot;
    slot.setShiftRight16<15>(packedSecond);
    slot.setShiftLeft16<1>(slot);
    slot.setOr(slot, slotLowBit);
    hkIntVector thirdBits;
    thirdBits.setShiftLeft16<1>(packedThird);
    thirdBits.setShiftRight16<1>(thirdBits);
    hkIntVector signBit;
    signBit.setShiftRight16<15>(packedThird);
    signBit.setShiftLeft16<15>(signBit);
    hkVector4fComparison signIsClear = signBit.compareEqualS32(DAT_142dccd00);
    hkVector4fComparison signIsSet;
    signIsSet.setNot(signIsClear);
    hkVector4f third;
    thirdBits.convertS32ToF32(third);
    third.mul(step); third.add(bias);

    // Reconstruct the missing component using the unit length constraint.
    hkVector4f secondSq;
    secondSq.setMul(second, second);
    hkVector4f firstSq;
    firstSq.setMul(first, first);
    hkVector4f thirdSq;
    thirdSq.setMul(third, third);
    hkVector4f squareSum;
    squareSum.setAdd(secondSq, firstSq);
    squareSum.setAdd(squareSum, thirdSq);
    hkVector4f remaining;
    remaining.setSub(one, squareSum);

    // Q14. Refine the reciprocal square root before applying the stored sign.
    hkVector4f& magnitude = remaining;
    const __m128 estimate = _mm_rsqrt_ps(magnitude.m_quad);
    const __m128 halfEstimate = _mm_mul_ps(*(const __m128*)hkMath::hkSse_floatHalf, estimate);
    const __m128 normalizedSquare = _mm_mul_ps(_mm_mul_ps(estimate, magnitude.m_quad), estimate);
    hkVector4f inverseLength;
    inverseLength.m_quad = _mm_mul_ps(halfEstimate,
        _mm_sub_ps(*(const __m128*)hkMath::hkSse_floatThree, normalizedSquare));
    magnitude.setMul(magnitude, inverseLength);
    remaining.setFlipSign(remaining, signIsSet);

    // Insert the signed component at its original index in each lane.
    // Q14. Keep the partially restored Z vector available by reference for the W test.
    const hkVector4fComparison omittedX = slot.equalS32(DAT_142dccd00);
    const hkVector4fComparison omittedZ = slot.equalS32(DAT_142dccd20);
    hkVector4f selectX;
    selectX.m_quad = insertBits(omittedX, remaining.m_quad, first.m_quad);
    const hkVector4fComparison omittedY = slot.equalS32(DAT_142dccd10);
    hkVector4f partialZ;
    partialZ.m_quad = _mm_or_ps(_mm_andnot_ps(omittedZ.m_mask, second.getQuad()),
        _mm_and_ps(omittedZ.m_mask, remaining.m_quad));
    const hkVector4fComparison omittedW = slot.equalS32(DAT_142dccd60);
    hkVector4f partialY;
    partialY.m_quad = insertBits(omittedY, remaining.m_quad, second.m_quad);
    hkVector4f selectY;
    selectY.setSelect(omittedX, first, partialY);
    hkVector4f selectZ;
    selectZ.m_quad = insertBits(omittedW, third.m_quad, partialZ.getQuad());

    // Q14. Pair X and Y before restoring W. Repeat the W comparison inline
    // when keeping the original third component in the other lanes.
    hkVector4f xy01;
    xy01.m_quad = _mm_shuffle_ps(selectX.m_quad, selectY.m_quad, 0x44);
    hkVector4f xy23;
    xy23.m_quad = _mm_shuffle_ps(selectX.m_quad, selectY.m_quad, 0xEE);

    hkVector4fComparison insertedW;
    insertedW.setAnd(omittedW, hkVector4fComparison::convert(remaining.m_quad));
    const hkQuadFloat32 storedW = _mm_andnot_ps(
        slot.equalS32(DAT_142dccd60).m_mask, third.getQuad());
    hkVector4f selectW;
    selectW.m_quad = _mm_or_ps(insertedW.m_mask, storedW);

    hkVector4f zw01;
    zw01.m_quad = _mm_shuffle_ps(selectZ.m_quad, selectW.m_quad, 0x44);
    hkVector4f zw23;
    zw23.m_quad = _mm_shuffle_ps(selectZ.m_quad, selectW.m_quad, 0xEE);

    dst0.m_quad = _mm_shuffle_ps(xy01.m_quad, zw01.m_quad, 0x88);
    dst1.m_quad = _mm_shuffle_ps(xy01.m_quad, zw01.m_quad, 0xDD);
    dst2.m_quad = _mm_shuffle_ps(xy23.m_quad, zw23.m_quad, 0x88);
    dst3.m_quad = _mm_shuffle_ps(xy23.m_quad, zw23.m_quad, 0xDD);
}
}   // namespace f4m_14201eb70
