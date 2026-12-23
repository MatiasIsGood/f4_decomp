// src/f4staging/f4blk_141d70000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiRefObject.h"

// @f4 0x141d7f060
namespace f4m_141d7f060 {
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<unsigned int, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
};

class hknpBody
{
public:
    hkUint8 pad00[0x88];
    hkUlong m_userData;   // 88
};

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    hkUint8 m_data[0x28];
};

struct WriteScope
{
    WriteScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireWriteAccess(); }
    ~WriteScope() { m_pCheck->releaseWriteAccess(); }
    hknpThreadSafetyCheck* m_pCheck;
};

// stand-in for the Bethesda hknpWorld subclass (only the members used here)
class hknpBSWorld : public hkReferencedObject
{
public:
    __forceinline hknpBody& accessBody(hknpBodyId bodyId)
    {
        WriteScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead

    hkUint8 pad010[0x20 - 0x10];
    hkArray<hknpBody> m_bodies;                 // 20
    hkUint8 pad030[0x690 - 0x30];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 690
};

extern __declspec(thread) bool DAT_146a8d539;

// stand-in for the scoped hknpBSWorld access lock (same form as verified 0x141d993f0)
class bhkWorldLock
{
public:
    enum LockType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Lock()
    {
        if (eType == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    bhkWorldLock(hknpBSWorld* apWorld, LockType aeType) : pWorld(apWorld), eType(aeType)
    {
        if (!DAT_146a8d539)
        {
            if (pWorld)
                Lock();
        }
        else
        {
            pWorld = 0;
            eType = kNone;
        }
    }

    ~bhkWorldLock()
    {
        if (pWorld)
        {
            if (eType == kRead)
                pWorld->FUN_141d6d8f0();
            else
                pWorld->FUN_141d6d8b0();
        }
    }

    hknpBSWorld* pWorld;
    LockType eType;
};

class bhkPhysicsSystem : public NiRefObject
{
public:
    hknpBodyId GetBodyId(unsigned int auiIndex) const;
    hknpBSWorld* accessWorld();

    void* pad10;     // 10
    void* pSystem;   // 18
};

class NiAVObject;

class NiObject : public NiRefObject
{
};

class NiCollisionObject : public NiObject
{
public:
    virtual ~NiCollisionObject();

    NiAVObject* pSceneObject;   // 10
};

class bhkNPCollisionObjectBase : public NiCollisionObject
{
public:
    hkUint32 uiFlags;   // 18
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    virtual ~bhkNPCollisionObject();

