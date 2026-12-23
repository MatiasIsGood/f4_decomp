// src/f4staging/f4blk_140630000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <type_traits>

// @f4 0x14063e170
namespace f4m_14063e170 {
// src: PC_PDB_2019 0x14063e170 (lambda in Shared/Havok/TEShavokUtilities.cpp)

struct hknpBodyIdBaseDiscriminant;
struct hknpMotionIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

struct hknpMotionId : public hkHandle<hkUint32, 0x7fffffff, hknpMotionIdBaseDiscriminant>
{
    hknpMotionId() {}
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x60];
    hknpBodyId m_id;                         // 60
    hkUint8 m_pad64[0x68 - 0x64];
    hknpMotionId m_motionId;                 // 68
    hkUint8 m_pad6c[0x90 - 0x6c];
};

class hknpMotion
{
public:
    hkVector4f m_centerOfMass;               // 00
    hkUint8 m_pad10[0x28 - 0x10];
    hknpBodyId m_firstAttachedBodyId;        // 28
    hkUint8 m_pad2c[0x40 - 0x2c];
    hkVector4f m_linearVelocity;             // 40
    hkUint8 m_pad50[0x80 - 0x50];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    __forceinline const hknpMotion& getMotion(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_motions[motionId.value()];
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0xe0 - 0x30];
    hkArray<hknpMotion> m_motions;                            // 0E0
    hkUint8 m_pad0f0[0x690 - 0xf0];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);

    void FUN_141d6d890();   // markForWrite
    void FUN_141d6d8d0();   // markForRead
    void FUN_141d6d8b0();   // unmarkForWrite
    void FUN_141d6d8f0();   // unmarkForRead
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

extern __declspec(thread) bool DAT_146a8d539;

class bhkAutoWorldMark
{
public:
    enum MarkType
    {
        kRead = 0,
        kWrite = 1,
        kNone = 2
    };

    void Mark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8d0();
        else
            pWorld->FUN_141d6d890();
    }

    void Unmark()
    {
        if (eMark == kRead)
            pWorld->FUN_141d6d8f0();
        else
            pWorld->FUN_141d6d8b0();
    }

    bhkAutoWorldMark(bhkWorld* apWorld, MarkType aeMark) : eMark(aeMark)
    {
        if (!DAT_146a8d539)
        {
            if (apWorld)
            {
                pWorld = apWorld->pWorld;
                if (pWorld)
                    Mark();
            }
            else
                pWorld = 0;
        }
        else
        {
            pWorld = 0;
            eMark = kNone;
        }
    }

    ~bhkAutoWorldMark()
    {
        if (pWorld)
            Unmark();
    }

    bhkAutoWorldMark& operator=(bhkAutoWorldMark&& arRhs)
    {
        if (pWorld != arRhs.pWorld)
        {
            if (pWorld)
            {
                Unmark();
                pWorld = 0;
                eMark = kNone;
            }
            pWorld = arRhs.pWorld;
            eMark = arRhs.eMark;
            arRhs.pWorld = 0;
            arRhs.eMark = kNone;
        }
        return *this;
    }

    hknpBSWorld* pWorld;
    MarkType eMark;
};

class CFilter
{
public:
    CFilter() {}
    unsigned int GetBipedPart() const { return (uiFilter >> 8) & 0x1f; }

    unsigned int uiFilter;
};

class bhkPhysicsSystem
{
public:
    bhkWorld* accessBhkWorld();
};

class bhkNPCollisionObject
{
public:
    CFilter GetCollisionFilterInfo() const;
    hknpBodyId GetBodyId() const;

    hkUint8 pad00[0x20];
    bhkPhysicsSystem* spSystem;   // 20
};

struct ExplosionSource   // the captured object; only its type field at +0xd0 is read
{
    hkUint8 pad00[0xd0];
    int iType;   // D0
};

extern float DAT_143718850[32];   // pfExplosionMult

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1
    };
}

struct ApplyExplosionVelocityFunctor   // stand-in for the lambda's closure (captures by reference)
{
    BSVisit::BSVisitControl FUN_14063e170(bhkNPCollisionObject* apColObj) const;

