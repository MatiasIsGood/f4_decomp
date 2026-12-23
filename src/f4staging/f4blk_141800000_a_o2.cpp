// src/f4staging/f4blk_141800000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14180a0a0
namespace f4m_14180a0a0 {
// src: PC_PDB_2019 0x14180a0a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

struct CellLike_14180a0a0
{
	hkArray<int, hkContainerHeapAllocator> m_items;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14180a0a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<CellLike_14180a0a0>(CellLike_14180a0a0* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14180a0a0

// @f4 0x14180a120
namespace f4m_14180a120 {
class Object_14180a120 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14180a120 {
    void* data;             
    uint32_t size;          
    uint32_t capacity;      
};

extern uint8_t DAT_14382a4d0[];

static inline Object_14180a120* GlobalAllocator_14180a120()
{
    return reinterpret_cast<Object_14180a120*>(DAT_14382a4d0);
}

void FUN_14180a120(ItemList_14180a120* lists, uint32_t count)
{
    for (int index = (int)count - 1; index >= 0; --index) {
        ItemList_14180a120& list = lists[index];
        uint32_t capacity = list.capacity;
        list.size = 0;
        if ((int)capacity >= 0)
            GlobalAllocator_14180a120()->unk20(list.data, (capacity & 0x3fffffff) * 16);
        list.data = 0;
        list.capacity = 0x80000000;
    }
}
}   // namespace f4m_14180a120

// @f4 0x14180a1a0
namespace f4m_14180a1a0 {
// src: PC_PDB_2019 0x14180a1a0
class hkContainerHeapAllocator
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Free(void* p, int numBytes);
};

extern hkContainerHeapAllocator DAT_14382a4d0;

struct BuildEdge_14180a1a0
{
	char m_pad[12];
};

template <typename T, typename A>
class hkArray
{
public:
	T* m_data;
	int m_size;
	int m_capacityAndFlags;

	~hkArray()
	{
		m_size = 0;
		if (m_capacityAndFlags >= 0)
		{
			hkContainerHeapAllocator& alloc = DAT_14382a4d0;
			alloc.Free(m_data, (m_capacityAndFlags & 0x3FFFFFFF) * sizeof(T));
		}
		m_data = 0;
		m_capacityAndFlags = 0x80000000;
	}
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

// src: PC_PDB_2019 0x14180a1a0
template <typename T>
void hkArrayUtil::destruct(T* p, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		p[i].~T();
}

template void hkArrayUtil::destruct<hkArray<BuildEdge_14180a1a0, hkContainerHeapAllocator> >(
	hkArray<BuildEdge_14180a1a0, hkContainerHeapAllocator>* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace f4m_14180a1a0

// @f4 0x14180a270
namespace f4m_14180a270 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14180a270)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_14180a270 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_14180a270* self, int size);

void* FUN_14180a270(int n, const char*) {
    StackAlloc_14180a270* s = reinterpret_cast<StackAlloc_14180a270*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_14180a270

// @f4 0x14180a2d0
namespace f4m_14180a2d0 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x14180a2d0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_14180a2d0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_14180a2d0* self, void* ptr, int size);

void FUN_14180a2d0(void* ptr, int n) {
    int sz = (n * 8 + 0x7f) & ~0x7f;
    StackAlloc_14180a2d0* s = reinterpret_cast<StackAlloc_14180a2d0*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_14180a2d0

// @f4 0x14180a340
namespace f4m_14180a340 {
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
// src: PC_PDB_2019 0x14180a340
unsigned Tree<DynamicStorage32>::insert<unsigned>(const hkAabb &aabb, unsigned data) {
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
}   // namespace f4m_14180a340

// @f4 0x14180aa60
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14180aa60 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f& point, const hkVector4f& lineStart, const hkVector4f& lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta, origin;
    delta.setSub(lineStart, lineEnd);
    origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f& projection = origin;
    projection.subMul(delta, fraction);
    hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f onLine;
        onLine.setAdd(point, projection);
        projectionOut->setXYZ_W(onLine, fraction);
    }
    return distanceSq;
}

class hkGeometry : public hkReferencedObject {
public:
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Triangle { char m_topology[64]; hkUlong m_index; };
    struct Edge { const Triangle* m_triangle; int m_index; };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
    struct CodecRawUint { hkAabb m_aabb; unsigned m_parent; unsigned m_children[2]; };
    template<class Storage> struct Tree {
        struct NodeContext { hkAabb m_aabb; const CodecRawUint* m_node; unsigned m_index; };
        template<class Query> void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}
namespace hkGeometryProcessingInternals {
    struct TJunctionsQuery {
        bool m_found;
        hkSimdFloat32 m_distanceSq;
        hkGeometry& m_geometry;
        hkgpIndexedMeshDefinitions::Edge m_edge;
        int m_verticesIndex[3];
        hkVector4f m_verticesPosition[3];
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf);
    };
}
__forceinline bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
{
    if (m_found) return false;
    const int vertex = leaf.m_node->m_children[1];
    if (vertex == m_verticesIndex[0] || vertex == m_verticesIndex[1] ||
        vertex == m_verticesIndex[2]) {
        return true;
    }
    const hkVector4f p = m_geometry.m_vertices[vertex];
    hkVector4f closest;
    const hkSimdFloat32 distanceSq = hkcdPointSegmentDistanceSquared(p, m_verticesPosition[0], m_verticesPosition[1], &closest);
    if (distanceSq.isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[0]).isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[1]).isGreater(m_distanceSq)) {
        return true;
    }
    hkGeometry::Triangle& added = m_geometry.m_triangles.expandOne();
    hkGeometry::Triangle& original = m_geometry.m_triangles[int(m_edge.m_triangle->m_index)];
    added = original;
    added.m_a = m_verticesIndex[1];
    added.m_b = m_verticesIndex[2];
    added.m_c = vertex;
    original.m_a = m_verticesIndex[2];
    original.m_b = m_verticesIndex[0];
    original.m_c = vertex;
    m_found = true;
    return false;
}
namespace hkcdTreeQueriesStacks {
    template<int Capacity, class Slot> struct Dynamic;
}
template<template<int,class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class Q> struct AabbOverlapsWithEarlyExitWrapper {
        Q& m_query;
        unsigned m_continue;
        hkAabb m_aabb;
        template<class Context> void processLeaf(const Context& leaf);
    };
    template<class Queries, int Mode> struct UnaryTrampoline {
        template<class Tree, class Stack, class Query> static void processLeaf(
            const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context);
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> TreeQueries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
typedef hkGeometryProcessingInternals::TJunctionsQuery JunctionQuery;
typedef TreeQueries::AabbOverlapsWithEarlyExitWrapper<JunctionQuery> QueryWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64,unsigned> TreeStack;

// src: PC_PDB_2019 0x14180aa60
template<> template<>
void DynamicTree::processLeaf<QueryWrapper>(QueryWrapper& q, const NodeContext& leaf) const
{
    q.m_continue = q.m_continue && q.m_query.processLeaf(leaf);
}
}   // namespace f4m_14180aa60
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14180acf0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14180acf0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatTwo DAT_142db9e90

inline hkSimdFloat32 hkcdPointSegmentDistanceSquared(const hkVector4f& point, const hkVector4f& lineStart, const hkVector4f& lineEnd, hkVector4f* projectionOut)
{
    hkVector4f delta, origin;
    delta.setSub(lineStart, lineEnd);
    origin.setSub(lineStart, point);
    hkSimdFloat32 fraction = delta.dot<3>(origin) / delta.lengthSquared<3>();
    fraction.setClampedZeroOne(fraction);
    hkVector4f& projection = origin;
    projection.subMul(delta, fraction);
    hkSimdFloat32 distanceSq = projection.lengthSquared<3>();
    if (projectionOut) {
        hkVector4f onLine;
        onLine.setAdd(point, projection);
        projectionOut->setXYZ_W(onLine, fraction);
    }
    return distanceSq;
}

class hkGeometry : public hkReferencedObject {
public:
    struct Triangle { int m_a, m_b, m_c, m_material; };
    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};
namespace hkgpIndexedMeshDefinitions {
    struct Triangle { char m_topology[64]; hkUlong m_index; };
    struct Edge { const Triangle* m_triangle; int m_index; };
}
namespace hkcdDynamicTree {
    struct DynamicStorage32;
    struct CodecRawUint { hkAabb m_aabb; unsigned m_parent; unsigned m_children[2]; };
    template<class Storage> struct Tree {
        struct NodeContext { hkAabb m_aabb; const CodecRawUint* m_node; unsigned m_index; };
        template<class Query> void processLeaf(Query& q, const NodeContext& leaf) const;
    };
}
namespace hkGeometryProcessingInternals {
    struct TJunctionsQuery {
        bool m_found;
        hkSimdFloat32 m_distanceSq;
        hkGeometry& m_geometry;
        hkgpIndexedMeshDefinitions::Edge m_edge;
        int m_verticesIndex[3];
        hkVector4f m_verticesPosition[3];
        bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf);
    };
}
__forceinline bool hkGeometryProcessingInternals::TJunctionsQuery::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf)
{
    if (m_found) return false;
    const int vertex = leaf.m_node->m_children[1];
    if (vertex == m_verticesIndex[0] || vertex == m_verticesIndex[1] ||
        vertex == m_verticesIndex[2]) {
        return true;
    }
    const hkVector4f p = m_geometry.m_vertices[vertex];
    hkVector4f closest;
    const hkSimdFloat32 distanceSq = hkcdPointSegmentDistanceSquared(p, m_verticesPosition[0], m_verticesPosition[1], &closest);
    if (distanceSq.isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[0]).isGreater(m_distanceSq) ||
        !closest.distanceToSquared(m_verticesPosition[1]).isGreater(m_distanceSq)) {
        return true;
    }
    hkGeometry::Triangle& added = m_geometry.m_triangles.expandOne();
    hkGeometry::Triangle& original = m_geometry.m_triangles[int(m_edge.m_triangle->m_index)];
    added = original;
    added.m_a = m_verticesIndex[1];
    added.m_b = m_verticesIndex[2];
    added.m_c = vertex;
    original.m_a = m_verticesIndex[2];
    original.m_b = m_verticesIndex[0];
    original.m_c = vertex;
    m_found = true;
    return false;
}
namespace hkcdTreeQueriesStacks {
    template<int Capacity, class Slot> struct Dynamic;
}
template<template<int,class> class StackType, int Capacity, int Flags>
struct hkcdTreeQueries {
    template<class Q> struct AabbOverlapsWithEarlyExitWrapper {
        Q& m_query;
        unsigned m_continue;
        hkAabb m_aabb;
        template<class Context> __forceinline void processLeaf(const Context& leaf) {
            m_continue = m_continue && m_query.processLeaf(leaf);
        }
    };
    template<class Queries, int Mode> struct UnaryTrampoline {
        template<class Tree, class Stack, class Query> static void processLeaf(
            const Tree& tree, Stack& stack, Query& query, const typename Tree::NodeContext& context) {
            query.processLeaf(context);
        }
    };
};
typedef hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0> TreeQueries;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32> DynamicTree;
typedef hkGeometryProcessingInternals::TJunctionsQuery JunctionQuery;
typedef TreeQueries::AabbOverlapsWithEarlyExitWrapper<JunctionQuery> QueryWrapper;
typedef hkcdTreeQueriesStacks::Dynamic<64,unsigned> TreeStack;

