// src/f4staging/f4blk_140820000_3_f4_mhkvolatile-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "Actor.h"
#include "AIProcess.h"

// @f4 0x140823860
#pragma push_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140823860 {
#define HKVOLATILE_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static __forceinline void f4_copyTrans64(NiTransform& d, const NiTransform& s)
{
    __m128 v0 = _mm_load_ps((const float*)&s.m_Rotate.m_pEntry[0]);
    __m128 v1 = _mm_load_ps((const float*)&s.m_Rotate.m_pEntry[1]);
    __m128 v2 = _mm_load_ps((const float*)&s.m_Rotate.m_pEntry[2]);
    __m128 v3 = _mm_load_ps((const float*)&s.m_Translate);
    _mm_store_ps((float*)&d.m_Rotate.m_pEntry[0], v0);
    _mm_store_ps((float*)&d.m_Rotate.m_pEntry[1], v1);
    _mm_store_ps((float*)&d.m_Rotate.m_pEntry[2], v2);
    _mm_store_ps((float*)&d.m_Translate, v3);
}

// Private stand-ins for the engine and hknp types the camera query touches (layouts from the 2019 PDB).
class hknpBody;
class hknpCollisionFilter;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
class hknpCollisionQueryDispatcherBase;
class hknpCollisionQueryCollector;

// Per-thread Havok timer stream (hkMonitorStream::m_instance is a thread-local slot).
extern unsigned long DAT_145b02f18;

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        __forceinline void setTime() { m_time0 = (hkUint32)__rdtsc(); }

        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static __forceinline hkMonitorStream* getInstancePtr() { return (hkMonitorStream*)TlsGetValue(DAT_145b02f18); }
    __forceinline hkBool32 memoryAvailable() const { return m_end < m_capacityMinus16; }
    __forceinline char* getEnd() const { return m_end; }
    __forceinline void setEnd(char* end) { m_end = end; }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

// Scoped timer: begins a "Tt" block on construction and closes it with "Et" on destruction.
class hkTimeBlock
{
public:
    __forceinline hkTimeBlock(const char* name) : m_stream(hkMonitorStream::getInstancePtr())
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = name;
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    __forceinline ~hkTimeBlock()
    {
        if (m_stream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* h = (hkMonitorStream::TimerCommand*)m_stream->getEnd();
            h->m_commandAndMonitor = "Et";
            h->setTime();
            m_stream->setEnd((char*)(h + 1));
        }
    }
    hkMonitorStream* m_stream;
};

class hknpShape : public hkReferencedObject
{
public:
    hknpShape(hkReal radius)
    {
        m_properties = 0;
        m_flags = 0x111;
        m_numShapeKeyBits = 0;
        m_dispatchType = 1;
        m_userData = 0;
        m_convexRadius = radius;
    }

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_unk28;
};

class hknpConvexShape : public hknpShape
{
public:
    hknpConvexShape(hkReal radius) : hknpShape(radius)
    {
        m_verticesOffset = 0x10;
        m_numVertices = 4;
    }

    hkUint16 m_numVertices;
    hkUint16 m_verticesOffset;
    hkUint32 m_unk34;
    hkUint64 m_unk38;
};

class hknpSphereShape : public hknpConvexShape
{
public:
    virtual ~hknpSphereShape();

    hknpSphereShape(hkVector4fParameter center, hkReal radius) : hknpConvexShape(radius)
    {
        m_inlineVertices[0] = center;
        m_inlineVertices[1] = center;
        m_inlineVertices[2] = center;
        m_inlineVertices[3] = center;
        m_inlineVertices[0].setInt24W(0);
        m_inlineVertices[1].setInt24W(0);
        m_inlineVertices[2].setInt24W(0);
        m_inlineVertices[3].setInt24W(0);
    }

    hkVector4f m_inlineVertices[4];
};

struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext();
    ~hknpCollisionQueryContext()
    {
        if (!m_externallyAllocatedTriangles)
        {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hkReferencedObject* m_queryTriangle;
    hkReferencedObject* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpQueryFilterData
{
    hknpQueryFilterData() : m_materialId(0xffff), m_collisionFilterInfo(0), m_userData(0) {}

    hkUint16 m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 m_key;
    int m_size;
};

struct hkConvexRadius
{
    hkConvexRadius() : m_value(0.0f) {}
    hkConvexRadius& operator=(float f) { m_value = f; return *this; }
    operator float() const { return m_value; }
    float m_value;
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale = hkVector4f(1.0f, 1.0f, 1.0f, 1.0f);
        m_shapeScaleOffset.setZero();
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& o)
    {
        m_shapeScale = o.m_shapeScale;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_body = o.m_body;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
    }
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o, const hkTransformf* p)
    {
        m_shapeScale = o.m_shapeScale;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_body = o.m_body;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
        m_shapeToWorld = p;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyMask = o.m_shapeKeyMask;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
    }

    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkConvexRadius m_shapeConvexRadius;
    unsigned int m_shapeIsScaled;
    unsigned int m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQuery
{
    hknpCollisionQuery() { m_filter = 0; m_levelOfDetail = 0; }

    const hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hknpClosestPointsQuery(const hknpShape& shape, float maxDistance) : m_shape(&shape), m_maxDistance(maxDistance), m_body(0) {}

    const hknpShape* m_shape;
    hkPadSpu<float> m_maxDistance;
    const hknpBody* m_body;
};

struct hknpShapeCastQuery;

struct hknpCollisionResult
{
    struct BodyInfo
    {
        void reset()
        {
            m_bodyId = 0x7fffffff;
            m_shapeKey = 0xffffffff;
            m_shapeMaterialId = 0xffff;
            m_shapeCollisionFilterInfo = 0;
            m_shapeUserData = 0;
        }

        hkUint32 m_bodyId;
        hkUint16 m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkUint32 m_shapeCollisionFilterInfo;
        hkUint64 m_shapeUserData;
    };

    void clear()
    {
        m_queryType = 0;
        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e+38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
        m_hitResult = 0;
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<hkReal> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    hkPadSpu<hkUint32> m_hitResult;
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() { m_earlyOutHitFraction = hkSimdReal::getConstant<HK_QUADREAL_HIGH>(); }

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector
{
public:
    hknpClosestHitCollector() { reset(); }
    virtual void reset()
    {
        hknpCollisionQueryCollector::reset();
        m_hit.clear();
        m_hasHit = false;
    }
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;

    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* hitCollector,
    hknpCollisionQueryCollector* startPointCollector);

namespace anon_140060f60
{
    namespace hknpClosestPointFuncs
    {
        void convexVsConvex_1408247c0(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
            const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
    }
}

void FUN_140824780(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);
void FUN_140824790(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140825120(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140825140(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140825160(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140825180(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408251a0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408251c0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408251e0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140825200(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140825220(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140825460(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408257a0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140826f60(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408270e0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140827260(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408273e0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140827560(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408276e0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140827860(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408279e0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140828c00(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140828600(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_1408288d0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140829d80(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140829860(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_140829af0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_14082ae00(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_14082a820(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);
void FUN_14082aae0(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*);

void FUN_1408247a0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1408247b0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140825810(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140826ec0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1408281c0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140826dd0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140827b60(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140826e70(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140827fa0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140826f10(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1408283e0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140826e20(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140827d80(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082a570(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082a000(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082a2b0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140829550(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_140828ed0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_1408291d0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082b6f0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082b0c0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
void FUN_14082b3b0(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*,
    const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    enum { NUM_SHAPE_TYPES = 20, NUM_DISPATCH_TYPES = 11 };
    enum DispatchType { NONE = 0, CONVEX = 1, COMPRESSED_MESH = 2, EXTERN_MESH = 3, STATIC_COMPOUND = 4,
        DYNAMIC_COMPOUND = 5, HEIGHT_FIELD = 6, LOD = 7, MASKED = 8, SCALED_CONVEX = 9, USER = 10 };

    void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector) const;

    int m_shapeTypeToDispatchType[NUM_SHAPE_TYPES];
    ClosestPointsFunc m_closestPointsFuncs[NUM_DISPATCH_TYPES][NUM_DISPATCH_TYPES];
    ShapeCastFunc m_shapeCastFuncs[NUM_DISPATCH_TYPES][NUM_DISPATCH_TYPES];
};

// Q14: the dispatch type of each shape type, as the Havok dispatcher's inline constructor maps them
inline int getDispatchType(int shapeType)
{
    switch (shapeType)
    {
    case 15: return 0;
    case 0: case 1: case 2: case 3: case 4: return 1;
    case 5: return 2;
    case 6: return 3;
    case 7: return 4;
    case 8: return 5;
    case 9: case 10: return 6;
    case 16: case 17: case 18: case 19: return 10;
    case 14: return 7;
    case 12: case 13: return 8;
    case 11: return 9;
    default: return 11;
    }
}

// Q14: the Havok collision query dispatcher with its function tables, filled by its constructor (out of line at
// 0x140236e50 in another unit, inline here); a type pair is set up only when both of its dispatch types are enabled
class hknpCollisionQueryDispatcher : public hknpCollisionQueryDispatcherBase
{
public:
    static bool isEnabled(hkUint32 enabledTypes, hkUint32 typeBits) { return (enabledTypes & typeBits) == typeBits; }

    __forceinline hknpCollisionQueryDispatcher(hkUint32 enabledTypes = 0xffffffff)
    {
        for (int i = 0; i < NUM_SHAPE_TYPES; i++)
        {
            int type;
            switch (i)
            {
            case 15: type = NONE; break;
            case 0: case 1: case 2: case 3: case 4: type = CONVEX; break;
            case 5: type = COMPRESSED_MESH; break;
            case 6: type = EXTERN_MESH; break;
            case 7: type = STATIC_COMPOUND; break;
            case 8: type = DYNAMIC_COMPOUND; break;
            case 9: case 10: type = HEIGHT_FIELD; break;
            case 16: case 17: case 18: case 19: type = USER; break;
            case 14: type = LOD; break;
            case 12: case 13: type = MASKED; break;
            case 11: type = SCALED_CONVEX; break;
            default: type = NUM_DISPATCH_TYPES; break;
            }
            m_shapeTypeToDispatchType[i] = type;
        }

        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            for (int j = 0; j < NUM_DISPATCH_TYPES; j++)
            {
                if (isEnabled(enabledTypes, (1u << i) | (1u << j)))
                    m_closestPointsFuncs[i][j] = FUN_140824780;
            }
            m_closestPointsFuncs[i][NONE] = FUN_140824790;
            m_closestPointsFuncs[NONE][i] = FUN_140824790;
        }
        if (isEnabled(enabledTypes, 1 << CONVEX))
        {
            m_closestPointsFuncs[CONVEX][CONVEX] = anon_140060f60::hknpClosestPointFuncs::convexVsConvex_1408247c0;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << COMPRESSED_MESH)))
        {
            m_closestPointsFuncs[CONVEX][COMPRESSED_MESH] = FUN_140825120;
            m_closestPointsFuncs[COMPRESSED_MESH][CONVEX] = FUN_1408270e0;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << EXTERN_MESH)))
        {
            m_closestPointsFuncs[CONVEX][EXTERN_MESH] = FUN_140825140;
            m_closestPointsFuncs[EXTERN_MESH][CONVEX] = FUN_1408273e0;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << STATIC_COMPOUND)))
        {
            m_closestPointsFuncs[CONVEX][STATIC_COMPOUND] = FUN_140825180;
            m_closestPointsFuncs[STATIC_COMPOUND][CONVEX] = FUN_1408276e0;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[CONVEX][DYNAMIC_COMPOUND] = FUN_1408251a0;
            m_closestPointsFuncs[DYNAMIC_COMPOUND][CONVEX] = FUN_140827260;
        }
        if (isEnabled(enabledTypes, (1 << CONVEX) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[CONVEX][HEIGHT_FIELD] = FUN_140825160;
            m_closestPointsFuncs[HEIGHT_FIELD][CONVEX] = FUN_140827560;
        }
        if (isEnabled(enabledTypes, 1 << COMPRESSED_MESH))
        {
            m_closestPointsFuncs[COMPRESSED_MESH][COMPRESSED_MESH] = FUN_1408251c0;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[HEIGHT_FIELD][COMPRESSED_MESH] = FUN_1408251e0;
            m_closestPointsFuncs[COMPRESSED_MESH][HEIGHT_FIELD] = FUN_1408279e0;
        }
        if (isEnabled(enabledTypes, 1 << HEIGHT_FIELD))
        {
            m_closestPointsFuncs[HEIGHT_FIELD][HEIGHT_FIELD] = FUN_140825200;
        }
        if (isEnabled(enabledTypes, 1 << EXTERN_MESH))
        {
            m_closestPointsFuncs[EXTERN_MESH][EXTERN_MESH] = FUN_140825220;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << EXTERN_MESH)))
        {
            m_closestPointsFuncs[EXTERN_MESH][COMPRESSED_MESH] = FUN_140825220;
            m_closestPointsFuncs[COMPRESSED_MESH][EXTERN_MESH] = FUN_140827860;
        }
        if (isEnabled(enabledTypes, (1 << EXTERN_MESH) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[EXTERN_MESH][HEIGHT_FIELD] = FUN_140825220;
            m_closestPointsFuncs[HEIGHT_FIELD][EXTERN_MESH] = FUN_140827860;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << STATIC_COMPOUND)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][COMPRESSED_MESH] = FUN_140825460;
            m_closestPointsFuncs[COMPRESSED_MESH][STATIC_COMPOUND] = FUN_140826f60;
        }
        if (isEnabled(enabledTypes, (1 << EXTERN_MESH) | (1 << STATIC_COMPOUND)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][EXTERN_MESH] = FUN_140825460;
            m_closestPointsFuncs[EXTERN_MESH][STATIC_COMPOUND] = FUN_140826f60;
        }
        if (isEnabled(enabledTypes, (1 << STATIC_COMPOUND) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][HEIGHT_FIELD] = FUN_140825460;
            m_closestPointsFuncs[HEIGHT_FIELD][STATIC_COMPOUND] = FUN_140826f60;
        }
        if (isEnabled(enabledTypes, 1 << STATIC_COMPOUND))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][STATIC_COMPOUND] = FUN_1408257a0;
        }
        if (isEnabled(enabledTypes, (1 << STATIC_COMPOUND) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[STATIC_COMPOUND][DYNAMIC_COMPOUND] = FUN_1408257a0;
        }
        if (isEnabled(enabledTypes, (1 << COMPRESSED_MESH) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][COMPRESSED_MESH] = FUN_140825460;
            m_closestPointsFuncs[COMPRESSED_MESH][DYNAMIC_COMPOUND] = FUN_140826f60;
        }
        if (isEnabled(enabledTypes, (1 << EXTERN_MESH) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][EXTERN_MESH] = FUN_140825460;
            m_closestPointsFuncs[EXTERN_MESH][DYNAMIC_COMPOUND] = FUN_140826f60;
        }
        if (isEnabled(enabledTypes, (1 << STATIC_COMPOUND) | (1 << DYNAMIC_COMPOUND)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][STATIC_COMPOUND] = FUN_1408257a0;
        }
        if (isEnabled(enabledTypes, 1 << DYNAMIC_COMPOUND))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][DYNAMIC_COMPOUND] = FUN_1408257a0;
        }
        if (isEnabled(enabledTypes, (1 << DYNAMIC_COMPOUND) | (1 << HEIGHT_FIELD)))
        {
            m_closestPointsFuncs[DYNAMIC_COMPOUND][HEIGHT_FIELD] = FUN_140825460;
            m_closestPointsFuncs[HEIGHT_FIELD][DYNAMIC_COMPOUND] = FUN_140826f60;
        }
        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            if (isEnabled(enabledTypes, (1 << i) | (1 << MASKED)))
            {
                m_closestPointsFuncs[MASKED][i] = FUN_140829d80;
                m_closestPointsFuncs[i][MASKED] = FUN_140829860;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << LOD)))
            {
                m_closestPointsFuncs[LOD][i] = FUN_140828c00;
                m_closestPointsFuncs[i][LOD] = FUN_140828600;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << SCALED_CONVEX)))
            {
                m_closestPointsFuncs[SCALED_CONVEX][i] = FUN_14082ae00;
                m_closestPointsFuncs[i][SCALED_CONVEX] = FUN_14082a820;
            }
        }
        if (isEnabled(enabledTypes, 1 << MASKED))
        {
            m_closestPointsFuncs[MASKED][MASKED] = FUN_140829af0;
        }
        if (isEnabled(enabledTypes, 1 << LOD))
        {
            m_closestPointsFuncs[LOD][LOD] = FUN_1408288d0;
        }
        if (isEnabled(enabledTypes, 1 << SCALED_CONVEX))
        {
            m_closestPointsFuncs[SCALED_CONVEX][SCALED_CONVEX] = FUN_14082aae0;
        }

        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            for (int j = 0; j < NUM_DISPATCH_TYPES; j++)
            {
                if (isEnabled(enabledTypes, (1u << i) | (1u << j)))
                    m_shapeCastFuncs[i][j] = FUN_1408247a0;
            }
            m_shapeCastFuncs[i][NONE] = FUN_1408247b0;
            m_shapeCastFuncs[NONE][i] = FUN_1408247b0;
        }
        if (isEnabled(enabledTypes, 1 << CONVEX))
        {
            m_shapeCastFuncs[CONVEX][CONVEX] = FUN_140825810;
        }
        if (isEnabled(enabledTypes, 1 << HEIGHT_FIELD))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << HEIGHT_FIELD)))
                {
                    m_shapeCastFuncs[HEIGHT_FIELD][CONVEX] = FUN_1408281c0;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << HEIGHT_FIELD)))
                {
                    m_shapeCastFuncs[i][HEIGHT_FIELD] = FUN_140826ec0;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << COMPRESSED_MESH))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << COMPRESSED_MESH)))
                {
                    m_shapeCastFuncs[COMPRESSED_MESH][CONVEX] = FUN_140827b60;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << COMPRESSED_MESH)))
                {
                    m_shapeCastFuncs[i][COMPRESSED_MESH] = FUN_140826dd0;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << EXTERN_MESH))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << EXTERN_MESH)))
                {
                    m_shapeCastFuncs[EXTERN_MESH][CONVEX] = FUN_140827fa0;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << EXTERN_MESH)))
                {
                    m_shapeCastFuncs[i][EXTERN_MESH] = FUN_140826e70;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << STATIC_COMPOUND))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << STATIC_COMPOUND)))
                {
                    m_shapeCastFuncs[STATIC_COMPOUND][CONVEX] = FUN_1408283e0;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << STATIC_COMPOUND)))
                {
                    m_shapeCastFuncs[i][STATIC_COMPOUND] = FUN_140826f10;
                }
            }
        }
        if (isEnabled(enabledTypes, 1 << DYNAMIC_COMPOUND))
        {
            for (int i = 0; i < USER; i++)
            {
                if (i == CONVEX && isEnabled(enabledTypes, (1 << CONVEX) | (1 << DYNAMIC_COMPOUND)))
                {
                    m_shapeCastFuncs[DYNAMIC_COMPOUND][CONVEX] = FUN_140827d80;
                }
                if (isEnabled(enabledTypes, (1 << i) | (1 << DYNAMIC_COMPOUND)))
                {
                    m_shapeCastFuncs[i][DYNAMIC_COMPOUND] = FUN_140826e20;
                }
            }
        }
        for (int i = 0; i < NUM_DISPATCH_TYPES; i++)
        {
            if (isEnabled(enabledTypes, (1 << i) | (1 << MASKED)))
            {
                m_shapeCastFuncs[MASKED][i] = FUN_14082a570;
                m_shapeCastFuncs[i][MASKED] = FUN_14082a000;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << LOD)))
            {
                m_shapeCastFuncs[LOD][i] = FUN_140829550;
                m_shapeCastFuncs[i][LOD] = FUN_140828ed0;
            }
            if (isEnabled(enabledTypes, (1 << i) | (1 << SCALED_CONVEX)))
            {
                m_shapeCastFuncs[SCALED_CONVEX][i] = FUN_14082b6f0;
                m_shapeCastFuncs[i][SCALED_CONVEX] = FUN_14082b0c0;
            }
        }
        if (isEnabled(enabledTypes, 1 << MASKED))
        {
            m_shapeCastFuncs[MASKED][MASKED] = FUN_14082a2b0;
        }
        if (isEnabled(enabledTypes, 1 << LOD))
        {
            m_shapeCastFuncs[LOD][LOD] = FUN_1408291d0;
        }
        if (isEnabled(enabledTypes, 1 << SCALED_CONVEX))
        {
            m_shapeCastFuncs[SCALED_CONVEX][SCALED_CONVEX] = FUN_14082b3b0;
        }
    }
};

