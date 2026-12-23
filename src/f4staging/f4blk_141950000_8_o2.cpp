// src/f4staging/f4blk_141950000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x141958150
namespace f4m_141958150 {
namespace hkgpTopology
{
    template <typename EDGE, typename VERTEX, typename TRIANGLE, typename VERTEXREF>
    struct Edge
    {
        TRIANGLE* m_triangle;
        int m_index;

        Edge() {}
        Edge(TRIANGLE* t, int i) : m_triangle(t), m_index(i) {}

        static int next(int i) { return (9 >> (i << 1)) & 3; }
        static int prev(int i) { return (18 >> (i << 1)) & 3; }

        hkUlong uid() const { return (hkUlong)m_triangle + (hkUlong)(unsigned)m_index; }
        bool operator!=(const Edge& o) const { return uid() != o.uid(); }
        bool isValid() const { return m_triangle != 0; }

        EDGE link() const
        {
            EDGE e;
            const hkUlong l = m_triangle->m_links[m_index];
            e.m_index = (int)(l & 3);
            e.m_triangle = (TRIANGLE*)(l & ~(hkUlong)3);
            return e;
        }
        EDGE next() const { return EDGE(m_triangle, next(m_index)); }
        EDGE prev() const { return EDGE(m_triangle, prev(m_index)); }
        EDGE turnCw() const { EDGE l = link(); l.m_index = next(l.m_index); return l; }
        EDGE turnCcw() const { return prev().link(); }

        template <typename FNC>
        bool applyFan(FNC& fnc) const;
    };
}

namespace hkgpMeshBase
{
    struct Vertex;
    struct Triangle;
    struct Edge : public hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>
    {
        Edge() {}
        Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
    };
    struct Triangle
    {
        void* pUnknown00;
        void* pUnknown08;
        void* pUnknown10;
        void* pUnknown18;
        void* pUnknown20;
        hkUlong m_links[3];
    };
}

namespace hkgpMesh
{
    struct FanEdgeCollector
    {
        hkInplaceArray<hkgpMeshBase::Edge, 16, hkContainerHeapAllocator> m_edges;
        void operator()(const hkgpMeshBase::Edge& e) { m_edges.pushBack(e); }
    };
}

// src: PC_PDB_2019 0x141958150
template <>
template <>
bool hkgpTopology::Edge<hkgpMeshBase::Edge, hkgpMeshBase::Vertex, hkgpMeshBase::Triangle, hkgpMeshBase::Vertex*>::applyFan<hkgpMesh::FanEdgeCollector>(hkgpMesh::FanEdgeCollector& fnc) const
{
    const hkgpMeshBase::Edge base(m_triangle, m_index);
    hkgpMeshBase::Edge curr = base;
    do
    {
        fnc(curr);
        curr = curr.turnCcw();
        if (!curr.isValid())
        {
            for (curr = base.turnCw(); curr.isValid(); curr = curr.turnCw())
            {
                fnc(curr);
            }
            return true;
        }
    } while (curr != base);
    return true;
}
}   // namespace f4m_141958150

// @f4 0x141958390
namespace f4m_141958390 {
struct hkMemoryAllocator_141958390 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_141958500(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141958390 {
    uint8_t raw[16];
};

struct hkLifoAllocator_141958390 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141958390 {
    Elem_141958390* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141958390* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141958390(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141958390* lifo = static_cast<hkLifoAllocator_141958390*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141958390))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141958390* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141958390*>(cur);
        } else {
            mem = static_cast<Elem_141958390*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141958390() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141958390* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141958390))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141958390* lifo = static_cast<hkLifoAllocator_141958390*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141958390*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141958390)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and invokes the binary dynamic tree query helper.
// src: PC_PDB_2019 0x141958390
void hkcdDynamicTree_binary_141958390(bool flag, void* treeA, void* treeB, void* cb, void* a5, void* a6) {
    hkLocalArray_141958390 stack(0x40);
    FUN_141958500(flag, treeA, treeB, &stack, cb, a5, a6);
}
}   // namespace f4m_141958390
