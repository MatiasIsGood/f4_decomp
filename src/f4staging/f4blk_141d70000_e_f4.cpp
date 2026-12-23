// src/f4staging/f4blk_141d70000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiRefObject.h"

// @f4 0x141d7e1c0
namespace f4m_141d7e1c0 {
struct hknpBodyId {
    hkUint32 m_value;
};

class hknpThreadSafetyCheck {
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

private:
    unsigned char m_stateAndCriticalSection[0x38];
};

class hknpWorldWriteAccess {
public:
    explicit hknpWorldWriteAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    ~hknpWorldWriteAccess() { m_check.releaseWriteAccess(); }

private:
    hknpThreadSafetyCheck& m_check;
};

class hknpWorld : public hkReferencedObject {
public:
    enum RebuildCachesMode : int;

    void setBodyMass(hknpBodyId bodyId, float mass);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode rebuildCaches);

private:
    unsigned char precedingThreadSafetyCheck[0x690 - sizeof(hkReferencedObject)];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d7e1c0
void hknpWorld::setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode)
{
    const hknpWorldWriteAccess writeAccess(m_threadSafetyCheck);
    setBodyMass(bodyId, 0.0f);
}
}   // namespace f4m_141d7e1c0

// @f4 0x141d7e210
namespace f4m_141d7e210 {
struct hknpBodyId
{
    int m_value;
};

struct hknpMotionId
{
    unsigned int m_value;

    hknpMotionId()
        : m_value(0)
    {
    }
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode cacheBehavior);
};

class hknpBSWorld : public hknpWorld
{
public:
    void FUN_141d7e210(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d530
void hknpBSWorld::FUN_141d7e210(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    hknpWriteAccessGuard guard(m_threadSafetyCheck);
    setBodyMotion(bodyId, hknpMotionId(), cacheBehavior);
}
}   // namespace f4m_141d7e210

// @f4 0x141d7e7d0
namespace f4m_141d7e7d0 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    __declspec(nothrow) void* Allocate(size_t size, unsigned int alignment, bool aligned);
    void Deallocate(void* memory, bool aligned);

protected:
    static __declspec(nothrow) void UpdateInitState(char* buffer, unsigned int* fence);
};

enum MEM_CONTEXT : int
{
    kCollision = 0x41
};

extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext
{
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previousContext(DAT_146a8c9c0)
    {
        DAT_146a8c9c0 = context;
    }

    ~AutoMemContext()
    {
        DAT_146a8c9c0 = previousContext;
    }

private:
    MEM_CONTEXT previousContext;
};

class NiObject : public NiRefObject
{
public:
    static void* operator new(size_t size) throw()
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    static void operator delete(void* memory)
    {
        MemoryManager::Instance().Deallocate(memory, false);
    }
};

class NiCloningProcess;
class bhkPhysicsSystem;

class NiCollisionObject : public NiObject
{
protected:
    __declspec(nothrow) NiCollisionObject();
    char collisionData[8];
};

struct FlagsBase
{
    FlagsBase() : m_uFlags(0) {}
    unsigned short m_uFlags;
};

class bhkNPCollisionObject : public NiCollisionObject, public FlagsBase
{
public:
    bhkNPCollisionObject() : spSystem(nullptr), uiSystemBodyIdx(0xffffffff) {}
    virtual NiObject* CreateClone(NiCloningProcess& arCloneData);
    void CopyMembers(bhkNPCollisionObject* clone, NiCloningProcess& arCloneData);

    char pad[6];
    bhkPhysicsSystem* spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x141d7e7d0
NiObject* bhkNPCollisionObject::CreateClone(NiCloningProcess& arCloneData)
{
    AutoMemContext context(kCollision);
    bhkNPCollisionObject* clone = new bhkNPCollisionObject;
    CopyMembers(clone, arCloneData);
    return clone;
}
}   // namespace f4m_141d7e7d0

