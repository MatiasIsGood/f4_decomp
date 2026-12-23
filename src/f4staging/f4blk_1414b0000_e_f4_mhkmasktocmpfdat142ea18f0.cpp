// src/f4staging/f4blk_1414b0000_e_f4_mhkmasktocmpfdat142ea18f0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142ea18f0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1414beea0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414beea0 {
#define HK_MASKTOCMP_F DAT_142ea18f0

// src: PC_PDB_2019 0x1414beea0
// hknpWorld::attachBodies: moves bodies onto the target body's motion (activating them, re-registering them in the
// active list) and drops the forced new collision pairs between bodies that are now attached together.

struct hknpBodyId
{
    bool operator==(const hknpBodyId& other) const { return m_serialAndIndex == other.m_serialAndIndex; }
    bool operator!=(const hknpBodyId& other) const { return m_serialAndIndex != other.m_serialAndIndex; }
    int value() const { return (int)m_serialAndIndex; }

    unsigned int m_serialAndIndex;
};

struct hknpMotionId
{
    unsigned int m_serialAndIndex;
};

struct hknpBodyIdPair
{
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
};

class hkQuaternionf;

class hknpMotion
{
public:
    char m_pad0[0x28];
    hknpBodyId m_firstAttachedBodyId;
    char m_pad2c[0x54];
};

class hknpBody
{
public:
    // Low byte of the flags selected by the mask.
    __forceinline hkUint8 testFlags(hkUint32 mask) const
    {
        union { hkUint32 m_all; hkUint8 m_bytes[4]; } selected;
        selected.m_all = m_flags & mask;
        return selected.m_bytes[0];
    }
    void updateComCenteredBoundingRadius(const hknpMotion& motion);

    char m_pad0[0x40];
    unsigned int m_flags;
    char m_pad44[0x20];
    hknpBodyId m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    char m_pad70[0x20];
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

template <typename A, typename B>
class hkSignal2
{
public:
    void fire(A a, B b);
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

class hknpCollisionCacheManager
{
public:
    char m_pad0[0xc00];
    hkArray<hknpBodyIdPair> m_forcedNewBodyPairs;
};

class hknpWorld
{
public:
    enum UpdateMassPropertiesMode
    {
        REBUILD_MASS_PROPERTIES = 0,
        KEEP_MASS_PROPERTIES = 2
    };

    enum RebuildMassPropertiesMode
    {
        REBUILD_DELAYED = 1
    };

    void attachBodies(hknpBodyId targetBodyId, const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties);
    void activateBody(hknpBodyId bodyId);
    void rebuildBodyCollisionCaches(hknpBodyId bodyId);
    void rebuildMotionMassProperties(hknpMotionId motionId, RebuildMassPropertiesMode rebuildMode);

    __forceinline void checkReadAccess() { hknpReadAccessScope access(&m_threadSafetyCheck); }

