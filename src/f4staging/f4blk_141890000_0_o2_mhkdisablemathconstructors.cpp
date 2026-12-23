// src/f4staging/f4blk_141890000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418905d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418905d0 {
// src: PC_PDB_2019 0x1418905d0
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: PC_PDB_2019 0x1418905d0
void projectPointOntoTwoPlanes(
    const hkVector4f& x,
    const hkVector4f& plane1,
    const hkVector4f& plane2,
    hkVector4f& lambdas,
    hkVector4f* __restrict intersectingPointOut)
{
    hkVector4f plane3;
    plane3.setCross(plane1, plane2);

    hkVector4f r0;
    r0.setCross(plane2, plane3);

    hkVector4f r1;
    r1.setCross(plane3, plane1);

    hkSimdFloat32 determinant = plane3.lengthSquared<3>();
    hkSimdFloat32 dinv;
    dinv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(determinant);

    hkMatrix3f mInv;
    mInv.getColumn<0>().setMul(dinv, r0);
    mInv.getColumn<1>().setMul(dinv, r1);
    mInv.getColumn<2>().setMul(dinv, plane3);

    hkMatrix3f mInvT;
    mInvT._setTranspose(mInv);

    hkVector4f rhs;
    rhs.set(
        -plane1.getComponent<3>(),
        -plane2.getComponent<3>(),
        x.dot<3>(plane3),
        hkSimdFloat32::getConstant<HK_QUADREAL_0>());

    hkVector4f result;
    result._setRotatedDir(mInv, rhs);

    hkVector4f diff;
    diff.setSub(x, result);

    lambdas._setRotatedDir(mInvT, diff);
    *intersectingPointOut = result;
}
}   // namespace f4m_1418905d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141890830
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141890830 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 (Common/Base/Algorithm/Collide/LineSegment/hkLineSegmentUtil.h:15-46)
class hkLineSegmentUtil
{
public:
	enum
	{
		CLSLS_POINTA_START = 1,
		CLSLS_POINTA_END   = 2,
		CLSLS_POINTB_START = 4,
		CLSLS_POINTB_END   = 8
	};

	struct ClosestLineSegLineSegResult
	{
		hkVector4 m_closestPointA;
		hkVector4 m_closestAminusClosestB;
		hkPadSpu<hkReal> m_distanceSquared;
		hkSimdReal m_t;
		hkSimdReal m_u;
	};

	static int __cdecl closestLineSegLineSeg(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, ClosestLineSegLineSegResult& result);
};

int __cdecl hkLineSegmentUtil::closestLineSegLineSeg(hkVector4Parameter A, hkVector4Parameter dA, hkVector4Parameter B, hkVector4Parameter dB, ClosestLineSegLineSegResult& result)
{
	hkVector4 segDelta; segDelta.setSub(B, A);

	const hkSimdReal dotAB = dA.dot<3>(dB);
	const hkSimdReal dotADelta = dA.dot<3>(segDelta);
	const hkSimdReal dotBDelta = dB.dot<3>(segDelta);

	const hkSimdReal lenSqA = dA.lengthSquared<3>();
	const hkSimdReal lenSqB = dB.lengthSquared<3>();

	hkSimdReal paramA, paramB;
	int flags;

	hkSimdReal det; det.setAbs(lenSqA * lenSqB - dotAB * dotAB);

	{
		paramA = dotADelta * lenSqB - dotBDelta * dotAB;

		if (paramA * det >= det * det)
		{
			paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags = CLSLS_POINTA_START;
		}
		else if (paramA.isLessEqualZero())
		{
			paramA.setZero();
			flags = CLSLS_POINTA_END;
		}
		else
		{
			const hkSimdReal tol = (lenSqA * lenSqB + dotAB * dotAB) * (hkSimdReal::getConstant<HK_QUADREAL_EPS>() * hkSimdReal::getConstant<HK_QUADREAL_8>());
			if (det > tol)
			{
				paramA.div(det);
				flags = 0;
			}
			else
			{
				paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
				flags = CLSLS_POINTA_START;
			}
		}
	}

	{
		paramB = paramA * dotAB - dotBDelta;

		if (paramB >= lenSqB)
		{
			paramB = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags = CLSLS_POINTB_START;
		}
		else if (paramB.isLessEqualZero())
		{
			paramB.setZero();
			flags = CLSLS_POINTB_END;
		}
		else
		{
			paramB.div(lenSqB);
			goto finish;
		}
	}

	{
		paramA = paramB * dotAB + dotADelta;
		if (paramA.isLessEqualZero())
		{
			paramA.setZero();
			flags |= CLSLS_POINTA_END;
		}
		else if (paramA >= lenSqA)
		{
			paramA = hkSimdReal::getConstant<HK_QUADREAL_1>();
			flags |= CLSLS_POINTA_START;
		}
		else
		{
			paramA.div(lenSqA);
		}
	}

finish:
	result.m_t = paramA;
	result.m_u = paramB;

	hkVector4 ptA; ptA.setAddMul(A, dA, paramA);
	hkVector4 ptB; ptB.setAddMul(B, dB, paramB);

	hkVector4 sep; sep.setSub(ptA, ptB);
	result.m_closestAminusClosestB = sep;
	result.m_closestPointA = ptA;
	const hkSimdReal distSq = sep.lengthSquared<3>();
	distSq.store<1>(&(hkReal&)result.m_distanceSquared);
	return flags;
}
}   // namespace f4m_141890830
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
