// src/f4staging/f4blk_1418d0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x1418d6020
namespace f4m_1418d6020 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};

template <class Id>
struct hkbnpRefCountedId : hkReferencedObject {
    Id m_id;
};

class hknpBody {
public:
    enum Flag { IS_STATIC = 1, IS_DYNAMIC = 2 };

    void getCenterOfMassLocal(hkVector4f& centerOfMass) const
    {
        const hkSimdFloat32 x = m_transform.getColumn<0>().getComponent<3>();
        const hkSimdFloat32 y = m_transform.getColumn<1>().getComponent<3>();
        const hkSimdFloat32 z = m_transform.getColumn<2>().getComponent<3>();
        centerOfMass.set(x, y, z, z);
    }

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_stateBeforeMotionId[0x24];
    hknpMotionId m_motionId;
    unsigned char m_remainingState[0x24];
};

class hknpBodyManager {
public:
    unsigned char m_bodySlots[0x10];
    hkArray<hknpBody> m_bodies;
    unsigned char m_remainingState[0xa8];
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
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
               (m_bodyManager.m_bodies[bodyId.value()].m_flags & (hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC));
    }

    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const hknpThreadSafetyCheck::ScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

private:
    hknpBodyManager m_bodyManager;
    unsigned char m_stateBeforeThreadSafetyCheck[0x5b8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hkbSpatialQueryInterface {
public:
    virtual ~hkbSpatialQueryInterface();
};

class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

class hkbnpPhysicsInterface : public hkbPhysicsInterface {
protected:
    virtual void getRigidBodyCenterOfMassImpl(hkReferencedObject* handle, hkVector4f& comOut) const;

private:
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d6020
void hkbnpPhysicsInterface::getRigidBodyCenterOfMassImpl(hkReferencedObject* handle, hkVector4f& comOut) const
{
    comOut.setZero();
    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (bodyId.isValid() && (!m_world || m_world->isBodyValid(bodyId)))
        m_world->getBody(bodyId).getCenterOfMassLocal(comOut);
}
}   // namespace f4m_1418d6020

// @f4 0x1418d6110
namespace f4m_1418d6110 {
namespace hknpActivationBehavior {
    enum Enum {
        KEEP_DEACTIVATED = 0,
        ACTIVATE = 1,
    };
}

struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyTransform(hknpBodyId bodyId, const hkTransformf& transform, hknpActivationBehavior::Enum activationBehavior);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyTransformImpl(hkReferencedObject* handle, const hkQsTransformf& transform) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6110
void hkbnpPhysicsInterface::setRigidBodyTransformImpl(hkReferencedObject* handle, const hkQsTransformf& transform) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
        {
            hkTransformf t;
            transform.copyToTransformNoScale(t);
            m_world->setBodyTransform(bodyId, t, hknpActivationBehavior::ACTIVATE);
        }
    }
}
}   // namespace f4m_1418d6110

// @f4 0x1418d62f0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1418d62f0 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

// src: PC_PDB_2019, body IDs and reference-counted handles
struct hknpBodyIdDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant>
{
};

template <class Id>
struct hkbnpRefCountedId : hkReferencedObject
{
    Id m_id; // src: reasoned name for the ID stored by the handle
};

// src: PC_PDB_2019, read-access methods
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned name for a scoped check of world read access
class hknpScopedReadAccess
{
public:
    explicit __forceinline hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    __forceinline ~hknpScopedReadAccess()
    {
        m_check.releaseReadAccess();
    }

private:
    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019, body type used by the world
class hknpBody
{
public:
    enum FlagsEnum
    {
        IS_STATIC = 1,
        IS_DYNAMIC = 2
    }; // src: reasoned names for the two motion types

    hkTransformf m_transform;
    hkFlags<FlagsEnum, hkUint32> m_flags;
    std::aligned_storage<0x4c, 4>::type m_remainingBodyState;
};

// src: PC_PDB_2019, body management and transform prediction
class hknpWorld : public hkReferencedObject
{
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        if (!bodyId.isValid())
            return false;

        const hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return bodyId.value() < static_cast<hkUint32>(m_bodies.getCapacity()) &&
               m_bodies[static_cast<int>(bodyId.value())].m_flags.anyIsSet(hknpBody::IS_STATIC | hknpBody::IS_DYNAMIC);
    }

    void predictBodyTransform(hknpBodyId bodyId, float timestep, hkTransformf& futureTransformOut) const;

