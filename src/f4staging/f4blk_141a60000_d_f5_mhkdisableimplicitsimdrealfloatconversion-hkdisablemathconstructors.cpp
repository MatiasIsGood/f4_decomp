// src/f4staging/f4blk_141a60000_d_f5_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141a6d0f0
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_TIMER_BEGIN")
#pragma push_macro("HK_TIMER_BEGIN_LIST")
#pragma push_macro("HK_TIMER_END")
#pragma push_macro("HK_TIMER_END_LIST")
#pragma push_macro("HK_TIMER_INTERN")
#pragma push_macro("HK_TIMER_SPLIT_LIST")
namespace f4m_141a6d0f0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_OLD_VECTOR4_INTERFACE

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h, .inl (layout PC_PDB_2019 hkMonitorStream)
class hkMonitorStream
{
public:
    static hkMonitorStream& getInstance();

    __forceinline char* getEnd() { return m_end.val(); }
    __forceinline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    __forceinline hkBool memoryAvailable()
    {
        return getEnd() < getCapacityMinus16();
    }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start, m_end, m_capacity, m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;

    typedef hkUint32 TimerValue;

    struct Command
    {
        const char* m_commandAndMonitor;
    };
    struct TimerCommand : public Command
    {
        TimerValue m_time0;
        TimerValue m_time1;
        __forceinline void setTime();
    };
    struct TimerBeginListCommand : public TimerCommand { const char* m_nameOfFirstSplit; };
};
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.h getInstance
// @f4-second-body 0x1414d41e0
inline hkMonitorStream& hkMonitorStream::getInstance()
{
    return *hkMonitorStream__m_instance.getData();
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl setTime (x64)
// @f4-second-body 0x140254ad0
__forceinline void hkMonitorStream::TimerCommand::setTime()
{
    m_time0 = static_cast<hkUint32>(__rdtsc());
}

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl HK_TIMER_INTERN / HK_TIMER_BEGIN / HK_TIMER_END
#define HK_TIMER_INTERN(STREAM, NAME, COMMAND, OBJECT) { if ((STREAM).memoryAvailable()) { hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>((STREAM).getEnd()); h->m_commandAndMonitor = COMMAND "t" NAME; h->setTime(); (STREAM).setEnd((char*)(h + 1)); } }
#define HK_TIMER_BEGIN(NAME, OBJECT) { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, NAME, "T", OBJECT); }
#define HK_TIMER_END() { hkMonitorStream& mStream = hkMonitorStream::getInstance(); HK_TIMER_INTERN(mStream, "", "E", HK_NULL); }

// src: Havok 2014.1.0 SDK Common/Base/Container/LocalArray/hkLocalArray.h:22-63 (CPU)
template <typename T>
class hkLocalArray : public hkArray<T>
{
public:
    __forceinline hkLocalArray(int capacity)
        : m_initialCapacity(capacity)
    {
        this->m_data = capacity ? hkAllocateStack<T>(capacity) : 0;
        this->m_capacityAndFlags = capacity | hkArray<T>::DONT_DEALLOCATE_FLAG;
        m_localMemory = this->m_data;
    }

    __forceinline hkBool wasReallocated() const { return m_localMemory != this->m_data; }

    __forceinline ~hkLocalArray()
    {
        if (wasReallocated() != true)
        {
            hkArray<T>::clear();
        }
        hkDeallocateStack<T>(m_localMemory, m_initialCapacity);
    }

    T* m_localMemory;
    int m_initialCapacity;
};

// src: PC_PDB_2019 hkSurfaceConstraintInfo
struct hkSurfaceConstraintInfo
{
    hkVector4f m_plane;
    hkVector4f m_velocity;
    hkReal m_staticFriction;
    hkReal m_extraUpStaticFriction;
    hkReal m_extraDownStaticFriction;
    hkReal m_dynamicFriction;
    int m_priority;
};

// src: PC_PDB_2019 hkSurfaceConstraintInteraction; Havok 2014.1.0 Common/Internal/SimplexSolver/hkSimplexSolver.h
struct hkSurfaceConstraintInteraction
{
    enum hkStatus
    {
        HK_STATUS_OK = 0,
        HK_STATUS_3D_FAILURE = 1,
        HK_STATUS_2D_FAILURE = 2
    };

    hkUint8 m_touched;
    hkUint8 m_stopped;
    hkReal m_surfaceTime;
    hkReal m_penaltyDistance;
    hkStatus m_status;
};

// src: PC_PDB_2019 hkSimplexSolverInput
struct hkSimplexSolverInput
{
    // src: Havok 2014.1.0 SDK Common/Internal/SimplexSolver/hkSimplexSolver.h
    inline hkSimplexSolverInput()
    {
        m_upVector.setConstant<HK_QUADREAL_0100>();
        m_maxSurfaceVelocity.setAll(hkSimdFloat32::getConstant<HK_QUADREAL_EPS>());
        m_position.setZero();
    }

    hkVector4f m_position;
    hkVector4f m_velocity;
    hkVector4f m_maxSurfaceVelocity;
    hkVector4f m_upVector;
    hkReal m_deltaTime;
    hkReal m_minDeltaTime;
    hkSurfaceConstraintInfo* m_constraints;
    int m_numConstraints;
};

// src: PC_PDB_2019 hkSimplexSolverOutput
struct hkSimplexSolverOutput
{
    hkVector4f m_position;
    hkVector4f m_velocity;
    hkReal m_deltaTime;
    hkSurfaceConstraintInteraction* m_planeInteractions;
};

extern "C"
{
    void hkSimplexSolverSolve(const hkSimplexSolverInput& input, hkSimplexSolverOutput& output);
}

struct hknpBodyIdBaseDiscriminant;
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant> {};

// src: PC_PDB_2019 hknpCollisionQueryCollector, hknpAllHitsCollector
struct hknpCollisionResult;
class hknpMaterialLibrary;
// src: Havok 2014.1.0 Common/Base/Types/Physics/hkStepInfo.h
class hkStepInfo {
public:
    hkPadSpu<hkReal> m_startTime, m_endTime, m_deltaTime, m_invDeltaTime;
};
// src: PC_PDB_2019 hknpWorld, hknpThreadSafetyCheck
class hknpThreadSafetyCheck {
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
    // src: PC_PDB_2019 hknpThreadSafetyCheck::Accessor<0> 0x140058280, 0x140058540
    template<int MODE> struct Accessor {
        hknpThreadSafetyCheck& m_check;
        explicit Accessor(hknpThreadSafetyCheck& check);
        ~Accessor();
    };
};

// src: PC_PDB_2019 0x140058540
// @f4-second-body 0x140058540
template<int MODE>
inline hknpThreadSafetyCheck::Accessor<MODE>::~Accessor() { if (MODE == 0) m_check.releaseReadAccess(); else m_check.releaseWriteAccess(); }

// src: PC_PDB_2019 0x140058280
// @f4-second-body 0x140058280
template<int MODE>
inline hknpThreadSafetyCheck::Accessor<MODE>::Accessor(hknpThreadSafetyCheck& check) : m_check(check) { if (MODE == 0) m_check.acquireReadAccess(); else m_check.acquireWriteAccess(); }

// src: PC_PDB_2019 hknpCollisionResult, hknpShapeCastQuery, hknpCollisionQuery, hknpQueryFilterData
class hknpShape;
class hknpCollisionFilter;
class hknpCollisionQueryCollector;
struct hknpMaterialIdBaseDiscriminant;
struct hknpMaterialId : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant> {
    explicit hknpMaterialId(int value);
};

// src: PC_PDB_2019 0x140237970
// @f4-second-body 0x140237970
inline hknpMaterialId::hknpMaterialId(int value) : hkHandle<unsigned short,65535,hknpMaterialIdBaseDiscriminant>(value) {}

struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };
struct hknpCollisionResult {
public:
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<hkUint32> m_shapeKey, m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };
    hkVector4f m_position, m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo, m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
    hknpQueryFilterData();
};

