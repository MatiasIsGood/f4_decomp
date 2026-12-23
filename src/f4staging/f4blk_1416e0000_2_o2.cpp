// src/f4staging/f4blk_1416e0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <Windows.h>

// @f4 0x1416e24c0
namespace f4m_1416e24c0 {
// src: PC_PDB_2019 0x1416e24c0

// The shape query types are not part of the shared headers, so only what this forwarder needs is
// declared here.

struct hknpCollisionQueryContext
{
};

struct hknpPointQuery
{
};

struct hknpQueryFilterData
{
};

struct hknpShapeQueryInfo
{
};

class hknpCollisionQueryCollector
{
};

class hknpShape
{
public:
    virtual ~hknpShape();
};

class hknpShapeUtil
{
public:
    static void queryPointUsingSphereShape(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                           const hknpShape* shape, const hknpQueryFilterData& filterData,
                                           const hknpShapeQueryInfo& queryInfo,
                                           hknpCollisionQueryCollector* collector);
};

class hknpScaledConvexShapeBase : public hknpShape
{
public:
    virtual void queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& queryInfo,
                                hknpCollisionQueryCollector* collector) const;
};

void hknpScaledConvexShapeBase::queryPointImpl(hknpCollisionQueryContext* context, const hknpPointQuery& query,
                                               const hknpQueryFilterData& filterData,
                                               const hknpShapeQueryInfo& queryInfo,
                                               hknpCollisionQueryCollector* collector) const
{
    hknpShapeUtil::queryPointUsingSphereShape(context, query, this, filterData, queryInfo, collector);
}
}   // namespace f4m_1416e24c0

