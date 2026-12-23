// src/f4staging/f4blk_141790000_c_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"

// @f4 0x14179cb20
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179cb20 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const char DAT_142cbf210[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    char *m_start;
    TimerCommand *m_end;
    char *m_capacity;
    TimerCommand *m_capacityMinus16;
    void timer(const char *name) {
        TimerCommand *entry = m_end;
        if (entry < m_capacityMinus16) {
            entry->m_commandAndMonitor = name;
            unsigned ticks = static_cast<unsigned>(__rdtsc());
            entry->m_time0 = ticks;
            m_end = entry + 1;
        }
    }
    static hkMonitorStream &getInstance() {
        return *static_cast<hkMonitorStream *>(TlsGetValue(DAT_145b02f18));
    }
};

template <class Index, class Data, class Bounds> class hknpHybridAabbTree {
  public:
    struct Node {
        Bounds m_volume;
        int m_children[2];
        int m_totalNumberOfLeafs;
        int m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        unsigned m_reserved[2];
        Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
class hkIntSpaceUtil {
  public:
    hkVector4f m_bitOffsetLow, m_bitOffsetHigh, m_bitScale, m_bitScaleInv;
    hkAabb m_aabb;

    __forceinline void unpackAndScale(const hkAabb16 &aabbI, hkVector4f &loOut, hkVector4f &hiOut) const {
        hkIntVector packed, lo, hi;
        packed.load<4>(reinterpret_cast<const unsigned *>(&aabbI));
        lo.setConvertLowerU16ToU32(packed);
        hi.setConvertUpperU16ToU32(packed);
        lo.convertS32ToF32(loOut);
        hi.convertS32ToF32(hiOut);
        loOut.mul(m_bitScaleInv);
        hiOut.mul(m_bitScaleInv);
    }
    __forceinline void restoreAabb(const hkAabb16 &packed, hkAabb &box) const {
        hkVector4f mi, ma;
        unpackAndScale(packed, mi, ma);
        box.m_min.setSub(mi, m_bitOffsetLow);
        box.m_max.setSub(ma, m_bitOffsetLow);
    }
    __forceinline void restoreNode(const BroadPhaseTree::Node &node, hkAabb &box) const {
        unpackAndScale(node.m_volume, box.m_min, box.m_max);
        box.m_min.sub(m_bitOffsetLow);
        box.m_max.sub(m_bitOffsetLow);
    }
};
typedef hkHandle<unsigned short, 0xffff, struct hknpMaterialIdDiscriminant> hknpMaterialId;
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {};
class hknpShape;
class hknpBody {
  public:
    hkTransformf m_transform;
    unsigned m_flags, m_collisionFilterInfo;
    const hknpShape *m_shape;
    hkAabb16 m_aabb;
    hknpBodyId m_id, m_nextAttachedBodyId;
    unsigned m_motionId, m_broadPhaseId;
    hknpMaterialId m_materialId;
    char motionProperties[22];
    hkUlong m_userData;
};
struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    void setFromBody(const hknpBody& body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData() : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { GET_CLOSEST_POINTS = 4 };
};
class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld&, hknpBodyIdPair*, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData&, const hknpBody&) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput&, const FilterInput&) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
struct hknpClosestPointsQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody *> m_body;
};
class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody*, const hknpShape*, hknpQueryFilterData*) const;
};
class hknpCollisionQueryDispatcherBase;
class hknpWorld {
  public:
    char m_worldState[0x200];
    const hknpCollisionQueryDispatcherBase *m_collisionQueryDispatcher;
    char m_simulationState[0x638 - 0x208];
    const hknpShapeTagCodec *m_shapeTagCodec;
};
class hknpInplaceTriangleShape {
    __declspec(align(16)) unsigned char m_buffer[240];

