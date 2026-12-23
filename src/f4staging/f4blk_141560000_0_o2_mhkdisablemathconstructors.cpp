// src/f4staging/f4blk_141560000_0_o2_mhkdisablemathconstructors.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_DISABLE_MATH_CONSTRUCTORS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x141560090
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141560090 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern const hkUint32 DAT_142dbe8c0[33];
}

class hknpShape;
class hknpBody;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals;
struct hknpCollisionQueryDispatcherBase;
struct hknpClosestPointsQuery;

struct hknpShapeType {
    enum Enum {
        CONVEX = 0
    };
};

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        CLOSEST_POINTS = 4
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;       // 0x00
    hkUint32 m_collisionFilterInfo;    // 0x04
    hkUint64 m_userData;               // 0x08

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;  // 0x00
    hkInt32 m_size;  // 0x04

    __forceinline hknpShapeKeyPath()
    {
        m_size = 0;
        m_key = 0xffffffffu;
    }

    __forceinline void append(hkUint32 key, hkUint8 numBits) {
        const hkInt32 oldSize = m_size;
        const int newSize = oldSize + numBits;
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & DAT_142dbe8c0[oldSize]);
        m_size += numBits;
    }
};

struct hknpShapeKeyMask {
    void* m_vtable;                            // 0x00
    hkUint64 m_pad08;                          // 0x08
    hknpShapeKeyMask** m_childMasks;           // 0x10
    hkUint64 m_pad18;                          // 0x18
    const hkUint32* m_enabledBits;             // 0x20
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_MODE_0 = 0,
        SCALE_MODE_1 = 1
    };

    virtual hknpShapeType::Enum getType() const = 0;                         // 0x20
    virtual int calcSize() const = 0;                                        // 0x28

    hkUint8 m_flags;             // 0x10
    hkUint8 m_type;              // 0x11
    hkUint8 m_numShapeKeyBits;   // 0x12
    hkUint8 m_dispatchType;      // 0x13
    hkReal m_convexRadius;       // 0x14
};

class hkcdVertex;

struct hkRelArrayHdr {
    hkUint16 m_size;
    hkUint16 m_offset;
    __forceinline const hkcdVertex* begin() const {
        return reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(this) + m_offset);
    }
};

class hknpConvexShape : public hknpShape {
public:
    hkUint8 m_pad18[0x18];       // 0x18
    union {
        struct {
            hkUint16 m_numVertices;      // 0x30
            hkUint16 m_verticesOffset;   // 0x32
        };
        hkRelArrayHdr m_vertices;
    };
};

