// src/f4staging/f4blk_141780000_9_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkAabb16.h"
#include "hknpSolverInfo.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x1417896a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1417896a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream *> DAT_145b02f18;
extern const char DAT_142c630d0[];
class hkMonitorStream {
  public:
    struct Command {
        const char *m_command;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    hkPadSpu<char *> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
    static hkMonitorStream &getInstance() { return *DAT_145b02f18.getData(); }
    void timer(const char *label) {
        if (m_end < m_capacityMinus16) {
            TimerCommand *command = reinterpret_cast<TimerCommand *>(m_end.val());
            command->m_command = label;
            command->m_time0 = static_cast<unsigned>(__rdtsc());
            m_end = reinterpret_cast<char *>(command + 1);
        }
    }
};

class hknpMotion {
  public:
    hkVector4f m_centerOfMassAndMassFactor;
    char m_inertiaAndSolverData[47];
    unsigned char m_spaceSplitterWeight;
    hkVector4f m_velocities[4];
};
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpThreadSafetyCheck {
  public:
    void acquireReadAccess();
    void releaseReadAccess();
};
struct hknpMotionId : hkHandle<unsigned, 0x7fffffff, struct hknpMotionIdDiscriminant> {};
struct hknpBodyQualityId : hkHandle<hkUint8, 255, struct hknpBodyQualityIdBaseDiscriminant> {};
class hknpBody {
  public:
    hkTransformf m_transform;
    enum Flags { STATIC = 1, DYNAMIC = 2, KEYFRAMED = 4, ACTIVE = 8, REBUILD_COLLISION_CACHES = 0x400 };
    hkFlags<Flags, unsigned> m_flags;
    unsigned m_collisionFilterInfo;
    const class hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    hknpMotionId m_motionId;
    unsigned m_broadPhaseId;
    unsigned short m_materialId;
    hknpBodyQualityId m_qualityId;
    hkUint8 m_timAngle;
    unsigned short m_maxTimDistance, m_maxContactDistance;
    unsigned m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    unsigned char m_spuFlags, m_shapeSizeDiv16;
    hkHalf m_motionToBodyRotation[4];
    hkUlong m_userData;
};

class hknpWorld;
struct hknpBodyManager {
    struct ScheduledBodyChange {
        hknpBodyId m_bodyId;
        unsigned short m_scheduledBodyFlags;
        int m_pendingAddIndex;
        void clear();
    };
    hknpWorld *m_world;
    class hknpMotionManager *m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    struct PropertyBuffer;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, PropertyBuffer *> m_propertyMap;
    unsigned m_numAllocatedBodies, m_numMarkedBodies;
    int m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<hkUint8> m_bodyIdToCellIndexMap;
    hkArray<ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive, m_bodiesToAddAsInactive;
    __forceinline ScheduledBodyChange &schedule(hknpBodyId id) {
        unsigned &index = m_scheduledBodyChangeIndices[int(id.value())];
        if (index != 0x7fffffff)
            return m_scheduledBodyChanges[index];
        index = m_scheduledBodyChanges.getSize();
        ScheduledBodyChange &change = m_scheduledBodyChanges.expandOne();
        change.clear();
        change.m_bodyId = id;
        return change;
    }
};

class hkIntSpaceUtil {
  public:
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;
    void set(const hkAabb &);
};
class hknpShape : public hkReferencedObject {
  public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf &, hkAabb &) const;
};
class hknpBroadPhase {
  public:
    virtual void destroy();
    virtual void addBodies();
    virtual void removeBodies();
    virtual void updateBodies();
    virtual void markAllBodiesDirty(const hknpBody *, int);
};
class hknpBodyQuality {
  public:
    int m_priority;
    enum FlagsEnum {};
    hkFlags<FlagsEnum, hkUint32> m_supportedFlags, m_requestedFlags;
    float m_contactCachingRelativeMovementThreshold;
};
struct hknpBodyQualityLibrary {
    char m_refAndSettings[32];
    hknpBodyQuality m_qualities[32];
};
static_assert(sizeof(hknpBodyManager) == 0xc8, "body manager layout");
static_assert(sizeof(hknpBody) == 0x90, "body stride");
struct ReadAccess {
    hknpThreadSafetyCheck &check;
    ReadAccess(hknpThreadSafetyCheck &c) : check(c) { check.acquireReadAccess(); }
    ~ReadAccess() { check.releaseReadAccess(); }
};
class hknpMotionManager {
  public:
    hknpBodyManager *m_bodyManager;
    hkArray<hknpMotion> m_motions;
    char m_allocationState[20];
    unsigned m_peakMotionIndex;
    char m_gridAndLock[24];
};
class hknpWorld : public hkReferencedObject {
  public:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    char m_constraintAndSimulation[0x178 - 0x120];
    hknpBroadPhase *m_broadPhase;
    hkIntSpaceUtil m_intSpaceUtil;
    hkSimdFloat32 m_collisionTolerance;
    char m_simulationSettings[0x330 - 0x1f0];
    hknpSolverInfo m_solverInfo;
    char m_signals[0x5d8 - 0x470];
    hknpBodyQualityLibrary *m_qualityLibrary;
    char m_worldSystems[0x690 - 0x5e0];
    hknpThreadSafetyCheck m_threadSafetyCheck;
};
class hknpMotionUtil {
  public:
    static void calcSweptBodyAabb(hknpBody *, const hknpMotion &, const hknpBodyQuality &, const hkSimdFloat32 &,
                                  const hknpSolverInfo &, hkIntSpaceUtil &);
};

