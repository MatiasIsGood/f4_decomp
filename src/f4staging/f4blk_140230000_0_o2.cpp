// src/f4staging/f4blk_140230000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140230790
namespace f4m_140230790 {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 DAT_142dbe8c0[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<1>.
// src: PC_PDB_2019 0x140230790
static const int UNWRAP = 1;
void FUN_140230790(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = updatedQuery.m_shape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = childShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace f4m_140230790

// @f4 0x140230a60
namespace f4m_140230a60 {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 DAT_142dbe8c0[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<2>.
// src: PC_PDB_2019 0x140230a60
void FUN_140230a60(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* queryLodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int queryLod = hkMath::min2((int)updatedQuery.m_levelOfDetail, queryLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* queryLodInfo = &updatedQueryShapeInfo;
    queryLodInfo->m_shapeKeyPath.appendSubKey(queryLod, queryLodShape->m_numShapeKeyBits);
    const hknpShape* queryChild = queryLodShape->m_shapes[queryLod];
    updatedQuery.m_shape = queryChild;

    const hknpLodShape* targetLodShape = static_cast<const hknpLodShape*>(targetShape);
    int targetLod = hkMath::min2((int)query.m_levelOfDetail, targetLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* targetLodInfo = &updatedTargetShapeInfo;
    targetLodInfo->m_shapeKeyPath.appendSubKey(targetLod, targetLodShape->m_numShapeKeyBits);
    const hknpShape* targetChild = targetLodShape->m_shapes[targetLod];
    const ClosestPointsFunc (*funcs)[11] = queryContext->m_dispatcher->m_closestPointsFuncs;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = queryChild;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetChild;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetChild->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    funcs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetChild, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace f4m_140230a60

// @f4 0x140230d90
namespace f4m_140230d90 {
class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 DAT_142dbe8c0[];

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subKey, int subKeySize) const
    {
        return (((subKey + 1) << (sizeof(hkUint32) * 8 - (m_size + subKeySize))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subKey, int subKeySize)
    {
        m_key = makeKey(subKey, subKeySize);
        m_size += subKeySize;
    }

    hkUint32 m_key;
    int m_size;
};

class hknpShape
{
public:
    virtual ~hknpShape();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int getType() const;

    hkUint32 m_memSizeAndRefCount;
    hkUint32 m_pad0c;
    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    void* m_properties;
    void* m_pad28;
};

class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& other)
    {
        m_body = other.m_body;
        m_rootShape = other.m_rootShape;
        m_parentShape = other.m_parentShape;
        m_shapeKeyPath = other.m_shapeKeyPath;
        m_shapeToWorld = other.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = other.m_shapeIsScaled;
        m_shapeScaleMode = other.m_shapeScaleMode;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
        m_shapeConvexRadius = other.m_shapeConvexRadius;
    }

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
};

class hknpCollisionFilter
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual ~hknpCollisionFilter();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual bool isCollisionEnabled(int queryType, bool queryAndTargetSwapped, const FilterInput& a, const FilterInput& b) const;
    virtual bool isCollisionEnabled(int queryType, const FilterInput& a, const FilterInput& b) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeClosestPointsFunc<0>.
// src: PC_PDB_2019 0x140230d90
static const int UNWRAP = 0;
void FUN_140230d90(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int lod = hkMath::min2((int)updatedQuery.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = UNWRAP ? &updatedTargetShapeInfo : &updatedQueryShapeInfo;
    lodInfo->m_shapeKeyPath.appendSubKey(lod, lodShape->m_numShapeKeyBits);
    const hknpShape* childShape = lodShape->m_shapes[lod];
    updatedQuery.m_shape = childShape;
    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;

    if (updatedQuery.m_filter)
    {
        hknpCollisionFilter::FilterInput queryInput;
        queryInput.m_filterData = updatedQuery.m_filterData;
        queryInput.m_body = updatedQueryShapeInfo.m_body;
        queryInput.m_rootShape = updatedQueryShapeInfo.m_rootShape;
        queryInput.m_parentShape = updatedQueryShapeInfo.m_parentShape;
        queryInput.m_shapeKey = updatedQueryShapeInfo.m_shapeKeyPath.m_key;
        queryInput.m_shape = childShape;
        hknpCollisionFilter::FilterInput targetInput;
        targetInput.m_filterData = targetShapeFilterData;
        targetInput.m_body = updatedTargetShapeInfo.m_body;
        targetInput.m_rootShape = updatedTargetShapeInfo.m_rootShape;
        targetInput.m_parentShape = updatedTargetShapeInfo.m_parentShape;
        targetInput.m_shapeKey = updatedTargetShapeInfo.m_shapeKeyPath.m_key;
        targetInput.m_shape = targetShape;
        if (!updatedQuery.m_filter->isCollisionEnabled(4, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_closestPointsFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}
}   // namespace f4m_140230d90
