// src/f4staging/f4blk_1417a0000_4_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1417a4070
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a4070 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];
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

		// Q14: by-value accessors keep MSVC 2012 from creating phantom CSE XMM registers
		// for repeated accumulator fields while matching the original schedule.
		__forceinline hkVector4f getAngularVel() const { return m_angularVel; }
		__forceinline hkVector4f getSumLinearVel() const { return m_sumLinearVel; }
		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
	};
}

namespace hkSolver
{
	// src: PC_PDB_2019 0x1417a4070
	template <typename Acc, typename Info>
	hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(
		const hkp1Lin2AngJacobian& jac,
		const Acc* __restrict mA,
		const Acc* __restrict mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping,
		const hkSimdFloat32& rhs)
	{
		hkVector4f svel4;
		{
			// Q14: c, b, a order and by-value sum getters match the game's xmm2/5/6/7/8 packing.
			hkVector4f c;
			c.setSub(mA->getSumLinearVel(), mB->getSumLinearVel());
			c.mul(jac.m_linear0);
			hkVector4f b;
			b.setMul(jac.m_angular[1], mB->getSumAngularVel());
			hkVector4f a;
			a.setMul(jac.m_angular[0], mA->getSumAngularVel());
			svel4.setAdd(a, b);
			svel4.add(c);
			hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
			svel4.mul(ru);
		}

		// Q14: B before A with getAngularVel() schedules linVelA ([r8]) into xmm1 at +0x1f.
		hkVector4f angVelB;
		angVelB.setSub(mB->getAngularVel(), mB->m_sumAngularVel);
		hkVector4f angVelA;
		angVelA.setSub(mA->getAngularVel(), mA->m_sumAngularVel);
		hkVector4f linVelB;
		linVelB.setSub(mB->m_linearVel, mB->m_sumLinearVel);
		hkVector4f linVelA;
		linVelA.setSub(mA->m_linearVel, mA->m_sumLinearVel);

		hkVector4f vel4;
		{
			hkVector4f a;
			a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b;
			b.setMul(angVelB, jac.m_angular[1]);
			hkVector4f c;
			c.setSub(linVelA, linVelB);
			c.mul(jac.m_linear0);
			vel4.setAdd(a, b);
			vel4.add(c);
			vel4.mul(damping);
		}

		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * rhs;
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template hkSimdFloat32 getLinearDv0UserTauWithCustomRhs<hknpVelocityAccumulator, hkpSolverInfo>(
		const hkp1Lin2AngJacobian&,
		const hknpVelocityAccumulator* __restrict,
		const hknpVelocityAccumulator* __restrict,
		const hkpSolverInfo&,
		const hkSimdFloat32&,
		const hkSimdFloat32&,
		const hkSimdFloat32&);
}
}   // namespace f4m_1417a4070
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4510
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a4510 {
// src: PC_PDB_2019 0x1417a4510, hknpConstraintAtomSolver.obj (layouts, params, locals, inlined helpers)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkp2AngJacobian (hkpJacobianElement.h in Havok 2013.2, getAngularRhsSr/getEffMassSr)
class hkp2AngJacobian
{
public:
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getAngularRhsSr() const
	{
		return m_angular[1].getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

// src: PC_PDB_2019 hkpJacobian1dAngularLimitsSchema (m_jac, m_minRhs, m_maxRhs, m_tau)
class hkpJacobian1dAngularLimitsSchema
{
public:
	hkp2AngJacobian m_jac;
	float m_minRhs;
	float m_maxRhs;
	float m_tau;
	float m_padding;
};

// src: PC_PDB_2019 hkpSolverInfo (hkpSolverInfo.h in Havok 2013.2, fields used here)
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
};

struct hknpAtomSolverStep;

// src: PC_PDB_2019 hkpSolverElemTemp (hkpSolverElemTemp.h in Havok 2013.2)
struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

// src: PC_PDB_2019 `anonymous'::hknpVelocityAccumulator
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
	};
}

// src: hkSolver::getAngularDv0UserTau / applyAngularImpulse (Havok constraint solver, hknpConstraintAtomSolver.obj inlined helpers)
namespace hkSolver
{
	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getAngularDv0UserTauWithCustomRhs(const hkp2AngJacobian& jac, const VEL* __restrict mA, const VEL* __restrict mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping, const hkSimdFloat32& customAngularRhs)
	{
		hkVector4f vel4;
		{
			hkVector4f angVelA; angVelA.setSub(mA->m_angularVel, mA->m_sumAngularVel);
			hkVector4f angVelB; angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			vel4.setAdd(a, b);
		}
		hkVector4f svel4;
		{
			hkVector4f angVelA = mA->m_sumAngularVel;
			hkVector4f angVelB = mB->m_sumAngularVel;
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			svel4.setAdd(a, b);
		}
		const hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		svel4.mul(ru);
		vel4.mul(damping);
		hkVector4f dv; dv.setAdd(svel4, vel4);
		const hkSimdFloat32 rhsUpdate = dv.horizontalAdd3();
		return customAngularRhs * tau - rhsUpdate;
	}

	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getAngularDv0UserTau(const hkp2AngJacobian& jac, const VEL* __restrict mA, const VEL* __restrict mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping)
	{
		return getAngularDv0UserTauWithCustomRhs(jac, mA, mB, info, tau, damping, jac.getAngularRhsSr());
	}

