// src/f4staging/f4blk_1414c0000_8_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"

// @f4 0x1414c8190
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414c8190 {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 DAT_142dbe8c0[];

// src: PDB 1.10.155 (struct hknpCollisionQueryContext: m_dispatcher 0x00, m_shapeTagCodec 0x08, m_queryTriangle 0x10, m_targetTriangle 0x18 and m_externallyAllocatedTriangles 0x20, the size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct hknpMaterialId: a 16-bit handle, the size 0x2; the handle's template arguments here (0x7fff and hknpMaterialId) are not the PDB's (65535 and hknpMaterialIdBaseDiscriminant): a stand-in spelling)
struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

// src: PDB 1.10.155 (struct hknpQueryFilterData: m_materialId 0x00, m_collisionFilterInfo 0x04 and m_userData 0x08, the size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct hknpShapeKeyPath: m_key 0x00 and m_size 0x04, the size 0x8, makeKey and appendSubKey with the PDB's parameter names)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (class hknpShape: m_flags 0x10, m_numShapeKeyBits 0x12, m_dispatchType 0x13, m_convexRadius 0x14, m_userData 0x18 and m_properties 0x20, the size 0x30; the base object's words and virtual slots 0 to 3 are gaps and getType is at slot 4)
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

// src: PDB 1.10.155 (class hknpLodShape: the base composite shape written as one gap up to 0x60, m_numLevelsOfDetail 0x60, the level infos at 0x64 and m_shapes[8] at 0xa8)
class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

// src: PDB 1.10.155 (struct hknpShapeQueryInfo: its eleven members at their offsets, the size 0x60; the PDB's type record declares the copy constructor with the parameter source (checked with pdbinfo --type hknpShapeQueryInfo), whose inline definition here is the original's)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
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

// src: PDB 1.10.155 (class hknpCollisionFilter: the overload this code calls, isCollisionEnabled(type, swapped flag, FilterInput, FilterInput), is the PDB's virtual slot 5 (+0x28); the other virtuals are placeholders (the PDB's slot 4 is filterBodyPairs, not the second overload declared here))
class hknpCollisionFilter
{
public:
    // src: PDB 1.10.155 (struct hknpCollisionFilter::FilterInput: m_filterData 0x00, m_body 0x10, m_rootShape 0x18, m_parentShape 0x20, m_shapeKey 0x28 and m_shape 0x30, the size 0x38)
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

struct hknpClosestPointsQuery;

// src: PDB 1.10.155 (struct hknpCollisionQuery: m_filter 0x00, m_filterData 0x08 and m_levelOfDetail 0x18, the size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (struct hknpClosestPointsQuery: base hknpCollisionQuery, m_shape 0x20, m_maxDistance 0x28 and m_body 0x30, the size 0x38)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: base hknpCollisionQuery, m_shape 0x20, m_ray 0x30, m_accuracy 0x60, m_startTolerance 0x64, m_hitTolerance 0x68 and m_body 0x70, the size 0x80, the gaps named by their offset)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 (class hknpCollisionQueryDispatcherBase: m_baseTypeMap[20] at 0x00, the closest-points table at 0x50 and the shape-cast table at 0x418 (11 by 11 function pointers each), the size 0x7e0)
struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ShapeCastFunc m_shapeCastFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeShapeCastFunc<1>.
// src: PDB 1.10.155 0x1414c8190
static const int UNWRAP = 1;
void FUN_1414c8190(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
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
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = childShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_shapeCastFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        childShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector,
        startCollector);
}
}   // namespace f4m_1414c8190
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c8480
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414c8480 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" const hkUint32 DAT_142dbe8c0[]; // DAT_142dbe8c0

class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

// src: PDB 1.10.155 (struct hknpCollisionQueryContext: m_dispatcher 0x00, m_shapeTagCodec 0x08, m_queryTriangle 0x10, m_targetTriangle 0x18 and m_externallyAllocatedTriangles 0x20, the size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct hknpMaterialId: a 16-bit handle, the size 0x2; the handle's template arguments here (0x7fff and hknpMaterialId) are not the PDB's (65535 and hknpMaterialIdBaseDiscriminant): a stand-in spelling)
struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

// src: PDB 1.10.155 (struct hknpQueryFilterData: m_materialId 0x00, m_collisionFilterInfo 0x04 and m_userData 0x08, the size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct hknpShapeKeyPath: m_key 0x00 and m_size 0x04, the size 0x8, makeKey and appendSubKey with the PDB's parameter names)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (class hknpShape: m_flags 0x10, m_numShapeKeyBits 0x12, m_dispatchType 0x13, m_convexRadius 0x14, m_userData 0x18 and m_properties 0x20, the size 0x30; the base object's words and virtual slots 0 to 3 are gaps and getType is at slot 4)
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

// src: PDB 1.10.155 (class hknpLodShape: the base composite shape written as one gap up to 0x60, m_numLevelsOfDetail 0x60, the level infos at 0x64 and m_shapes[8] at 0xa8)
class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