    NiPointer<bhkPhysicsSystem> spSystem;   // 20
    unsigned int uiSystemBodyIdx;           // 28
};

// src: PC_PDB_2019 0x141d7f060
bhkNPCollisionObject::~bhkNPCollisionObject()
{
    if (spSystem && spSystem->pSystem && spSystem->GetBodyId(uiSystemBodyIdx).isValid())
    {
        hkRefPtr<hknpBSWorld> spWorld;
        {
            bhkWorldLock lock(spSystem->accessWorld(), bhkWorldLock::kWrite);
            spWorld = spSystem->accessWorld();
            spSystem->accessWorld()->accessBody(spSystem->GetBodyId(uiSystemBodyIdx)).m_userData = 0;
            spSystem = 0;
        }
    }
}
}   // namespace f4m_141d7f060

// @f4 0x141d7ffc0
#pragma push_macro("g_vectorfConstants")
namespace f4m_141d7ffc0 {
#define g_vectorfConstants DAT_143828450

extern __declspec(thread) unsigned DAT_146a8c9c0;

struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdDiscriminant> {
    hknpBodyId() {}
    explicit hknpBodyId(unsigned id) { m_value = id; }
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpMotionPropertiesId : hkHandle<unsigned short, 0xffff, struct hknpMotionPropertiesIdDiscriminant> {};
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
class hknpMotion {
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
    hkUint16 m_inverseInertia[4];
    hknpBodyId m_firstAttachedBodyId;
    unsigned m_solverId;
    hkUint16 m_linearVelocityCage[3], m_integrationFactor;
    hknpMotionPropertiesId m_motionPropertiesId;
    char m_motionState[0x80 - 0x3a];
};
class __declspec(align(16)) hknpMotionProperties {
public:
    unsigned m_isExclusive, m_flags;
    float m_gravityFactor;
    float m_timeFactor, m_maxLinearSpeed, m_maxAngularSpeed;
    char m_propertiesState[0x40 - 24];
};
struct hknpMotionPropertiesLibrary {
    char m_signals[40];
    hkArray<hknpMotionProperties> m_entries;
    const hknpMotionProperties& getEntry(hknpMotionPropertiesId id) const { return m_entries[id.value()]; }
};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct ReadAccess {
    hknpThreadSafetyCheck& m_owner;
    ReadAccess(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~ReadAccess() { m_owner.releaseReadAccess(); }
};
struct hknpBodyManager {
    void* m_world;
    void* m_motionManager;
    hkArray<hknpBody> m_bodies;
    char m_state[168];
};
struct hknpMotionManager {
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
};
struct hknpWorld {
    char m_referenceObject[16];
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_simulationState[1248];
    hknpMotionPropertiesLibrary* m_motionPropertiesLibrary;
    char m_worldSettings[184];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    __forceinline const hknpBody& getBody(hknpBodyId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpBody& body = m_bodyManager.m_bodies[int(id.value())];
        return body;
    }
    __forceinline const hknpMotion& getMotion(hknpMotionId id) const {
        ReadAccess read(m_threadSafetyCheck);
        const hknpMotion& motion = m_motionManager.m_motions[int(id.value())];
        return motion;
    }
    __forceinline hknpMotionPropertiesLibrary* getMotionPropertiesLibrary() const {
        ReadAccess read(m_threadSafetyCheck);
        hknpMotionPropertiesLibrary* library = m_motionPropertiesLibrary;
        return library;
    }
    void computeHardKeyFrame(hknpBodyId, const hkVector4f&, const hkQuaternionf&, float, hkVector4f&, hkVector4f&) const;
};
namespace hknpActivationBehavior { enum Enum { KEEP, ACTIVATE }; }
class hknpBSWorld : public hknpWorld {
public:
    void setBodyTransform(hknpBodyId, const hkTransformf&, hknpActivationBehavior::Enum);
    void setBodyVelocity(hknpBodyId, const hkVector4f&, const hkVector4f&);
};
class bhkPhysicsSystem {
public:
    const hknpBSWorld *getWorld() const;
    hknpBSWorld *accessWorld();
    hknpBodyId GetBodyId(unsigned) const;
};
class bhkNPCollisionObject {
public:
    char collisionObjectState[0x20];
    bhkPhysicsSystem *spSystem;
    unsigned uiSystemBodyIdx;
    hknpBodyId GetBodyId() const {
        return spSystem ? spSystem->GetBodyId(uiSystemBodyIdx) : hknpBodyId(0x7fffffff);
    }
    bool ApplyHardKeyframe(const hkTransformf&, float);
};
struct MemoryContext {
    unsigned previous;
    MemoryContext(unsigned context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContext() { DAT_146a8c9c0 = previous; }
};
// src: PC_PDB_2019 0x141d7ffc0
bool bhkNPCollisionObject::ApplyHardKeyframe(const hkTransformf& arTransf, float afDeltaTime) {
    MemoryContext context(0x41);
    bool applied = false;
    if (spSystem->getWorld() && afDeltaTime > 0.0f) {
        hkQuaternionf rot;
        rot.set(arTransf.getRotation());
        const hknpBody& body = spSystem->getWorld()->getBody(GetBodyId());
        const hknpMotion& motion = spSystem->getWorld()->getMotion(body.m_motionId);
        const hknpMotionProperties& properties = spSystem->getWorld()->getMotionPropertiesLibrary()->getEntry(motion.m_motionPropertiesId);
        hkVector4f linVel, angVel;
        spSystem->accessWorld()->computeHardKeyFrame(body.m_id, arTransf.getTranslation(), rot, afDeltaTime, linVel, angVel);
        if (linVel.lengthSquared<3>().isGreater(hkSimdFloat32::convert(_mm_set1_ps(properties.m_maxLinearSpeed * properties.m_maxLinearSpeed))) ||
            angVel.lengthSquared<3>().isGreater(hkSimdFloat32::convert(_mm_set1_ps(properties.m_maxAngularSpeed * properties.m_maxAngularSpeed)))) {
            spSystem->accessWorld()->setBodyTransform(body.m_id, arTransf, hknpActivationBehavior::ACTIVATE);
            spSystem->accessWorld()->setBodyVelocity(body.m_id, hkVector4f::getZero(), hkVector4f::getZero());
        } else {
            spSystem->accessWorld()->setBodyVelocity(body.m_id, linVel, angVel);
        }
        applied = true;
    }
    return applied;
}
}   // namespace f4m_141d7ffc0
#pragma pop_macro("g_vectorfConstants")