  public:
    hknpInplaceTriangleShape(float radius);
    hkReferencedObject *getTriangle() { return reinterpret_cast<hkReferencedObject *>(m_buffer); }
};
struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase *m_dispatcher;
    const hknpShapeTagCodec *m_shapeTagCodec;
    hkReferencedObject *m_queryTriangle, *m_targetTriangle;
    unsigned m_externallyAllocatedTriangles;
    hknpCollisionQueryContext(hkReferencedObject *query, hkReferencedObject *target)
        : m_queryTriangle(query), m_targetTriangle(target), m_externallyAllocatedTriangles(1) {}
    __forceinline ~hknpCollisionQueryContext() {
        if (!m_externallyAllocatedTriangles) {
            m_queryTriangle->removeReference();
            m_targetTriangle->removeReference();
        }
    }
};
struct hknpShapeKeyPath {
    unsigned m_key;
    int m_size;
    hknpShapeKeyPath() : m_key(~0u), m_size(0) {}
};
struct hknpShapeQueryInfo {
    // The query copies each pointer at native width and loads the radius separately.
    hkPadSpu<const hknpBody *> m_body;
    hkPadSpu<const hknpShape *> m_rootShape, m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf *> m_shapeToWorld;
    hkPadSpu<const void *> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<unsigned> m_shapeIsScaled, m_shapeScaleMode;
    hkVector4f m_shapeScale, m_shapeScaleOffset;
    hknpShapeQueryInfo(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = o.m_shapeIsScaled;
        m_shapeScaleMode = o.m_shapeScaleMode;
        m_shapeConvexRadius = o.m_shapeConvexRadius;
        m_shapeScale = o.m_shapeScale;
        m_shapeScaleOffset = o.m_shapeScaleOffset;
    }
    hknpShapeQueryInfo()
        : m_body(0), m_rootShape(0), m_shapeToWorld(0) {
        m_parentShape = 0;
        m_shapeKeyMask = 0;
        m_shapeIsScaled = 0;
        m_shapeScaleMode = 0;
        m_shapeConvexRadius = 0.0f;
        m_shapeScale.setAll(1.0f);
        m_shapeScaleOffset.setZero();
    }
};
class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpShape : public hkReferencedObject {
  public:
    unsigned short m_flags;
    unsigned char m_numShapeKeyBits, m_dispatchType;
    float m_convexRadius;
};
class hknpCollisionQueryDispatcherBase {
public:
    void getClosestPoints(hknpCollisionQueryContext*, const hknpClosestPointsQuery&,
        const hknpShapeQueryInfo&, const hknpShape*, const hknpQueryFilterData&,
        const hknpShapeQueryInfo&, const hkTransformf&, bool, hknpCollisionQueryCollector*) const;
};

class hknpShapeQueryInterface {
public:
    static __forceinline void getClosestPoints(hknpCollisionQueryContext* context, const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo, const hknpShape& targetShape, const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo, hknpCollisionQueryCollector* collector) {
        hkMonitorStream& monitor = hkMonitorStream::getInstance();
        monitor.timer(DAT_142cbf210);
        hknpShapeQueryInfo queryInfo(queryShapeInfo);
        queryInfo.m_shapeConvexRadius = query.m_shape->m_convexRadius;
        hknpShapeQueryInfo targetInfo(targetShapeInfo);
        targetInfo.m_shapeConvexRadius = targetShape.m_convexRadius;
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetInfo.m_shapeToWorld, *queryInfo.m_shapeToWorld);
        const hkSimdFloat32 maxDist = hkSimdFloat32::fromFloat(query.m_maxDistance);
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold, maxDist);
        context->m_dispatcher->getClosestPoints(context, query, queryInfo, &targetShape,
            targetShapeFilterData, targetInfo, queryToTarget, false, collector);
        monitor.timer(DAT_142c630d0);
    }
};

static __forceinline hkSimdFloat32 hkcdAabbAabbDistanceSquared(const hkVector4f& center, const hkVector4f& halfExtents, const hkAabb& box) {
    hkVector4f low, high, closest;
    low.setSub(box.m_min, halfExtents);
    high.setAdd(box.m_max, halfExtents);
    closest.setMin(high, center);
    closest.setMax(low, closest);
    closest.sub(center);
    return closest.lengthSquared<3>();
}

class ClosestPointVisitor {
    char m_traversalHeader[0x10];
    hkVector4f m_center, m_halfExtents;
    hkSimdFloat32 m_maxDistSquared;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hkPadSpu<const hknpClosestPointsQuery*> m_query;
    hkPadSpu<const hknpBody*> m_bodies;
    hkPadSpu<hknpCollisionQueryCollector*> m_collector;
    hknpShapeQueryInfo m_queryShapeInfo;
    const hkIntSpaceUtil *m_intSpaceUtil;

