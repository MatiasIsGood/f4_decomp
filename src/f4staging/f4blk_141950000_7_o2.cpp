// src/f4staging/f4blk_141950000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1419575d0
namespace f4m_1419575d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1419575d0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1419575d0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1419575d0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot_1419575d0;

struct DynamicStack_1419575d0 {
    Slot_1419575d0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1419575d0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1419575d0(int32_t cap);
    __forceinline ~DynamicStack_1419575d0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1419575d0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1419575d0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1419575d0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1419575d0(hkLifoAllocator_1419575d0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1419575d0(hkLifoAllocator_1419575d0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1419575d0::DynamicStack_1419575d0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1419575d0* alloc = (hkLifoAllocator_1419575d0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1419575d0) + 0x7f) & ~0x7f;
    Slot_1419575d0* p = (Slot_1419575d0*)FastBlockAlloc_1419575d0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1419575d0::~DynamicStack_1419575d0() {
    Slot_1419575d0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1419575d0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1419575d0* alloc = (hkLifoAllocator_1419575d0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1419575d0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1419575d0));
    }
}

struct hkAabb_1419575d0 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_1419575d0 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_1419575d0 aabb;
};

extern "C" void FUN_14195ec70(const void* tree, DynamicStack_1419575d0& stack, AabbEarlyExitWrap_1419575d0& wrap);

// src: PC_PDB_2019 0x1419575d0
void aabbOverlapsWithEarlyExit_1419575d0(const void* tree, const hkAabb_1419575d0& aabb, void* query) {
    AabbEarlyExitWrap_1419575d0 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_1419575d0 stack(64);
    FUN_14195ec70(tree, stack, wrap);
}
}   // namespace f4m_1419575d0

// @f4 0x141957720
namespace f4m_141957720 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141957720 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141957720 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141957720*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot_141957720;

struct DynamicStack_141957720 {
    Slot_141957720* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141957720* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141957720(int32_t cap);
    __forceinline ~DynamicStack_141957720();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141957720 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141957720* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141957720* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141957720(hkLifoAllocator_141957720* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141957720(hkLifoAllocator_141957720* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141957720::DynamicStack_141957720(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141957720* alloc = (hkLifoAllocator_141957720*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141957720) + 0x7f) & ~0x7f;
    Slot_141957720* p = (Slot_141957720*)FastBlockAlloc_141957720(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141957720::~DynamicStack_141957720() {
    Slot_141957720* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141957720) + 0x7f) & ~0x7f;
    hkLifoAllocator_141957720* alloc = (hkLifoAllocator_141957720*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141957720(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141957720));
    }
}

struct hkAabb_141957720 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141957720 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141957720 aabb;
};

extern "C" void FUN_14195efc0(const void* tree, DynamicStack_141957720& stack, AabbEarlyExitWrap_141957720& wrap);

// src: PC_PDB_2019 0x141957720
void aabbOverlapsWithEarlyExit_141957720(const void* tree, const hkAabb_141957720& aabb, void* query) {
    AabbEarlyExitWrap_141957720 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141957720 stack(64);
    FUN_14195efc0(tree, stack, wrap);
}
}   // namespace f4m_141957720

// @f4 0x141957870
namespace f4m_141957870 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141957870 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141957870 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141957870*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint64_t Slot_141957870;

struct DynamicStack_141957870 {
    Slot_141957870* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141957870* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141957870(int32_t cap);
    __forceinline ~DynamicStack_141957870();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141957870 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141957870* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141957870* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141957870(hkLifoAllocator_141957870* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141957870(hkLifoAllocator_141957870* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141957870::DynamicStack_141957870(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141957870* alloc = (hkLifoAllocator_141957870*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141957870) + 0x7f) & ~0x7f;
    Slot_141957870* p = (Slot_141957870*)FastBlockAlloc_141957870(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141957870::~DynamicStack_141957870() {
    Slot_141957870* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141957870) + 0x7f) & ~0x7f;
    hkLifoAllocator_141957870* alloc = (hkLifoAllocator_141957870*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141957870(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141957870));
    }
}

struct hkAabb_141957870 {
    __m128 min;
    __m128 max;
};

struct AabbEarlyExitWrap_141957870 {
    void* query;
    int32_t earlyExit;
    uint32_t unk0c;
    hkAabb_141957870 aabb;
};

extern "C" void FUN_14195f1b0(const void* tree, DynamicStack_141957870& stack, AabbEarlyExitWrap_141957870& wrap);

// src: PC_PDB_2019 0x141957870
void aabbOverlapsWithEarlyExit_141957870(const void* tree, const hkAabb_141957870& aabb, void* query) {
    AabbEarlyExitWrap_141957870 wrap;
    wrap.query = query;
    wrap.earlyExit = 1;
    wrap.aabb = aabb;
    DynamicStack_141957870 stack(64);
    FUN_14195f1b0(tree, stack, wrap);
}
}   // namespace f4m_141957870

