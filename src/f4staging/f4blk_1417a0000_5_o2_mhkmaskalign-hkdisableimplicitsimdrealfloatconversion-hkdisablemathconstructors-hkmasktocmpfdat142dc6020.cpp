// src/f4staging/f4blk_1417a0000_5_o2_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142dc6020.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142dc6020
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a50e0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_1417a50e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142dc6020

struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

class hkpDeformableAngSchema
{
public:
	inline const hkSimdFloat32 getErp() const { return m_yieldStrengthOffDiag.getComponent<3>(); }

	hkVector4f m_yieldStrengthDiag;
	hkVector4f m_yieldStrengthOffDiag;
	hkVector4f m_ultimateStrengthDiag;
	hkVector4f m_ultimateStrengthOffDiag;
	hkQuaternionf m_coreFromPivotA;
	hkQuaternionf m_coreFromPivotB;
	hkQuaternionf m_pivotFromOffsetA;
	hkQuaternionf m_pivotFromOffsetB;
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVelocity;
		hkVector4f m_angularVelocity;
		hkVector4f m_invMasses;
	};
}

extern __declspec(align(16)) const hkUint32 DAT_142dba810[4];
extern __declspec(align(16)) const hkVector4f DAT_143828620;
extern __declspec(align(16)) const hkUint32 DAT_142dba820[4];

static inline void convertQuatToRot(hkQuaternionfParameter qi, hkRotationf& rotationOut)
{
	const hkQuadFloat32 xyzw = qi.m_vec.m_quad;
	const hkQuadFloat32 xyzw2 = _mm_add_ps(xyzw, xyzw);
	hkQuadFloat32 tmp2 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(1,0,0,1));
	hkQuadFloat32 tmp3 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(2,2,1,1));
	tmp2 = _mm_mul_ps(tmp2, tmp3);
	hkQuadFloat32 tmp4 = _mm_shuffle_ps(xyzw, xyzw, _MM_SHUFFLE(3,3,3,2));
	hkQuadFloat32 tmp5 = _mm_shuffle_ps(xyzw2, xyzw2, _MM_SHUFFLE(0,1,2,2));
	tmp4 = _mm_mul_ps(tmp4, tmp5);
	hkQuadFloat32 tmp1 = _mm_mul_ss(xyzw, xyzw2);
	hkQuadFloat32 tmp6 = DAT_143828620.m_quad;
	tmp6 = _mm_sub_ss(tmp6, tmp1);
	tmp6 = _mm_sub_ss(tmp6, tmp2);
	tmp2 = _mm_xor_ps(tmp2, *(const hkQuadFloat32*)DAT_142dba810);
	tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)DAT_142dba820);
	tmp4 = _mm_add_ss(tmp4, DAT_143828620.m_quad);
	tmp3 = _mm_sub_ps(tmp4, tmp2);
	rotationOut.setColumn<0>((const hkVector4f&)tmp3);
	tmp2 = _mm_move_ss(tmp2, tmp1);
	tmp4 = _mm_xor_ps(tmp4, *(const hkQuadFloat32*)DAT_142dba810);
	tmp4 = _mm_sub_ps(tmp4, tmp2);
	tmp4 = _mm_shuffle_ps(tmp4, tmp4, _MM_SHUFFLE(2,3,0,1));
	rotationOut.setColumn<1>((const hkVector4f&)tmp4);
	tmp3 = _mm_movehl_ps(tmp3, tmp4);
	tmp3 = _mm_shuffle_ps(tmp3, tmp6, _MM_SHUFFLE(2,0,3,1));
	rotationOut.setColumn<2>((const hkVector4f&)tmp3);
}

inline void multiplySymmetric(hkVector4fParameter diag, hkVector4fParameter offDiag, hkVector4fParameter v, hkVector4f& vOut)
{
	hkVector4f vYzx;
	vYzx.setPermutation<hkVectorPermutation::YZXW>(v);
	hkVector4f offV;
	offV.setMul(offDiag, v);
	offV.setPermutation<hkVectorPermutation::ZXYW>(offV);
	vOut.setMul(vYzx, offDiag);
	vOut.addMul(diag, v);
	vOut.add(offV);
}