extern const __m128 DAT_142dc0030;

static inline void copyBounds(hkAabb16 &dst, const hkAabb16 &src) {
    const __m128 bounds = _mm_load_ps(reinterpret_cast<const float *>(&src));
    _mm_store_si128(reinterpret_cast<__m128i *>(&dst), _mm_castps_si128(bounds));
}
static inline bool touchesBorder(const hkAabb16 &box) {
    for (int axis = 0; axis < 3; ++axis)
        if (!box.m_min[axis] || box.m_max[axis] == 0x7fff)
            return true;
    return false;
}
static inline unsigned short clampCoordinate(int value) {
    return static_cast<unsigned short>(value < 0 ? 0 : value > 0x7fff ? 0x7fff : value);
}
static inline void shiftBounds(hkAabb16 &box, const int *shift) {
    for (int i = 0; i < 3; ++i) {
        box.m_min[i] = clampCoordinate(box.m_min[i] + shift[i]);
        box.m_max[i] = clampCoordinate(box.m_max[i] + shift[i]);
    }
}
struct BodyIterator {
    const hknpBodyManager &manager;
    int index;
    BodyIterator(const hknpBodyManager &owner) : manager(owner), index(0) { next(); }
    void next() {
        while (++index <= manager.m_peakBodyIndex)
            if (manager.m_bodies[index].m_flags.get() & (hknpBody::STATIC | hknpBody::DYNAMIC))
                return;
        index = -1;
    }
};

