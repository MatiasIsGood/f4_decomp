// src/f4staging/f4blk_141780000_c_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "hkAabb16.h"
#include <intrin.h>

// @f4 0x14178c460
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178c460 {
// src: PC_PDB_2019 0x14178c460 (hknpHybridBroadPhase.cpp)
// Hybrid tree and visitor declarations follow 0x141793b40 and the sibling getClosestPoints.
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS

// src: Havok 2014.1.0 SDK Common/Base/Monitor/hkMonitorStream.h
class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;   // 0x00
        hkUint32 m_time0;   // 0x08
        hkUint32 m_time1;   // 0x0c
    };

    inline bool memoryAvailable() const { return m_end < m_capacityMinus16; }

    inline void timerCommand(const char* name)
    {
        if (memoryAvailable())
        {
            TimerCommand* h = reinterpret_cast<TimerCommand*>(m_end);
            h->m_commandAndMonitor = name;
            h->m_time0 = (hkUint32)__rdtsc();
            m_end = reinterpret_cast<char*>(h + 1);
        }
    }

    char* m_start;   // 0x00
    char* m_end;   // 0x08
    char* m_capacity;   // 0x10
    char* m_capacityMinus16;   // 0x18
    hkBool m_isBufferAllocatedOnTheHeap;   // 0x20
};

extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: PC_PDB_2019 0x14178c460 and SDK hkIntSpaceUtil.h
class hkIntSpaceUtil
{
public:
    inline void transformDirectionIntoIntSpace(hkVector4fParameter dir, hkVector4f& dirOut) const
    {
        dirOut = dir;
        dirOut.mul(m_bitScale);
    }

    hkVector4f m_bitOffsetLow;   // 0x00
    hkVector4f m_bitOffsetHigh;   // 0x10
    hkVector4f m_bitScale;   // 0x20
    hkVector4f m_bitScaleInv;   // 0x30
    hkAabb m_aabb;   // 0x40
};

// src: PDB 1.10.155 (the discriminant of the body id handle)
struct hknpBodyIdBaseDiscriminant {};
// src: PDB 1.10.155 (the discriminant of the material id handle)
struct hknpMaterialIdBaseDiscriminant {};

struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 2147483647,
        PRESET_WORLD = 0
    };

    hknpBodyId() {}
    hknpBodyId(Preset aePreset) : hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

struct hknpMaterialId : public hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>
{
    enum Preset
    {
        INVALID = 65535,
        PRESET_DEFAULT = 0
    };

    hknpMaterialId() {}
    hknpMaterialId(Preset aePreset) : hkHandle<unsigned short, 65535, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (the query type enumeration with its enumerators)
struct hknpCollisionQueryType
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
};

class hknpBody;
class hknpShape;
class hknpShapeKeyMask;

// src: PDB 1.10.155 (class layouts)
struct hknpShapeKeyPath
{
    hknpShapeKeyPath() : m_key(0xffffffff), m_size(0) {}

    void reset() { m_key = 0xffffffff; m_size = 0; }

    unsigned int m_key;
    int m_size;
};

// src: PDB 1.10.155 (shape query info and setFromInfo)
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

    hknpShapeQueryInfo()
    {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
        m_shapeConvexRadius = 0.0f;
    }

    hknpShapeQueryInfo(const hknpShapeQueryInfo& other) { setFromInfo(other); }

    void setFromInfo(const hknpShapeQueryInfo& other)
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
};

// src: PDB 1.10.155 (the query filter data: its members and the constructor)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}
};

class hkRefCountedProperties;
class __declspec(align(16)) hknpShape : public hkReferencedObject
{
public:
    virtual int getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};

