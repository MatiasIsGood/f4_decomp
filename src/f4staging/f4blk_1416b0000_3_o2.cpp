// src/f4staging/f4blk_1416b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1416b3140
namespace f4m_1416b3140 {
// src: REASONED sets or clears one field bit according to the requested state.
void SetByteBitAt1Mask4(uint8_t* fields, bool enabled) {
    if (enabled) {
        fields[1] |= 0x4;
    } else {
        fields[1] &= ~0x4;
    }
}
}   // namespace f4m_1416b3140

// @f4 0x1416b34a0
namespace f4m_1416b34a0 {
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    unsigned int m_bodyA;
    unsigned int m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    hkPackedUnitVector<3> m_contactPlaneNormal;
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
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

struct hknpStreamContactJacobianUtil
{
    static void calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut);
};

// src: PC_PDB_2019 0x1416b34a0
void hknpStreamContactJacobianUtil::calcDistances(hknpStreamContactJacobian const* jh, hknpSolverInfo const& si, float* __restrict distancesOut)
{
    hkSimdFloat32 f = -(hkSimdFloat32::fromFloat(si.m_dampDivTau) * si.m_subStepDeltaTime);
    int numPoints = hkMath::min2(jh->m_numPoints, (hkUint8)4);
    const hkVector4f* jac = reinterpret_cast<const hkVector4f*>(jh + 1);
    for (int i = 0; i < numPoints; ++i)
    {
        hkSimdFloat32 rhs = jac[1].getComponent<3>();
        (rhs * f).store<1>(distancesOut);
        ++distancesOut;
        jac += 2;
    }
}
}   // namespace f4m_1416b34a0

// @f4 0x1416b3510
namespace f4m_1416b3510 {
// src: PC_PDB_2019 0x1416b3510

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

struct hknpJacobianAngular
{
    hkVector4f m_angular0;
    float m_angular1[3];
    float m_distance;
};

struct hknpManifoldCollisionCache;
struct hknpStreamContactJacobian
{
    unsigned char m_type;
    unsigned char m_flags;
    unsigned char m_numPoints;
    unsigned char m_frictionType;
    unsigned char m_modTypes;
    unsigned char m_manifoldType;
    unsigned char m_clipImpulseFraction;
    unsigned char m_padding0;
    uint32_t m_bodyA;
    uint32_t m_bodyB;
    unsigned int m_solverVelIdA;
    unsigned int m_solverVelIdB;
    float m_clipMaxImpulse;
    unsigned int m_padding1;
    hkVector4f m_normal;
    uint16_t m_contactPlaneNormal[3];
    unsigned short m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;

    hknpJacobianAngular* getJacAng()
    {
        return reinterpret_cast<hknpJacobianAngular*>(this + 1);
    }
};

struct hknpStreamContactJacobianUtil
{
    static void setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh);
};

void hknpStreamContactJacobianUtil::setDistances(const hknpSolverInfo& si, const float* distances, hknpStreamContactJacobian* __restrict jh)
{
    const float f = -si.m_rhsFactor.getReal();
    hknpJacobianAngular* ja = jh->getJacAng();
    const int numPoints = hkMath::min2<unsigned char>(jh->m_numPoints, 4);
    for (int i = 0; i < numPoints; ++i, ++ja)
    {
        ja->m_distance = f * distances[i];
    }
}
}   // namespace f4m_1416b3510

// @f4 0x1416b35e0
namespace f4m_1416b35e0 {
uint32_t FUN_1416b35e0(uint64_t arg1, uint64_t arg2)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(arg2 + 0x8);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1416b35e0

// @f4 0x1416b3610
namespace f4m_1416b3610 {
uint32_t FUN_1416b3610(uint64_t arg1, uint64_t arg2)
{
    const int32_t value1 = *reinterpret_cast<const int32_t*>(arg2 + 0xc);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const int32_t value3 = *reinterpret_cast<const int32_t*>(value2 + ((static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8) + static_cast<uint64_t>(static_cast<int64_t>(value1)) + (static_cast<uint64_t>(static_cast<int64_t>(value1)) * 8)) * 8) + 0x68);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>((static_cast<uint64_t>(static_cast<int64_t>(value3)) << 7) + value4 + 0x3e);
    return static_cast<uint32_t>(value5);
}
}   // namespace f4m_1416b3610

// @f4 0x1416b3640
namespace f4m_1416b3640 {
extern const uint32_t DAT_142dc0c58[];

struct hknpBodyId;
class hkVector4f;
class hkPackedUnitVector3;
struct hknpManifoldCollisionCache;

struct hknpStreamContactJacobian
{
    uint8_t m_type;
    uint8_t m_flags;
    uint8_t m_numPoints;
    uint8_t m_frictionType;
    uint8_t m_modTypes;
    uint8_t m_manifoldType;
    uint8_t m_clipImpulseFraction;
    uint8_t m_padding0;
    hknpBodyId* m_bodyA;
    hknpBodyId* m_bodyB;
    uint32_t m_solverVelIdA;
    uint32_t m_solverVelIdB;
    float m_clipMaxImpulse;
    uint32_t m_padding1;
    hkVector4f* m_normal;
    hkPackedUnitVector3* m_contactPlaneNormal;
    uint16_t m_padding2;
    hknpManifoldCollisionCache* m_manifoldCache;
};

struct hknpStreamContactJacobianUtil
{
    static int getTotalSize(hknpStreamContactJacobian const* jac);
};

// src: PC_PDB_2019 0x1416b3640
int hknpStreamContactJacobianUtil::getTotalSize(hknpStreamContactJacobian const* jac)
{
    uint8_t flags = jac->m_modTypes;
    uint8_t type = jac->m_frictionType;
    uint64_t base = DAT_142dc0c58[type];
    uint32_t extra;

    if (flags != 0)
    {
        uint64_t part1 = ((uint64_t)flags << 3) & 0x10;
        uint64_t part2 = ((uint64_t)flags << 4) & 0x10;
        uint32_t part3 = (flags & 0x1c) ? 0x10 : 0;
        extra = (uint32_t)(part1 + part2 + part3 + 0x10);
    }
    else
    {
        extra = 0;
    }

    uint32_t points = jac->m_numPoints;
    return ((points + 2u) << 5) + (uint32_t)base + extra;
}
}   // namespace f4m_1416b3640