// src: PC_PDB_2019 0x14001fa30
// @f4-second-body 0x14001fa30
inline hknpQueryFilterData::hknpQueryFilterData() : m_materialId(65535), m_collisionFilterInfo(0), m_userData(0) {}

struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    hknpCollisionQuery();
};

// src: PC_PDB_2019 0x14001f970
// @f4-second-body 0x14001f970
inline hknpCollisionQuery::hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }

// src: Havok 2014.1 Geometry/Internal/Types/hkcdRay.inl:10-28
struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction);
};
// src: PC_PDB_2019 0x140027280
// @f4-second-body 0x140027280
__forceinline void hkcdRay_setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray)
{
        hkVector4f directionV;
        directionV.setXYZ_W(direction,fraction);
        directionV.zeroIfTrue(directionV.equalZero());
        hkVector4f invDirection; invDirection.setReciprocal<HK_ACC_23_BIT,HK_DIV_SET_MAX>(directionV);
        invDirection.setInt24W(int(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        ray->m_direction = directionV;
        ray->m_invDirection = invDirection;
}
// src: PC_PDB_2019 0x140027460
// @f4-second-body 0x140027460
__forceinline void hkcdRay::setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction) {
        hkVector4f direction; direction.setSub(end,start);
        hkcdRay_setDirection(direction,fraction,this);
        m_origin = start;
    }
// src: PC_PDB_2019 hknpBody, hknpShapeCastQuery
class hknpBody {
public:
    hkTransformf m_transform;
    unsigned char pad_40[0x48];
    hkUint64 m_userData;
};
// src: PC_PDB_2019 0x140065000 hknpCollisionQuery.inl:210-220
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
    hknpShapeCastQuery(const hknpShape& shape,const hkVector4f& from,const hkVector4f& to);
};