class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b(); virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d(); virtual void vf1e(); virtual void vf1f(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf2a(); virtual void vf2b(); virtual void vf2c(); virtual void vf2d(); virtual void vf2e(); virtual void vf2f(); virtual void vf30(); virtual void vf31(); virtual void vf32();
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;   // 0x198
    virtual void vf34(); virtual void vf35(); virtual void vf36();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;                    // 0x1b8
    virtual void vf38(); virtual void vf39(); virtual void vf3a(); virtual void vf3b(); virtual void vf3c(); virtual void vf3d(); virtual void vf3e(); virtual void vf3f();
    virtual void* GetCharacterProxy() const;                                            // 0x200

    hknpShape* GetShape() const;

    hkUint64 unk008; hkUint64 unk010; hkUint64 unk018; hkUint64 unk020; hkUint64 unk028; hkUint64 unk030; hkUint64 unk038;
    hkUint64 unk040; hkUint64 unk048; hkUint64 unk050; hkUint64 unk058; hkUint64 unk060; hkUint64 unk068; hkUint64 unk070; hkUint64 unk078;
    hkUint64 unk080; hkUint64 unk088; hkUint64 unk090; hkUint64 unk098; hkUint64 unk0a0; hkUint64 unk0a8; hkUint64 unk0b0; hkUint64 unk0b8;
    hkUint64 unk0c0; hkUint64 unk0c8; hkUint64 unk0d0; hkUint64 unk0d8; hkUint64 unk0e0; hkUint64 unk0e8; hkUint64 unk0f0; hkUint64 unk0f8;
    hkUint64 unk100; hkUint64 unk108; hkUint64 unk110; hkUint64 unk118; hkUint64 unk120; hkUint64 unk128; hkUint64 unk130; hkUint64 unk138;
    hkUint64 unk140; hkUint64 unk148; hkUint64 unk150; hkUint64 unk158; hkUint64 unk160; hkUint64 unk168; hkUint64 unk170; hkUint64 unk178;
    hkUint64 unk180; hkUint64 unk188; hkUint64 unk190; hkUint64 unk198; hkUint64 unk1a0; hkUint64 unk1a8; hkUint64 unk1b0; hkUint64 unk1b8;
    hkUint64 unk1c0; hkUint64 unk1c8; hkUint64 unk1d0; hkUint64 unk1d8; hkUint64 unk1e0; hkUint64 unk1e8; hkUint64 unk1f0; hkUint64 unk1f8;
    hkUint64 unk200; hkUint64 unk208; hkUint64 unk210; hkUint64 unk218; hkUint64 unk220; hkUint64 unk228; hkUint64 unk230; hkUint64 unk238;
    hkUint64 unk240; hkUint64 unk248; hkUint64 unk250; hkUint64 unk258; hkUint64 unk260; hkUint64 unk268; hkUint64 unk270; hkUint64 unk278;
    hkUint64 unk280; hkUint64 unk288; hkUint64 unk290; hkUint64 unk298; hkUint64 unk2a0; hkUint64 unk2a8; hkUint64 unk2b0; hkUint64 unk2b8;
    hkUint64 unk2c0; hkUint64 unk2c8; hkUint64 unk2d0; hkUint64 unk2d8; hkUint64 unk2e0; hkUint64 unk2e8; hkUint64 unk2f0; hkUint64 unk2f8;
    hkUint32 uiFlagsLow : 11;   // 0x300
    hkUint32 bNoCollision : 1;
    hkUint32 uiFlagsHigh : 20;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();

    hkUint64 unk08; hkUint64 unk10; hkUint64 unk18; hkUint64 unk20; hkUint64 unk28;
    NiTransform m_kLocal;   // 0x30
    NiTransform m_kWorld;   // 0x70
};

