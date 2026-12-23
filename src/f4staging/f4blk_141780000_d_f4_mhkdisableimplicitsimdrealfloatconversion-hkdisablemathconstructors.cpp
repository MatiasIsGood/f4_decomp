// src/f4staging/f4blk_141780000_d_f4_mhkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "hkAabb16.h"

// @f4 0x14178d920
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14178d920 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/Aabb16/hkAabb16.h (shared layout + getKey helper)
static inline void hkAabb16_getKey(const hkAabb16& a, unsigned int& key) { key = (a.m_key1 << 16) | a.m_key; }

// src: Havok 2014.1.0 SDK, Common/Base/Types/Geometry/IntSpaceUtil/hkIntSpaceUtil.h (the one used member)
class hkIntSpaceUtil
{
public:
    inline hkAabb restoreAabb(const hkAabb16& aabbI) const
    {
        hkAabb aabbOut;
        hkIntVector iZero; iZero.setZero();
        hkIntVector intAabb; intAabb.load<4>((const unsigned int*)&aabbI);
        hkIntVector iMi; iMi.setCombineHead16To32(iZero, intAabb);
        hkIntVector iMa; iMa.setCombineTail16To32(iZero, intAabb);
        hkVector4f mi; iMi.convertS32ToF32(mi);
        hkVector4f ma; iMa.convertS32ToF32(ma);
        mi.mul(m_bitScaleInv);
        ma.mul(m_bitScaleInv);
        mi.sub(m_bitOffsetLow);
        ma.sub(m_bitOffsetLow);
        aabbOut.m_min = mi;
        aabbOut.m_max = ma;
        return aabbOut;
    }

    hkVector4f m_bitOffsetLow;
    hkVector4f m_bitOffsetHigh;
    hkVector4f m_bitScale;
    hkVector4f m_bitScaleInv;
    hkAabb m_aabb;
};

// src: Havok 2014.1.0 SDK, Geometry/Internal/Algorithms/Distance/hkcdDistanceAabbAabb.inl
inline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkAabb& a, const hkVector4f& center, const hkVector4f& halfExtents)
{
    hkVector4f expandedMin; expandedMin.setSub(a.m_min, halfExtents);
    hkVector4f expandedMax; expandedMax.setAdd(a.m_max, halfExtents);

    hkVector4f projection;
    projection.setMin(expandedMax, center);
    projection.setMax(expandedMin, projection);

    return projection.distanceToSquared(center);
}

class hkMonitorStream;
extern hkThreadLocalData<hkMonitorStream*> hkMonitorStream__m_instance;

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.h (members and the used inline members)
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
    };

    static inline hkMonitorStream* getInstancePtr() { return hkMonitorStream__m_instance.getData(); }
    inline char* getEnd() { return m_end.val(); }
    inline char* getCapacityMinus16() { return m_capacityMinus16.val(); }
    inline hkBool memoryAvailable() { return getEnd() < getCapacityMinus16(); }
    inline void setEnd(char* ptr) { m_end = ptr; }

    hkPadSpu<char*> m_start;
    hkPadSpu<char*> m_end;
    hkPadSpu<char*> m_capacity;
    hkPadSpu<char*> m_capacityMinus16;
    hkBool m_isBufferAllocatedOnTheHeap;
};

