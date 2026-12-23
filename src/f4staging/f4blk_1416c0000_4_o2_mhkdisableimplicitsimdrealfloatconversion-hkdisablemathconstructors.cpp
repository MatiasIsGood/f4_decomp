// src/f4staging/f4blk_1416c0000_4_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x1416c47a0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
namespace f4m_1416c47a0 {
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS
#endif
#ifndef HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#endif
#ifndef HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#endif

// Shared headers: kit f4_common.h, hkPlanarPrelude.h, hknpSolverInfo.h
// src: PC_PDB_2019 0x1416c47a0 (StreamContactSolver::buildJac3dFriction<1>, hknpStreamContactSolverTypes::BuildConfig, hknpManifold, hkp1Lin2AngJacobian, hkp2AngJacobian)
// src: Havok 2014.1.0 SDK (Common/Base/Math/Vector/hkVector4Util.inl:562-587)
// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:16-115)

struct hknpMaterial;
struct hknpManifoldCollisionCache;
struct hknpModifierManager;
struct hknpSimulationThreadContext;

// src: PC_PDB_2019 (hkcdManifold4)
struct hkcdManifold4
{
	int m_numPoints;
	float m_minimumDistance;
	hkVector4f m_normal;
	hkVector4f m_weldNormal;
	float m_distances[4];
	hkVector4f m_positions[4];
};

// src: PC_PDB_2019 (hknpManifoldBase)
struct hknpManifoldBase : public hkcdManifold4
{
	enum ManifoldType
	{
		MANIFOLD_TYPE_NONE = 0
	};
};

// src: PC_PDB_2019 (hknpPaddedManifold<0>)
template <int N>
struct hknpPaddedManifold : public hknpManifoldBase
{
	hkVector4f m_gskPosition;
	hkEnum<hknpManifoldBase::ManifoldType, unsigned char> m_manifoldType;
	unsigned char m_useIncreasedIterations;
	unsigned char m_isNewSurface;
	unsigned char m_isNewManifold;
	int m_numVerticesOfQuad;
	const hknpMaterial* m_materialB;
	unsigned int m_shapeKeyA;
	unsigned int m_shapeKeyB;
	hknpManifoldCollisionCache* m_collisionCache;
	hknpManifoldCollisionCache* m_collisionCacheInMainMemory;
	hkVector4f m_comAOffset;
	hkVector4f m_comBOffset;
	hkVector4f m_invInertiaAndMassFactorA;
	hkVector4f m_invInertiaAndMassFactorB;
};

// src: PC_PDB_2019 (hknpManifold)
struct hknpManifold : public hknpPaddedManifold<0>
{
};

// src: PC_PDB_2019 (hknpCollisionFlags)
struct hknpCollisionFlags : public hkFlags<void, int>
{
};

// src: PC_PDB_2019 (hknpStreamContactSolverTypes::BuildConfig)
struct hknpStreamContactSolverTypes
{
	struct BuildConfig
	{
		hkVector4f m_comA;
		hkVector4f m_comB;
		hkRotationf m_orientA;
		hkRotationf m_orientB;
		hkSimdFloat32 m_linearRecoveryVel;
		hkSimdFloat32 m_exponentialRecoveryVel;
		hkHalf m_maxImpulse;
		unsigned char m_clipImpulseFraction;
		hkHalf m_friction;
		hkHalf m_staticFrictionExtra;
		hkHalf m_frictionRhsMultiplier;
		hknpCollisionFlags m_bodyFlags;
		unsigned short m_qualityFlags;
		const hknpModifierManager* m_modManager;
		const hknpSimulationThreadContext* m_tc;
	};
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:27-35); PC_PDB_2019 (hkp2AngJacobian, setEffMass rename)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline void setEffMass(const hkSimdFloat32& v) { m_angular[0].setComponent<3>(v); }
	__forceinline void setAngularRhs(const hkSimdFloat32& v) { m_angular[1].setComponent<3>(v); }
};