// @f4 0x1416e24e0
namespace f4m_1416e24e0 {
struct hknpCollisionQuery_1416e24e0 { unsigned char pad[0x20]; };
struct hknpAabbQuery_1416e24e0 : hknpCollisionQuery_1416e24e0 { hkAabb m_aabb; };
struct hknpShapeQueryInfo_1416e24e0 { unsigned char pad[0x18]; unsigned int m_key; };
struct hknpQueryFilterData_1416e24e0 {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
};
struct hknpCollisionQueryContext_1416e24e0 { void* m_dispatcher; };

struct FilterInput_1416e24e0 {
    hkUint16 m_materialId;
    unsigned char pad02[2];
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;
    hkUint64 m_body;
    hkUint64 m_rootShape;
    hkUint64 m_parentShape;
    hkUint32 m_shapeKeyPath;
    unsigned char pad2c[4];
    const void* m_shape;
};

struct Dispatcher_1416e24e0 {
    virtual void d0() {}
    virtual void d1() {}
    virtual void d2() {}
    virtual void d3() {}
    virtual void d4() {}
    virtual bool queryAabb(unsigned int type, bool aabbOnly,
        const FilterInput_1416e24e0& queryInput, const FilterInput_1416e24e0& targetInput) { return false; }
};
struct ShapeBase_1416e24e0 {
    virtual void s0() {}
    virtual void s1() {}
    virtual void s2() {}
    virtual void s3() {}
    virtual void s4() {}
    virtual void s5() {}
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const {}
    virtual void s7() {}
    virtual void s8() {}
};

struct hknpScaledConvexShapeBase : ShapeBase_1416e24e0 {
    virtual void queryAabbImpl(hknpCollisionQueryContext_1416e24e0* queryContext,
        const hknpAabbQuery_1416e24e0& query, const hknpShapeQueryInfo_1416e24e0& queryShapeInfo,
        const hknpQueryFilterData_1416e24e0& targetShapeFilterData,
        const hknpShapeQueryInfo_1416e24e0& targetShapeInfo,
        hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
};

extern hkTransformf DAT_143828620;
extern "C" void FUN_1417c4600(const hkAabb&, const hkAabb&, hkAabb*);

// src: PC_PDB_2019 0x1416e24e0
void hknpScaledConvexShapeBase::queryAabbImpl(hknpCollisionQueryContext_1416e24e0* queryContext,
    const hknpAabbQuery_1416e24e0& query, const hknpShapeQueryInfo_1416e24e0& queryShapeInfo,
    const hknpQueryFilterData_1416e24e0& targetShapeFilterData,
    const hknpShapeQueryInfo_1416e24e0& targetShapeInfo,
    hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const
{
    FilterInput_1416e24e0 targetSide;
    FilterInput_1416e24e0 querySide;
    hkAabb targetAabb;
    calcAabb(DAT_143828620, targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut) FUN_1417c4600(query.m_aabb, targetAabb, nmpInOut);
        return;
    }

    Dispatcher_1416e24e0* dispatcher = *(Dispatcher_1416e24e0**)&query;
    if (!dispatcher) goto appendHit;

    querySide.m_materialId = *(const hkUint16*)((const char*)&query + 8);
    querySide.m_collisionFilterInfo = *(const hkUint32*)((const char*)&query + 0xc);
    querySide.m_userData = *(const hkUint64*)((const char*)&query + 0x10);
    querySide.m_body = *(const hkUint64*)&queryShapeInfo;
    querySide.m_rootShape = *(const hkUint64*)((const char*)&queryShapeInfo + 8);
    querySide.m_parentShape = *(const hkUint64*)((const char*)&queryShapeInfo + 0x10);
    querySide.m_shapeKeyPath = *(const hkUint32*)((const char*)&queryShapeInfo + 0x18);
    querySide.m_shape = 0;

    targetSide.m_materialId = targetShapeFilterData.m_materialId;
    targetSide.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    targetSide.m_userData = targetShapeFilterData.m_userData;
    targetSide.m_body = *(const hkUint64*)&targetShapeInfo;
    targetSide.m_rootShape = *(const hkUint64*)((const char*)&targetShapeInfo + 8);
    targetSide.m_parentShape = *(const hkUint64*)((const char*)&targetShapeInfo + 0x10);
    targetSide.m_shapeKeyPath = *(const hkUint32*)((const char*)&targetShapeInfo + 0x18);
    targetSide.m_shape = this;

    if (!dispatcher->queryAabb(5, true, querySide, targetSide))
        return;

appendHit:
    hkUint32 key = targetShapeInfo.m_key;
    hits->pushBack(key);
}
}   // namespace f4m_1416e24e0

// @f4 0x1416e26a0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1416e26a0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    static __forceinline hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    hkUint32 m_serialAndIndex;
};

struct hknpMaterialId
{
    unsigned short m_value;
};

struct hknpShapeKeyPath
{
    hkUint32 m_key;
    int m_size;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpBody
{
public:
    hkTransformf m_transform;
    hkVector4f m_unknown40;
    hkVector4f m_unknown50;
    hknpBodyId m_id;
};

class hknpShape;
class hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<hkUint32> m_shapeIsScaled;
    hkPadSpu<hkUint32> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
};

struct hknpCollisionQueryType
{
    enum Enum { QUERY_AABB = 5 };
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        hkPadSpu<const hknpBody*> m_body;
        hkPadSpu<const hknpShape*> m_rootShape;
        hkPadSpu<const hknpShape*> m_parentShape;
        hkPadSpu<hkUint32> m_shapeKey;
        hkPadSpu<const hknpShape*> m_shape;
    };
    virtual ~hknpCollisionFilter();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint64 m_unknown18;
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkUint32 m_shapeKey;
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUint64> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkUint64 m_queryType;
};

class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void unknown08();
    virtual void unknown10();
    virtual void addHit(const hknpCollisionResult& hit);
};

struct hknpCollisionQueryContext;

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void unknown08();
    virtual void unknown10();
    virtual void unknown18();
    virtual void unknown20();
    virtual void unknown28();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;
    void* m_unknown08;
    void* m_unknown10;
    void* m_unknown18;
    void* m_unknown20;
    void* m_unknown28;
};

