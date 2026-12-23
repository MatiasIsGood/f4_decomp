// src/f4staging/f4blk_1414b0000_f_f4_mhkmasktocmpfdat142ea18f0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142ea18f0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414bf2d0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414bf2d0 {
#define HK_MASKTOCMP_F DAT_142ea18f0

// src: PC_PDB_2019 0x1414bf2d0
// hknpWorld::detachBodies: takes each body off the motion it shares with other bodies, gives it a motion of its own,
// corrects the mass properties of the motion it left, and asks for collision pairs with the bodies it was attached to.

// 16-byte aligned like the SDK's own declaration (the shared header has no alignment)
struct __declspec(align(16)) hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(int i) { m_value = i; }
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    __forceinline explicit hknpMotionId(int i) { m_value = i; }
};

struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

class hkReferencedObject;

// hkString::memCmp (a static member in the game; the shared header has hkString as a namespace)
int FUN_141655100(const void* buf1, const void* buf2, int n);

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hkMassProperties
{
    __forceinline hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    __forceinline hkMassElement() { m_transform.setIdentity(); }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

struct hkDiagonalizedMassProperties
{
    void unpack(hkMassProperties* massProperties) const;

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties
{
    void unpack(hkMassProperties& massProperties) const;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
};

struct hknpShapeMassProperties
{
    char m_pad0[0x10];
    hkCompressedMassProperties m_compressedMassProperties;
};

class hknpShape
{
public:
    struct MassConfig
    {
        __forceinline MassConfig()
        {
            m_density = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = 0;
        }

        int m_quality;
        float m_inertiaFactor;
        float m_density;
    };

    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26();
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massProperties) const;

    char m_pad8[0x18];
    hkRefCountedProperties* m_properties;
};

struct hknpMotionCinfo
{
    hknpMotionCinfo();

    hkUint16 m_motionPropertiesId;
    hkBool m_enableDeactivation;
    float m_inverseMass;
    float m_massFactor;
    float m_maxLinearAccelerationDistancePerStep;
    float m_maxRotationToPreventTunneling;
    hkVector4f m_inverseInertiaLocal;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

class hknpMotion
{
public:
    void getAngularVelocity(hkVector4f& angularVelocity) const;
    void getInverseInertiaWorld(hkMatrix3f& inverseInertiaWorld) const;
    void setFromMassProperties(const hkMassProperties& massProperties, const hkTransformf& massPropertiesTransform);

    // a motion with all inverse inertia values zero cannot move
    __forceinline bool isDynamic() const
    {
        const hkUint32 zero[2] = { 0, 0 };
        return FUN_141655100(m_inverseInertia, zero, sizeof(zero)) != 0;
    }

    __forceinline hkSimdFloat32 getMass() const
    {
        hkVector4f invInertia;
        invInertia.load<4>(m_inverseInertia);
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invInertia.getW());
        return mass;
    }

    hkVector4f m_centerOfMass;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0xc];
    hkUint16 m_motionPropertiesId;
    char m_pad3a[4];
    hkUint8 m_cellIndex;
    char m_pad3f[1];
    hkVector4f m_linearVelocity;
    char m_pad50[0x30];
};

class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1 << 0,
        IS_DYNAMIC = 1 << 1,
        IS_KEYFRAMED = 1 << 2,
        IS_ACTIVE = 1 << 3,
        TEMP_REBUILD_COLLISION_CACHES = 1 << 13
    };

    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* orientation);
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    // Low byte of the flags selected by the mask.
    __forceinline hkUint8 testFlags(hkUint32 mask) const
    {
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } selected;
        selected.m_all = m_flags & mask;
        return selected.m_bytes[0];
    }

    __forceinline void getCenterOfMassLocal(hkVector4f& comLocal) const
    {
const hkSimdFloat32 x = m_transform.getColumn<0>().getW();
        const hkSimdFloat32 y = m_transform.getColumn<1>().getW();
        const hkSimdFloat32 z = m_transform.getColumn<2>().getW();
        comLocal.set(x, y, z, z);
    }

    hkTransformf m_transform;
    unsigned int m_flags;
    hknpShape* m_shape;
    char m_pad50[0x14];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    char m_pad6c[0x24];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// holds read access to a world for the scope