    std::aligned_storage<0x10, 8>::type m_worldStateBeforeBodies;
    hkArray<hknpBody> m_bodies;
    std::aligned_storage<0x660, 16>::type m_worldStateAfterBodies;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019, physics interface base
class hkbPhysicsInterface : public hkReferencedObject
{
protected:
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                 hkQsTransformf& futureTransformOut) const = 0;

    std::aligned_storage<8, 8>::type m_physicsInterfaceState;
};

// src: PC_PDB_2019 0x1418d62f0
class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
protected:
    virtual void getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                 hkQsTransformf& futureTransformOut) const;

    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d62f0
void hkbnpPhysicsInterface::getRigidBodyFutureTransformImpl(hkReferencedObject* handle, float timestep,
                                                           hkQsTransformf& futureTransformOut) const
{
    futureTransformOut.setIdentity();

    hknpWorld* world = m_world;
    if (!world)
        return;

    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (world->isBodyValid(bodyId))
    {
        hkTransformf futureTransform;
        m_world->predictBodyTransform(bodyId, timestep, futureTransform);
        futureTransformOut.setFromTransformNoScale(futureTransform);
    }
}
}   // namespace f4m_1418d62f0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1418d63e0
namespace f4m_1418d63e0 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual Object2* vf26(void*, void*, int);
};

struct Object2
{
    void* m0; // +0x0
};


void* FUN_1418d63e0(Object* apArg1, void* apArg2)
{
    __int64 tmp;
    return (apArg1->vf26(&tmp, apArg2, 0x1404))->m0;
}
}   // namespace f4m_1418d63e0

// @f4 0x1418d6410
namespace f4m_1418d6410 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyAngularVelocity(hknpBodyId bodyId, const hkVector4f& angularVelocity);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyAngularVelocityImpl(hkReferencedObject* handle, const hkVector4f& angularVelocity) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6410
void hkbnpPhysicsInterface::setRigidBodyAngularVelocityImpl(hkReferencedObject* handle, const hkVector4f& angularVelocity) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyAngularVelocity(bodyId, angularVelocity);
    }
}
}   // namespace f4m_1418d6410

// @f4 0x1418d64c0
namespace f4m_1418d64c0 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void getBodyAngularVelocity(hknpBodyId bodyId, hkVector4f& angularVelocityOut) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void getRigidBodyAngularVelocityImpl(hkReferencedObject* handle, hkVector4f& angularVelocityOut) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d64c0
void hkbnpPhysicsInterface::getRigidBodyAngularVelocityImpl(hkReferencedObject* handle, hkVector4f& angularVelocityOut) const
{
    angularVelocityOut.setZero();
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->getBodyAngularVelocity(bodyId, angularVelocityOut);
    }
}
}   // namespace f4m_1418d64c0

// @f4 0x1418d6570
namespace f4m_1418d6570 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;    // 0x00
    hkUint32 m_flags;            // 0x40
    hkUint8 m_rest[0x4c];        // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual void setRigidBodyLinearVelocityImpl(hkReferencedObject* handle, const hkVector4f& linearVelocity) const;

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6570
void hkbnpPhysicsInterface::setRigidBodyLinearVelocityImpl(hkReferencedObject* handle, const hkVector4f& linearVelocity) const
{
    if (m_world) {
        const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
        if (bodyId.isValid() && m_world->isBodyValid(bodyId))
            m_world->setBodyLinearVelocity(bodyId, linearVelocity);
    }
}
}   // namespace f4m_1418d6570