extern unsigned char DAT_143828620[];
extern "C" void FUN_1417c4600(const hkAabb&, const hkAabb&, hkAabb*);

static __forceinline void FUN_1416e26a0_addHit(const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                               const hknpQueryFilterData& targetShapeFilterData,
                                               const hknpShapeQueryInfo& targetShapeInfo,
                                               hknpCollisionQueryCollector* collector)
{
    const hkUint32 targetShapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
    const hknpBody* targetBody = targetShapeInfo.m_body;
    hknpCollisionResult hit;
    hit.m_position.setZero();
    hit.m_normal.setZero();
    hit.m_fraction = 3.40282e+38f;
    hit.m_queryBodyInfo.m_shapeKey = 0xffffffff;
    hit.m_queryType = hknpCollisionQueryType::QUERY_AABB;
    hit.m_queryBodyInfo.m_bodyId = queryShapeInfo.m_body ? queryShapeInfo.m_body->m_id : hknpBodyId::invalid();
    hit.m_queryBodyInfo.m_shapeMaterialId = query.m_filterData.m_materialId;
    hit.m_queryBodyInfo.m_shapeCollisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
    hit.m_queryBodyInfo.m_shapeUserData = query.m_filterData.m_userData;
    hit.m_hitBodyInfo.m_bodyId = targetBody ? targetBody->m_id : hknpBodyId::invalid();
    hit.m_hitBodyInfo.m_shapeKey = targetShapeKey;
    hit.m_hitBodyInfo.m_shapeMaterialId = targetShapeFilterData.m_materialId;
    hit.m_hitBodyInfo.m_shapeCollisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    hit.m_hitBodyInfo.m_shapeUserData = targetShapeFilterData.m_userData;

    collector->addHit(hit);
}

void FUN_1416e26a0(hknpShape* apThis, hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                   const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                   const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hkAabb* nmpInOut)
{
    hkAabb targetAabb;
    apThis->calcAabb(hkTransformf::getIdentity(), targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut)
        {
            FUN_1417c4600(query.m_aabb, targetAabb, nmpInOut);
        }
        return;
    }

    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData.m_materialId = query.m_filterData.m_materialId;
        shapeFilterInputA.m_filterData.m_collisionFilterInfo = query.m_filterData.m_collisionFilterInfo;
        shapeFilterInputA.m_filterData.m_userData = query.m_filterData.m_userData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = 0;

        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
        shapeFilterInputB.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
        shapeFilterInputB.m_filterData.m_userData = targetShapeFilterData.m_userData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = apThis;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
        {
            return;
        }
    }

    FUN_1416e26a0_addHit(query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace f4m_1416e26a0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1416e28a0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416e28a0 {
#define g_vectorfConstants DAT_143828450

struct hkDiagonalizedMassProperties;
class hkRefCountedProperties;
class hknpShapeSignals;
struct hknpShapeType { enum Enum : int; };
class hkcdVertex : public hkVector4f {};

class hknpShape : public hkReferencedObject {
public:
    struct MassConfig {
        enum Quality { QUALITY_LOW, QUALITY_MEDIUM, QUALITY_HIGH };
        Quality m_quality;
        hkReal m_massOrNegativeDensity;
        hkReal m_inertiaFactor;
    };

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabb) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual const hkcdVertex* getSupportVertices(hkcdVertex* vertices, int capacity) const;
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;

protected:
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUlong m_userData;
    hkRefCountedProperties* m_properties;
    hkUint8 m_shapeState[8];
};

class hknpConvexShape : public hknpShape {};
class hknpDecoratorShape : public hknpShape {
protected:
    const hknpShape* m_childShape;
};

class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    virtual void buildMassProperties(const MassConfig& config, hkDiagonalizedMassProperties& massProperties) const;
};

struct hknpConvexShapeUtil {
    static int getNumberOfUniqueVertices(const hknpConvexShape* shape);
};