// src: PC_PDB_2019 0x14178c460. Unused handle fields are shown as their storage types.
class hknpBody
{
public:
    hkTransformf m_transform;
    hkUint32 m_flags;
    hkUint32 m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    hkUint32 m_motionId;
    hkUint32 m_broadPhaseId;
    hknpMaterialId m_materialId;
    hkUint8 m_qualityId;
    hkUint8 m_timAngle;
    hkUint16 m_maxTimDistance;
    hkUint16 m_maxContactDistance;
    hkUint32 m_indexIntoActiveListOrDeactivatedIslandId;
    hkHalf m_radiusOfComCenteredBoundingSphere;
    hkUint8 m_spuFlags;
    hkUint8 m_shapeSizeDiv16;
    hkPackedUnitVector<4> m_motionToBodyRotation;
    hkUint64 m_userData;
};

// src: PDB 1.10.155 (the collision filter: isCollisionEnabled overloads)
class hknpCollisionFilter : public hkReferencedObject
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec : public hkReferencedObject
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;   // 0x00
    hknpQueryFilterData m_filterData;   // 0x08
    hkUint8 m_levelOfDetail;   // 0x18
};

struct hknpShapeCastQuery : public hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;   // 0x20
    hkcdRay m_ray;   // 0x30
    hkPadSpu<hkReal> m_accuracy;   // 0x60
    hkPadSpu<hkReal> m_startTolerance;   // 0x64
    hkPadSpu<hkReal> m_hitTolerance;   // 0x68
    hkPadSpu<const hknpBody*> m_body;   // 0x70
};

class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    int m_hints;
    hkSimdReal m_earlyOutThreshold;   // 0x10
};

class hknpTriangleShape;
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(hkReal radius = 0.0f);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }
    __declspec(align(16)) hkUint8 m_buffer[240];
};

class hknpCollisionQueryDispatcherBase;

struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(hknpTriangleShape* queryTriangle, hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle),
          m_externallyAllocatedTriangles(1)
    {
    }

    const hknpCollisionQueryDispatcherBase* m_dispatcher;   // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;   // 0x08
    hknpTriangleShape* m_queryTriangle;   // 0x10
    hknpTriangleShape* m_targetTriangle;   // 0x18
    unsigned int m_externallyAllocatedTriangles;   // 0x20
};

class hknpCollisionQueryDispatcherBase
{
public:
    void castShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget, bool queryShapeIsTarget, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;
};

class hknpWorld : public hkReferencedObject
{
public:
    uint8_t unknown010[0x1f0];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    uint8_t unknown208[0x430];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    uint8_t unknown640[0x90];
};

template <typename KEY, typename IDX, typename AABB>
class hknpHybridAabbTree
{
public:
    enum { INVALID_IDX = 0x7fffffff };

    struct Node
    {
        inline bool isLeaf() const { return m_childIdx[1] == INVALID_IDX; }

        __declspec(align(16)) AABB m_volume;   // 0x00
        int m_childIdx[2];   // 0x10
        int m_totalNumberOfLeafs;   // 0x18
    };

    struct LeafData
    {
        int m_numAabbs;   // 0x00
        hkUint32 m_age;   // 0x04
        __declspec(align(16)) AABB m_aabbs[31];   // 0x10
    };

    struct NodeManager
    {
        inline const Node& getNode(IDX idx) const { return m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;   // 0x00
        hkArray<IDX, hkContainerHeapAllocator> m_freeList;   // 0x10
    };

    NodeManager m_nodeManager;   // 0x00
    IDX m_rootNodeIdx;   // 0x20
    int m_numLeaves;   // 0x24
    int m_numObjects;   // 0x28
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;   // 0x30
    hkArray<IDX, hkContainerHeapAllocator> m_freeLeafDataIdx;   // 0x40
    int m_numObjPerLeaf;   // 0x50
};

typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> hknpHybridBroadPhaseTree;

class hknpBroadPhaseConfig;
class hknpHybridBroadPhaseTaskContext;

class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;   // 0x08
};