// @f4 0x1418d6620
namespace f4m_1418d6620 {
class hkReferencedObject;

struct hknpBodyId {
    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    hkUint64 unk00;
};

struct hknpBody_1418d6620 {
    hkUint64 unk000;
    hkUint64 unk008;
    hkUint64 unk010;
    hkUint64 unk018;
    hkUint64 unk020;
    hkUint64 unk028;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint8 m_flags;
    hkUint8 unk41, unk42, unk43;
    hkUint32 unk44;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
};

class hknpWorld {
public:
    const hkVector4f& getBodyLinearVelocity(hknpBodyId bodyId) const;
    hkUint64 unk00, unk08, unk10, unk18;
    hknpBody_1418d6620* m_bodies;
    int m_bodiesSize;
    int m_bodiesCapacityAndFlags;
    hkUint64 unk030;
    hkUint64 unk038;
    hkUint64 unk040;
    hkUint64 unk048;
    hkUint64 unk050;
    hkUint64 unk058;
    hkUint64 unk060;
    hkUint64 unk068;
    hkUint64 unk070;
    hkUint64 unk078;
    hkUint64 unk080;
    hkUint64 unk088;
    hkUint64 unk090;
    hkUint64 unk098;
    hkUint64 unk0a0;
    hkUint64 unk0a8;
    hkUint64 unk0b0;
    hkUint64 unk0b8;
    hkUint64 unk0c0;
    hkUint64 unk0c8;
    hkUint64 unk0d0;
    hkUint64 unk0d8;
    hkUint64 unk0e0;
    hkUint64 unk0e8;
    hkUint64 unk0f0;
    hkUint64 unk0f8;
    hkUint64 unk100;
    hkUint64 unk108;
    hkUint64 unk110;
    hkUint64 unk118;
    hkUint64 unk120;
    hkUint64 unk128;
    hkUint64 unk130;
    hkUint64 unk138;
    hkUint64 unk140;
    hkUint64 unk148;
    hkUint64 unk150;
    hkUint64 unk158;
    hkUint64 unk160;
    hkUint64 unk168;
    hkUint64 unk170;
    hkUint64 unk178;
    hkUint64 unk180;
    hkUint64 unk188;
    hkUint64 unk190;
    hkUint64 unk198;
    hkUint64 unk1a0;
    hkUint64 unk1a8;
    hkUint64 unk1b0;
    hkUint64 unk1b8;
    hkUint64 unk1c0;
    hkUint64 unk1c8;
    hkUint64 unk1d0;
    hkUint64 unk1d8;
    hkUint64 unk1e0;
    hkUint64 unk1e8;
    hkUint64 unk1f0;
    hkUint64 unk1f8;
    hkUint64 unk200;
    hkUint64 unk208;
    hkUint64 unk210;
    hkUint64 unk218;
    hkUint64 unk220;
    hkUint64 unk228;
    hkUint64 unk230;
    hkUint64 unk238;
    hkUint64 unk240;
    hkUint64 unk248;
    hkUint64 unk250;
    hkUint64 unk258;
    hkUint64 unk260;
    hkUint64 unk268;
    hkUint64 unk270;
    hkUint64 unk278;
    hkUint64 unk280;
    hkUint64 unk288;
    hkUint64 unk290;
    hkUint64 unk298;
    hkUint64 unk2a0;
    hkUint64 unk2a8;
    hkUint64 unk2b0;
    hkUint64 unk2b8;
    hkUint64 unk2c0;
    hkUint64 unk2c8;
    hkUint64 unk2d0;
    hkUint64 unk2d8;
    hkUint64 unk2e0;
    hkUint64 unk2e8;
    hkUint64 unk2f0;
    hkUint64 unk2f8;
    hkUint64 unk300;
    hkUint64 unk308;
    hkUint64 unk310;
    hkUint64 unk318;
    hkUint64 unk320;
    hkUint64 unk328;
    hkUint64 unk330;
    hkUint64 unk338;
    hkUint64 unk340;
    hkUint64 unk348;
    hkUint64 unk350;
    hkUint64 unk358;
    hkUint64 unk360;
    hkUint64 unk368;
    hkUint64 unk370;
    hkUint64 unk378;
    hkUint64 unk380;
    hkUint64 unk388;
    hkUint64 unk390;
    hkUint64 unk398;
    hkUint64 unk3a0;
    hkUint64 unk3a8;
    hkUint64 unk3b0;
    hkUint64 unk3b8;
    hkUint64 unk3c0;
    hkUint64 unk3c8;
    hkUint64 unk3d0;
    hkUint64 unk3d8;
    hkUint64 unk3e0;
    hkUint64 unk3e8;
    hkUint64 unk3f0;
    hkUint64 unk3f8;
    hkUint64 unk400;
    hkUint64 unk408;
    hkUint64 unk410;
    hkUint64 unk418;
    hkUint64 unk420;
    hkUint64 unk428;
    hkUint64 unk430;
    hkUint64 unk438;
    hkUint64 unk440;
    hkUint64 unk448;
    hkUint64 unk450;
    hkUint64 unk458;
    hkUint64 unk460;
    hkUint64 unk468;
    hkUint64 unk470;
    hkUint64 unk478;
    hkUint64 unk480;
    hkUint64 unk488;
    hkUint64 unk490;
    hkUint64 unk498;
    hkUint64 unk4a0;
    hkUint64 unk4a8;
    hkUint64 unk4b0;
    hkUint64 unk4b8;
    hkUint64 unk4c0;
    hkUint64 unk4c8;
    hkUint64 unk4d0;
    hkUint64 unk4d8;
    hkUint64 unk4e0;
    hkUint64 unk4e8;
    hkUint64 unk4f0;
    hkUint64 unk4f8;
    hkUint64 unk500;
    hkUint64 unk508;
    hkUint64 unk510;
    hkUint64 unk518;
    hkUint64 unk520;
    hkUint64 unk528;
    hkUint64 unk530;
    hkUint64 unk538;
    hkUint64 unk540;
    hkUint64 unk548;
    hkUint64 unk550;
    hkUint64 unk558;
    hkUint64 unk560;
    hkUint64 unk568;
    hkUint64 unk570;
    hkUint64 unk578;
    hkUint64 unk580;
    hkUint64 unk588;
    hkUint64 unk590;
    hkUint64 unk598;
    hkUint64 unk5a0;
    hkUint64 unk5a8;
    hkUint64 unk5b0;
    hkUint64 unk5b8;
    hkUint64 unk5c0;
    hkUint64 unk5c8;
    hkUint64 unk5d0;
    hkUint64 unk5d8;
    hkUint64 unk5e0;
    hkUint64 unk5e8;
    hkUint64 unk5f0;
    hkUint64 unk5f8;
    hkUint64 unk600;
    hkUint64 unk608;
    hkUint64 unk610;
    hkUint64 unk618;
    hkUint64 unk620;
    hkUint64 unk628;
    hkUint64 unk630;
    hkUint64 unk638;
    hkUint64 unk640;
    hkUint64 unk648;
    hkUint64 unk650;
    hkUint64 unk658;
    hkUint64 unk660;
    hkUint64 unk668;
    hkUint64 unk670;
    hkUint64 unk678;
    hkUint64 unk680;
    hkUint64 unk688;
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

struct hkbnpRigidBodyHandle_1418d6620 {
    hkUint64 unk00, unk08;
    int m_bodyIndex;
};

class hkbnpPhysicsInterface {
public:
    virtual void getRigidBodyLinearVelocityImpl(hkReferencedObject* handle, hkVector4f& linearVelocityOut) const;
    hkUint64 unk08, unk10;
    hknpWorld* m_world;
};

struct ReadLockRef_1418d6620 { hknpThreadSafetyCheck* p; };
// src: PC_PDB_2019 0x1418d6620
void hkbnpPhysicsInterface::getRigidBodyLinearVelocityImpl(hkReferencedObject* handle, hkVector4f& linearVelocityOut) const
{
    linearVelocityOut.setZero();
    hknpWorld* world = m_world;
    if (world) {
        hknpBodyId id = { (hkUint32)reinterpret_cast<hkbnpRigidBodyHandle_1418d6620*>(handle)->m_bodyIndex };
        int bodyIndex = (int)id.m_serialAndIndex;
        if (bodyIndex != 0x7fffffff) {
            ReadLockRef_1418d6620 lock = { &world->m_threadSafetyCheck };
            lock.p->acquireReadAccess();
            int valid;
            if ((hkUint32)bodyIndex < (hkUint32)(world->m_bodiesCapacityAndFlags & 0x3fffffff) && (world->m_bodies[bodyIndex].m_flags & 3))
                valid = 1;
            else
                valid = 0;
            lock.p->releaseReadAccess();
            if (valid) {
                linearVelocityOut = m_world->getBodyLinearVelocity(id);
            }
        }
    }
}
}   // namespace f4m_1418d6620

// @f4 0x1418d66e0
namespace f4m_1418d66e0 {
class hkpSolverResults
{
public:
    float m_impulseApplied;       // 0x00
    float m_internalSolverData;   // 0x04
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

namespace hknpModifier
{
    struct ConstraintSolverCallbackInput
    {
        hknpConstraintId m_constraintId;   // 0x00
        uint16_t m_immediateId;    // 0x04
    };
}

struct _RTL_CRITICAL_SECTION_DEBUG;
struct _RTL_CRITICAL_SECTION
{
    _RTL_CRITICAL_SECTION_DEBUG* DebugInfo;
    long LockCount;
    long RecursionCount;
    void* OwningThread;
    void* LockSemaphore;
    unsigned long long SpinCount;
};

class hkCriticalSection
{
public:
    _RTL_CRITICAL_SECTION m_section;
};

struct hknpThreadSafetyCheck
{
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };
    State m_state;
    hkCriticalSection m_criticalSection;
    hkBool m_enabled;

    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE>
    struct Accessor {
        hknpThreadSafetyCheck& m_owner;
        explicit Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
    };
};

struct hknpConstraint
{
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    void* m_data;
    hknpConstraintId m_id;
    unsigned short m_immediateId;
    unsigned char m_flags;
    unsigned char m_type;
    const void* m_atoms;
    unsigned short m_sizeOfAtoms;
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    void* m_runtime;
    unsigned long long m_userData;
};

class hkBlockStreamAllocator;
class hkCommand;

class hkBlockStreamBase
{
public:
    class Block;
    class Stream
    {
    public:
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
        Stream* m_blockStreamPpu;
        hkBool m_partiallyFreed;
        hkBool m_zeroNewBlocks;
        hkBool m_isLocked;
        hkBool m_spuWronglySentConsumedBlockStreamBack;
        hkInplaceArrayAligned16<Block*, 24, hkContainerHeapAllocator> m_blocks;
    };
};

template <class T> class hkBlockStream : public hkBlockStreamBase::Stream {};


struct hkSlot;
template <class P, class I, int B> struct hkPtrAndInt { unsigned long long m_ptrAndInt; };
struct hkSignal { hkPtrAndInt<hkSlot, unsigned int, 3> m_slots; };
struct hknpWorldSignals {
    struct WorldDestroyedSignal : hkSignal {};
    WorldDestroyedSignal m_worldDestroyed;
    struct WorldShiftedSignal : hkSignal {};
    WorldShiftedSignal m_worldShifted;
    struct BodyBufferFullSignal : hkSignal {};
    BodyBufferFullSignal m_bodyBufferFull;
    struct BodyBufferChangedSignal : hkSignal {};
    BodyBufferChangedSignal m_bodyBufferChanged;
    struct BodyCreatedSignal : hkSignal {};
    BodyCreatedSignal m_bodyCreated;
    struct BodyAddedSignal : hkSignal {};
    BodyAddedSignal m_bodyAdded;
    struct BodyRemovedSignal : hkSignal {};
    BodyRemovedSignal m_bodyRemoved;
    struct BodyDestroyedSignal : hkSignal {};
    BodyDestroyedSignal m_bodyDestroyed;
    struct MotionBufferFullSignal : hkSignal {};
    MotionBufferFullSignal m_motionBufferFull;
    struct MotionBufferChangedSignal : hkSignal {};
    MotionBufferChangedSignal m_motionBufferChanged;
    struct MotionCreatedSignal : hkSignal {};
    MotionCreatedSignal m_motionCreated;
    struct MotionDestroyedSignal : hkSignal {};
    MotionDestroyedSignal m_motionDestroyed;
    struct StaticBodyMovedSignal : hkSignal {};
    StaticBodyMovedSignal m_staticBodyMoved;
    struct BodySwitchStaticDynamicSignal : hkSignal {};
    BodySwitchStaticDynamicSignal m_bodySwitchStaticDynamic;
    struct BodyAttachToCompoundSignal : hkSignal {};
    BodyAttachToCompoundSignal m_bodyAttached;
    struct BodyDetachToCompoundSignal : hkSignal {};
    BodyDetachToCompoundSignal m_bodyDetached;
    struct BodyShapeSetSignal : hkSignal {};
    BodyShapeSetSignal m_bodyShapeChanged;
    struct BodyChangedSignal : hkSignal {};
    BodyChangedSignal m_bodyChanged;
    struct ConstraintBufferFullSignal : hkSignal {};
    ConstraintBufferFullSignal m_constraintBufferFull;
    struct ConstraintBufferChangedSignal : hkSignal {};
    ConstraintBufferChangedSignal m_constraintBufferChanged;
    struct ConstraintCreatedSignal : hkSignal {};
    ConstraintCreatedSignal m_constraintCreated;
    struct ConstraintDestroyedSignal : hkSignal {};
    ConstraintDestroyedSignal m_constraintDestroyed;
    struct ConstraintEnabledSignal : hkSignal {};
    ConstraintEnabledSignal m_constraintEnabled;
    struct ConstraintDisabledSignal : hkSignal {};
    ConstraintDisabledSignal m_constraintDisabled;
    struct ImmediateConstraintAddedSignal : hkSignal {};
    ImmediateConstraintAddedSignal m_immediateConstraintAdded;
    struct PreCollideSignal : hkSignal {};
    PreCollideSignal m_preCollide;
    struct PostCollideSignal : hkSignal {};
    PostCollideSignal m_postCollide;
    struct PreSolveSignal : hkSignal {};
    PreSolveSignal m_preSolve;
    struct PostSolveSignal : hkSignal {};
    PostSolveSignal m_postSolve;
};

struct hknpWorld;

struct hknpConstraintManager
{
    hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    bool m_constraintBufferIsUserOwned;
    unsigned int m_firstDestroyedConstraintId;
    unsigned int m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    unsigned int m_peakConstraintId;
};

class hknpBody;
class hknpMotion;
class hknpBodyIdBaseDiscriminant;
class hknpMotionIdBaseDiscriminant;
struct hkAabb16;
class hknpBodyManager;
class hknpMotionManager;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionId : hkHandle<unsigned int, 0x7fffffff, hknpMotionIdBaseDiscriminant> {};

struct hkAabb16
{
    unsigned short m_min[3];
    unsigned short m_key;
    unsigned short m_max[3];
    unsigned short m_key1;
};
class hknpShape;
struct hknpCollisionFlags : hkFlags<void, int> {};
struct hknpMaterialIdBaseDiscriminant;
struct hknpBodyQualityIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short, 0xffff, hknpMaterialIdBaseDiscriminant> {};
struct hknpBodyQualityId : hkHandle<unsigned char, 0xff, hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody
{
public:
    __forceinline hkBool32 isValid() const { return m_flags.anyIsSet(3); }
    hkTransformf m_transform;
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    hknpBodyQualityId m_qualityId;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned long long m_userData;
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkHalf m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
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

class hknpBodyManager
{
public:
    class PropertyBuffer;
    struct ScheduledBodyChange;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16, hkContainerHeapAllocator> m_previousAabbs;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer*, hkMapOperations<unsigned short>, hkContainerHeapAllocator> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_activeBodyIds;
    hkArray<unsigned char, hkContainerHeapAllocator> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange, hkContainerHeapAllocator> m_scheduledBodyChanges;
    hkArray<unsigned int, hkContainerHeapAllocator> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsActive;
    hkArray<hknpBodyId, hkContainerHeapAllocator> m_bodiesToAddAsInactive;
};

class hknpMotionManager
{
public:
    struct CellData;
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<CellData, hkContainerHeapAllocator> m_activeMotionGrid;
    hkBool m_isLocked;
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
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

template <class A> struct hkBitFieldStorage { A m_words; int m_numBits; };
template <class S> class hkBitFieldBase { public: S m_storage; };
class hkBitField : public hkBitFieldBase<hkBitFieldStorage<hkArray<unsigned int, hkContainerHeapAllocator> > > {};

class hknpShapeManager
{
public:
    struct MutableShapeInfo;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_mutableShapeInfos;
    hkArray<MutableShapeInfo*, hkContainerHeapAllocator> m_freeMutableShapeInfos;
    hkBool m_isAnyShapeMutated;
};

class hknpModifierManager;
class hknpSimulation;
class hknpSpaceSplitter;
class hknpBroadPhase;
class hknpCollisionCacheManager;
class hknpCollisionDispatcher;
class hknpCollisionQueryDispatcherBase;
class hknpContactConstraintSolver;
class hknpConstraintAtomSolver;
class hknpSolverVelocity;
class hknpSolverSumVelocity;
class hknpDeactivationManager;
class hkPrimaryCommandDispatcher;
class hkSecondaryCommandDispatcher;
class hknpMaterialLibrary;
class hknpMotionPropertiesLibrary;
class hknpBodyQualityLibrary;
class hknpShapeTagCodec;
class hknpNullShapeTagCodec;
class hknpEventDispatcher;
class hknpInternalCommandProcessor;
class hknpPostCollideTask;
class hknpPostSolveTask;
class hknpSimulationContext;
class hknpActionManager;
namespace hknpContactSolverType { enum Enum { DEFAULT_SOLVER }; }

struct hknpWorld : public hkReferencedObject
{
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
    hknpBroadPhase* m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    hknpCollisionCacheManager* m_collisionCacheManager;
    hknpCollisionDispatcher* m_collisionDispatcher;
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    hkBool m_contactCachingEnabled;
    hkBlockStream<char> m_lastFrameContactData;
    hknpContactSolverType::Enum m_contactSolverType;
    hknpContactConstraintSolver* m_contactSolver;
    hknpConstraintAtomSolver* m_constraintAtomSolver;
    hknpSolverInfo m_solverInfo;
    hkBool m_enableSolverDynamicScheduling;
    hkArray<hknpSolverVelocity, hkContainerHeapAllocator> m_solverVelocities;
    hkArray<hknpSolverSumVelocity, hkContainerHeapAllocator> m_solverSumVelocities;
    hkBool m_deactivationEnabled;
    hknpDeactivationManager* m_deactivationManager;
    hkBool m_deleteCachesOnDeactivation;
    hknpWorldSignals m_signals;
    hkPrimaryCommandDispatcher* m_commandDispatcher;
    hkRefPtr<hkSecondaryCommandDispatcher> m_traceDispatcher;
    unsigned long long m_userData;
    hkVector4f m_gravity;
    hkRefPtr<hkReferencedObject> m_defaultModifierSet;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkBitField m_dirtyMaterials;
    hkBitField m_dirtyQualities;
    hknpShapeManager m_shapeManager;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    hknpNullShapeTagCodec* m_nullShapeTagCodec;
    hkRefPtr<hknpEventDispatcher> m_eventDispatcher;
    hkRefPtr<hknpInternalCommandProcessor> m_internalPhysicsCommandDispatcher;
    hkBool m_consistencyChecksEnabled;
    hknpPostCollideTask* m_postCollideTask;
    hknpPostSolveTask* m_postSolveTask;
    unsigned int m_simulationStage;
    hknpSimulationContext* m_simulationContext;
    hknpActionManager* m_actionManager;
    unsigned char m_simulationType;
    hkBool m_mergeEventsBeforeDispatch;
    unsigned char m_leavingBroadPhaseBehavior;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
        return m_motionManager.m_motions[static_cast<int>(motionId.m_value)];
    }
};


namespace hkbRigidBodySetup {
    enum Type { INVALID = -1, KEYFRAMED = 0, DYNAMIC = 1, FIXED = 2 };
}

class hkaRaycastInterface { public: virtual ~hkaRaycastInterface(); };
class hkbSpatialQueryInterface : public hkaRaycastInterface {};
class hkbPhysicsInterface : public hkReferencedObject, public hkbSpatialQueryInterface {};

template <class ID>
struct hkbnpRefCountedId : public hkReferencedObject { ID m_id; };

extern "C" int FUN_141655100(const void*, const void*, int);

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    virtual hkbRigidBodySetup::Type getRigidBodyTypeImpl(hkReferencedObject* handle) const;
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }
    hkRefPtr<hknpWorld> m_world;
};

// src: PC_PDB_2019 0x1418d66e0
hkbRigidBodySetup::Type hkbnpPhysicsInterface::getRigidBodyTypeImpl(hkReferencedObject* handle) const
{
    const hknpBodyId bodyId = static_cast<hkbnpRefCountedId<hknpBodyId>*>(handle)->m_id;
    if (bodyId.isValid() && isBodyValid(bodyId)) {
        const hknpMotionId motionId = m_world->getBody(bodyId).m_motionId;
        if (motionId.m_value == 0)
            return hkbRigidBodySetup::FIXED;
        const hknpMotion& motion = m_world->getMotion(motionId);
        const hkUint16 zeroInertia[4] = { 0, 0, 0, 0 };
        return FUN_141655100(motion.m_inverseInertia, zeroInertia, 8) != 0 ? hkbRigidBodySetup::DYNAMIC : hkbRigidBodySetup::KEYFRAMED;
    }
    return hkbRigidBodySetup::INVALID;
}
}   // namespace f4m_1418d66e0