// src: PC_PDB_2019 0x140065000
// @f4-second-body 0x140065000
__forceinline hknpShapeCastQuery::hknpShapeCastQuery(const hknpShape& shape,const hkVector4f& from,const hkVector4f& to)
{
    m_shape = &shape;
    m_body = 0;
    m_accuracy = 0.001f;
    m_startTolerance = 0.0f;
    m_hitTolerance = 0.0f;
    m_ray.setEndPoints(from,to,hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum,const hknpBody*,const hknpShape*,hknpQueryFilterData*) const;
};
class hknpModifierManager {
public:
    unsigned char pad_0000[0x5e8];
    hkRefPtr<hknpCollisionFilter> m_collisionFilter;
};
class hknpWorld : public hkReferencedObject {
public:
    unsigned char pad_0010[0x10];
    hkArray<hknpBody> m_bodies;   // src: PC_PDB_2019 hknpWorld::m_bodyManager.m_bodies
    unsigned char pad_0030[0x120];
    hknpModifierManager* m_modifierManager;
    unsigned char pad_0158[0x470];
    hkRefPtr<hknpMaterialLibrary> m_materialLibrary;
    unsigned char pad_05d0[0x68];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    unsigned char pad_0640[0x50];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    const hknpBody& getBody(hknpBodyId id) const;
    const hknpMaterialLibrary* getMaterialLibrary() const;
    hknpCollisionFilter* getCollisionFilter() const;
    const hknpShapeTagCodec* getShapeTagCodec() const;
    void castShape(const hknpShapeCastQuery&,const hkRotationf&,hknpCollisionQueryCollector*,hknpCollisionQueryCollector*) const;
};

// src: PC_PDB_2019 0x141658360
// @f4-second-body 0x141658360
__forceinline const hknpShapeTagCodec* hknpWorld::getShapeTagCodec() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_shapeTagCodec.val();
}

// src: PC_PDB_2019 0x140254010
// @f4-second-body 0x140254010
__forceinline hknpCollisionFilter* hknpWorld::getCollisionFilter() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_modifierManager->m_collisionFilter.val();
}

// src: PC_PDB_2019 0x140059840
// @f4-second-body 0x140059840
__forceinline const hknpMaterialLibrary* hknpWorld::getMaterialLibrary() const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_materialLibrary.val();
}

// src: PC_PDB_2019 0x140067ee0
// @f4-second-body 0x140067ee0
__forceinline const hknpBody& hknpWorld::getBody(hknpBodyId id) const {
    hknpThreadSafetyCheck::Accessor<0> access(m_threadSafetyCheck);
    return m_bodies[id.m_value];
}

static_assert(sizeof(hknpCollisionResult)==96 && sizeof(hknpShapeCastQuery)==128 && sizeof(hknpBody)==144,"query layout");
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PC_PDB_2019 0x14001f990
// @f4-second-body 0x14001f990
__forceinline hknpCollisionQueryCollector::hknpCollisionQueryCollector() : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>()) {}

class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult&);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    void sortHits();
};

class hknpCharacterProxyInternals;

// src: PC_PDB_2019 hknpCharacterProxy
class hknpCharacterProxy : public hkReferencedObject
{
public:
    struct ObjectInteraction;
    void integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4f& gravity, hknpAllHitsCollector& castCollector, hknpAllHitsCollector& startCollector, hkArray<ObjectInteraction>* objectInteractionsOut);
    struct TriggerShape {
        hknpBodyId m_bodyId;
        hkUint32 m_shapeKey;
        hkBool m_isOverlapping;
    };
    struct Contact
    {
        hkVector4f m_position, m_normal;
        hkReal m_distance, m_fraction;
        hknpBodyId m_bodyB;
        hkUint32 m_shapeKeyB, m_shapeKeyA, m_collisionFilterInfoB;
        hkBool m_debugWasBodyBRemoved;
    };

