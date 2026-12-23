// src/f4staging/f4blk_141a60000_e_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"

// @f4 0x141a6e420
#pragma push_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("NDEBUG")
namespace f4m_141a6e420 {
#define NDEBUG
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_ALL_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE


// src: PC_PDB_2019 hkStepInfo
class hkStepInfo
{
public:
    hkPadSpu<float> m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};

// src: PC_PDB_2019 hkContactPoint
class hkContactPoint
{
public:
    hkVector4f m_position, m_separatingNormal;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

// src: PC_PDB_2019 hknpBody
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2
    };

    __forceinline hkUint32 isStaticOrKeyframed() const { return m_flags & (IS_STATIC | IS_KEYFRAMED); }

    hkTransformf m_transform;   // 0x00
    hkUint32 m_flags;   // 0x40
    hkUint32 m_collisionFilterInfo;   // 0x44
    const void* m_shape;   // 0x48
    hkAabb16 m_aabb;   // 0x50
    hknpBodyId m_id;   // 0x60
    hknpBodyId m_nextAttachedBodyId;   // 0x64
    hknpMotionId m_motionId;   // 0x68
    hkUint32 m_broadPhaseId;   // 0x6c
    hkUint16 m_materialId;   // 0x70
    hkUint8 m_qualityId;   // 0x72
    hkUint8 m_timAngle;   // 0x73
    hkUint16 m_maxTimDistance;   // 0x74
    hkUint16 m_maxContactDistance;   // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;   // 0x78
    hkHalf m_radiusOfComCenteredBoundingSphere;   // 0x7c
    hkUint8 m_spuFlags, m_shapeSizeDiv16;
    hkUint16 m_motionToBodyRotation[4];
    hkUint64 m_userData;
};

// src: PC_PDB_2019 hknpMotion
class hknpMotion
{
public:
    void getPointVelocity(const hkVector4f& position, hkVector4f& velOut) const;
    void getInverseInertiaWorld(hkMatrix3f& invInertiaOut) const;

    __forceinline const hkVector4f& getCenterOfMassInWorld() const { return m_centerOfMassAndMassFactor; }

    __forceinline hkSimdFloat32 getInverseMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        return invInertia.getComponent<3>();
    }

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    hkUint32 m_solverId;
    hkHalf m_linearVelocityCage[3], m_integrationFactor;
    hkUint16 m_motionPropertiesId, m_maxLinearAccelerationDistancePerStep;
    hkUint8 m_maxRotationToPreventTunneling, m_cellIndex;
    hkUint16 m_spaceSplitterWeight;
    hkVector4f m_linearVelocity, m_angularVelocity, m_previousStepLinearVelocity, m_previousStepAngularVelocity;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE> class Accessor;
};

template <> class hknpThreadSafetyCheck::Accessor<0>
{
public:
    __forceinline Accessor(const hknpThreadSafetyCheck& check) : m_check(const_cast<hknpThreadSafetyCheck&>(check)) { m_check.acquireReadAccess(); }
    __forceinline ~Accessor() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

class hknpCharacterProxy;

class hkBitField
{
public:
    __forceinline int getSize() const { return m_numBits; }
    __forceinline hkBool32 get(int index) const { return (m_words[index >> 5] >> (index & 31)) & 1; }

    hkArray<hkUint32> m_words;
    int m_numBits;
};

typedef hkUint16 hknpPropertyKey;

class hknpBodyManager
{
public:
    struct PropertyBuffer
    {
        int m_bufferSize, m_propertySize;
        hkBitField m_occupancy;
        void* m_properties;
    };

    template <typename T>
    __forceinline T* getProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        if (buffer && hkUint32(buffer->m_occupancy.getSize()) > bodyId.value() && buffer->m_occupancy.get(bodyId.value()))
        {
            return &static_cast<T*>(buffer->m_properties)[bodyId.value()];
        }
        return 0;
    }

    class hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<hknpPropertyKey, PropertyBuffer*> m_propertyMap;
    int m_numAllocatedBodies, m_numMarkedBodies, m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<hkUint8> m_bodyIdToCellIndexMap;
    struct ScheduledBodyChange;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive, m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId, m_firstMarkedMotionId;
    int m_numAllocatedMotions, m_numMarkedMotions, m_peakMotionIndex;
    hkArray<void*> m_activeMotionGrid;
    bool m_isLocked;
};

