// src/f4staging/f4blk_141760000_4_o2_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hknpSolverInfo.h"

// @f4 0x141764970
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141764970 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: PC_PDB_2019 0x141764970, hknpSolverInfo::setStepInfo
void FUN_141764970(hknpSolverInfo* solverInfo, const hkVector4f& gravity, float collisionTolerance,
                  float dt, int numSubsteps, int numMicrosteps)
{
    solverInfo->m_numSteps = numSubsteps;
    solverInfo->m_numMicroSteps = numMicrosteps;
    solverInfo->m_expectedDeltaTime = dt;
    // Q14: The tolerance and time assignments retain the original scheduling.
    solverInfo->m_collisionTolerance.setFromFloat(collisionTolerance);
    solverInfo->m_deltaTime.setFromFloat(dt);
    solverInfo->m_invNumSteps = 1.0f / static_cast<float>(numSubsteps);
    solverInfo->m_invNumMicroSteps = 1.0f / static_cast<float>(numMicrosteps);

    // Q14: Convert the time values before assigning them to the solver.
    hkSimdFloat32 invDeltaTime;
    invDeltaTime.setFromFloat(1.0f / dt);
    hkSimdFloat32 subStepDeltaTime;
    subStepDeltaTime.setFromFloat(dt * solverInfo->m_invNumSteps);
    hkSimdFloat32 substepCount;
    substepCount.setFromInt32(numSubsteps);
    solverInfo->m_invDeltaTime = invDeltaTime;
    solverInfo->m_subStepDeltaTime = subStepDeltaTime;
    solverInfo->m_subStepInvDeltaTime.setMul(substepCount, invDeltaTime);

    solverInfo->m_globalAccelerationPerSubStep.setMul(gravity, solverInfo->m_subStepDeltaTime);
    solverInfo->m_globalAccelerationPerStep.setMul(gravity, solverInfo->m_deltaTime);
    solverInfo->m_globalAccelerationPerStep.setW(solverInfo->m_globalAccelerationPerStep.length<3>());

    const float subStepInvDeltaTime = solverInfo->m_subStepInvDeltaTime.getReal();
    solverInfo->m_rhsFactor.setFromFloat(subStepInvDeltaTime * solverInfo->m_tauDivDamp);
    solverInfo->m_frictionRhsFactor.setFromFloat(-(subStepInvDeltaTime * solverInfo->m_frictionTauDivDamp));

    const hkSimdFloat32 gravityLength = gravity.length<3>();
    solverInfo->m_nominalGravityLength = gravityLength.getReal();
    if (gravityLength.isEqualZero())
        solverInfo->m_nominalGravityLength = 9.81f;
}
}   // namespace f4m_141764970
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
