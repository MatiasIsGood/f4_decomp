// src/f4staging/f4blk_141540000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <utility>
#include <xmmintrin.h>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14154c390
namespace f4m_14154c390 {
struct hkVector4_14154c390
{
    __m128 m_quad;
};

struct hkTransform_14154c390
{
    hkVector4_14154c390 m_col0;
    hkVector4_14154c390 m_col1;
    hkVector4_14154c390 m_col2;
    hkVector4_14154c390 m_translation;
};

struct QueryFilterData_14154c390
{
    uint16_t materialId;
    uint32_t collisionFilterInfo;
    uint64_t userData;
};

struct CollisionQuery
{
    uint64_t unk00;
    QueryFilterData_14154c390 filterData;
    uint64_t unk18;
    void* shapeInfo;
    uint64_t unk28;
    uint64_t unk30;
};

extern const hkVector4_14154c390 DAT_143828670;

class hknpCollisionQueryCollector
{
public:
    hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutHitFraction.m_quad = DAT_143828670.m_quad; }

    virtual void reset();
    virtual void addHit(const void* hit);

    int32_t m_hints;
    hkVector4_14154c390 m_earlyOutHitFraction;
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector
{
public:
    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* childCollector)
    {
        m_childCollector = childCollector;
        m_hints = m_childCollector->m_hints;
        m_earlyOutHitFraction.m_quad = m_childCollector->m_earlyOutHitFraction.m_quad;
    }

    virtual void reset();
    virtual void addHit(const void* hit);

    hknpCollisionQueryCollector* m_childCollector;
};

struct CollisionDetector
{
    uint64_t unk00;
    uint64_t unk08;
    void* shapeA;
    void* shapeB;
};

void FUN_141544b20(CollisionDetector* detector, CollisionQuery* query, void* targetInfo, void* queryShapeInfo,
                   const QueryFilterData_14154c390* queryFilterData, void* targetShape, hkTransform_14154c390* queryToTarget, bool flipped,
                   hknpCollisionQueryCollector* collector);

void FUN_14154c390(CollisionDetector* detector, const CollisionQuery* query, void* queryShape, void* targetShapeInfo,
                   const QueryFilterData_14154c390* targetFilterData, void* queryInfo, const hkTransform_14154c390* queryToTarget,
                   bool flipped, hknpCollisionQueryCollector* collector)
{
    hkTransform_14154c390 targetToQuery;
    __m128 c0 = queryToTarget->m_col0.m_quad;
    __m128 c1 = queryToTarget->m_col1.m_quad;
    __m128 c2 = queryToTarget->m_col2.m_quad;
    __m128 lo = _mm_unpacklo_ps(c0, c1);
    __m128 hi = _mm_unpackhi_ps(c0, c1);
    c0 = _mm_movelh_ps(lo, c2);
    hi = _mm_shuffle_ps(hi, c2, _MM_SHUFFLE(3, 2, 1, 0));
    c1 = _mm_movehl_ps(c0, lo);
    c1 = _mm_shuffle_ps(c1, c2, _MM_SHUFFLE(3, 1, 1, 0));
    c2 = hi;
    targetToQuery.m_col0.m_quad = c0;
    targetToQuery.m_col1.m_quad = c1;
    targetToQuery.m_col2.m_quad = c2;

    __m128 signMask = _mm_castsi128_ps(_mm_shuffle_epi32(_mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1), 0));
    __m128 t = _mm_xor_ps(queryToTarget->m_translation.m_quad, signMask);
    __m128 x = _mm_shuffle_ps(t, t, _MM_SHUFFLE(0, 0, 0, 0));
    __m128 y = _mm_shuffle_ps(t, t, _MM_SHUFFLE(1, 1, 1, 1));
    __m128 z = _mm_shuffle_ps(t, t, _MM_SHUFFLE(2, 2, 2, 2));
    targetToQuery.m_translation.m_quad =
        _mm_add_ps(_mm_add_ps(_mm_mul_ps(x, c0), _mm_mul_ps(y, c1)), _mm_mul_ps(z, c2));

    CollisionQuery flippedQuery = *query;
    flippedQuery.shapeInfo = targetShapeInfo;
    flippedQuery.filterData.materialId = targetFilterData->materialId;
    flippedQuery.filterData.collisionFilterInfo = targetFilterData->collisionFilterInfo;
    flippedQuery.filterData.userData = targetFilterData->userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    std::swap(detector->shapeA, detector->shapeB);

    FUN_141544b20(detector, &flippedQuery, queryInfo, query->shapeInfo, &query->filterData,
                  queryShape, &targetToQuery, !flipped, &flippedCollector);

    std::swap(detector->shapeA, detector->shapeB);
}
}   // namespace f4m_14154c390