struct hknpShapeUtil {
    static void calcScalingParameters(
        hknpShapeType::Enum shapeType,
        const hkcdVertex* __restrict vertices,
        int numVertices,
        hknpShape::ScaleMode scaleMode,
        hkVector4f* __restrict scaleOut,
        hkReal* __restrict convexRadiusOut,
        hkVector4f* __restrict offsetOut);
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;                   // 0x00
    const hknpShape* m_rootShape;             // 0x08
    const hknpShape* m_parentShape;           // 0x10
    hknpShapeKeyPath m_shapeKeyPath;          // 0x18
    const hkTransformf* m_shapeToWorld;       // 0x20
    const hknpShapeKeyMask* m_shapeKeyMask;   // 0x28
    union {
        hkReal m_convexRadius;
        hkUint32 m_convexRadiusRaw;
    };                                        // 0x30
    hkUint32 m_isScaled;                      // 0x34
    hknpShape::ScaleMode m_scaleMode;         // 0x38
    hkUint32 m_pad3c;                         // 0x3c
    hkVector4f m_scale;                       // 0x40
    hkVector4f m_offset;                      // 0x50

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_isScaled = o.m_isScaled;
        m_scaleMode = o.m_scaleMode;
        m_scale = o.m_scale;
        m_offset = o.m_offset;
        m_convexRadiusRaw = o.m_convexRadiusRaw;
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter; // 0x00
    hknpQueryFilterData m_filterData;          // 0x08
    hkUint8 m_levelOfDetail;                   // 0x18
    hkUint8 m_pad19[7];                        // 0x19
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    const hknpShape* m_shape;                  // 0x20
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;      // 0x00
        const hknpBody* m_body;                // 0x10
        const hknpShape* m_rootShape;          // 0x18
        const hknpShape* m_parentShape;        // 0x20
        hkUint32 m_shapeKey;                   // 0x28
        hkUint32 m_pad2c;                      // 0x2c
        const hknpShape* m_shape;              // 0x30
    };

    virtual void vslot4() = 0;                 // 0x20
    virtual bool isCollisionEnabled(           // 0x28
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(    // 0x20
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(                       // 0x28
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;                  // 0x10
    virtual void addHit(const void* hit) = 0;  // 0x18
    virtual void vslot4() = 0;                 // 0x20

    hkInt32 m_hints;                           // 0x08
    hkSimdFloat32 m_earlyOutThreshold;         // 0x10
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;  // 0x00
    const hknpShapeTagCodec* m_shapeTagCodec;        // 0x08
};

struct hknpCollisionQueryDispatcherBase {
    void getClosestPoints(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& targetToQuery,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector) const;
};

struct hknpShapeInstance {
    hkTransformf m_transform;    // 0x00
    hkVector4f m_scale;          // 0x40
    const hknpShape* m_shape;    // 0x50
    hkUint16 m_shapeTag;         // 0x58
    hkUint16 m_destructionTag;   // 0x5a
    hkUint8 m_pad5c[0x24];       // 0x5c

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad18[0x48];                     // 0x18
    hknpShapeInstance* m_instances;            // 0x60
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;

        __forceinline hkInt32 getData() const {
            return (m_dataHi << 16) | m_dataLo;
        }
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        hkInt32 m_index;                       // 0x20
        hkUint32 m_pad24[3];                   // 0x24
        const typename STORAGE::Node* m_node;  // 0x30
    };

    struct Slot {
        hkUint32 m_index;
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad00[0x1e];                 // 0x00
        hkUint16 m_data;                       // 0x1e

        __forceinline hkInt32 getData() const {
            return m_data;
        }
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;                         // 0x00
        const typename STORAGE::Node* m_node;  // 0x20
        hkUint64 m_pad28;                      // 0x28
    };

    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int STACK_SIZE, typename SLOT>
struct Dynamic {
    hkUint8 m_pad;
};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct ClosestFromAabbWrapper {
        QUERY* m_query;                        // 0x00
        hkUint64 m_pad08;                      // 0x08
        hkAabb m_aabb0;                        // 0x10
        hkAabb m_aabb1;                        // 0x30
        hkSimdFloat32 m_maxDistSq;             // 0x50

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);
    };

    template <typename OUTER, int DUMMY>
    struct UnaryTrampoline {
        template <typename TREE, typename STACK2, typename VISITOR>
        static void processLeaf(
            const TREE& tree,
            STACK2& stack,
            VISITOR& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct ClosestPointsToConvexQuery {
        const hknpCompoundShape* m_shape;                      // 0x00
        const hknpShapeKeyMask* m_shapeKeyMask;                // 0x08
        hknpCollisionQueryContext* m_queryContext;             // 0x10
        const hknpClosestPointsQuery* m_query;                 // 0x18
        const hknpShapeQueryInfo* m_queryShapeInfo;            // 0x20
        const hknpShapeQueryInfo* m_targetShapeInfo;           // 0x28
        const hknpShapeTagCodec* m_targetShapeTagCodec;        // 0x30
        const hknpQueryFilterData* m_targetShapeFilterData;    // 0x38
        hkTransformf m_queryToTarget;                          // 0x40
        bool m_queryAndTargetSwapped;                          // 0x80
        hkUint8 m_pad81[7];                                    // 0x81
        hknpCollisionQueryCollector* m_collector;              // 0x88

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf, const hkAabb& aabb, hkSimdFloat32& maxDistanceSquaredOut);
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<0> StaticClosest0;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ClosestPointsToConvexQuery<1> StaticClosest1;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::ClosestPointsToConvexQuery<0> DynamicClosest0;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext DynamicNodeContext;

__forceinline void setMulTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

__forceinline void setMulInverseMulTransform(hkTransformf& out, const hkTransformf& bTa, const hkTransformf& bTc)
{
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&bTc);
    const hkVector4f c1Init = bTa.getRotation().getColumn<1>();
    const hkVector4f c2Init = bTa.getRotation().getColumn<2>();
    int i = 3;
    do {
        const hkVector4f& b = src[i];
        hkVector4f c0 = bTa.getRotation().getColumn<0>();
        hkVector4f c1 = c1Init;
        hkVector4f c2 = c2Init;
        const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
        c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, 0xd4);
        c2.m_quad = _ctmp;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(b.m_quad, b.m_quad, 0xaa);
        const hkQuadFloat32 r0 = _mm_mul_ps(c0.m_quad, b0);
        const hkQuadFloat32 r1 = _mm_mul_ps(c1.m_quad, b1);
        const hkQuadFloat32 r2 = _mm_mul_ps(c2.m_quad, b2);
        dst[i].m_quad = _mm_add_ps(_mm_add_ps(r0, r1), r2);
    } while (--i >= 0);
    hkVector4f h;
    h.setSub(src[3], bTa.getTranslation());
    hkVector4f c0 = (&bTa.getRotation())[0].getColumn<0>();
    hkVector4f c1 = bTa.getRotation().getColumn<1>();
    hkVector4f c2 = bTa.getRotation().getColumn<2>();
    const hkQuadFloat32 _tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
    const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
    c0.m_quad = _mm_movelh_ps(_tmp, c2.m_quad);
    c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, _tmp), c2.m_quad, 0xd4);
    c2.m_quad = _ctmp;
    const hkQuadFloat32 b0 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x00);
    const hkQuadFloat32 b1 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0x55);
    const hkQuadFloat32 b2 = _mm_shuffle_ps(h.m_quad, h.m_quad, 0xaa);
    out.getTranslation().m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(c2.m_quad, b2));
}