// src: Havok 2014.1.0 SDK, Common/Base/Monitor/hkMonitorStream.inl (the scoped timer helper: its constructor and destructor)
class hkTimeFunctionHelper
{
public:
    inline hkTimeFunctionHelper(hkMonitorStream* ptr) : m_streamPtr(ptr) {}
    inline ~hkTimeFunctionHelper()
    {
        if (m_streamPtr->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(m_streamPtr->getEnd());
            h->m_commandAndMonitor = "Et";
            h->m_time0 = (unsigned int)__rdtsc();
            m_streamPtr->setEnd(reinterpret_cast<char*>(h + 1));
        }
    }
    hkMonitorStream* m_streamPtr;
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

// src: PDB 1.10.155 (the shape query info: its members at their offsets, the constructors and setFromInfo)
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
        m_body = (const hknpBody*)0;
        m_rootShape = (const hknpShape*)0;
        m_shapeKeyPath.reset();
        m_parentShape = (const hknpShape*)0;
        m_shapeScale.setAll(1.0f);
        m_shapeToWorld = (const hkTransformf*)0;
        m_shapeKeyMask = (const hknpShapeKeyMask*)0;
        m_shapeScaleOffset.setZero();
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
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

// src: PDB 1.10.155 (the query filter data: its members, the constructor and setFromBody)
struct hknpQueryFilterData
{
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned int> m_collisionFilterInfo;
    hkPadSpu<unsigned __int64> m_userData;

    hknpQueryFilterData() : m_materialId(hknpMaterialId::INVALID), m_collisionFilterInfo(0), m_userData(0) {}

    void setFromBody(const hknpBody& body);
};

// src: PDB 1.10.155 (the shape: the convex radius at its offset; the rest is a gap named by its offset)
class hknpShape : public hkReferencedObject
{
public:
    virtual void unknownSlot020();
    virtual void unknownSlot028();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    hkUint16 m_flags;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    const void* m_properties;
    hkUint64 unknown028;
};

// src: PDB 1.10.155 (the body: its members at their offsets)
class hknpBody
{
public:
    hkTransformf m_transform;
    uint8_t unknown040[4];
    unsigned int m_collisionFilterInfo;
    const hknpShape* m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id;
    hknpBodyId m_nextAttachedBodyId;
    uint8_t unknown068[4];
    unsigned int m_broadPhaseId;
    hknpMaterialId m_materialId;
    uint8_t unknown072;
    unsigned char m_timAngle;
    unsigned short m_maxTimDistance;
    unsigned short m_maxContactDistance;
    unsigned int m_indexIntoActiveListOrDeactivatedIslandId;
    uint8_t unknown07c[3];
    unsigned char m_shapeSizeDiv16;
    uint8_t unknown080[8];
    unsigned __int64 m_userData;
};

// src: PDB 1.10.155 (setFromBody)
inline void hknpQueryFilterData::setFromBody(const hknpBody& body)
{
    m_materialId = body.m_materialId;
    m_collisionFilterInfo = body.m_collisionFilterInfo;
    m_userData = body.m_userData;
}

// src: PDB 1.10.155 (the collision filter: the two isCollisionEnabled overloads)
class hknpCollisionFilter
{
public:
    virtual ~hknpCollisionFilter();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, unsigned char layerIndex) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, const hknpQueryFilterData& queryFilterData, const hknpBody& body) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum queryType, hknpBodyId queryBodyId, hknpBodyId targetBodyId) const;
};

// src: PDB 1.10.155 (the shape tag codec: overrideInitialFilterData)
class hknpShapeTagCodec
{
public:
    virtual ~hknpShapeTagCodec();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum queryType, const hknpBody* body, const hknpShape* targetShape, hknpQueryFilterData* targetShapeFilterData) const;
};

// src: PDB 1.10.155 (the collector: the early-out threshold at its offset)
class hknpCollisionQueryCollector
{
public:
    uint8_t unknown000[0x10];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (the query context: its members)
struct hknpCollisionQueryContext
{
    hknpCollisionQueryContext(struct hknpTriangleShape* queryTriangle, struct hknpTriangleShape* targetTriangle)
        : m_dispatcher(0), m_shapeTagCodec(0), m_queryTriangle(queryTriangle), m_targetTriangle(targetTriangle), m_externallyAllocatedTriangles(true)
    {
    }

    inline ~hknpCollisionQueryContext();

