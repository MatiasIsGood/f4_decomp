// src/f4staging/f4blk_1417a0000_6_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a6960
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a6960 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
struct hkpSolverInfo;
struct hknpAtomSolverStep;

class hkp2Lin2AngJacobian
{
public:
	hkVector4f m_linear[2];
	hkVector4f m_angular[2];

	// Q14: by-value accessor keeps m_angular[0] from creating a CSE reload copy in applyImpulse2Lin2Ang.
	__forceinline hkVector4f getAngular0() const
	{
		return m_angular[0];
	}

	__forceinline hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

class hkpJacobian1dPulleySchema
{
public:
	hkp2Lin2AngJacobian m_jac;
};

struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
	};
}

namespace hknpAtomSolverFunctions
{
	template <class VelocityAccumulator>
	__forceinline hkSimdFloat32 getDv2Lin2Ang(
		const hkp2Lin2AngJacobian& jac,
		const VelocityAccumulator* __restrict mA,
		const VelocityAccumulator* __restrict mB)
	{
		hkVector4f vel;
		vel.setMul(mA->m_angularVel, jac.m_angular[0]);
		vel.addMul(jac.m_angular[1], mB->m_angularVel);

		hkVector4f linVel;
		linVel.setMul(jac.m_linear[0], mA->m_linearVel);
		linVel.subMul(jac.m_linear[1], mB->m_linearVel);

		vel.add(linVel);
		return jac.m_linear[0].getComponent<3>() - vel.horizontalAdd<3>();
	}

	template <class VelocityAccumulator>
	__forceinline void applyImpulse2Lin2Ang(
		const hkp2Lin2AngJacobian& jac,
		VelocityAccumulator* __restrict mA,
		VelocityAccumulator* __restrict mB,
		hkSimdFloat32Parameter impulse)
	{
		hkVector4f impA;
		impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB;
		impB.setMul(mB->m_invMasses, impulse);

		// Q14: linear updates before angular updates schedule mA->m_invMasses into xmm2 before mB->m_invMasses.
		mA->m_linearVel.addMul(jac.m_linear[0], impA.getComponent<3>());
		mB->m_linearVel.subMul(jac.m_linear[1], impB.getComponent<3>());
		mA->m_angularVel.addMul(impA, jac.getAngular0());
		mB->m_angularVel.addMul(jac.m_angular[1], impB);
	}

	template <class VelocityAccumulator, class SolverInfo, class SolverStep>
	void solvePulley(
		const SolverInfo& info,
		const SolverStep& solverTemp,
		const hkpJacobian1dPulleySchema& schema,
		VelocityAccumulator* __restrict mA,
		VelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps);

	// src: PC_PDB_2019 0x1417a6960
	template <>
	void solvePulley<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(
		const hkpSolverInfo& info,
		const hknpAtomSolverStep& solverTemp,
		const hkpJacobian1dPulleySchema& schema,
		hknpVelocityAccumulator* __restrict mA,
		hknpVelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 dv = getDv2Lin2Ang(schema.m_jac, mA, mB);
		hkSimdFloat32 impulse = dv * schema.m_jac.getEffMassSr();
		applyImpulse2Lin2Ang(schema.m_jac, mA, mB, impulse);

		hkSimdFloat32 applied;
		applied.load<1>(&temps->m_impulseApplied);
		applied.add(impulse);
		applied.store<1>(&temps->m_impulseApplied);
	}
}
}   // namespace f4m_1417a6960
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
