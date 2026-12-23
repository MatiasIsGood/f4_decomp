// src/f4staging/f4blk_1414b0000_d_f4_mhkmasktocmpfdat142ea18f0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142ea18f0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"

// @f4 0x1414bdbd0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_1414bdbd0 {
#define HK_MASKTOCMP_F DAT_142ea18f0

extern "C" {
    extern const hkQuadFloat32 DAT_143828570;
    extern const hkQuadFloat32 DAT_142dc0030;
}

static __forceinline hkUint8 lowByte(hkUint32 value)
{
    union { hkUint32 m_all; hkUint8 m_bytes[4]; } v;
    v.m_all = value;
    return v.m_bytes[0];
}

class hkMonitorStream
{
public:
    struct Command
    {
        const char* m_commandAndMonitor;
    };

    struct TimerCommand : public Command
    {
        hkUint32 m_time0;
        hkUint32 m_time1;
        __forceinline void setTime() { m_time0 = static_cast<hkUint32>(__rdtsc()); }
    };

    struct TimerBeginListCommand : public TimerCommand
    {
        const char* m_nameOfFirstSplit;
    };

    static __forceinline hkMonitorStream& getInstance();

    __forceinline hkBool memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* p) { m_end = p; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

__forceinline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

static __forceinline void monitorBeginList(const char* listName, const char* firstSplit)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerBeginListCommand* h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(stream.getEnd());
        h->m_commandAndMonitor = listName;
        h->m_nameOfFirstSplit = firstSplit;
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

static __forceinline void monitorSplitList(const char* splitName)
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = splitName;
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

static __forceinline void monitorEndList()
{
    hkMonitorStream& stream = hkMonitorStream::getInstance();
    if (stream.memoryAvailable())
    {
        hkMonitorStream::TimerCommand* h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
        h->m_commandAndMonitor = "lt";
        h->setTime();
        stream.setEnd(reinterpret_cast<char*>(h + 1));
    }
}

struct hknpBodyIdBaseDiscriminant {};
struct hknpBodyId : public hkHandle<hkUint32, 2147483647, hknpBodyIdBaseDiscriminant>
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : hkHandle<hkUint32, 2147483647, hknpBodyIdBaseDiscriminant>(v) {}
    __forceinline int getIndex() const { return static_cast<int>(m_value); }
};

struct hknpMotionIdBaseDiscriminant {};
struct hknpMotionId : public hkHandle<hkUint32, 2147483647, hknpMotionIdBaseDiscriminant>
{
    __forceinline hknpMotionId() {}
    __forceinline explicit hknpMotionId(hkUint32 v) : hkHandle<hkUint32, 2147483647, hknpMotionIdBaseDiscriminant>(v) {}
    __forceinline int getIndex() const { return static_cast<int>(m_value); }
};

struct hknpIslandIdDiscriminant {};
typedef hkHandle<hkUint16, 65535, hknpIslandIdDiscriminant> hknpIslandId;

class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();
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

template <> class hknpThreadSafetyCheck::Accessor<1>
{
public:
    __forceinline Accessor(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireWriteAccess(); }
    __forceinline ~Accessor() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};

class hknpShape : public hkReferencedObject
{
public:
    virtual void vslot04();
    virtual void vslot05();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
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
        IS_TRIGGER = 1 << 4,
        IS_ADDED_TO_WORLD = 1 << 10
    };

    hkTransformf m_transform;                                // 0x00
    hkUint32 m_flags;                                        // 0x40
    hkUint32 m_collisionFilterInfo;                          // 0x44
    const hknpShape* m_shape;                                // 0x48
    hkAabb16 m_aabb;                                         // 0x50
    hknpBodyId m_id;                                         // 0x60
    hknpBodyId m_nextAttachedBodyId;                         // 0x64
    hknpMotionId m_motionId;                                 // 0x68
    hkUint32 m_broadPhaseId;                                 // 0x6c
    hkUint16 m_materialId;                                   // 0x70
    hkUint8 m_qualityId;                                     // 0x72
    hkUint8 m_timAngle;                                      // 0x73
    hkUint16 m_maxTimDistance;                               // 0x74
    hkUint16 m_maxContactDistance;                           // 0x76
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;     // 0x78
    hkUint16 m_radiusOfComCenteredBoundingSphere;            // 0x7c
    hkUint8 m_spuFlags;                                      // 0x7e
    hkUint8 m_shapeSizeDiv16;                                // 0x7f
    hkUint64 m_motionToBodyRotation;                         // 0x80
    hkUint64 m_userData;                                     // 0x88
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;                  // 0x00
    hkVector4f m_orientation;                                // 0x10
    hkUint16 m_inverseInertia[4];                            // 0x20
    hknpBodyId m_firstAttachedBodyId;                        // 0x28
    hkUint32 m_solverId;                                     // 0x2c
    hkUint8 m_rest[0x80 - 0x30];                             // 0x30
};