struct hknpShapeUtil {
    static hkResult buildHullMassProperties(const hknpShape::MassConfig& config, const hkVector4f* vertices,
                                            int numVertices, hkReal radius, hkDiagonalizedMassProperties& massProperties);
    static hkResult buildAabbMassProperties(const hknpShape::MassConfig& config, const hkAabb& aabb,
                                            hkDiagonalizedMassProperties& massProperties);
};

// src: PC_PDB_2019 0x1416e28a0
void hknpScaledConvexShapeBase::buildMassProperties(const MassConfig& config,
                                                    hkDiagonalizedMassProperties& massProperties) const
{
    const hknpConvexShape* child = static_cast<const hknpConvexShape*>(m_childShape);
    const int capacity = getNumberOfSupportVertices();
    hkcdVertex* buffer = hkAllocateStack<hkcdVertex>(capacity);
    const hkcdVertex* vertices = getSupportVertices(buffer, getNumberOfSupportVertices());
    const int numVertices = hknpConvexShapeUtil::getNumberOfUniqueVertices(child);
    hkAabb aabb;
    if (config.m_quality == MassConfig::QUALITY_HIGH) {
        hknpShapeUtil::buildHullMassProperties(config, vertices, numVertices, m_convexRadius, massProperties);
    } else {
        aabb.setEmpty();
        for (int i = 0; i < numVertices; ++i) {
            aabb.includePoint(buffer[i]);
        }
        hkSimdFloat32 radius;
        radius.setFromFloat(m_convexRadius);
        aabb.expandBy(radius);
        hknpShapeUtil::buildAabbMassProperties(config, aabb, massProperties);
    }
    hkDeallocateStack(buffer, capacity);
}
}   // namespace f4m_1416e28a0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416e2a40
namespace f4m_1416e2a40 {
struct BuildConfig {
    unsigned int flags;
};

struct Geometry {
    unsigned int version;
};

struct SurfaceShape {
    unsigned int unused;
};

extern int FUN_1417bae20(const BuildConfig* config, const SurfaceShape* shape,
                         unsigned int version, unsigned int extra, int sentinel);

// src: PC_PDB_2019 0x1416e2a40
BuildConfig* FUN_1416e2a40(SurfaceShape* self, const BuildConfig* config,
                           const Geometry* geometryOut, unsigned int extra)
{
    FUN_1417bae20(config, self, geometryOut->version, extra, 0xffff);
    return (BuildConfig*)config;
}
}   // namespace f4m_1416e2a40

// @f4 0x1416e2a70
namespace f4m_1416e2a70 {
class hkVector4f
{
public:
    __m128 m_quad;
};

class hknpShape
{
public:
    enum ScaleMode
    {
        SCALE_MODE_UNKNOWN = 0
    };
};

class hknpConvexShape
{
public:
    virtual ~hknpConvexShape();
    union
    {
        volatile long m_memSizeAndRefCount;
        struct
        {
            uint16_t m_refCount;
            uint16_t m_memSize;
        };
    };

    void addReference()
    {
        if (m_memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = m_memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }
};

class hknpShapeSignals
{
public:
    void* m_first;
    void* m_second;

    hknpShapeSignals() : m_first(0), m_second(0) {}
};

class hknpScaledConvexShapeBase
{
public:
    virtual ~hknpScaledConvexShapeBase();
    hknpScaledConvexShapeBase(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

    int64_t unk08;
    int64_t unk10;
    int64_t unk18;
    int64_t unk20;
    int64_t unk28;
    hknpConvexShape* m_childShape;
    int64_t unk38;
    int64_t unk40;
    int64_t unk48;
    int64_t unk50;
    int64_t unk58;
};

class hknpScaledConvexShape : public hknpScaledConvexShapeBase
{
public:
    hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode);