// src: Havok 2013.2 SDK (Physics/ConstraintSolver/Jacobian/hkpJacobianElement.h:69-83); PC_PDB_2019 (hkp1Lin2AngJacobian, getEffMassSr and setEffMass renames)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline void setRHS(const hkSimdFloat32& v) { m_linear0.setComponent<3>(v); }
	__forceinline hkSimdFloat32 getEffMassSr() const { return m_angular[0].getComponent<3>(); }
	__forceinline void setEffMass(const hkSimdFloat32& v) { m_angular[0].setComponent<3>(v); }
	__forceinline void setUserValue(const hkSimdFloat32& v) { m_angular[1].setComponent<3>(v); }
};

// src: PC_PDB_2019 0x1416c47a0
namespace StreamContactSolver
{
	// src: PC_PDB_2019 (StreamContactSolver::Jac3dFriction)
	struct Jac3dFriction
	{
		hkp1Lin2AngJacobian m_jacDir0;
		hkp1Lin2AngJacobian m_jacDir1;
		hkp2AngJacobian m_jacAng;
		float m_invJac01;
		float m_maxImpulse;
		float m_contactRadius;
		float m_iterativeFriction;
	};

	// src: PC_PDB_2019 0x1416d48e0 StreamContactSolver::el0
	// @f4-second-body 0x1416d48e0
	__forceinline hkSimdFloat32 el0(const hkVector4f& v) { return v.getComponent<0>(); }
	// src: PC_PDB_2019 0x1416d48f0 StreamContactSolver::el1
	// @f4-second-body 0x1416d48f0
	__forceinline hkSimdFloat32 el1(const hkVector4f& v) { return v.getComponent<1>(); }
	// src: PC_PDB_2019 0x1416d4900 StreamContactSolver::el2
	// @f4-second-body 0x1416d4900
	__forceinline hkSimdFloat32 el2(const hkVector4f& v) { return v.getComponent<2>(); }
	// src: PC_PDB_2019 0x1416d4910 StreamContactSolver::el3
	// @f4-second-body 0x1416d4910
	__forceinline hkSimdFloat32 el3(const hkVector4f& v) { return v.getComponent<3>(); }

