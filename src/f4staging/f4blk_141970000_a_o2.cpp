// src/f4staging/f4blk_141970000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14197a9d0
namespace f4m_14197a9d0 {
// src: PC_PDB_2019 0x14197a9d0
// hkgpIndexedMesh::getSetTriangles: appends every triangle of the given set to the array.

namespace hkgpIndexedMeshDefinitions
{
struct Triangle
{
    Triangle* m_next;
    char pad08[0x48 - 0x8];
    int m_setId;
};
}

template <class T>
class hkgpListIterator
{
public:
    explicit hkgpListIterator(T* first) : m_item(first) {}

    operator const void*() const { return m_item ? this : 0; }
    T* operator()() const { return m_item; }
    void next() { m_item = m_item->m_next; }

    T* m_item;
};

class hkgpIndexedMesh
{
public:
    typedef hkgpListIterator<hkgpIndexedMeshDefinitions::Triangle> TriangleIterator;

    void getSetTriangles(int set, hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& triangles) const;

    TriangleIterator getTriangleIterator() const { return TriangleIterator(m_firstTriangle); }

    char pad00[0x30];
    hkgpIndexedMeshDefinitions::Triangle* m_firstTriangle;
};

void hkgpIndexedMesh::getSetTriangles(int set,
                                      hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& triangles) const
{
    for (TriangleIterator ti = getTriangleIterator(); ti; ti.next())
    {
        if (ti()->m_setId == set)
            triangles.pushBack(ti());
    }
}
}   // namespace f4m_14197a9d0

// @f4 0x14197aa70
namespace f4m_14197aa70 {
class Allocator_14197aa70 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t size);
};

struct ItemList_14197aa70 {
    void** data;       
    uint32_t size;     
    uint32_t capacity; 
};

extern uint32_t DAT_14382a4d0;

void FUN_14197a9d0(void* object, void* arg2, ItemList_14197aa70* list);
void FUN_141979a20(void* object, void* element, int flags);

static inline Allocator_14197aa70* GlobalAllocator_14197aa70()
{
    return reinterpret_cast<Allocator_14197aa70*>(reinterpret_cast<uint8_t*>(&DAT_14382a4d0));
}

void FUN_14197aa70(void* object, void* arg2)
{
    ItemList_14197aa70 list;
    list.data = 0;
    list.size = 0;
    list.capacity = 0x80000000;
    FUN_14197a9d0(object, arg2, &list);

    for (int i = 0; i < (int)list.size; ++i)
        FUN_141979a20(object, list.data[i], 0);

    uint32_t capacity = list.capacity;
    list.size = 0;
    if ((int)capacity >= 0)
        GlobalAllocator_14197aa70()->unk20(list.data, (capacity & 0x3fffffff) * 8);
}
}   // namespace f4m_14197aa70

// @f4 0x14197abb0
namespace f4m_14197abb0 {
struct hkgpIndexedMeshDefinitions {
    struct Vertex;
    struct Triangle;
    struct Edge;
};

struct hkgpIndexedMeshDefinitions::Triangle {
    char data[0x28];
    unsigned long long links[3];
};

namespace hkgpTopology {
template <typename E, typename V, typename T, typename VP>
struct Edge {
    T* triangle;
    int index;

    Edge() {}
    Edge(T* t, int i) : triangle(t), index(i) {}
    explicit Edge(unsigned long long link)
    {
        index = (int)(link & 3);
        triangle = (T*)(link & ~3ull);
    }
    static int nextIndex(int i) { return (9 >> (i * 2)) & 3; }
    static int prevIndex(int i) { return (0x12 >> (i * 2)) & 3; }
    // Edge across the previous side, keeping the stored side index.
    E backLink() const
    {
        E prev(triangle, prevIndex(index));
        unsigned long long link = prev.triangle->links[prev.index];
        return E(link);
    }
    // Edge across this side, turned to the next side of the neighbour.
    E forwardLink() const
    {
        unsigned long long link = triangle->links[index];
        E e(link);
        e.index = nextIndex(e.index);
        return e;
    }
    bool operator==(const Edge& o) const { return (char*)triangle + (unsigned)index == (char*)o.triangle + (unsigned)o.index; }
    template <typename F> bool applyFan(F& fnc) const;
};
}

struct hkgpIndexedMeshDefinitions::Edge : hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex*> {
    Edge() {}
    Edge(unsigned long long link) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(link) {}
    Edge(Triangle* t, int i) : hkgpTopology::Edge<Edge, Vertex, Triangle, Vertex*>(t, i) {}
};

namespace hkgpIndexedMeshInternals {
struct RingCollector {
    hkArray<hkgpIndexedMeshDefinitions::Triangle*, hkContainerHeapAllocator>& m_ring;
    int m_cardinality;
    void operator()(const hkgpIndexedMeshDefinitions::Edge& e)
    {
        ++m_cardinality;
        m_ring.pushBack(e.triangle);
    }
};
}

typedef hkgpTopology::Edge<hkgpIndexedMeshDefinitions::Edge, hkgpIndexedMeshDefinitions::Vertex, hkgpIndexedMeshDefinitions::Triangle, hkgpIndexedMeshDefinitions::Vertex*> EdgeT;

// src: PC_PDB_2019 0x14197abb0
template <>
template <>
bool EdgeT::applyFan<hkgpIndexedMeshInternals::RingCollector>(hkgpIndexedMeshInternals::RingCollector& fnc) const
{
    hkgpIndexedMeshDefinitions::Edge base(triangle, index);
    hkgpIndexedMeshDefinitions::Edge curr = base;
    do {
        fnc(curr);
        curr = curr.backLink();
        if (!curr.triangle) {
            curr = base.forwardLink();
            while (curr.triangle) {
                fnc(curr);
                curr = curr.forwardLink();
            }
            return true;
        }
    } while (!(curr == base));
    return true;
}
}   // namespace f4m_14197abb0