// src: PDB 1.10.155 (struct hknpShapeQueryInfo: its eleven members at their offsets, the size 0x60; the PDB's type record declares the copy constructor with the parameter source (checked with pdbinfo --type hknpShapeQueryInfo), whose inline definition here is the original's)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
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

// src: PDB 1.10.155 (class hknpCollisionFilter: the overload this code calls, isCollisionEnabled(type, swapped flag, FilterInput, FilterInput), is the PDB's virtual slot 5 (+0x28); the other virtuals are placeholders (the PDB's slot 4 is filterBodyPairs, not the second overload declared here))
class hknpCollisionFilter
{
public:
    // src: PDB 1.10.155 (struct hknpCollisionFilter::FilterInput: m_filterData 0x00, m_body 0x10, m_rootShape 0x18, m_parentShape 0x20, m_shapeKey 0x28 and m_shape 0x30, the size 0x38)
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

// src: PDB 1.10.155 (struct hknpCollisionQuery: m_filter 0x00, m_filterData 0x08 and m_levelOfDetail 0x18, the size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: base hknpCollisionQuery, m_shape 0x20, m_ray 0x30, m_accuracy 0x60, m_startTolerance 0x64, m_hitTolerance 0x68 and m_body 0x70, the size 0x80, the gaps named by their offset)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 (class hknpCollisionQueryDispatcherBase: m_baseTypeMap[20] at 0x00, the closest-points table at 0x50 and the shape-cast table at 0x418 (11 by 11 function pointers each), the size 0x7e0)
struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ClosestPointsFunc m_shapeCastFuncs[11][11];
};