inline void computeMaxImpulse(const hkpDeformableAngSchema& schema, hkVector4fParameter dir, hkSimdFloat32Parameter sinHalfSq, hkVector4f& vMaxImpulseOut)
{
	const hkVector4f ultimateStrengthDiag = schema.m_ultimateStrengthDiag;
	const hkVector4f ultimateStrengthOffDiag = schema.m_ultimateStrengthOffDiag;
	const hkSimdFloat32 cosAngle = hkSimdFloat32::getConstant<HK_QUADREAL_1>() - (sinHalfSq + sinHalfSq);
	const hkSimdFloat32 yieldCos = ultimateStrengthDiag.getComponent<3>();
	const hkSimdFloat32 ultimateCos = ultimateStrengthOffDiag.getComponent<3>();

	hkSimdFloat32 ultimateSinHalfSq;
	ultimateSinHalfSq.setMul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>(), hkSimdFloat32::getConstant<HK_QUADREAL_1>() - ultimateCos);
	const hkVector4f yieldStrengthDiag = schema.m_yieldStrengthDiag;
	hkVector4f yieldImpulse;
	{
		hkVector4f vYzx;
		vYzx.setPermutation<hkVectorPermutation::YZXW>(dir);
		hkVector4f offV;
		offV.setMul(schema.m_yieldStrengthOffDiag, dir);
		offV.setPermutation<hkVectorPermutation::ZXYW>(offV);
		yieldImpulse.setMul(vYzx, schema.m_yieldStrengthOffDiag);
		yieldImpulse.addMul(yieldStrengthDiag, dir);
		yieldImpulse.add(offV);
	}
	yieldImpulse.setAbs(yieldImpulse);
	hkVector4f ultimateImpulse;
	multiplySymmetric(ultimateStrengthDiag, ultimateStrengthOffDiag, dir, ultimateImpulse);
	ultimateImpulse.setAbs(ultimateImpulse);
	const hkSimdFloat32& numerator = sinHalfSq;
	hkSimdFloat32 t;
	t.setDiv<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(numerator, ultimateSinHalfSq);
	t = t - yieldStrengthDiag.getComponent<3>();
	ultimateImpulse.sub(yieldImpulse);
	t.setMax(t, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
	t.zeroIfFalse(cosAngle.less(yieldCos));
	vMaxImpulseOut.setAddMul(yieldImpulse, ultimateImpulse, t);
}

inline void computeTransposeMul(const hkMatrix3f& a, const hkMatrix3f& b, hkMatrix3f& out)
{
	hkVector4f c0, c1, c2;
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b.getColumn<0>(), a.getColumn<0>(), a.getColumn<1>(), a.getColumn<2>(), c0);
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b.getColumn<1>(), a.getColumn<0>(), a.getColumn<1>(), a.getColumn<2>(), c1);
	hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b.getColumn<2>(), a.getColumn<0>(), a.getColumn<1>(), a.getColumn<2>(), c2);
	out.setCols(c0, c1, c2);
}

inline void computeEffMassPart(const hkMatrix3f& UT, hkVector4fParameter invMass, hkSymmetricMatrix3f& K)
{
	hkVector4f c0;
	c0.setMul(UT.getColumn<0>(), invMass);
	hkVector4f c1;
	c1.setMul(UT.getColumn<1>(), invMass);
	hkVector4f c2;
	c2.setMul(UT.getColumn<2>(), invMass);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(UT.getColumn<0>(), c0, UT.getColumn<1>(), c1, UT.getColumn<2>(), c2, K.m_diag);
	hkVector4UtilImpl<hkFloat32>::dot3_3vs3(UT.getColumn<1>(), c0, UT.getColumn<2>(), c1, UT.getColumn<0>(), c2, K.m_offDiag);
}