class hknpWorldShiftUtil {
  public:
    static void shiftBroadPhase(hknpWorld *, const hkVector4f &, hkVector4f &, hkArray<hknpBodyId> *);
};
// src: PC_PDB_2019 0x1417896a0
void hknpWorldShiftUtil::shiftBroadPhase(hknpWorld *world, const hkVector4f &requestedCenter,
                                         hkVector4f &effectiveCenter,
                                         hkArray<hknpBodyId> *bodiesOutsideTheBroadPhase) {
    hkMonitorStream::getInstance().timer("TtShiftBroadPhase");
    hkIntSpaceUtil &space = world->m_intSpaceUtil;
    hkVector4f center, delta;
    space.m_aabb.getCenter(center);
    delta.setSub(center, requestedCenter);
    int shift[3];
    for (int axis = 0; axis < 3; ++axis) {
        shift[axis] = int(delta(axis) * space.m_bitScale(axis));
        effectiveCenter(axis) = center(axis) - float(shift[axis]) * space.m_bitScaleInv(axis);
    }
    effectiveCenter(3) = 0;
    {
        hkAabb newBox;
        hkVector4f extent;
        space.m_aabb.getHalfExtents(extent);
        newBox.m_min.setSub(effectiveCenter, extent);
        newBox.m_max.setAdd(effectiveCenter, extent);
        space.set(newBox);
    }
    hknpBodyManager &manager = world->m_bodyManager;
    hknpBody *bodies = manager.m_bodies.begin();
    for (BodyIterator it(manager); it.index != -1; it.next()) {
        hknpBody &body = bodies[unsigned(it.index)];
        if (body.m_broadPhaseId + 1 == 0)
            continue;
        __declspec(align(16)) hkAabb16 bounds;
        copyBounds(bounds, body.m_aabb);
        if (!touchesBorder(bounds)) {
            shiftBounds(bounds, shift);
        } else if (body.m_flags.get() & hknpBody::DYNAMIC) {
            const hknpBodyQualityLibrary *quality;
            {
                ReadAccess access(world->m_threadSafetyCheck);
                quality = world->m_qualityLibrary;
            }
            unsigned qualityId = body.m_qualityId.value();
            hknpMotionId motionId = body.m_motionId;
            const hknpMotion *motion;
            {
                ReadAccess access(world->m_threadSafetyCheck);
                motion = &world->m_motionManager.m_motions[int(motionId.value())];
            }
            hknpMotionUtil::calcSweptBodyAabb(&body, *motion, quality->m_qualities[qualityId],
                                              world->m_collisionTolerance, world->m_solverInfo, space);
            copyBounds(bounds, body.m_aabb);
        } else {
            hkAabb floatBox;
            body.m_shape->calcAabb(body.m_transform, floatBox);
            hkSimdFloat32 tolerance =
                world->m_collisionTolerance * hkSimdFloat32::getConstant<HK_QUADREAL_INV_2>();
            floatBox.setExpandBy(floatBox, tolerance);
            hkVector4f low, high;
            low.setAdd(space.m_bitOffsetLow, floatBox.m_min);
            high.setAdd(space.m_bitOffsetHigh, floatBox.m_max);
            low.mul(space.m_bitScale);
            high.mul(space.m_bitScale);
            hkVector4f zero, limit;
            zero.setZero();
            limit.m_quad = DAT_142dc0030;
            low.setMax(zero, low);
            low.setMin(limit, low);
            high.setMax(zero, high);
            high.setMin(limit, high);
            hkIntVector lo, hi, packed;
            lo.setConvertF32toS32(low);
            hi.setConvertF32toS32(high);
            packed.setConvertU32ToU16(lo, hi);
            _mm_store_si128(reinterpret_cast<__m128i *>(&body.m_aabb), packed.m_quad);
            _mm_store_si128(reinterpret_cast<__m128i *>(&bounds), packed.m_quad);
        }
        hkAabb16 &previous = manager.m_previousAabbs[int(body.m_id.value())];
        if (previous.m_max[0] > previous.m_min[0] && previous.m_max[1] > previous.m_min[1] &&
            previous.m_max[2] > previous.m_min[2]) {
            if ((body.m_flags.get() & hknpBody::STATIC) && touchesBorder(previous))
                manager.schedule(body.m_id).m_scheduledBodyFlags |= 0x20;
            shiftBounds(previous, shift);
        }
        if (bodiesOutsideTheBroadPhase) {
            for (int i = 0; i < 3; ++i) {
                if (bounds.m_min[i] == bounds.m_max[i] && (!bounds.m_min[i] || bounds.m_min[i] == 0x7fff)) {
                    bodiesOutsideTheBroadPhase->pushBack(body.m_id);
                    break;
                }
            }
        }
        _mm_store_si128(reinterpret_cast<__m128i *>(&body.m_aabb),
                        _mm_load_si128(reinterpret_cast<const __m128i *>(&bounds)));
    }
    world->m_broadPhase->markAllBodiesDirty(manager.m_bodies.begin(), 1);
    hkMonitorStream::getInstance().timer(DAT_142c630d0);
}
}   // namespace f4m_1417896a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