template <bool USE_MASK>
struct ClosestMaskHelper {
    template <typename QUERY, typename NODE_CONTEXT>
    static __forceinline bool allowLeaf(QUERY*, const NODE_CONTEXT&) { return true; }
    template <typename QUERY>
    static __forceinline const hknpShapeKeyMask* getChildMask(QUERY*, hkInt32) { return nullptr; }
};

template <>
struct ClosestMaskHelper<true> {
    template <typename QUERY, typename NODE_CONTEXT>
    static __forceinline bool allowLeaf(QUERY* q, const NODE_CONTEXT& leaf) {
        if (q->m_shapeKeyMask != nullptr) {
            const hkInt32 index = leaf.m_index;
            if (((q->m_shapeKeyMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
                return false;
            }
        }
        return true;
    }
    template <typename QUERY>
    static __forceinline const hknpShapeKeyMask* getChildMask(QUERY* q, hkInt32 instanceId) {
        if (q->m_shapeKeyMask != nullptr) {
            return q->m_shapeKeyMask->m_childMasks[instanceId];
        }
        return nullptr;
    }
};

template <typename QUERY>
__forceinline bool closestFilterAllows(
    QUERY* q,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = q->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = q->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = q->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = q->m_query->m_filterData.m_userData;
    const hknpShapeQueryInfo* qInfo = q->m_queryShapeInfo;
    inputA.m_body = qInfo->m_body;
    inputA.m_rootShape = qInfo->m_rootShape;
    inputA.m_parentShape = qInfo->m_parentShape;
    inputA.m_shapeKey = qInfo->m_shapeKeyPath.m_key;
    inputA.m_shape = q->m_query->m_shape;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    const hknpShapeQueryInfo* tInfo = q->m_targetShapeInfo;
    inputB.m_body = tInfo->m_body;
    inputB.m_rootShape = tInfo->m_rootShape;
    inputB.m_parentShape = q->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::CLOSEST_POINTS, !q->m_queryAndTargetSwapped, inputA, inputB);
}

template <bool USE_MASK, typename QUERY, typename NODE_CONTEXT>
__forceinline void processClosestLeaf(
    QUERY* q,
    const NODE_CONTEXT& leaf,
    hkSimdFloat32& maxDistanceSquaredOut)
{
    if (!ClosestMaskHelper<USE_MASK>::allowLeaf(q, leaf)) {
        return;
    }

    const hkInt32 instanceId = leaf.m_node->getData();
    const hknpShapeInstance& instance = q->m_shape->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    {
    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *q->m_targetShapeFilterData;
    hknpShapeKeyPath path = q->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), q->m_shape->m_numShapeKeyBits);

    if (q->m_queryContext->m_shapeTagCodec != nullptr) {
        q->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::CLOSEST_POINTS,
            q->m_targetShapeInfo->m_body,
            q->m_targetShapeInfo->m_rootShape,
            q->m_shape,
            path.m_key,
            childShape,
            &filterData);