// @f4 0x1418d6cf0
namespace f4m_1418d6cf0 {
struct hknpBodyId {
    __forceinline hkUint32 value() const { return m_serialAndIndex; }
    __forceinline hkBool32 isValid() const { return m_serialAndIndex != 0x7fffffff; }

    hkUint32 m_serialAndIndex;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();

    hkUint32 m_state;
};

struct hknpReadAccessScope {
    __forceinline hknpReadAccessScope(hknpThreadSafetyCheck* check) : m_check(check) { m_check->acquireReadAccess(); }
    __forceinline ~hknpReadAccessScope() { m_check->releaseReadAccess(); }
    hknpThreadSafetyCheck* m_check;
};

class hknpBody {
public:
    __forceinline hkBool32 isValid() const { return m_flags & 3; }

    hkTransformf m_transform;          // 0x00
    hkUint32 m_flags;                  // 0x40
    hkUint32 m_collisionFilterInfo;    // 0x44
    hkUint8 m_rest[0x48];              // to 0x90
};

class hknpBodyManager {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        return bodyId.value() < hkUint32(m_bodies.getCapacity()) && m_bodies[bodyId.value()].isValid();
    }

    hkUint8 m_reserved00[0x10];
    hkArray<hknpBody> m_bodies;   // world + 0x20
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(&m_threadSafetyCheck);
        return m_bodyManager.isBodyValid(bodyId);
    }

    hknpBodyManager m_bodyManager;                          // 0x10
    hkUint8 m_managers[0x690 - 0x10 - sizeof(hknpBodyManager)];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;      // 0x690
};