// src: PC_PDB_2019 0x14180acf0
template void TreeQueries::UnaryTrampoline<TreeQueries,0>::processLeaf<DynamicTree,TreeStack,QueryWrapper>(const DynamicTree&, TreeStack&, QueryWrapper&, const DynamicTree::NodeContext&);
}   // namespace f4m_14180acf0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")

// @f4 0x14180af80
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace f4m_14180af80 {
#define hkSse_floatTwo DAT_142db9e90
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants
#undef hkSse_floatTwo

struct hkGeometry : hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    char m_connectivity[0x40];
    int m_index;
};

struct Edge
{
    Triangle* m_triangle;
    int m_index;
};
}

namespace hkcdDynamicTree
{
struct DynamicStorage32
{
    struct Node
    {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        hkUint32 m_parent;
        hkUint32 m_links;
        int m_data;
    };
};

template <typename Storage>
struct Tree
{
    struct NodeContext
    {
        hkVector4f m_aabbMin;
        hkVector4f m_aabbMax;
        const typename Storage::Node* m_node;
    };
};
}

namespace hkGeometryProcessingInternals
{
static __forceinline hkSimdFloat32 clampEdgeFraction(hkSimdFloat32Parameter fraction)
{
    const __m128 one = hkSimdFloat32::getConstant<HK_QUADREAL_1>().m_real;
    const __m128 raw = fraction.m_real;
    const __m128 mask = _mm_cmplt_ps(raw, one);
    const __m128 cap = _mm_andnot_ps(mask, one);
    const __m128 interior = _mm_and_ps(mask, raw);
    const __m128 clamped = _mm_or_ps(interior, cap);
    const __m128 zero = _mm_setzero_ps();
    return hkSimdFloat32::convert(_mm_max_ps(zero, clamped));
}

static __forceinline hkSimdFloat32 sumSquaredComponents(hkVector4fParameter value)
{
    const __m128 squares = _mm_mul_ps(value.m_quad, value.m_quad);
    const __m128 xSquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(0, 0, 0, 0));
    const __m128 ySquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(1, 1, 1, 1));
    const __m128 zSquared = _mm_shuffle_ps(squares, squares, _MM_SHUFFLE(2, 2, 2, 2));
    return hkSimdFloat32::convert(_mm_add_ps(_mm_add_ps(ySquared, xSquared), zSquared));
}

