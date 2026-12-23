// src/f4staging/f4blk_1417a0000_3_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a3f90
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a3f90 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getRhsSr() const
	{
		return m_linear0.getComponent<3>();
	}
};

struct hkpSolverInfo
{
	float m_padding;
	float m_tau;
	float m_damping;
	float m_frictionTau;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
	float m_contactRestingVelocity;
	unsigned char m_deactivationInfo[192];
	float m_deltaTime;
	float m_invDeltaTime;
	int m_numSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_invNumSteps;
	hkBool m_forceCoherentConstraintOrderingInSolver;
	unsigned char m_deactivationNumInactiveFramesSelectFlag[2];
	unsigned char m_deactivationIntegrateCounter;
	float m_maxConstraintViolationSqrd;
};

namespace
{
	class hknpVelocityAccumulator
	{
	public:
		hkVector4f m_linearVel;
		hkVector4f m_angularVel;
		hkVector4f m_invMasses;
		hkVector4f m_sumLinearVel;
		hkVector4f m_sumAngularVel;

		// Q14: by-value accessors prevent MSVC 2012 from allocating phantom CSE XMM
		// registers for repeated accumulator reads while matching the original schedule.
		__forceinline hkVector4f getSumLinearVel() const { return m_sumLinearVel; }
		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
	};
}

namespace hkSolver
{
	// src: PC_PDB_2019 0x1417a3f90
	template <typename Acc, typename Info>
	hkSimdFloat32 getLinearDv0UserTau(
		const hkp1Lin2AngJacobian& jac,
		const Acc* __restrict mA,
		const Acc* __restrict mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping)
	{
		// Q14: computing ru first and svel4/vel4 in c, b, a order with by-value sum getters
		// (and direct m_sumAngularVel in angVelA/B) matches the game's xmm0..xmm8 schedule.
		hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		hkVector4f svel4;
		{
			hkVector4f c;
			c.setSub(mA->getSumLinearVel(), mB->getSumLinearVel());
			c.mul(jac.m_linear0);
			hkVector4f b;
			b.setMul(jac.m_angular[1], mB->getSumAngularVel());
			hkVector4f a;
			a.setMul(jac.m_angular[0], mA->getSumAngularVel());
			svel4.setAdd(a, b);
			svel4.add(c);
			svel4.mul(ru);
		}

		hkVector4f angVelA;
		angVelA.setSub(mA->m_angularVel, mA->m_sumAngularVel);
		hkVector4f angVelB;
		angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
		hkVector4f linVelA;
		linVelA.setSub(mA->m_linearVel, mA->getSumLinearVel());
		hkVector4f linVelB;
		linVelB.setSub(mB->m_linearVel, mB->getSumLinearVel());

		hkVector4f vel4;
		{
			hkVector4f c;
			c.setSub(linVelA, linVelB);
			c.mul(jac.m_linear0);
			hkVector4f b;
			b.setMul(angVelB, jac.m_angular[1]);
			hkVector4f a;
			a.setMul(angVelA, jac.m_angular[0]);
			vel4.setAdd(a, b);
			vel4.add(c);
			vel4.mul(damping);
		}

		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * jac.getRhsSr();
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template hkSimdFloat32 getLinearDv0UserTau<hknpVelocityAccumulator, hkpSolverInfo>(
		const hkp1Lin2AngJacobian&,
		const hknpVelocityAccumulator* __restrict,
		const hknpVelocityAccumulator* __restrict,
		const hkpSolverInfo&,
		const hkSimdFloat32&,
		const hkSimdFloat32&);
}
}   // namespace f4m_1417a3f90
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
