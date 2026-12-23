// src/f4staging/f4blk_1416d0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1416dbd90
namespace f4m_1416dbd90 {
struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

struct hknpContactJacobian;
struct hkcdManifold4;

struct hknpContactSolverType {
    enum Enum : int;
};

struct hknpSolverInfo {
    unsigned char m_stepState[0x20];
    hkSimdFloat32 m_stepDeltaTime;
    unsigned char m_solverState[0x60];
    hkSimdFloat32 m_maxCorrectionVelocity;
};

class hknpBody {
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class __declspec(align(16)) hknpMotion {
    unsigned char m_motionState[0x80];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
};

class hknpMotionManager {
public:
    unsigned char m_motionSlots[8];
    hkArray<hknpMotion> m_motions;
    unsigned char m_remainingState[0x220];
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    class ScopedReadAccess {
    public:
        explicit ScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ScopedReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

private:
    unsigned char m_state[0x40];
};

class hknpWorld : public hkReferencedObject {
public:
    hknpContactSolverType::Enum getContactSolverType() const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_contactSolverType;
    }

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motionManager.m_motions[motionId.value()];
    }

    const hknpSolverInfo& getSolverInfo() const { return m_solverInfo; }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpContactSolverType::Enum m_contactSolverType;
    unsigned char m_stateBeforeSolverInfo[0x1c];
    hknpSolverInfo m_solverInfo;
    unsigned char m_stateBeforeThreadSafetyCheck[0x2c0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpContactSolverEvent {
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifoldOut) const;

private:
    unsigned char m_eventHeader[0x10];
    const hknpContactJacobian* m_contactJacobian;
};

extern hknpBodyId FUN_141894570(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);
extern hknpBodyId FUN_141894580(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian);

namespace hknpContactJacobianUtil {
void calculateContactPointsPosition(hknpContactSolverType::Enum solverType, const hknpContactJacobian* jacobian,
                                    const hknpSolverInfo& solverInfo, const hknpMotion& motionA,
                                    const hknpMotion& motionB, hkcdManifold4* __restrict manifoldOut);
}

// src: PC_PDB_2019 0x1416dbd90
void hknpContactSolverEvent::calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifoldOut) const
{
    const hknpBodyId bodyIdA = FUN_141894570(world->getContactSolverType(), m_contactJacobian);
    const hknpBodyId bodyIdB = FUN_141894580(world->getContactSolverType(), m_contactJacobian);
    const hknpMotion& motionA = world->getMotion(world->getBody(bodyIdA).m_motionId);
    const hknpMotion& motionB = world->getMotion(world->getBody(bodyIdB).m_motionId);
    const hknpContactSolverType::Enum solverType = world->getContactSolverType();
    hknpContactJacobianUtil::calculateContactPointsPosition(solverType, m_contactJacobian, world->getSolverInfo(),
                                                          motionA, motionB, manifoldOut);
}
}   // namespace f4m_1416dbd90

// @f4 0x1416dbee0
namespace f4m_1416dbee0 {
// src: PC_PDB_2019 0x1416dbee0  hknpContactSolverEvent::predictCurrentContactPointDistances (Havok 2014.1, hknpEvents)

struct hknpBodyId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

struct hknpMotionId
{
    hkUint32 m_serialAndIndex;
    __forceinline int value() const { return (int)m_serialAndIndex; }
};

class hknpBody
{
public:
    hkUint8 m_pad0[0x68];
    hknpMotionId m_motionId;
    hkUint8 m_pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    hkUint8 m_pad0[0x2c];
    int m_solverId;
    hkUint8 m_pad30[0x80 - 0x30];
};

struct hkcdManifold4
{
    int m_numPoints;
    hkReal m_minimumDistance;
    hkVector4f m_normal;
    hkVector4f m_weldNormal;
    __declspec(align(16)) hkReal m_distances[4];
    hkVector4f m_positions[4];
};

class hknpSolverUtil
{
public:
    static void calculateProjectedPointVelocitiesUsingIntegratedVelocities(const hkcdManifold4& manifold, const hknpMotion* motionA,
                                                                          const hknpMotion* motionB, hkVector4f* __restrict projectedPointVelocitiesOut);
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint8 m_state[0x10];
};

struct hknpReadScope
{
    __forceinline hknpReadScope(hknpThreadSafetyCheck& check) : m_check(&check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBodyManager
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const { return m_bodies[id.value()]; }

    hkUint8 m_pad0[0x10];
    hkArray<hknpBody> m_bodies;
};

class hknpMotionManager
{
public:
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[id.value()]; }

