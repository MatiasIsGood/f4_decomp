// src/f4staging/f4blk_141dd0000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include <new>

// @f4 0x141dd8350
namespace f4m_141dd8350 {
typedef unsigned int hknpCollisionFlags;
typedef unsigned char hknpBodyQualityId;
typedef unsigned short hknpMaterialId;
typedef unsigned short hknpMotionPropertiesId;
typedef hkHandle<unsigned int, 2147483647, struct hknpBodyIdBaseDiscriminant> hknpBodyIdBase;
typedef hkHandle<unsigned int, 2147483647, struct hknpMotionIdBaseDiscriminant> hknpMotionIdBase;
typedef hkHandle<unsigned int, 2147483647, struct hknpConstraintIdDiscriminant> hknpConstraintId;

// src: PDB 1.10.155 (the body id handle)
struct hknpBodyId : hknpBodyIdBase
{
};

// src: PDB 1.10.155 (the motion id handle)
struct hknpMotionId : hknpMotionIdBase
{
};

// src: PDB 1.10.155 (the base and the members up to the size)
class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;
    unsigned char m_gap28[8];
};

// src: PDB 1.10.155 (the base)
class hkLocalFrame : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the members and the size, 0x90)
class hknpBody
{
public:
    enum SpuFlagsEnum
    {
    };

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
    hkFlags<SpuFlagsEnum, unsigned char> m_spuFlags;
    unsigned char m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    unsigned __int64 m_userData;

    unsigned int isValid() const { return m_flags & 3; }
};

// src: PDB 1.10.155 (the members and the size, 0x80)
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

// src: PDB 1.10.155 (the base)
class hkpConstraintData : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the class)
class hknpConstraint
{
};

// src: PDB 1.10.155 (the members and the size)
class hknpConstraintCinfo
{
public:
    hkRefPtr<hkpConstraintData> m_constraintData;
    hknpBodyId m_bodyA;
    hknpBodyId m_bodyB;
    unsigned char m_flags;
    unsigned char m_gap11[7];
};

// src: PDB 1.10.155 (the base)
class hkBlockStreamAllocator : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the base)
class hknpMaterialLibrary : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the base)
class hknpMotionPropertiesLibrary : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the base)
class hknpBodyQualityLibrary : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the base)
class hknpBroadPhaseConfig : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the base)
class hknpCollisionFilter : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the base)
class hknpShapeTagCodec : public hkReferencedObject
{
};

// src: PDB 1.10.155 (the enumeration)
struct hknpContactSolverType
{
    enum Enum
    {
    };
};

// src: PDB 1.10.155 (the members and the simulation type)
struct hknpWorldCinfo
{
    enum SimulationType
    {
        SIMULATION_TYPE_SINGLE_THREADED = 0,
        SIMULATION_TYPE_MULTI_THREADED = 1
    };
    enum LeavingBroadPhaseBehavior
    {
    };

    int m_bodyBufferCapacity;
    hknpBody* m_userBodyBuffer;
    int m_motionBufferCapacity;
    hknpMotion* m_userMotionBuffer;
    int m_constraintBufferCapacity;
    hknpConstraint* m_userConstraintBuffer;
    hkBlockStreamAllocator* m_persistentStreamAllocator;
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
    hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
    hkEnum<SimulationType, unsigned char> m_simulationType;
    int m_numSplitterCells;
    hkVector4f m_gravity;
    hkBool m_enableContactCaching;
    hkBool m_mergeEventsBeforeDispatch;
    hkEnum<LeavingBroadPhaseBehavior, unsigned char> m_leavingBroadPhaseBehavior;
    hkAabb m_broadPhaseAabb;
    hkRefPtr<hknpBroadPhaseConfig> m_broadPhaseConfig;
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    float m_collisionTolerance;
    float m_relativeCollisionAccuracy;
    hkBool m_enableWeldingForDefaultObjects;
    hkBool m_enableWeldingForCriticalObjects;
    float m_solverTau;
    float m_solverDamp;
    int m_solverIterations;
    int m_solverMicrosteps;
    float m_defaultSolverTimestep;
    float m_maxApproachSpeedForHighQualitySolver;
    hkBool m_enableDeactivation;
    hkBool m_deleteCachesOnDeactivation;
    int m_largeIslandSize;
    hkBool m_enableSolverDynamicScheduling;
    hknpContactSolverType::Enum m_contactSolverType;
    float m_unitScale;
    hkBool m_applyUnitScaleToStaticConstants;

    hknpWorldCinfo();
    ~hknpWorldCinfo();
};

// src: PDB 1.10.155 (the members)
struct hknpMotionCinfo
{
    hknpMotionCinfo();