// @f4 0x141d7ebe0
namespace f4m_141d7ebe0 {
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId>
{
    explicit hknpBodyId(int id) : hkHandle(id) {}

    static hknpBodyId invalid() { return hknpBodyId(InvalidValue); }
};

struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionId>
{};

struct hknpMotionPropertiesId
{
    enum Preset
    {
        STATIC,
        DYNAMIC,
        KEYFRAMED
    };
};

class hknpShape;

struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    unsigned char m_collisionSettings[0x10];
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    unsigned char m_activationSettings[8];
    hkRefPtr<hkReferencedObject> m_localFrame;
};

struct hknpMotionCinfo
{
    hknpMotionCinfo();
    void initializeAsKeyFramed(const hknpBodyCinfo* bodies, int numBodies);

    unsigned char m_properties[4];
    float m_inverseMass;
    unsigned char m_limits[0x18];
    hkVector4f m_inverseInertia;
    hkVector4f m_centerOfMassWorld;
    hkQuaternionf m_orientation;
    hkVector4f m_linearVelocity;
    hkVector4f m_angularVelocity;
};

class hknpBody
{
public:
    enum Flags
    {
        IS_STATIC = 1,
        IS_KEYFRAMED = 4
    };

    hkTransformf m_transform;
    hkUint32 m_flags;
    unsigned char m_materialAndQuality[4];
    const hknpShape* m_shape;
    unsigned char m_broadPhaseState[0x14];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned char m_remainingBodyState[0x24];
};

struct hknpMotion
{
    unsigned char m_massAndTransform[0x28];
    hknpBodyId m_firstAttachedBodyId;
    unsigned char m_remainingMotionState[0x54];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpScopedReadAccess
{
public:
    explicit hknpScopedReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
    {
        m_check.acquireReadAccess();
    }

    ~hknpScopedReadAccess() { m_check.releaseReadAccess(); }

private:
    hknpScopedReadAccess(const hknpScopedReadAccess&);
    hknpScopedReadAccess& operator=(const hknpScopedReadAccess&);

    hknpThreadSafetyCheck& m_check;
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES
    };