// @f4 0x14154c510
namespace f4m_14154c510 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern "C" uint32_t DAT_145b02f18;
extern "C" const char DAT_142c630d0[];
extern "C" const __m128 DAT_143828470;

class hkMonitorStream {
public:
    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
    bool m_isBufferAllocatedOnTheHeap;
};

struct hkMonitorStreamTimerCommand {
    const char* m_commandAndMonitor;
    uint32_t m_time0;
};

static __forceinline void TimerCommand(hkMonitorStream* stream, const char* name)
{
    if (stream->m_end < stream->m_capacityMinus16) {
        hkMonitorStreamTimerCommand* h = reinterpret_cast<hkMonitorStreamTimerCommand*>(stream->m_end);
        h->m_commandAndMonitor = name;
        h->m_time0 = static_cast<uint32_t>(__rdtsc());
        stream->m_end = reinterpret_cast<char*>(h + 1);
    }
}

class hkVector4f {
public:
    __m128 m_quad;
};

class hkSimdFloat32 {
public:
    __m128 m_real;
};

class hkRotationf {
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;
};

class hkTransformf {
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;

    __forceinline void operator=(const hkTransformf& other)
    {
        m_rotation.m_col0.m_quad = other.m_rotation.m_col0.m_quad;
        m_rotation.m_col1.m_quad = other.m_rotation.m_col1.m_quad;
        m_rotation.m_col2.m_quad = other.m_rotation.m_col2.m_quad;
        m_translation.m_quad = other.m_translation.m_quad;
    }
};

class hkAabb {
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

template <typename T>
class hkPadSpu {
public:
    T m_storage;
    __forceinline operator T() const { return m_storage; }
    __forceinline T operator->() const { return m_storage; }
};

class hkBaseObject {
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject {
public:
    uint16_t m_memSizeAndFlags;
    uint16_t m_referenceCount;
};

class hknpBody;
struct hknpShapeKeyMask;
class hknpShapeTagCodec;
class hknpCollisionQueryDispatcherBase;
class hknpTriangleShape;
struct hknpQueryFilterData;

class hknpShape : public hkReferencedObject {
public:
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void calcAabb(const hkTransformf& transform, hkAabb& aabbOut) const;

    uint16_t m_flags;
    uint8_t m_numShapeKeyBits;
    uint8_t m_dispatchType;
    float m_convexRadius;
    uint64_t m_userData;
    void* m_properties;
    uint64_t m_shapeTail;
};

struct hknpStaticCompoundShapeTree {
    uint64_t m_treeWords[5];
};

class hknpStaticCompoundShapeData : public hkReferencedObject {
public:
    hknpStaticCompoundShapeTree m_tree;
};

struct hknpCompoundShapeBody {
    uint64_t m_compoundWords[18];
};

class hknpStaticCompoundShape : public hknpShape {
public:
    hknpCompoundShapeBody m_compound;
    hknpStaticCompoundShapeData* m_boundingVolumeData;
};

struct hknpShapeKeyPath {
    uint32_t m_key;
    int32_t m_size;
};

struct hknpShapeQueryInfo {
    hkPadSpu<const hknpBody*> m_body;
    hkPadSpu<const hknpShape*> m_rootShape;
    hkPadSpu<const hknpShape*> m_parentShape;
    hknpShapeKeyPath m_shapeKeyPath;
    hkPadSpu<const hkTransformf*> m_shapeToWorld;
    hkPadSpu<const hknpShapeKeyMask*> m_shapeKeyMask;
    hkPadSpu<float> m_shapeConvexRadius;
    hkPadSpu<uint32_t> m_shapeIsScaled;
    hkPadSpu<uint32_t> m_shapeScaleMode;
    hkVector4f m_shapeScale;
    hkVector4f m_shapeScaleOffset;