    hkUint8 m_pad0[0x8];
    hkArray<hknpMotion> m_motions;
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpBodyId id = bodyId;
        hknpReadScope scope(m_threadSafetyCheck);
        return m_bodyManager.getBody(id);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpReadScope scope(m_threadSafetyCheck);
        return m_motionManager.getMotion(motionId);
    }

    hkUint8 m_pad0[0x10];
    hknpBodyManager m_bodyManager;
    hkUint8 m_pad1[0xd8 - 0x10 - sizeof(hknpBodyManager)];
    hknpMotionManager m_motionManager;
    hkUint8 m_pad2[0x350 - 0xd8 - sizeof(hknpMotionManager)];
    hkSimdFloat32 m_deltaTime;
    hkUint8 m_pad3[0x690 - 0x360];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpContactSolverEvent
{
public:
    void predictCurrentContactPointDistances(hknpWorld* world, const hkcdManifold4& manifold, hkVector4f* contactPointDistances) const;

    hkUint8 m_header[0x8];
    hknpBodyId m_bodyIds[2];
};

void hknpContactSolverEvent::predictCurrentContactPointDistances(hknpWorld* world, const hkcdManifold4& manifold, hkVector4f* contactPointDistances) const
{
    const hknpBody& bodyA = world->getBody(m_bodyIds[0]);
    const hknpBody& bodyB = world->getBody(m_bodyIds[1]);
    const hknpMotion& motionA = world->getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = world->getMotion(bodyB.m_motionId);
    hkVector4f projectedPointVelocities;
    hknpSolverUtil::calculateProjectedPointVelocitiesUsingIntegratedVelocities(manifold, &motionA, &motionB, &projectedPointVelocities);
    hkVector4f distances; distances.load<4>(manifold.m_distances);
    contactPointDistances->setAddMul(distances, projectedPointVelocities, world->m_deltaTime);
}
}   // namespace f4m_1416dbee0

// @f4 0x1416dbfe0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_1416dbfe0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

struct hkcdManifold4 {
    int m_numPoints;
    hkReal m_minDistance;
    hkVector4f m_normal;
    hkVector4f m_manifoldVector;
    hkVector4f m_distances[1];
    hkVector4f m_positions[4];
};

class hknpWorld;

class hknpContactSolverEvent {
public:
    void calculateContactPointPositions(hknpWorld* world, hkcdManifold4* manifoldOut) const;
    void predictCurrentContactPointDistances(hknpWorld* world, const hkcdManifold4& manifold,
                                             hkVector4f* distancesOut) const;
    hkSimdFloat32 calculateToi(hknpWorld* world, const hkSimdFloat32& targetDistance) const;
};

// src: PC_PDB_2019 0x1416dbfe0
hkSimdFloat32 hknpContactSolverEvent::calculateToi(hknpWorld* world, const hkSimdFloat32& targetDistance) const
{
    hkcdManifold4 manifold;
    calculateContactPointPositions(world, &manifold);
    hkVector4f predictedDistances;
    predictCurrentContactPointDistances(world, manifold, &predictedDistances);

    const int numPoints = hkMath::min2(manifold.m_numPoints, 4);
    const hkVector4f& startDistances = manifold.m_distances[0];
    hkVector4f numerator;
    numerator.setSub(startDistances, targetDistance);
    hkVector4f zero;
    zero.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    numerator.setMin(numerator, zero);
    numerator.setSub(startDistances, numerator);

    hkVector4f denominator;
    denominator.setSub(startDistances, predictedDistances);
    denominator.setMax(denominator, hkVector4f::getConstant<HK_QUADREAL_EPS>());
    hkVector4f impactTimes;
    impactTimes.setDiv(numerator, denominator);

    switch (numPoints) {
    case 0:
        return hkSimdFloat32::getConstant<HK_QUADREAL_1>();
    case 1:
        return impactTimes.horizontalMin<1>();
    case 2:
        return impactTimes.horizontalMin<2>();
    case 3:
        return impactTimes.horizontalMin<3>();
    default:
        return impactTimes.horizontalMin<4>();
    }
}
}   // namespace f4m_1416dbfe0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
