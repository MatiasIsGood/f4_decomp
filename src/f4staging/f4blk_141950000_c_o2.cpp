// src/f4staging/f4blk_141950000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"

// @f4 0x14195cb10
namespace f4m_14195cb10 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x14195cb10)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_14195cb10 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_14195cb10* self, int size);

void* FUN_14195cb10(int n, const char*) {
    StackAlloc_14195cb10* s = reinterpret_cast<StackAlloc_14195cb10*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 8 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_14195cb10

// @f4 0x14195cb60
namespace f4m_14195cb60 {
// Havok's per-thread LIFO (stack) allocator, the first member of the memory router.  src: reasoned
struct hkLifoAllocator_14195cb60 {
    void* vtable;      // src: reasoned
    void* m_impl;      // src: reasoned
    int m_slabSize;    // src: reasoned
    char* m_cur;       // src: reasoned
    char* m_end;       // src: reasoned

    void* FUN_141506f20(int numBytes);  // slowBlockAlloc  src: reasoned

    void* fastBlockAlloc(int numBytesIn) {
        int numBytes = (numBytesIn + 127) & ~127;
        void* result = m_cur;
        char* nextPtr = m_cur + numBytes;
        if (numBytes <= m_slabSize && nextPtr <= m_end) {
            m_cur = nextPtr;
            return result;
        }
        return FUN_141506f20(numBytes);
    }
};

extern DWORD DAT_145b02960;  // TLS slot of the memory router  src: reasoned

void* FUN_14195cb60(int count)
{
    hkLifoAllocator_14195cb60* stack = (hkLifoAllocator_14195cb60*)TlsGetValue(DAT_145b02960);
    return stack->fastBlockAlloc(count * 16);
}
}   // namespace f4m_14195cb60

// @f4 0x14195cbb0
namespace f4m_14195cbb0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);
extern unsigned long DAT_145b02960;   // hkMemoryRouter TLS slot
class hkLifoAllocator {
public:
    virtual ~hkLifoAllocator();
    void fastBlockFree(void* p, int numBytesIn) {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (static_cast<char*>(p) + numBytes == m_cur) && (m_firstNonLifoEnd != p))
            m_cur = p;
        else
            slowBlockFree(p, numBytes);
    }
protected:
    void slowBlockFree(void* p, int numBytes);
public:
    void* m_impl;              // 08
    int m_slabSize;            // 10
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28
};
class hkMemoryRouter {
public:
    static hkMemoryRouter& getInstance() { return *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960)); }
    hkLifoAllocator& stack() { return m_stack; }
    hkLifoAllocator m_stack;
};
class hkgpMeshBase { public: struct Triangle { uint64_t data[14]; }; };
template <typename T> void hkDeallocateStack(T* p, int n);

// src: PC_PDB_2019 0x14195cbb0
template <>
void hkDeallocateStack<hkgpMeshBase::Triangle*>(hkgpMeshBase::Triangle** p, int n) {
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * static_cast<int>(sizeof(hkgpMeshBase::Triangle*)) + 127) & ~127);
}
}   // namespace f4m_14195cbb0

// @f4 0x14195cc20
namespace f4m_14195cc20 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long DAT_145b02960;  // hkMemoryRouter::s_memoryRouter (the TLS slot)

void FUN_141507190(void* allocator, void* p, int numBytes);  // hkLifoAllocator::slowBlockFree

struct hkLifoAllocator {
    void* vtable;              // 00
    void* m_impl;              // 08
    int m_slabSize;            // 10
    char unk14[4];
    void* m_cur;               // 18
    void* m_end;               // 20
    void* m_firstNonLifoEnd;   // 28

    void fastBlockFree(void* p, int numBytesIn)
    {
        int numBytes = (numBytesIn + 15) & ~15;
        if (numBytesIn <= m_slabSize && (char*)p + numBytes == m_cur && m_firstNonLifoEnd != p) {
            m_cur = p;
        } else {
            FUN_141507190(this, p, numBytes);
        }
    }
};

struct Element_14195cc20 {
    char bytes[0x10];
};

// src: PC_PDB_2019 0x14195cc20 (hkDeallocateStack<hkcdTreeQueries<hkcdTreeQueriesStacks::Dynamic,64,0>::SlotPair<hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr>,hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStoragePtr> > >)
// Frees a stack (LIFO) allocation of n elements: pops it when it is the top block, otherwise the slow path.
void FUN_14195cc20(Element_14195cc20* ptr, int n)
{
    int numBytes = (n * (int)sizeof(Element_14195cc20) + 127) & ~127;
    ((hkLifoAllocator*)TlsGetValue(DAT_145b02960))->fastBlockFree(ptr, numBytes);
}
}   // namespace f4m_14195cc20

// @f4 0x14195cc90
namespace f4m_14195cc90 {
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
// src: PC_PDB_2019 0x14195cc90
hkUlong Tree<DynamicStoragePtr>::insert<hkgpMeshBase::Triangle *>(const hkAabb &aabb,
                                                                  hkgpMeshBase::Triangle *data) {
    hkUlong leaf = allocateNode();
    CodecRawUlong *added = getNode(leaf);
    added->setChild(0, 0);
    added->setChild(1, reinterpret_cast<hkUlong>(data));
    added->setAabb(aabb);
    internalInsert(leaf, m_root);
    ++m_numLeaves;
    return leaf;
}
}
}   // namespace f4m_14195cc90