class hknpBodyQuality
{
public:
    hkUint8 m_pad[16];
};

class hknpBodyQualityLibrary : public hkReferencedObject
{
public:
    hkUint64 m_qualityModifiedSignal;                        // 0x10
    hkUint64 m_pad18;                                        // 0x18
    hknpBodyQuality m_qualities[32];                         // 0x20
};

class hkIntSpaceUtil
{
public:
    hkVector4f m_bitOffsetLow;                               // 0x00
    hkVector4f m_bitOffsetHigh;                              // 0x10
    hkVector4f m_bitScale;                                   // 0x20
    hkVector4f m_bitScaleInv;                                // 0x30
    hkAabb m_aabb;                                           // 0x40

    __forceinline void convertAabb(const hkAabb& aabbF, hkAabb16& aabbOut) const
    {
        hkVector4f zero; zero.setZero();
        hkVector4f maxVal; maxVal.m_quad = DAT_142dc0030;
        hkVector4f scale = m_bitScale;
        hkVector4f mi; mi.setAdd(aabbF.m_min, m_bitOffsetLow); mi.mul(scale);
        mi.setMax(zero, mi); mi.setMin(maxVal, mi);
        hkVector4f ma; ma.setAdd(m_bitOffsetHigh, aabbF.m_max); ma.mul(scale);
        ma.setMax(zero, ma); ma.setMin(maxVal, ma);
        hkIntVector mii; mii.setConvertF32toS32(mi);
        hkIntVector mai; mai.setConvertF32toS32(ma);
        hkIntVector c; c.setConvertU32ToU16(mii, mai);
        c.store<4>(reinterpret_cast<hkUint32*>(&aabbOut));
    }
};

class hknpCollisionFilter;

struct hknpQueryFilterData
{
    hkUint16 m_materialId;
    hkUint16 m_pad02;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

class hknpBroadPhase
{
public:
    struct __declspec(align(16)) AabbQuery
    {
        hkAabb16 m_aabb16;                                   // 0x00
        const hknpCollisionFilter* m_collisionFilter;        // 0x10
        hknpQueryFilterData m_filterData;                    // 0x18
        const hknpBody* m_bodies;                            // 0x28

        __forceinline AabbQuery()
        {
            m_filterData.m_collisionFilterInfo = 0;
            m_filterData.m_materialId = 0xffff;
            m_filterData.m_userData = 0;
            m_collisionFilter = 0;
            m_bodies = 0;
        }
    };