    enum RebuildMassPropertiesMode
    {
        REBUILD_MASS_PROPERTIES_NOW
    };

    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        const int bodyIndex = static_cast<int>(bodyId.value());
        const hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_bodies[bodyIndex];
    }

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        const hknpScopedReadAccess readAccess(m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode mode);

    unsigned char m_worldBase[0x20];
    hkArrayBase<hknpBody> m_bodies;
    unsigned char m_bodyManagerState[0xb0];
    hkArrayBase<hknpMotion> m_motions;
    unsigned char m_worldState[0x5a0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld
{
public:
    hknpMotionId createMotion(const hknpMotionCinfo& motionInfo);
    void setBodyMotion(hknpBodyId bodyId, hknpMotionId motionId, RebuildCachesMode mode);
    void setBodyKeyframed(hknpBodyId bodyId, RebuildCachesMode mode);
    void setBodyStatic(hknpBodyId bodyId, RebuildCachesMode mode);
    void setBodyMass(hknpBodyId bodyId, float mass);
};

class bhkPhysicsSystem
{
public:
    hknpBodyId GetBodyId(unsigned int bodyIndex) const;
    const hknpMotionCinfo& GetMotionCinfo(unsigned int motionIndex) const;
    const hknpBSWorld* getWorld() const;
    hknpBSWorld* accessWorld();
};

const hknpBodyCinfo& FUN_141d83fb0(const bhkPhysicsSystem* system, unsigned int bodyIndex);

namespace bhkUtilFunctions
{
    float ComputeAttachedBodySystemMass(const hknpBSWorld& world, hknpBodyId bodyId);
}

class bhkNPCollisionObject
{
public:
    void SetMotionType(hknpMotionPropertiesId::Preset motionType) const;

private:
    unsigned char m_collisionObjectBase[0x20];
    bhkPhysicsSystem* m_physicsSystem;
    unsigned int m_bodyIndex;
};

static_assert(sizeof(hknpBodyCinfo) == 0x60, "hknpBodyCinfo layout");
static_assert(sizeof(hknpMotionCinfo) == 0x70, "hknpMotionCinfo layout");
static_assert(sizeof(hknpBody) == 0x90, "hknpBody layout");
static_assert(sizeof(hknpMotion) == 0x80, "hknpMotion layout");
static_assert(offsetof(hknpWorld, m_threadSafetyCheck) == 0x690, "hknpWorld layout");

// src: shared symbols
void bhkNPCollisionObject::SetMotionType(hknpMotionPropertiesId::Preset motionType) const
{
    const bhkPhysicsSystem* const system = m_physicsSystem;
    const hknpBodyId bodyId = system ? system->GetBodyId(m_bodyIndex) : hknpBodyId::invalid();
    if (!bodyId.isValid()) {
        return;
    }

    const hknpBSWorld& world = *m_physicsSystem->getWorld();
    const hknpBody& body = world.getBody(bodyId);
    if (motionType == hknpMotionPropertiesId::KEYFRAMED) {
        if (body.m_flags & hknpBody::IS_KEYFRAMED) {
            return;
        }
        if (body.m_flags & hknpBody::IS_STATIC) {
            hknpMotionCinfo motionInfo;
            {
                hknpBodyCinfo bodyInfo;
                bodyInfo.m_shape = body.m_shape;
                bodyInfo.m_position = body.m_transform.getTranslation();
                bodyInfo.m_orientation.set(body.m_transform.getRotation());
                motionInfo.initializeAsKeyFramed(&bodyInfo, 1);
            }
            const hknpMotionId motionId = m_physicsSystem->accessWorld()->createMotion(motionInfo);
            m_physicsSystem->accessWorld()->setBodyMotion(bodyId, motionId, hknpWorld::REBUILD_CACHES);
        } else {
            m_physicsSystem->accessWorld()->setBodyKeyframed(bodyId, hknpWorld::REBUILD_CACHES);
        }
        return;
    }

    if (motionType == hknpMotionPropertiesId::DYNAMIC) {
        if (!(body.m_flags & (hknpBody::IS_STATIC | hknpBody::IS_KEYFRAMED))) {
            return;
        }
        const hknpMotionId originalMotionId = FUN_141d83fb0(m_physicsSystem, m_bodyIndex).m_motionId;
        if (!originalMotionId.isValid()) {
            return;
        }
        const float inverseMass = m_physicsSystem->GetMotionCinfo(originalMotionId.value()).m_inverseMass;
        if (!(inverseMass > 0.0f)) {
            return;
        }
        if (body.m_flags & hknpBody::IS_KEYFRAMED) {
            const hknpMotionId motionId = body.m_motionId;
            const hknpBSWorld& motionWorld = *m_physicsSystem->getWorld();
            const hknpMotion& motion = motionWorld.getMotion(motionId);
            if (motion.m_firstAttachedBodyId != bodyId) {
                return;
            }
            float mass;
            if (body.m_nextAttachedBodyId != bodyId && body.m_nextAttachedBodyId.isValid()) {
                mass = bhkUtilFunctions::ComputeAttachedBodySystemMass(*m_physicsSystem->getWorld(), bodyId);
                m_physicsSystem->accessWorld()->setBodyMass(bodyId, mass);
                m_physicsSystem->accessWorld()->rebuildMotionMassProperties(
                    body.m_motionId, hknpWorld::REBUILD_MASS_PROPERTIES_NOW);
            } else {
                mass = 1.0f / inverseMass;
            }
            m_physicsSystem->accessWorld()->setBodyMass(bodyId, mass);
        } else {
            bhkPhysicsSystem* const system = m_physicsSystem;
            const hknpMotionCinfo& originalMotion = system->GetMotionCinfo(originalMotionId.value());
            hknpBSWorld* const writableWorld = system->accessWorld();
            const hknpMotionId motionId = writableWorld->createMotion(originalMotion);
            m_physicsSystem->accessWorld()->setBodyMotion(bodyId, motionId, hknpWorld::REBUILD_CACHES);
        }
        return;
    }

    if (motionType == hknpMotionPropertiesId::STATIC && !(body.m_flags & hknpBody::IS_STATIC)) {
        m_physicsSystem->accessWorld()->setBodyStatic(bodyId, hknpWorld::REBUILD_CACHES);
    }
}
}   // namespace f4m_141d7ebe0
