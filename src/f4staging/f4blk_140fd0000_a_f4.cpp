// src/f4staging/f4blk_140fd0000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hkAabb16.h"
#include <intrin.h>

// @f4 0x140fda430
namespace f4m_140fda430 {
enum COL_LAYER
{
    L_UNIDENTIFIED = 0x00,
    L_BIPED = 0x08,
    L_DEADBIP = 0x20,
    L_BIPED_NO_CC = 0x21
};

enum BIPED_PART
{
    P_OTHER = 0x00,
    P_HEAD = 0x01
};

namespace BSVisit
{
    enum BSVisitControl
    {
        Continue = 0,
        Stop = 1,
        SkipChildren = 2
    };
}

class CFilter
{
public:
    unsigned int uiFilter;

    CFilter(unsigned int aFilter) : uiFilter(aFilter) {}

    COL_LAYER GetLayer() const { return static_cast<COL_LAYER>(uiFilter & 0x7fu); }
    BIPED_PART GetBipedPart() const { return static_cast<BIPED_PART>((uiFilter >> 8) & 0x1fu); }
    bool QNoCollision() const { return ((uiFilter >> 14) & 1u) != 0; }
    bool QBipLayer() const
    {
        COL_LAYER layer = GetLayer();
        return layer == L_BIPED || layer == L_DEADBIP || layer == L_BIPED_NO_CC;
    }
};

struct hknpBodyId
{
    unsigned int m_serialAndIndex;

    hknpBodyId() : m_serialAndIndex(0x7fffffffu) {}
    explicit hknpBodyId(unsigned int v) : m_serialAndIndex(v) {}
};

struct hknpMaterialId
{
    unsigned short m_value;

    hknpMaterialId() : m_value(0xffffu) {}
    explicit hknpMaterialId(unsigned short v) : m_value(v) {}
};

namespace hkcdRayQueryFlags
{
    enum Enum
    {
        NO_FLAGS = 0x0,
        DISABLE_BACK_FACING_TRIANGLE_HITS = 0x1,
        DISABLE_FRONT_FACING_TRIANGLE_HITS = 0x2,
        ENABLE_INSIDE_HITS = 0x4,
        ENABLE_EXTRA_TRIANGLE_BEVELPLANES = 0x8
    };
}

namespace hknpCollisionQueryType
{
    enum Enum
    {
        UNDEFINED = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        POINT_QUERY = 3,
        GET_CLOSEST_POINTS = 4,
        QUERY_AABB = 5
    };
}

class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShapeTagCodec;
class hknpShapeKeyMask;
class hknpShape;
class hknpTriangleShape;
class hknpBody;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
class hknpCollisionQueryCollector;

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

        __forceinline void setTime()
        {
            m_time0 = static_cast<hkUint32>(__rdtsc());
        }
    };

    __forceinline char* getEnd() const { return m_end; }
    __forceinline char* getCapacityMinus16() const { return m_capacityMinus16; }
    __forceinline hkBool memoryAvailable() const { return getEnd() < getCapacityMinus16(); }
    __forceinline void setEnd(char* ptr) { m_end = ptr; }

    static inline hkMonitorStream* getInstancePtr();

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

inline hkMonitorStream* hkMonitorStream::getInstancePtr()
{
    return hkMonitorStream__m_instance.getData();
}

struct hkTimeFunctionHelper
{
    hkMonitorStream* m_streamPtr;