class hknpReadAccessScope
{
public:
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }

    hknpThreadSafetyCheck* m_check;
};

// holds write access to a world for the scope
class hknpWriteAccessScope
{
public:
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }

    hknpThreadSafetyCheck* m_check;
};

class hknpWorld;
class hknpSpaceSplitter;

template <typename A, typename B>
class hkSignal2
{
public:
    void fire(A a, B b);
    __forceinline bool hasSubscriptions() const { return ((hkUlong)m_slots & ~hkUlong(3)) != 0; }
    void* m_slots;
};

template <typename A, typename B, typename C>
class hkSignal3
{
public:
    void fire(A a, B b, C c);
    void* m_slots;
};

class hknpDeactivationManager
{
public:
    void activateMarkedIslands(bool force);
};

class hknpMotionManager
{
public:
    void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfo) const;
    void initializeMotion(hknpMotion* __restrict motion, const hknpMotionCinfo& motionCinfo, const hknpSpaceSplitter& spaceSplitter) const;
    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);

    void* m_pad0;
    hkArray<hknpMotion> m_motions;
    char m_pad18[0x30];
};

class hknpWorld
{
public:
    enum UpdateMassPropertiesMode
    {
        REBUILD_MASS_PROPERTIES = 0,
        UPDATE_MASS_PROPERTIES = 1,
        KEEP_MASS_PROPERTIES = 2
    };

    enum RebuildMassPropertiesMode
    {
        REBUILD_NOW = 0,
        REBUILD_DELAYED = 1
    };