class hknpWorld : public hkReferencedObject
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

    template <typename T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, hknpPropertyKey key) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

    void applyBodyImpulseAt(hknpBodyId bodyId, const hkVector4f& impulse, const hkVector4f& position);

    hknpBodyManager m_bodyManager;   // 0x10
    hknpMotionManager m_motionManager;   // 0xd8
    hkUint8 m_constraintManagerThroughLeavingBroadPhase[0x690 - 0x120];
    hknpThreadSafetyCheck m_threadSafetyCheck;   // 0x690
};

// src: PC_PDB_2019 hknpCharacterObjectInteractionEvent
struct hknpCharacterObjectInteractionEvent
{
    hkVector4f m_position, m_normal;
    hkReal m_objectImpulse, m_timestep, m_projectedVelocity, m_objectMassInv;
    hknpBodyId m_bodyId;
};

// src: PC_PDB_2019 hknpCharacterObjectInteractionResult
struct hknpCharacterObjectInteractionResult
{
    hkVector4f m_objectImpulse, m_impulsePosition;
};

// src: PC_PDB_2019 hknpCharacterProxy
class hknpCharacterProxy : public hkReferencedObject
{
public:
    enum { CHARACTER_PROXY_PROPERTY_KEY = 0xf001 };   // src: reasoned name

    struct Contact
    {
        hkVector4f m_position, m_normal;
        hkReal m_distance, m_fraction;
        hknpBodyId m_bodyB;
        hkUint32 m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
        hkBool m_debugWasBodyBRemoved;
    };
    struct ObjectInteraction
    {
        hknpBodyId m_bodyId;
        hkVector4f m_impulse, m_impulsePosition;
    };

    hkArray<Contact> m_manifold;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    hkReal m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    hkReal m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
    int m_userPlanes;
    hkReal m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
    hkArray<class hknpCharacterProxyListener*> m_listeners;
    hkArray<hknpBodyId> m_overlappingTriggers;
    hkReal m_maxSlopeCosine, m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
    void fireCharacterInteraction(hknpCharacterProxy* otherProxy, const hkContactPoint& contact);
    void fireObjectInteraction(const hknpCharacterObjectInteractionEvent& input, hknpCharacterObjectInteractionResult& output);
    void resolveContacts(const hkStepInfo& stepInfo, const hkVector4f& worldGravity, hkArray<ObjectInteraction>* objectInteractionsOut);
};

static_assert(sizeof(hknpCharacterProxy) == 304 && sizeof(hknpCharacterProxy::Contact) == 64, "Proxy");
static_assert(sizeof(hknpBody) == 144 && sizeof(hknpMotion) == 128, "Body");
static_assert(sizeof(hknpBodyManager) == 200 && sizeof(hknpMotionManager) == 72, "Managers");