	template<class VEL>
	__forceinline void applyAngularImpulse(const hkSimdFloat32& imp, const hkp2AngJacobian& jac, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp& sr)
	{
		hkVector4f impA; impA.setMul(imp, mA->m_invMasses);
		hkVector4f impB; impB.setMul(imp, mB->m_invMasses);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 s; s.load<1>(&sr.m_impulseApplied);
		mA->m_angularVel.add3clobberW(impA);
		mB->m_angularVel.add3clobberW(impB);
		s = s + imp;
		s.store<1>(&sr.m_impulseApplied);
	}
}

namespace hknpAtomSolverFunctions
{
	template<class VEL, class INFO, class STEP>
	void solve1dAngLimits(const INFO& info, const STEP& temp, const hkpJacobian1dAngularLimitsSchema& schema, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp* __restrict temps);

	template<>
	void solve1dAngLimits<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep&, const hkpJacobian1dAngularLimitsSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 tau; tau.load<1>(&schema.m_tau);
		hkSimdFloat32 damping; damping.load<1>(&info.m_damping);
		const hkSimdFloat32 dv = hkSolver::getAngularDv0UserTau(schema.m_jac, mA, mB, info, tau, damping);
		hkSimdFloat32 negAppliedImpulse; negAppliedImpulse.load<1>(&temps[0].m_impulseApplied);
		negAppliedImpulse = -negAppliedImpulse;
		hkSimdFloat32 impulse;
		{
			hkSimdFloat32 minRhs; minRhs.load<1>(&schema.m_minRhs);
			impulse = (dv - minRhs) * schema.m_jac.getEffMassSr();
			if (impulse > negAppliedImpulse)
			{
				hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, temps[0]);
				return;
			}
		}
		{
			hkSimdFloat32 maxRhs; maxRhs.load<1>(&schema.m_maxRhs);
			impulse = (dv - maxRhs) * schema.m_jac.getEffMassSr();
			if (impulse < negAppliedImpulse)
			{
				hkSolver::applyAngularImpulse(impulse, schema.m_jac, mA, mB, temps[0]);
			}
		}
	}
}
}   // namespace f4m_1417a4510
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a46f0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_1417a46f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

class hknpSimulationThreadContext;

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

struct hknpSolverStep
{
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	hkUint32 m_flags;
	hkUint32 unk24;
	hkUint32 unk28;
	hkUint32 unk2C;
};

struct hknpAtomSolverStep : public hknpSolverStep
{
	const void* m_headerSchema;
};

struct hkpSolverElemTemp
{
	hkFloat32 m_impulseApplied;
	hkFloat32 m_usedImpulseFactor;
};

struct hkpSolverResults
{
	hkFloat32 m_impulseApplied;
	hkFloat32 m_internalSolverData;
};

struct hkp1dMotorSolverInfo
{
	hkFloat32 m_maxImpulsePerSubstep;
	hkFloat32 m_minImpulsePerSubstep;
	hkFloat32 m_motorVelocity;
	hkFloat32 m_tau;
	hkFloat32 m_damping;
};

class hkp2AngJacobian
{
public:
	hkVector4f m_jac[2];

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_jac[0].getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getAngularRhsSr() const
	{
		return m_jac[1].getComponent<3>();
	}
};

class hkpJacobian1dAngularMotorSchema
{
public:
	hkp2AngJacobian m_jac;
	hkp1dMotorSolverInfo m_motorSolverInfo;
	hkUint32 m_motorIndex;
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

		__forceinline hkVector4f getAngularVel() const { return m_angularVel; }
		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
	};
}

namespace hkSolver
{

