// src/f4staging/f4blk_141a80000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x141a8b550
#pragma push_macro("g_vectorfConstants")
namespace f4m_141a8b550 {
#define g_vectorfConstants DAT_143828450

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBody {
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const void* m_shape;
    hkUint16 m_aabb[8];
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned char m_collisionProperties[24];
    hkUlong m_userData;
};
struct hknpMotion {
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor, m_motionPropertiesId;
    hkUint16 m_maxLinearAccelerationDistancePerStep, m_maxRotationToPreventTunneling;
    unsigned char m_cellIndex, m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity,
        m_previousStepAngularVelocity;

    void getPointVelocity(const hkVector4f& point, hkVector4f& velocity) const {
        hkVector4f offset, angular;
        offset.setSub(point, m_centerOfMassAndMassFactor);
        angular._setRotatedDir(m_orientation, m_angularVelocity);
        velocity.setCross(angular, offset);
        velocity.add(m_linearVelocity);
    }
};
class hknpThreadSafetyCheck {
  public:
    template <int Mode> struct Accessor;
    void acquireReadAccess();
    void releaseReadAccess();
};
template <int Mode> struct hknpThreadSafetyCheck::Accessor {
    hknpThreadSafetyCheck& m_owner;
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[int(id.value())]; }
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    const hknpMotion& getMotion(hknpMotionId id) const { return m_motions[int(id.value())]; }
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_worldState[1440];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    const hknpBody& getBody(hknpBodyId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.getBody(id);
        return body;
    }
    const hknpMotion& getMotion(hknpMotionId id) const {
        hknpThreadSafetyCheck::Accessor<0> read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.getMotion(id);
        return motion;
    }
};

class hknpCharacterProxy : public hkReferencedObject {
  public:
    struct Contact {
        hkVector4f m_position, m_normal;
        float m_distance, m_fraction;
        hknpBodyId m_bodyB;
        unsigned m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
    };
    hkArray<Contact> m_manifold;
    const void* m_shape;
    hkUlong m_userData;
    hknpBodyId m_bodyId;
    unsigned m_collisionFilterInfo;
    hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    float m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    float m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
};
class hknpCharacterProxyInternals : public hknpCharacterProxy {
  public:
    float compareContacts(const Contact&, const Contact&) const;
};

// src: PC_PDB_2019 0x141a8b550
float hknpCharacterProxyInternals::compareContacts(const Contact& contactA, const Contact& contactB) const {
    float bodyPenalty = 100000.0f;
    hkSimdFloat32 angle =
        (hkSimdFloat32::getConstant<HK_QUADREAL_1>() - contactA.m_normal.dot<3>(contactB.m_normal)) *
        hkSimdFloat32::fromFloat(m_contactAngleSensitivity * m_contactAngleSensitivity);
    hkSimdFloat32 distance = hkSimdFloat32::fromFloat(contactA.m_distance - contactB.m_distance);
    distance.mul(distance);
    const hknpBody& bodyA = m_world->getBody(contactA.m_bodyB);
    const hknpBody& bodyB = m_world->getBody(contactB.m_bodyB);
    const hknpMotion& motionA = m_world->getMotion(bodyA.m_motionId);
    const hknpMotion& motionB = m_world->getMotion(bodyB.m_motionId);
    hkVector4f velA, velB, delta;
    motionA.getPointVelocity(contactA.m_position, velA);
    motionB.getPointVelocity(contactB.m_position, velB);
    if (bodyA.m_id == bodyB.m_id)
        bodyPenalty = 0.0f;
    delta.setSub(velA, velB);
    return 0.1f * delta.lengthSquared<3>().getReal() + 10.0f * angle.getReal() + distance.getReal() +
           bodyPenalty;
}
}   // namespace f4m_141a8b550
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141a8b9f0
namespace f4m_141a8b9f0 {
// class key unknown (no RTTI)
struct hknpCharacterProxyContact {
    unsigned char data[0x40];
};

template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 0x141a8b9f0
template <>
hkLocalArray<hknpCharacterProxyContact>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<hknpCharacterProxyContact>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_141a8b9f0