    hknpShapeSignals m_mutationSignals;
};

// src: PC_PDB_2019 0x1416e2a70
hknpScaledConvexShape::hknpScaledConvexShape(const hknpConvexShape* childShape, const hkVector4f& scale, hknpShape::ScaleMode mode)
    : hknpScaledConvexShapeBase(childShape, scale, mode)
    , m_mutationSignals()
{
    m_childShape->addReference();
}
}   // namespace f4m_1416e2a70

// @f4 0x1416e2ad0
namespace f4m_1416e2ad0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x58];
    void* m60; // +0x60
    void* m68; // +0x68
};

extern unsigned char DAT_142dc1208[];
void FUN_1416df480(void*);

void* FUN_1416e2ad0(Object* apArg1)
{
    FUN_1416df480(apArg1);
    apArg1->m0 = DAT_142dc1208;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    return apArg1;
}
}   // namespace f4m_1416e2ad0

// @f4 0x1416e2b10
namespace f4m_1416e2b10 {
// src: PC_PDB_2019 0x1416e2b10
class hknpShapeSignals;
class hknpScaledConvexShape {
public:
    virtual class hknpShapeSignals * getMutationSignals();
};

class hknpShapeSignals * hknpScaledConvexShape::getMutationSignals()
{
    return reinterpret_cast<class hknpShapeSignals *>(const_cast<char*>(reinterpret_cast<const char*>(this)) + 0x60);
}
}   // namespace f4m_1416e2b10

// @f4 0x1416e2ba0
namespace f4m_1416e2ba0 {
// Same point-segment projection as the verified Havok twin.
hkSimdFloat32 FUN_1416e2ba0(hkVector4fParameter point, hkVector4fParameter lineStart,
    hkVector4fParameter lineEnd, hkVector4f* projectionOut)
{
    hkVector4f projectionOnLine;
    projectionOnLine.setSub(lineStart, lineEnd);
    hkVector4f delta;
    delta.setSub(lineStart, point);

    hkSimdFloat32 fraction = delta.dot<3>(projectionOnLine) / projectionOnLine.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);

    hkVector4f projection;
    projection.setSubMul(delta, projectionOnLine, fraction);

    hkSimdFloat32 distSq = projection.lengthSquared<3>();
    if (projectionOut)
    {
        hkVector4f closest;
        closest.setAdd(point, projection);
        projectionOut->setXYZ_W(closest, fraction);
    }
    return distSq;
}
}   // namespace f4m_1416e2ba0

// @f4 0x1416e2c90
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1416e2c90 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

namespace {
// src: PC_PDB_2019 0x1416e2c90
float _boundMinAngle(const hkVector4f& scale, float minAngle)
{
	hkVector4f dir = scale;
	dir.normalize<3>();
	dir.setAbs(dir);
	return dir.horizontalMin<3>().getReal() * minAngle;
}
}
}   // namespace f4m_1416e2c90
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x1416e2d90
namespace f4m_1416e2d90 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

// The per-thread stack allocator: blocks are carved off the current slab in order.
class hkLifoAllocator {
public:
    void* fastBlockAlloc(int numBytesIn)
    {
        int numBytes = (numBytesIn + 127) & ~127;
        void* ret = m_cur;
        void* nextPtr = static_cast<char*>(ret) + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return ret;
        }
        return allocateFromNewSlab(numBytes);
    }

protected:
    void* allocateFromNewSlab(int numBytes);

    void* m_vtable;
    void* m_slabAllocator;
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

class hkMemoryRouter {
public:
    hkLifoAllocator& stack() { return m_stack; }

    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }

    hkLifoAllocator m_stack;

    // s_memoryRouter: the thread-local slot that holds each thread's router
    static unsigned long DAT_145b02960;
};

template <typename TYPE>
inline TYPE* hkAllocateStack(int n, const char* what)
{
    return static_cast<TYPE*>(hkMemoryRouter::getInstance().stack().fastBlockAlloc(n * int(sizeof(TYPE))));
}

struct hkcdVertex {
    float m_quad[4];
};

template <typename T>
class hkFixedArray {
public:
    hkFixedArray(T* data, int size) : m_data(data), m_size(size) {}

    T* m_data;
    int m_size;
};

