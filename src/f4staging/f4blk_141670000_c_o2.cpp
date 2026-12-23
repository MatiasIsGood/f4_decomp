// src/f4staging/f4blk_141670000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14167c180
namespace f4m_14167c180 {
class Allocator_14167c180b_14167c180 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct Inner_14167c180b_14167c180 {
    uint32_t* data;    
    uint32_t size;     
    uint32_t capacity;  
};

struct Item_14167c180b_14167c180 {
    Inner_14167c180b_14167c180 inner;  
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
};

extern uint8_t DAT_14382a4d0[];

void FUN_14167c180(Item_14167c180b_14167c180* items, uint32_t count)
{
    Allocator_14167c180b_14167c180* allocator = reinterpret_cast<Allocator_14167c180b_14167c180*>(DAT_14382a4d0);
    int index = (int)count - 1;
    while (index >= 0) {
        Inner_14167c180b_14167c180& item = items[index].inner;
        uint32_t capacity = item.capacity;
        item.size = 0;
        if ((int)capacity >= 0)
            allocator->unk20(item.data, (capacity & 0x3fffffff) * 4);
        item.data = 0;
        item.capacity = 0x80000000;
        --index;
    }
}
}   // namespace f4m_14167c180

// @f4 0x14167c200
namespace f4m_14167c200 {
// addr: 0x14005d530
// src: public symbol name, PC_PDB_2019 0x14005d530

class hkMemoryAllocator_14005d530 {
public:
    virtual void unk00();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* p, int numBytes);
};

struct hkContainerHeapAllocator_14005d530 {
    struct Allocator : public hkMemoryAllocator_14005d530 {
    };
    static hkMemoryAllocator_14005d530& getAllocator_14005d530();
};

extern hkContainerHeapAllocator_14005d530::Allocator DAT_14382a4d0;

inline hkMemoryAllocator_14005d530& hkContainerHeapAllocator_14005d530::getAllocator_14005d530()
{
    return DAT_14382a4d0;
}

struct hkArrayUint32_14005d530 {
    uint32_t* m_data;
    int m_size;
    int m_capacityAndFlags;

    inline ~hkArrayUint32_14005d530()
    {
        m_size = 0;
        if (m_capacityAndFlags >= 0)
            hkContainerHeapAllocator_14005d530::getAllocator_14005d530().bufFree(m_data, (m_capacityAndFlags & 0x3fffffff) * 4);
        m_data = 0;
        m_capacityAndFlags = 0x80000000;
    }
};

struct MinMaxLevel_14005d530 {
    hkArrayUint32_14005d530 m_minMaxData;
    uint16_t m_xRes;
    uint16_t m_zRes;
};

void FUN_14167c200(MinMaxLevel_14005d530* t, int n)
{
    for (int i = n - 1; i >= 0; --i)
        t[i].~MinMaxLevel_14005d530();
}
}   // namespace f4m_14167c200

// @f4 0x14167c5c0
namespace f4m_14167c5c0 {
// src: PC_PDB_2019 0x14167c5c0

class hkVector4f_14167c5c0 {
public:
    __m128 m_quad;
    hkVector4f_14167c5c0() {}
    hkVector4f_14167c5c0(const hkVector4f_14167c5c0& o) : m_quad(o.m_quad) {}
    hkVector4f_14167c5c0& operator=(const hkVector4f_14167c5c0& o) { m_quad = o.m_quad; return *this; }
};

class hkSimdFloat32_14167c5c0 {
public:
    __m128 m_real;
    hkSimdFloat32_14167c5c0() {}
    hkSimdFloat32_14167c5c0(const hkSimdFloat32_14167c5c0& o) : m_real(o.m_real) {}
    hkSimdFloat32_14167c5c0& operator=(const hkSimdFloat32_14167c5c0& o) { m_real = o.m_real; return *this; }
};

class hkMatrix3f_14167c5c0 {
public:
    hkVector4f_14167c5c0 m_col0;
    hkVector4f_14167c5c0 m_col1;
    hkVector4f_14167c5c0 m_col2;
};

class hkTransformf_14167c5c0 {
public:
    hkMatrix3f_14167c5c0 m_rotation;
    hkVector4f_14167c5c0 m_translation;

    void setInverse(const hkTransformf_14167c5c0& t) {
        __m128i z = _mm_setzero_si128();
        __m128i s = _mm_insert_epi16(z, 0x8000, 1);
        __m128 c0 = t.m_rotation.m_col0.m_quad;
        __m128 c1 = t.m_rotation.m_col1.m_quad;
        __m128 c2 = t.m_rotation.m_col2.m_quad;
        __m128 r2 = _mm_unpackhi_ps(c0, c1);
        __m128 r0 = _mm_unpacklo_ps(c0, c1);
        __m128 row2 = _mm_shuffle_ps(r2, c2, _MM_SHUFFLE(3, 2, 1, 0));
        m_rotation.m_col2.m_quad = row2;
        __m128 row0 = _mm_movelh_ps(r0, c2);
        __m128 row1 = _mm_shuffle_ps(_mm_movehl_ps(row0, r0), c2, _MM_SHUFFLE(3, 1, 1, 0));
        m_rotation.m_col0.m_quad = row0;
        m_rotation.m_col1.m_quad = row1;
        __m128 negT = _mm_xor_ps(_mm_castsi128_ps(_mm_shuffle_epi32(s, 0)), t.m_translation.m_quad);
        __m128 tx = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(0, 0, 0, 0));
        __m128 ty = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(1, 1, 1, 1));
        __m128 tz = _mm_shuffle_ps(negT, negT, _MM_SHUFFLE(2, 2, 2, 2));
        m_translation.m_quad = _mm_add_ps(_mm_add_ps(_mm_mul_ps(ty, row1), _mm_mul_ps(tx, row0)), _mm_mul_ps(tz, row2));
    }
};