// The physics-side object behind a behaviour rigid-body handle.
class hkbnpRigidBody : public hkReferencedObject {
public:
    hknpBodyId m_bodyId;   // 0x10
};

class hkbnpPhysicsInterface : public hkReferencedObject {
public:
    virtual hkUint32 getRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle) const;

    __forceinline hkBool32 isBodyValid(hknpBodyId bodyId) const { return !m_world || m_world->isBodyValid(bodyId); }

    hkUint8 m_reserved10[0x8];
    hknpWorld* m_world;   // 0x18
};

// src: PC_PDB_2019 0x1418d6cf0
hkUint32 hkbnpPhysicsInterface::getRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle) const
{
    const hknpBodyId bodyId = static_cast<hkbnpRigidBody*>(handle)->m_bodyId;
    if (bodyId.isValid() && isBodyValid(bodyId))
        return m_world->getBody(bodyId).m_collisionFilterInfo;
    return 0;
}
}   // namespace f4m_1418d6cf0

// @f4 0x1418d6db0
namespace f4m_1418d6db0 {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    char data[8];
};

struct ReadAccess_1418d6db0
{
    ReadAccess_1418d6db0(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~ReadAccess_1418d6db0() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    uint32_t m_memSizeAndRefCount;
    uint32_t pad0c;
    hknpBodyId m_id;            // 0x10
};

class hknpBody
{
public:
    char pad00[0x40];
    uint32_t m_flags;           // 0x40
    char pad44[0x90 - 0x44];
};

class hknpWorld
{
public:
    int isBodyValid(hknpBodyId id) const
    {
        return (uint32_t)id.m_serialAndIndex < (m_bodyCapacityAndFlags & 0x3FFFFFFF)
            && (m_bodies[id.m_serialAndIndex].m_flags & 3) != 0;
    }
    enum RebuildCachesMode { REBUILD_NARROW_PHASE, REBUILD_BROAD_PHASE };
    void setBodyCollisionFilterInfo(hknpBodyId id, uint32_t filterInfo, RebuildCachesMode rebuildMode);