    hknpMotionPropertiesId m_motionPropertiesId;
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

// src: PDB 1.10.155 (the members)
struct hknpBodyCinfo
{
    hknpBodyCinfo();

    const hknpShape* m_shape;
    hknpBodyId m_reservedBodyId;
    hknpMotionId m_motionId;
    hknpBodyQualityId m_qualityId;
    hknpMaterialId m_materialId;
    unsigned int m_collisionFilterInfo;
    hknpCollisionFlags m_flags;
    float m_collisionLookAheadDistance;
    hkStringPtr m_name;
    unsigned __int64 m_userData;
    hkVector4f m_position;
    hkQuaternionf m_orientation;
    hkFlags<hknpBody::SpuFlagsEnum, unsigned char> m_spuFlags;
    hkRefPtr<hkLocalFrame> m_localFrame;
};

// src: PDB 1.10.155 (the state, the enabled flag, the access methods and the size, 0x38)
class hknpThreadSafetyCheck
{
public:
    struct State
    {
        unsigned int m_numReaders : 5;
        unsigned int m_numWriters : 3;
        unsigned int m_writerThreadId : 24;
    };

    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();

    // src: Havok 2014.1.0 SDK (the scoped accessor and its reference member; access 0 is the read access)
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }
        hknpThreadSafetyCheck& m_owner;
    };

    State m_state;
    unsigned char unknown004[4];
    unsigned char unknown008[0x28];
    hkBool m_enabled;
    unsigned char unknown031[7];
};

// src: Havok 2014.1.0 SDK (the write access specialization of the scoped accessor)
template <>
struct hknpThreadSafetyCheck::Accessor<1>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireWriteAccess(); }
    ~Accessor() { m_owner.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_owner;
};

// src: PDB 1.10.155 (the members and allocateBody, setBodyName)
class hknpBodyManager
{
public:
    class hknpWorld* m_world;
    class hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
    hkBool m_bodyBufferIsUserOwned;
    hknpBodyId m_firstFreeBodyId;
    hkArray<hkAabb16> m_previousAabbs;
    hkArray<hkStringPtr> m_bodyNames;
    hkMap<unsigned short, struct PropertyBuffer*> m_propertyMap;
    unsigned int m_numAllocatedBodies;
    unsigned int m_numMarkedBodies;
    unsigned int m_peakBodyIndex;
    hkArray<hknpBodyId> m_activeBodyIds;
    hkArray<unsigned char> m_bodyIdToCellIndexMap;
    hkArray<struct ScheduledBodyChange> m_scheduledBodyChanges;
    hkArray<unsigned int> m_scheduledBodyChangeIndices;
    hkArray<hknpBodyId> m_bodiesToAddAsActive;
    hkArray<hknpBodyId> m_bodiesToAddAsInactive;

    hkResult allocateBody(hknpBodyId id);
    void setBodyName(hknpBodyId id, const char* name);
};

// src: PDB 1.10.155 (the members and the size, 0x48)
class hknpMotionManager
{
public:
    hknpBodyManager* m_bodyManager;
    hkArray<hknpMotion> m_motions;
    hkBool m_motionBufferIsUserOwned;
    hknpMotionId m_firstFreeMotionId;
    hknpMotionId m_firstMarkedMotionId;
    unsigned int m_numAllocatedMotions;
    unsigned int m_numMarkedMotions;
    unsigned int m_peakMotionIndex;
    hkArray<struct CellData> m_activeMotionGrid;
    hkBool m_isLocked;
    unsigned char m_gap41[7];
};

// src: PDB 1.10.155 (the members and relocateConstraintBuffer)
class hknpConstraintManager
{
public:
    class hknpWorld* m_world;
    hknpConstraint* m_constraintBuffer;
    unsigned int m_capacity;
    hkBool m_constraintBufferIsUserOwned;
    hknpConstraintId m_firstDestroyedConstraintId;
    hknpConstraintId m_firstFreeConstraintId;
    unsigned int m_numAllocatedConstraints;
    unsigned int m_numDestroyedConstraints;
    hknpConstraintId m_peakConstraintId;

    hkBool relocateConstraintBuffer(hknpConstraint* buffer, unsigned int capacity);
};


// src: PDB 1.10.155 (the managers, the thread-safety check at 0x690, the motion and body-validity accessors, the size, 0x6d0)
class hknpWorld : public hkReferencedObject
{
public:
    enum AdditionMode
    {
        DO_NOT_ADD_BODY = 0,
        ADD_BODY_NOW = 1,
        ADD_BODY_IN_NEXT_STEP = 2
    };
    enum AdditionFlagsEnum
    {
        NO_FLAGS = 0,
        START_INACTIVE = 1
    };

    hknpWorld(const hknpWorldCinfo& worldCinfo);

