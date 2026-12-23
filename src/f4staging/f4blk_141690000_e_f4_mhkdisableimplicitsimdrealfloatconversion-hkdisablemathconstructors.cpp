// src/f4staging/f4blk_141690000_e_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14169ef90
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_14169ef90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Q14: stand-in for the SDK's pseudo-random generator (no shared header declares it): seed and current value at
// 0x0 and 0x4, size 0x8; the inline constructor sets both from the seed, as the two stores before the call show.
class hkPseudoRandomGenerator
{
public:
	hkPseudoRandomGenerator(int s)
	{
		m_seed = hkUint32(s);
		m_current = m_seed;
	}
	void getRandomVector01( hkVector4& vecOut );
private:
	hkUint32 m_seed;
	hkUint32 m_current;
};

// src: PC_PDB_2019 0x14169ef90
// Mean and covariance of a triangle soup: each triangle contributes its centroid weighted by its area.
void getMeanAndCovariance(const float* vertexArray, int numVertices, int striding, hkMatrix3f& cov, hkVector4f& mu, hkBool perturb)
{
	hkSimdReal totalArea; totalArea.setZero();
	const int numTriangles = numVertices / 3;
	hkVector4 mean; mean.setZero();
	hkArray<hkVector4> mbuffer;
	hkVector4* m = mbuffer.expandBy(numTriangles);

	cov.setZero();

	const float* v = vertexArray;
	int j, k;
	for (int i = 0; i < numTriangles; i++)
	{
		hkVector4 p, q, r;
		p.load<3>(v);
		v = hkAddByteOffsetConst(v, striding);
		q.load<3>(v);
		v = hkAddByteOffsetConst(v, striding);
		r.load<3>(v);
		v = hkAddByteOffsetConst(v, striding);

		hkVector4 e0, e1;
		hkSimdReal area;
		if (perturb)
		{
			hkPseudoRandomGenerator prng(numVertices);
			hkVector4 randvec;
			prng.getRandomVector01(randvec);
			hkVector4 pp; pp.setAddMul(p, randvec, hkSimdReal::fromFloat(0.01f));
			e0.setSub(pp, q);
			e1.setSub(p, r);
			hkVector4 n; n.setCross(e0, e1);
			area = n.length<3>() * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
		}
		else
		{
			e0.setSub(p, q);
			e1.setSub(p, r);
			hkVector4 n; n.setCross(e0, e1);
			area = n.length<3>() * hkSimdReal::getConstant<HK_QUADREAL_INV_2>();
		}

		if (area.isGreaterZero())
		{
			hkVector4 mh;
			mh.setAdd(p, q);
			mh.add(r);
			mh.mul(hkSimdReal::getConstant<HK_QUADREAL_INV_3>());
			totalArea.add(area);
			m[i] = mh;
			mean.addMul(area, m[i]);
			const hkReal Ak = area.getReal();
			for (j = 0; j < 3; j++) for (k = 0; k < 3; k++) cov(j,k) += Ak * (9.0f * m[i](j) * m[i](k) + p(j)*p(k) + q(j)*q(k) + r(j)*r(k));
		}
		else
		{
			m[i].setAdd(p, q);
			m[i].add(r);
			m[i].mul(hkSimdReal::getConstant<HK_QUADREAL_INV_3>());
			for (j = 0; j < 3; j++) for (k = 0; k < 3; k++) cov(j,k) += (p(j)*p(k) + q(j)*q(k) + r(j)*r(k));
		}
	}

	if (totalArea.isLessEqualZero())
	{
		mu.setZero();
		cov.setIdentity();
		return;
	}

	hkSimdReal invArea; invArea.setReciprocal(totalArea);
	mean.mul(invArea);
	const hkReal ta = totalArea.getReal();
	for (j = 0; j < 3; j++) for (k = 0; k < 3; k++) cov(j,k) = (cov(j,k) * (1.0f / 12.0f)) - (mean(j) * mean(k)) * ta;
	mu = mean;
}
}   // namespace f4m_14169ef90
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
