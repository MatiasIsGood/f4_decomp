// src/f4staging/f4blk_1416c0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c8020
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416c8020 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpSolverInfo
{
    hkReal m_tau;                                   // 0x00
    hkReal m_frictionTau;                           // 0x04
    hkUint8 pad08[0x08];
    hkSimdFloat32 m_damping;                        // 0x10
    hkSimdFloat32 m_deltaTime;                      // 0x20
    hkSimdFloat32 m_invDeltaTime;                   // 0x30
    hkSimdFloat32 m_subStepDeltaTime;               // 0x40
    hkSimdFloat32 m_subStepInvDeltaTime;            // 0x50
    hkSimdFloat32 m_distanceToLinearTim;            // 0x60
    hkSimdFloat32 m_linearTimToDistance;            // 0x70
    hkSimdFloat32 m_collisionTolerance;             // 0x80
    hkSimdFloat32 m_unitScale;                      // 0x90
    hkSimdFloat32 m_collisionAccuracy;              // 0xa0
    hkReal m_maxApproachSpeedForHighQualitySolver;  // 0xb0
    int m_numSteps;                                 // 0xb4
    hkReal m_invNumSteps;                           // 0xb8
    int m_numMicroSteps;                            // 0xbc
    hkReal m_invNumMicroSteps;                      // 0xc0
    hkReal m_nominalGravityLength;                  // 0xc4
    hkReal m_expectedDeltaTime;                     // 0xc8
    hkUint32 m_stepSolveCount;                      // 0xcc
    hkVector4f m_globalAccelerationPerSubStep;      // 0xd0
    hkVector4f m_globalAccelerationPerStep;         // 0xe0
    hkVector4f m_integrateVelocityFactor;           // 0xf0
    hkVector4f m_invIntegrateVelocityFactor;        // 0x100
    hkSimdFloat32 m_rhsFactor;                      // 0x110
    hkSimdFloat32 m_frictionRhsFactor;              // 0x120
    hkReal m_dampDivTau;                            // 0x130
    hkReal m_tauDivDamp;                            // 0x134
    hkReal m_dampDivFrictionTau;                    // 0x138
    hkReal m_frictionTauDivDamp;                    // 0x13c
};

namespace StreamContactSolver
{
    template <int N>
    void calcFrictionRhs(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs)
    {
        hkVector4f armA; armA.setSub(frictPoint, comA);
        hkVector4f angVelA; angVelA._setRotatedDir(orientA, prevAngVelA);
        hkVector4f va; va.setCross(angVelA, armA);
        va.add(prevLinVelA);
        hkVector4f diffVel = va;
        if (N == 0)
        {
            hkVector4f armB; armB.setSub(frictPoint, comB);
            hkVector4f angVelB; angVelB._setRotatedDir(orientB, prevAngVelB);
            hkVector4f vb; vb.setCross(angVelB, armB);
            vb.add(prevLinVelB);
            diffVel.sub(vb);
            angVelA.sub(angVelB);
        }
        const hkSimdFloat32 oldAngRhs = ioRhsVec.getW();
        ioRhsVec.addMul(diffVel, solverInfo.m_deltaTime);
        ioRhsVec.mul(frictRhsMultiplier);
        hkVector4f planeRhsVec; planeRhsVec.setSubMul(ioRhsVec, frictNormal, ioRhsVec.dot<3>(frictNormal));
        const hkSimdFloat32 angRhs = (oldAngRhs + frictNormal.dot<3>(angVelA) * solverInfo.m_deltaTime) * frictRhsMultiplier;
        rhs.set(frictTan1.dot<3>(planeRhsVec), frictTan2.dot<3>(planeRhsVec), angRhs, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
        rhs.mul(solverInfo.m_frictionRhsFactor);
        ioRhsVec.setXYZ_W(planeRhsVec, angRhs);
    }

    // src: PC_PDB_2019 0x1416c8020
    template void calcFrictionRhs<1>(const hknpSolverInfo& solverInfo,
        const hkVector4f& comA, const hkRotationf& orientA, const hkVector4f& prevLinVelA, const hkVector4f& prevAngVelA,
        const hkVector4f& comB, const hkRotationf& orientB, const hkVector4f& prevLinVelB, const hkVector4f& prevAngVelB,
        const hkVector4f& frictPoint, const hkVector4f& frictNormal, const hkVector4f& frictTan1, const hkVector4f& frictTan2,
        const hkSimdFloat32& frictRhsMultiplier, hkVector4f& ioRhsVec, hkVector4f& rhs);
}
}   // namespace f4m_1416c8020
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
