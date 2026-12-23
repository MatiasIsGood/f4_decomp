// src/f4staging/f4blk_141df0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141df83f0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141df83f0 {
// Havok cloth was built without the math constructors: a copy of an hkVector4f is a plain 16-byte copy.
#define HK_DISABLE_MATH_CONSTRUCTORS

// Four lanes of 1.19209290e-7f (FLT_EPSILON): added to the squared lengths before the reciprocal square root.
extern const hkVector4f DAT_143865680;

class hclShape
{
private:
	// Normalizes four vectors to unit length (3D) and collects their lengths, one per lane.
	static void _batchNormalizeWithLength3(hkVector4f& v1, hkVector4f& v2, hkVector4f& v3, hkVector4f& v4, hkVector4f& length);
};

// src: PC_PDB_2019 0x141df83f0
void hclShape::_batchNormalizeWithLength3(hkVector4f& v1, hkVector4f& v2, hkVector4f& v3, hkVector4f& v4, hkVector4f& length)
{
	hkVector4f a = v2;
	hkVector4f b = v3;
	hkVector4f c = v4;

	// The squares of the four vectors, each taken from a copy so the originals stay intact.
	// Q14: squared in the order 1, 3, 2, 4; this is the order the compiler schedules them in.
	hkVector4f s1 = v1; s1.mul(s1);
	hkVector4f s3 = b; s3.mul(s3);
	hkVector4f s2 = a; s2.mul(s2);
	hkVector4f s4 = c; s4.mul(s4);

	// Transpose the squares: the x, y and z components of the four vectors, one component per lane.
	hkVector4f lengthSq;
	{
		__m128 tmp3, tmp2, tmp1, tmp0;
		tmp0 = _mm_shuffle_ps(s1.m_quad, s2.m_quad, 0x44); tmp2 = _mm_shuffle_ps(s1.m_quad, s2.m_quad, 0xEE);
		tmp1 = _mm_shuffle_ps(s3.m_quad, s4.m_quad, 0x44); tmp3 = _mm_shuffle_ps(s3.m_quad, s4.m_quad, 0xEE);
		s1.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0x88); s2.m_quad = _mm_shuffle_ps(tmp0, tmp1, 0xDD); s3.m_quad = _mm_shuffle_ps(tmp2, tmp3, 0x88);
	}
	lengthSq.setAdd(s1, s2);
	lengthSq.add(s3);

	// Squared lengths: guard against zero before the reciprocal square root.
	lengthSq.add(DAT_143865680);

	// Reciprocal square root with one Newton step, zero where the length is not positive.
	hkVector4f invLength;
	invLength.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(lengthSq);

	// The lengths, and every vector scaled by its own inverse length (lane 0 for v1 ... lane 3 for v4).
	lengthSq.mul(invLength);
	v1.setMul(v1, invLength.getComponent<0>());
	v2.setMul(a, invLength.getComponent<1>());
	v3.setMul(b, invLength.getComponent<2>());
	v4.setMul(c, invLength.getComponent<3>());
	length = lengthSq;
}
}   // namespace f4m_141df83f0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