    void detachBodies(const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties);
    void activateBody(hknpBodyId bodyId);
    hknpMotionId createMotion(const hknpMotionCinfo& motionCinfo);
    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode);
    void forceBodyPairCollisions(hknpBodyIdPair* pairs, int numPairs);

    __forceinline void checkReadAccess() { hknpReadAccessScope access(&m_threadSafetyCheck); }

    __forceinline const hknpBody& getBody(hknpBodyId id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpBody& accessBody(hknpBodyId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpMotion& accessMotion(hknpMotionId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_motionManager.m_motions[id.value()];
    }

    __forceinline void getMotionCinfo(hknpMotionId motionId, hknpMotionCinfo& motionCinfo)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        m_motionManager.getMotionCinfo(motionId, motionCinfo);
    }

    char m_pad0[0x20];
    hkArray<hknpBody> m_bodies;
    char m_pad30[0x38 - 0x30];
    hkArray<hkAabb16> m_previousAabbs;
    char m_pad48[0xd8 - 0x48];
    hknpMotionManager m_motionManager;
    char m_pad120[0x170 - 0x120];
    hknpSpaceSplitter* m_spaceSplitter;
    char m_pad178[0x4a0 - 0x178];
    hknpDeactivationManager* m_deactivationManager;
    char m_pad4a8[0x528 - 0x4a8];
    hkSignal3<hknpWorld*, hknpBodyId, hknpMotionId> m_bodyDetachedSignal;
    char m_pad530[0x538 - 0x530];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyChangedSignal;
    char m_pad540[0x690 - 0x540];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpWorldEx : public hknpWorld
{
public:
    void removeActiveMotionIfNoAddedBodies(hknpMotionId motionId);
};

class hknpMotionUtil
{
public:
    static void updateCellIdx(hknpWorld* world, hknpMotion* motion, hknpMotionId motionId);
};

// true if the two boxes do not overlap
__forceinline hkUint32 aabbDisjoint(const hkAabb16& a, const hkAabb16& b)
{
    const hkUint64* a64 = (const hkUint64*)&a;
    hkUint32 d = (hkUint16(a64[1] >> 32) - b.m_min[2]) | (b.m_max[2] - hkUint16(a64[0] >> 32));
    d |= *(const hkUint32*)&b.m_max[0] - hkUint32(a64[0]);
    d |= hkUint32(a64[1]) - *(const hkUint32*)&b.m_min[0];
    return d & 0x80008000;
}

void hknpWorld::detachBodies(const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties)
{
    hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
    checkReadAccess();

    for (int i = 0; i < numIds; i++)
    {
        const hknpBodyId bodyId = bodyIds[i];
        hknpBody& body = accessBody(bodyId);
        const hknpMotionId motionId = body.m_motionId;
        hknpMotion& motion = accessMotion(motionId);

        if (body.m_nextAttachedBodyId == bodyId)
        {
            continue;
        }

        if (!body.testFlags(hknpBody::IS_STATIC | hknpBody::IS_ACTIVE))
        {
            activateBody(bodyId);
            m_deactivationManager->activateMarkedIslands(true);
        }

        hknpMotionCinfo motionCinfo;
        getMotionCinfo(motionId, motionCinfo);

        // unlink the body from the ring of bodies attached to the motion
        {
            hknpBodyId prevId = body.m_nextAttachedBodyId;
            while (m_bodies[prevId.value()].m_nextAttachedBodyId != bodyId)
            {
                prevId = m_bodies[prevId.value()].m_nextAttachedBodyId;
            }
            hknpBody& prevBody = m_bodies[prevId.value()];
            if (&prevBody == &body)
            {
                motion.m_firstAttachedBodyId = hknpBodyId(0x7fffffff);
            }
            else
            {
                prevBody.m_nextAttachedBodyId = body.m_nextAttachedBodyId;
                motion.m_firstAttachedBodyId = prevId;
            }
            body.m_nextAttachedBodyId = bodyId;
        }
        static_cast<hknpWorldEx*>(this)->removeActiveMotionIfNoAddedBodies(motionId);

        hkMassProperties newMassPropertiesBodySpace;
        {
            const hkRefCountedProperties* properties = body.m_shape->m_properties;
            hknpShapeMassProperties* shapeMass = properties ? (hknpShapeMassProperties*)properties->accessProperty(0xf100) : 0;
            if (shapeMass)
            {
                shapeMass->m_compressedMassProperties.unpack(newMassPropertiesBodySpace);
            }
            else
            {
                hknpShape::MassConfig massConfig;
                hkDiagonalizedMassProperties dmp;
                body.m_shape->buildMassProperties(massConfig, dmp);
                dmp.unpack(&newMassPropertiesBodySpace);
            }
        }

        hkVector4f angVelWorld;
        motion.getAngularVelocity(angVelWorld);

        hknpMotionId newMotionId;
        newMotionId = createMotion(motionCinfo);
        hknpMotion* __restrict newMotionPtr = &accessMotion(newMotionId);
        hknpMotion& newMotion = *newMotionPtr;
        m_motionManager.initializeMotion(&newMotion, motionCinfo, *m_spaceSplitter);

        newMassPropertiesBodySpace.m_mass *= motionCinfo.m_massFactor;
        newMassPropertiesBodySpace.m_inertiaTensor.mul(hkSimdFloat32::fromFloat(motionCinfo.m_massFactor));

        if (body.m_flags & hknpBody::IS_KEYFRAMED)
        {
            newMotion.m_motionPropertiesId = 1;
            body.m_flags &= ~hknpBody::IS_KEYFRAMED;
        }

        newMotion.setFromMassProperties(newMassPropertiesBodySpace, body.m_transform);
        body.updateMotionToBodyTransform(newMotion, 0);
        {
            hkVector4f comShift;
            comShift.setSub(newMotion.m_centerOfMass, motion.m_centerOfMass);
            hkVector4f linVel;
            linVel.setCross(angVelWorld, comShift);
            newMotion.m_linearVelocity.add(linVel);
            body.m_motionId = newMotionId;
            newMotion.m_firstAttachedBodyId = bodyId;
        }
        body.updateComCenteredBoundingRadius(newMotion);

        if (updateMassProperties == UPDATE_MASS_PROPERTIES)
        {
            if (motion.isDynamic())
            {
                hkMatrix3f inertiaWorld;
                motion.getInverseInertiaWorld(inertiaWorld);
                inertiaWorld.invertSymmetric();

                hkInplaceArray<hkMassElement, 2> massElements;
                massElements.setSizeUnchecked(2);

                massElements[0].m_transform.setInverse(body.m_transform);
                massElements[0].m_properties.m_inertiaTensor = inertiaWorld;
                massElements[0].m_properties.m_mass = motion.getMass().getReal();
                massElements[0].m_properties.m_centerOfMass = motion.m_centerOfMass;

                massElements[1].m_transform.setIdentity();
                massElements[1].m_properties = newMassPropertiesBodySpace;
                massElements[1].m_properties.m_mass *= -1.0f;
                massElements[1].m_properties.m_inertiaTensor.mul(hkSimdFloat32::getConstant<HK_QUADREAL_MINUS1>());
                body.getCenterOfMassLocal(massElements[1].m_properties.m_centerOfMass);

                hkMassProperties remainingMassProperties;
                hkInertiaTensorComputer::combineMassProperties(massElements, remainingMassProperties);

                const hkVector4f oldCom = motion.m_centerOfMass;
                motion.setFromMassProperties(remainingMassProperties, body.m_transform);
                {
                    hkVector4f comShift;
                    comShift.setSub(motion.m_centerOfMass, oldCom);
                    hkVector4f linVel;
                    linVel.setCross(angVelWorld, comShift);
                    motion.m_linearVelocity.add(linVel);
                }

                const hknpBodyId firstId = motion.m_firstAttachedBodyId;
                hknpBodyId attachedId = firstId;
                do
                {
                    hknpBody& attachedBody = m_bodies[attachedId.value()];
                    attachedBody.updateMotionToBodyTransform(motion, 0);
                    attachedBody.updateComCenteredBoundingRadius(motion);
                    attachedId = attachedBody.m_nextAttachedBodyId;
                } while (attachedId != firstId);
            }
        }
        else if (updateMassProperties == REBUILD_MASS_PROPERTIES)
        {
            if (motion.isDynamic())
            {
                const hkVector4f oldCom = motion.m_centerOfMass;
                rebuildMotionMassProperties(motionId, REBUILD_NOW);
                hkVector4f comShift;
                comShift.setSub(motion.m_centerOfMass, oldCom);
                hkVector4f linVel;
                linVel.setCross(angVelWorld, comShift);
                motion.m_linearVelocity.add(linVel);
            }
        }

        newMotion.m_cellIndex = motion.m_cellIndex;
        hknpMotionUtil::updateCellIdx(this, &newMotion, newMotionId);
        if (body.m_flags & hknpBody::IS_ACTIVE)
        {
            m_motionManager.addActiveMotion(newMotion, newMotionId);
        }

        // ask for collisions between the body and the bodies it was attached to that still overlap it
        {
            const hknpBodyId firstId = motion.m_firstAttachedBodyId;
            hkInplaceArray<hknpBodyIdPair, 128> pairs;
            const hkAabb16 aabb = m_previousAabbs[bodyId.value()];
            hknpBodyId otherId = firstId;
            do
            {
                const hknpBody& otherBody = m_bodies[otherId.value()];
                if (!aabbDisjoint(aabb, m_previousAabbs[otherId.value()]))
                {
                    hknpBodyIdPair* __restrict pair = pairs.expandBy(1);
                    pair->m_bodyA = bodyId;
                    pair->m_bodyB = otherId;
                }
                otherId = otherBody.m_nextAttachedBodyId;
            } while (otherId != firstId);

            if (pairs.getSize())
            {
                forceBodyPairCollisions(pairs.begin(), pairs.getSize());
            }
            body.m_flags |= hknpBody::TEMP_REBUILD_COLLISION_CACHES;
        }

        m_bodyDetachedSignal.fire(this, bodyId, motionId);
        if (m_bodyChangedSignal.hasSubscriptions())
        {
            m_bodyChangedSignal.fire(this, bodyId);
            const hknpBodyId firstId = motion.m_firstAttachedBodyId;
            hknpBodyId attachedId = firstId;
            do
            {
                m_bodyChangedSignal.fire(this, attachedId);
                attachedId = getBody(attachedId).m_nextAttachedBodyId;
            } while (attachedId != firstId);
        }
    }

    checkReadAccess();
}
}   // namespace f4m_1414bf2d0
#pragma pop_macro("HK_MASKTOCMP_F")