// A scratch array on the thread's stack allocator.
template <typename T>
class hkLocalBuffer : public hkFixedArray<T> {
public:
    hkLocalBuffer(int capacity, const char* what = 0);
};

// src: PC_PDB_2019 0x1416e2d90
template <typename T>
hkLocalBuffer<T>::hkLocalBuffer(int capacity, const char* what)
    : hkFixedArray<T>(hkAllocateStack<T>(capacity, what), capacity)
{
}

template hkLocalBuffer<hkcdVertex>::hkLocalBuffer(int capacity, const char* what);
}   // namespace f4m_1416e2d90

// @f4 0x1416e2e70
namespace f4m_1416e2e70 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator DAT_14382a4c8;
extern hkMemoryAllocator DAT_14382a4d0;   // hkContainerHeapAllocator::s_alloc
struct hkContainerHeapAllocator { static hkMemoryAllocator& get() { return DAT_14382a4d0; } };   // hkContainerTempAllocator::s_alloc
struct hkContainerTempAllocator { static hkMemoryAllocator& get() { return DAT_14382a4c8; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    ~hkArray() {
        this->m_size = 0;
        releaseMemory();
    }
    void releaseMemory() {
        if ((this->m_capacityAndFlags & hkArrayBase<T>::DONT_DEALLOCATE_FLAG) == 0)
            Allocator::get().bufFree(this->m_data, this->getCapacity() * sizeof(T));
        this->m_data = 0;
        this->m_capacityAndFlags = hkArrayBase<T>::DONT_DEALLOCATE_FLAG;
    }
};
class hkVector4f { public: __m128 m_quad; };
template <typename T, int N, typename Allocator>
class hkInplaceArray : public hkArray<T, Allocator> {
public:
    ~hkInplaceArray();
    T m_storage[N];
};

// src: PC_PDB_2019 0x1416e2e70
template <>
hkInplaceArray<hkVector4f, 64, hkContainerHeapAllocator>::~hkInplaceArray() {
}
}   // namespace f4m_1416e2e70

// @f4 0x1416e2ed0
namespace f4m_1416e2ed0 {
extern DWORD DAT_145b02960;

class hkLifoAllocator
{
public:
    class Implementation;
    Implementation* m_impl;
    void* m_slabAllocator;
    int m_slabSize;
    char* m_cur;
    char* m_end;
    char* m_firstNonLifoEnd;

protected:
    void slowBlockFree(void* p, int numBytes);

public:
    void blockFree(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= m_slabSize &&
            static_cast<char*>(p) + alignedSize == m_cur &&
            m_firstNonLifoEnd != p)
            m_cur = static_cast<char*>(p);
        else
            slowBlockFree(p, alignedSize);
    }
};

template <typename T>
class hkFixedArray
{
protected:
    T* m_data;
    int m_size;
};

template <typename T>
class hkLocalBuffer : public hkFixedArray<T>
{
public:
    ~hkLocalBuffer();
};
class hkcdVertex { float m_position[4]; };

// src: PC_PDB_2019 0x1416e2ed0
template <>
hkLocalBuffer<hkcdVertex>::~hkLocalBuffer()
{
    int numBytes = (m_size * static_cast<int>(sizeof(hkcdVertex)) + 127) & ~127;
    hkcdVertex* p = m_data;
    hkLifoAllocator* allocator = static_cast<hkLifoAllocator*>(TlsGetValue(DAT_145b02960));
    allocator->blockFree(p, numBytes);
}
}   // namespace f4m_1416e2ed0

// @f4 0x1416e2f50
namespace f4m_1416e2f50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1416e2f50(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1416e2f50

// @f4 0x1416e2fa0
namespace f4m_1416e2fa0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long DAT_145b02960;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void FUN_1416e2fa0(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(DAT_145b02960);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_1416e2fa0

// @f4 0x1416e2ff0
namespace f4m_1416e2ff0 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void FUN_1416e2ff0(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x60));
  }
  return;
}
}   // namespace f4m_1416e2ff0