protected:
    static hknpCharacterProxyInternals* getInternals(hknpCharacterProxy* proxy);

public:
    hkArray<Contact> m_manifold;
    const class hknpShape* m_shape;
    hkUint64 m_userData;
    hknpBodyId m_bodyId;
    hkUint32 m_collisionFilterInfo;
    class hknpWorld* m_world;
    hkTransformf m_transform;
    hkAabb m_aabb;
    hkVector4f m_velocity, m_lastDisplacement;
    hkReal m_dynamicFriction, m_staticFriction;
    hkVector4f m_up;
    hkReal m_keepDistance, m_keepContactTolerance, m_contactAngleSensitivity;
    int m_userPlanes;
    hkReal m_maxCharacterSpeedForSolver, m_characterStrength, m_characterMass;
    hkArray<class hknpCharacterProxyListener*> m_listeners;
    hkArray<TriggerShape> m_overlappingTriggers;
    hkReal m_maxSlopeCosine, m_penetrationRecoverySpeed;
    int m_maxCastIterations;
    hkBool m_refreshManifoldInCheckSupport;
};

class hknpCharacterProxyInternals : public hknpCharacterProxy
{
public:
    struct TriggerHit {
        TriggerShape m_trigger;
        float m_fraction;
    };
    class QueryCollector : public hknpCollisionQueryCollector {
    public:
        QueryCollector(hknpAllHitsCollector* collector, const hknpMaterialLibrary* materialLibrary, bool collectTriggerHits);
        virtual void reset();
        virtual void addHit(const hknpCollisionResult&);
        virtual bool hasHit() const;
        virtual int getNumHits() const;
        virtual const hknpCollisionResult* getHits() const;
        hkInplaceArray<TriggerHit,4> m_triggerHits;
        hknpAllHitsCollector* m_collector;
        const hknpMaterialLibrary* m_materialLibrary;
        hkBool m_collectTriggerHits;
    };
    void updatePhantom();
    void updateOverlappingTriggers(const hkLocalArray<TriggerShape>& triggersSeen);
    void updateManifold(const hknpAllHitsCollector&,const hknpAllHitsCollector&,const hkVector4f&);
    static void updateTriggersSeen(const QueryCollector*,float,hkLocalArray<TriggerShape>&);
    void resolveContacts(const hkStepInfo&,const hkVector4f&,hkArray<ObjectInteraction>*);
    int findContact(const Contact&,const hkArrayBase<Contact>&,float) const;
    void fireContactAdded(const Contact&) const;
    void validateManifold();
    void createConstraintsFromManifold(hkReal timeTravelled, hkArray<hkSurfaceConstraintInfo>& constraints) const;
    void fireConstraintsProcessed(const hkArray<Contact>& manifold, hkSimplexSolverInput& input) const;
};

static_assert(sizeof(hknpCharacterProxy) == 304, "proxy size");
static_assert(sizeof(hkSurfaceConstraintInfo) == 64 && sizeof(hkSurfaceConstraintInteraction) == 16, "solver elements");
static_assert(sizeof(hkSimplexSolverInput) == 96, "solver input");

// src: PC_PDB_2019 hknpCharacterProxy.cpp:407-411
// @f4-second-body 0x141a6e270
hknpCharacterProxyInternals::QueryCollector::QueryCollector(hknpAllHitsCollector* collector, const hknpMaterialLibrary* materialLibrary, bool collectTriggerHits)
    : m_collector(collector), m_materialLibrary(materialLibrary), m_collectTriggerHits(collectTriggerHits)
{
    m_hints = m_collector->m_hints;
}

// src: PC_PDB_2019 hknpCharacterProxy.cpp:446-449
// @f4-second-body 0x141a6e3f0
void hknpCharacterProxyInternals::QueryCollector::reset()
{
    m_collector->reset();
    m_triggerHits.clear();
}
static_assert(sizeof(hknpCharacterProxyInternals::QueryCollector)==0x90,"query collector");