    __forceinline void getTransformWithScale(const hkTransformf& T, hkTransformf& out) const
    {
        __m128 s = m_shapeScale.m_quad;
        __m128 sx = _mm_shuffle_ps(s, s, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 sy = _mm_shuffle_ps(s, s, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 sz = _mm_shuffle_ps(s, s, _MM_SHUFFLE(2, 2, 2, 2));
        out.m_rotation.m_col0.m_quad = _mm_mul_ps(sx, T.m_rotation.m_col0.m_quad);
        out.m_rotation.m_col1.m_quad = _mm_mul_ps(sy, T.m_rotation.m_col1.m_quad);
        out.m_rotation.m_col2.m_quad = _mm_mul_ps(sz, T.m_rotation.m_col2.m_quad);
        out.m_translation.m_quad = _mm_add_ps(m_shapeScaleOffset.m_quad, T.m_translation.m_quad);
    }
};

struct hknpCollisionQuery {
    uint64_t m_queryWords[4];
};

struct hknpClosestPointsQuery : public hknpCollisionQuery {
    hkPadSpu<const hknpShape*> m_shape;
    hkPadSpu<float> m_maxDistance;
    hkPadSpu<const hknpBody*> m_body;
};

struct hknpCollisionQueryContext {
    const hknpCollisionQueryDispatcherBase* m_dispatcher;
    const hknpShapeTagCodec* m_shapeTagCodec;
    hknpTriangleShape* m_queryTriangle;
    hknpTriangleShape* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    int32_t m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

namespace hkcdTreeQueriesStacks {
    struct Dynamic;
}

template <class STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries {
    template <class TREE, class QUERY>
    static hkSimdFloat32 closest(const TREE& tree, const hkAabb& aabb, QUERY& query, const hkSimdFloat32& maxDistSq);
};

class hknpStaticCompoundShapeInternals {};

template <class INTERNALS>
struct hknpCompoundShapeInternals : public INTERNALS {
    template <int FILTER>
    struct Accessor {
        const hknpStaticCompoundShape* m_targetShape;
        const hknpShapeKeyMask* m_mask;

        __forceinline void initialize(const hknpStaticCompoundShape& targetShape, const hknpShapeKeyMask* mask)
        {
            m_targetShape = &targetShape;
            m_mask = mask;
        }
    };

    template <int FILTER>
    struct ClosestPointsToConvexQuery : public Accessor<FILTER> {
        hknpCollisionQueryContext* m_queryContext;
        const hknpClosestPointsQuery* m_query;
        const hknpShapeQueryInfo* m_queryShapeInfo;
        const hknpShapeQueryInfo* m_targetShapeInfo;
        const hknpShapeTagCodec* m_targetShapeTagCodec;
        const hknpQueryFilterData* m_targetShapeFilterData;
        hkTransformf m_queryToTarget;
        bool m_queryAndTargetSwapped;
        hknpCollisionQueryCollector* m_collector;

        __forceinline void initialize(
            hknpCollisionQueryContext* queryContext,
            const hknpClosestPointsQuery& query,
            const hknpShapeQueryInfo& queryShapeInfo,
            const hknpStaticCompoundShape& targetShape,
            const hknpQueryFilterData& targetShapeFilterData,
            const hknpShapeQueryInfo& targetShapeInfo,
            const hkTransformf& queryToTarget,
            bool queryAndTargetSwapped,
            hknpCollisionQueryCollector* collector)
        {
            Accessor<FILTER>::initialize(targetShape, targetShapeInfo.m_shapeKeyMask);
            m_queryContext = queryContext;
            m_query = &query;
            m_queryShapeInfo = &queryShapeInfo;
            m_targetShapeInfo = &targetShapeInfo;
            m_targetShapeTagCodec = queryContext->m_shapeTagCodec;
            m_targetShapeFilterData = &targetShapeFilterData;
            m_queryToTarget = queryToTarget;
            m_queryAndTargetSwapped = queryAndTargetSwapped;
            m_collector = collector;
        }
    };

    template <int FILTER>
    static void getClosestPointsImpl(
        hknpCollisionQueryContext* queryContext,
        const hknpClosestPointsQuery& query,
        const hknpShapeQueryInfo& queryShapeInfo,
        const hknpShape* targetShape,
        const hknpQueryFilterData& targetShapeFilterData,
        const hknpShapeQueryInfo& targetShapeInfo,
        const hkTransformf& queryToTarget,
        bool queryAndTargetSwapped,
        hknpCollisionQueryCollector* collector);
};

// src: PC_PDB_2019 0x14154c510
template <>
template <>
void hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::getClosestPointsImpl<1>(
    hknpCollisionQueryContext* queryContext,
    const hknpClosestPointsQuery& query,
    const hknpShapeQueryInfo& queryShapeInfo,
    const hknpShape* targetShape,
    const hknpQueryFilterData& targetShapeFilterData,
    const hknpShapeQueryInfo& targetShapeInfo,
    const hkTransformf& queryToTarget,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkMonitorStream* stream = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    TimerCommand(stream, "TtCompoundGetClosestPoints");

    const hknpStaticCompoundShape& compoundShape = *static_cast<const hknpStaticCompoundShape*>(targetShape);
    ClosestPointsToConvexQuery<1> treeQuery;
    treeQuery.initialize(queryContext, query, queryShapeInfo, compoundShape, targetShapeFilterData, targetShapeInfo,
                         queryToTarget, queryAndTargetSwapped, collector);

    hkTransformf queryToTargetScaled;
    queryShapeInfo.getTransformWithScale(queryToTarget, queryToTargetScaled);

    hkAabb queryAabb;
    query.m_shape->calcAabb(queryToTargetScaled, queryAabb);

    hkSimdFloat32 maxDistSq;
    __m128 d = _mm_max_ps(DAT_143828470, collector->m_earlyOutThreshold.m_real);
    maxDistSq.m_real = _mm_mul_ps(d, d);

    hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::closest(
        compoundShape.m_boundingVolumeData->m_tree, queryAabb, treeQuery, maxDistSq);

    TimerCommand(stream, DAT_142c630d0);
}
}   // namespace f4m_14154c510

// @f4 0x14154c8b0
namespace f4m_14154c8b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t DAT_145b02960;
extern "C" void* FUN_141506f20(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct Elem { uint64_t d[6]; };

Elem* FUN_14154c8b0(int numElems) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(DAT_145b02960);
    int bytes = ((numElems * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)FUN_141506f20(&r->m_stack, bytes);
}
}   // namespace f4m_14154c8b0

// @f4 0x14154c900
namespace f4m_14154c900 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;

class ScrapHeap
{
public:
    uint64_t unk00;
    uint64_t unk08;
    int32_t maxSize;
    uint32_t unk14;
    char* top;
    uint64_t unk20;
    char* bottom;
};

void FUN_141507190(ScrapHeap* heap, void* block, int size);

void FUN_14154c900(void* block, int count)
{
    int size = (count * 48 + 127) & ~127;
    ScrapHeap* heap = (ScrapHeap*)TlsGetValue(DAT_145b02960);
    int alignedSize = (size + 15) & ~15;
    if (size <= heap->maxSize && (char*)block + alignedSize == heap->top && heap->bottom != block)
    {
        heap->top = (char*)block;
        return;
    }
    FUN_141507190(heap, block, alignedSize);
}
}   // namespace f4m_14154c900

// @f4 0x14154c970
namespace f4m_14154c970 {
struct hkgpMeshBase {
    struct Triangle;
};
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void setChild(int side, Index value) { m_children[side] = value; }
    unsigned isInternal() const { return static_cast<unsigned>(m_children[0]); }
    void setAabb(const hkAabb &aabb) { m_aabb = aabb; }
    Index getChild(int side) const { return m_children[side]; }
    void include(const hkAabb &box) { m_aabb.includeAabb(box); }
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUlong : CodecRaw<hkUlong> {};
struct AnisotropicMetric {
    struct MetricData {
        hkVector4f m_center, m_extent;
    };
    template <class Node>
    int metricSelect(const MetricData &, const Node *__restrict, const Node *__restrict) const;
};
template <class Node>
inline int AnisotropicMetric::metricSelect(const MetricData &metricData, const Node *__restrict x,
                                           const Node *__restrict y) const {
    hkVector4f cx, ex, cy, ey;
    hkAabb xAabb;
    x->getAabb(xAabb);
    hkAabb yAabb;
    y->getAabb(yAabb);
    xAabb.getCenter2(cx);
    xAabb.getExtents(ex);
    cx.sub(metricData.m_center);
    ex.add(metricData.m_extent);
    yAabb.getCenter2(cy);
    yAabb.getExtents(ey);
    cy.sub(metricData.m_center);
    ey.add(metricData.m_extent);
    const hkSimdFloat32 xCost = cx.lengthSquared<3>() * ex.horizontalAdd<3>();
    const hkSimdFloat32 yCost = cy.lengthSquared<3>() * ey.horizontalAdd<3>();
    return (xCost > yCost) ? 1 : 0;
}
template <int fixed, class Metric, class Node> struct DynamicStorage : Metric {
    hkArray<Node> m_nodes;
    hkUlong m_firstFree;
    hkResult reserveNodes(int);
    hkUlong allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        hkUlong newNode = m_firstFree;
        m_firstFree = reinterpret_cast<const hkUlong *>(&m_nodes[static_cast<int>(m_firstFree)])[0];
        return newNode;
    }
};
struct DynamicStoragePtr : DynamicStorage<0, AnisotropicMetric, CodecRawUlong> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path;
    hkUlong m_root;