// @f4 0x141957b10
namespace f4m_141957b10 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint8_t DAT_142de1300[];
extern uint32_t DAT_145b02960;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void FUN_1419ee590(uint64_t, uint64_t);

void FUN_141957b10(uint64_t argument1,uint64_t *argument2,uint32_t argument3)
{
  int64_t value1;
  uint64_t *value2;

  value1 = (int64_t)TlsGetValue((uint32_t)(DAT_145b02960));
  value2 = (uint64_t *)
           ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value2 != (uint64_t *)0x0) {
    *(uint32_t *)(value2 + 1) = 0xffffffff;
    *(uint32_t *)((int64_t)value2 + 0xc) = argument3;
    *(uint32_t *)(value2 + 3) = 0;
    *(uint32_t *)((int64_t)value2 + 0x1c) = 0x80000008;
    value2[2] = (uint64_t)(value2 + 4);
    *value2 = reinterpret_cast<uint64_t>(DAT_142de1300);
    value2[8] = *argument2;
  }
  FUN_1419ee590((uint64_t)(argument1), (uint64_t)(value2));
  return;
}
}   // namespace f4m_141957b10

// @f4 0x141957ba0
namespace f4m_141957ba0 {
// hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy&) const
// src: PC_PDB_2019 0x141957ba0 (function and parameter names)
// src: PDB 1.10.155 (hkgpMeshBase::Edge, Vertex, Triangle and hkgpMesh::CollapseEdgePolicy: members and layouts; reduced stand-ins, no header of hkgpMesh ships)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/Topology/hkgpTopology.h, hkgpTopology.inl (hkgpTopology, Edge, applyFan)
// src: Havok 2013.2.0 SDK, Common/Internal/GeometryProcessing/AbstractMesh/hkgpAbstractMesh.h (hkgpAbstractMeshDefinitions)
// src: Havok 2014.1.0 SDK, the same files (every line used here reads the same in both SDKs)

class hkgpTopology
{
public:
    static __forceinline hkUlong uid2ulong(void* t, hkUint32 i) { return (*(const hkUlong*)&t) + (hkUlong)i; }
    template <typename T>
    static __forceinline void ulong2uid(hkUlong uid, T*& t, hkUint32& i)
    {
        i = (hkUint32)(uid & 3);
        uid = hkClearBits(uid, 3);
        t = *(T**)&uid;
    }

    typedef hkUlong Uid;

    static __forceinline Uid packUid(void* t, hkUint32 i) { return uid2ulong(t, i); }
    template <typename T>
    static __forceinline void unpackUid(Uid uid, T*& t, hkUint32& i) { ulong2uid(uid, t, i); }

    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEX_MEMBER = VERTEX*>
    struct Edge
    {
    public:
        typedef VERTEX tVertex;
        typedef VERTEX_MEMBER tMVertex;
        typedef TRIANGLE tTriangle;

    protected:
        static __forceinline unsigned ip1mod3(unsigned i) { return ((0x09 >> (i << 1)) & 3); }
        static __forceinline unsigned ip2mod3(unsigned i) { return ((0x12 >> (i << 1)) & 3); }

    public:
        __forceinline Edge() {}
        __forceinline Edge(tTriangle* t, unsigned i) : m_triangle(t), m_index(i) {}
        __forceinline Edge(const Uid& id) { unpackUid(id, m_triangle, m_index); }