namespace {

template <int kSideIndex>
void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                 hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 0x1414c8480
template <>
void unwrapLodShapeShapeCastFunc<2>(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
                                    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                    const hknpQueryFilterData& targetShapeFilterData,
                                    const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                    bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
                                    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    int levelOfDetail = (int)updatedQuery.m_levelOfDetail; // Q14: the query level of detail, kept for the bytes (the PDB lists no such local); 857 B with it and without, where the xmm register assignment of the copied query fields then differs
    const hknpLodShape* queryLodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int queryLod = hkMath::min2(levelOfDetail, queryLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* queryLodInfo = &updatedQueryShapeInfo;
    queryLodInfo->m_shapeKeyPath.appendSubKey(queryLod, queryLodShape->m_numShapeKeyBits);
    const hknpShape* queryChild = queryLodShape->m_shapes[queryLod];
    updatedQuery.m_shape = queryChild;

    const hknpLodShape* targetLodShape = static_cast<const hknpLodShape*>(targetShape);
    int targetLod = hkMath::min2((int)query.m_levelOfDetail, targetLodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* targetLodInfo = &updatedTargetShapeInfo;
    targetLodInfo->m_shapeKeyPath.appendSubKey(targetLod, targetLodShape->m_numShapeKeyBits);
    const hknpShape* targetChild = targetLodShape->m_shapes[targetLod];
    const ClosestPointsFunc (*funcs)[11] = queryContext->m_dispatcher->m_shapeCastFuncs;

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
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryShapeType = updatedQuery.m_shape->getType();
    int queryType = queryContext->m_dispatcher->m_baseTypeMap[queryShapeType];
    int targetShapeType = targetChild->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    funcs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetChild, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

}
}   // namespace f4m_1414c8480
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1414c87e0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1414c87e0 {
#define HK_DISABLE_MATH_CONSTRUCTORS


class hknpBody;
class hknpShapeKeyMask;
class hknpTriangleShape;
class hknpShapeTagCodec;
class hknpCollisionQueryCollector;
struct hknpCollisionQueryDispatcherBase;

extern "C" const hkUint32 DAT_142dbe8c0[]; // DAT_142dbe8c0

// src: PDB 1.10.155 (struct hknpCollisionQueryContext: m_dispatcher 0x00, m_shapeTagCodec 0x08, m_queryTriangle 0x10, m_targetTriangle 0x18 and m_externallyAllocatedTriangles 0x20, the size 0x28)
struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (struct hknpMaterialId: a 16-bit handle, the size 0x2; the handle's template arguments here (0x7fff and hknpMaterialId) are not the PDB's (65535 and hknpMaterialIdBaseDiscriminant): a stand-in spelling)
struct hknpMaterialId : hkHandle<hkUint16, 0x7fff, hknpMaterialId>
{
};

// src: PDB 1.10.155 (struct hknpQueryFilterData: m_materialId 0x00, m_collisionFilterInfo 0x04 and m_userData 0x08, the size 0x10)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

// src: PDB 1.10.155 (struct hknpShapeKeyPath: m_key 0x00 and m_size 0x04, the size 0x8, makeKey and appendSubKey with the PDB's parameter names)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    hkUint32 makeKey(hkUint32 subkey, int sizeInBits) const
    {
        return (((subkey + 1) << (sizeof(hkUint32) * 8 - (m_size + sizeInBits))) - 1) | (DAT_142dbe8c0[m_size] & m_key);
    }

    void appendSubKey(hkUint32 subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
    }

    hkUint32 m_key;
    int m_size;
};

// src: PDB 1.10.155 (class hknpShape: m_flags 0x10, m_numShapeKeyBits 0x12, m_dispatchType 0x13, m_convexRadius 0x14, m_userData 0x18 and m_properties 0x20, the size 0x30; the base object's words and virtual slots 0 to 3 are gaps and getType is at slot 4)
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

// src: PDB 1.10.155 (class hknpLodShape: the base composite shape written as one gap up to 0x60, m_numLevelsOfDetail 0x60, the level infos at 0x64 and m_shapes[8] at 0xa8)
class hknpLodShape : public hknpShape
{
public:
    hkUint8 m_compositeData[0x30];
    int m_numLevelsOfDetail;
    hkUint8 m_infos[0x44];
    const hknpShape* m_shapes[8];
};

// src: PDB 1.10.155 (struct hknpShapeQueryInfo: its eleven members at their offsets, the size 0x60; the PDB's type record declares the copy constructor with the parameter source (checked with pdbinfo --type hknpShapeQueryInfo), whose inline definition here is the original's)
struct hknpShapeQueryInfo
{
    hknpShapeQueryInfo(const hknpShapeQueryInfo& source)
    {
        m_body = source.m_body;
        m_rootShape = source.m_rootShape;
        m_parentShape = source.m_parentShape;
        m_shapeKeyPath = source.m_shapeKeyPath;
        m_shapeToWorld = source.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source.m_shapeIsScaled;
        m_shapeScaleMode = source.m_shapeScaleMode;
        m_shapeScale = source.m_shapeScale;
        m_shapeScaleOffset = source.m_shapeScaleOffset;
        m_shapeConvexRadius = source.m_shapeConvexRadius;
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

// src: PDB 1.10.155 (class hknpCollisionFilter: the overload this code calls, isCollisionEnabled(type, swapped flag, FilterInput, FilterInput), is the PDB's virtual slot 5 (+0x28); the other virtuals are placeholders (the PDB's slot 4 is filterBodyPairs, not the second overload declared here))
class hknpCollisionFilter
{
public:
    // src: PDB 1.10.155 (struct hknpCollisionFilter::FilterInput: m_filterData 0x00, m_body 0x10, m_rootShape 0x18, m_parentShape 0x20, m_shapeKey 0x28 and m_shape 0x30, the size 0x38)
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

// src: PDB 1.10.155 (struct hknpCollisionQuery: m_filter 0x00, m_filterData 0x08 and m_levelOfDetail 0x18, the size 0x20)
struct hknpCollisionQuery
{
    hkPadSpu<const hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkPadSpu<hkUint8> m_levelOfDetail;
};

// src: PDB 1.10.155 (struct hknpShapeCastQuery: base hknpCollisionQuery, m_shape 0x20, m_ray 0x30, m_accuracy 0x60, m_startTolerance 0x64, m_hitTolerance 0x68 and m_body 0x70, the size 0x80, the gaps named by their offset)
struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkUint8 m_gap28[8];
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkUint8 m_gap6c[4];
    hkPadSpu<const hknpBody*> m_body;
};

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

// src: PDB 1.10.155 (struct hknpClosestPointsQuery: base hknpCollisionQuery, m_shape 0x20, m_maxDistance 0x28 and m_body 0x30, the size 0x38)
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

// src: PDB 1.10.155 (class hknpCollisionQueryDispatcherBase: m_baseTypeMap[20] at 0x00, the closest-points table at 0x50 and the shape-cast table at 0x418 (11 by 11 function pointers each), the size 0x7e0)
struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ShapeCastFunc m_shapeCastFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeShapeCastFunc<0>.
// src: PDB 1.10.155 0x1414c87e0
void FUN_1414c87e0(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val());
    int lodLevel = (int)updatedQuery.m_levelOfDetail; // Q14: the requested level of detail, kept for the bytes (the PDB lists no such local); 772 B with it and without, where the two middle vector copies then trade registers
    int lod = hkMath::min2(lodLevel, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = &updatedQueryShapeInfo;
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
        if (!updatedQuery.m_filter->isCollisionEnabled(2, !queryAndTargetSwapped, queryInput, targetInput))
        {
            return;
        }
    }

    int queryType = queryContext->m_dispatcher->m_baseTypeMap[updatedQuery.m_shape->getType()];
    int targetShapeType = targetShape->getType();
    int targetType = queryContext->m_dispatcher->m_baseTypeMap[targetShapeType];
    dispatcher->m_shapeCastFuncs[queryType][targetType](queryContext, updatedQuery, updatedQueryShapeInfo,
        targetShape, targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}
}   // namespace f4m_1414c87e0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