        if (!closestFilterAllows(q, filterData, path.m_key, childShape)) {
            return;
        }
    }

    hkTransformf childToWorld;
    setMulTransform(childToWorld, *q->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);

    hknpShapeQueryInfo childInfo;
    childInfo = *q->m_targetShapeInfo;
    childInfo.m_parentShape = q->m_shape;
    childInfo.m_shapeKeyPath = path;
    childInfo.m_shapeToWorld = &childToWorld;
    childInfo.m_shapeKeyMask = ClosestMaskHelper<USE_MASK>::getChildMask(q, instanceId);

    const hkUint32 flags = instance.getFlags();
    childInfo.m_convexRadius = childShape->m_convexRadius;
    if ((flags & 8) != 0) {
        childInfo.m_scale = instance.m_scale;
        childInfo.m_isScaled = 1;
        const hknpShape::ScaleMode mode = static_cast<hknpShape::ScaleMode>((~(flags >> 5)) & 1);
        childInfo.m_scaleMode = mode;
        childInfo.m_offset.setZero();
        if ((childShape->m_flags & 1) != 0) {
            const hknpConvexShape* convex = static_cast<const hknpConvexShape*>(childShape);
            hknpShapeUtil::calcScalingParameters(
                childShape->getType(),
                convex->m_vertices.begin(),
                convex->m_numVertices,
                mode,
                &childInfo.m_scale,
                &childInfo.m_convexRadius,
                &childInfo.m_offset);
        }
    }

    hkTransformf childToQuery;
    childToQuery._setMulInverseMul(instance.m_transform, q->m_queryToTarget);

    q->m_queryContext->m_dispatcher->getClosestPoints(
        q->m_queryContext,
        *q->m_query,
        *q->m_queryShapeInfo,
        childShape,
        filterData,
        childInfo,
        childToQuery,
        q->m_queryAndTargetSwapped,
        q->m_collector);
    }

    hkSimdFloat32 d = hkSimdFloat32::getConstant<HK_QUADREAL_0>();
    d.setMax(d, q->m_collector->m_earlyOutThreshold);
    d.mul(d);
    maxDistanceSquaredOut = d;
}