    __forceinline hkTimeFunctionHelper(hkMonitorStream* streamPtr) : m_streamPtr(streamPtr) {}
    __forceinline ~hkTimeFunctionHelper()
    {
        hkMonitorStream& stream = *m_streamPtr;
        if (stream.memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(stream.getEnd());
            h->m_commandAndMonitor = "Et";
            h->setTime();
            stream.setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffffu)
        , m_collisionFilterInfo(0u)
        , m_userData(0ull)
    {
    }
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;

    __forceinline hknpCollisionQuery()
    {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};

__forceinline void hkcdRay_getEndPoint(const hkcdRay& ray, hkVector4f& endOut)
{
    endOut.setAddMul(ray.m_origin, ray.m_direction, ray.m_direction.getComponent<3>());
}

__forceinline void hkcdRay_setOriginDirection(hkcdRay& ray, hkVector4fParameter origin, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkVector4f d = direction;
    d.setComponent<3>(fraction);
    d.zeroIfTrue(d.equalZero());
    ray.m_direction = d;

    hkVector4f invD;
    invD.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
    invD.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_invDirection = invD;
    ray.m_origin = origin;
}

__forceinline void hkcdRay_setEndPoints(hkcdRay& ray, hkVector4fParameter start, hkVector4fParameter end)
{
    hkVector4f d;
    d.setSub(end, start);
    hkcdRay_setOriginDirection(ray, start, d, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
}

struct hknpRayCastQuery : public hknpCollisionQuery
{
    hkcdRay m_ray;
    hkFlags<hkcdRayQueryFlags::Enum, unsigned int> m_flags;

    __forceinline hknpRayCastQuery(hkVector4fParameter from, hkVector4fParameter to)
        : m_flags(hkcdRayQueryFlags::ENABLE_INSIDE_HITS)
    {
        hkcdRay_setEndPoints(m_ray, from, to);
    }
};

struct hknpShapeKeyPath
{
    unsigned int m_key;
    int m_size;

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {
    }
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0u;
        m_shapeScaleMode = 0u;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};

class hknpShape : public hkReferencedObject
{
public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    unsigned __int64 m_userData;
    void* m_properties;

    virtual void v4() const;
    virtual void v5() const;
    virtual void v6() const;
    virtual void v7() const;
    virtual void v8() const;
    virtual void v9() const;
    virtual void v10() const;
    virtual void v11() const;
    virtual void v12() const;
    virtual void v13() const;
    virtual void v14() const;
    virtual void v15() const;
    virtual void v16() const;
    virtual void v17() const;
    virtual void v18() const;
    virtual void v19() const;
    virtual void v20() const;
    virtual void v21() const;
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const;
};

class hknpTriangleShape : public hknpShape
{
};

class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float convexRadius);

    __forceinline hknpTriangleShape* getTriangleShape() const
    {
        return reinterpret_cast<hknpTriangleShape*>(const_cast<unsigned char*>(m_buffer));
    }

protected:
    __declspec(align(16)) unsigned char m_buffer[240];
};

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;