	template <typename Acc, typename Info>
	hkSimdFloat32 getAngularDv0UserTauWithCustomRhs(
		const hkp2AngJacobian& jac,
		const Acc* mA,
		const Acc* mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping,
		const hkSimdFloat32& rhs)
	{
		// Q14: ru first, A before B, and the sum-velocity terms (a, b) after the velocity terms give the game's instruction
		// order; the by-value getSumAngularVel() keeps the sum velocities as memory operands.
		hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		hkVector4f angVelA;
		angVelA.setSub(mA->m_angularVel, mA->m_sumAngularVel);
		hkVector4f angVelB;
		angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
		hkVector4f a2;
		a2.setMul(angVelA, jac.m_jac[0]);
		hkVector4f a;
		a.setMul(jac.m_jac[0], mA->getSumAngularVel());
		hkVector4f b2;
		b2.setMul(angVelB, jac.m_jac[1]);
		hkVector4f vel4;
		vel4.setAdd(b2, a2);
		hkVector4f b;
		b.setMul(jac.m_jac[1], mB->getSumAngularVel());
		hkVector4f svel4;
		svel4.setAdd(a, b);
		svel4.mul(ru);
		vel4.mul(damping);
		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * rhs;
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template <typename Acc>
	__forceinline void applyAngularImpulse(const hkp2AngJacobian& jac, Acc* mA, Acc* mB, hkSimdFloat32Parameter impulse)
	{
		hkVector4f impulseA = mA->m_invMasses;
		impulseA.mul(impulse);
		hkVector4f impulseB = mB->m_invMasses;
		impulseB.mul(impulse);
		mA->m_angularVel.addMul(impulseA, jac.m_jac[0]);
		mB->m_angularVel.addMul(impulseB, jac.m_jac[1]);
	}
}

namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a46f0
	template <typename Acc, typename Info, typename Step>
	void solve1dAngularMotor(const hknpSimulationThreadContext* tl, const Info& info, const Step& temp,
		const hkpJacobian1dAngularMotorSchema& schema, Acc* __restrict mA, Acc* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		// Q14: tau is loaded up front; the other motor values are loaded where they are first used, which places their
		// loads at the first free register as in the game.
		hkSimdFloat32 motorTau;
		motorTau.load<1>(&schema.m_motorSolverInfo.m_tau);
		hkSimdFloat32 motorVelocity;
		motorVelocity.load<1>(&schema.m_motorSolverInfo.m_motorVelocity);
		hkSimdFloat32 customAngularRhs = motorVelocity * temp.m_frictionRhsFactor + schema.m_jac.getAngularRhsSr();
		hkSimdFloat32 motorDamping;
		motorDamping.load<1>(&schema.m_motorSolverInfo.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getAngularDv0UserTauWithCustomRhs(schema.m_jac, mA, mB, info, motorTau, motorDamping, customAngularRhs);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 maxImpulsePerSubstep;
		maxImpulsePerSubstep.load<1>(&schema.m_motorSolverInfo.m_maxImpulsePerSubstep);
		hkSimdFloat32 minImpulsePerSubstep;
		minImpulsePerSubstep.load<1>(&schema.m_motorSolverInfo.m_minImpulsePerSubstep);

		// Q14: the factor is stored inside each branch; the else branch stores the constant as a plain float.
		hkSimdFloat32 factor;
		if (impulse > maxImpulsePerSubstep)
		{
			factor.setDiv(maxImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = maxImpulsePerSubstep;
		}
		else if (impulse < minImpulsePerSubstep)
		{
			factor.setDiv(minImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = minImpulsePerSubstep;
		}
		else
		{
			temps->m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyAngularImpulse(schema.m_jac, mA, mB, impulse);
		hkSimdFloat32 appliedImpulse;
		appliedImpulse.load<1>(&temps->m_impulseApplied);
		appliedImpulse.add(impulse);
		appliedImpulse.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dAngularMotor<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hknpSimulationThreadContext* tl,
		const hkpSolverInfo& info, const hknpAtomSolverStep& temp, const hkpJacobian1dAngularMotorSchema& schema,
		hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut);
}
}   // namespace f4m_1417a46f0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1417a4870
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a4870 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

struct hkpSolverInfo;
struct hknpAtomSolverStep;

// Private stand-ins (not in include/ yet); layouts from PC_PDB_2019.
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

class hkpJacobian1dBilateralSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
};

struct hkpSolverElemTemp
{
	union
	{
		hkReal m_impulseApplied;
		hkReal m_usedImpulseFactor;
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

namespace hkSolver
{
	// Q14: keeping getLinearDv0 and applyImpulse as separate __forceinline helpers lets
	// the back end fold the second read of jac.m_angular[0] into mulps instead of
	// rematerializing a CSE temp across the linear velocity update.
	template <typename Acc>
	__forceinline hkSimdFloat32 getLinearDv0(
		const hkp1Lin2AngJacobian& jac,
		const Acc* __restrict mA,
		const Acc* __restrict mB)
	{
		hkVector4f a;
		a.setMul(mA->m_angularVel, jac.m_angular[0]);
		hkVector4f b;
		b.setMul(jac.m_angular[1], mB->m_angularVel);
		hkVector4f c;
		c.setSub(mA->m_linearVel, mB->m_linearVel);
		c.mul(jac.m_linear0);
		hkVector4f vel4;
		vel4.setAdd(a, b);
		vel4.add(c);
		return jac.m_linear0.getComponent<3>() - vel4.horizontalAdd<3>();
	}

	// Q14: updating both linear velocities before both angular velocities assigns impA to
	// xmm2 and impB to xmm1 and matches the original interleaved load/store schedule.
	template <typename Acc>
	__forceinline void applyImpulse(
		const hkp1Lin2AngJacobian& jac,
		hkSimdFloat32Parameter impulse,
		Acc* __restrict mA,
		Acc* __restrict mB)
	{
		hkVector4f impA;
		impA.setMul(mA->m_invMasses, impulse);
		hkVector4f impB;
		impB.setMul(mB->m_invMasses, impulse);

		mA->m_linearVel.addMul(jac.m_linear0, impA.getComponent<3>());
		mB->m_linearVel.subMul(jac.m_linear0, impB.getComponent<3>());
		mA->m_angularVel.addMul(impA, jac.m_angular[0]);
		mB->m_angularVel.addMul(jac.m_angular[1], impB);
	}
}

namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a4870
	template <typename Acc, typename Info, typename Step>
	void solve1dBilateral(
		const Info& info,
		const Step& temp,
		const hkpJacobian1dBilateralSchema& schema,
		Acc* __restrict mA,
		Acc* __restrict mB,
		hkpSolverElemTemp* __restrict temps)
	{
		const hkSimdFloat32 vel = hkSolver::getLinearDv0(schema.m_jac, mA, mB);
		const hkSimdFloat32 impulse = vel * schema.m_jac.getEffMassSr();
		hkSolver::applyImpulse(schema.m_jac, impulse, mA, mB);

		hkSimdFloat32 impulseApplied;
		impulseApplied.load<1>(&temps->m_impulseApplied);
		impulseApplied.add(impulse);
		impulseApplied.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dBilateral<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(
		const hkpSolverInfo&,
		const hknpAtomSolverStep&,
		const hkpJacobian1dBilateralSchema&,
		hknpVelocityAccumulator* __restrict,
		hknpVelocityAccumulator* __restrict,
		hkpSolverElemTemp* __restrict);
}
}   // namespace f4m_1417a4870
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4960
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a4960 {
// src: PC_PDB_2019 0x1417a4960, hknpConstraintAtomSolver.obj (layouts, params, locals, inlined helpers)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkp1Lin2AngJacobian (hkpJacobianElement.h in Havok 2013.2, getRhsSr/getEffMassSr)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const
	{
		return m_linear0.getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

// src: PC_PDB_2019 hkpJacobian1dBilateralUserTauSchema (m_jac, m_tau, m_damping)
class hkpJacobian1dBilateralUserTauSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	float m_tau;
	float m_damping;
	float m_padding[2];
};

// src: PC_PDB_2019 hkpSolverInfo (hkpSolverInfo.h in Havok 2013.2, fields used here)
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
};

struct hknpAtomSolverStep;

// src: PC_PDB_2019 hkpSolverElemTemp (hkpSolverElemTemp.h in Havok 2013.2)
struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

// src: PC_PDB_2019 `anonymous'::hknpVelocityAccumulator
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
	};
}

// src: hkSolver::getLinearDv0UserTau / applyImpulse (Havok constraint solver, hknpConstraintAtomSolver.obj inlined helpers)
namespace hkSolver
{
	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(const hkp1Lin2AngJacobian& jac, const VEL& mA, const VEL& mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping, const hkSimdFloat32& customRhs)
	{
		hkVector4f vel4;
		{
			hkVector4f linVelA; linVelA.setSub(mA.m_linearVel, mA.m_sumLinearVel);
			hkVector4f angVelA; angVelA.setSub(mA.m_angularVel, mA.m_sumAngularVel);
			hkVector4f linVelB; linVelB.setSub(mB.m_linearVel, mB.m_sumLinearVel);
			hkVector4f angVelB; angVelB.setSub(mB.m_angularVel, mB.m_sumAngularVel);
			hkVector4f c; c.setSub(linVelA, linVelB);
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			c.mul(jac.m_linear0);
			a.add(b);
			vel4.setAdd(a, c);
		}
		hkVector4f svel4;
		{
			hkVector4f linVelA = mA.m_sumLinearVel;
			hkVector4f angVelA = mA.m_sumAngularVel;
			hkVector4f linVelB = mB.m_sumLinearVel;
			hkVector4f angVelB = mB.m_sumAngularVel;
			hkVector4f c; c.setSub(linVelA, linVelB);
			hkVector4f a; a.setMul(angVelA, jac.m_angular[0]);
			hkVector4f b; b.setMul(angVelB, jac.m_angular[1]);
			c.mul(jac.m_linear0);
			a.add(b);
			svel4.setAdd(a, c);
		}
		const hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		svel4.mul(ru);
		vel4.mul(damping);
		hkVector4f dv; dv.setAdd(svel4, vel4);
		const hkSimdFloat32 rhsUpdate = dv.horizontalAdd3();
		return customRhs * tau - rhsUpdate;
	}

	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getLinearDv0UserTau(const hkp1Lin2AngJacobian& jac, const VEL& mA, const VEL& mB, const INFO& info, const hkSimdFloat32& tau, const hkSimdFloat32& damping)
	{
		return getLinearDv0UserTauWithCustomRhs(jac, mA, mB, info, tau, damping, jac.getRhsSr());
	}

