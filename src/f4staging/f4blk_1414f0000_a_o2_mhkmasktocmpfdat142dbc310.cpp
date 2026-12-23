// src/f4staging/f4blk_1414f0000_a_o2_mhkmasktocmpfdat142dbc310.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142dbc310
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414fa660
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414fa660 {
#define HK_MASKTOCMP_F DAT_142dbc310

// src: Havok 2014.1.0 SDK, Common/Base/Math/Vector4/hkVector4f.h

// src: PDB 1.10.155 (class, struct, member, method, parameter and enumeration names, bases, layouts, virtual slots
// and template arguments of the stand-in types; template parameter names (TShape, TCache, I0) are ours; bytes no
// member names are gaps named by their offset)
class hknpHeightFieldShape;
namespace hknpHeightFieldShapeUtils { template <int I0> struct HeightCacheT; }

namespace hknpHeightFieldShapeUtils
{
    // src: PDB 1.10.155 (the class template, from its instance hknpHeightFieldShapeUtils::QuadCollector<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> > (the parameter names are ours), the constructor, the members used, at their offsets, the size, 0x6d0, gaps named by their offset)
    template <class TShape, class TCache>
    struct QuadCollector
    {
        QuadCollector(const TShape* obj);

        const TShape* m_obj;
        unsigned char unknown008[0x6c8];
    };
}

namespace hknpHeightFieldShapeUtils
{
    // src: PDB 1.10.155 (the class template, from its instance hknpHeightFieldShapeUtils::TriangleEvaluator<hknpHeightFieldShape, hknpHeightFieldShapeUtils::HeightCacheT<3> > (the parameter names are ours), base, the constructor, the members used, at their offsets, the size, 0x6f0, gaps named by their offset)
    template <class TShape, class TCache>
    struct TriangleEvaluator : public hknpHeightFieldShapeUtils::QuadCollector<TShape, TCache>
    {
        TriangleEvaluator(const TShape* obj);

        hkVector4f m_heights;
        unsigned short m_shapeTag;
        unsigned int m_triangleFlip;
        unsigned char unknown6e8[0x8];

        hkVector4f evalHeightAndDiffHeight(const hkVector4f& fracPos);
    };
}

namespace hknpHeightFieldShapeUtils
{

// src: PDB 1.10.155 0x1414e83e0
// @f4-second-body 0x1414e83e0
// __forceinline: plain inline leaves the call here (measured); the library marks such helpers to inline
__forceinline hkVector4f evalQuadTriangles(const hkVector4f& fracPos, const hkVector4f& samp, const hkVector4fComparison& flipMask)
{
    hkVector4f permSamp;
    permSamp.setPermutation<hkVectorPermutation::ZWXY>(samp);

    hkVector4f flippedSamples;
    flippedSamples.setSelect(flipMask, samp, permSamp);

    hkSimdFloat32 u = fracPos.getComponent<0>();
    hkSimdFloat32 v;

    hkVector4f oneMinusFrac;
    oneMinusFrac.setSub(hkVector4f::getConstant<HK_QUADREAL_1>(), fracPos);

    hkVector4f flippedFrac;
    flippedFrac.setSelect(flipMask, fracPos, oneMinusFrac);

    v = flippedFrac.getComponent<2>();

    hkVector4fComparison cmp;
    cmp = u.greater(v);

    hkVector4f c1;
    c1.set(flippedSamples.getComponent<3>() - flippedSamples.getComponent<2>(),
           flippedSamples.getComponent<2>() - flippedSamples.getComponent<0>(),
           hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f c2;
    c2.set(flippedSamples.getComponent<1>() - flippedSamples.getComponent<0>(),
           flippedSamples.getComponent<3>() - flippedSamples.getComponent<1>(),
           hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f Ds;
    Ds.setSelect(cmp, c2, c1);

    hkSimdFloat32 dhdx = Ds.getComponent<0>();
    hkSimdFloat32 dhdz = Ds.getComponent<1>();

    hkSimdFloat32 height = flippedSamples.getComponent<0>() + dhdx * u + v * dhdz;

    dhdz.setSelect(flipMask, dhdz, -dhdz);

    hkVector4f result;
    result.set(dhdx, hkSimdFloat32::getConstant<HK_QUADREAL_0>(), dhdz, height);
    return result;
}

// src: PC_PDB_2019 0x1414fa660
template <>
hkVector4f TriangleEvaluator<hknpHeightFieldShape, HeightCacheT<3> >::evalHeightAndDiffHeight(const hkVector4f& fracPos)
{
    hkVector4fComparison flipSelect;
    flipSelect.set(m_triangleFlip ? hkVector4ComparisonMask::MASK_XYZW : hkVector4ComparisonMask::MASK_NONE);

    return evalQuadTriangles(fracPos, m_heights, flipSelect);
}

}
}   // namespace f4m_1414fa660
#pragma pop_macro("HK_MASKTOCMP_F")