    ExplosionSource*& pSource;
    float& fForce;
    const hkVector4f& kCenter;
    bhkAutoWorldMark& kWriteMark;
};

BSVisit::BSVisitControl ApplyExplosionVelocityFunctor::FUN_14063e170(bhkNPCollisionObject* apColObj) const
{
    if (apColObj)
    {
        int iPart = apColObj->GetCollisionFilterInfo().GetBipedPart();
        float fPartMult = DAT_143718850[iPart];
        if (pSource && pSource->iType == 1 && iPart == 1)
            fPartMult = 1.5f;
        float fMult = fPartMult * fForce;
        bhkWorld* pWorld = apColObj->spSystem->accessBhkWorld();
        if (pWorld)
        {
            hknpBSWorld* pNPWorld = pWorld->pWorld;
            if (pNPWorld)
            {
                const hknpBody& body = pNPWorld->getBody(apColObj->GetBodyId());
                const hknpMotion& motion = pNPWorld->getMotion(body.m_motionId);
                if (motion.m_firstAttachedBodyId == body.m_id)
                {
                    hkVector4f vel = motion.m_centerOfMass;
                    vel.sub(kCenter);
                    vel.normalize<3, HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                    vel.mul(hkSimdFloat32(fMult));
                    vel.add(motion.m_linearVelocity);
                    kWriteMark = bhkAutoWorldMark(pWorld, bhkAutoWorldMark::kWrite);
                    pNPWorld->setBodyLinearVelocity(apColObj->GetBodyId(), vel);
                }
            }
        }
    }
    return BSVisit::kContinue;
}
}   // namespace f4m_14063e170

// @f4 0x14063e540
namespace f4m_14063e540 {
extern "C" __declspec(dllimport) void *__stdcall TlsGetValue(unsigned long);
extern unsigned long DAT_145b02f18; // monitor stream TLS slot
extern const hkSimdFloat32 DAT_143828670; // g_vectorfConstants[HK_QUADREAL_HIGH]

struct TimerRecord
{
    const char *name;
    unsigned ticks;
};
struct Monitor
{
    void *start;
    char *end;
    void *capacity;
    char *limit;
    void timer(const char *name)
    {
        char *cursor = end;
        char *cap = limit;
        TimerRecord *command = reinterpret_cast<TimerRecord *>(cursor);
        if (cursor < cap)
        {
            command->name = name;
            const unsigned ticks = static_cast<unsigned>(__rdtsc());
            command->ticks = ticks;
            end = reinterpret_cast<char *>(command + 1);
        }
    }
};

class bhkPhysicsSystem;
class hknpCollisionQueryDispatcherBase;
class hknpBSWorld
{
  public:
    char pad0[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
};

struct hknpShape
{
    char pad[0x14];
    float m_convexRadius;
};
struct hknpBody
{
    hkTransformf m_transform;
    unsigned m_pad40;
    unsigned m_flags;
    const hknpShape *m_shape;
};
class bhkNPCollisionObject;
struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}
    unsigned short m_materialId;
    unsigned m_collisionFilterInfo;
    void *m_userData;
};
struct hknpCollisionQuery
{
    hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
    const void *m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape *shape, float maxDistance)
        : m_shape(shape), m_maxDistance(maxDistance), m_body(0)
    {
    }
    const hknpShape *m_shape;
    float m_maxDistance;
    const void *m_body;
};
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}
    unsigned m_key;
    unsigned m_size;
};
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_parentShape(0), m_shapeToWorld(0), m_shapeKeyMask(0),
          m_shapeConvexRadius(0.0f), m_shapeIsScaled(0), m_shapeScaleMode(0)
    {
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
    hknpShapeQueryInfo(const hknpShapeQueryInfo &o, const hkTransformf *toWorld)
        : m_body(o.m_body), m_rootShape(o.m_rootShape), m_parentShape(o.m_parentShape),
          m_shapeKeyPath(o.m_shapeKeyPath), m_shapeToWorld(toWorld), m_shapeKeyMask(o.m_shapeKeyMask),
          m_shapeConvexRadius(o.m_shapeConvexRadius), m_shapeIsScaled(o.m_shapeIsScaled),
          m_shapeScaleMode(o.m_shapeScaleMode), m_shapeScale(o.m_shapeScale), m_shapeScaleOffset(o.m_shapeScaleOffset)
    {
    }
    hkPadSpu<const void *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape;
    hkPadSpu<const hknpShape *> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
};
struct hknpCollisionResult
{
    struct BodyInfo
    {
        unsigned m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned m_shapeKey;
        unsigned m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
};
class hknpCollisionQueryCollector
{
  public:
    virtual void reset();
    virtual void addHit(const hknpCollisionResult &hit);
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
  public:
    hknpClosestHitCollector()
    {
        m_hints = 0;
        m_hit.m_queryType = 0;
        m_hit.m_hitResult = 0;
        m_earlyOutThreshold = DAT_143828670;
        m_hit.m_position.setZero();
        m_hit.m_normal.setZero();
        m_hit.m_fraction = 3.40282e38f;
        m_hit.m_queryBodyInfo.m_bodyId = 0x7fffffff;
        m_hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
        m_hit.m_queryBodyInfo.m_shapeMaterialId = 0xffff;
        m_hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hit.m_queryBodyInfo.m_shapeUserData = 0;
        m_hit.m_hitBodyInfo.m_bodyId = 0x7fffffff;
        m_hit.m_hitBodyInfo.m_shapeKey = 0xffffffff;
        m_hit.m_hitBodyInfo.m_shapeMaterialId = 0xffff;
        m_hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hit.m_hitBodyInfo.m_shapeUserData = 0;
        m_hasHit = false;
    }
    hknpCollisionResult m_hit;
    bool m_hasHit;
};
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext();
    __forceinline ~hknpCollisionQueryContext()
    {
        if (m_flag == 0)
        {
            m_a->removeReference();
            m_b->removeReference();
        }
    }
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    void *m_pad8;
    hkReferencedObject *m_a;
    hkReferencedObject *m_b;
    int m_flag;
};


