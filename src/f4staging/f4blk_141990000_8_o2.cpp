// src/f4staging/f4blk_141990000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141998a40
namespace f4m_141998a40 {
extern const __m128 DAT_143828570;

void FUN_141998a40(const __m128* a, const __m128* b, __m128* out)
{
    __m128 va = *a;
    __m128 vb = *b;

    __m128 vaShuf = _mm_shuffle_ps(va, va, 0xc9);
    __m128 prod = _mm_mul_ps(vb, va);
    __m128 vbShuf = _mm_shuffle_ps(vb, vb, 0xc9);

    __m128 prodHi = _mm_shuffle_ps(prod, prod, 0x55);
    __m128 vaW = _mm_shuffle_ps(va, va, 0xff);
    __m128 cross = _mm_mul_ps(vbShuf, va);
    cross = _mm_sub_ps(cross, _mm_mul_ps(vaShuf, vb));

    __m128 prodLo = _mm_shuffle_ps(prod, prod, 0);
    __m128 prodZ = _mm_shuffle_ps(prod, prod, 0xaa);
    prodHi = _mm_add_ps(prodHi, prodLo);

    __m128 wSq = _mm_mul_ps(vaW, vaW);
    cross = _mm_shuffle_ps(cross, cross, 0xc9);
    prodHi = _mm_add_ps(prodHi, prodZ);
    wSq = _mm_sub_ps(wSq, DAT_143828570);

    prodHi = _mm_mul_ps(prodHi, va);
    cross = _mm_mul_ps(cross, vaW);
    wSq = _mm_mul_ps(wSq, vb);

    prodHi = _mm_add_ps(prodHi, wSq);
    prodHi = _mm_add_ps(prodHi, cross);
    prodHi = _mm_add_ps(prodHi, prodHi);

    *out = prodHi;
}
}   // namespace f4m_141998a40

// @f4 0x141998ac0
namespace f4m_141998ac0 {
// src: PC_PDB_2019 0x141998ac0
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateDirH<2>: rotate two directions by two quaternions
// (v' = 2 * ((q.v . d) q.v + (w*w - 1/2) d + w (q.v x d))).

extern const __m128 DAT_143828570;   // g_vectorfConstants[HK_QUADREAL_INV_2]

static __forceinline __m128 RotateDirection(const __m128 q, const __m128 d)
{
	const __m128 w = _mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 3, 3, 3));
	const __m128 x2 = _mm_mul_ps(d, q);
	const __m128 xySum = _mm_add_ps(_mm_shuffle_ps(x2, x2, _MM_SHUFFLE(1, 1, 1, 1)), _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(0, 0, 0, 0)));
	const __m128 imagDotDir = _mm_add_ps(xySum, _mm_shuffle_ps(x2, x2, _MM_SHUFFLE(2, 2, 2, 2)));
	const __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(w, w), DAT_143828570);
	const __m128 cross0 = _mm_mul_ps(_mm_shuffle_ps(d, d, _MM_SHUFFLE(3, 0, 2, 1)), q);
	const __m128 cross1 = _mm_mul_ps(_mm_shuffle_ps(q, q, _MM_SHUFFLE(3, 0, 2, 1)), d);
	const __m128 diff = _mm_sub_ps(cross0, cross1);
	const __m128 imagCrossDir = _mm_shuffle_ps(diff, diff, _MM_SHUFFLE(3, 0, 2, 1));
	__m128 ret = _mm_mul_ps(imagDotDir, q);
	ret = _mm_add_ps(ret, _mm_mul_ps(q2minus1, d));
	ret = _mm_add_ps(ret, _mm_mul_ps(imagCrossDir, w));
	return _mm_add_ps(ret, ret);
}

void FUN_141998ac0(const hkQuaternionf* mat, const hkVector4f* vIn, hkVector4f* vOut)
{
	vOut[0].m_quad = RotateDirection(mat[0].m_vec.m_quad, vIn[0].m_quad);
	vOut[1].m_quad = RotateDirection(mat[1].m_vec.m_quad, vIn[1].m_quad);
}
}   // namespace f4m_141998ac0

// @f4 0x141998ed0
namespace f4m_141998ed0 {
// src: PC_PDB_2019 0x141998ed0
// Havok/Physics/Internal/Dynamics/Solver/Contact/Mx/hknpMxContactJacobianUtil.cpp

extern const __m128 DAT_143828570;

namespace hkMxVectorUtil
{

__forceinline void RotDir(hkVector4f& out, const hkVector4f& quat, const hkVector4f& direction)
{
	const __m128 q = quat.m_quad;
	const __m128 d = direction.m_quad;

	const __m128 qreal = _mm_shuffle_ps(q, q, 0xff);
	const __m128 q2minus1 = _mm_sub_ps(_mm_mul_ps(qreal, qreal), DAT_143828570);

	const __m128 prod = _mm_mul_ps(d, q);
	const __m128 imagDotDir = _mm_add_ps(
		_mm_add_ps(_mm_shuffle_ps(prod, prod, 0x55), _mm_shuffle_ps(prod, prod, 0x00)),
		_mm_shuffle_ps(prod, prod, 0xaa));

	__m128 ret = _mm_mul_ps(d, q2minus1);
	ret = _mm_add_ps(ret, _mm_mul_ps(q, imagDotDir));

	__m128 cross = _mm_sub_ps(
		_mm_mul_ps(_mm_shuffle_ps(d, d, 0xc9), q),
		_mm_mul_ps(_mm_shuffle_ps(q, q, 0xc9), d));
	cross = _mm_shuffle_ps(cross, cross, 0xc9);

	ret = _mm_add_ps(ret, _mm_mul_ps(cross, qreal));
	out.m_quad = _mm_add_ps(ret, ret);
}

template <int N>
void rotateDirection(const hkMxQuaternionf<N>& mat, const hkMxVectorf<N>& vIn, hkMxVectorf<N>& vOut);

template <>
void rotateDirection<4>(const hkMxQuaternionf<4>& mat, const hkMxVectorf<4>& vIn, hkMxVectorf<4>& vOut)
{
	const hkVector4f* quat = reinterpret_cast<const hkVector4f*>(&mat);
	const hkVector4f* dir = vIn.m_vec.v;
	hkVector4f* out = vOut.m_vec.v;

	RotDir(out[0], quat[0], dir[0]);
	RotDir(out[1], quat[1], dir[1]);
	RotDir(out[2], quat[2], dir[2]);
	RotDir(out[3], quat[3], dir[3]);
}

}
}   // namespace f4m_141998ed0
