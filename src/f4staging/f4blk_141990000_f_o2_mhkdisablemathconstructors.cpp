// src/f4staging/f4blk_141990000_f_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14199f330
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_14199f330 {
// src: rebuilt from the listing and PDB layouts (PDB facts via Geiger-1 hklayout); body written against the Havok 2014 SDK hkMx API (Common/Base/Math/Vector/Mx/hkMxRealf.h: setDot, setSqrtInverse, gatherWithOffset, setBroadcast, setMin, setConstant, less; hkMxVector setSelect/mul); no SDK code copied
// target: ??$_stabilize@$03@hknpSolverIntegrator@@SAXAEBUhknpSolverInfo@@QEAPEIBVhknpMotionProperties@@AEAV?$hkMxVector@$03@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/Integrator/hknpSolverIntegrator.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
class hknpMotionProperties;
struct hknpSolverInfo;
class hknpSolverIntegrator;
class hknpSolverIntegrator
{
public:
	template<int V0> static void _stabilize(hknpSolverInfo const & solverInfo, hknpMotionProperties const * __restrict * const motionProperties, hkMxVector<4> & velInOut);
};
struct hknpSolverInfo
{
	float m_tau;
	float m_frictionTau;
	hkSimdFloat32 m_damping;
	hkSimdFloat32 m_deltaTime;
	hkSimdFloat32 m_invDeltaTime;
	hkSimdFloat32 m_subStepDeltaTime;
	hkSimdFloat32 m_subStepInvDeltaTime;
	hkSimdFloat32 m_distanceToLinearTim;
	hkSimdFloat32 m_linearTimToDistance;
	hkSimdFloat32 m_collisionTolerance;
	hkSimdFloat32 m_unitScale;
	hkSimdFloat32 m_collisionAccuracy;
	float m_maxApproachSpeedForHighQualitySolver;
	int m_numSteps;
	float m_invNumSteps;
	int m_numMicroSteps;
	float m_invNumMicroSteps;
	float m_nominalGravityLength;
	float m_expectedDeltaTime;
	unsigned int m_stepSolveCount;
	hkVector4f m_globalAccelerationPerSubStep;
	hkVector4f m_globalAccelerationPerStep;
	hkVector4f m_integrateVelocityFactor;
	hkVector4f m_invIntegrateVelocityFactor;
	hkSimdFloat32 m_rhsFactor;
	hkSimdFloat32 m_frictionRhsFactor;
	float m_dampDivTau;
	float m_tauDivDamp;
	float m_dampDivFrictionTau;
	float m_frictionTauDivDamp;
};
class hknpMotionProperties
{
public:
	enum FlagsEnum {};
	unsigned int m_isExclusive;
	hkFlags<hknpMotionProperties::FlagsEnum,unsigned int> m_flags;
	float m_gravityFactor;
	float m_timeFactor;
	float m_maxLinearSpeed;
	float m_maxAngularSpeed;
	float m_linearDamping;
	float m_angularDamping;
	float m_solverStabilizationSpeedThreshold;
	float m_solverStabilizationSpeedReduction;
	float m_maxDistSqrd;
	float m_maxRotSqrd;
	float m_invBlockSize;
	short m_pathingUpperThreshold;
	short m_pathingLowerThreshold;
	unsigned char m_numDeactivationFrequencyPasses;
	unsigned char m_deactivationVelocityScaleSquare;
	unsigned char m_minimumPathingVelocityScaleSquare;
	unsigned char m_spikingVelocityScaleThresholdSquared;
	unsigned char m_minimumSpikingVelocityScaleSquared;
};
template<> void hknpSolverIntegrator::_stabilize<4>(hknpSolverInfo const & solverInfo, hknpMotionProperties const * __restrict * const motionProperties, hkMxVector<4> & velInOut)
{
	hkMxReal<4> velLenSqrd;
	velLenSqrd.setDot<3>(velInOut, velInOut);
	hkMxReal<4> invVelLen;
	invVelLen.setSqrtInverse<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>(velLenSqrd);
	hkMxReal<4> velLen;
	velLen.setMul(velLenSqrd, invVelLen);
	hkMxReal<4> linFactor;
	linFactor.gatherWithOffset<0x24>((const void**)motionProperties);
	hkMxReal<4> subStepDt;
	subStepDt.setBroadcast(solverInfo.m_subStepDeltaTime);
	linFactor.mul(subStepDt);
	linFactor.setMin(linFactor, velLen);
	linFactor.mul(invVelLen);
	hkMxReal<4> one;
	one.setConstant<HK_QUADREAL_1>();
	linFactor.setSub(one, linFactor);
	hkMxReal<4> threshold;
	threshold.gatherWithOffset<0x20>((const void**)motionProperties);
	hkMxMask<4> mask;
	threshold.less(velLen, mask);
	hkMxVector<4> dampledLinVel;
	dampledLinVel = velInOut;
	dampledLinVel.mul(linFactor);
	velInOut.setSelect(mask, velInOut, dampledLinVel);
}
}   // namespace f4m_14199f330
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x14199f7b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14199f7b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpMotionProperties;