    const class hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    struct hknpTriangleShape* m_queryTriangle;
    struct hknpTriangleShape* m_targetTriangle;
    unsigned int m_externallyAllocatedTriangles;
};

// src: PDB 1.10.155 (the query: the filter, the filter data and the level of detail)
struct hknpCollisionQuery
{
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
    uint8_t unknown019[7];
};

// src: PDB 1.10.155 (the closest-points query: its members)
struct hknpClosestPointsQuery : hknpCollisionQuery
{
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

// src: PDB 1.10.155 (the dispatcher base: getClosestPoints)
class hknpCollisionQueryDispatcherBase
{
public:
    void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape* targetShape, const hknpQueryFilterData& filterData, const hknpShapeQueryInfo& targetShapeInfo, const hkTransformf& queryToTarget, bool queryShapeIsBody, hknpCollisionQueryCollector* collector) const;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.inl (setEOT)
inline void hknpShapeQueryInterface_setEOT(const hkSimdFloat32& maxFractionOrDistance, hkSimdFloat32* collectorEOT)
{
    collectorEOT->setMin(*collectorEOT, maxFractionOrDistance);
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/hknpShapeQueryInterface.h (getClosestPoints, the timed closest-points helper)
class hknpShapeQueryInterface
{
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* queryContext, const hknpClosestPointsQuery& query, const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData, const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) // inlined at its call site, as in the game
    {
        hkMonitorStream* timerStream = hkMonitorStream::getInstancePtr();
        if (timerStream->memoryAvailable())
        {
            hkMonitorStream::TimerCommand* __restrict h = reinterpret_cast<hkMonitorStream::TimerCommand*>(timerStream->getEnd());
            h->m_commandAndMonitor = "TtGetClosestPoints";
            h->m_time0 = (unsigned int)__rdtsc();
            timerStream->setEnd(reinterpret_cast<char*>(h + 1));
        }
        hkTimeFunctionHelper timerHelper(timerStream);

        hknpShapeQueryInfo queryShapeInfoWithConvexRadius(queryShapeInfo);
        queryShapeInfoWithConvexRadius.m_shapeConvexRadius = query.m_shape->m_convexRadius;

        hknpShapeQueryInfo targetShapeInfoWithConvexRadius(targetShapeInfo);
        targetShapeInfoWithConvexRadius.m_shapeConvexRadius = targetShape.m_convexRadius;

        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);

        hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        hknpShapeQueryInterface_setEOT(maxDist, &collector->m_earlyOutThreshold);

        queryContext->m_dispatcher->getClosestPoints(queryContext, query, queryShapeInfoWithConvexRadius, &targetShape, targetShapeFilterData, targetShapeInfoWithConvexRadius, queryToTarget, false, collector);
    }
};

// src: PDB 1.10.155 (the triangle shape: its size; the rest is a gap named by its offset)
struct hknpTriangleShape : public hkReferencedObject
{
    uint8_t unknown010[0xe0];
};

// src: PDB 1.10.155 (the in-place triangle shape: its buffer and constructor)
class hknpInplaceTriangleShape
{
public:
    hknpInplaceTriangleShape(float radius = 0.0f);

    hknpTriangleShape* getTriangleShape() { return reinterpret_cast<hknpTriangleShape*>(m_buffer); }

    __declspec(align(16)) hkUint8 m_buffer[0xf0];
};

// src: PDB 1.10.155 (the hybrid tree: its node, leaf data, node manager and members at their offsets)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
class hknpHybridAabbTree
{
public:
    struct Node
    {
        struct NodeDataType
        {
            unsigned int m_childIdx[2];
        };

        struct NodeLeafType
        {
            unsigned int m_leafArrayIdx;
            unsigned int m_leafFlg;
        };

        bool isLeaf() const { return m_leafData.m_leafFlg == 0x7fffffff; }

        AabbTreeBox m_volume;
        union
        {
            NodeDataType m_nodeData;
            NodeLeafType m_leafData;
        };
        int m_totalNumberOfLeafs;
        uint8_t unknown01c[4];
    };