	template<class VEL>
	__forceinline void applyImpulse(const hkSimdFloat32& imp, const hkp1Lin2AngJacobian& jac, VEL& mA, VEL& mB, hkpSolverElemTemp& sr)
	{
		hkVector4f impA; impA.setMul(imp, mA.m_invMasses);
		hkVector4f impB; impB.setMul(imp, mB.m_invMasses);
		hkVector4f impLinA; impLinA.setBroadcast<3>(impA);
		hkVector4f impLinB; impLinB.setBroadcast<3>(impB);
		impLinA.mul(jac.m_linear0);
		impLinB.mul(jac.m_linear0);
		mA.m_linearVel.add3clobberW(impLinA);
		mB.m_linearVel.sub3clobberW(impLinB);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 s; s.load<1>(&sr.m_impulseApplied);
		mA.m_angularVel.add3clobberW(impA);
		mB.m_angularVel.add3clobberW(impB);
		s = s + imp;
		s.store<1>(&sr.m_impulseApplied);
	}
}

namespace hknpAtomSolverFunctions
{
	template<class VEL, class INFO, class STEP>
	void solve1dBilateralUserTau(const INFO& info, const STEP& temp, const hkpJacobian1dBilateralUserTauSchema& schema, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp* __restrict temps);

	template<>
	void solve1dBilateralUserTau<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info, const hknpAtomSolverStep&, const hkpJacobian1dBilateralUserTauSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
	{
		hkSimdFloat32 tau; tau.load<1>(&schema.m_tau);
		hkSimdFloat32 damping; damping.load<1>(&schema.m_damping);
		const hkSimdFloat32 dv = hkSolver::getLinearDv0UserTau(schema.m_jac, *mA, *mB, info, tau, damping);
		const hkSimdFloat32 impulse = schema.m_jac.getEffMassSr() * dv;
		hkSolver::applyImpulse(impulse, schema.m_jac, *mA, *mB, temps[0]);
	}
}
}   // namespace f4m_1417a4960
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4bf0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417a4bf0 {
// src: PC_PDB_2019 0x1417a4bf0, hknpConstraintAtomSolver.obj (layouts, params, locals, inlined helpers)
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 hkp1Lin2AngJacobian (hkpJacobianElement.h in Havok 2013.2, getRhsSr/getEffMassSr)
class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear0;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const
	{
		return m_linear0.getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

// src: PC_PDB_2019 hkpJacobian1dFrictionSchema (m_jac, m_maxImpulse)
class hkpJacobian1dFrictionSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	float m_maxImpulse;
	float m_padding[3];
};

class hknpSimulationThreadContext;
struct hkpSolverInfo;
struct hknpAtomSolverStep;
class hkpSolverResults;

// src: PC_PDB_2019 hkpSolverElemTemp (hkpSolverElemTemp.h in Havok 2013.2)
struct hkpSolverElemTemp
{
	union
	{
		float m_impulseApplied;
		float m_usedImpulseFactor;
	};
};

// src: PC_PDB_2019 `anonymous'::hknpVelocityAccumulator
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
	};
}