    virtual ~hknpBroadPhase();                                                                           // 0x00
    virtual void addBodies(const hknpBodyId* bodyIds, int numBodies, const hknpBody* bodies);            // 0x08
    virtual void vslot02();                                                                              // 0x10
    virtual void vslot03();                                                                              // 0x18
    virtual void vslot04();                                                                              // 0x20
    virtual void vslot05();                                                                              // 0x28
    virtual void vslot06();                                                                              // 0x30
    virtual void vslot07();                                                                              // 0x38
    virtual void vslot08();                                                                              // 0x40
    virtual void vslot09();                                                                              // 0x48
    virtual void queryAabb(const AabbQuery& query, hkArray<hknpBodyId>& bodyIdsOut) const;               // 0x50
};

class hknpModifierManager
{
public:
    hkUint8 m_pad000[0x5e8];
    const hknpCollisionFilter* m_collisionFilter;            // 0x5e8
};

class hknpDeactivatedIsland
{
public:
    hkUint8 m_pad00[0x50];
    hknpIslandId m_islandId;                                 // 0x50
    hknpIslandId m_nextConnectedIslandId;                    // 0x52
    hknpIslandId m_headConnectedIslandId;                    // 0x54
    hkUint16 m_garbageIndex;                                 // 0x56
    hkBool m_useExclusiveCacheRanges;                        // 0x58
    hkBool m_isMarkedForActivation;                          // 0x59
};

struct hknpDeactivationState
{
    hkUint32 m_referencePosition;                            // 0x00
    hkUint32 m_referenceOrientation;                         // 0x04
    hkInt16 m_accumVelocityDiff;                             // 0x08
    hkUint8 m_frameCounter;                                  // 0x0a
    hkUint8 m_numDeactivationChecks;                         // 0x0b
    hkUint8 m_velocityScaleSquared[2];                       // 0x0c
    hkUint16 m_pad0e;                                        // 0x0e
};

class hknpWorld;

class hknpDeactivationManager
{
public:
    enum AddInactiveBodyResult
    {
        ADDED_AS_ACTIVE = 0,
        ADDED_AS_INACTIVE = 1,
        ALREADY_IN_ISLAND = 2
    };

    hknpWorld* m_world;                                      // 0x00
    hkArray<hknpDeactivationState> m_deactivationStates;     // 0x08
    hkArray<hknpDeactivatedIsland*> m_deactivatedIslands;    // 0x18
    hkArray<hknpIslandId> m_freeIslandIds;                   // 0x28
    hkUint8 m_bodyLinks[16];                                 // 0x38
    hkArray<hknpBodyId> m_bodiesMarkedForDeactivation;       // 0x48
    hkArray<hknpIslandId> m_islandsMarkedForActivation;      // 0x58

    void activateMarkedIslands(bool updateBodyFlags);
    AddInactiveBodyResult addInactiveBody(hknpBodyId bodyId);
};

class hknpMotionManager
{
public:
    void* m_bodyManager;                                     // 0x00
    hkArray<hknpMotion> m_motions;                           // 0x08
    hkUint8 m_pad18[0x48 - 0x18];                            // 0x18

    void addActiveMotion(hknpMotion& motion, hknpMotionId motionId);
};

class hknpBodyManager
{
    friend class hknpWorld;
public:
    enum ScheduledBodyFlagsEnum
    {
        SCHEDULED_ADD_ACTIVE = 1,
        SCHEDULED_ADD_INACTIVE = 4,
        SCHEDULED_STATIC_ADDED = 0x20
    };

    struct ScheduledBodyChange
    {
        hknpBodyId m_bodyId;
        hkFlags<ScheduledBodyFlagsEnum, hkUint16> m_scheduledBodyFlags;
        hkUint32 m_pendingAddIndex;

        void clear();
    };

    __forceinline void setScheduledBodyFlags(hknpBodyId bodyId, hkFlags<ScheduledBodyFlagsEnum, hkUint16> flags)
    {
        hkUint32& changeIdx = m_scheduledBodyChangeIndices[bodyId.getIndex()];
        ScheduledBodyChange* change;
        if (changeIdx != 0x7fffffff)
        {
            change = &m_scheduledBodyChanges[changeIdx];
        }
        else
        {
            changeIdx = m_scheduledBodyChanges.getSize();
            change = &m_scheduledBodyChanges.expandOne();
            change->clear();
            change->m_bodyId = bodyId;
        }
        change->m_scheduledBodyFlags.orWith(flags.get());
    }

    hknpWorld* m_world;                                      // 0x00
    hknpMotionManager* m_motionManager;                      // 0x08
    hkArray<hknpBody> m_bodies;                              // 0x10 (world +0x20)
    hkBool m_bodyBufferIsUserOwned;                          // 0x20
    hknpBodyId m_firstFreeBodyId;                            // 0x24
    hkArray<hkAabb16> m_previousAabbs;                       // 0x28 (world +0x38)
    hkUint8 m_pad38[0x88 - 0x38];                            // 0x38
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;     // 0x88 (world +0x98)
    hkArray<hkUint32> m_scheduledBodyChangeIndices;          // 0x98 (world +0xa8)
    hkArray<hknpBodyId> m_bodiesToAddAsActive;               // 0xa8
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;             // 0xb8

protected:
    void appendToPendingAddList(const hknpBodyId* ids, int numIds, hkFlags<ScheduledBodyFlagsEnum, hkUint16> flags);
    void addBodyGroupToActiveGroup(hknpBodyId bodyId);
};

template <typename P0, typename P1>
class hkSignal2
{
public:
    hkUlong m_handlers;