        __forceinline EDGE next() const { return (EDGE(m_triangle, ip1mod3(m_index))); }
        __forceinline EDGE prev() const { return (EDGE(m_triangle, ip2mod3(m_index))); }
        __forceinline EDGE link() const { return (EDGE(m_triangle->link(m_index))); }
        __forceinline EDGE turnCcw() const { return (link().next()); }
        __forceinline EDGE turnCw() const { return (prev().link()); }
        __forceinline TRIANGLE* triangle() const { return (m_triangle); }
        __forceinline int index() const { return ((int)m_index); }
        __forceinline tMVertex& start() const { return (m_triangle->vertex(m_index)); }
        __forceinline tMVertex& end() const { return (m_triangle->vertex(ip1mod3(m_index))); }
        __forceinline tMVertex& apex() const { return (m_triangle->vertex(ip2mod3(m_index))); }
        __forceinline bool isValid() const { return (triangle() != 0); }
        __forceinline Uid uid() const { return packUid(m_triangle, m_index); }
        __forceinline EDGE self() const { return (EDGE(m_triangle, m_index)); }
        __forceinline bool operator==(const EDGE& e) const { return (uid() == e.uid()); }
        __forceinline bool operator!=(const EDGE& e) const { return (uid() != e.uid()); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;

    protected:
        tTriangle* m_triangle;
        hkUint32 m_index;
    };
};

struct hkgpAbstractMeshDefinitions
{
    typedef hkgpTopology::Uid Uid;

    template <typename T, typename BASE>
    struct List
    {
        struct Item : public BASE
        {
            __forceinline T* next() const { return (m_next); }
            __forceinline T* prev() const { return (m_prev); }

        private:
            T* m_next;
            T* m_prev;
        };
    };

    template <typename VERTEX, typename BASE>
    struct Vertex : public List<VERTEX, BASE>::Item
    {
        typedef typename List<VERTEX, BASE>::Item tBase;
    };

    template <typename TRIANGLE, typename BASE, typename VERTEX>
    struct Triangle : public List<TRIANGLE, BASE>::Item
    {
        typedef typename List<TRIANGLE, BASE>::Item tBase;

        __forceinline VERTEX vertex(int i) const { return (m_vertices[i]); }
        __forceinline VERTEX& vertex(int i) { return (m_vertices[i]); }
        __forceinline Uid link(int i) const { return (m_links[i]); }
        __forceinline Uid& link(int i) { return (m_links[i]); }

    private:
        VERTEX m_vertices[3];
        Uid m_links[3];
    };};

struct hkgpMeshBase
{
    struct Vertex
    {
    };

    struct Triangle;
    struct Edge;

    struct EmptyBase
    {
    };

    struct Triangle : public hkgpAbstractMeshDefinitions::Triangle<Triangle, EmptyBase, Vertex*>
    {
    };

    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, unsigned i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
        Edge(const hkgpTopology::Uid& id) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(id) {}
    };
};

class hkgpMesh
{
public:
    bool updatePlane(hkgpMeshBase::Triangle* t);

    struct CollapseEdgePolicy
    {
        bool operator()(const hkgpMeshBase::Edge& e)
        {
            e.start() = m_vertex;
            if (m_updatePlanes)
            {
                m_mesh->updatePlane(e.triangle());
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkgpMeshBase::Vertex* m_vertex;
        bool m_updatePlanes;
    };
};

// The SDK's applyFan, the library-template body, for this instance.
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::CollapseEdgePolicy>(hkgpMesh::CollapseEdgePolicy& fnc) const
{
    hkgpMeshBase::Edge base(self());
    hkgpMeshBase::Edge curr(base);
    do
    {
        if (fnc(curr))
            curr = curr.turnCw();
        else
            return false;
    } while (curr.isValid() && (curr != base));
    if (!curr.isValid())
    {
        curr = base.turnCcw();
        while (curr.isValid())
        {
            if (fnc(curr))
                curr = curr.turnCcw();
            else
                return false;
        }
    }
    return true;
}
}   // namespace f4m_141957ba0

// @f4 0x141957d00
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_141957d00 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0

extern const hkSimdFloat32 DAT_143828680; // Float epsilon, broadcast to all lanes.

struct hkgpMeshBase
{
    struct Vertex;

    struct Triangle
    {
        Triangle* m_next;
        Triangle* m_previous;
        Vertex* m_vertices[3];
        hkUlong m_links[3]; // Adjacent triangle pointer plus its two-bit edge index.
    };

    struct Edge;
};

struct hkgpMeshBase::Vertex
{
    Vertex* m_next;
    Vertex* m_previous;
    char m_attributes[0x10];
    hkVector4f m_position;
};

namespace hkgpTopology
{
template <class Derived, class Vertex, class Triangle, class VertexHandle>
struct Edge
{
    typedef Derived MeshEdge;