// src: hkSolver::getLinearDv0 / applyImpulse (Havok constraint solver, hknpConstraintAtomSolver.obj inlined helpers)
namespace hkSolver
{
	template<class VEL, class INFO>
	__forceinline hkSimdFloat32 getLinearDv0(const hkp1Lin2AngJacobian& jac, const VEL& mA, const VEL& mB, const INFO&)
	{
		hkVector4f a; a.setSub(mA.m_linearVel, mB.m_linearVel);
		hkVector4f b; b.setMul(mA.m_angularVel, jac.m_angular[0]);
		hkVector4f c; c.setMul(mB.m_angularVel, jac.m_angular[1]);
		a.mul(jac.m_linear0);
		b.add(c);
		b.add(a);
		const hkSimdFloat32 vel = b.horizontalAdd3();
		const hkSimdFloat32 dv = jac.getRhsSr() - vel;
		return dv;
	}

	template<class VEL>
	__forceinline void applyImpulse(const hkSimdFloat32& imp, const hkp1Lin2AngJacobian& jac, VEL& mA, VEL& mB, hkpSolverElemTemp& sr)
	{
		hkVector4f impA; impA.setMul(imp, mA.m_invMasses);
		hkVector4f impB; impB.setMul(imp, mB.m_invMasses);
		hkVector4f impLinA; impLinA.setBroadcast<3>(impA);
		hkVector4f impLinB; impLinB.setBroadcast<3>(impB);
		impLinA.mul(jac.m_linear0);
		impLinB.mul(jac.m_linear0);
		mA.m_linearVel.add3clobberW(impLinA);
		mB.m_linearVel.sub3clobberW(impLinB);
		impA.mul(jac.m_angular[0]);
		impB.mul(jac.m_angular[1]);
		hkSimdFloat32 s; s.load<1>(&sr.m_impulseApplied);
		mA.m_angularVel.add3clobberW(impA);
		mB.m_angularVel.add3clobberW(impB);
		s = s + imp;
		s.store<1>(&sr.m_impulseApplied);
	}
}