    __forceinline bool hasHandlers() const { return (m_handlers & ~hkUlong(3)) != 0; }
    void fire(P0 p0, P1 p1);
};

struct hknpWorldSignals
{
    hkUint8 m_pad00[0x28];
    hkSignal2<hknpWorld*, hknpBodyId> m_bodyAdded;           // 0x28 (world +0x4d8)
    hkUint8 m_pad30[0xe8 - 0x30];
};

struct hknpMotionUtil
{
    static void calcSweptBodyAabb(
        hknpBody* body,
        const hknpMotion& motion,
        const hknpBodyQuality& quality,
        const hkSimdFloat32& collisionTolerance,
        const hknpSolverInfo& solverInfo,
        hkIntSpaceUtil& intSpaceUtil);
};

namespace hknpBSBroadPhaseConfigUtil
{
    hkUint8 getBroadphaseLayerAsActive(const hknpBody& body);
}

class hknpWorld : public hkReferencedObject
{
public:
    enum AdditionMode
    {
        ADD_BODY_DO_NOT_ADD = 0,
        ADD_BODY_NOW = 1,
        ADD_BODY_DELAYED = 2
    };

    enum AdditionFlagsEnum
    {
        ADD_INACTIVE = 1
    };

    hknpBodyManager m_bodyManager;                           // 0x010
    hknpMotionManager m_motionManager;                       // 0x0d8
    hkUint8 m_pad120[0x150 - 0x120];                         // 0x120
    hknpModifierManager* m_modifierManager;                  // 0x150
    hkUint8 m_pad158[0x178 - 0x158];                         // 0x158
    hknpBroadPhase* m_broadPhase;                            // 0x178
    hkIntSpaceUtil m_intSpaceUtil;                           // 0x180
    hkSimdFloat32 m_collisionTolerance;                      // 0x1e0
    hkUint8 m_pad1f0[0x330 - 0x1f0];                         // 0x1f0
    hknpSolverInfo m_solverInfo;                             // 0x330
    hkUint8 m_pad470[0x498 - 0x470];                         // 0x470
    hkBool m_deactivationEnabled;                            // 0x498
    hknpDeactivationManager* m_deactivationManager;          // 0x4a0
    hkBool m_deleteCachesOnDeactivation;                     // 0x4a8
    hknpWorldSignals m_signals;                              // 0x4b0
    hkUint8 m_pad598[0x5d8 - 0x598];                         // 0x598
    hknpBodyQualityLibrary* m_qualityLibrary;                // 0x5d8
    hkUint8 m_pad5e0[0x690 - 0x5e0];                         // 0x5e0
    hknpThreadSafetyCheck m_threadSafetyCheck;               // 0x690

    __forceinline hknpBodyManager& getBodyManager()
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_bodyManager;
    }

    __forceinline const hknpBodyQualityLibrary* getBodyQualityLibrary() const
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_qualityLibrary;
    }

    __forceinline const hknpCollisionFilter* getCollisionFilter() const
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_modifierManager->m_collisionFilter;
    }

    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        hknpThreadSafetyCheck::Accessor<0> lock(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.getIndex()];
    }

    __forceinline hknpBody& getBodyWritable(hknpBodyId id)
    {
        hknpThreadSafetyCheck::Accessor<1> lock(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[id.getIndex()];
    }

    __forceinline hknpMotion& getMotionWritable(const hknpBody& body)
    {
        hknpThreadSafetyCheck::Accessor<1> lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[body.m_motionId.getIndex()];
    }

    __forceinline hknpMotion& getMotionWritable(hknpMotionId id)
    {
        hknpThreadSafetyCheck::Accessor<1> lock(m_threadSafetyCheck);
        return m_motionManager.m_motions[id.getIndex()];
    }

    void activateBodies(const hkArrayBase<hknpBodyId>& bodyIds, hkUint8 layer);
    void invalidateInactiveCachesForBodies(const hkArrayBase<hknpBodyId>& bodyIds);

    void addBodies(const hknpBodyId* ids, int numIds, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, hkUint8> additionFlags);

protected:
    void registerBodyAtActiveList(hknpBodyId bodyId, hknpMotionId motionId);
};