struct EdgeProjection
{
    hkSimdFloat32 m_distanceSquared;
    hkVector4f m_closest;
};

static __forceinline EdgeProjection projectOntoEdge(hkVector4fParameter start, hkVector4fParameter end, hkVector4fParameter vertex)
{
    EdgeProjection result;
    hkVector4f segment;
    segment.setSub(start, end);
    hkVector4f offset;
    offset.setSub(start, vertex);

    hkSimdFloat32 projection;
    projection.setDiv(offset.dot<3>(segment), sumSquaredComponents(segment));
    const hkSimdFloat32 fraction = clampEdgeFraction(projection);
    offset.subMul(fraction, segment);
    hkVector4f squaredOffset;
    squaredOffset.setMul(offset, offset);
    result.m_closest.setAdd(offset, vertex);
    result.m_distanceSquared = squaredOffset.horizontalAdd<3>();
    result.m_closest.setXYZ_W(result.m_closest, fraction);
    return result;
}

struct TJunctionsQuery
{
    bool m_found;
    hkSimdFloat32 m_toleranceSquared;
    hkGeometry& m_geometry;
    hkgpIndexedMeshDefinitions::Edge m_edge;
    int m_vertexIndices[3];
    hkVector4f m_vertices[3];

    __forceinline bool processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& context)
    {
        if (m_found) {
            return false;
        }

        const int vertexIndex = context.m_node->m_data;
        if (vertexIndex == m_vertexIndices[0] || vertexIndex == m_vertexIndices[1] ||
            vertexIndex == m_vertexIndices[2]) {
            return true;
        }

        const hkVector4f start = m_vertices[0];
        const hkVector4f& end = m_vertices[1];
        const hkVector4f vertex = m_geometry.m_vertices[vertexIndex];
        const EdgeProjection projection = projectOntoEdge(start, end, vertex);
        const hkVector4f& closest = projection.m_closest;
        const hkSimdFloat32& distanceSquared = projection.m_distanceSquared;

        const hkSimdFloat32 toleranceSquared = m_toleranceSquared;
        if (distanceSquared.isGreater(toleranceSquared) ||
            closest.distanceToSquared(start).isLessEqual(toleranceSquared) ||
            closest.distanceToSquared(end).isLessEqual(toleranceSquared)) {
            return true;
        }

        hkGeometry::Triangle& second = m_geometry.m_triangles.expandOne();
        hkGeometry::Triangle& first = m_geometry.m_triangles[m_edge.m_triangle->m_index];
        second = first;
        second.m_a = m_vertexIndices[1];
        second.m_b = m_vertexIndices[2];
        second.m_c = vertexIndex;
        first.m_a = m_vertexIndices[2];
        first.m_b = m_vertexIndices[0];
        first.m_c = vertexIndex;
        m_found = true;
        return false;
    }
};
}

namespace hkcdTreeQueriesStacks
{
template <int Capacity, typename Key>
struct Dynamic;
}

template <template <int, typename> class Stack, int Capacity, int Options>
struct hkcdTreeQueries
{
    template <typename Query>
    struct AabbOverlapsWithEarlyExitWrapper
    {
        Query& m_query;
        hkBool32 m_continue;

        template <typename Context>
        void processLeaf(const Context& context);
    };
};

typedef hkGeometryProcessingInternals::TJunctionsQuery TJunctionsQuery;
typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext NodeContext;

// src: PC_PDB_2019 0x14180af80
template <>
template <>
template <>
void hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic, 64, 0>::AabbOverlapsWithEarlyExitWrapper<TJunctionsQuery>::
    processLeaf<NodeContext>(const NodeContext& context)
{
    m_continue = m_continue && m_query.processLeaf(context);
}
}   // namespace f4m_14180af80
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