template <> template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<
    hknpStaticCompoundShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<StaticClosest0> >(
    const hknpStaticCompoundShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::ClosestFromAabbWrapper<StaticClosest0>& wrapper,
    const StaticNodeContext& leaf)
{
    processClosestLeaf<false>(wrapper.m_query, leaf, wrapper.m_maxDistSq);
}
}   // namespace f4m_141560090
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141560560
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_141560560 {
#define HK_DISABLE_MATH_CONSTRUCTORS

extern "C" {
extern hkUint32 DAT_145b02f18;
extern const char DAT_142c630d0[];
extern const hkUint32 DAT_142dbe8c0[33];
}

class hknpShape;
class hknpCompoundShape;
class hknpStaticCompoundShapeInternals;
struct hknpDynamicCompoundShapeInternals;
struct hknpCollisionQueryDispatcherBase;


struct hkMonitorStreamLite {
    struct Entry {
        const char* m_name;
        hkUint32 m_ticks;
        hkUint32 m_pad0c;
    };
    void* m_pad00;
    Entry* m_end;
    void* m_pad10;
    Entry* m_capacityEnd;
};

__forceinline void timerMark(hkMonitorStreamLite* ms, const char* name)
{
    if (ms->m_end < ms->m_capacityEnd) {
        hkMonitorStreamLite::Entry* e = ms->m_end;
        e->m_name = name;
        e->m_ticks = static_cast<hkUint32>(__rdtsc());
        ms->m_end = e + 1;
    }
}

struct hknpCollisionQueryType {
    enum Enum {
        QUERY_AABB = 0,
        RAY_CAST = 1,
        SHAPE_CAST = 2,
        GET_CLOSEST_POINTS = 3
    };
};

struct hknpMaterialIdDiscriminant {};
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpQueryFilterData {
    hknpMaterialId m_materialId;
    hkUint32 m_collisionFilterInfo;
    hkUint64 m_userData;

    __forceinline hknpQueryFilterData()
        : m_materialId(0xffff)
        , m_collisionFilterInfo(0)
        , m_userData(0)
    {}
};

struct hknpShapeKeyPath {
    hkUint32 m_key;
    hkInt32 m_size;

    __forceinline hknpShapeKeyPath()
        : m_key(0xffffffffu)
        , m_size(0)
    {}

    __forceinline void append(hkUint32 key, hkUint8 numBits) {
        const hkInt32 oldSize = m_size;
        const hkUint8 newSize = static_cast<hkUint8>(oldSize + numBits);
        __assume(newSize <= 32);
        m_key = (((key + 1) << static_cast<hkUint8>(32 - newSize)) - 1) | (m_key & DAT_142dbe8c0[oldSize]);
        m_size += numBits;
    }
};

class hknpBody;

struct hknpShapeKeyMask {
    void* m_vtable;
    hkUint64 m_pad08;
    hknpShapeKeyMask** m_childMasks;
    hkUint64 m_pad18;
    const hkUint32* m_enabledBits;
};

struct hknpShapeQueryInfo {
    const hknpBody* m_body;
    const hknpShape* m_rootShape;
    const hknpShape* m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    const hkTransformf* m_shapeToWorld;
    const hknpShapeKeyMask* m_shapeKeyMask;
    hkUint32 m_parentShapeSize;
    hkUint32 m_f34;
    hkUint32 m_f38;
    hkUint32 m_pad3c;
    hkVector4f m_v40;
    hkVector4f m_v50;

    __forceinline hknpShapeQueryInfo()
        : m_shapeKeyPath()
    {}

    __forceinline hknpShapeQueryInfo& operator=(const hknpShapeQueryInfo& o) {
        m_body = o.m_body;
        m_rootShape = o.m_rootShape;
        m_parentShape = o.m_parentShape;
        m_shapeKeyPath = o.m_shapeKeyPath;
        m_shapeToWorld = o.m_shapeToWorld;
        m_shapeKeyMask = nullptr;
        m_f34 = o.m_f34;
        m_f38 = o.m_f38;
        m_v40 = o.m_v40;
        m_v50 = o.m_v50;
        m_parentShapeSize = o.m_parentShapeSize;
        return *this;
    }
};

struct hknpCollisionQuery {
    const class hknpCollisionFilter* m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hkUint8 m_pad19[7];
};

struct hkcdRay {
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;

    __forceinline void setDirection(hkVector4fParameter direction, hkSimdFloat32Parameter fraction) {
        hkVector4f d;
        d.setXYZ_W(direction, fraction);
        d.zeroIfTrue(d.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(d);
        inv.setInt24W(d.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>());
        m_direction = d;
        m_invDirection = inv;
    }
};

struct hknpRayCastQuery : public hknpCollisionQuery {
    hkcdRay m_ray;
    hkVector4f m_v50;
};

class hknpCollisionFilter : public hkReferencedObject {
public:
    struct FilterInput {
        hknpQueryFilterData m_filterData;
        const hknpBody* m_body;
        const hknpShape* m_rootShape;
        const hknpShape* m_parentShape;
        hkUint32 m_shapeKey;
        hkUint32 m_pad2c;
        const hknpShape* m_shape;
    };

    virtual void vslot4() = 0;
    virtual bool isCollisionEnabled(
        hknpCollisionQueryType::Enum queryType,
        bool queryAndTargetSwapped,
        const FilterInput& inputA,
        const FilterInput& inputB) const = 0;
};

class hknpShapeTagCodec : public hkReferencedObject {
public:
    virtual void overrideInitialFilterData(
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* shape,
        hknpQueryFilterData* filterData) const = 0;
    virtual void decode(
        hkUint16 shapeTag,
        hknpCollisionQueryType::Enum queryType,
        const hknpBody* body,
        const hknpShape* rootShape,
        const hknpShape* parentShape,
        hkUint32 shapeKey,
        const hknpShape* shape,
        hknpQueryFilterData* dataOut) const = 0;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const void* hit) = 0;
    virtual bool hasHit() const = 0;

    hkInt32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

struct hknpCollisionQueryContext {
    hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
};

class hknpShape : public hkReferencedObject {
public:
    virtual int getType() const = 0;
    virtual int calcSize() const = 0;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const = 0;
    virtual void* getMutationSignals() = 0;
    virtual int getNumberOfSupportVertices() const = 0;
    virtual const void* getSupportVertices(void*, int) const = 0;
    virtual void getSupportingVertex(const hkVector4f&, void*) const = 0;
    virtual void convertVertexIdsToVertices(const hkUint8*, int, void*) const = 0;
    virtual int getNumberOfFaces() const = 0;
    virtual void getFaceInfo(int, hkVector4f&, int&) const = 0;
    virtual int getFaceVertices(int, hkVector4f&, void*) const = 0;
    virtual int getSupportingFace(const hkVector4f&, const hkVector4f&, const void*, bool, int, hkVector4f&, int&) const = 0;
    virtual float calcMinAngleBetweenFaces() const = 0;
    virtual void getSignedDistances(const void*, void*) const = 0;
    virtual int getSignedDistanceContacts(const void*, float, int, void*) const = 0;
    virtual hknpShapeKeyMask* createShapeKeyMask() const = 0;
    virtual int getShapeKeys(hkUint32*, int, hkUint32, const void*) const = 0;
    virtual int getLeafShapes(const hkUint32*, int, void*) const = 0;
    virtual void castRayImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpRayCastQuery& query,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        hknpCollisionQueryCollector* collector) const = 0;

    hkUint8 m_flags;
    hkUint8 m_type;
    hkUint8 m_numShapeKeyBits;
    hkUint8 m_dispatchType;
    hkReal m_convexRadius;
};

struct hknpShapeInstance {
    hkTransformf m_transform;
    hkVector4f m_scale;
    const hknpShape* m_shape;
    hkUint16 m_shapeTag;
    hkUint16 m_destructionTag;
    hkUint8 m_pad5c[0x24];

    __forceinline hkUint32 getFlags() const {
        return reinterpret_cast<const hkUint32*>(&m_transform)[3];
    }
};

class hknpCompoundShape : public hknpShape {
public:
    hkUint8 m_pad18[0x48];
    hknpShapeInstance* m_instances;
};

struct hknpCompoundShapeRayCastChildCollector {
    void* m_vtable;
    hkInt32 m_hints;
    hkUint32 m_pad0c;
    hkSimdFloat32 m_earlyOutThreshold;
    hkVector4f m_scale;
    hkVector4f m_invScale;
    const hkTransformf* m_childToWorld;
    hknpCollisionQueryCollector* m_parentCollector;
};

namespace hkcdStaticTree {
class DynamicStorage6 {
public:
    struct Node {
        hkUint8 m_aabb[3];
        hkUint8 m_dataHi;
        hkUint16 m_dataLo;
    };
};

template <typename STORAGE>
struct Tree {
    struct Slot {
        hkUint32 m_data;
    };
    struct NodeContext {
        hkAabb m_aabb;
        hkInt32 m_index;
        hkUint32 m_pad24[3];
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

namespace hkcdDynamicTree {
struct DynamicStorage16 {
    struct Node {
        hkUint8 m_pad[0x1e];
        hkUint16 m_data;
    };
};

template <typename STORAGE>
struct Tree {
    struct NodeContext {
        hkAabb m_aabb;
        const typename STORAGE::Node* m_node;
    };
    template <typename VISITOR>
    void processLeaf(VISITOR& visitor, const NodeContext& leaf) const;
};
}

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6> {};
struct hknpDynamicCompoundShapeTree : public hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> {};

namespace hkcdTreeQueriesStacks {
template <int N, typename SLOT>
struct Dynamic {};
}

template <template <int, typename> class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <typename QUERY>
    struct RayCastWrapperExternal {
        QUERY* m_query;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf) const;
    };

    template <typename QUERY>
    struct VisibilityWrapper {
        QUERY* m_query;
        hkUint8 m_pad08[0x38];
        hkBool m_keepGoing;

        template <typename NODE_CONTEXT>
        void processLeaf(const NODE_CONTEXT& leaf);
    };

    template <typename QUERIES, int N>
    struct UnaryTrampoline {
        template <typename TREE, typename STACK2, typename VISITOR>
        static void processLeaf(
            const TREE& tree,
            STACK2& stack,
            VISITOR& visitor,
            const typename TREE::NodeContext& leaf);
    };
};

template <typename Internals>
class hknpCompoundShapeInternals {
public:
    template <int N>
    struct RayCast {
        const hknpCompoundShape* m_shape;
        const hknpShapeKeyMask* m_shapeKeyMask;
        hknpCollisionQueryContext* m_queryContext;
        const hknpRayCastQuery* m_query;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hknpCollisionQueryCollector* m_collector;
        hknpCompoundShapeRayCastChildCollector m_childCollector;

        template <typename NODE_CONTEXT>
        bool processLeaf(const NODE_CONTEXT& leaf, const hkcdRay& ray);
    };
};

typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<1> StaticRayCast1;
typedef hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::RayCast<0> StaticRayCast0;
typedef hknpCompoundShapeInternals<hknpDynamicCompoundShapeInternals>::RayCast<0> DynamicRayCast0;
typedef hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::NodeContext StaticNodeContext;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16>::NodeContext DynamicNodeContext;

__forceinline void setMulTransform(hkTransformf& out, const hkTransformf& a, const hkTransformf& b)
{
    const hkRotationf rot = a.getRotation();
    hkVector4f* dst = reinterpret_cast<hkVector4f*>(&out);
    const hkVector4f* src = reinterpret_cast<const hkVector4f*>(&b);
    for (int i = 3; i >= 0; i--) {
        dst[i]._setRotatedDir(rot, src[i]);
    }
    out.getTranslation().add(a.getTranslation());
}

template <typename RAYCAST>
__forceinline bool rayFilterAllows(
    RAYCAST* rc,
    const hknpQueryFilterData& filterData,
    hkUint32 shapeKey,
    const hknpShape* childShape)
{
    const hknpCollisionFilter* filter = rc->m_query->m_filter;
    if (filter == nullptr) {
        return true;
    }
    hknpCollisionFilter::FilterInput inputA;
    inputA.m_filterData = hknpQueryFilterData();
    inputA.m_filterData.m_materialId = rc->m_query->m_filterData.m_materialId;
    inputA.m_filterData.m_collisionFilterInfo = rc->m_query->m_filterData.m_collisionFilterInfo;
    inputA.m_filterData.m_userData = rc->m_query->m_filterData.m_userData;
    inputA.m_body = nullptr;
    inputA.m_rootShape = nullptr;
    inputA.m_parentShape = nullptr;
    inputA.m_shapeKey = 0xffffffffu;
    inputA.m_shape = nullptr;

    hknpCollisionFilter::FilterInput inputB;
    inputB.m_filterData = filterData;
    inputB.m_body = rc->m_targetShapeInfo->m_body;
    inputB.m_rootShape = rc->m_targetShapeInfo->m_rootShape;
    inputB.m_parentShape = rc->m_shape;
    inputB.m_shapeKey = shapeKey;
    inputB.m_shape = childShape;

    return filter->isCollisionEnabled(hknpCollisionQueryType::RAY_CAST, true, inputA, inputB);
}

template <bool USE_MASK, typename RAYCAST>
__forceinline void castRayIntoInstance(
    RAYCAST* rc,
    const hknpShapeInstance& instance,
    hkInt32 instanceId,
    const hknpShape* childShape,
    const hknpQueryFilterData& filterData,
    const hknpShapeKeyPath& path)
{
    const hkVector4f scale = instance.m_scale;
    hkVector4f invScale;
    invScale.setReciprocal<HK_ACC_23_BIT, HK_DIV_IGNORE>(scale);
    hkTransformf childToWorld;
    setMulTransform(childToWorld, *rc->m_targetShapeInfo->m_shapeToWorld, instance.m_transform);
    const hknpRayCastQuery* query = rc->m_query;
    hknpCollisionQueryCollector* collector = rc->m_collector;
    hknpRayCastQuery localQuery = *query;

    hkVector4f localOrigin;
    {
        hkVector4f t0;
        t0.setSub(query->m_ray.m_origin, instance.m_transform.getTranslation());
        const hkMatrix3f& r = instance.m_transform.getRotation();
        hkVector4f c0 = r.getColumn<0>();
        hkVector4f c1 = r.getColumn<1>();
        hkVector4f c2 = r.getColumn<2>();
        const hkQuadFloat32 tmp = _mm_unpacklo_ps(c0.m_quad, c1.m_quad);
        const hkQuadFloat32 ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(c0.m_quad, c1.m_quad), c2.m_quad, 0xe4);
        c0.m_quad = _mm_movelh_ps(tmp, c2.m_quad);
        c1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(c0.m_quad, tmp), c2.m_quad, 0xd4);
        c2.m_quad = ctmp;
        const hkQuadFloat32 b0 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x00);
        const hkQuadFloat32 b1 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0x55);
        const hkQuadFloat32 b2 = _mm_shuffle_ps(t0.m_quad, t0.m_quad, 0xaa);
        localOrigin.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(c0.m_quad, b0), _mm_mul_ps(c1.m_quad, b1)), _mm_mul_ps(b2, c2.m_quad));
    }
    localOrigin.mul(invScale);

    hkVector4f localDir;
    localDir._setRotatedInverseDir(instance.m_transform.getRotation(), query->m_ray.m_direction);
    localDir.mul(invScale);
    localQuery.m_ray.setDirection(localDir, collector->m_earlyOutThreshold);
    localQuery.m_ray.m_origin = localOrigin;
    hkTransformf identity;
    identity = *reinterpret_cast<const hkTransformf*>(&g_vectorfConstants[HK_QUADREAL_1000]);
    hknpShapeQueryInfo childInfo;
    childInfo = *rc->m_targetShapeInfo;
    childInfo.m_shapeToWorld = &identity;
    childInfo.m_parentShape = rc->m_shape;
    childInfo.m_shapeKeyPath = path;
    const hknpShapeKeyMask* childMask = nullptr;
    if (USE_MASK && rc->m_shapeKeyMask != nullptr) {
        childMask = rc->m_shapeKeyMask->m_childMasks[instanceId];
    }
    childInfo.m_shapeKeyMask = childMask;

    hknpCompoundShapeRayCastChildCollector& cc = rc->m_childCollector;
    cc.m_parentCollector = collector;
    cc.m_childToWorld = &childToWorld;
    cc.m_scale = scale;
    cc.m_invScale = invScale;
    cc.m_hints = collector->m_hints;
    cc.m_earlyOutThreshold = collector->m_earlyOutThreshold;

    childShape->castRayImpl(
        rc->m_queryContext,
        localQuery,
        filterData,
        childInfo,
        reinterpret_cast<hknpCollisionQueryCollector*>(&cc));
}

