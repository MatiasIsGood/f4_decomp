// src/f4staging/f4blk_140820000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x140827b60
namespace f4m_140827b60 {
// The flipped shape cast for compressed mesh shapes: the unit's shapeCastFlipped template for castShapeFunc over
// hknpCompressedMeshShape (src: PC_PDB_2019 0x14022fcb0). It sits in an anonymous namespace, so it keeps its FUN_ name.
// It casts the target shape against the query shape instead, then flips the hits back for the caller's collectors.

class hknpShape;
class hknpBody;
class hknpTriangleShape;
class hknpCollisionFilter;
struct hknpCollisionResult;

// src: Havok 2014.1.0 SDK, Geometry/Internal/Types/hkcdRay.h (its data members)
struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

// Private stand-ins until include/ has these types.
// src: PDB 1.10.155 (member layout)
struct hknpMaterialIdBaseDiscriminant {};
struct hknpMaterialId : public hkHandle<unsigned short, 0xFFFF, hknpMaterialIdBaseDiscriminant>
{
};

struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy;
    hkPadSpu<float> m_startTolerance;
    hkPadSpu<float> m_hitTolerance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    uint8_t unknown008[0x18];
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    uint8_t unknown028[0x38];
};

struct hknpCollisionQueryContext
{
    uint8_t unknown000[0x10];
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint8_t unknown020[0x8];
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(const hkVector4f& castDirectionWS, hknpCollisionQueryCollector* childCollector)
    {
        m_castDirectionWS = castDirectionWS;
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
    virtual void reset();
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;
    virtual void addHit(const hknpCollisionResult& hit);

    hknpCollisionQueryCollector* m_childCollector;
};

// src: Havok 2014.1.0 SDK, Common/Base/Algorithm/Sort/hkSort.h
namespace hkAlgorithm
{
    template <typename T>
    inline void swap(T& x, T& y)
    {
        T t(x);
        x = y;
        y = t;
    }
}

class hknpCompressedMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector);
};

void FUN_140827b60(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    flippedDirection.setNeg<3>(flippedDirection);

    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction = flippedDirection;
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;

    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);

    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);

    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector,
            &flipBackStartCollector);
    }
    else
    {
        hknpCompressedMeshShape::castShapeImpl(queryContext, flippedQuery, targetShapeInfo, query.m_shape,
            flippedTargetShapeFilterData, queryShapeInfo, !queryAndTargetSwapped, &flipBackCollector, 0);
    }

    hkAlgorithm::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_140827b60

// @f4 0x140827d80
namespace f4m_140827d80 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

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

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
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

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpDynamicCompoundShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140827d80
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpDynamicCompoundShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace f4m_140827d80

// @f4 0x140827fa0
namespace f4m_140827fa0 {
class hknpBody;
class hknpCollisionFilter;
class hknpCollisionQueryDispatcherBase;
class hknpShape;
class hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpTriangleShape;
struct hknpCollisionResult;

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

struct hknpShapeQueryInfo
{
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hkUint32 m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned int> m_shapeIsScaled;
    hkPadSpu<unsigned int> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;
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

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0)
    {
        m_earlyOutHitFraction = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }

    virtual ~hknpCollisionQueryCollector() {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    unsigned int m_hints;
    hkSimdFloat32 m_earlyOutHitFraction;
};

class hknpFlippedShapeCastQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedShapeCastQueryCollector(hkVector4fParameter castDirectionWS, hknpCollisionQueryCollector* childCollector)
        : m_castDirectionWS(castDirectionWS), m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkVector4f m_castDirectionWS;
    hknpCollisionQueryCollector* m_childCollector;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
        : m_childCollector(childCollector)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction = m_childCollector->m_earlyOutHitFraction;
    }

    virtual void reset();
    virtual void addHit(const hknpCollisionResult& hit);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hknpCollisionQueryCollector* m_childCollector;
};

class hknpExternMeshShape
{
public:
    static void castShapeImpl(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

namespace
{
namespace hknpCastShapeFuncs
{
typedef void (*ShapeCastFunc)(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector);

template <class SHAPE>
void castShapeFunc(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    SHAPE::castShapeImpl(queryContext, query, queryShapeInfo, targetShape, targetShapeFilterData, targetShapeInfo,
        queryAndTargetSwapped, collector, startCollector);
}

// src: PC_PDB_2019 0x140827fa0
template <ShapeCastFunc FUNC>
void shapeCastFlipped(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget, bool queryAndTargetSwapped, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    hkVector4f flippedDirection;
    flippedDirection._setRotatedInverseDir(queryToTarget.getRotation(), query.m_ray.m_direction);
    hknpShapeCastQuery flippedQuery = query;
    flippedQuery.m_filterData = targetShapeFilterData;
    flippedQuery.m_ray.m_direction.setNeg<3>(flippedDirection);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_body = targetShapeInfo.m_body;
    hknpQueryFilterData flippedTargetShapeFilterData = query.m_filterData;
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
    hkVector4f castDirectionWS;
    castDirectionWS.setRotatedDir(targetShapeInfo.m_shapeToWorld->getRotation(), query.m_ray.m_direction);
    hknpFlippedShapeCastQueryCollector flipBackCollector(castDirectionWS, collector);
    if (startCollector)
    {
        hknpFlippedGetClosestPointsQueryCollector flipBackStartCollector(startCollector);
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, &flipBackStartCollector);
    }
    else
    {
        FUNC(queryContext, flippedQuery, targetShapeInfo, query.m_shape, flippedTargetShapeFilterData, queryShapeInfo,
            queryToTarget, !queryAndTargetSwapped, &flipBackCollector, nullptr);
    }
    hkMath::swap(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}

template void shapeCastFlipped<&castShapeFunc<hknpExternMeshShape> >(hknpCollisionQueryContext*,
    const hknpShapeCastQuery&, const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
    const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*,
    hknpCollisionQueryCollector*);
}
}
}   // namespace f4m_140827fa0
