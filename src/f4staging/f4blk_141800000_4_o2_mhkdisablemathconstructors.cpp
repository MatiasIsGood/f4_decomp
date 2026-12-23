// src/f4staging/f4blk_141800000_4_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141804100
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("g_vectorfConstants")
namespace f4m_141804100 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define g_vectorfConstants DAT_143828450

class hkGeometryProcessing {
public:
    static hkSimdFloat32 squaredDistanceFromPointToTriangle(const hkVector4f &p,
        const hkVector4f &p0, const hkVector4f &p1, const hkVector4f &p2,
        hkVector4f &normalOut, hkVector4f *baryOut);
};

// src: PC_PDB_2019 0x141804100
hkSimdFloat32 hkGeometryProcessing::squaredDistanceFromPointToTriangle(
    const hkVector4f &p, const hkVector4f &p0, const hkVector4f &p1, const hkVector4f &p2,
    hkVector4f &normalOut, hkVector4f *baryOut) {
    const hkVector4f &one = hkVector4f::getConstant<HK_QUADREAL_1>();
    hkSimdFloat32 distance;
    hkVector4f point;
    point.setXYZ_W(p, one);
    hkVector4f edge01, edge02, plane;
    edge01.setSub(p1, p0);
    edge02.setSub(p2, p0);
    hkVector4f face;
    face.setCross(edge01, edge02);
    plane.setMul(face, face.lengthInverse<3>());
    hkVector4f facePoint = p0;
    facePoint.mul(plane);
    plane.setW(-facePoint.horizontalAdd<3>());
    distance = plane.dot<4>(point);
    hkVector4f projected, orientedNormal;
    projected.setSubMul(point, plane, distance);
    orientedNormal.setFlipSign(plane, distance);
    hkVector4f areaTolerance;
    areaTolerance.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
    hkVector4f offset0, offset1, offset2;
    offset0.setSub(p0, projected);
    offset1.setSub(p1, projected);
    offset2.setSub(p2, projected);
    hkVector4f cross0, cross1, cross2, areas;
    hkVector4UtilImpl<float>::cross_3vs1(offset0, offset1, offset2, plane, cross0, cross1, cross2);
    hkVector4UtilImpl<float>::dot3_3vs3(cross2, offset1, cross0, offset2, cross1, offset0, areas);
    if (baryOut) {
        baryOut->setMul(areas, areas.horizontalAdd<3>().reciprocal());
    }
    const hkVector4f &epsilon = hkVector4f::getConstant<HK_QUADREAL_EPS>();
    if (areas.greater(areaTolerance).allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
        normalOut = orientedNormal;
        return distance * distance;
    }
    hkVector4f edge12, edge20;
    edge01.setSub(p1, p0);
    edge12.setSub(p2, p1);
    edge20.setSub(p0, p2);
    hkVector4f from0, from1, from2;
    from0.setSub(point, p0);
    from1.setSub(point, p1);
    from2.setSub(point, p2);
    hkVector4f projections, lengths, fractions;
    hkVector4UtilImpl<float>::dot3_3vs3(from0, edge01, from1, edge12, from2, edge20, projections);
    hkVector4UtilImpl<float>::dot3_3vs3(edge01, edge01, edge12, edge12, edge20, edge20, lengths);
    lengths.setMax(lengths, epsilon);
    hkVector4f invLengths;
    invLengths.setReciprocal(lengths);
    fractions.setMul(invLengths, projections);
    fractions.setClampedZeroOne(fractions);
    hkVector4f squared;
    hkVector4f residual[3] = {from0, from1, from2};
    residual[0].subMul(edge01, fractions.getComponent<0>());
    residual[1].subMul(edge12, fractions.getComponent<1>());
    residual[2].subMul(edge20, fractions.getComponent<2>());

    hkVector4UtilImpl<float>::dot3_3vs3(residual[0], residual[0], residual[1], residual[1], residual[2], residual[2], squared);
    hkSimdFloat32 closest = squared.horizontalMin<3>();
    int edge = squared.findComponent<3>(closest);
    hkVector4f direction = residual[edge];
    if (baryOut) {
        hkVector4f complement, zero;
        complement.setSub(one, fractions);
        zero.setZero();
        hkMatrix3f weights;
        weights.setRows(complement, fractions, zero);
        hkVector4f edge1Weights, edge2Weights;
        edge1Weights.setPermutation<hkVectorPermutation::ZXYZ>(weights.getColumn<1>());
        edge2Weights.setPermutation<hkVectorPermutation::YZXZ>(weights.getColumn<2>());
        const hkVector4f result[3] = {weights.getColumn<0>(), edge1Weights, edge2Weights};
        *baryOut = result[edge];
    }
    normalOut = direction;
    return closest;
}
}   // namespace f4m_141804100
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141804590
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141804590 {
// rebuilt from the listing and PDB layouts (hkGeometryProcessing::nearestDistanceBetweenLines)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif

// src: PC_PDB_2019 0x141804590
hkSimdFloat32 FUN_141804590(hkVector4f const & a0, hkVector4f const & a1, hkVector4f const & b0, hkVector4f const & b1, hkSimdFloat32 & u, hkSimdFloat32 & v)
{
	hkVector4f d2; d2.setSub(b1, b0);
	hkVector4f d1; d1.setSub(a1, a0);
	hkVector4f r = b0; r.sub(a0);
	const hkSimdFloat32 b = d2.dot<3>(d1);
	const hkSimdFloat32 d = r.dot<3>(d1);
	const hkSimdFloat32 e = r.dot<3>(d2);
	const hkSimdFloat32 a = d1.dot<3>(d1);
	const hkSimdFloat32 c = d2.dot<3>(d2);
	hkSimdFloat32 det = c * a + (-(b * b));
	hkSimdFloat32 absDet; absDet.setAbs(det);
	hkSimdFloat32 res;
	const hkSimdFloat32 eps = hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();
	if (absDet.isGreater(eps))
	{
		hkSimdFloat32 num = d * (-b) + e * a;
		hkSimdFloat32 vv; vv.setDiv(-num, det);
		vv.setClampedZeroOne(vv);
		v = vv;
		hkVector4f pB; pB.setAddMul(b0, d2, vv);
		hkVector4f t; t.setSub(a0, pB);
		hkSimdFloat32 q; q.setDiv(t.dot<3>(d1), d1.dot<3>(d1));
		hkSimdFloat32 uu; uu.setZero(); uu.setMax(uu, uu); uu = -q;
		uu.setClampedZeroOne(uu);
		u = uu;
		hkVector4f pA; pA.setAddMul(a0, d1, uu);
		hkVector4f dd; dd.setSub(pA, pB);
		res = dd.lengthSquared<3>().sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
	}
	else
	{
		u.setZero();
		v.setZero();
		res = hkSimdFloat32::getConstant<HK_QUADREAL_MAX>();
	}
	return res;
}
}   // namespace f4m_141804590
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