class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    virtual void castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation, const hknpBody* bodies,
        const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector) const;

    hknpHybridBroadPhaseTree* m_trees[8];   // 0x10
    hkBool m_isTreeVolatile[8];   // 0x50
    hkBool m_isTreeDirty[8];   // 0x58
    int m_numLayers;   // 0x60
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;   // 0x68
    hkUint8 unknown078[0x18];   // m_dirtyBodies (hkBitField)
    hkUint32 m_minDirtyBodiesBit;   // 0x90
    hkUint32 m_maxDirtyBodiesBit;   // 0x94
    hknpHybridBroadPhaseTaskContext* m_taskContext;   // 0x98
};

class hknpHybridBroadPhaseUtils
{
public:
    static void castShape(const hknpHybridBroadPhaseTree* tree, unsigned int rootIdx, const hkcdRay& rayInTreeSpace,
        const hkVector4f& halfExtentInTreeSpace, const hknpShapeCastQuery& query, const hkTransformf& queryToWorld,
        const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
        hknpCollisionQueryCollector* startCollector);
};

// src: Havok SDK hkcdRay.inl. Normalize signed zero before computing reciprocals.
static inline void setRayDirection(hkcdRay& ray, hkVector4fParameter direction, hkSimdFloat32Parameter fraction)
{
    hkVector4f zero; zero.setZero();
    hkVector4f directionV;
    directionV.setXYZ_W(direction, fraction);
    directionV.zeroIfTrue(directionV.equal(zero));
    ray.m_direction = directionV;

    // Q14: Expand HK_DIV_SET_MAX to reuse the zero vector for both comparisons.
    const hkVector4fComparison mask = directionV.equal(zero);
    hkVector4f inv;
    inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(directionV);
    hkVector4f limit;
    limit.setAll(3.40282e+38f);  // Same finite limit as the SDK reciprocal helper.
    limit.setFlipSign(limit, directionV);
    hkVector4f invDirection;
    invDirection.setSelect(mask, limit, inv);
    invDirection.setInt24W(directionV.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
    ray.m_invDirection = invDirection;
}

static inline void restoreExpandedAabb(const hkAabb16& aabb16, hkVector4fParameter halfExtent, hkAabb& aabbOut)
{
    hkIntVector iZero; iZero.setZero();
    hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabb16);
    hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
    hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
    iMi.convertS32ToF32(aabbOut.m_min);
    iMa.convertS32ToF32(aabbOut.m_max);
    aabbOut.m_max.add(halfExtent);
    aabbOut.m_min.sub(halfExtent);
}