  public:
    __forceinline ClosestPointVisitor(const hkVector4f &center, const hkVector4f &halfExtents,
                        const hknpClosestPointsQuery &query, const hkTransformf &queryShapeTransform,
                        const hknpBody *bodies, const hknpWorld &world, const hkIntSpaceUtil &intSpaceUtil,
                        hknpCollisionQueryCollector *collector)
        : m_center(center), m_halfExtents(halfExtents), m_queryTriangle(0.0f), m_targetTriangle(0.0f),
          m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()), m_query(&query), m_bodies(bodies), m_collector(collector) {
        m_intSpaceUtil = &intSpaceUtil;
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
        m_queryShapeInfo.m_body = query.m_body;
        m_queryShapeInfo.m_rootShape = query.m_shape;
        m_queryShapeInfo.m_shapeToWorld = &queryShapeTransform;
    }
    void setMaxDistance(hkSimdFloat32Parameter dist) { m_maxDistSquared = dist * dist; }
    __forceinline void visit(const BroadPhaseTree::LeafData &leafData);
    __forceinline void traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                const hkIntSpaceUtil &space, const hkVector4f &point, const hkVector4f &radius);
};
__forceinline void ClosestPointVisitor::visit(const BroadPhaseTree::LeafData& leafData) {
    hknpShapeQueryInfo targetShapeInfo;
    hknpQueryFilterData targetShapeFilterData;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16& packed = leafData.m_aabbs[i];
        hkAabb box;
        m_intSpaceUtil->restoreAabb(packed, box);
        if (!hkcdAabbAabbDistanceSquared(m_center, m_halfExtents, box).isLessEqual(m_maxDistSquared))
            continue;
        const unsigned targetBodyId = packed.m_key | (unsigned(packed.m_key1) << 16);
        const hknpBody& body = m_bodies[targetBodyId];
        if (m_query->m_body && body.m_id == m_query->m_body->m_id)
            continue;
        if (m_query->m_filter) {
            if (m_query->m_body && !m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_body->m_id, body.m_id))
                continue;
            if (!m_query->m_filter->isCollisionEnabled(
                hknpCollisionQueryType::GET_CLOSEST_POINTS, m_query->m_filterData, body))
                continue;
        }
        const hknpShape* targetShape = body.m_shape;
        targetShapeFilterData.setFromBody(body);
        targetShapeInfo.m_body = &body;
        targetShapeInfo.m_rootShape = targetShape;
        targetShapeInfo.m_shapeToWorld = &body.m_transform;
        const hknpShapeTagCodec* codec = m_queryContext.m_shapeTagCodec;
        codec->overrideInitialFilterData(hknpCollisionQueryType::GET_CLOSEST_POINTS, &body, targetShape, &targetShapeFilterData);

        hknpShapeQueryInterface::getClosestPoints(&m_queryContext, *m_query, m_queryShapeInfo,
            *targetShape, targetShapeFilterData, targetShapeInfo, m_collector);
        const hkSimdFloat32 maxDist = m_collector->m_earlyOutThreshold;
        m_maxDistSquared = maxDist * maxDist;
    }
}

__forceinline void ClosestPointVisitor::traverse(const BroadPhaseTree *tree, const unsigned &rootIdx,
                                               const hkIntSpaceUtil &space, const hkVector4f &point, const hkVector4f &radius) {
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    int index = rootIdx;
    hkInplaceArray<int, 128> stack;
    for (;;) {
        const BroadPhaseTree::Node &node = tree->m_nodeManager.m_nodes[index];
        const int right = node.m_children[1];
        if (right != 0x7fffffff) {
            const int left = node.m_children[0];
            const BroadPhaseTree::Node &leftNode = tree->m_nodeManager.m_nodes[left];
            const BroadPhaseTree::Node &rightNode = tree->m_nodeManager.m_nodes[right];
            hkAabb leftBox, rightBox;
            space.restoreNode(leftNode, leftBox);
            space.restoreNode(rightNode, rightBox);
            const hkSimdFloat32 leftDist = hkcdAabbAabbDistanceSquared(point, radius, leftBox);
            const hkSimdFloat32 rightDist = hkcdAabbAabbDistanceSquared(point, radius, rightBox);
            const hkBool32 visitLeft = leftDist.isLessEqual(m_maxDistSquared);
            const hkBool32 visitRight = rightDist.isLessEqual(m_maxDistSquared);
            if (visitLeft & visitRight) {
                if (leftDist.isLess(rightDist)) {
                    index = left;
                    stack.pushBack(right);
                } else {
                    index = right;
                    stack.pushBack(left);
                }
                continue;
            }
            if (visitLeft) {
                index = left;
                continue;
            }
            if (visitRight) {
                index = right;
                continue;
            }
        } else {
            visit(tree->m_leafDatas[node.m_children[0]]);
        }
        if (stack.getSize() == 0)
            break;
        index = stack.back();
        stack.popBack();
    }
}

class hknpHybridBroadPhaseUtils {
  public:
    static void getClosestPoints(const BroadPhaseTree *, unsigned, const hkVector4f &, const hkVector4f &,
                                 const hknpClosestPointsQuery &, const hkTransformf &, const hknpBody *,
                                 const hknpWorld &, const hkIntSpaceUtil &, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179cb20
void hknpHybridBroadPhaseUtils::getClosestPoints(
    const BroadPhaseTree *tree, unsigned rootIdx, const hkVector4f &pointInWorldSpace,
    const hkVector4f &halfExtentInWorldSpace, const hknpClosestPointsQuery &query,
    const hkTransformf &queryShapeTransform, const hknpBody *bodies, const hknpWorld &world,
    const hkIntSpaceUtil &intSpaceUtil, hknpCollisionQueryCollector *collector) {
    ClosestPointVisitor visitor(pointInWorldSpace, halfExtentInWorldSpace, query, queryShapeTransform,
                                bodies, world, intSpaceUtil, collector);
    hkSimdFloat32 maxDist;
    maxDist.setMin(hkSimdFloat32::fromFloat(query.m_maxDistance), collector->m_earlyOutThreshold);
    visitor.setMaxDistance(maxDist);
    visitor.traverse(tree, rootIdx, intSpaceUtil, pointInWorldSpace, halfExtentInWorldSpace);
}
}   // namespace f4m_14179cb20
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