class CFilter
{
  public:
    CFilter() : m_filter(0) {}
    unsigned m_filter;
};
struct hknpBodyId
{
    hknpBodyId() : m_serialAndIndex(0x7fffffff) {}
    unsigned m_serialAndIndex;
};
class bhkNPCollisionObject
{
  public:
    CFilter GetCollisionFilterInfo() const;
    hknpBodyId GetBodyId() const;
    char pad[0x10];
    void *m_sceneObject;
    char pad2[0x8];
    bhkPhysicsSystem *m_system;
};

extern const hknpBody *FUN_141d7f660(const bhkNPCollisionObject *self);
extern const hknpBSWorld *FUN_141d83de0(const bhkPhysicsSystem *self);
extern void FUN_1415789e0(const hknpCollisionQueryDispatcherBase *self, hknpCollisionQueryContext *queryContext,
                          const hknpClosestPointsQuery &query, const hknpShapeQueryInfo &queryShapeInfo,
                          const hknpShape *targetShape, const hknpQueryFilterData &targetShapeFilterData,
                          const hknpShapeQueryInfo &targetShapeInfo, const hkTransformf &queryToTarget,
                          bool queryAndTargetSwapped, hknpCollisionQueryCollector *collector);

struct lambda_f5df66dfe4da355a45664a0b453908c5
{
    bool &bSkip;
    const hknpShape *&pShape;
    float &fBest;
    void *&pBest;
    int operator()(bhkNPCollisionObject *apColObj) const;
};

static __forceinline void getClosestPointsWithShapeInfo(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpShapeQueryInfo &tmpQ,
                                const hknpBody &body, const hknpShape &targetShape,
                                const hknpQueryFilterData &targetFilter, const hknpShapeQueryInfo &tmpT,
                                hknpClosestHitCollector *collector)
{
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    monitor->timer("TtGetClosestPoints");
    hknpShapeQueryInfo queryInfo(tmpQ, &xform);
    queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
    hknpShapeQueryInfo targetInfo(tmpT, &body.m_transform);
    targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
    float maxDistance = query.m_maxDistance;
    hkSimdFloat32 maxDist;
    maxDist.setFromFloat(maxDistance);
    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
    FUN_1415789e0(ctx->m_dispatcher, ctx, query, queryInfo, &targetShape, targetFilter, targetInfo, queryToTarget,
                  false, collector);
    monitor->timer("Et");
}