inline void solveSymmetric(const hkSymmetricMatrix3f& K, hkVector4fParameter b, hkVector4f& x)
{
	hkVector4f absDiag;
	absDiag.setAbs(K.m_diag);
	hkVector4f absOffDiag;
	absOffDiag.setAbs(K.m_offDiag);
	hkVector4f maxAbs;
	maxAbs.setMax(absDiag, absOffDiag);
	hkSimdFloat32 invScale;
	invScale.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(maxAbs.horizontalMax<3>());

	hkVector4f d;
	d.setMul(K.m_diag, invScale);
	hkVector4f o;
	o.setMul(K.m_offDiag, invScale);

	// Form the adjugate of the scaled symmetric matrix.
	hkSymmetricMatrix3f adjugate;
	hkVector4f dYzx;
	dYzx.setPermutation<hkVectorPermutation::YZXW>(d);
	hkVector4f dZxy;
	dZxy.setPermutation<hkVectorPermutation::ZXYW>(d);
	adjugate.m_diag.setMul(dYzx, dZxy);
	hkVector4f dProd;
	dProd.setMul(adjugate.m_diag, d);
	hkVector4f dzo;
	dzo.setMul(dZxy, o);

	hkVector4f oYzx;
	oYzx.setPermutation<hkVectorPermutation::YZXW>(o);
	hkVector4f oZxy;
	oZxy.setPermutation<hkVectorPermutation::ZXYW>(o);
	hkVector4f oSq;
	oSq.setMul(oYzx, oYzx);
	adjugate.m_offDiag.setMul(oZxy, oYzx);
	adjugate.m_diag.sub(oSq);
	hkVector4f oProd;
	oProd.setMul(adjugate.m_offDiag, o);
	adjugate.m_offDiag.sub(dzo);
	oSq.mul(d);
	oProd.add(oProd);
	dProd.add(oProd);

	hkSimdFloat32 det = dProd.getComponent<0>() - oSq.horizontalAdd<3>();
	hkSimdFloat32 absDet;
	absDet.setAbs(det);
	hkSimdFloat32 invDet;
	invDet.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(det);
	invDet.zeroIfFalse(absDet.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()));
	invDet.mul(invScale);

	hkSymmetricMatrix3f inv;
	inv.setMul(invDet, adjugate);
	multiplySymmetric(inv.m_diag, inv.m_offDiag, b, x);
}

inline void applyLocalAngularImpulse(hknpVelocityAccumulator* acc, hkVector4fParameter impulse)
{
	acc->m_angularVelocity.addMul(impulse, acc->m_invMasses);
}

static inline void composePivotA(hkQuaternionfParameter rotation, hkQuaternionfParameter q1, hkQuaternionf& out)
{
	const hkQuaternionf q0 = rotation;
	const hkVector4f& q0i = q0.getImag();
	const hkVector4f& q1i = q1.getImag();
	const hkSimdFloat32 q0r = rotation.getRealPart();
	hkVector4f vec;
	vec.setCross(q0i, q1i);
	const hkSimdFloat32 q1r = q1.getRealPart();
	vec.addMul(q0r, q1i);
	vec.addMul(q1r, q0i);
	const hkSimdFloat32 w = (q0r * q1r) - q0i.dot<3>(q1i);
	out.m_vec.setXYZ_W(vec, w);
}

static inline void composePivotB(hkQuaternionfParameter rotation, hkQuaternionfParameter q1, hkQuaternionf& out)
{
	const hkQuaternionf q0 = rotation;
	const hkQuaternionf q0c = q0;
	const hkVector4f& q0i = q0c.getImag();
	const hkVector4f& q1i = q1.getImag();
	const hkSimdFloat32 q0r = hkSimdFloat32::convert(_mm_shuffle_ps(rotation.m_vec.m_quad, rotation.m_vec.m_quad, _MM_SHUFFLE(3, 3, 3, 3)));
	const hkSimdFloat32 q1r = q1.getRealPart();
	hkVector4f vec;
	vec.setCross(q0i, q1i);
	hkVector4f lhsTerm = q1i;
	lhsTerm.mul(q0r);
	vec.add(lhsTerm);
	vec.addMul(q1.getRealPart(), q0i);
	const hkSimdFloat32 w = (q0r * q1r) - q0i.dot<3>(q1i);
	out.m_vec.setXYZ_W(vec, w);
}