// @f4 0x14197aec0
namespace f4m_14197aec0 {
extern "C" void FUN_14197af00(void** arr, int first, int last, unsigned char cmpLess);

struct Triangle;

// src: PC_PDB_2019 0x14197aec0
struct SortLess {
    unsigned char m_state;
};

void FUN_14197aec0(Triangle** pArr, int iSize, SortLess cmpLess) {
    if (iSize > 1) {
        FUN_14197af00((void**)pArr, 0, iSize - 1, cmpLess.m_state);
    }
}
}   // namespace f4m_14197aec0

// @f4 0x14197aee0
namespace f4m_14197aee0 {
// src: PC_PDB_2019 0x14197aee0
// hkAlgorithm::quickSort<Triangle*, TriangleSortLess>

namespace hkgpIndexedMeshDefinitions { struct Triangle; }
namespace hkgpIndexedMeshInternals { struct TriangleSortLess {}; }

typedef hkgpIndexedMeshDefinitions::Triangle Triangle;
typedef hkgpIndexedMeshInternals::TriangleSortLess TriangleSortLess;

void FUN_14197b070(Triangle** pArr, int iBegin, int iEnd, TriangleSortLess cmpLess);

void FUN_14197aee0(Triangle** pArr, int iSize, TriangleSortLess cmpLess)
{
    if (iSize > 1)
        FUN_14197b070(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_14197aee0

// @f4 0x14197af00
namespace f4m_14197af00 {
// src: PC_PDB_2019 0x14197af00
// hkAlgorithm::quickSortRecursive<hkgpIndexedMeshDefinitions::Triangle*, hkgpIndexedMesh::SortByAscendingReferences>

namespace hkgpIndexedMeshDefinitions {
struct MeshVertex {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 m_index;
    int m_lidx;
    int m_numRefs;
};

struct Triangle {
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    MeshVertex* m_v0;
    MeshVertex* m_v1;
    MeshVertex* m_v2;
};
}

namespace hkgpIndexedMesh {
struct SortByAscendingReferences {
    bool operator()(const hkgpIndexedMeshDefinitions::Triangle* a, const hkgpIndexedMeshDefinitions::Triangle* b) const {
        return (a->m_v0->m_numRefs + a->m_v1->m_numRefs + a->m_v2->m_numRefs) <
               (b->m_v0->m_numRefs + b->m_v1->m_numRefs + b->m_v2->m_numRefs);
    }
};
}

using namespace hkgpIndexedMeshDefinitions;
namespace hkAlgorithm {
template <typename T, typename L>
void quickSortRecursive(T* pArr, int d, int h, L cmpLess)
{
    for (;;) {
        int i = h;
        int j = d;
        T p = pArr[(d + h) >> 1];
        do {
            while (cmpLess(pArr[j], p)) j++;
            while (cmpLess(p, pArr[i])) i--;
            if (i >= j) {
                if (i != j) {
                    T t = pArr[i];
                    pArr[i] = pArr[j];
                    pArr[j] = t;
                }
                i--;
                j++;
            }
        } while (j <= i);
        if (d < i) quickSortRecursive(pArr, d, i, cmpLess);
        if (j >= h) break;
        d = j;
    }
}
template void quickSortRecursive<hkgpIndexedMeshDefinitions::Triangle*, hkgpIndexedMesh::SortByAscendingReferences>(hkgpIndexedMeshDefinitions::Triangle**, int, int, hkgpIndexedMesh::SortByAscendingReferences);
}
}   // namespace f4m_14197af00