__forceinline hkInt32 readInstanceId(const StaticNodeContext& leaf) {
    const hkcdStaticTree::DynamicStorage6::Node* node = leaf.m_node;
    return (node->m_dataHi << 16) | node->m_dataLo;
}

__forceinline hkInt32 readInstanceId(const DynamicNodeContext& leaf) {
    return leaf.m_node->m_data;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* leafMask, const StaticNodeContext& leaf) {
    if (USE_MASK && leafMask != nullptr) {
        const hkInt32 index = leaf.m_index;
        if (((leafMask->m_enabledBits[index / 32] >> (index % 32)) & 1) == 0) {
            return false;
        }
    }
    return true;
}

template <bool USE_MASK>
__forceinline bool checkLeafMask(const hknpShapeKeyMask* /*leafMask*/, const DynamicNodeContext& /*leaf*/) {
    return true;
}

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline void processRayCastLeaf(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    if (!checkLeafMask<USE_MASK>(rc->m_shapeKeyMask, leaf)) {
        return;
    }

    const hknpCompoundShape* compound = rc->m_shape;
    const hkInt32 instanceId = readInstanceId(leaf);
    const hknpShapeInstance& instance = compound->m_instances[static_cast<hkInt16>(instanceId)];
    if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) == 0) {
        return;
    }

    const hknpShape* childShape = instance.m_shape;
    hknpQueryFilterData filterData = *rc->m_targetShapeFilterData;
    hknpShapeKeyPath path = rc->m_targetShapeInfo->m_shapeKeyPath;
    path.append(static_cast<hkUint32>(instanceId), compound->m_numShapeKeyBits);

    if (rc->m_queryContext->m_shapeTagCodec != nullptr) {
        rc->m_targetShapeTagCodec->decode(
            instance.m_shapeTag,
            hknpCollisionQueryType::RAY_CAST,
            rc->m_targetShapeInfo->m_body,
            rc->m_targetShapeInfo->m_rootShape,
            compound,
            path.m_key,
            childShape,
            &filterData);

        if (!rayFilterAllows(rc, filterData, path.m_key, childShape)) {
            return;
        }
    }

    castRayIntoInstance<USE_MASK>(rc, instance, instanceId, childShape, filterData, path);
}