namespace hknpAtomSolverFunctions
{
	template <typename VelocityAccumulator>
	void solveDeformableAngConstraint(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB, const hkpDeformableAngSchema& schema,
		VelocityAccumulator* __restrict mA, VelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a50e0
	template <>
	void solveDeformableAngConstraint<hknpVelocityAccumulator>(const hkQTransform& coreToWorldA, const hkQTransform& coreToWorldB, const hkpDeformableAngSchema& schema,
		hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkQuaternionf pA;
		composePivotA(coreToWorldA.m_rotation, schema.m_coreFromPivotA, pA);
		hkQuaternionf pB;
		composePivotB(coreToWorldB.m_rotation, schema.m_coreFromPivotB, pB);
		hkQuaternionf pAB;
		pAB.setInverseMul(pA, pB);

		hkVector4f vMaxAngImpulse;
		{
			const hkSimdFloat32 sinHalfSq = pAB.m_vec.lengthSquared<3>();
			const hkSimdFloat32 invSinHalf = sinHalfSq.sqrtInverse();
			hkVector4f dir;
			dir.setMul(invSinHalf, pAB.m_vec);
			dir.setSelect(sinHalfSq.greater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()), dir, DAT_143828620);
			computeMaxImpulse(schema, dir, sinHalfSq, vMaxAngImpulse);
		}

		// Apply the offset from B before transforming into the offset frame of A.
		hkQuaternionf tA = pAB;
		{
			hkVector4f& lhs = tA.m_vec;
			const hkVector4f rhs = schema.m_pivotFromOffsetB.m_vec;
			hkVector4f vec;
			vec.setCross(lhs, rhs);
			const hkSimdFloat32 a = tA.getRealPart();
			const hkSimdFloat32 b = schema.m_pivotFromOffsetB.getRealPart();
			hkVector4f scaled;
			scaled.setMul(b, lhs);
			hkVector4f axis;
			axis.setMul(a, rhs);
			lhs.m_quad = _mm_mul_ps(lhs.m_quad, rhs.m_quad);
			vec.add(axis);
			vec.add(scaled);
			const hkSimdFloat32 product = a * b;
			const hkSimdFloat32 w = product - lhs.horizontalAdd<3>();
			tA.m_vec.setXYZ_W(vec, w);
		}
		hkQuaternionf qErr = tA;
		qErr.setInverseMul(schema.m_pivotFromOffsetA, qErr);

		hkVector4f vBias;
		vBias.setMul(-schema.getErp(), qErr.m_vec);

		hkMatrix4f P;
		hkQuaternionUtilImpl<hkFloat32>::_computePreMultiplyOperator(qErr, P);
		hkMatrix3f P3;
		P3.setCols(P.getColumn<0>(), P.getColumn<1>(), P.getColumn<2>());

		hkMatrix3f UBT;
		{
			hkQuaternionf coreFromOffsetB;
			coreFromOffsetB.setMul(schema.m_coreFromPivotB, schema.m_pivotFromOffsetB);
			hkQuaternionf offsetFromCoreB;
			offsetFromCoreB.setInverse(coreFromOffsetB);
			hkRotationf lB;
			convertQuatToRot(offsetFromCoreB, lB);
			computeTransposeMul(lB, P3, UBT);
			UBT._mul(hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		}

		hkMatrix3f UAT;
		{
			hkMatrix3f PT;
			PT._setTranspose(P3);
			hkQuaternionf coreFromOffsetA;
			coreFromOffsetA.setMul(schema.m_coreFromPivotA, schema.m_pivotFromOffsetA);
			hkQuaternionf offsetFromCoreA;
			offsetFromCoreA.setInverse(coreFromOffsetA);
			hkRotationf lA;
			convertQuatToRot(offsetFromCoreA, lA);
			computeTransposeMul(lA, PT, UAT);
			UAT._mul(-hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>());
		}

		hkSymmetricMatrix3f K;
		{
			hkSymmetricMatrix3f KA;
			computeEffMassPart(UAT, mA->m_invMasses, KA);
			hkSymmetricMatrix3f KB;
			computeEffMassPart(UBT, mB->m_invMasses, KB);
			K.setAdd(KA, KB);
		}

		hkVector4f impulse;
		{
			solveSymmetric(K, vBias, impulse);
			hkVector4f recipDiag;
			recipDiag.setReciprocal<HK_ACC_FULL, HK_DIV_SET_ZERO>(K.m_diag);
			hkVector4f vMinAngImpulse;
			vMinAngImpulse.setNeg<3>(vMaxAngImpulse);

			// Refine the impulse with four clamped Jacobi iterations.
			for (int i = 3; i >= 0; i--)
			{
				hkVector4f offX;
				offX.setMul(K.m_offDiag, impulse);
				impulse.setPermutation<hkVectorPermutation::YZXW>(impulse);
				impulse.mul(K.m_offDiag);
				offX.setPermutation<hkVectorPermutation::ZXYW>(offX);
				offX.add(impulse);
				impulse.setSub(vBias, offX);
				impulse.mul(recipDiag);
				impulse.setMin(impulse, vMaxAngImpulse);
				impulse.setMax(impulse, vMinAngImpulse);
			}
		}

		hkVector4f vAngImpulseA;
		vAngImpulseA._setRotatedDir(UAT, impulse);
		hkVector4f vAngImpulseB;
		vAngImpulseB._setRotatedDir(UBT, impulse);
		hkVector4f impApplied;
		impApplied.load<3>(&temps->m_impulseApplied);
		impApplied.add(impulse);
		impApplied.store<3>(&temps->m_impulseApplied);

		applyLocalAngularImpulse(mA, vAngImpulseA);
		applyLocalAngularImpulse(mB, vAngImpulseB);
	}
}
}   // namespace f4m_1417a50e0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_MIXED_FLOAT_DOUBLE_OPERATORS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