    struct LeafData
    {
        int m_numAabbs;
        unsigned int m_age;
        uint8_t unknown008[8];
        AabbTreeBox m_aabbs[31];
    };

    class NodeManager
    {
    public:
        const Node* getNode(unsigned int idx) const { return &m_nodes[idx]; }
        Node* getNode(unsigned int idx) { return &m_nodes[idx]; }

        hkArray<Node, hkContainerHeapAllocator> m_nodes;
        hkArray<unsigned int, hkContainerHeapAllocator> m_freeList;
    };

    const Node* getNode(unsigned int idx) const { return m_nodeManager.getNode(idx); }

    template <typename Visitor>
    static void closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor);

    NodeManager m_nodeManager;
    unsigned int m_rootNodeIdx;
    int m_numLeaves;
    int m_numObjects;
    uint8_t unknown02c[4];
    hkArray<LeafData, hkContainerHeapAllocator> m_leafDatas;
    hkArray<unsigned int, hkContainerHeapAllocator> m_freeLeafDataIdx;
    int m_numObjPerLeaf;
};

// src: PDB 1.10.155 (the context destructor)
__forceinline hknpCollisionQueryContext::~hknpCollisionQueryContext()
{
    if (!m_externallyAllocatedTriangles)
    {
        m_queryTriangle->removeReference();
        m_targetTriangle->removeReference();
    }
}

// src: PDB 1.10.155 (the world: the dispatcher and the shape tag codec at their offsets; the rest is a gap named by its offset)
class hknpWorld : public hkReferencedObject
{
public:
    uint8_t unknown010[0x1f0];
    hknpCollisionQueryDispatcherBase* m_collisionQueryDispatcher;
    uint8_t unknown208[0x430];
    hkRefPtr<hknpShapeTagCodec> m_shapeTagCodec;
    uint8_t unknown640[0x90];
};

namespace
{
    // src: PC_PDB_2019 `anonymous-namespace'::ClosestPointVisitor (members at their offsets); constructor signature from PC_PDB_2019 0x1417986a0
    struct ClosestPointVisitor
    {
        hkVector4f m_queryStartPoint;
        hkVector4f m_posInWorldSpace;
        hkVector4f m_halfExtentInWorldSpace;
        hkSimdFloat32 m_maxDistSquared;
        hknpInplaceTriangleShape m_queryTriangle;
        hknpInplaceTriangleShape m_targetTriangle;
        hknpCollisionQueryContext m_queryContext;
        const hknpClosestPointsQuery& m_query;
        const hknpBody* m_bodies;
        hknpCollisionQueryCollector* m_collector;
        hknpShapeQueryInfo m_queryShapeInfo;
        const hkIntSpaceUtil& m_intSpaceUtil;

        ClosestPointVisitor(const hknpClosestPointsQuery& query, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hknpBody* bodies, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector)
            : m_posInWorldSpace(posInWorldSpace)
            , m_halfExtentInWorldSpace(halfExtentInWorldSpace)
            , m_queryContext(m_queryTriangle.getTriangleShape(), m_targetTriangle.getTriangleShape())
            , m_query(query)
            , m_bodies(bodies)
            , m_collector(collector)
            , m_intSpaceUtil(intSpaceUtil)
        {
        }

        hkSimdFloat32 maxDistSquared() const { return m_maxDistSquared; }

        // Q14: Return the expanded corners together to retain one aligned half-extent load.
        inline hkAabb getExpandedBounds(const hkAabb16& aabb16, const hkVector4f& extent) const
        {
            const hkAabb aabb = m_intSpaceUtil.restoreAabb(aabb16);
            hkVector4f expandedMin;
            expandedMin.setSub(aabb.m_min, extent);
            hkVector4f expandedMax;
            expandedMax.m_quad = _mm_add_ps(
                _mm_load_ps(reinterpret_cast<const float*>(&aabb.m_max)),
                _mm_load_ps(reinterpret_cast<const float*>(&extent)));
            return hkAabb(expandedMin, expandedMax);
        }

