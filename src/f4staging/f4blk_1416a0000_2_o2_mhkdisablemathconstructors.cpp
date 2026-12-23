// src/f4staging/f4blk_1416a0000_2_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416a2f20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416a2f20 {
// src: Havok 2013.2.0 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.cpp:162 + PC_PDB_2019 0x1416a2f20
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif

// src: Havok 2013.2.0 Geometry/Collide/Algorithms/Triangle/hkcdTriangleUtil.h
namespace hkcdTriangleUtil
{
	void calcBarycentricCoordinatesDeprecated(hkVector4Parameter pos, hkVector4Parameter t0, hkVector4Parameter t1, hkVector4Parameter t2, hkVector4& result);
}

// Previous version for computing barycentric coordinates, now deprecated.
void hkcdTriangleUtil::calcBarycentricCoordinatesDeprecated(hkVector4Parameter pos, hkVector4Parameter t0, hkVector4Parameter t1, hkVector4Parameter t2, hkVector4& result)
{
	hkVector4 R, Q;
	Q.setSub(t0, t1);
	R.setSub(t2, t1);

	const hkReal QQ = Q.lengthSquared<3>().getReal();
	const hkReal RR = R.lengthSquared<3>().getReal();
	const hkReal QR = R.dot<3>(Q).getReal();

	const hkReal QQRR = QQ * RR;
	const hkReal QRQR = QR * QR;
	const hkReal Det = (QQRR - QRQR);

	if ( Det > 0.0f )
	{
		const hkReal invDet = 1.0f / Det;

		hkVector4 relPos; relPos.setSub( t1, pos );
		hkReal sq = relPos.dot<3>(Q).getReal();
		hkReal sr = relPos.dot<3>(R).getReal();

		hkReal q = (sr * QR - RR * sq);
		hkReal r = (sq * QR - QQ * sr);

		result(0) = invDet * q;
		result(1) = invDet * (Det - q - r);
		result(2) = invDet * r;
		return;
	}

	hkVector4 S;
	S.setSub( t0, t2 );
	const hkReal SS = S.lengthSquared<3>().getReal();

	if ( QQ >= RR )
	{
		if ( SS >= QQ )
		{
			result(1) = 0.0f;
			if ( SS > 0.0f )
			{
				hkVector4 relPos; relPos.setSub( pos, t2 );
				hkReal p = relPos.dot<3>(S).getReal();
				result(0) = p / SS;
				result(2) = 1.0f - result(0);
				return;
			}
			result(0) = 0.0f;
			result(2) = 0.0f;
			return;
		}
		else
		{
			hkVector4 relPos; relPos.setSub( pos, t1 );
			hkReal p = relPos.dot<3>(Q).getReal();
			result(0) = p / QQ;
			result(1) = 1.0f - result(0);
			result(2) = 0.0f;
			return;
		}
	}
	else
	{
		if ( SS >= RR )
		{
			hkVector4 relPos; relPos.setSub( pos, t2 );
			hkReal p = relPos.dot<3>(S).getReal();
			result(0) = p / SS;
			result(1) = 0.0f;
			result(2) = 1.0f - result(0);
			return;
		}
		else
		{
			hkVector4 relPos; relPos.setSub( pos, t1 );
			hkReal p = relPos.dot<3>(R).getReal();
			result(0) = 0.0f;
			result(2) = p / RR;
			result(1) = 1.0f - result(2);
			return;
		}
	}
}
}   // namespace f4m_1416a2f20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