// @f4 0x1414bff50
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414bff50 {
#define HK_MASKTOCMP_F DAT_142ea18f0

// src: PC_PDB_2019 0x1414bff50
// hknpWorld::rebuildMotionMassProperties: combines the mass properties of all bodies attached to a motion and writes
// the result back to the motion (or schedules this for later).

struct hknpBodyId
{
    bool operator==(const hknpBodyId& other) const { return m_serialAndIndex == other.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& other) const { return m_serialAndIndex != other.m_serialAndIndex; }
    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

class hkReferencedObject;

class hkRefCountedProperties
{
public:
    hkReferencedObject* accessProperty(hkUint16 key) const;
};

struct hkMassProperties
{
    __forceinline hkMassProperties() : m_volume(0.0f), m_mass(0.0f)
    {
        m_centerOfMass.setZero();
        m_inertiaTensor.setZero();
    }

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkMatrix3f m_inertiaTensor;
};

struct hkMassElement
{
    __forceinline hkMassElement() { m_transform.setIdentity(); }

    hkMassProperties m_properties;
    hkTransformf m_transform;
};

struct hkDiagonalizedMassProperties
{
    void pack(const hkMassProperties& massProperties);
    void unpack(hkMassProperties* massProperties) const;

    float m_volume;
    float m_mass;
    hkVector4f m_centerOfMass;
    hkVector4f m_inertiaTensor;
    hkQuaternionf m_majorAxisSpace;
};

struct hkCompressedMassProperties
{
    void unpack(hkDiagonalizedMassProperties* massProperties) const;
};

class hkInertiaTensorComputer
{
public:
    static hkResult combineMassProperties(const hkArray<hkMassElement>& elements, hkMassProperties& result);
};

struct hknpShapeMassProperties
{
    char m_pad0[0x10];
    hkCompressedMassProperties m_compressedMassProperties;
};

class hknpShape
{
public:
    struct MassConfig
    {
        __forceinline MassConfig()
        {
            m_density = -1.0f;
            m_inertiaFactor = 1.5f;
            m_quality = 0;
        }

        int m_quality;
        float m_inertiaFactor;
        float m_density;
    };

    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26();
    virtual void buildMassProperties(const MassConfig& massConfig, hkDiagonalizedMassProperties& massProperties) const;

    char m_pad8[0x18];
    hkRefCountedProperties* m_properties;
};

class hknpMotion
{
public:
    void getAngularVelocity(hkVector4f& angularVelocity) const;
    void setAngularVelocity(const hkVector4f& angularVelocity);

    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0xc];
    hkUint16 m_motionPropertiesId;
    char m_pad3a[0x46];
};

class hknpBody
{
public:
    void updateMotionToBodyTransform(const hknpMotion& motion, const hkQuaternionf* orientation);
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    hkTransformf m_transform;
    unsigned int m_flags;
    hknpShape* m_shape;
    char m_pad50[0x14];
    hknpBodyId m_nextAttachedBodyId;
    char m_pad68[0x28];
};

class hknpBodyManager
{
public:
    struct ScheduledBodyChange
    {
        void clear();

        hknpBodyId m_bodyId;
        hkUint16 m_scheduledBodyFlags;
        hkUint16 m_pad6[3];
    };
};

struct hknpMotionProperties
{
    unsigned int m_isExclusive;
    unsigned int m_flags;
    char m_pad8[0x38];
};

class hknpMotionPropertiesLibrary
{
public:
    char m_pad0[0x28];
    hknpMotionProperties* m_entries;
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

// holds read access to a world for the scope
class hknpReadAccessScope
{
public:
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }

    hknpThreadSafetyCheck* m_check;
};

// holds write access to a world for the scope
class hknpWriteAccessScope
{
public:
    __forceinline hknpWriteAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireWriteAccess(); }
    __forceinline ~hknpWriteAccessScope() { m_check->releaseWriteAccess(); }

    hknpThreadSafetyCheck* m_check;
};