void hknpWorld::addBodies(const hknpBodyId* ids, int numIds, AdditionMode additionMode, hkFlags<AdditionFlagsEnum, hkUint8> additionFlags)
{
    hknpThreadSafetyCheck::Accessor<1> writeLock(m_threadSafetyCheck);
    getBodyManager();
    hknpMotionManager& mm = m_motionManager;

    if (numIds <= 0 || additionMode == ADD_BODY_DO_NOT_ADD)
    {
        return;
    }

    if (!m_deactivationEnabled)
    {
        additionFlags.andWith(static_cast<hkUint8>(~ADD_INACTIVE));
    }

    if (additionMode == ADD_BODY_DELAYED)
    {
        if (additionFlags.anyIsSet(ADD_INACTIVE))
        {
            m_bodyManager.appendToPendingAddList(ids, numIds, hknpBodyManager::SCHEDULED_ADD_INACTIVE);
        }
        else
        {
            m_bodyManager.appendToPendingAddList(ids, numIds, hknpBodyManager::SCHEDULED_ADD_ACTIVE);
        }
        return;
    }

    monitorBeginList("LtAddBodies", "StSetup");

    for (int i = 0; i < numIds; ++i)
    {
        hknpBodyId id = ids[i];
        hknpBody* __restrict bodyPtr = &m_bodyManager.m_bodies[id.getIndex()];
        hknpBody& body = *bodyPtr;
        const hknpBodyQualityLibrary* qualityLib = getBodyQualityLibrary();
        hkUint32 flags = body.m_flags;
        const hknpBodyQuality& quality = qualityLib->m_qualities[body.m_qualityId];

        if (flags & hknpBody::IS_DYNAMIC)
        {
            if (!lowByte(flags & (hknpBody::IS_STATIC | hknpBody::IS_ACTIVE)) && body.m_indexIntoActiveListOrDeactivatedIslandId != 0x7fffffff)
            {
                hknpDeactivationManager* dm = m_deactivationManager;
                hknpDeactivatedIsland* island = dm->m_deactivatedIslands[static_cast<hkUint16>(body.m_indexIntoActiveListOrDeactivatedIslandId)];
                hknpIslandId curId = island->m_headConnectedIslandId;
                do
                {
                    hknpDeactivatedIsland* cur = dm->m_deactivatedIslands[curId.value()];
                    if (!cur->m_isMarkedForActivation)
                    {
                        cur->m_isMarkedForActivation = true;
                        dm->m_islandsMarkedForActivation.pushBack(curId);
                    }
                    curId = cur->m_nextConnectedIslandId;
                } while (curId.value() != 0xffff);
                m_deactivationManager->activateMarkedIslands(true);
            }

            flags |= hknpBody::IS_ADDED_TO_WORLD;
            body.m_flags = flags;
            if (!additionFlags.anyIsSet(ADD_INACTIVE))
            {
                registerBodyAtActiveList(id, body.m_motionId);
            }
            else
            {
                body.m_flags = flags & ~hknpBody::IS_ACTIVE;
            }

            hknpMotion& motion = getMotionWritable(body);
            hknpMotionUtil::calcSweptBodyAabb(&body, motion, quality, m_collisionTolerance, m_solverInfo, m_intSpaceUtil);
        }
        else
        {
            m_bodyManager.setScheduledBodyFlags(id, hknpBodyManager::SCHEDULED_STATIC_ADDED);

            hkAabb aabb;
            body.m_shape->calcAabb(body.m_transform, aabb);
            hkSimdFloat32 halfTol;
            halfTol.m_real = _mm_mul_ps(m_collisionTolerance.m_real, DAT_143828570);
            aabb.expandBy(halfTol);
            m_intSpaceUtil.convertAabb(aabb, body.m_aabb);

            hkInplaceArray<hknpBodyId, 512> bodyIds;
            hknpBroadPhase::AabbQuery query;
            hkVector4f aabbVec; aabbVec.load<4>(reinterpret_cast<const hkReal*>(&body.m_aabb));
            hkIntVector packedAabb; packedAabb.m_quad = _mm_castps_si128(aabbVec.m_quad);
            packedAabb.store<4>(reinterpret_cast<hkUint32*>(&query.m_aabb16));
            query.m_collisionFilter = getCollisionFilter();
            query.m_filterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
            query.m_bodies = m_bodyManager.m_bodies.begin();
            m_broadPhase->queryAabb(query, bodyIds);

            if (!additionFlags.anyIsSet(ADD_INACTIVE) || (body.m_flags & hknpBody::IS_TRIGGER))
            {
                hkUint8 layer = hknpBSBroadPhaseConfigUtil::getBroadphaseLayerAsActive(body);
                activateBodies(bodyIds, layer);
            }
            invalidateInactiveCachesForBodies(bodyIds);
        }

        hkAabb16& prevAabb = m_bodyManager.m_previousAabbs[id.getIndex()];
        prevAabb.m_min[1] = 0xffff;
        prevAabb.m_min[2] = 0xffff;
        prevAabb.m_max[0] = 0;
        prevAabb.m_min[0] = 0xffff;
        prevAabb.m_key = 0;
        prevAabb.m_max[1] = 0;
        prevAabb.m_max[2] = 0;
        prevAabb.m_key1 = 0;
    }

    monitorSplitList("StAddToBroadPhase");

    if (!additionFlags.anyIsSet(ADD_INACTIVE))
    {
        m_broadPhase->addBodies(ids, numIds, m_bodyManager.m_bodies.begin());
    }
    else
    {
        hkArray<hknpBodyId, hkContainerTempAllocator> bodiesToAddToBroadphase;
        for (int i = 0; i < numIds; ++i)
        {
            const hknpBody& body = getBody(ids[i]);
            if (body.m_flags & hknpBody::IS_DYNAMIC)
            {
                hknpDeactivationManager::AddInactiveBodyResult res = m_deactivationManager->addInactiveBody(ids[i]);
                if (res == hknpDeactivationManager::ADDED_AS_ACTIVE)
                {
                    hknpDeactivationState& state = m_deactivationManager->m_deactivationStates[body.m_motionId.getIndex()];
                    state.m_frameCounter = static_cast<hkUint8>(ids[i].value() & 3);
                    if (state.m_numDeactivationChecks != 0xff)
                    {
                        state.m_numDeactivationChecks = 0;
                    }
                    hknpMotion& motion = getMotionWritable(body.m_motionId);
                    if (motion.m_solverId == 0x7fffffff)
                    {
                        mm.addActiveMotion(motion, body.m_motionId);
                    }
                    m_bodyManager.addBodyGroupToActiveGroup(ids[i]);
                }
                else if (res == hknpDeactivationManager::ALREADY_IN_ISLAND)
                {
                    continue;
                }
            }

            hknpBodyId curId = ids[i];
            bodiesToAddToBroadphase.clear();
            do
            {
                hknpBody& curBody = getBodyWritable(curId);
                bodiesToAddToBroadphase.pushBack(curBody.m_id);
                curId = curBody.m_nextAttachedBodyId;
            } while (curId.value() != 0x7fffffff && curId != ids[i]);

            m_broadPhase->addBodies(bodiesToAddToBroadphase.begin(), bodiesToAddToBroadphase.getSize(), m_bodyManager.m_bodies.begin());
        }
    }

    monitorSplitList("StFireCallbacks");

    if (m_signals.m_bodyAdded.hasHandlers())
    {
        for (int i = 0; i < numIds; ++i)
        {
            const hknpBodyId id = ids[i];
            m_signals.m_bodyAdded.fire(this, id);
        }
    }

    getBodyManager();
    monitorEndList();
}
}   // namespace f4m_1414bdbd0
#pragma pop_macro("HK_MASKTOCMP_F")