// src: Havok 2014.1.0 Common/Base/Monitor/hkMonitorStream.inl:188-195,228-230
#define HK_TIMER_BEGIN_LIST(NAME,FIRSTITEM) { hkMonitorStream& s = hkMonitorStream::getInstance(); if (s.memoryAvailable()) { hkMonitorStream::TimerBeginListCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerBeginListCommand*>(s.getEnd()); h->m_commandAndMonitor = "Lt" NAME; h->m_nameOfFirstSplit = "St" FIRSTITEM; h->setTime(); s.setEnd((char*)(h+1)); } }
#define HK_TIMER_SPLIT_LIST(NAME) { hkMonitorStream& s = hkMonitorStream::getInstance(); HK_TIMER_INTERN(s, NAME, "S", HK_NULL); }
#define HK_TIMER_END_LIST() { hkMonitorStream& s = hkMonitorStream::getInstance(); HK_TIMER_INTERN(s, "", "l", HK_NULL); }

// src: PC_PDB_2019 0x141a6d0f0 hknpCharacterProxy.cpp:459-680
void hknpCharacterProxy::integrateWithCollectors(const hkStepInfo& stepInfo, const hkVector4f& gravity, hknpAllHitsCollector& castCollector, hknpAllHitsCollector& startCollector, hkArray<ObjectInteraction>* objectInteractionsOut)
{
    HK_TIMER_BEGIN_LIST("CharacterProxyIntegrate","Cast");
    hkLocalArray<TriggerShape> triggersSeen(8);
    hkReal remainingTime = stepInfo.m_deltaTime;
    hkVector4f newVelocity; newVelocity.setZero();
    m_lastDisplacement.setMul(hkSimdFloat32::fromFloat(remainingTime), m_velocity);
    hknpCharacterProxyInternals* internals = getInternals(this);
    internals->validateManifold();
    const hknpMaterialLibrary* materialLibrary = m_world->getMaterialLibrary();
    hknpCharacterProxyInternals::QueryCollector castCollectorWrapper(&castCollector, materialLibrary, true);
    hknpCharacterProxyInternals::QueryCollector startCollectorWrapper(&startCollector, materialLibrary, false);
    const hknpBody* body = m_bodyId.m_value != 0x7fffffff ? &m_world->getBody(m_bodyId) : 0;
    for (int iteration=0; remainingTime > 1.192092896e-07f && iteration < m_maxCastIterations; ++iteration) {
        HK_TIMER_SPLIT_LIST("InitialCast");
        castCollectorWrapper.reset();
        startCollectorWrapper.reset();
        {
            const hkVector4f origin = m_transform.getTranslation();
            hkVector4f to; to.setAdd(origin,m_lastDisplacement);
            hknpShapeCastQuery query(*m_shape,origin,to);
            query.m_filter = m_world->getCollisionFilter();
            query.m_filterData.m_collisionFilterInfo = m_collisionFilterInfo;
            query.m_startTolerance = m_keepDistance+m_keepContactTolerance;
            query.m_body = body;
            m_world->getShapeTagCodec()->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST,body,m_shape,&query.m_filterData);
            m_world->castShape(query,m_transform.getRotation(),&castCollectorWrapper,&startCollectorWrapper);
        }
        HK_TIMER_SPLIT_LIST("UpdateManifold");
        if (castCollector.hasHit()) castCollector.sortHits();
        internals->updateManifold(startCollector,castCollector,m_lastDisplacement);
        hkLocalArray<hkSurfaceConstraintInfo> constraints(m_manifold.getSize()+m_userPlanes+10);
        internals->createConstraintsFromManifold(stepInfo.m_deltaTime-remainingTime,constraints);
        internals->updateTriggersSeen(&castCollectorWrapper,castCollector.hasHit()?castCollector.getHits()[0].m_fraction.val():3.40282e+38f,triggersSeen);
        HK_TIMER_SPLIT_LIST("SlexMove");
        hkReal travelledTime;
        hkVector4f displacement;
        {
            hkSimplexSolverInput input;
            const hkVector4f velocity = m_velocity;
            input.m_velocity = velocity;
            input.m_deltaTime = remainingTime;
            input.m_constraints = constraints.begin();
            input.m_numConstraints = constraints.getSize();
            input.m_minDeltaTime = velocity.lengthSquared<3>().isEqualZero() ? 0.0f : 0.5f*m_keepDistance*velocity.lengthInverse<3>().getReal();
            input.m_position.setZero();   // src: PC_PDB_2019 hknpCharacterProxy.cpp:547
            input.m_upVector = m_up;
            hkVector4f maxSurface; maxSurface.setAll(m_maxCharacterSpeedForSolver);
            input.m_maxSurfaceVelocity.setXYZ(maxSurface);
            internals->fireConstraintsProcessed(m_manifold,input);
            hkLocalArray<hkSurfaceConstraintInteraction> interactions(input.m_numConstraints);
            hkSimplexSolverOutput output;
            output.m_planeInteractions = interactions.begin();
            hkSimplexSolverSolve(input,output);
            travelledTime = output.m_deltaTime;
            displacement = output.m_position;
            newVelocity = output.m_velocity;
        }
        HK_TIMER_SPLIT_LIST("ApplySurf");
        internals->resolveContacts(stepInfo,gravity,objectInteractionsOut);
        HK_TIMER_SPLIT_LIST("CastMove");
        int newContact = -1;
        if (displacement.lengthSquared<3>().isGreater(hkSimdFloat32::getConstant<HK_QUADREAL_EPS_SQRD>()) &&
            !m_lastDisplacement.allEqual<3>(displacement,hkSimdFloat32::fromFloat(0.001f))) {
            castCollectorWrapper.reset();
            {
                hkVector4f to; to.setAdd(displacement,m_transform.getTranslation());
                hknpShapeCastQuery query(*m_shape,m_transform.getTranslation(),to);
                query.m_filter = m_world->getCollisionFilter();
                query.m_filterData.m_collisionFilterInfo = m_collisionFilterInfo;

                query.m_body = body;
                m_world->getShapeTagCodec()->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST,body,m_shape,&query.m_filterData);
                m_world->castShape(query,m_transform.getRotation(),&castCollectorWrapper,0);
            }
            int numHits = castCollector.getNumHits();
            if (numHits>0) {
                castCollector.sortHits();
                const hknpCollisionResult* hits = castCollector.getHits();
                for (int i=0;i<numHits;++i) {
                    const hknpCollisionResult& hit = hits[i];
                    Contact contact;
                    contact.m_position = hit.m_position;
                    contact.m_normal = hit.m_normal;
                    contact.m_bodyB = hit.m_hitBodyInfo.m_bodyId;
                    contact.m_fraction = hit.m_fraction;
                    contact.m_shapeKeyB = hit.m_hitBodyInfo.m_shapeKey;
                    contact.m_shapeKeyA = hit.m_queryBodyInfo.m_shapeKey;
                    contact.m_collisionFilterInfoB = hit.m_hitBodyInfo.m_shapeCollisionFilterInfo;
                    contact.m_distance = -contact.m_normal.dot<3>(displacement).getReal()*contact.m_fraction;
                    if (internals->findContact(contact,m_manifold,0.1f)==-1) {
                        internals->fireContactAdded(contact);
                        newContact = m_manifold.getSize();
                        m_manifold.pushBack(contact);
                        internals->updateTriggersSeen(&castCollectorWrapper,contact.m_fraction,triggersSeen);
                        break;
                    }
                }
            }
        }
        if (newContact>=0) {
            const Contact& contact = m_manifold[newContact];
            hkSimdFloat32 invLength = displacement.lengthInverse<3>();
            hkSimdFloat32 angle;
            angle.setMul(contact.m_normal.dot<3>(displacement),invLength);
            hkSimdFloat32 keep = hkSimdFloat32::fromFloat(m_keepDistance)/(-angle);
            hkSimdFloat32 hit = hkSimdFloat32::fromFloat(contact.m_fraction);
            hkSimdFloat32 adjusted = hit - keep*invLength;
            hkSimdFloat32 fraction;
            fraction.setClamped(adjusted,hkSimdFloat32::getConstant<HK_QUADREAL_0>(),hkSimdFloat32::getConstant<HK_QUADREAL_1>());
            m_transform.getTranslation().addMul(fraction,displacement);
            remainingTime -= fraction.getReal()*travelledTime;
        } else {
            m_transform.getTranslation().add(displacement);
            remainingTime -= travelledTime;
        }
        m_lastDisplacement = displacement;
    }
    m_velocity = newVelocity;

    if (!objectInteractionsOut)
        internals->updatePhantom();
    internals->updateOverlappingTriggers(triggersSeen);
    HK_TIMER_END_LIST();
}
}   // namespace f4m_141a6d0f0
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_TIMER_BEGIN")
#pragma pop_macro("HK_TIMER_BEGIN_LIST")
#pragma pop_macro("HK_TIMER_END")
#pragma pop_macro("HK_TIMER_END_LIST")
#pragma pop_macro("HK_TIMER_INTERN")
#pragma pop_macro("HK_TIMER_SPLIT_LIST")