	// src: PC_PDB_2019 0x1416d47b0 StreamContactSolver::calcFrictContactRad
	// @f4-second-body 0x1416d47b0
	__forceinline hkSimdFloat32 calcFrictContactRad(const hknpManifold* manifold, const hkVector4f& frictApplyPoint)
	{
		hkVector4f vec; vec.setSub(frictApplyPoint, manifold->m_positions[0]);
		hkSimdFloat32 lengthSqrd = vec.lengthSquared<3>() + hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>();
		return lengthSqrd.sqrt<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
	}

	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c8020 StreamContactSolver::calcFrictionRhs
	// @f4-second-body 0x1416c8020
	__forceinline void calcFrictionRhs(
		const hknpSolverInfo& si,
		const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
		const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
		const hkVector4f& point, const hkVector4f& normal, const hkVector4f& dir0, const hkVector4f& dir1,
		const hkSimdFloat32& frictRhsMul,
		hkVector4f& integratedFrictionRhs, hkVector4f& frictRhsOut)
	{
		hkVector4f armA; armA.setSub(point, comA);
		hkVector4f armB;
		if (!B_IS_FIXED) armB.setSub(point, comB);
		hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
		hkVector4f angVelB;
		if (!B_IS_FIXED) angVelB._setRotatedDir(orientB, prevAngVelB);
		hkVector4f diffVel;
		if (!B_IS_FIXED)
		{
			diffVel.setSub(prevLinVelA, prevLinVelB);
			hkVector4f va; va.setCross(angVelA, armA); va.add(diffVel);
			hkVector4f vb; vb.setCross(angVelB, armB); va.sub(vb);
			diffVel = va;
		}
		else
		{
			diffVel.setCross(angVelA, armA);
			diffVel.add(prevLinVelA);
		}
		hkSimdFloat32 angRhs = el3(integratedFrictionRhs);
		integratedFrictionRhs.addMul(si.m_deltaTime, diffVel);
		integratedFrictionRhs.mul(frictRhsMul);
		hkVector4f planeRhsVec; planeRhsVec.setSubMul(integratedFrictionRhs, normal, integratedFrictionRhs.dot<3>(normal));
		if (!B_IS_FIXED)
		{
			hkVector4f diffAngVel; diffAngVel.setSub(angVelA, angVelB);
			angRhs = (diffAngVel.dot<3>(normal) * si.m_deltaTime + angRhs) * frictRhsMul;
		}
		else
		{
			angRhs = (angVelA.dot<3>(normal) * si.m_deltaTime + angRhs) * frictRhsMul;
		}
		frictRhsOut.set(planeRhsVec.dot<3>(dir0), planeRhsVec.dot<3>(dir1), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
		frictRhsOut.mul(si.m_frictionRhsFactor);
		integratedFrictionRhs.setXYZ_W(planeRhsVec, angRhs);
	}

	template <bool B_IS_FIXED, bool PROJECT_A, class Jacobian>
	// src: PC_PDB_2019 0x1416c6f80 StreamContactSolver::buildPairLinearJac_samePos
	// @f4-second-body 0x1416c6f80
	__forceinline void buildPairLinearJac_samePos(
		const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& invInertiaA,
		const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& invInertiaB,
		const hkVector4f& normal, const hkSimdFloat32& minDist, const hkVector4f& pos,
		const hkVector4f& dir0, const hkVector4f& dir1, const hkSimdFloat32& effMassFactor,
		Jacobian* __restrict jac0, Jacobian* __restrict jac1)
	{
		hkVector4f armA; armA.setSub(pos, comA);
		if (PROJECT_A) armA.addMul(normal, minDist);
		hkVector4f angAxisA0; angAxisA0.setCross(armA, dir0);
		hkVector4f angAxisA1; angAxisA1.setCross(armA, dir1);
		hkVector4f angAxisB0;
		hkVector4f angAxisB1;
		if (!B_IS_FIXED)
		{
			hkVector4f armB; armB.setSub(pos, comB);
			angAxisB0.setCross(dir0, armB);
			angAxisB1.setCross(dir1, armB);
		}
		jac0->m_angular[0]._setRotatedInverseDir(orientA, angAxisA0);
		jac1->m_angular[0]._setRotatedInverseDir(orientA, angAxisA1);
		if (!B_IS_FIXED)
		{
			jac0->m_angular[1]._setRotatedInverseDir(orientB, angAxisB0);
			jac1->m_angular[1]._setRotatedInverseDir(orientB, angAxisB1);
		}
		else
		{
			jac0->m_angular[1].setZero();
			jac1->m_angular[1].setZero();
		}
		hkVector4f angA0; angA0.setMul(jac0->m_angular[0], jac0->m_angular[0]); angA0.zeroComponent<3>(); angA0.mul(invInertiaA);
		hkVector4f angA1; angA1.setMul(jac1->m_angular[0], jac1->m_angular[0]); angA1.zeroComponent<3>(); angA1.mul(invInertiaA);
		hkVector4f sm;
		if (!B_IS_FIXED)
		{
			hkVector4f angB0; angB0.setMul(jac0->m_angular[1], jac0->m_angular[1]); angB0.zeroComponent<3>(); angB0.mul(invInertiaB);
			hkVector4f angB1; angB1.setMul(jac1->m_angular[1], jac1->m_angular[1]); angB1.zeroComponent<3>(); angB1.mul(invInertiaB);
			angA0.add(angB0);
			angA1.add(angB1);
			sm.setAdd(invInertiaA, invInertiaB);
		}
		else
		{
			sm = invInertiaA;
		}
		angA0.setW(sm);
		angA1.setW(sm);
		hkSimdFloat32 effm0; effm0.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA0.horizontalAdd<4>());
		hkSimdFloat32 effm1; effm1.setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA1.horizontalAdd<4>());
		jac0->setEffMass(effm0);
		jac1->setEffMass(effm1);
	}
	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c7d90 StreamContactSolver::calcEffMassBlock2D
	// @f4-second-body 0x1416c7d90
	__forceinline void calcEffMassBlock2D(
		const hkVector4f& invInertiaA, const hkp1Lin2AngJacobian& jac0,
		const hkVector4f& invInertiaB, const hkp1Lin2AngJacobian& jac1,
		const hkSimdFloat32& damping,
		hkSimdFloat32& out00, hkSimdFloat32& out11, hkSimdFloat32& out01)
	{
		hkSimdFloat32 nonDiag;
		{
			hkVector4f lin; lin.setMul(jac0.m_linear0, jac1.m_linear0);
			hkVector4f lin0; lin0.setBroadcast<3>(invInertiaA); lin0.setMul(lin, lin0);
			hkVector4f ang0; ang0.setMul(jac0.m_angular[0], jac1.m_angular[0]); ang0.mul(invInertiaA);
			if (!B_IS_FIXED)
			{
				hkVector4f lin1; lin1.setBroadcast<3>(invInertiaB); lin1.setMul(lin, lin1);
				hkVector4f ang1; ang1.setMul(jac0.m_angular[1], jac1.m_angular[1]); ang1.mul(invInertiaB);
				lin0.add(lin1);
				ang0.add(ang1);
			}
			lin0.add(ang0);
			nonDiag = lin0.horizontalAdd<3>();
		}
		hkSimdFloat32 a = jac0.getEffMassSr().reciprocal() * damping;
		hkSimdFloat32 b = jac1.getEffMassSr().reciprocal() * damping;
		hkSimdFloat32 det = a * b - nonDiag * nonDiag;
		hkSimdFloat32 idet; idet.setDiv<HK_ACC_MID, HK_DIV_IGNORE>(damping, det);
		out00 = idet * b;
		out11 = idet * a;
		out01 = (-nonDiag) * idet;
	}
	template <bool B_IS_FIXED>
	// src: PC_PDB_2019 0x1416c7bc0 StreamContactSolver::calcEffMass
	// @f4-second-body 0x1416c7bc0
	__forceinline void calcEffMass(
		const hkVector4f& invInertiaA, const hkVector4f& angAxisA,
		const hkVector4f& invInertiaB, const hkVector4f& angAxisB,
		const hkSimdFloat32& effMassFactor, hkSimdFloat32* effMassOut)
	{
		hkVector4f angA; angA.setMul(angAxisA, angAxisA); angA.zeroComponent<3>(); angA.mul(invInertiaA);
		if (!B_IS_FIXED)
		{
			hkVector4f angB; angB.setMul(angAxisB, angAxisB); angB.zeroComponent<3>(); angB.mul(invInertiaB);
			angA.add(angB);
			effMassOut->setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA.horizontalAdd<3>());
		}
		else
		{
			effMassOut->setDiv<HK_ACC_MID, HK_DIV_SET_ZERO>(effMassFactor, angA.horizontalAdd<3>());
		}
	}
	// src: PC_PDB_2019 0x1416c47a0 (StreamContactSolver::buildJac3dFriction<1>)
	template <bool B_IS_FIXED>
	void buildJac3dFriction(
		const hknpSolverInfo& si,
		const hknpManifold* manifold,
		const hknpStreamContactSolverTypes::BuildConfig& bcfg,
		const hkVector4f& invInertiaA,
		const hkVector4f& prevLinVelA,
		const hkVector4f& prevAngVelA,
		const hkVector4f& invInertiaB,
		const hkVector4f& prevLinVelB,
		const hkVector4f& prevAngVelB,
		float sumImpulses,
		hkVector4f* integratedFrictionRhs,
		Jac3dFriction* jfOut)
	{
		hkVector4f frictApplyNormal;
		hkVector4f frictApplyPoint;
		frictApplyNormal = manifold->m_normal;
		frictApplyPoint.setZero();
		for (int i = 0; i < manifold->m_numPoints; ++i)
		{
			frictApplyPoint.add(manifold->m_positions[i]);
		}
		frictApplyPoint.mul(hkSimdFloat32::fromInt32(manifold->m_numPoints).reciprocal());
		hkSimdFloat32 frictContactRadius;
		frictContactRadius = calcFrictContactRad(manifold, frictApplyPoint);
		hkVector4f frictRhs;
		{
			float frictRhsMul = bcfg.m_frictionRhsMultiplier.getReal();
			float friction = bcfg.m_friction.getReal();
			friction += bcfg.m_staticFrictionExtra.getReal() * frictRhsMul;
			jfOut->m_maxImpulse = sumImpulses * si.m_invNumSteps * si.m_invNumMicroSteps * friction;
			jfOut->m_iterativeFriction = friction;
		}
		frictContactRadius.store<1>(&jfOut->m_contactRadius);
		hkVector4f& dir0 = jfOut->m_jacDir0.m_linear0;
		hkVector4f& dir1 = jfOut->m_jacDir1.m_linear0;
		hkVector4Util::calculatePerpendicularNormalizedVectors<false>(frictApplyNormal, dir0, dir1);
		{
			hkSimdFloat32 frictRhsMul; frictRhsMul.setFromHalf(bcfg.m_frictionRhsMultiplier);
			calcFrictionRhs<B_IS_FIXED>(
				si,
				bcfg.m_comA, bcfg.m_orientA, prevLinVelA, prevAngVelA,
				bcfg.m_comB, bcfg.m_orientB, prevLinVelB, prevAngVelB,
				frictApplyPoint, frictApplyNormal, dir0, dir1,
				frictRhsMul, *integratedFrictionRhs, frictRhs);
		}
		hkSimdFloat32 minDist; minDist.load<1>(&manifold->m_minimumDistance);
		buildPairLinearJac_samePos<B_IS_FIXED, true>(
			bcfg.m_comA, bcfg.m_orientA, invInertiaA,
			bcfg.m_comB, bcfg.m_orientB, invInertiaB,
			frictApplyNormal, minDist, frictApplyPoint,
			dir0, dir1,
			si.m_damping, &jfOut->m_jacDir0, &jfOut->m_jacDir1);
		jfOut->m_jacDir0.setRHS(el0(frictRhs));
		jfOut->m_jacDir1.setRHS(el1(frictRhs));
		{
			hkSimdFloat32 invJac00, invJac11, invJac01;
			calcEffMassBlock2D<B_IS_FIXED>(invInertiaA, jfOut->m_jacDir0, invInertiaB, jfOut->m_jacDir1, si.m_damping, invJac00, invJac11, invJac01);
			jfOut->m_jacDir0.setUserValue(invJac00);
			jfOut->m_jacDir1.setUserValue(invJac11);
			invJac01.store<1>(&jfOut->m_invJac01);
		}
		hkSimdFloat32 effMassFactor; effMassFactor.setReciprocal(frictContactRadius);
		effMassFactor = effMassFactor * si.m_damping;
		hkSimdFloat32 jacEffm;
		hkVector4f& axis0 = jfOut->m_jacAng.m_angular[0];
		hkVector4f& axis1 = jfOut->m_jacAng.m_angular[1];
		hkVector4f negDir;
		if (!B_IS_FIXED) negDir.setNeg<4>(frictApplyNormal);
		hkVector4f angAxisAL; angAxisAL._setRotatedInverseDir(bcfg.m_orientA, frictApplyNormal);
		axis0 = angAxisAL;
		hkVector4f angAxisBL;
		if (!B_IS_FIXED)
		{
			angAxisBL._setRotatedInverseDir(bcfg.m_orientB, negDir);
			axis1 = angAxisBL;
		}
		else
		{
			axis1.setZero();
		}
		calcEffMass<B_IS_FIXED>(invInertiaA, angAxisAL, invInertiaB, angAxisBL, effMassFactor, &jacEffm);
		jfOut->m_jacAng.setEffMass(jacEffm);
		jfOut->m_jacAng.setAngularRhs(el2(frictRhs));
	}
}

template void StreamContactSolver::buildJac3dFriction<true>(const hknpSolverInfo&, const hknpManifold*, const hknpStreamContactSolverTypes::BuildConfig&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, const hkVector4f&, float, hkVector4f*, StreamContactSolver::Jac3dFriction*);
}   // namespace f4m_1416c47a0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