struct hknpQueryFilterData_14167c5c0 {
    uint16_t m_materialId;
    uint16_t unk02;
    uint32_t m_collisionFilterInfo;
    uint64_t m_userData;
};

struct hknpCollisionQuery_14167c5c0 {
    void* m_filter;
    hknpQueryFilterData_14167c5c0 m_filterData;
    uint8_t m_levelOfDetail;
    uint8_t unk19[7];
};

class hknpShape_14167c5c0;
class hknpBody_14167c5c0;
class hknpTriangleShape_14167c5c0;

struct hknpClosestPointsQuery_14167c5c0 : public hknpCollisionQuery_14167c5c0 {
    const hknpShape_14167c5c0* m_shape;
    float m_maxDistance;
    uint32_t unk2c;
    const hknpBody_14167c5c0* m_body;
};

struct hknpShapeQueryInfo_14167c5c0 {
    uint8_t unk00[0x60];
};

struct hknpCollisionQueryContext_14167c5c0 {
    const void* m_dispatcher;
    const void* m_shapeTagCodec;
    hknpTriangleShape_14167c5c0* m_queryTriangle;
    hknpTriangleShape_14167c5c0* m_targetTriangle;
    uint32_t m_externallyAllocatedTriangles;
};

extern "C" hkSimdFloat32_14167c5c0 DAT_143828670;

class hknpCollisionQueryCollector {
public:
    virtual void vf00();
    int32_t m_hints;
    uint32_t unk0c;
    hkSimdFloat32_14167c5c0 m_earlyOutThreshold;

    hknpCollisionQueryCollector() {
        m_hints = 0;
        m_earlyOutThreshold = DAT_143828670;
    }
};

class hknpFlippedGetClosestPointsQueryCollector : public hknpCollisionQueryCollector {
public:
    virtual void vf00();
    hknpCollisionQueryCollector* m_childCollector;

    hknpFlippedGetClosestPointsQueryCollector(hknpCollisionQueryCollector* child)
        : m_childCollector(child)
    {
        m_hints = m_childCollector->m_hints;
        m_earlyOutThreshold = m_childCollector->m_earlyOutThreshold;
    }
};

extern "C" void FUN_14165fa00(
    hknpCollisionQueryContext_14167c5c0* queryContext,
    const hknpClosestPointsQuery_14167c5c0& query,
    const hknpShapeQueryInfo_14167c5c0& queryShapeInfo,
    const hknpShape_14167c5c0* targetShape,
    const hknpQueryFilterData_14167c5c0& targetShapeFilterData,
    const hknpShapeQueryInfo_14167c5c0& targetShapeInfo,
    const hkTransformf_14167c5c0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector);

template <typename T>
static inline void hkSwap_14167c5c0(T& a, T& b) {
    T t = a;
    a = b;
    b = t;
}

void FUN_14167c5c0(
    hknpCollisionQueryContext_14167c5c0* queryContext,
    const hknpClosestPointsQuery_14167c5c0& query,
    const hknpShapeQueryInfo_14167c5c0& queryShapeInfo,
    const hknpShape_14167c5c0* targetShape,
    const hknpQueryFilterData_14167c5c0& targetShapeFilterData,
    const hknpShapeQueryInfo_14167c5c0& targetShapeInfo,
    const hkTransformf_14167c5c0& targetToQuery,
    bool queryAndTargetSwapped,
    hknpCollisionQueryCollector* collector)
{
    hkTransformf_14167c5c0 queryToTarget;
    queryToTarget.setInverse(targetToQuery);

    hknpClosestPointsQuery_14167c5c0 flippedQuery(query);
    flippedQuery.m_shape = targetShape;
    flippedQuery.m_filterData.m_materialId = targetShapeFilterData.m_materialId;
    flippedQuery.m_filterData.m_collisionFilterInfo = targetShapeFilterData.m_collisionFilterInfo;
    flippedQuery.m_filterData.m_userData = targetShapeFilterData.m_userData;

    hknpFlippedGetClosestPointsQueryCollector flippedCollector(collector);

    hknpTriangleShape_14167c5c0* tmp = queryContext->m_queryTriangle;
    queryContext->m_queryTriangle = queryContext->m_targetTriangle;
    queryContext->m_targetTriangle = tmp;

    FUN_14165fa00(
        queryContext,
        flippedQuery,
        targetShapeInfo,
        query.m_shape,
        query.m_filterData,
        queryShapeInfo,
        queryToTarget,
        !queryAndTargetSwapped,
        &flippedCollector);

    hkSwap_14167c5c0(queryContext->m_queryTriangle, queryContext->m_targetTriangle);
}
}   // namespace f4m_14167c5c0

