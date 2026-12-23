// src/f4staging/f4blk_140230000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140231060
namespace f4m_140231060 {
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
    hknpShapeQueryInfo(const hknpShapeQueryInfo* source)
    {
        m_body = source->m_body;
        m_rootShape = source->m_rootShape;
        m_parentShape = source->m_parentShape;
        m_shapeKeyPath = source->m_shapeKeyPath;
        m_shapeToWorld = source->m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = source->m_shapeIsScaled;
        m_shapeScaleMode = source->m_shapeScaleMode;
        m_shapeScale = source->m_shapeScale;
        m_shapeScaleOffset = source->m_shapeScaleOffset;
        m_shapeConvexRadius = source->m_shapeConvexRadius;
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

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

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
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

struct hknpCollisionQueryDispatcherBase
{
    int m_baseTypeMap[20];
    ClosestPointsFunc m_closestPointsFuncs[11][11];
    ShapeCastFunc m_shapeCastFuncs[11][11];
};

// The original name of this function is `anonymous namespace'::unwrapLodShapeShapeCastFunc<1>.
// src: PDB 1.10.155 0x140828ed0
void FUN_140231060(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(&queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(&targetShapeInfo);

    const hknpLodShape* lodShape = static_cast<const hknpLodShape*>(targetShape);
    int lod = hkMath::min2((int)query.m_levelOfDetail, lodShape->m_numLevelsOfDetail - 1);
    hknpShapeQueryInfo* lodInfo = &updatedTargetShapeInfo;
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
}   // namespace f4m_140231060

// @f4 0x140231360
namespace f4m_140231360 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class hknpBody;
class hknpShapeKeyMask;
class hknpCollisionQueryCollector;
class hknpCollisionQueryDispatcherBase;
class hkRefCountedProperties;
struct hknpBodyIdPair;
class hknpWorld;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
};

struct hknpShapeType { enum Enum { NUM_SHAPE_TYPES = 20 }; };
struct hknpCollisionQueryType { enum Enum { SHAPE_CAST = 2 }; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual hknpShapeType::Enum getType() const;
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits;
    unsigned char m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

template<class T> struct hknpSparseCompactMap
{
    unsigned m_secondaryKeyMask;
    unsigned m_sencondaryKeyBits;
    hkArray<T> m_primaryKeyToIndex;
    hkArray<T> m_valueAndSecondaryKeys;
};

class hknpCompositeShape : public hknpShape
{
public:
    hknpSparseCompactMap<unsigned short> m_edgeWeldingMap;
    unsigned m_shapeTagCodecInfo;
};

extern const unsigned DAT_142dbe8c0[];

struct hknpShapeKeyPath
{
    unsigned m_key;
    int m_size;

    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}

    unsigned makeKey(unsigned subkey, int sizeInBits) const
    {
        const int newSize = m_size + sizeInBits;
        const unsigned suffix = ((subkey + 1) << (sizeof(m_key) * 8 - newSize)) - 1;
        return (m_key & DAT_142dbe8c0[m_size]) | suffix;
    }

    void appendSubKey(unsigned subkey, int sizeInBits)
    {
        m_key = makeKey(subkey, sizeInBits);
        m_size += sizeInBits;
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
    hkPadSpu<unsigned> m_shapeIsScaled;
    hkPadSpu<unsigned> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    explicit hknpShapeQueryInfo(const hknpShapeQueryInfo* source)
    {
        setFromInfo(*source);
    }

    void setFromInfo(const hknpShapeQueryInfo& source)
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
};

class hknpLodShape : public hknpCompositeShape
{
public:
    struct LevelOfDetailInfo { float m_maxDistance; float m_maxShrink; };
    int m_numLevelsOfDetail;
    LevelOfDetailInfo m_infos[8];
    const hknpShape* m_shapes[8];

    const hknpShape* resolveLod(int level, hknpShapeQueryInfo* info) const
    {
        level = hkMath::min2(level, m_numLevelsOfDetail - 1);
        info->m_shapeKeyPath.appendSubKey(level, m_numShapeKeyBits);
        return m_shapes[level];
    }
};

struct hknpMaterialId : hkHandle<unsigned short, 65535, struct hknpMaterialIdBaseDiscriminant> {};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        unsigned m_shapeKey;
        const hknpShape* m_shape;
    };
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const = 0;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const = 0;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

// src: Havok 2014.1.0 SDK
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

struct hknpShapeCastQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

typedef void ShapeCast(hknpCollisionQueryContext*, const hknpShapeCastQuery&, const hknpShapeQueryInfo&,
    const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);
typedef void ClosestPoints(hknpCollisionQueryContext*, const struct hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
    const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&, const hkTransformf&, bool,
    hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    enum BaseType { NUM_BASE_TYPES = 11 };
    template<class F> struct DispatchTable
    {
        F m_dispatchTable[NUM_BASE_TYPES][NUM_BASE_TYPES];
        F getFunction(BaseType queryType, BaseType targetType) const
        {
            return m_dispatchTable[queryType][targetType];
        }
    };
    BaseType getBaseShapeType(hknpShapeType::Enum shapeType) const { return m_baseTypeMap[shapeType]; }
    BaseType m_baseTypeMap[hknpShapeType::NUM_SHAPE_TYPES];
    DispatchTable<ClosestPoints*> m_closestPointsDispatchTable;
    DispatchTable<ShapeCast*> m_shapeCastDispatchTable;
};

namespace {
template<hknpCollisionQueryType::Enum queryType, class Query>
inline bool _isCollisionEnabled(const Query& query, const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape, const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, bool queryAndTargetSwapped)
{
    if (query.m_filter.val())
    {
        hknpCollisionFilter::FilterInput shapeFilterInputA;
        shapeFilterInputA.m_filterData = query.m_filterData;
        shapeFilterInputA.m_body = queryShapeInfo.m_body;
        shapeFilterInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeFilterInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeFilterInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputA.m_shape = query.m_shape;
        hknpCollisionFilter::FilterInput shapeFilterInputB;
        shapeFilterInputB.m_filterData = targetShapeFilterData;
        shapeFilterInputB.m_body = targetShapeInfo.m_body;
        shapeFilterInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeFilterInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeFilterInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeFilterInputB.m_shape = targetShape;
        if (!query.m_filter->isCollisionEnabled(queryType, !queryAndTargetSwapped, shapeFilterInputA, shapeFilterInputB))
            return false;
    }

    return true;
}

inline void _dispatchShapeCastQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCast*>& table,
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    if (!_isCollisionEnabled<hknpCollisionQueryType::SHAPE_CAST>(query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryAndTargetSwapped))
        return;
    hknpCollisionQueryDispatcherBase::BaseType queryType = queryContext->m_dispatcher->getBaseShapeType(query.m_shape->getType());
    hknpCollisionQueryDispatcherBase::BaseType targetType = queryContext->m_dispatcher->getBaseShapeType(targetShape->getType());
    table.getFunction(queryType, targetType)(queryContext, query, queryShapeInfo, targetShape,
        targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

template<int mode> void unwrapLodShapeShapeCastFunc(hknpCollisionQueryContext*, const hknpShapeCastQuery&,
    const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
    const hkTransformf&, bool, hknpCollisionQueryCollector*, hknpCollisionQueryCollector*);

// src: PC_PDB_2019 0x140231360
template<> void unwrapLodShapeShapeCastFunc<2>(
    hknpCollisionQueryContext* queryContext,
    const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hknpShapeCastQuery updatedQuery(query);
    hknpShapeQueryInfo updatedQueryShapeInfo(&queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(&targetShapeInfo);
    updatedQuery.m_shape = static_cast<const hknpLodShape*>(updatedQuery.m_shape.val())->resolveLod(
        updatedQuery.m_levelOfDetail, &updatedQueryShapeInfo);
    targetShape = static_cast<const hknpLodShape*>(targetShape)->resolveLod(query.m_levelOfDetail, &updatedTargetShapeInfo);

    const hknpCollisionQueryDispatcherBase* dispatcher = queryContext->m_dispatcher;
    const hknpCollisionQueryDispatcherBase::DispatchTable<ShapeCast*>& table = dispatcher->m_shapeCastDispatchTable;
    _dispatchShapeCastQuery(table, queryContext, updatedQuery, updatedQueryShapeInfo, targetShape,
        targetShapeFilterData, updatedTargetShapeInfo, queryToTarget, queryAndTargetSwapped, collector, startCollector);
}

}
}   // namespace f4m_140231360

// @f4 0x1402319f0
namespace f4m_1402319f0 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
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
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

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

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x1402319f0
template <>
void unwrapMaskedShapeClosestPointsFunc<1>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedTargetShapeInfo.m_shapeKeyMask = maskedShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_1402319f0

// @f4 0x140231c80
namespace f4m_140231c80 {
namespace hknpShapeType { enum Enum : int; }
namespace hkcdGsk { struct Cache; }
class hkcdVertex;
class hknpShapeSignals;
class hknpCollisionQueryCollector;
class hkRefCountedProperties;
struct hknpCdBody;
struct hknpShapeKeyMask;
struct hknpShapeCollector;
struct hknpCollisionQueryContext;
struct hknpRayCastQuery;
struct hknpPointQuery;
struct hknpAabbQuery;
struct hknpQueryFilterData;
struct hknpShapeQueryInfo;
struct hknpSolverInfo;
struct hkDiagonalizedMassProperties;
struct hkGeometry;
template <class T> class hkBlockStream { public: class Writer; };

class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    struct SdfQuery;
    struct SdfContactPoint;
    struct GetShapeKeysConfig;
    struct MassConfig;
    struct BuildSurfaceGeometryConfig;

    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    virtual int getNumberOfSupportVertices() const;
    virtual hkcdVertex const* getSupportVertices(hkcdVertex*, int) const;
    virtual void getSupportingVertex(hkVector4f const&, hkcdVertex*) const;
    virtual void convertVertexIdsToVertices(unsigned char const*, int, hkcdVertex*) const;
    virtual int getNumberOfFaces() const;
    virtual void getFaceInfo(int, hkVector4f&, int&) const;
    virtual int getFaceVertices(int, hkVector4f&, hkcdVertex* const) const;
    virtual int getSupportingFace(
        hkVector4f const&,
        hkVector4f const&,
        hkcdGsk::Cache const*,
        bool,
        unsigned int,
        hkVector4f&,
        int&) const;
    virtual float calcMinAngleBetweenFaces() const;
    virtual void getSignedDistances(SdfQuery const&, SdfContactPoint*) const;
    virtual int getSignedDistanceContacts(
        hknpCdBody const&,
        float,
        int,
        hkBlockStream<SdfContactPoint>::Writer&) const;
    virtual hknpShapeKeyMask* createShapeKeyMask() const;
    virtual int getShapeKeys(unsigned int*, int, unsigned int, GetShapeKeysConfig const&) const;
    virtual int getLeafShapes(unsigned int const*, int, hknpShapeCollector*) const;
    virtual void castRayImpl(
        hknpCollisionQueryContext*,
        hknpRayCastQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryPointImpl(
        hknpCollisionQueryContext*,
        hknpPointQuery const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hkArray<unsigned int>*,
        hkAabb*) const;
    virtual void queryAabbImpl(
        hknpCollisionQueryContext*,
        hknpAabbQuery const&,
        hknpShapeQueryInfo const&,
        hknpQueryFilterData const&,
        hknpShapeQueryInfo const&,
        hknpCollisionQueryCollector*,
        hkAabb*) const;
    virtual int selectLevelOfDetail(hknpSolverInfo const&, hknpCdBody const&, int) const;
    virtual void buildMassProperties(MassConfig const&, hkDiagonalizedMassProperties&) const;
    virtual hkResult buildSurfaceGeometry(BuildSurfaceGeometryConfig const&, hkGeometry*) const;
    virtual void checkConsistency() const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
    hkUint64 m_userData;
    hkRefPtr<hkRefCountedProperties> m_properties;
};

struct hknpBody;
class hknpCollisionQueryCollector;
typedef hkUint32 hknpShapeKey;

namespace hknpCollisionQueryType { enum Enum { QUERY_GET_CLOSEST_POINTS = 4 }; }

struct hknpMaterialId
{
    hknpMaterialId() {}
    hknpMaterialId& operator=(const hknpMaterialId& other)
    {
        m_value = other.m_value;
        return *this;
    }

    hkUint16 m_value;
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<hkUint32> m_collisionFilterInfo;
    hkPadSpu<hkUint64> m_userData;
};

struct hknpShapeKeyPath
{
    hknpShapeKey m_key;
    int m_size;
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
        m_shapeConvexRadius = other.m_shapeConvexRadius;
        m_shapeScale = other.m_shapeScale;
        m_shapeScaleOffset = other.m_shapeScaleOffset;
    }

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

class hknpCollisionFilter : public hkReferencedObject
{
public:
    struct FilterInput
    {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hknpShapeKey m_shapeKey;
        const hknpShape* m_shape;
    };

    virtual int filterBodyPairs(void* context, void* pairs, int numPairs) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, bool targetShapeIsB,
                                    const FilterInput& shapeInputA, const FilterInput& shapeInputB) const;
};

struct hknpCollisionQuery
{
    hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};

struct hknpClosestPointsQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const void* m_shapeTagCodec;
    void* m_queryTriangle;
    void* m_targetTriangle;
    hkUint32 m_externallyAllocatedTriangles;
};

typedef void (*ClosestPointsFunc)(hknpCollisionQueryContext*, const hknpClosestPointsQuery&, const hknpShapeQueryInfo&,
                                  const hknpShape*, const hknpQueryFilterData&, const hknpShapeQueryInfo&,
                                  const hkTransformf&, bool, hknpCollisionQueryCollector*);

class hknpCollisionQueryDispatcherBase
{
public:
    template <class FUNC>
    struct DispatchTable
    {
        FUNC m_dispatchFunctions[11][11];
    };

    int m_baseTypeMap[20];
    DispatchTable<ClosestPointsFunc> m_closestPointsDispatchTable;
};

// A shape that exposes only the keys its mask enables.
class hknpMaskedShape : public hknpShape
{
public:
    __declspec(align(16)) const hknpShape* m_shape;
    const void* m_maskOwner; // not read by these functions
    const hknpShapeKeyMask* m_mask;
};

namespace
{
__forceinline void _dispatchClosestPointsQuery(const hknpCollisionQueryDispatcherBase::DispatchTable<ClosestPointsFunc>& dispatchTable,
                                 hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                 const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                 const hknpQueryFilterData& targetShapeFilterData,
                                 const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                 bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    if (query.m_filter)
    {
        hknpCollisionFilter::FilterInput shapeInputA;
        shapeInputA.m_filterData = query.m_filterData;
        shapeInputA.m_body = queryShapeInfo.m_body;
        shapeInputA.m_rootShape = queryShapeInfo.m_rootShape;
        shapeInputA.m_parentShape = queryShapeInfo.m_parentShape;
        shapeInputA.m_shapeKey = queryShapeInfo.m_shapeKeyPath.m_key;
        shapeInputA.m_shape = query.m_shape;

        hknpCollisionFilter::FilterInput shapeInputB;
        shapeInputB.m_filterData = targetShapeFilterData;
        shapeInputB.m_body = targetShapeInfo.m_body;
        shapeInputB.m_rootShape = targetShapeInfo.m_rootShape;
        shapeInputB.m_parentShape = targetShapeInfo.m_parentShape;
        shapeInputB.m_shapeKey = targetShapeInfo.m_shapeKeyPath.m_key;
        shapeInputB.m_shape = targetShape;

        if (!query.m_filter->isCollisionEnabled(hknpCollisionQueryType::QUERY_GET_CLOSEST_POINTS,
                                                !queryAndTargetSwapped, shapeInputA, shapeInputB))
        {
            return;
        }
    }

    const int queryType = queryContext->m_dispatcher->m_baseTypeMap[query.m_shape->getType()];
    dispatchTable.m_dispatchFunctions[queryType][queryContext->m_dispatcher->m_baseTypeMap[targetShape->getType()]](queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, queryAndTargetSwapped, collector);
}

template <int MASKED_SIDE>
void unwrapMaskedShapeClosestPointsFunc(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                        const hknpQueryFilterData& targetShapeFilterData,
                                        const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector);

// src: PC_PDB_2019 0x140231c80
template <>
void unwrapMaskedShapeClosestPointsFunc<2>(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query,
                                           const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
                                           const hknpQueryFilterData& targetShapeFilterData,
                                           const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget,
                                           bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector)
{
    const hknpMaskedShape* maskedQueryShape = static_cast<const hknpMaskedShape*>(query.m_shape.val());
    const hknpMaskedShape* maskedTargetShape = static_cast<const hknpMaskedShape*>(targetShape);
    hknpClosestPointsQuery updatedQuery = query;
    hknpShapeQueryInfo updatedQueryShapeInfo(queryShapeInfo);
    hknpShapeQueryInfo updatedTargetShapeInfo(targetShapeInfo);
    updatedQueryShapeInfo.m_shapeKeyMask = maskedQueryShape->m_mask;
    updatedQuery.m_shape = maskedQueryShape->m_shape;
    updatedTargetShapeInfo.m_shapeKeyMask = maskedTargetShape->m_mask;
    _dispatchClosestPointsQuery(queryContext->m_dispatcher->m_closestPointsDispatchTable, queryContext, updatedQuery,
                                updatedQueryShapeInfo, maskedTargetShape->m_shape, targetShapeFilterData, updatedTargetShapeInfo,
                                queryToTarget, queryAndTargetSwapped, collector);
}
}
}   // namespace f4m_140231c80