// Q14: Take the node limit by value so both children see the same threshold.
static __forceinline hkBool32 intersectRayAabb(const hkcdRay& rayInTreeSpace, const hkAabb& bounds,
    hkSimdFloat32 limit, hkSimdFloat32& nearest)
{
    hkAabb relative;
    relative.m_min.setSub(bounds.m_min, rayInTreeSpace.m_origin);
    relative.m_max.setSub(bounds.m_max, rayInTreeSpace.m_origin);
    hkVector4f ta;
    ta.setMul(relative.m_min, rayInTreeSpace.m_invDirection);
    hkVector4f tb;
    tb.setMul(relative.m_max, rayInTreeSpace.m_invDirection);
    hkVector4f low;
    low.setMin(ta, tb);
    hkVector4f high;
    high.setMax(ta, tb);
    nearest = low.horizontalMax<3>();
    hkSimdFloat32 farthest = high.horizontalMin<3>();
    nearest.setMax(nearest, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    farthest.setMin(farthest, limit);
    return nearest.isLessEqual(farthest);
}

// Leaf visits use the live threshold because each hit can update the collector.
static inline hkBool32 intersectLeafAabb(const hkcdRay& ray, const hkAabb& aabb, hkSimdFloat32Parameter maxFraction,
    hkSimdFloat32& nearFraction)
{
    hkVector4f tMin; tMin.setSub(aabb.m_min, ray.m_origin);
    hkVector4f tMax; tMax.setSub(aabb.m_max, ray.m_origin);
    const hkVector4f invDirection = ray.m_invDirection;
    tMin.setMul(invDirection, tMin);
    tMax.setMul(invDirection, tMax);
    hkVector4f tNear; tNear.setMin(tMin, tMax);
    hkVector4f tFar; tFar.setMax(tMin, tMax);
    nearFraction.setMax(tNear.horizontalMax<3>(), hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    hkSimdFloat32 farFraction; farFraction.setMin(tFar.horizontalMin<3>(), maxFraction);
    return nearFraction.isLessEqual(farFraction);
}

static __forceinline void queryCastShape(hknpCollisionQueryContext* queryContext, const hknpShapeCastQuery& query,
    const hknpShapeQueryInfo& queryShapeInfoIn, const hknpShape* targetShape, const hknpQueryFilterData& targetFilterData,
    const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector, hknpCollisionQueryCollector* startCollector)
{
    hkMonitorStream* stream = hkMonitorStream__m_instance.getData();
    stream->timerCommand("TtCastShape");

    hkTransformf queryTransform;
    queryTransform = *queryShapeInfoIn.m_shapeToWorld;
    queryTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld, query.m_ray.m_origin);
    hknpShapeQueryInfo queryShapeInfo(queryShapeInfoIn);
    queryShapeInfo.m_shapeToWorld = &queryTransform;

    collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, query.m_ray.m_direction.getComponent<3>());

    hkTransformf queryToTarget;
    queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfoIn.m_shapeToWorld);

    queryContext->m_dispatcher->castShape(queryContext, query, queryShapeInfo, targetShape,
        targetFilterData, targetShapeInfo, queryToTarget, false, collector, startCollector);

    stream->timerCommand("Et");
}

namespace
{
    struct ShapeCastVisitor
    {
        __forceinline ShapeCastVisitor(const hknpShapeCastQuery& query, const hkcdRay& rayInTreeSpace, const hkVector4f& halfExtent,
            const hkTransformf& queryToWorld, const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
            hknpCollisionQueryCollector* startCollector)
            : m_halfExtent(halfExtent), m_queryContext(m_queryTriangle.getTriangleShape(), m_targetTriangle.getTriangleShape()), m_query(query),
              m_rayInTreeSpace(&rayInTreeSpace), m_bodies(bodies), m_collector(collector), m_startCollector(startCollector)
        {
            m_origin = query.m_ray.m_origin;
            m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
            m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
            m_queryShapeInfo.m_body = query.m_body;
            m_direction = query.m_ray.m_direction;
            m_maxFraction.setMin(m_direction.getComponent<3>(), collector->m_earlyOutThreshold);
            m_queryShapeInfo.m_rootShape = query.m_shape;
            m_queryShapeInfo.m_shapeToWorld = &queryToWorld;
        }
        ~ShapeCastVisitor();