template <bool USE_MASK, typename RAYCAST, typename NODE_CONTEXT>
__forceinline hkBool processRayCastLeafKeepGoing(RAYCAST* rc, const NODE_CONTEXT& leaf)
{
    if (checkLeafMask<USE_MASK>(rc->m_shapeKeyMask, leaf)) {
        const hknpCompoundShape* compound = rc->m_shape;
        const hkInt32 instanceId = readInstanceId(leaf);
        const hknpShapeInstance& instance = compound->m_instances[static_cast<hkInt16>(instanceId)];
        if ((static_cast<hkUint8>(instance.getFlags() >> 6) & 1) != 0) {
            const hknpShape* childShape = instance.m_shape;
            hknpQueryFilterData filterData = *rc->m_targetShapeFilterData;
            hknpShapeKeyPath path = rc->m_targetShapeInfo->m_shapeKeyPath;
            path.append(static_cast<hkUint32>(instanceId), compound->m_numShapeKeyBits);

            bool allowed = true;
            if (rc->m_queryContext->m_shapeTagCodec != nullptr) {
                rc->m_targetShapeTagCodec->decode(
                    instance.m_shapeTag,
                    hknpCollisionQueryType::RAY_CAST,
                    rc->m_targetShapeInfo->m_body,
                    rc->m_targetShapeInfo->m_rootShape,
                    compound,
                    path.m_key,
                    childShape,
                    &filterData);

                allowed = rayFilterAllows(rc, filterData, path.m_key, childShape);
            }
            if (allowed) {
                castRayIntoInstance<USE_MASK>(rc, instance, instanceId, childShape, filterData, path);
            }
        }
    }
    return !rc->m_collector->hasHit();
}

template <> template <> template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::UnaryTrampoline<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>, 0>::processLeaf<
    hknpStaticCompoundShapeTree,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<StaticRayCast1> >(
    const hknpStaticCompoundShapeTree&,
    hkcdTreeQueriesStacks::Dynamic<64, hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>::Slot>&,
    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::RayCastWrapperExternal<StaticRayCast1>& wrapper,
    const StaticNodeContext& leaf) {
    StaticRayCast1* rc = wrapper.m_query;
    hkMonitorStreamLite* ms = static_cast<hkMonitorStreamLite*>(TlsGetValue(DAT_145b02f18));
    timerMark(ms, "TtprocessLeaf");
    processRayCastLeaf<true>(rc, leaf);
    rc->m_collector->hasHit();
    timerMark(ms, DAT_142c630d0);
}
}   // namespace f4m_141560560
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