// Q14: the reference's virtual interface up to its 3D accessor (slot 0x458)
class TESObjectREFRVirtuals
{
public:
    virtual ~TESObjectREFRVirtuals();
    virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09(); virtual void vf0a(); virtual void vf0b(); virtual void vf0c(); virtual void vf0d(); virtual void vf0e(); virtual void vf0f(); virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19(); virtual void vf1a(); virtual void vf1b(); virtual void vf1c(); virtual void vf1d(); virtual void vf1e(); virtual void vf1f(); virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29(); virtual void vf2a(); virtual void vf2b(); virtual void vf2c(); virtual void vf2d(); virtual void vf2e(); virtual void vf2f(); virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39(); virtual void vf3a(); virtual void vf3b(); virtual void vf3c(); virtual void vf3d(); virtual void vf3e(); virtual void vf3f(); virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44(); virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49(); virtual void vf4a(); virtual void vf4b(); virtual void vf4c(); virtual void vf4d(); virtual void vf4e(); virtual void vf4f(); virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54(); virtual void vf55(); virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf5a(); virtual void vf5b(); virtual void vf5c(); virtual void vf5d(); virtual void vf5e(); virtual void vf5f(); virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64(); virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68(); virtual void vf69(); virtual void vf6a(); virtual void vf6b(); virtual void vf6c(); virtual void vf6d(); virtual void vf6e(); virtual void vf6f(); virtual void vf70(); virtual void vf71(); virtual void vf72(); virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76(); virtual void vf77(); virtual void vf78(); virtual void vf79(); virtual void vf7a(); virtual void vf7b(); virtual void vf7c(); virtual void vf7d(); virtual void vf7e(); virtual void vf7f(); virtual void vf80(); virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84(); virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88(); virtual void vf89(); virtual void vf8a();
    virtual NiAVObject* Get3D(bool abFirstPerson) const;   // 0x458
};

