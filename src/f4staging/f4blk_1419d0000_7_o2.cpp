// src/f4staging/f4blk_1419d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>

// @f4 0x1419d7a30
namespace f4m_1419d7a30 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_1419d7a30()
{
}
}   // namespace f4m_1419d7a30

// @f4 0x1419d7e70
namespace f4m_1419d7e70 {
struct Vector4_1419d7e70 {
	__m128 m_quad;
};

struct Matrix3_1419d7e70 {
	Vector4_1419d7e70 m_col0;
	Vector4_1419d7e70 m_col1;
	Vector4_1419d7e70 m_col2;
};

struct Transform_1419d7e70 {
	Matrix3_1419d7e70 m_rotation;
	Vector4_1419d7e70 m_translation;
};

static __forceinline void SetRotatedDir_1419d7e70(Vector4_1419d7e70& arOut, const Matrix3_1419d7e70& arM, const Vector4_1419d7e70& arB)
{
	const __m128 b1 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x55);
	const __m128 b0 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0x00);
	const __m128 b2 = _mm_shuffle_ps(arB.m_quad, arB.m_quad, 0xaa);
	const __m128 r1 = _mm_mul_ps(b1, arM.m_col1.m_quad);
	const __m128 r0 = _mm_mul_ps(b0, arM.m_col0.m_quad);
	const __m128 r2 = _mm_mul_ps(b2, arM.m_col2.m_quad);
	arOut.m_quad = _mm_add_ps(_mm_add_ps(r1, r0), r2);
}

static __forceinline void RotatePoints_1419d7e70(const Matrix3_1419d7e70& arM, const Vector4_1419d7e70* __restrict apIn, int aiNum, Vector4_1419d7e70* __restrict apOut)
{
	Matrix3_1419d7e70 m = arM;
	for (int i = aiNum - 1; i >= 0; i--)
		SetRotatedDir_1419d7e70(apOut[i], m, apIn[i]);
}

static __forceinline void SetMul_1419d7e70(Transform_1419d7e70& arOut, const Transform_1419d7e70& arA, const Transform_1419d7e70& arB)
{
	RotatePoints_1419d7e70(arA.m_rotation, &arB.m_rotation.m_col0, 4, &arOut.m_rotation.m_col0);
	arOut.m_translation.m_quad = _mm_add_ps(arA.m_translation.m_quad, arOut.m_translation.m_quad);
}

struct ConstraintAtom_1419d7e70 {
	void* unk00[8];
	const Transform_1419d7e70* pTransformA;
	const Transform_1419d7e70* pTransformB;
};

class JacobianBuilder_1419d7e70 {
public:
	void* unk00;
	void* unk08;
	Transform_1419d7e70 localA;
	Transform_1419d7e70 localB;

	void FUN_1419d7e70(const ConstraintAtom_1419d7e70* apAtom, Transform_1419d7e70& arOutA, Transform_1419d7e70& arOutB);
};

void JacobianBuilder_1419d7e70::FUN_1419d7e70(const ConstraintAtom_1419d7e70* apAtom, Transform_1419d7e70& arOutA, Transform_1419d7e70& arOutB)
{
	SetMul_1419d7e70(arOutA, *apAtom->pTransformA, localA);
	SetMul_1419d7e70(arOutB, *apAtom->pTransformB, localB);
}
}   // namespace f4m_1419d7e70