namespace hknpAtomSolverFunctions
{
	template<class VEL, class INFO, class STEP>
	void solve1dFriction(const hknpSimulationThreadContext* tl, const INFO& info, const STEP& temp, const hkpJacobian1dFrictionSchema& schema, VEL* __restrict mA, VEL* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut);

	template<>
	void solve1dFriction<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hknpSimulationThreadContext*, const hkpSolverInfo& info, const hknpAtomSolverStep&, const hkpJacobian1dFrictionSchema& schema, hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict)
	{
		hkSimdFloat32 imp0;
		hkSimdFloat32 fimp0;
		hkSimdFloat32 maxImpulse;
		const hkSimdFloat32 dv0 = hkSolver::getLinearDv0(schema.m_jac, *mA, *mB, info);
		imp0 = schema.m_jac.getEffMassSr() * dv0;
		fimp0.setAbs(imp0);
		maxImpulse.load<1>(&schema.m_maxImpulse);
		if (fimp0 > maxImpulse)
		{
			hkSimdFloat32 factor; factor.setDiv(maxImpulse, fimp0);
			factor.store<1>(&temps[1].m_usedImpulseFactor);
			imp0.setFlipSign(maxImpulse, imp0);
		}
		else
		{
			temps[1].m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyImpulse(imp0, schema.m_jac, *mA, *mB, temps[0]);
	}
}
}   // namespace f4m_1417a4bf0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1417a4d30
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_1417a4d30 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

struct hkpSolverInfo;
struct hknpAtomSolverStep;

struct hkpSolverElemTemp
{
    union
    {
        hkReal m_impulseApplied;
        hkReal m_usedImpulseFactor;
    };
};

class hkp1Lin2AngJacobian
{
public:
    hkVector4f m_linear0;
    hkVector4f m_angular[2];

    template <typename Accumulator>
    __forceinline const hkSimdFloat32 getLinearDv0(const Accumulator& mA, const Accumulator& mB) const
    {
        hkVector4f linear;
        linear.setSub(mA.m_linearVel, mB.m_linearVel);
        linear.mul(m_linear0);
        hkVector4f sum;
        sum.setMul(m_angular[1], mB.m_angularVel);
        sum.addMul(m_angular[0], mA.m_angularVel);
        sum.add(linear);
        return m_linear0.getComponent<3>() - sum.horizontalAdd<3>();
    }

    __forceinline const hkSimdFloat32 getEffMassSr() const
    {
        return m_angular[0].getComponent<3>();
    }

    template <typename Accumulator>
    __forceinline void applyImpulse(hkSimdFloat32Parameter impulse, Accumulator& mA, Accumulator& mB) const
    {
        // Q14: copy-then-mul and linear updates before angular updates match the original register coloring and chaining.
        hkVector4f impulseA = mA.m_invMasses;
        impulseA.mul(impulse);
        hkVector4f impulseB = mB.m_invMasses;
        impulseB.mul(impulse);
        mA.m_linearVel.addMul(impulseA.getComponent<3>(), m_linear0);
        mB.m_linearVel.subMul(impulseB.getComponent<3>(), m_linear0);
        mA.m_angularVel.addMul(impulseA, m_angular[0]);
        mB.m_angularVel.addMul(impulseB, m_angular[1]);
    }
};