// src: PDB 1.10.155 (class hknpMotion: the members at their offsets, the size, 0x80; the identifier members are plain integers here, the PDB's are hknpBodyId, a handle and hknpMotionPropertiesId)
class hknpMotion
{
public:
	hkVector4f m_centerOfMassAndMassFactor;
	hkQuaternionf m_orientation;
	hkHalf m_inverseInertia[4];
	unsigned int m_firstAttachedBodyId;
	unsigned int m_solverId;
	hkHalf m_linearVelocityCage[3];
	hkHalf m_integrationFactor;
	unsigned short m_motionPropertiesId;
	hkHalf m_maxLinearAccelerationDistancePerStep;
	hkHalf m_maxRotationToPreventTunneling;
	unsigned char m_cellIndex;
	unsigned char m_spaceSplitterWeight;
	hkVector4f m_linearVelocity;
	hkVector4f m_angularVelocity;
	hkVector4f m_previousStepLinearVelocity;
	hkVector4f m_previousStepAngularVelocity;
};

// src: Havok 2014.1.0 SDK, hkMxUnroll.h
template<int START, int END, int STEP = 1>
struct hkMxUnroller
{
	template<typename ACTION>
	__forceinline static void step(ACTION& action)
	{
		action.step<START>();
		hkMxUnroller<START+STEP, END, STEP>::step(action);
	}
};

template<int END, int STEP>
struct hkMxUnroller<END, END, STEP>
{
	template<typename ACTION>
	__forceinline static void step(ACTION& action) { }
};

// src: PDB 1.10.155 (struct MaxAccelerationCalculator<4>: the members at their offsets, the size, 0xa0)
template <int MotionLaneCount>
struct MaxAccelerationCalculator
{
	const hknpSolverSumVelocity* m_sumVels;
	const hknpMotion** m_motions;
	hkSimdFloat32 m_frameInvDeltaTime;
	hkMxVector<MotionLaneCount> m_maxDeltaVel;
	hkMxVector<MotionLaneCount> m_linearVelocityCage;

	template <int MotionLaneIndex>
	void step()
	{
		hkSimdFloat32 maxLinearAccelerationDistancePerStep;
		maxLinearAccelerationDistancePerStep.setFromHalf(m_motions[MotionLaneIndex]->m_maxLinearAccelerationDistancePerStep);
		m_maxDeltaVel.m_vec.v[MotionLaneIndex].setAll(maxLinearAccelerationDistancePerStep * m_frameInvDeltaTime);
		m_linearVelocityCage.m_vec.v[MotionLaneIndex].load<3>(m_motions[MotionLaneIndex]->m_linearVelocityCage);
		m_linearVelocityCage.m_vec.v[MotionLaneIndex].zeroComponent<3>();
	}
};

template <int MotionLaneCount>
void calcLinearVelocityLimits_forEntireFrame(const hknpSolverVelocity* __restrict solverVels, const hknpSolverSumVelocity* __restrict sumVels, const hknpMotion** const motions, const hknpMotionProperties* __restrict motionProperties, const hkSimdFloat32& frameInvDeltaTime, hkMxVector<MotionLaneCount>& upperLimit, hkMxVector<MotionLaneCount>& lowerLimit);

// src: PC_PDB_2019 0x14199f7b0
template <>
void calcLinearVelocityLimits_forEntireFrame<4>(const hknpSolverVelocity* __restrict solverVels, const hknpSolverSumVelocity* __restrict sumVels, const hknpMotion** const motions, const hknpMotionProperties* __restrict motionProperties, const hkSimdFloat32& frameInvDeltaTime, hkMxVector<4>& upperLimit, hkMxVector<4>& lowerLimit)
{
	hkMxVector<4> oldVelocity;
	oldVelocity.gatherWithOffset<0x40>((const void**)motions);

	MaxAccelerationCalculator<4> calcLimit;
	calcLimit.m_sumVels = sumVels;
	calcLimit.m_motions = motions;
	calcLimit.m_frameInvDeltaTime = frameInvDeltaTime;
	hkMxUnroller<0, 4, 1>::step(calcLimit);

	hkMxVector<4> zero;
	zero.setZero();
	lowerLimit.setMin(oldVelocity, zero);
	upperLimit.setMax(oldVelocity, zero);
	lowerLimit.setMin(lowerLimit, calcLimit.m_linearVelocityCage);
	upperLimit.setMax(upperLimit, calcLimit.m_linearVelocityCage);
	hkMxVector<4> maxDeltaVel = calcLimit.m_maxDeltaVel; // Q14: copy of the calculator max-delta vector, kept for the bytes (the PDB lists no such local); 689 B with it, 684 B without, where six instructions in the final add differ
	lowerLimit.sub(maxDeltaVel);
	upperLimit.add(maxDeltaVel);
}
}   // namespace f4m_14199f7b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