    __forceinline const hknpBody& getBody(const hknpBodyId& id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline hknpBody& accessBody(hknpBodyId id)
    {
        hknpWriteAccessScope access(&m_threadSafetyCheck);
        return m_bodies[id.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId id)
    {
        hknpReadAccessScope access(&m_threadSafetyCheck);
        return m_motions[(int)id.m_serialAndIndex];
    }

protected:
    void addBodyToMotion(hknpBodyId bodyId, hknpMotionId motionId, const hkQuaternionf* orientation);
    void removeBodyFromMotion(hknpBody* body);
    void registerBodyAtActiveList(hknpBodyId bodyId, hknpMotionId motionId);
    void unregisterBodyAtActiveList(hknpBody* body);

public:
    char m_pad0[0x20];
    hknpBody* m_bodies;
    char m_pad28[0xe0 - 0x28];
    hknpMotion* m_motions;
    char m_pade8[0x1f0 - 0xe8];
    hknpCollisionCacheManager* m_collisionCacheManager;
    char m_pad1f8[0x4a0 - 0x1f8];
    hknpDeactivationManager* m_deactivationManager;
    char m_pad4a8[0x520 - 0x4a8];
    hkSignal3<hknpWorld*, hknpBodyId, hknpBodyId> m_bodyAttachedSignal;
    char m_pad528[0x538 - 0x528];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyChangedSignal;
    char m_pad540[0x690 - 0x540];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};

void hknpWorld::attachBodies(hknpBodyId targetBodyId, const hknpBodyId* bodyIds, int numIds, UpdateMassPropertiesMode updateMassProperties)
{
    hknpWriteAccessScope accessScope(&m_threadSafetyCheck);
    checkReadAccess();

    const hknpBody& targetBody = getBody(targetBodyId);
    hknpMotionId targetMotionId = targetBody.m_motionId;
    bool rebuildMassProperties = (updateMassProperties != KEEP_MASS_PROPERTIES) && !(targetBody.m_flags & 5);

    for (int i = 0; i < numIds; i++)
    {
        hknpBodyId bodyId = bodyIds[i];
        hknpBody& body = accessBody(bodyId);
        if (body.m_motionId.m_serialAndIndex == targetBody.m_motionId.m_serialAndIndex)
        {
            continue;
        }

        m_bodyAttachedSignal.fire(this, bodyId, targetBodyId);

        bool activate = false;
        if (!body.testFlags(9))
        {
            activateBody(bodyId);
            activate = true;
        }
        if (!targetBody.testFlags(9))
        {
            activateBody(targetBodyId);
            activate = true;
        }
        if (activate)
        {
            m_deactivationManager->activateMarkedIslands(true);
        }

        hkUint32 isActive = body.m_indexIntoActiveListOrDeactivatedIslandId + 1;
        if (body.m_motionId.m_serialAndIndex != 0)
        {
            if (isActive)
            {
                unregisterBodyAtActiveList(&body);
            }
            removeBodyFromMotion(&body);
        }
        addBodyToMotion(bodyId, targetMotionId, 0);
        if (isActive)
        {
            registerBodyAtActiveList(bodyId, targetMotionId);
            rebuildBodyCollisionCaches(bodyId);
        }

        if (!rebuildMassProperties)
        {
            body.updateComCenteredBoundingRadius(getMotion(body.m_motionId));
        }

        m_bodyChangedSignal.fire(this, bodyId);
    }

    const hknpMotion& targetMotion = getMotion(targetBody.m_motionId);
    if (m_collisionCacheManager->m_forcedNewBodyPairs.getSize())
    {
        hkInplaceArray<hknpBodyId, 128> attachedBodies;
        hknpBodyId firstBodyId = targetMotion.m_firstAttachedBodyId;
        hknpBodyId attachedBodyId = firstBodyId;
        do
        {
            attachedBodies.pushBack(attachedBodyId);
            attachedBodyId = m_bodies[attachedBodyId.value()].m_nextAttachedBodyId;
        } while (attachedBodyId != firstBodyId);

        for (int i = m_collisionCacheManager->m_forcedNewBodyPairs.getSize() - 1; i >= 0; i--)
        {
            const hknpBodyIdPair& pair = m_collisionCacheManager->m_forcedNewBodyPairs[i];
            if (attachedBodies.indexOf(pair.m_bodyA) != -1 && attachedBodies.indexOf(pair.m_bodyB) != -1)
            {
                hkArray<hknpBodyIdPair>& pairs = m_collisionCacheManager->m_forcedNewBodyPairs;
                pairs.popBack();
                if (pairs.getSize() != i)
                {
                    hkMemUtil::memCpyOneAligned<sizeof(hknpBodyIdPair), __alignof(hknpBodyIdPair)>(&pairs[i], &pairs[pairs.getSize()]);
                }
            }
        }
    }

    if (rebuildMassProperties)
    {
        rebuildMotionMassProperties(targetMotionId, REBUILD_DELAYED);
    }
    m_bodyChangedSignal.fire(this, targetBodyId);
}
}   // namespace f4m_1414beea0
#pragma pop_macro("HK_MASKTOCMP_F")