class hkpJacobian1dLinearLimitsSchema
{
public:
    hkp1Lin2AngJacobian m_jac;
    hkReal m_minRhs;
    hkReal m_maxRhs;
    hkReal m_padding[2];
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
    // src: PC_PDB_2019 0x1417a4d30
    template <typename Accumulator, typename SolverInfo, typename SolverStep>
    void solve1dLinLimits(const SolverInfo& info, const SolverStep& temp, const hkpJacobian1dLinearLimitsSchema& schema,
        Accumulator* __restrict mA, Accumulator* __restrict mB, hkpSolverElemTemp* __restrict temps)
    {
        // Q14: local references to *mA/*mB break the xmm0/xmm2 tie in getLinearDv0.
        Accumulator& accA = *mA;
        Accumulator& accB = *mB;

        hkSimdFloat32 negAppliedImpulse;
        negAppliedImpulse.load<1>(&temps->m_impulseApplied);
        negAppliedImpulse = -negAppliedImpulse;

        const hkSimdFloat32 dv = schema.m_jac.getLinearDv0(accA, accB);

        hkSimdFloat32 minRhs;
        minRhs.load<1>(&schema.m_minRhs);
        hkSimdFloat32 impulse = (dv - minRhs) * schema.m_jac.getEffMassSr();
        if (impulse > negAppliedImpulse)
        {
            schema.m_jac.applyImpulse(impulse, accA, accB);
            hkSimdFloat32 appliedImpulse;
            appliedImpulse.load<1>(&temps->m_impulseApplied);
            appliedImpulse.add(impulse);
            appliedImpulse.store<1>(&temps->m_impulseApplied);
        }

        hkSimdFloat32 maxRhs;
        maxRhs.load<1>(&schema.m_maxRhs);
        impulse = (dv - maxRhs) * schema.m_jac.getEffMassSr();
        if (impulse < negAppliedImpulse)
        {
            schema.m_jac.applyImpulse(impulse, accA, accB);
            hkSimdFloat32 appliedImpulse;
            appliedImpulse.load<1>(&temps->m_impulseApplied);
            appliedImpulse.add(impulse);
            appliedImpulse.store<1>(&temps->m_impulseApplied);
        }
    }

    template void solve1dLinLimits<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hkpSolverInfo& info,
        const hknpAtomSolverStep& temp, const hkpJacobian1dLinearLimitsSchema& schema,
        hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB, hkpSolverElemTemp* __restrict temps);
}
}   // namespace f4m_1417a4d30
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")

// @f4 0x1417a4ee0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
namespace f4m_1417a4ee0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_SIMDFLOAT32_MEMBER_COMPARISONS

class hknpSimulationThreadContext;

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

struct hknpSolverStep
{
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	hkUint32 m_flags;
	hkUint32 unk24;
	hkUint32 unk28;
	hkUint32 unk2C;
};

struct hknpAtomSolverStep : public hknpSolverStep
{
	const void* m_headerSchema;
};

struct hkpSolverElemTemp
{
	hkFloat32 m_impulseApplied;
	hkFloat32 m_usedImpulseFactor;
};

struct hkpSolverResults
{
	hkFloat32 m_impulseApplied;
	hkFloat32 m_internalSolverData;
};

struct hkp1dMotorSolverInfo
{
	hkFloat32 m_maxImpulsePerSubstep;
	hkFloat32 m_minImpulsePerSubstep;
	hkFloat32 m_motorVelocity;
	hkFloat32 m_tau;
	hkFloat32 m_damping;
};

class hkp1Lin2AngJacobian
{
public:
	hkVector4f m_linear;
	hkVector4f m_angular[2];

	__forceinline const hkSimdFloat32 getRhsSr() const
	{
		return m_linear.getComponent<3>();
	}

	__forceinline const hkSimdFloat32 getEffMassSr() const
	{
		return m_angular[0].getComponent<3>();
	}
};

class hkpJacobian1dLinearMotorSchema
{
public:
	hkp1Lin2AngJacobian m_jac;
	hkp1dMotorSolverInfo m_motorSolverInfo;
	hkFloat32 m_padding[3];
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

		__forceinline hkVector4f getSumAngularVel() const { return m_sumAngularVel; }
		__forceinline hkVector4f getSumLinearVel() const { return m_sumLinearVel; }
	};
}

namespace hkSolver
{
	template <typename Acc, typename Info>
	hkSimdFloat32 getLinearDv0UserTauWithCustomRhs(
		const hkp1Lin2AngJacobian& jac,
		const Acc* mA,
		const Acc* mB,
		const Info& info,
		const hkSimdFloat32& tau,
		const hkSimdFloat32& damping,
		const hkSimdFloat32& rhs)
	{
		hkSimdFloat32 ru = info.m_invIntegrateVelocityFactor.getComponent<0>() * tau;
		// Q14: A's velocities and B's linear velocity read through local references, B's angular velocity through
		// the pointer, and c built by copy-then-sub: this colours the angular chains as in the game (B in xmm0,
		// A in xmm4) and reloads mA before mB.
		const Acc& accA = *mA;
		const Acc& accB = *mB;
		hkVector4f angVelA;
		angVelA.setSub(accA.m_angularVel, accA.m_sumAngularVel);
		hkVector4f angVelB;
		angVelB.setSub(mB->m_angularVel, mB->m_sumAngularVel);
		hkVector4f a2;
		a2.setMul(angVelA, jac.m_angular[0]);
		hkVector4f b2;
		b2.setMul(angVelB, jac.m_angular[1]);
		hkVector4f vel4;
		vel4.setAdd(a2, b2);
		hkVector4f linVelB;
		linVelB.setSub(accB.m_linearVel, accB.m_sumLinearVel);
		hkVector4f linVelA;
		linVelA.setSub(accA.m_linearVel, accA.m_sumLinearVel);
		hkVector4f c = mA->getSumLinearVel();
		c.sub(mB->getSumLinearVel());
		c.mul(jac.m_linear);
		linVelA.sub(linVelB);
		linVelA.mul(jac.m_linear);
		vel4.add(linVelA);
		hkVector4f b;
		b.setMul(mB->getSumAngularVel(), jac.m_angular[1]);
		hkVector4f a;
		a.setMul(mA->getSumAngularVel(), jac.m_angular[0]);
		hkVector4f svel4;
		svel4.setAdd(a, b);
		svel4.add(c);
		svel4.mul(ru);
		vel4.mul(damping);
		vel4.add(svel4);
		hkSimdFloat32 rhsUpdate = tau * rhs;
		return rhsUpdate - vel4.horizontalAdd<3>();
	}