// @f4 0x14167c7b0
namespace f4m_14167c7b0 {
namespace hkcdDynamicTree {
template <class Index> struct CodecRaw {
    hkAabb m_aabb;
    Index m_parent, m_children[2];
    void getAabb(hkAabb &out) const { out = m_aabb; }
};
struct CodecRawUint : CodecRaw<unsigned> {};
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
    unsigned m_firstFree;
    hkResult reserveNodes(int);
    unsigned allocateNode() {
        if (!m_firstFree)
            reserveNodes(1);
        unsigned index = m_firstFree;
        m_firstFree = reinterpret_cast<const unsigned *>(&m_nodes[index])[0];
        return index;
    }
    Node *node(unsigned index) { return m_nodes.begin() + index; }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
    unsigned m_numLeaves, m_path, m_root;

  protected:
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint,
                                      const hkAabb &leafAabb) {
        if (insertionPoint) {
            unsigned branchIndex = allocateNode();
            CodecRawUint *newParent = node(branchIndex);
            CodecRawUint *sibling = node(insertionPoint);
            unsigned left;
            while ((left = sibling->m_children[0]) != 0) {
                MetricData metric;
                metric.m_center.setAdd(leafAabb.m_max, leafAabb.m_min);
                metric.m_extent.setSub(leafAabb.m_max, leafAabb.m_min);
                CodecRawUint *children[2] = {node(left), node(sibling->m_children[1])};
                sibling->m_aabb.includeAabb(leafAabb);
                sibling = children[metricSelect(metric, children[0], children[1])];
            }
            unsigned parent = static_cast<unsigned>(newParent - m_nodes.begin());
            if (sibling->m_parent) {
                unsigned side = node(sibling->m_parent)->m_children[1] ==
                                static_cast<unsigned>(sibling - m_nodes.begin());
                node(sibling->m_parent)->m_children[side] = parent;
            } else {
                m_root = parent;
            }
            newParent->m_parent = sibling->m_parent;
            newParent->m_children[0] = static_cast<unsigned>(sibling - m_nodes.begin());
            newParent->m_children[1] = leafIndex;
            sibling->m_parent = parent;
            node(leafIndex)->m_parent = parent;
            hkAabb mergedAabb = sibling->m_aabb;
            mergedAabb.includeAabb(leafAabb);
            newParent->m_aabb = mergedAabb;
        } else {
            m_root = leafIndex;
            node(leafIndex)->m_parent = 0;
        }
    }
    __forceinline void internalInsert(unsigned leafIndex, unsigned insertionPoint) {
        const hkAabb leafAabb = node(leafIndex)->m_aabb;
        internalInsert(leafIndex, insertionPoint, leafAabb);
    }

  public:
    template <class T> unsigned insert(const hkAabb &aabb, T data);
};
template <>
template <>
// src: PC_PDB_2019 0x14167c7b0
unsigned Tree<DynamicStorage32>::insert<int>(const hkAabb &aabb, int data) {
    unsigned leaf = allocateNode();
    CodecRawUint *added = node(leaf);
    added->m_children[0] = 0;
    added->m_children[1] = data;
    added->m_aabb = aabb;
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14167c7b0

// @f4 0x14167cad0
namespace f4m_14167cad0 {
// src: Havok (hkBool32: zero = false, anything else = true)
typedef unsigned int hkBool32;

// src: Havok (hkSimdReal, SSE)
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
struct Aabb14167cad0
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
        __forceinline void getAabb(Aabb14167cad0& aabb) const { aabb = m_aabb; }

        Aabb14167cad0 m_aabb;    // 00
        T m_parent;              // 20
        T m_children[2];         // 28
    };

    // src: PC_PDB_2019 (hkcdDynamicTree::CodecRawUint)
    struct CodecRawUint : CodecRaw<unsigned int>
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

// src: PC_PDB_2019 0x14167cad0
// Picks the child whose box (grown by the query extent, weighted by its squared distance from the query centre)
// costs more: 1 for x, 0 for y.
template <class CODEC>
int hkcdDynamicTree::AnisotropicMetric::metricSelect(const MetricData& metricData, const CODEC* __restrict x, const CODEC* __restrict y) const
{
    Aabb14167cad0 xAabb; x->getAabb(xAabb);
    Aabb14167cad0 yAabb; y->getAabb(yAabb);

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

template int hkcdDynamicTree::AnisotropicMetric::metricSelect<hkcdDynamicTree::CodecRawUint>(const MetricData& metricData, const hkcdDynamicTree::CodecRawUint* __restrict x, const hkcdDynamicTree::CodecRawUint* __restrict y) const;
}   // namespace f4m_14167cad0