        __forceinline void visit(const hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16>::LeafData& leafData)
        {
            hknpShapeQueryInfo targetShapeInfo;
            hknpQueryFilterData targetShapeFilterData;

            const int numAabbs = leafData.m_numAabbs;
            for (int aabbIndex = 0; aabbIndex < numAabbs; ++aabbIndex)
            {
                const hkAabb16& aabb16 = leafData.m_aabbs[aabbIndex];

                hkAabb bounds = getExpandedBounds(aabb16, m_halfExtentInWorldSpace);
                hkVector4f projection;
                projection.setMin(bounds.m_max, m_posInWorldSpace);
                projection.setMax(bounds.m_min, projection);
                projection.sub(m_posInWorldSpace);
                // Q14: Reuse the lower corner for the squared displacement after clamping.
                bounds.m_min.setMul(projection, projection);
                if (bounds.m_min.horizontalAdd<3>().isGreater(m_maxDistSquared))
                {
                    continue;
                }

                unsigned int targetBodyId;
                hkAabb16_getKey(aabb16, targetBodyId);
                const hknpBody* body = &m_bodies[targetBodyId];
                const hknpBody* queryBody = m_query.m_body;

                if (queryBody && (body->m_id == queryBody->m_id))
                {
                    continue;
                }

                if (m_query.m_filter)
                {
                    if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, queryBody->m_id, body->m_id))
                    {
                        continue;
                    }
                    if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query.m_filterData, *body))
                    {
                        continue;
                    }
                }

                const hknpShape* targetShape = body->m_shape;
                targetShapeFilterData.setFromBody(*body);
                m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, body, targetShape, &targetShapeFilterData);

                targetShapeInfo.m_rootShape = targetShape;
                targetShapeInfo.m_body = body;
                targetShapeInfo.m_shapeToWorld = &body->m_transform;
                targetShapeInfo.m_shapeConvexRadius = targetShape->m_convexRadius;

                hknpShapeQueryInterface::getClosestPoints(&m_queryContext, m_query, m_queryShapeInfo, *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);

                m_maxDistSquared = m_collector->m_earlyOutThreshold * m_collector->m_earlyOutThreshold;
            }
        }
    };
}

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/BroadPhase/Hybrid/hknpHybridAabbTree.inl (closestPoint)
template <typename AabbTreeNodeIndex, typename AabbTreeLeafIndex, typename AabbTreeBox>
template <typename Visitor>
__forceinline void hknpHybridAabbTree<AabbTreeNodeIndex, AabbTreeLeafIndex, AabbTreeBox>::closestPoint(const hknpHybridAabbTree* tree, AabbTreeNodeIndex rootNodeIdx, const hkVector4f& posInWorldSpace, const hkVector4f& halfExtentInWorldSpace, const hkIntSpaceUtil& intSpaceUtil, Visitor& visitor)
{
    if (tree->m_rootNodeIdx == 0x7fffffff)
    {
        return;
    }

    hkInplaceArray<unsigned int, 128, hkContainerHeapAllocator> stack;
    unsigned int iIdx = rootNodeIdx;
    while (true)
    {
        const Node* node = tree->getNode(iIdx);
        if (!node->isLeaf())
        {
            unsigned int iIdx0 = node->m_nodeData.m_childIdx[0];
            unsigned int iIdx1 = node->m_nodeData.m_childIdx[1];
            const Node* node0 = tree->getNode(iIdx0);
            const Node* node1 = tree->getNode(iIdx1);

            hkAabb aabb0 = intSpaceUtil.restoreAabb(node0->m_volume);
            hkAabb aabb1 = intSpaceUtil.restoreAabb(node1->m_volume);

            const hkSimdFloat32 maxDist = visitor.maxDistSquared();
            hkSimdFloat32 squaredDist0 = hkcdAabbAabbDistanceSquared(aabb0, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect0 = squaredDist0.isLessEqual(maxDist);

            hkSimdFloat32 squaredDist1 = hkcdAabbAabbDistanceSquared(aabb1, posInWorldSpace, halfExtentInWorldSpace);
            unsigned int intersect1 = squaredDist1.isLessEqual(maxDist);

            if ((intersect0 & intersect1) != 0)
            {
                if (squaredDist0 < squaredDist1)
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
            if (intersect0)
            {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1)
            {
                iIdx = iIdx1;
                continue;
            }
        }
        else
        {
            const unsigned int leafIdx = node->m_leafData.m_leafArrayIdx;
            visitor.visit(tree->m_leafDatas[leafIdx]);
        }

        if (stack.isEmpty())
        {
            break;
        }
        iIdx = stack.back();
        stack.popBack();
    }
}

class hknpBroadPhaseConfig;

// src: PDB 1.10.155 (the broad phase base)
class hknpBroadPhase
{
public:
    virtual ~hknpBroadPhase();
    hkRefPtr<const hknpBroadPhaseConfig> m_broadPhaseConfig;
};

// src: PDB 1.10.155 (the hybrid broad phase: the trees and the layer count at their offsets)
class hknpHybridBroadPhase : public hknpBroadPhase
{
public:
    typedef hknpHybridAabbTree<unsigned int, unsigned int, hkAabb16> Tree;

    virtual void getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const;

    Tree* m_trees[8];
    hkBool m_isTreeVolatile[8];
    hkBool m_isTreeDirty[8];
    int m_numLayers;
    hkArray<int, hkContainerHeapAllocator> m_collideTreePairs;
    uint8_t unknown078[0x18];  // m_dirtyBodies (hkBitField)
    unsigned int m_minDirtyBodiesBit;
    unsigned int m_maxDirtyBodiesBit;
    class hknpHybridBroadPhaseTaskContext* m_taskContext;
};

// src: PC_PDB_2019 0x14178d920
void hknpHybridBroadPhase::getClosestPoints(const hknpClosestPointsQuery& query, const hkTransformf& queryShapeTransform, const hknpBody* bodies, const hknpWorld& world, const hkIntSpaceUtil& intSpaceUtil, hknpCollisionQueryCollector* collector) const
{
    hkAabb queryShapeAabb;
    query.m_shape->calcAabb(queryShapeTransform, queryShapeAabb);

    hkVector4f halfExtent;
    hkVector4f center;
    queryShapeAabb.getCenter(center);
    queryShapeAabb.getHalfExtents(halfExtent);

    for (unsigned char i = 0; i < m_numLayers; i++)
    {
        if (query.m_filter && !query.m_filter->isCollisionEnabled(hknpCollisionQueryType::GET_CLOSEST_POINTS, i))
        {
            continue;
        }

        // Q14: Read the root before constructing the per-layer visitor.
        const Tree* tree = m_trees[i];
        const unsigned int rootNodeIdx = tree->m_rootNodeIdx;
        {
            ClosestPointVisitor visitor(query, center, halfExtent, bodies, intSpaceUtil, collector);
            visitor.m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
            visitor.m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
            visitor.m_queryShapeInfo.m_body = query.m_body;
            visitor.m_queryShapeInfo.m_rootShape = query.m_shape;
            visitor.m_queryShapeInfo.m_shapeToWorld = &queryShapeTransform;
            hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
            maxDist.setMin(maxDist, collector->m_earlyOutThreshold);
            visitor.m_maxDistSquared = maxDist * maxDist;
            Tree::closestPoint(tree, rootNodeIdx, center, halfExtent, intSpaceUtil, visitor);
        }
    }
}
}   // namespace f4m_14178d920
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