        __forceinline void visit(const hknpHybridBroadPhaseTree::LeafData& leaf)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetFilterData;
            const int numAabbs = leaf.m_numAabbs;
            for (int i = 0; i < numAabbs; i++)
            {
                const hkAabb16& aabb16 = leaf.m_aabbs[i];
                hkAabb aabb;
                restoreExpandedAabb(aabb16, m_halfExtent, aabb);
                hkSimdFloat32 nearFraction;
                if (!intersectLeafAabb(*m_rayInTreeSpace, aabb, m_collector->m_earlyOutThreshold, nearFraction))
                    continue;

                const hkUint32 bodyId = (hkUint32(aabb16.m_key1) << 16) | aabb16.m_key;
                const hknpBody& body = m_bodies[bodyId];

                const hknpBody* queryBody = m_query.m_body;
                if (queryBody && body.m_id.value() == queryBody->m_id.value())
                    continue;
                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, queryBody->m_id, body.m_id))
                        continue;
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, m_query.m_filterData, body))
                        continue;
                }

                hkVector4f originInBody;
                hkVector4f directionInBody;
                originInBody._setTransformedInversePos(body.m_transform, m_origin);

                // src: SDK hkVector4f::_setRotatedInverseDir, using the transposed rotation.
                // Q14: Broadcast the direction components before unpacking the columns.
                hkVector4f dx; dx.setAll(m_direction.getComponent<0>());
                hkVector4f dy; dy.setAll(m_direction.getComponent<1>());
                hkVector4f dz; dz.setAll(m_direction.getComponent<2>());
                hkVector4f x, y, z;
                body.m_transform.getRotation().getCols(x, y, z);
                const hkQuadFloat32 xy = _mm_unpacklo_ps(x.m_quad, y.m_quad);
                const hkQuadFloat32 zz = _mm_shuffle_ps(_mm_unpackhi_ps(x.m_quad, y.m_quad), z.m_quad, _MM_SHUFFLE(3, 2, 1, 0));
                x.m_quad = _mm_movelh_ps(xy, z.m_quad);
                y.m_quad = _mm_shuffle_ps(_mm_movehl_ps(x.m_quad, xy), z.m_quad, _MM_SHUFFLE(3, 1, 1, 0));
                z.m_quad = zz;
                hkVector4f prod0; prod0.setMul(x, dx);
                hkVector4f prod1; prod1.setMul(y, dy);
                hkVector4f prod2; prod2.setMul(z, dz);
                directionInBody.setAdd(prod0, prod1);
                directionInBody.add(prod2);

                setRayDirection(m_query.m_ray, directionInBody, m_maxFraction);
                m_query.m_ray.m_origin = originInBody;

                const hknpShape* targetShape = body.m_shape;
                targetFilterData.m_materialId = body.m_materialId;
                targetFilterData.m_collisionFilterInfo = body.m_collisionFilterInfo;
                targetFilterData.m_userData = body.m_userData;
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::SHAPE_CAST, &body, targetShape, &targetFilterData);

                targetShapeInfo.m_body = &body;
                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_shapeToWorld = &body.m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;
                queryCastShape(&m_queryContext, m_query, m_queryShapeInfo, targetShape, targetFilterData, targetShapeInfo,
                    m_collector, m_startCollector);
                m_maxFraction = m_collector->m_earlyOutThreshold;
            }
        }

        hkVector4f m_origin;   // 0x00
        hkVector4f m_direction;   // 0x10
        hkVector4f m_halfExtent;   // 0x20
        hkSimdFloat32 m_maxFraction;   // 0x30
        hknpInplaceTriangleShape m_queryTriangle;   // 0x40
        hknpInplaceTriangleShape m_targetTriangle;   // 0x130
        hknpCollisionQueryContext m_queryContext;   // 0x220
        hknpShapeCastQuery m_query;   // 0x250
        const hkcdRay* m_rayInTreeSpace;   // 0x2d0
        const hknpBody* m_bodies;   // 0x2d8
        hknpCollisionQueryCollector* m_collector;   // 0x2e0
        hknpCollisionQueryCollector* m_startCollector;   // 0x2e8
        hknpShapeQueryInfo m_queryShapeInfo;   // 0x2f0
    };
}