class hknpWorld
{
public:
    enum RebuildMassPropertiesMode
    {
        REBUILD_DELAYED = 1
    };

    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode);

    __forceinline void checkReadAccess() { hknpReadAccessScope access(&m_threadSafetyCheck); }

    __forceinline const hknpBody& getBody(const hknpBodyId& id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpMotion& accessMotion(hknpMotionId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_motions[id.value()];
    }

    __forceinline hknpBodyManager::ScheduledBodyChange& accessScheduledBodyChange(hknpBodyId bodyId)
    {
        int index = m_scheduledBodyChangeIndices[bodyId.value()];
        if (index != 0x7fffffff)
        {
            return m_scheduledBodyChanges[index];
        }
        m_scheduledBodyChangeIndices[bodyId.value()] = m_scheduledBodyChanges.getSize();
        hknpBodyManager::ScheduledBodyChange& change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = bodyId;
        return change;
    }

    char m_pad0[0x20];
    hknpBody* m_bodies;
    char m_pad28[0x98 - 0x28];
    hkArray<hknpBodyManager::ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<int> m_scheduledBodyChangeIndices;
    char m_padb8[0xe0 - 0xb8];
    hknpMotion* m_motions;
    char m_pade8[0x5d0 - 0xe8];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_pad5d8[0x690 - 0x5d8];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode)
{
    hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
    checkReadAccess();

    hknpMotion& motion = accessMotion(motionId);
    if (m_motionPropertiesLibrary->m_entries[motion.m_motionPropertiesId].m_flags & 2)
    {
        return;
    }

    const hknpBodyId firstBodyId = motion.m_firstAttachedBodyId;
    if (!firstBodyId.isValid())
    {
        return;
    }

    if (rebuildMode == REBUILD_DELAYED)
    {
        accessScheduledBodyChange(firstBodyId).m_scheduledBodyFlags |= 8;
        return;
    }

    hkVector4f angVel;
    motion.getAngularVelocity(angVel);

    hkArray<hkMassElement> massElements;
    hknpBodyId bodyId = firstBodyId;
    do
    {
        const hknpBody& body = getBody(bodyId);

        hkDiagonalizedMassProperties dmp;
        const hkRefCountedProperties* properties = body.m_shape->m_properties;
        hknpShapeMassProperties* shapeMass = properties ? (hknpShapeMassProperties*)properties->accessProperty(0xf100) : 0;
        if (shapeMass)
        {
            shapeMass->m_compressedMassProperties.unpack(&dmp);
        }
        else
        {
            hknpShape::MassConfig massConfig;
            body.m_shape->buildMassProperties(massConfig, dmp);
        }

        const hkSimdFloat32 massFactor = motion.m_centerOfMassAndMassFactor.getW();
        dmp.m_mass *= massFactor.getReal();
        dmp.m_inertiaTensor.mul(massFactor);

        hkMassElement& element = massElements.expandOne();
        dmp.unpack(&element.m_properties);
        element.m_transform = body.m_transform;

        bodyId = getBody(bodyId).m_nextAttachedBodyId;
    } while (bodyId != firstBodyId);

    hkDiagonalizedMassProperties dmp;
    {
        hkMassProperties massProperties;
        hkInertiaTensorComputer::combineMassProperties(massElements, massProperties);
        dmp.pack(massProperties);
        dmp.m_inertiaTensor(3) = massProperties.m_mass;
    }

    hkVector4f inverseInertia;
    inverseInertia.setReciprocal(dmp.m_inertiaTensor);
    inverseInertia.store<4, HK_IO_SIMD_ALIGNED, HK_ROUND_NEAREST>(motion.m_inverseInertia);
    motion.m_centerOfMassAndMassFactor.setXYZ(dmp.m_centerOfMass);
    motion.m_orientation = dmp.m_majorAxisSpace;

    bodyId = firstBodyId;
    do
    {
        hknpBody& body = m_bodies[bodyId.value()];
        body.updateMotionToBodyTransform(motion, 0);
        body.updateComCenteredBoundingRadius(motion);
        bodyId = getBody(bodyId).m_nextAttachedBodyId;
    } while (bodyId != firstBodyId);

    motion.setAngularVelocity(angVel);
}
}   // namespace f4m_1414bff50
#pragma pop_macro("HK_MASKTOCMP_F")