    CodecRawUlong *getNode(hkUlong index, bool = true) { return m_nodes.begin() + index; }
    hkUlong getIndex(const CodecRawUlong *n) const {
        return static_cast<hkUlong>(n - m_nodes.begin());
    }

  protected:
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            hkUlong branchIndex = allocateNode();
            CodecRawUlong *sibling = getNode(insertionPoint);
            CodecRawUlong *newParent = getNode(branchIndex);
            while (sibling->isInternal()) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUlong *children[2] = {getNode(sibling->getChild(0)),
                                              getNode(sibling->getChild(1))};
                sibling->include(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            hkUlong parent = getIndex(newParent);
            if (sibling->m_parent) {
                hkUlong side = getNode(sibling->m_parent)->m_children[1] == getIndex(sibling);
                getNode(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = getIndex(sibling);
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            getNode(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            getNode(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(hkUlong leafIndex, hkUlong insertionPoint) {
        const hkAabb leafAabb = getNode(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> hkUlong insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14154c970
hkUlong Tree<DynamicStoragePtr>::insert<hkUlong>(const hkAabb &aabb, hkUlong data) {
    hkUlong leaf = allocateNode();
    CodecRawUlong *added = getNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, data);
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14154c970

// @f4 0x14154cc40
namespace f4m_14154cc40 {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdRealf, SSE)
class hkSimdReal
{
public:
    __forceinline hkSimdReal operator*(const hkSimdReal& r) const { hkSimdReal s; s.m_real = _mm_mul_ps(m_real, r.m_real); return s; }
    __forceinline hkBool32 operator>(const hkSimdReal& r) const { return _mm_ucomigt_ss(m_real, r.m_real); }

    __m128 m_real;
};

// src: Havok (hkVector4f, SSE)
class hkVector4
{
public:
    __forceinline void setAdd(const hkVector4& a, const hkVector4& b) { m_quad = _mm_add_ps(a.m_quad, b.m_quad); }
    __forceinline void setSub(const hkVector4& a, const hkVector4& b) { m_quad = _mm_sub_ps(a.m_quad, b.m_quad); }
    __forceinline void add(const hkVector4& a) { m_quad = _mm_add_ps(m_quad, a.m_quad); }
    __forceinline void sub(const hkVector4& a) { m_quad = _mm_sub_ps(m_quad, a.m_quad); }

    __forceinline hkSimdReal horizontalAdd3() const
    {
        const __m128 x = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(0, 0, 0, 0));
        const __m128 y = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(1, 1, 1, 1));
        const __m128 z = _mm_shuffle_ps(m_quad, m_quad, _MM_SHUFFLE(2, 2, 2, 2));
        hkSimdReal s;
        s.m_real = _mm_add_ps(_mm_add_ps(x, y), z);
        return s;
    }

    __forceinline hkSimdReal lengthSquared3() const
    {
        hkVector4 sq;
        sq.m_quad = _mm_mul_ps(m_quad, m_quad);
        return sq.horizontalAdd3();
    }

    __m128 m_quad;
};

// src: Havok (hkAabb)
struct hkAabb
{
    __forceinline void getCenter2(hkVector4& c) const { c.setAdd(m_min, m_max); }
    __forceinline void getExtents(hkVector4& e) const { e.setSub(m_max, m_min); }

    hkVector4 m_min;    // 00
    hkVector4 m_max;    // 10
};

// src: PC_PDB_2019 (hkcdDynamicTree)
struct hkcdDynamicTree
{
    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRaw<T>: a plain box plus parent and children links)
    template <class T>
    struct CodecRaw
    {
        __forceinline void getAabb(hkAabb& aabb) const { aabb = m_aabb; }

        hkAabb m_aabb;       // 00
        T m_parent;          // 20
        T m_children[2];     // 28
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUlong)
    struct CodecRawUlong : CodecRaw<unsigned __int64>
    {
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::AnisotropicMetric)
    struct AnisotropicMetric
    {
        struct MetricData
        {
            hkVector4 m_center;    // 00
            hkVector4 m_extent;    // 10
        };

        template <class CODEC>
        int metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const;
    };
};

// src: PC_PDB_2019 0x14154cc40
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    hkAabb xAabb; x->getAabb(xAabb);
    hkAabb yAabb; y->getAabb(yAabb);

    hkVector4 cx; xAabb.getCenter2(cx);
    cx.sub(metricData.m_center);
    hkVector4 cy; yAabb.getCenter2(cy);
    cy.sub(metricData.m_center);
    hkVector4 ex; xAabb.getExtents(ex);
    ex.add(metricData.m_extent);
    hkVector4 ey; yAabb.getExtents(ey);
    ey.add(metricData.m_extent);

    return (cx.lengthSquared3() * ex.horizontalAdd3()) > (cy.lengthSquared3() * ey.horizontalAdd3()) ? 1 : 0;
}

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUlong>(const MetricData& metricData, const hkcdDynamicTree::CodecRawUlong* __restrict x, const hkcdDynamicTree::CodecRawUlong* __restrict y) const;
}   // namespace f4m_14154cc40

// @f4 0x14154cd00
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14154cd00 {
// src: PC_PDB_2019 0x14154cd00
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpStaticCompoundShapeInternals;

// Private stand-in: a bit field whose word storage pointer sits at +0x20.
struct hknpInstanceFilterStandIn
{
    __forceinline int get(int index) const
    {
        return (m_words[index / 32] >> (index % 32)) & 1;
    }

    hkUint8 m_pad0[0x20];
    hkUint32* m_words;
};
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    // Private stand-in: the optional instance filter (+0x08) and the collector pointer (+0x48) are read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x8];
        const hknpInstanceFilterStandIn* m_instanceFilter;
        hkUint8 m_pad10[0x38];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

// Private stand-in: a null filter enables every instance.
template <typename Q, typename NC>
__forceinline hkBool32 hknpIsInstanceEnabledStandIn(const Q& q, const NC& c)
{
    return !q.m_instanceFilter || q.m_instanceFilter->get(c.m_instanceId);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            int m_instanceId;
            hkUint8 m_pad24[0xc];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<1>> AabbCastWrapperFiltered;

template <>
template <>
template <>
int AabbCastWrapperFiltered::processChildren<hknpStaticCompoundShapeTree, hknpStaticCompoundShapeTree::NodeContext>(const hknpStaticCompoundShapeTree::NodeContext* children) const
{
    const hknpStaticCompoundShapeTree::NodeContext& c0 = children[0];
    const hknpStaticCompoundShapeTree::NodeContext& c1 = children[1];
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(c0.m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(c0.m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(c1.m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(c1.m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const int hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c0) ? 1 : 0) : 0;
    const int hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1) ? (hknpIsInstanceEnabledStandIn(*this->m_query, c1) ? 2 : 0) : 0;
    const int result = hit0 | hit1;
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace f4m_14154cd00
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x14154cee0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_14154cee0 {
// src: PC_PDB_2019 0x14154cee0
// hkcdTreeQueries<Dynamic,64,0>::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>>
// ::processChildren, reached through IfProcessChildren<...>::call / ::Member::call (all forced inline).
// Havok 2014.1 unit (hknpCompressedMeshShape.obj): /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

struct hkcdRay
{
    hkVector4 m_origin;
    hkVector4 m_direction;
    hkVector4 m_invDirection;
};

// Private stand-in: only m_earlyOutHitFraction (+0x10) is read here.
class hknpCollisionQueryCollector
{
public:
    virtual ~hknpCollisionQueryCollector();

    hkUint32 m_hints;
    hkSimdReal m_earlyOutHitFraction;
};

struct hknpStaticCompoundShapeInternals;
template <typename T>
struct hknpCompoundShapeInternals
{
    // Private stand-in: only the collector pointer (+0x48) is read here.
    template <int N>
    struct ShapeCast
    {
        hkUint8 m_pad0[0x48];
        hknpCollisionQueryCollector* m_collector;
    };
};

// Private stand-in: the ray-vs-AABB slab test of the AABB cast (entry clamped at 0, exit at the early-out fraction).
__forceinline bool hkcdIntersectRayAabbStandIn(const hkcdRay& ray, const hkAabb& aabb, const hkSimdReal& earlyOutHitFraction,
    hkSimdReal& entryOut)
{
    hkVector4 d[2];
    d[0].setSub(aabb.m_min, ray.m_origin);
    d[1].setSub(aabb.m_max, ray.m_origin);
    hkVector4 t0; t0.setMul(ray.m_invDirection, d[0]);
    hkVector4 t1; t1.setMul(ray.m_invDirection, d[1]);
    hkVector4 tMin; tMin.setMin(t0, t1);
    hkVector4 tMax; tMax.setMax(t0, t1);
    entryOut.setMax(tMin.horizontalMax<3>(), hkSimdReal::getConstant<HK_QUADREAL_0>());
    hkSimdReal exit; exit.setMin(tMax.horizontalMin<3>(), earlyOutHitFraction);
    return entryOut.isLessEqual(exit);
}

class hkcdStaticTree
{
public:
    class Codec3Axis4;
    class Codec3Axis6;

    class DynamicStorage4
    {
    public:
        typedef Codec3Axis4 Node;
    };

    class DynamicStorage6
    {
    public:
        typedef Codec3Axis6 Node;
    };

    template <typename STORAGE>
    struct Tree : public STORAGE
    {
        // Private stand-in for Slot (0x30 bytes, the node AABB first).
        struct Slot
        {
            hkAabb m_aabb;
            hkUint8 m_pad20[0x10];
        };

        struct NodeContext : public Slot
        {
            const typename STORAGE::Node* m_node;
        };
    };
};

struct hkcdStaticMeshTreeBase
{
    struct Section : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage4>
    {
    };
};

struct hknpStaticCompoundShapeTree : public hkcdStaticTree::Tree<hkcdStaticTree::DynamicStorage6>
{
};

struct hkcdTreeQueriesStacks
{
    struct Dynamic
    {
    };
};

template <typename STACK, int STACK_SIZE, int FLAGS>
struct hkcdTreeQueries
{
    enum IfProcessChildrenResult
    {
        PROCESS_NONE = 0
    };

    template <typename QUERY>
    struct BaseWrapper
    {
        QUERY* m_query;
    };

    template <typename QUERY>
    struct AabbCastWrapperExternal : public BaseWrapper<QUERY>
    {
        template <typename TREE, typename NODE_CONTEXT>
        int processChildren(const NODE_CONTEXT* children) const;

        hkcdRay m_ray;
        hkVector4 m_halfExtent;
        mutable int m_selectResult;
    };

    template <typename WRAPPER, typename TREE>
    struct IfProcessChildren
    {
        struct Member
        {
            template <typename NODE_CONTEXT>
            static __forceinline int call(WRAPPER& q, const NODE_CONTEXT* c)
            {
                return q.template processChildren<TREE>(c);
            }
        };

        template <typename NODE_CONTEXT>
        static __forceinline IfProcessChildrenResult call(WRAPPER& q, const NODE_CONTEXT* c)
        {
            return (IfProcessChildrenResult)Member::call(q, c);
        }
    };
};

typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0> hkcdDynamicQueries64;
typedef hkcdDynamicQueries64::AabbCastWrapperExternal<hknpCompoundShapeInternals<hknpStaticCompoundShapeInternals>::ShapeCast<0>> AabbCastWrapperUnscaled;

template <>
template <>
template <>
int AabbCastWrapperUnscaled::processChildren<hknpStaticCompoundShapeTree, hknpStaticCompoundShapeTree::NodeContext>(const hknpStaticCompoundShapeTree::NodeContext* children) const
{
    hkAabb aabbs[2];
    aabbs[0].m_min.setSub(children[0].m_aabb.m_min, m_halfExtent);
    aabbs[0].m_max.setAdd(children[0].m_aabb.m_max, m_halfExtent);
    aabbs[1].m_min.setSub(children[1].m_aabb.m_min, m_halfExtent);
    aabbs[1].m_max.setAdd(children[1].m_aabb.m_max, m_halfExtent);

    hkSimdReal entry0, entry1;
    const hkBool32 hit0 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[0], this->m_query->m_collector->m_earlyOutHitFraction, entry0);
    const hkBool32 hit1 = hkcdIntersectRayAabbStandIn(m_ray, aabbs[1], this->m_query->m_collector->m_earlyOutHitFraction, entry1);
    const int result = hit0 | (hit1 ? 2 : 0);
    if (result == 3)
    {
        m_selectResult = (bool)entry1.isLess(entry0);
    }
    return result;
}
}   // namespace f4m_14154cee0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