    char pad00[0x20];
    hknpBody* m_bodies;                 // 0x20
    char pad28[4];
    uint32_t m_bodyCapacityAndFlags;    // 0x2c
    char pad30[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

class hkRefPtr_hknpWorld
{
public:
    hknpWorld* m_pntr;
};

class hkbPhysicsInterface
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();

protected:
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const = 0;
    char pad08[0x18 - 0x08];
};

class hkbnpPhysicsInterface : public hkbPhysicsInterface
{
public:
    hknpWorld* m_world;     // 0x18
protected:
    virtual void setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const;
};

// src: PC_PDB_2019 0x1418d6db0
void hkbnpPhysicsInterface::setRigidBodyCollisionFilterInfoImpl(hkReferencedObject* handle, unsigned int info) const
{
    hknpWorld* world = m_world;
    if (world)
    {
        hknpBodyId id = handle->m_id;
        if (id.m_serialAndIndex != 0x7FFFFFFF)
        {
            int valid;
            {
                ReadAccess_1418d6db0 access(world->m_threadSafetyCheck);
                valid = world->isBodyValid(id);
            }
            if (valid)
                m_world->setBodyCollisionFilterInfo(id, info, hknpWorld::REBUILD_NARROW_PHASE);
        }
    }
}
}   // namespace f4m_1418d6db0