static __forceinline void getClosestPoints(hknpCollisionQueryContext *ctx, const hknpClosestPointsQuery &query,
                                const hkTransformf &xform, const hknpBody &body, const hknpShape *targetShape,
                                hknpClosestHitCollector *collector)
{
    Monitor *monitor = static_cast<Monitor *>(TlsGetValue(DAT_145b02f18));
    monitor->timer("TtGetClosestPoints");
    const hknpShape *queryShape = query.m_shape;
    hknpShapeQueryInfo tmpQ;
    tmpQ.m_shapeConvexRadius = queryShape->m_convexRadius;
    hknpQueryFilterData targetFilter;
    hknpShapeQueryInfo tmpT;
    getClosestPointsWithShapeInfo(ctx, query, xform, tmpQ, body, *targetShape, targetFilter, tmpT, collector);
    monitor->timer("Et");
}

static __forceinline void FindClosestPoint(const lambda_f5df66dfe4da355a45664a0b453908c5 *self, bhkNPCollisionObject *apColObj)
{
    if (apColObj->GetBodyId().m_serialAndIndex != 0x7fffffff)
    {
        const hknpBody *body = FUN_141d7f660(apColObj);
        if (body)
        {
            const hknpShape *targetShape = body->m_shape;
            if (targetShape)
            {
                hknpClosestHitCollector collector;
                const hknpBSWorld *world = FUN_141d83de0(apColObj->m_system);
                hknpClosestPointsQuery query(self->pShape, self->fBest);
                hknpCollisionQueryContext queryContext;
                queryContext.m_dispatcher = world->m_collisionQueryDispatcher;
                getClosestPoints(&queryContext, query, hkTransformf::getIdentity(), *body, targetShape, &collector);
                if (collector.m_hasHit && !(collector.m_hit.m_fraction >= self->fBest))
                {
                    self->fBest = collector.m_hit.m_fraction;
                    self->pBest = apColObj->m_sceneObject;
                }
            }
        }
    }
}

// src: PC_PDB_2019 0x14063e540
int lambda_f5df66dfe4da355a45664a0b453908c5::operator()(bhkNPCollisionObject *apColObj) const
{
    CFilter ifilter = apColObj->GetCollisionFilterInfo();
    unsigned type = ifilter.m_filter & 0x7f;
    if (type == 8 || type - 0x20 <= 1)
    {
        unsigned layer = (ifilter.m_filter >> 8) & 0x1f;
        bool ok;
        switch (layer)
        {
        case 1:
            ok = !bSkip;
            break;
        case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        case 10: case 11: case 12: case 13: case 14: case 15: case 16:
            ok = true;
            break;
        default:
            ok = false;
        }
        if (ok)
            FindClosestPoint(this, apColObj);
    }
    return 0;
}
}   // namespace f4m_14063e540

// @f4 0x14063eed0
namespace f4m_14063eed0 {
// src: reasoned Havok body handle and invalid value
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId> {};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned from the world body property lookup and buffer allocation
class hknpBodyManager
{
    std::aligned_storage<0x48, 8>::type m_otherBodyState;

public:
    struct PropertyBuffer
    {
        int m_elementSize;
        hkArray<hkUint32> m_occupiedWords;
        int m_numSlots;
        void* m_properties;
    };

    template <class T>
    __forceinline T* getProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        const hkUint32 index = bodyId.value();
        return buffer && static_cast<hkUint32>(buffer->m_numSlots) > index &&
                       ((buffer->m_occupiedWords[static_cast<int>(index) >> 5] >> (index & 31)) & 1)
                   ? &static_cast<T*>(buffer->m_properties)[index]
                   : 0;
    }

private:
    hkMap<unsigned short, PropertyBuffer*> m_propertyMap;
};

// src: reasoned layout from the inlined world property access
class hknpWorld : public hkReferencedObject
{
    // src: reasoned scope for the world's paired read-access calls
    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

public:
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

private:
    hknpBodyManager m_bodyManager;

