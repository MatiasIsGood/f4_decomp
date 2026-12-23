// src/f4staging/f4blk_1417b0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417b8af0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1417b8af0 {
// src: rebuilt from the listing, PDB line map and PDB layouts (hkcdRayCastTriangle.inl is not in the SDK tree); the dot3_3vs3 and transpose steps follow Havok 2014 SDK Common/Base/Math/Vector/hkVector4Util.inl:1023-1032 and Types/Sse/hkSseMathTypes.h:136-141
// target: hkcdRayCastTriangle::fastUsingZeroTolerance (name from PDB 1.10.155 / Havok 2014 SDK hkcdRayCastTriangle.h:68)
#define hkSse_floatTwo DAT_142db9e90
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

struct hkcdRayCastResult
{
	enum Enum { NO_HIT = 0, BACK_FACE_HIT = 1 << 0, FRONT_FACE_HIT = 1 << 1, INSIDE_HIT = 1 << 2 };   // src: Havok 2014 SDK Geometry/Internal/Types/hkcdRay.h:111
	unsigned int m_value;   // 0x0
	hkcdRayCastResult(Enum e) { m_value = e; }
	explicit hkcdRayCastResult(int v) { m_value = (unsigned int)v; }   // src: hkcdRay.h:131-132
};
struct hkcdRay
{
	hkVector4f m_origin;   // 0x0
	hkVector4f m_direction;   // 0x10
	hkVector4f m_invDirection;   // 0x20
};
struct hkcdRayQueryFlags
{
	enum Enum {};
};

extern const signed char DAT_14382ff30[];

namespace hkcdRayCastTriangle { hkcdRayCastResult fastUsingZeroTolerance(const hkcdRay& ray, const hkVector4f& vA, const hkVector4f& vB, const hkVector4f& vC,
		hkFlags<hkcdRayQueryFlags::Enum, unsigned int> flags, hkSimdFloat32& fractionInOut, hkVector4f& nonUnitNormalOut)
	{
		hkVector4f vAB; vAB.setSub(vB, vA);
		hkVector4f vCA; vCA.setSub(vA, vC);
		hkVector4f vN; vN.setCross(vAB, vCA);
		hkVector4f vAP; vAP.setSub(ray.m_origin, vA);
		hkSimdFloat32 d = vAP.dot<3>(vN);
		hkVector4f end0; end0.setAddMul(vAP, ray.m_direction, fractionInOut);
		hkSimdFloat32 e = end0.dot<3>(vN);
		hkSimdFloat32 de = d * e;
		if (de.isGreaterEqualZero())
		{
			return hkcdRayCastResult(hkcdRayCastResult::NO_HIT);
		}
		hkSimdFloat32 dme = d - e;
		hkSimdFloat32 fraction; fraction.setDiv<HK_ACC_23_BIT, HK_DIV_IGNORE>(d, dme);
		nonUnitNormalOut.setFlipSign(vN, d);
		hkVector4f vBC; vBC.setSub(vC, vB);
		hkVector4f c0; c0.setCross(vAB, ray.m_direction);
		hkVector4f c1; c1.setCross(vBC, ray.m_direction);
		hkVector4f c2; c2.setCross(vCA, ray.m_direction);
		fractionInOut = fraction * fractionInOut;
		hkVector4f s0; s0.setAdd(vA, vB);
		hkVector4f s1; s1.setAdd(vB, vC);
		hkVector4f s2; s2.setAdd(vC, vA);
		hkVector4f o2; o2.setAdd(ray.m_origin, ray.m_origin);
		hkVector4f r0; r0.setSub(o2, s0);
		hkVector4f r1; r1.setSub(o2, s1);
		hkVector4f r2; r2.setSub(o2, s2);
		hkVector4f m0; m0.setMul(r0, c0);
		hkVector4f m1; m1.setMul(r1, c1);
		hkVector4f m2; m2.setMul(r2, c2);
		const hkQuadFloat32 _tmp = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
		const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, _MM_SHUFFLE(3,2,1,0));
		m0.m_quad = _mm_movelh_ps(_tmp, m2.m_quad);
		m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, _tmp), m2.m_quad, _MM_SHUFFLE(3,1,1,0));
		m2.m_quad = _ctmp;
		hkVector4f dots; dots.setAdd(m0, m1);
		dots.add(m2);
		int mask = dots.lessZero().getMask();
		int maskIndex = (flags.get() & 3) * 16 + mask;
		return hkcdRayCastResult((int)DAT_14382ff30[maskIndex]);
	}
}
}   // namespace f4m_1417b8af0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatTwo")