    __forceinline hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0)
        , m_shapeTagCodec(0)
        , m_queryTriangle(queryTriangle)
        , m_targetTriangle(targetTriangle)
        , m_externallyAllocatedTriangles(1u)
    {
    }

    __forceinline ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;

        __forceinline BodyInfo()
        {
            reset();
        }

        __forceinline void reset()
        {
            m_bodyId = hknpBodyId(0x7fffffffu);
            m_shapeKey = 0xffffffffu;
            m_shapeMaterialId = hknpMaterialId(0xffffu);
            m_shapeCollisionFilterInfo = 0u;
            m_shapeUserData = 0ull;
        }
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkPadSpu<unsigned int> m_hitResult;

    __forceinline hknpCollisionResult()
    {
        clear();
    }

    __forceinline void clear()
    {
        m_queryType = hknpCollisionQueryType::UNDEFINED;
        m_hitResult = 0u;
        m_position.setZero();
        m_fraction = 3.40282e+38f;
        m_normal.setZero();
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;

    __forceinline hknpCollisionQueryCollector()
        : m_hints(0)
        , m_earlyOutThreshold(hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>())
    {
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpCollisionResult m_hit;
    hkBool m_hasHit;

    __forceinline hknpClosestHitCollector()
    {
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
        m_hit.clear();
        m_hasHit = false;
    }

    virtual ~hknpClosestHitCollector() {}
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    int m_flags;
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    unsigned int m_motionId;
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    unsigned char m_pad72[0x1e];

    __forceinline const hkTransformf& getTransform() const { return m_transform; }
};

class bhkNPCollisionObject
{
public:
    bool HasInstance() const;
    const hknpBody* GetBody() const;
};

class bhkPickData
{
public:
    hknpRayCastQuery npCastQuery;

    __forceinline const hknpRayCastQuery& QQuery() const { return npCastQuery; }
    void AddAllCollectorRayHit(const hknpCollisionResult& arResult);
};

class hknpShapeQueryInterface
{
public:
    static __forceinline void castRay(
        const hknpRayCastQuery& query,
        const hknpShape& shape,
        const hkTransformf& shapeToWorld,
        hknpCollisionQueryCollector* collector)
    {
        hkMonitorStream* streamPtr = hkMonitorStream::getInstancePtr();
        if (streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(streamPtr->getEnd());
            h->m_commandAndMonitor = "TtCastRay";
            h->setTime();
            streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(streamPtr);

        hknpInplaceTriangleShape triangleShape(0.0f);
        hknpCollisionQueryContext queryContext(0, triangleShape.getTriangleShape());
        hknpQueryFilterData targetShapeFilterData;
        hknpShapeQueryInfo targetShapeInfo;
        targetShapeInfo.m_shapeToWorld = &shapeToWorld;

        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.m_direction.getComponent<3>());
        shape.castRayImpl(&queryContext, query, targetShapeFilterData, targetShapeInfo, collector);
    }
};

// src: PC_PDB_2019 0x140fda430  Projectile::PickSceneGraph::__l15::<lambda_3951ba7e7d986ceb1a09e2341f400625>::operator()
struct lambda_3951ba7e7d986ceb1a09e2341f400625
{
    bool& abIgnoreHead;
    bhkPickData& arPickData;
    bool& bhit;

    BSVisit::BSVisitControl operator()(bhkNPCollisionObject* apColObj) const;
};

BSVisit::BSVisitControl lambda_3951ba7e7d986ceb1a09e2341f400625::operator()(bhkNPCollisionObject* apColObj) const
{
    if (apColObj && apColObj->HasInstance())
    {
        const hknpBody* pBody = apColObj->GetBody();
        if (pBody)
        {
            CFilter filter(pBody->m_collisionFilterInfo);
            if (filter.QBipLayer() && !filter.QNoCollision() && (!abIgnoreHead || filter.GetBipedPart() != P_HEAD))
            {
                hkVector4f localStart;
                localStart.setTransformedInversePos(pBody->getTransform(), arPickData.QQuery().m_ray.m_origin);

                hkVector4f worldEnd;
                hkcdRay_getEndPoint(arPickData.QQuery().m_ray, worldEnd);
                hkVector4f localEnd;
                localEnd.setTransformedInversePos(pBody->getTransform(), worldEnd);

                hknpRayCastQuery query(localStart, localEnd);
                hknpClosestHitCollector collector;
                hknpShapeQueryInterface::castRay(query, *pBody->m_shape, pBody->getTransform(), &collector);

                if (collector.m_hasHit)
                {
                    hknpCollisionResult result = collector.m_hit;
                    result.m_hitBodyInfo.m_bodyId = pBody->m_id;
                    result.m_hitBodyInfo.m_shapeMaterialId = pBody->m_materialId;
                    result.m_hitBodyInfo.m_shapeCollisionFilterInfo = pBody->m_collisionFilterInfo;
                    result.m_hitBodyInfo.m_shapeUserData = pBody->m_shape->m_userData;
                    result.m_queryBodyInfo.m_shapeUserData = reinterpret_cast<unsigned __int64>(apColObj);
                    arPickData.AddAllCollectorRayHit(result);
                    bhit = true;
                }
            }
        }
    }
    return BSVisit::Continue;
}
}   // namespace f4m_140fda430