    std::aligned_storage<0x628, 8>::type m_otherWorldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d83de0
class hknpBSWorld : public hknpWorld {};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
};

// src: modding community
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_ptr; }

private:
    T* m_ptr;
};

class NiAVObject;

// src: reasoned from the inherited collision object layout
class bhkNPCollisionObjectBase
{
protected:
    virtual ~bhkNPCollisionObjectBase();

private:
    unsigned int refCount;
    NiAVObject* sceneObject;
    unsigned short flags;
};

// src: PC_PDB_2019 0x14063ef90
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const;

    template <class T>
    bool HasProperty(unsigned short key) const;

private:
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x14063ef90
template <>
bool bhkNPCollisionObject::HasProperty<unsigned int>(unsigned short key) const
{
    const float* property = 0;
    const hknpBodyId bodyId = GetBodyId();
    if (bodyId.isValid()) {
        property = spSystem->getWorld()->getBodyProperty<float>(bodyId, key);
    }
    return property != 0;
}
}   // namespace f4m_14063eed0

// @f4 0x14063ef90
namespace f4m_14063ef90 {
// src: reasoned Havok body handle and invalid value
struct hknpBodyId : hkHandle<hkUint32, 0x7fffffff, hknpBodyId> {};

// src: PC_PDB_2019 0x1414b2500, 0x1414b2640
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
};

// src: reasoned from the world body property lookup and buffer allocation
class hknpBodyManager
{
    std::aligned_storage<0x48, 8>::type m_otherBodyState;

public:
    struct PropertyBuffer
    {
        int m_elementSize;
        hkArray<hkUint32> m_occupiedWords;
        int m_numSlots;
        void* m_properties;
    };

    template <class T>
    __forceinline T* getProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const PropertyBuffer* buffer = m_propertyMap.getWithDefault(key, 0);
        const hkUint32 index = bodyId.value();
        return buffer && static_cast<hkUint32>(buffer->m_numSlots) > index &&
                       ((buffer->m_occupiedWords[static_cast<int>(index) >> 5] >> (index & 31)) & 1)
                   ? &static_cast<T*>(buffer->m_properties)[index]
                   : 0;
    }

private:
    hkMap<unsigned short, PropertyBuffer*> m_propertyMap;
};

// src: reasoned layout from the inlined world property access
class hknpWorld : public hkReferencedObject
{
    // src: reasoned scope for the world's paired read-access calls
    class ReadAccess
    {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check)
        {
            m_check.acquireReadAccess();
        }

        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

public:
    template <class T>
    __forceinline T* getBodyProperty(hknpBodyId bodyId, unsigned short key) const
    {
        const ReadAccess readAccess(m_threadSafetyCheck);
        return m_bodyManager.getProperty<T>(bodyId, key);
    }

private:
    hknpBodyManager m_bodyManager;

    std::aligned_storage<0x628, 8>::type m_otherWorldState;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PC_PDB_2019 0x141d83de0
class hknpBSWorld : public hknpWorld {};

class bhkPhysicsSystem
{
public:
    const hknpBSWorld* getWorld() const;
};

// src: modding community
template <class T>
class NiPointer
{
public:
    T* operator->() const { return m_ptr; }

private:
    T* m_ptr;
};

class NiAVObject;

// src: reasoned from the inherited collision object layout
class bhkNPCollisionObjectBase
{
protected:
    virtual ~bhkNPCollisionObjectBase();

private:
    unsigned int refCount;
    NiAVObject* sceneObject;
    unsigned short flags;
};

// src: PC_PDB_2019 0x14063ef90
class bhkNPCollisionObject : public bhkNPCollisionObjectBase
{
public:
    hknpBodyId GetBodyId() const;

    template <class T>
    bool HasProperty(unsigned short key) const;

private:
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

// src: PC_PDB_2019 0x14063ef90
template <>
bool bhkNPCollisionObject::HasProperty<float>(unsigned short key) const
{
    const float* property = 0;
    const hknpBodyId bodyId = GetBodyId();
    if (bodyId.isValid()) {
        property = spSystem->getWorld()->getBodyProperty<float>(bodyId, key);
    }
    return property != 0;
}
}   // namespace f4m_14063ef90