// src: PC_PDB_2019 0x141a6e420
void hknpCharacterProxyInternals::resolveContacts(const hkStepInfo& stepInfo, const hkVector4f& worldGravity, hkArray<ObjectInteraction>* objectInteractionsOut)
{
    if (objectInteractionsOut)
    {
        objectInteractionsOut->reserve(m_manifold.getSize());
    }

    for (int i = 0; i < m_manifold.getSize(); i++)
    {
        const Contact& contact = m_manifold[i];
        if (!contact.m_bodyB.isValid())
        {
            continue;
        }

        const hknpBody& body = m_world->getBody(contact.m_bodyB);
        hknpCharacterProxy** otherProxy = m_world->getBodyProperty<hknpCharacterProxy*>(body.m_id, CHARACTER_PROXY_PROPERTY_KEY);
        if (otherProxy)
        {
            hkContactPoint contactPoint;
            contactPoint.m_position = contact.m_position;
            contactPoint.m_separatingNormal = contact.m_normal;
            fireCharacterInteraction(*otherProxy, contactPoint);
        }
        else if (!body.isStaticOrKeyframed())
        {
            const hknpMotion& motion = m_world->getMotion(body.m_motionId);

            const hknpBodyId bodyId = contact.m_bodyB;
            hknpCharacterObjectInteractionEvent input;
            input.m_position = contact.m_position;
            input.m_normal = contact.m_normal;
            input.m_bodyId = bodyId;
            input.m_timestep = stepInfo.m_deltaTime;

            hkVector4f pointRelVel;
            motion.getPointVelocity(contact.m_position, pointRelVel);
            pointRelVel.sub(m_velocity);
            input.m_projectedVelocity = pointRelVel.dot<3>(input.m_normal).getReal();

            hkReal deltaVelocity = -input.m_projectedVelocity * 0.9f;
            if (input.m_normal(3) < 0.0f)
            {
                deltaVelocity += input.m_normal(3) * stepInfo.m_invDeltaTime * 0.4f;
            }

            hknpCharacterObjectInteractionResult output;
            output.m_impulsePosition = input.m_position;
            output.m_objectImpulse.setZero();

            if (deltaVelocity < 0.0f)
            {
                hkMatrix3f invInertia;
                motion.getInverseInertiaWorld(invInertia);
                hkVector4f r;
                r.setSub(input.m_position, motion.getCenterOfMassInWorld());
                hkVector4f jacAng;
                jacAng.setCross(r, input.m_normal);
                hkVector4f rc;
                rc._setRotatedDir(invInertia, jacAng);
                // Q14: the angular term held as a named SIMD value, then the scalar sum: keeps the matrix multiplies in
                // column order and the angular term as the destination of the add
                const hkSimdFloat32 angular = rc.dot<3>(jacAng);
                const hkReal invMass = motion.getInverseMass().getReal();
                input.m_objectMassInv = angular.getReal() + invMass;
                input.m_objectImpulse = deltaVelocity / input.m_objectMassInv;

                const hkReal maxPushImpulse = -m_characterStrength * stepInfo.m_deltaTime;
                if (input.m_objectImpulse < maxPushImpulse)
                {
                    input.m_objectImpulse = maxPushImpulse;
                }
                output.m_objectImpulse.setMul(hkSimdFloat32::fromFloat(input.m_objectImpulse), input.m_normal);
            }
            else
            {
                input.m_objectMassInv = motion.getInverseMass().getReal();
                input.m_objectImpulse = 0.0f;
            }

            {
                hkVector4f charVelDown;
                charVelDown.setMul(hkSimdFloat32::fromFloat(stepInfo.m_deltaTime), worldGravity);
                hkSimdFloat32 relVel = charVelDown.dot<3>(contact.m_normal);
                const hkSimdFloat32 projectedVelocity = hkSimdFloat32::fromFloat(input.m_projectedVelocity);
                relVel.setSelect(projectedVelocity.lessZero(), relVel - projectedVelocity, relVel);
                hkVector4f impulse;
                impulse.setAddMul(output.m_objectImpulse, contact.m_normal, relVel * hkSimdFloat32::fromFloat(m_characterMass));
                output.m_objectImpulse.setSelect(relVel.less(-hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()), impulse, output.m_objectImpulse);
            }

            fireObjectInteraction(input, output);

            if (!objectInteractionsOut)
            {
                m_world->applyBodyImpulseAt(bodyId, output.m_objectImpulse, output.m_impulsePosition);
            }
            else
            {
                ObjectInteraction& interaction = objectInteractionsOut->expandOne();
                interaction.m_bodyId = bodyId;
                interaction.m_impulse = output.m_objectImpulse;
                interaction.m_impulsePosition = output.m_impulsePosition;
            }
        }
    }
}
}   // namespace f4m_141a6e420
#pragma pop_macro("HK_DISABLE_ALL_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("NDEBUG")