    Edge(Triangle* triangle, int index) : m_triangle(triangle), m_index(index) {}
    explicit Edge(hkUlong link)
    {
        m_index = int(link) & 3;
        m_triangle = linkedTriangle(link);
    }

    // Two bits per edge store the next and previous indices in a triangle.
    static int nextIndex(int index) { return (9 >> (index * 2)) & 3; }
    static int previousIndex(int index) { return (0x12 >> (index * 2)) & 3; }
    static Triangle* linkedTriangle(hkUlong link) { return reinterpret_cast<Triangle*>(link & ~hkUlong(3)); }

    VertexHandle start() const { return m_triangle->m_vertices[m_index]; }
    bool isValid() const { return m_triangle != 0; }
    hkUlong key() const { return hkUint32(m_index) + reinterpret_cast<hkUlong>(m_triangle); }

    MeshEdge previous() const { return MeshEdge(m_triangle, previousIndex(m_index)); }
    MeshEdge inverse() const { return MeshEdge(m_triangle->m_links[m_index]); }
    MeshEdge nextAroundStart() const { return previous().inverse(); }

    MeshEdge previousAroundStart() const
    {
        MeshEdge opposite = inverse();
        opposite.m_index = nextIndex(opposite.m_index);
        return opposite;
    }

    template <class Operation>
    bool applyFan(Operation& operation) const;

    Triangle* m_triangle;
    int m_index;
};
}

struct hkgpMeshBase::Edge : hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*>
{
    typedef hkgpTopology::Edge<hkgpMeshBase::Edge, Vertex, Triangle, Vertex*> Base;

    Edge(Triangle* triangle, int index) : Base(triangle, index) {}
    explicit Edge(hkUlong link) : Base(link) {}
};

class hkgpMesh
{
public:
    bool setPlane(const hkgpMeshBase::Triangle* triangle, hkVector4f& plane, bool normalize);

    struct CollapseMetric
    {
        __forceinline bool operator()(const hkgpMeshBase::Edge& edge)
        {
            hkgpMeshBase::Triangle* triangle = edge.m_triangle;
            hkVector4f sideA, sideB, normal;
            {
                sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
                sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
                normal.setCross(sideA, sideB);
                hkSimdFloat32 oldArea;
                oldArea = normal.length<3>();
                m_oldArea.add(oldArea);
            }
            hkVector4f oldPlane;
            m_mesh->setPlane(triangle, oldPlane, true);

            // Measure the proposed collapse without leaving the vertex moved.
            const hkVector4f oldPosition = edge.start()->m_position;
            edge.start()->m_position = m_position;
            sideA.setSub(triangle->m_vertices[1]->m_position, triangle->m_vertices[0]->m_position);
            sideB.setSub(triangle->m_vertices[2]->m_position, triangle->m_vertices[0]->m_position);
            normal.setCross(sideA, sideB);
            hkSimdFloat32 newArea;
            newArea = normal.length<3>();
            hkVector4f newPlane;
            m_mesh->setPlane(triangle, newPlane, true);
            edge.start()->m_position = oldPosition;

            if (newArea.isGreater(DAT_143828680))
            {
                m_minNormalDot.setMin(m_minNormalDot, oldPlane.dot<3>(newPlane));
                m_newArea.add(newArea);
            }
            return true;
        }

        hkgpMesh* m_mesh;
        hkVector4f m_position;
        hkSimdFloat32 m_minNormalDot;
        hkSimdFloat32 m_oldArea;
        hkSimdFloat32 m_newArea;
    };
};

// src: shared symbol map 0x141957d00
template <class Derived, class Vertex, class Triangle, class VertexHandle>
template <class Operation>
bool hkgpTopology::Edge<Derived, Vertex, Triangle, VertexHandle>::applyFan(Operation& operation) const
{
    const MeshEdge first(m_triangle, m_index);
    MeshEdge edge = first;
    do
    {
        if (!operation(edge))
            return false;
        edge = edge.nextAroundStart();
    } while (edge.isValid() && edge.key() != first.key());

    if (edge.isValid())
        return true;

    // At an open boundary, visit the rest of the fan in the other direction.
    for (edge = first.previousAroundStart(); edge.isValid(); edge = edge.previousAroundStart())
    {
        if (!operation(edge))
            return false;
    }
    return true;
}

template bool hkgpMeshBase::Edge::Base::applyFan<hkgpMesh::CollapseMetric>(hkgpMesh::CollapseMetric&) const;
}   // namespace f4m_141957d00
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")
