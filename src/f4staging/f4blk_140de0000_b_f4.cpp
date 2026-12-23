// src/f4staging/f4blk_140de0000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "hkPlanarPrelude.h"

// @f4 0x140debcb0
namespace f4m_140debcb0 {
struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};
struct hknpMotionIdDiscriminant;
struct hknpMotionId : hkHandle<hkUint32, 0x7fffffff, hknpMotionIdDiscriminant> {};
class hknpShape;

struct hkAabb16 {
    hkUint16 m_min[4];
    hkUint16 m_max[4];
};

class hknpBody {
public:
    enum CollisionFlags {
        BODY_TYPE_MASK = 3,
        ADDITION_PENDING = 0x40000
    };

    bool isAllocated() const { return (m_flags & BODY_TYPE_MASK) != 0; }
    hkUint32 isAdded() const { return m_broadPhaseId + 1; }
    hkUint32 isPendingAddition() const { return m_flags & ADDITION_PENDING; }
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    hkUint32 m_broadPhaseId;
    hkUint16 m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};

class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

class hknpWorld : public hkReferencedObject {
public:
    __forceinline hkBool32 isBodyValid(hknpBodyId id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return id.isValid() && id.value() < static_cast<hkUint32>(m_bodyManager.m_bodies.getCapacity()) &&
               m_bodyManager.m_bodies[id.value()].isAllocated();
    }

    __forceinline hkBool32 isBodyAdded(hknpBodyId id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return isBodyValid(id) && m_bodyManager.m_bodies[id.value()].isAdded();
    }

    const hknpBody& getBody(const hknpBodyId& id) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.value()];
    }

private:
    class ReadAccess {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager m_bodyManager;
    // Body-manager state after the buffer through the world's broad-phase behavior settings.
    hkUint8 m_simulationState[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};
class hkTaskQueue;
class bhkIWorldStepListener;
class hkbnpPhysicsInterface;

class NiObject {
public:
    virtual ~NiObject();

private:
    hkUint32 uiRefCount;
};

class BSReadWriteLock {
    hkUint32 writerThread;
    hkUint32 lockState;
};

class bhkWorld : public NiObject {
public:
    bool IsBodyAdded(hknpBodyId bodyId) const;

private:
    struct StepListeners : BSTArrayHeapAllocator, BSTArrayBase {};
    hkRefPtr<hkTaskQueue> spTaskQueue;
    StepListeners StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

// src: PC_PDB_2019 0x140debcb0
bool bhkWorld::IsBodyAdded(hknpBodyId bodyId) const
{
    return spWorldNP->isBodyAdded(bodyId) || spWorldNP->getBody(bodyId).isPendingAddition();
}
}   // namespace f4m_140debcb0
