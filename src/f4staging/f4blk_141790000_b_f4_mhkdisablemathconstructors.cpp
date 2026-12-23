// src/f4staging/f4blk_141790000_b_f4_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hkAabb16.h"
#include "hkcdRay.h"

// @f4 0x14179b0b0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14179b0b0 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];
struct hkMonitorStream {
    struct Command {
        const char *m_commandAndMonitor;
    };
    struct TimerCommand : Command {
        unsigned m_time0, m_time1;
    };
    // Each timestamp advances the stream by one complete timer command.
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
        int m_totalNumberOfLeafs, m_parent;
    };
    struct LeafData {
        int m_numAabbs;
        unsigned m_age;
        __declspec(align(16)) Bounds m_aabbs[31];
    };
    struct NodeManager {
        hkArray<Node> m_nodes;
        hkArray<Index> m_freeNodes;
    } m_nodeManager;
    Index m_rootNodeIdx;
    int m_numLeaves, m_numObjects;
    hkArray<LeafData> m_leafDatas;
    template <class Visitor>
    static void aabbCast(const hknpHybridAabbTree *, unsigned, const hkcdRay &, const hkVector4f &,
                         Visitor &);
};
typedef hknpHybridAabbTree<unsigned, unsigned, hkAabb16> BroadPhaseTree;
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
    void setFromBody(const hknpBody &body) {
        m_materialId = body.m_materialId;
        m_collisionFilterInfo = body.m_collisionFilterInfo;
        m_userData = body.m_userData;
    }
    hknpQueryFilterData()
        : m_materialId(hknpMaterialId::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQueryType {
    enum Enum { CAST_SHAPE = 2 };
};
class hknpWorld;
struct hknpBodyIdPair;
class hknpCollisionFilter : public hkReferencedObject {
  public:
    struct FilterInput;
    virtual int filterBodyPairs(const hknpWorld &, hknpBodyIdPair *, int) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, unsigned char) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, const hknpQueryFilterData &,
                                    const hknpBody &) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, hknpBodyId, hknpBodyId) const;
    virtual bool isCollisionEnabled(hknpCollisionQueryType::Enum, bool, const FilterInput &,
                                    const FilterInput &) const;
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
    hknpQueryFilterData m_filterData;
    unsigned char m_levelOfDetail;
};
extern const __m128 DAT_142c4b200;
struct hknpShapeCastQuery : hknpCollisionQuery {
    hkPadSpu<const hknpShape *> m_shape;
    hkcdRay m_ray;
    hkPadSpu<float> m_accuracy, m_startTolerance, m_hitTolerance;
    hkPadSpu<const hknpBody *> m_body;
    static __forceinline void setOriginDirection(hkcdRay &m_ray, const hkVector4f &start,
                                                 const hkVector4f &direction, const hkSimdFloat32 &fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        const hkVector4Comparison zero = dir.equalZero();
        hkVector4f reciprocal, limit;
        reciprocal.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(dir);
        limit.m_quad = DAT_142c4b200;
        limit.setFlipSign(limit, dir);
        inv.setSelect(zero, limit, reciprocal);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_ray.m_direction = dir;
        m_ray.m_invDirection = inv;
        m_ray.m_origin = start;
    }
};
class hknpShapeTagCodec : public hkReferencedObject {
  public:
    virtual void overrideInitialFilterData(hknpCollisionQueryType::Enum, const hknpBody *, const hknpShape *,
                                           hknpQueryFilterData *) const;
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
    hknpShapeQueryInfo() {
        m_body = 0;
        m_rootShape = 0;
        m_parentShape = 0;
        m_shapeToWorld = 0;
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
extern void FUN_141578820(const hknpCollisionQueryDispatcherBase *, hknpCollisionQueryContext *,
                          const hknpShapeCastQuery &, const hknpShapeQueryInfo &, const hknpShape *,
                          const hknpQueryFilterData &, const hknpShapeQueryInfo &, const hkTransformf &, bool,
                          hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
class hknpShapeQueryInterface {
  public:
    static __forceinline void
    castShape(hknpCollisionQueryContext *queryContext, const hknpShapeCastQuery &query,
              const hknpShapeQueryInfo &queryShapeInfo, const hknpShape &targetShape,
              const hknpQueryFilterData &targetShapeFilterData, const hknpShapeQueryInfo &targetShapeInfo,
              hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
        hkMonitorStream &monitor = hkMonitorStream::getInstance();
        monitor.timer("TtCastShape");
        hkTransformf queryShapeToWorldFullTransform;
        queryShapeToWorldFullTransform = *queryShapeInfo.m_shapeToWorld;
        queryShapeToWorldFullTransform.getTranslation()._setTransformedPos(*targetShapeInfo.m_shapeToWorld,
                                                                           query.m_ray.m_origin);
        hknpShapeQueryInfo queryShapeInfoWithFullTransform(queryShapeInfo);
        queryShapeInfoWithFullTransform.m_shapeToWorld = &queryShapeToWorldFullTransform;
        collector->m_earlyOutThreshold.setMin(collector->m_earlyOutThreshold,
                                              query.m_ray.m_direction.getComponent<3>());
        hkTransformf queryToTarget;
        queryToTarget._setMulInverseMul(*targetShapeInfo.m_shapeToWorld, *queryShapeInfo.m_shapeToWorld);
        FUN_141578820(queryContext->m_dispatcher, queryContext, query, queryShapeInfoWithFullTransform,
                      &targetShape, targetShapeFilterData, targetShapeInfo, queryToTarget, false, collector,
                      startCollector);
        monitor.timer(DAT_142c630d0);
    }
};

static __forceinline void convertIntToFloatAabbIntSpace(const hkAabb16 &box, hkAabb &bounds) {
    hkIntVector packed, lo, hi;
    packed.load<4>(reinterpret_cast<const unsigned *>(&box));
    lo.setConvertLowerU16ToU32(packed);
    hi.setConvertUpperU16ToU32(packed);
    lo.convertS32ToF32(bounds.m_min);
    hi.convertS32ToF32(bounds.m_max);
}

static __forceinline hkBool32 clipSlabs(const hkVector4f &inv, const hkAabb &offsets,
                                        const hkSimdFloat32 &limit, hkSimdFloat32 &fraction) {
    hkVector4f low, high, nearT, farT;
    low.setMul(offsets.m_min, inv);
    high.setMul(offsets.m_max, inv);
    nearT.setMin(low, high);
    farT.setMax(low, high);
    hkSimdFloat32 start = nearT.horizontalMax<3>();
    hkSimdFloat32 end = farT.horizontalMin<3>();
    start.setMax(start, hkSimdFloat32::getConstant<HK_QUADREAL_0>());
    end.setMin(end, limit);
    fraction = start;
    return start.isLessEqual(end);
}

static __forceinline hkBool32 hkcdIntersectRayAabb(const hkcdRay &ray, const hkAabb &bounds,
                                                   const hkSimdFloat32 &limit, hkSimdFloat32 &fraction) {
    hkAabb offsets;
    offsets.m_min.setSub(bounds.m_min, ray.m_origin);
    offsets.m_max.setSub(bounds.m_max, ray.m_origin);
    return clipSlabs(ray.m_invDirection, offsets, limit, fraction);
}

namespace {
struct ShapeCastVisitor {
    hkVector4f m_start, m_direction, m_halfExtents;
    hkSimdFloat32 m_hitFraction;
    hknpInplaceTriangleShape m_queryTriangle, m_targetTriangle;
    hknpCollisionQueryContext m_queryContext;
    hknpShapeCastQuery m_query;
    const hkcdRay &m_rayInTreeSpace;
    const hknpBody *m_bodies;
    hknpCollisionQueryCollector *m_collector, *m_startCollector;
    hknpShapeQueryInfo m_queryShapeInfo;

  public:
    __forceinline ShapeCastVisitor(const hkcdRay &ray, const hkVector4f &halfExtent,
                                   const hknpShapeCastQuery &query, const hkTransformf &queryToWorld,
                                   const hknpBody *bodies, const hknpWorld &world,
                                   hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector)
        : m_halfExtents(halfExtent), m_queryTriangle(0.0f), m_targetTriangle(0.0f),
          m_queryContext(m_queryTriangle.getTriangle(), m_targetTriangle.getTriangle()),
          m_query(query), m_rayInTreeSpace(ray), m_bodies(bodies),
          m_collector(collector), m_startCollector(startCollector) {
        m_queryContext.m_dispatcher = world.m_collisionQueryDispatcher;
        m_queryContext.m_shapeTagCodec = world.m_shapeTagCodec;
        m_queryShapeInfo.m_body = query.m_body;
        m_queryShapeInfo.m_rootShape = query.m_shape;
        m_queryShapeInfo.m_shapeToWorld = &queryToWorld;
        m_start = query.m_ray.m_origin;
        m_direction = query.m_ray.m_direction;
    }
    ~ShapeCastVisitor();
    void visit(const BroadPhaseTree::LeafData &leafData);
};

__forceinline void ShapeCastVisitor::visit(const BroadPhaseTree::LeafData &leafData) {
    hknpShapeQueryInfo targetInfo;
    hknpQueryFilterData targetFilter;
    const int count = leafData.m_numAabbs;
    for (int i = 0; i < count; ++i) {
        const hkAabb16 &box = leafData.m_aabbs[i];
        hkAabb bounds;
        convertIntToFloatAabbIntSpace(box, bounds);
        bounds.m_min.sub(m_halfExtents);
        bounds.m_max.add(m_halfExtents);
        hkSimdFloat32 fraction;
        if (!hkcdIntersectRayAabb(m_rayInTreeSpace, bounds, m_collector->m_earlyOutThreshold, fraction))
            continue;
        const hknpBody &body = m_bodies[(unsigned(box.m_key1) << 16) | box.m_key];
        const hknpBody *queryBody = m_query.m_body;
        if (queryBody && body.m_id == queryBody->m_id)
            continue;
        if (m_query.m_filter) {
            if (queryBody && !m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_SHAPE,
                                                                        queryBody->m_id, body.m_id))
                continue;
            if (!m_query.m_filter->isCollisionEnabled(hknpCollisionQueryType::CAST_SHAPE,
                                                      m_query.m_filterData, body))
                continue;
        }
        hkVector4f origin, direction;
        origin._setTransformedInversePos(body.m_transform, m_start);
        direction._setRotatedInverseDir(body.m_transform.getRotation(), m_direction);
        hknpShapeCastQuery::setOriginDirection(m_query.m_ray, origin, direction, m_hitFraction);
        const hknpShape *shape = body.m_shape;
        targetFilter.setFromBody(body);
        m_queryContext.m_shapeTagCodec->overrideInitialFilterData(hknpCollisionQueryType::CAST_SHAPE, &body,
                                                                  shape, &targetFilter);
        targetInfo.m_body = &body;
        targetInfo.m_rootShape = shape;
        targetInfo.m_shapeToWorld = &body.m_transform;
        targetInfo.m_shapeConvexRadius = shape->m_convexRadius;
        hknpShapeQueryInterface::castShape(&m_queryContext, m_query, m_queryShapeInfo, *shape, targetFilter,
                                           targetInfo, m_collector, m_startCollector);
        m_hitFraction = m_collector->m_earlyOutThreshold;
    }
}
} // namespace

template <>
template <>
__forceinline void BroadPhaseTree::aabbCast<ShapeCastVisitor>(const BroadPhaseTree *tree, unsigned rootNodeIdx,
                                                const hkcdRay &rayInTreeSpace,
                                                const hkVector4f &halfExtentInTreeSpace,
                                                ShapeCastVisitor &visitor) {
    if (tree->m_rootNodeIdx == 0x7fffffff)
        return;
    hkInplaceArray<int, 128> stack;
    int iIdx = rootNodeIdx;
    for (;;) {
        const Node &node = tree->m_nodeManager.m_nodes[iIdx];
        const int iIdx1 = node.m_children[1];
        if (iIdx1 != 0x7fffffff) {
            const int iIdx0 = node.m_children[0];
            const Node &left = tree->m_nodeManager.m_nodes[iIdx0];
            const Node &right = tree->m_nodeManager.m_nodes[iIdx1];
            hkAabb nodeVolume0, nodeVolume1;
            convertIntToFloatAabbIntSpace(left.m_volume, nodeVolume0);
            convertIntToFloatAabbIntSpace(right.m_volume, nodeVolume1);
            nodeVolume0.m_min.sub(halfExtentInTreeSpace);
            nodeVolume0.m_max.add(halfExtentInTreeSpace);
            nodeVolume1.m_min.sub(halfExtentInTreeSpace);
            nodeVolume1.m_max.add(halfExtentInTreeSpace);
            hkSimdFloat32 entry0, entry1;
            hkBool32 intersect0 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume0, visitor.m_hitFraction, entry0);
            hkBool32 intersect1 = hkcdIntersectRayAabb(rayInTreeSpace, nodeVolume1, visitor.m_hitFraction, entry1);
            if (intersect0 & intersect1) {
                if (entry0 < entry1) {
                    iIdx = iIdx0;
                    stack.pushBack(iIdx1);
                } else {
                    iIdx = iIdx1;
                    stack.pushBack(iIdx0);
                }
                continue;
            }
            if (intersect0) {
                iIdx = iIdx0;
                continue;
            }
            if (intersect1) {
                iIdx = iIdx1;
                continue;
            }
        } else {
            const LeafData &leaf = tree->m_leafDatas[node.m_children[0]];
            visitor.visit(leaf);
        }
        if (stack.isEmpty())
            break;
        iIdx = stack.back();
        stack.popBack();
    }
}


class hknpHybridBroadPhaseUtils {
  public:
    static void castShape(const BroadPhaseTree *, unsigned, const hkcdRay &, const hkVector4f &,
                          const hknpShapeCastQuery &, const hkTransformf &, const hknpBody *,
                          const hknpWorld &, hknpCollisionQueryCollector *, hknpCollisionQueryCollector *);
};

// src: PC_PDB_2019 0x14179b0b0
void hknpHybridBroadPhaseUtils::castShape(const BroadPhaseTree *tree, unsigned rootIdx,
                                         const hkcdRay &rayInTreeSpace, const hkVector4f &halfExtentInTreeSpace,
                                         const hknpShapeCastQuery &query, const hkTransformf &queryToWorld,
                                         const hknpBody *bodies, const hknpWorld &world,
                                         hknpCollisionQueryCollector *collector, hknpCollisionQueryCollector *startCollector) {
    ShapeCastVisitor visitor(rayInTreeSpace, halfExtentInTreeSpace, query, queryToWorld,
                             bodies, world, collector, startCollector);
    visitor.m_hitFraction.setMin(query.m_ray.m_direction.getComponent<3>(), collector->m_earlyOutThreshold);
    BroadPhaseTree::aabbCast(tree, rootIdx, rayInTreeSpace, halfExtentInTreeSpace, visitor);
}
}   // namespace f4m_14179b0b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