	template <typename Acc>
	__forceinline void applyImpulse(const hkp1Lin2AngJacobian& jac, Acc* mA, Acc* mB, hkSimdFloat32Parameter impulse)
	{
		// Q14: the linear updates before the angular ones give the game's store order.
		hkVector4f impulseA = mA->m_invMasses;
		impulseA.mul(impulse);
		hkVector4f impulseB = mB->m_invMasses;
		impulseB.mul(impulse);
		mA->m_linearVel.addMul(impulseA.getComponent<3>(), jac.m_linear);
		mB->m_linearVel.subMul(impulseB.getComponent<3>(), jac.m_linear);
		mA->m_angularVel.addMul(impulseA, jac.m_angular[0]);
		mB->m_angularVel.addMul(impulseB, jac.m_angular[1]);
	}
}

namespace hknpAtomSolverFunctions
{
	// src: PC_PDB_2019 0x1417a4ee0
	template <typename Acc, typename Info, typename Step>
	void solve1dLinearMotor(const hknpSimulationThreadContext* tl, const Info& info, const Step& temp,
		const hkpJacobian1dLinearMotorSchema& schema, Acc* __restrict mA, Acc* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut)
	{
		const hkp1dMotorSolverInfo& motorInfo = schema.m_motorSolverInfo;
		// Q14: tau is loaded up front; the other motor values are loaded where they are first used, which places their
		// loads at the first free register as in the game.
		hkSimdFloat32 motorTau;
		motorTau.load<1>(&motorInfo.m_tau);
		hkSimdFloat32 motorVelocity;
		motorVelocity.load<1>(&motorInfo.m_motorVelocity);
		hkSimdFloat32 customAngularRhs = motorVelocity * temp.m_frictionRhsFactor + schema.m_jac.getRhsSr();
		hkSimdFloat32 motorDamping;
		motorDamping.load<1>(&motorInfo.m_damping);
		hkSimdFloat32 dv0 = hkSolver::getLinearDv0UserTauWithCustomRhs(schema.m_jac, mA, mB, info, motorTau, motorDamping, customAngularRhs);
		hkSimdFloat32 impulse = dv0 * schema.m_jac.getEffMassSr();
		hkSimdFloat32 maxImpulsePerSubstep;
		maxImpulsePerSubstep.load<1>(&motorInfo.m_maxImpulsePerSubstep);
		hkSimdFloat32 minImpulsePerSubstep;
		minImpulsePerSubstep.load<1>(&motorInfo.m_minImpulsePerSubstep);

		// Q14: the factor is stored inside each branch; the else branch stores the constant as a plain float.
		hkSimdFloat32 factor;
		if (impulse > maxImpulsePerSubstep)
		{
			factor.setDiv(maxImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = maxImpulsePerSubstep;
		}
		else if (impulse < minImpulsePerSubstep)
		{
			factor.setDiv(minImpulsePerSubstep, impulse);
			factor.store<1>(&temps->m_usedImpulseFactor);
			impulse = minImpulsePerSubstep;
		}
		else
		{
			temps->m_usedImpulseFactor = 1.0f;
		}
		hkSolver::applyImpulse(schema.m_jac, mA, mB, impulse);
		hkSimdFloat32 appliedImpulse;
		appliedImpulse.load<1>(&temps->m_impulseApplied);
		appliedImpulse.add(impulse);
		appliedImpulse.store<1>(&temps->m_impulseApplied);
	}

	template void solve1dLinearMotor<hknpVelocityAccumulator, hkpSolverInfo, hknpAtomSolverStep>(const hknpSimulationThreadContext* tl,
		const hkpSolverInfo& info, const hknpAtomSolverStep& temp, const hkpJacobian1dLinearMotorSchema& schema,
		hknpVelocityAccumulator* __restrict mA, hknpVelocityAccumulator* __restrict mB,
		hkpSolverElemTemp* __restrict temps, hkpSolverResults* __restrict solverOut);
}
}   // namespace f4m_1417a4ee0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_SIMDFLOAT32_MEMBER_COMPARISONS")