class PlayerCamera
{
public:
    NiPoint3 FUN_14124a6f0() const;   // Get3rdPersonRootOffset
};

bhkCharacterController* FUN_140d73a00(const Actor* apActor);   // Actor::GetCharController
NiAVObject* FUN_140e78520(AIProcess* apProcess);                // AIProcess::GetTorsoNode
NiPoint3 FUN_14124a6f0(const PlayerCamera* apCamera);           // PlayerCamera::Get3rdPersonRootOffset

extern Actor* DAT_145aa4388;            // the player
extern PlayerCamera* DAT_1458ceb28;     // PlayerCamera::pinstanceS
extern const float DAT_145a58970;       // fBS2HkScaleSC
extern const float DAT_14374c548;       // the torso keep-out radius

namespace CameraCaster
{
    bool KeepOutOfCharacter(Actor* apActor, NiPoint3& arPoint, float afRadius, float afScaleOffset);
}

// src: PC_PDB_2019 0x140823860
bool CameraCaster::KeepOutOfCharacter(Actor* apActor, NiPoint3& arPoint, float afRadius, float afScaleOffset)
{
    bool bResult = false;

    bhkCharacterController* pController = FUN_140d73a00(apActor);
    if (!pController)
    {
        pController = FUN_140d73a00(DAT_145aa4388);
        if (!pController)
            return bResult;
    }

    if ((bool)pController->bNoCollision && apActor->pCurrentProcess && FUN_140e78520(apActor->pCurrentProcess))
    {
        NiPoint3 kDiff = arPoint - FUN_140e78520(apActor->pCurrentProcess)->m_kWorld.m_Translate;
        if (kDiff.Dot(kDiff) < DAT_14374c548 * DAT_14374c548)
            bResult = true;
        return bResult;
    }

    hkVector4f controllerPos;
    hkVector4f cameraPos;
    NiTransform localTrans;
    NiAVObject* p3D = apActor ? reinterpret_cast<TESObjectREFRVirtuals*>(apActor)->Get3D(false) : 0;
    if (p3D)
    {
        NiPoint3 rootOffset = DAT_1458ceb28->FUN_14124a6f0();
        f4_copyTrans64(localTrans, p3D->m_kLocal);
        NiPoint3 kRot = localTrans.m_Rotate * rootOffset;
        NiPoint3 kCamera(arPoint.x, arPoint.y, arPoint.z);
        kCamera -= kRot;
        kCamera *= DAT_145a58970;
        cameraPos(0) = kCamera.x;
        cameraPos(1) = kCamera.y;
        cameraPos(2) = kCamera.z;
    }
    else
    {
        cameraPos(0) = DAT_145a58970 * arPoint.x;
        cameraPos(1) = DAT_145a58970 * arPoint.y;
        cameraPos(2) = DAT_145a58970 * arPoint.z;
    }
    cameraPos(3) = 0.0f;

    pController->GetPositionImpl(controllerPos, false);
    if (pController->GetCharacterProxy())
    {
        __declspec(align(16)) hkUint8 shapeBuffer[0x100];
        hknpSphereShape* pShape = new (shapeBuffer) hknpSphereShape(hkVector4f::getConstant<HK_QUADREAL_0>(), afRadius);
        pShape->setMemorySizeAndFlags(0);

        hkTransformf sphereTransform;
        sphereTransform.getRotation().setIdentity();
        sphereTransform.setTranslation(cameraPos);

        hknpCollisionQueryDispatcher dispatcher;
        hknpCollisionQueryContext queryContext;
        queryContext.m_dispatcher = &dispatcher;

        hknpShapeQueryInfo queryShapeInfo;
        hknpClosestPointsQuery query(*pShape, 0.0f);

        const hknpShape* pTargetShape = pController->GetShape();
        hknpQueryFilterData targetShapeFilterData;
        hkTransformf targetShapeTransf;
        pController->GetTransformImpl(targetShapeTransf);

        hknpShapeQueryInfo targetShapeInfo;
        hknpClosestHitCollector col;
        {
            hkTimeBlock timer("TtGetClosestPoints");

const hknpShapeQueryInfo& q0 = queryShapeInfo;
const hknpShapeQueryInfo& q1 = q0;
const hknpShapeQueryInfo& q2 = q1;
const hknpShapeQueryInfo& q3 = q2;
const hknpShapeQueryInfo& q4 = q3;
            hknpShapeQueryInfo queryInfo(q4, &sphereTransform);
            queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;

const hknpShapeQueryInfo& t0 = targetShapeInfo;
const hknpShapeQueryInfo& t1 = t0;
const hknpShapeQueryInfo& t2 = t1;
const hknpShapeQueryInfo& t3 = t2;
const hknpShapeQueryInfo& t4 = t3;
            hknpShapeQueryInfo targetInfo(t4, &targetShapeTransf);
            targetInfo.m_shapeConvexRadius = pTargetShape->m_convexRadius;

            hkTransformf queryToTarget;
            queryToTarget._setMulInverseMul(targetShapeTransf, sphereTransform);

            hkSimdReal maxDistance;
            maxDistance.setFromFloat(query.m_maxDistance);
            col.m_earlyOutHitFraction.setMin(col.m_earlyOutHitFraction, maxDistance);

            queryContext.m_dispatcher->getClosestPoints(&queryContext, query, queryInfo, pTargetShape,
                targetShapeFilterData, targetInfo, queryToTarget, false, &col);
        }
        bResult = col.m_hasHit;
    }
    return bResult;
}
}   // namespace f4m_140823860
#pragma pop_macro("HKVOLATILE_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
