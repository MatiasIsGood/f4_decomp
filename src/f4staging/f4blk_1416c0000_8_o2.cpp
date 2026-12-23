// src/f4staging/f4blk_1416c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416c8600
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416c8600 {
#define g_vectorfConstants g_143828450

// src: PC_PDB_2019 0x1416c8600

typedef struct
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
} hknpSolverInfo;

namespace StreamContactSolver
{
    typedef struct
    {
        hkVector4f m_angular[2];
    } JacAngular;

    template <typename T>
    void calcLinearRhs(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        T const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut)
    {
        hkSimdFloat32 linRecoveryDist = (si.m_unitScale * si.m_deltaTime) * linRecovVel;
        hkSimdFloat32 distOffset = *distOffsetInOut;
        hkSimdFloat32 estimRhs;
        if (!reset)
        {
            estimRhs = prevVel * si.m_deltaTime + prevRhs;
        }
        else
        {
            estimRhs = prevRhs;
        }
        hkSimdFloat32 secondOrderThreshold = -hkSimdFloat32::getConstant<HK_QUADREAL_EPS>();

        if (distOffset >= secondOrderThreshold && dist > estimRhs - linRecoveryDist)
        {
            *rhsOut = dist;
        }
        else
        {
            hkSimdFloat32 zero = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
            hkSimdFloat32 recoveryDist;
            if (!reset)
            {
                recoveryDist.setMin(expRecovVel * distOffset, linRecoveryDist);
            }
            else
            {
                recoveryDist.setMin(expRecovVel * dist, linRecoveryDist);
                recoveryDist.setMax(zero, recoveryDist);
            }

            hkSimdFloat32 negEstimRhs;
            negEstimRhs.setMin(estimRhs, zero);

            hkSimdFloat32 rhs;
            rhs.setSub(dist, distOffset);
            hkSimdFloat32 secondOrderError = negEstimRhs - rhs;
            rhs.sub(recoveryDist);

            secondOrderError.setSelect(
                secondOrderError.greater(recoveryDist * hkSimdFloat32::getConstant<HK_QUADREAL_2>() + linRecoveryDist),
                secondOrderError,
                zero);

            distOffset.setMax(distOffset + recoveryDist - secondOrderError, dist - recoveryDist);
            distOffset.setMin(distOffset, secondOrderThreshold);
            *distOffsetInOut = distOffset;
            *rhsOut = rhs + secondOrderError;
        }
    }

    template void calcLinearRhs<JacAngular>(
        hknpSolverInfo const& si,
        unsigned char reset,
        hkSimdFloat32 const& linRecovVel,
        hkSimdFloat32 const& expRecovVel,
        hkSimdFloat32 const& dist,
        hkSimdFloat32 const& prevVel,
        hkSimdFloat32 const& prevRhs,
        JacAngular const* ja,
        hkSimdFloat32* __restrict distOffsetInOut,
        hkSimdFloat32* __restrict rhsOut);
}
}   // namespace f4m_1416c8600
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416c8d30
namespace f4m_1416c8d30 {
struct Node_1416c8d30
{
    uint64_t unk00;
    uint64_t unk08;
    Node_1416c8d30* next;
    uint64_t unk18;
    uint8_t key;
};

typedef void (*Callback_1416c8d30)(Node_1416c8d30* node, void* arg);

Node_1416c8d30* FUN_1416c8d30(Callback_1416c8d30 callback, Node_1416c8d30* node, void* arg)
{
    uint8_t key = node->key;

    while (node != 0)
    {
        if (callback != 0)
            callback(node, arg);

        node = node->next;
        if (node == 0 || node->key != key)
            break;
    }

    return node;
}
}   // namespace f4m_1416c8d30