    hknpMotionId createMotion(const hknpMotionCinfo& motionInfo);
    hknpBodyId createBody(const hknpBodyCinfo& bodyInfo, AdditionMode mode, hkFlags<AdditionFlagsEnum, unsigned char> flags);
    hknpConstraintId createConstraint(const hknpConstraintCinfo& constraintInfo);
    void checkConsistency();

    const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_motionManager.m_motions[(int)motionId.valueUnchecked()];
    }

    hknpMotion& accessMotion(hknpMotionId motionId)
    {
        hknpThreadSafetyCheck::Accessor<1> writeAccessor(m_threadSafetyCheck);
        {   // the read access ends before the motion is returned
            hknpThreadSafetyCheck::Accessor<0> readAccessor(m_threadSafetyCheck);
        }
        return m_motionManager.m_motions[(int)motionId.valueUnchecked()];
    }

    unsigned int isBodyValid(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return bodyId.isValid() && bodyId.value() < static_cast<unsigned int>(m_bodyManager.m_bodies.getCapacity()) && m_bodyManager.m_bodies[bodyId.value()].isValid();
    }

    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    hknpConstraintManager m_constraintManager;
    unsigned char m_gap150[0x540];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    unsigned char m_gap6c8[8];
};

void FUN_141dd8850(const hknpMotion& source, hknpMotion& motion); // synchronizeMotion

namespace
{
    void synchronizeBody(const hknpBody& source, hknpBody& body);
}

// src: PDB 1.10.155 (the base, setAabb, the members)
class hknpDummyShape : public hknpShape
{
public:
    hknpDummyShape();
    ~hknpDummyShape();

    void setAabb(const hkAabb& aabb);

    hkAabb m_aabb;
    unsigned char m_signals[0x10];
};

// src: PDB 1.10.155 (the world description, the body, motion and constraint arrays)
class hknpWorldSnapshot : public hkReferencedObject
{
public:
    hknpWorld* createWorld(const hknpWorldCinfo& worldCinfo) const;

    hknpWorldCinfo m_worldCinfo;
    hkArray<hknpBody> m_bodies;
    hkArray<hkStringPtr> m_bodyNames;
    hkArray<hknpMotion> m_motions;
    hkArray<hknpConstraintCinfo> m_constraints;
};

// src: PC_PDB_2019 0x141dd8350
hknpWorld* hknpWorldSnapshot::createWorld(const hknpWorldCinfo& worldCinfo) const
{
    hknpWorld* world = new hknpWorld(worldCinfo);

    int motionCount = m_motions.getSize();
    for (int i = 0; i < motionCount; ++i)
    {
        hknpMotionCinfo motionInfo;
        hknpMotionId newMotionId = world->createMotion(motionInfo);
        hknpMotion& motion = world->accessMotion(newMotionId);
        FUN_141dd8850(m_motions[i], motion);
        if (&worldCinfo != &m_worldCinfo && worldCinfo.m_simulationType == hknpWorldCinfo::SIMULATION_TYPE_SINGLE_THREADED)
            motion.m_cellIndex = 0;
    }

    {
        hknpDummyShape dummyShape;

        int bodyCount = m_bodies.getSize();
        for (int i = 0; i < bodyCount; ++i)
        {
            const hknpBody& source = m_bodies[i];
            world->m_bodyManager.allocateBody(source.m_id);

            hknpBodyCinfo bodyInfo;

            hknpWorld::AdditionMode mode = hknpWorld::ADD_BODY_IN_NEXT_STEP;
            bodyInfo.m_shape = source.m_shape;
            bodyInfo.m_motionId = source.m_motionId;
            bodyInfo.m_reservedBodyId = source.m_id;
            if (bodyInfo.m_shape == 0)
            {
                bodyInfo.m_shape = &dummyShape;
                mode = hknpWorld::DO_NOT_ADD_BODY;
            }

            hknpBodyId newBodyId = world->createBody(bodyInfo, mode, 0);
            synchronizeBody(source, world->m_bodyManager.m_bodies[newBodyId.value()]);

            if (m_bodyNames[i].cString())
                world->m_bodyManager.setBodyName(newBodyId, m_bodyNames[i].cString());
        }
    }

    const unsigned int constraintCount = m_constraints.getSize();
    if (world->m_constraintManager.m_capacity < constraintCount)
    {
        world->m_constraintManager.relocateConstraintBuffer(0, constraintCount);
    }

    for (unsigned int i = 0; i < constraintCount; ++i)
    {
        const hknpConstraintCinfo& constraint = m_constraints[i];

        if (world->isBodyValid(constraint.m_bodyA) && world->isBodyValid(constraint.m_bodyB))
            world->createConstraint(constraint);
    }

    world->checkConsistency();
    return world;
}
}   // namespace f4m_141dd8350
