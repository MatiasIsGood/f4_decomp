// src/f4staging/f4blk_141650000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141650e10
namespace f4m_141650e10 {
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
    virtual void FUN_141650e10(hknpCollisionQueryContext_1416e24e0* queryContext,
        const hknpAabbQuery_1416e24e0& query, const hknpShapeQueryInfo_1416e24e0& queryShapeInfo,
        const hknpQueryFilterData_1416e24e0& targetShapeFilterData,
        const hknpShapeQueryInfo_1416e24e0& targetShapeInfo,
        hkArray<hkUint32, hkContainerHeapAllocator>* hits, hkAabb* nmpInOut) const;
};

extern hkTransformf DAT_143828620;
extern "C" void FUN_1417c4600(const hkAabb&, const hkAabb&, hkAabb*);

// src: PC_PDB_2019 0x1416e24e0
void hknpScaledConvexShapeBase::FUN_141650e10(hknpCollisionQueryContext_1416e24e0* queryContext,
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
}   // namespace f4m_141650e10

// @f4 0x141650fd0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141650fd0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

// Havok Physics (hknp) types used by hknpConvexShape::queryAabbImpl. Only the members this function touches are named;
// the rest are per-offset placeholders.

struct hknpBodyId
{
    __forceinline hknpBodyId() {}
    __forceinline explicit hknpBodyId(hkUint32 v) : m_serialAndIndex(v) {}
    static __forceinline hknpBodyId invalid() { return hknpBodyId(0x7fffffff); }
    hkUint32 m_serialAndIndex;
};

class hknpBody
{
public:
    hkTransformf m_transform;   // 00
    hkVector4f m_unknown40;     // 40
    hkVector4f m_unknown50;     // 50
    hknpBodyId m_id;            // 60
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
    hknpMaterialId m_materialId;             // 00
    hkPadSpu<hkUint32> m_collisionFilterInfo; // 04
    hkPadSpu<hkUint64> m_userData;           // 08
};

class hknpShape;
class hknpShapeKeyMask;

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;                    // 00
    hkPadSpu<const hknpShape*> m_rootShape;              // 08
    hkPadSpu<const hknpShape*> m_parentShape;            // 10
    hknpShapeKeyPath m_shapeKeyPath;                     // 18
    hkPadSpu<const hkTransformf*> m_shapeToWorld;        // 20
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;    // 28
    hkPadSpu<float> m_shapeConvexRadius;                 // 30
    hkPadSpu<hkUint32> m_shapeIsScaled;                  // 34
    hkPadSpu<hkUint32> m_shapeScaleMode;                 // 38
    hkVector4f m_shapeScale;                             // 40
    hkVector4f m_shapeScaleOffset;                       // 50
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
        hknpQueryFilterData m_filterData;            // 00
        hkPadSpu<const hknpBody*> m_body;            // 10
        hkPadSpu<const hknpShape*> m_rootShape;      // 18
        hkPadSpu<const hknpShape*> m_parentShape;    // 20
        hkPadSpu<hkUint32> m_shapeKey;               // 28
        hkPadSpu<const hknpShape*> m_shape;          // 30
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
    hknpCollisionFilter* m_filter;       // 00
    hknpQueryFilterData m_filterData;    // 08
    hkUint64 m_unknown18;                // 18
};

struct hknpAabbQuery : public hknpCollisionQuery
{
    hkAabb m_aabb;                       // 20
};

struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;                         // 00
        hknpMaterialId m_shapeMaterialId;            // 04
        hkUint32 m_shapeKey;                         // 08
        hkPadSpu<hkUint32> m_shapeCollisionFilterInfo; // 0C
        hkPadSpu<hkUint64> m_shapeUserData;          // 10
    };
    hkVector4f m_position;               // 00
    hkVector4f m_normal;                 // 10
    hkPadSpu<float> m_fraction;          // 20
    BodyInfo m_queryBodyInfo;            // 28
    BodyInfo m_hitBodyInfo;              // 40
    hkUint64 m_queryType;                // 58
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

struct hknpQueryAabbNmpUtil
{
    static hkUint32 checkOverlapWithNmp(const hkAabb& queryAabb, const hkAabb& targetAabb, hkAabb* nmpInOut);
};

class hknpConvexShape : public hknpShape
{
public:
    virtual void queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                               const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                               const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                               hkAabb* nmpInOut) const;
    void* m_vertices;
    void* m_unknown38;
};


static __forceinline void addAabbHit(const hknpAabbQuery& query, const hknpShapeQueryInfo& queryShapeInfo,
                                      const hknpQueryFilterData& targetShapeFilterData,
                                      const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector)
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

// src: PC_PDB_2019 0x141650fd0
void hknpConvexShape::queryAabbImpl(hknpCollisionQueryContext* queryContext, const hknpAabbQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector,
                                    hkAabb* nmpInOut) const
{
    hkAabb targetAabb;
    calcAabb(hkTransformf::getIdentity(), targetAabb);

    if (!targetAabb.overlaps(query.m_aabb))
    {
        if (nmpInOut)
        {
            hknpQueryAabbNmpUtil::checkOverlapWithNmp(query.m_aabb, targetAabb, nmpInOut);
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
        shapeFilterInputB.m_shape = this;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_AABB, true, shapeFilterInputA, shapeFilterInputB))
        {
            return;
        }
    }

    addAabbHit(query, queryShapeInfo, targetShapeFilterData, targetShapeInfo, collector);
}
}   // namespace f4m_141650fd0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
