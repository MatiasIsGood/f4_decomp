// src/f4staging/f4blk_141800000_6_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418062f0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418062f0 {
// hkGeometryProcessing::computeTriangleQuality  // src: PC_PDB_2019 0x1418062f0
// Written after the Havok 2014.1.0 SDK (Common/Internal/GeometryProcessing/hkGeometryProcessing.h and .inl).
// Quality of a triangle: its doubled area times a constant, divided by the sum of its squared edge lengths; zero for a
// degenerate triangle (a sum below the epsilon).
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Internal/GeometryProcessing/hkGeometryProcessing.h (the members this file defines
// and uses); a private stand-in until include/ has the class
struct hkGeometryProcessing
{
    static hkSimdReal computeTriangleQuality(hkVector4Parameter p0, hkVector4Parameter p1, hkVector4Parameter p2);

    // src: Havok 2014.1.0 SDK, hkGeometryProcessing.inl
    static void crossOffset(hkVector4Parameter o, hkVector4Parameter a, hkVector4Parameter b, hkVector4& ret)
    {
        hkVector4 oa;
        oa.setSub(a, o);
        hkVector4 ob;
        ob.setSub(b, o);
        ret.setCross(oa, ob);
    }

    static hkSimdReal triangleArea2(hkVector4Parameter a, hkVector4Parameter b, hkVector4Parameter c)
    {
        hkVector4 crossOff;
        crossOffset(a, b, c, crossOff);
        return crossOff.length<3>();
    }
};

hkSimdReal hkGeometryProcessing::computeTriangleQuality(hkVector4Parameter p0, hkVector4Parameter p1, hkVector4Parameter p2)
{
    const hkSimdReal area4 = triangleArea2(p0, p1, p2) * hkSimdReal::fromFloat(3.4641016f);
    const hkSimdReal sum = p0.distanceToSquared(p1) + p1.distanceToSquared(p2) + p2.distanceToSquared(p0);

    hkSimdReal q = area4 / sum;
    q.zeroIfFalse(sum.greater(hkSimdReal::getConstant<HK_QUADREAL_EPS_SQRD>()));
    return q;
}
}   // namespace f4m_1418062f0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