__forceinline void hknpHybridBroadPhaseUtils::castShape(const hknpHybridBroadPhaseTree* tree, unsigned int rootIdx,
    const hkcdRay& rayInTreeSpace, const hkVector4f& halfExtentInTreeSpace, const hknpShapeCastQuery& query,
    const hkTransformf& queryToWorld, const hknpBody* bodies, const hknpWorld& world, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector)
{
    typedef hknpHybridBroadPhaseTree Tree;

    ShapeCastVisitor visitor(query, rayInTreeSpace, halfExtentInTreeSpace, queryToWorld, bodies, world, collector, startCollector);

    if (tree->m_rootNodeIdx != Tree::INVALID_IDX)
    {
        hkInplaceArray<unsigned int, 128> stack;
        unsigned int iIdx = rootIdx;
        for (;;)
        {
            const Tree::Node& node = tree->m_nodeManager.getNode(iIdx);
            if (!node.isLeaf())
            {
                int iIdx0 = node.m_childIdx[0];
                int iIdx1 = node.m_childIdx[1];
                const Tree::Node& node1 = tree->m_nodeManager.getNode(iIdx1);
                const Tree::Node& node0 = tree->m_nodeManager.getNode(iIdx0);
                hkAabb aabb0; restoreExpandedAabb(node0.m_volume, halfExtentInTreeSpace, aabb0);
                hkAabb aabb1; restoreExpandedAabb(node1.m_volume, halfExtentInTreeSpace, aabb1);
                hkSimdFloat32 near0, near1;
                hkBool32 intersect0 = intersectRayAabb(rayInTreeSpace, aabb0, visitor.m_maxFraction, near0);
                hkBool32 intersect1 = intersectRayAabb(rayInTreeSpace, aabb1, visitor.m_maxFraction, near1);
                if (intersect0 & intersect1)
                {
                    if (near0 < near1)
                    {
                        iIdx = iIdx0;
                        stack.pushBack(iIdx1);
                    }
                    else
                    {
                        iIdx = iIdx1;
                        stack.pushBack(iIdx0);
                    }
                    continue;
                }
                else if (intersect0)
                {
                    iIdx = iIdx0;
                    continue;
                }
                else if (intersect1)
                {
                    iIdx = iIdx1;
                    continue;
                }
            }
            else
            {
                visitor.visit(tree->m_leafDatas[node.m_childIdx[0]]);
            }

            if (stack.isEmpty())
                break;
            iIdx = stack.back();
            stack.popBack();
        }
    }
}

// src: PC_PDB_2019 0x14178c460
void hknpHybridBroadPhase::castShape(const hknpShapeCastQuery& query, const hkRotationf& queryShapeOrientation,
    const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector,
    hknpCollisionQueryCollector* startCollector) const
{
    hkTransformf queryToWorld;
    queryToWorld.set(queryShapeOrientation, query.m_ray.m_origin);

    hkAabb aabb;
    query.m_shape->calcAabb(queryToWorld, aabb);
    hkSimdFloat32 aabbExpansion;
    aabbExpansion.setMax(hkSimdFloat32::getConstant<HK_QUADREAL_0>(), hkSimdFloat32::fromFloat(query.m_startTolerance));
    aabb.expandBy(aabbExpansion);

    // Both endpoints are continuous positions in tree space, without integer rounding.
    const hkVector4f offset = intSpaceUtil.m_bitOffsetLow;
    hkAabb intAabb;
    intAabb.m_min.setAdd(aabb.m_min, offset);
    intAabb.m_max.setAdd(aabb.m_max, offset);
    intAabb.m_min.setMul(intAabb.m_min, intSpaceUtil.m_bitScale);
    intAabb.m_max.setMul(intAabb.m_max, intSpaceUtil.m_bitScale);
    hkVector4f intHalfExtents;
    intAabb.getHalfExtents(intHalfExtents);
    hkVector4f intOrigin;
    intAabb.getCenter(intOrigin);

    // Q14: Copy the direction after computing the bounds, then transform it in place.
    const hkVector4f direction = query.m_ray.m_direction;
    hkVector4f intDirection;
    intSpaceUtil.transformDirectionIntoIntSpace(direction, intDirection);
    hkcdRay intRay;
    setRayDirection(intRay, intDirection, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    intRay.m_origin = intOrigin;

    for (hkUint8 i = 0; i < m_numLayers; i++)
    {
        if (query.m_filter && !query.m_filter->isCollisionEnabled(hknpCollisionQueryType::SHAPE_CAST, i))
            continue;

        const hknpHybridBroadPhaseTree* tree = m_trees[i];
        hknpHybridBroadPhaseUtils::castShape(tree, tree->m_rootNodeIdx, intRay, intHalfExtents, query, queryToWorld,
            bodies, world, collector, startCollector);
    }
}
}   // namespace f4m_14178c460
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
