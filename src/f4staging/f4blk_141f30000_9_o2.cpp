// src/f4staging/f4blk_141f30000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141f39260
namespace f4m_141f39260 {
namespace hkcdDynamicTree {
struct AnisotropicMetric {
  struct MetricData {
    hkVector4f m_center, m_extent;
    explicit MetricData(const hkAabb &box) {
      m_center.setAdd(box.m_max, box.m_min);
      m_extent.setSub(box.m_max, box.m_min);
    }
  };
  template <class Codec>
  int metricSelect(const MetricData &leaf, const Codec *__restrict a,
                   const Codec *__restrict b) const {
    hkVector4f cx, cy, ex, ey;
    const hkAabb ax = a->m_aabb, ay = b->m_aabb;
    ax.getCenter2(cx);
    ax.getExtents(ex);
    ay.getCenter2(cy);
    ay.getExtents(ey);
    cx.sub(leaf.m_center);
    ex.add(leaf.m_extent);
    cy.sub(leaf.m_center);
    ey.add(leaf.m_extent);
    return (ex.horizontalAdd<3>() * cx.lengthSquared<3>()) >
           (ey.horizontalAdd<3>() * cy.lengthSquared<3>());
  }
};
typedef hkUint32 NodeId;
template <class Index> struct CodecRaw {
  hkAabb m_aabb;
  Index m_parent;
  Index m_children[2];
};
struct CodecRawUint : CodecRaw<NodeId> {};
typedef CodecRawUint Node;
template <int N, class Metric, class Codec> struct DynamicStorage : Metric {
  hkArray<Codec> m_nodes;
  NodeId m_firstFree;
  hkResult reserveNodes(int count);
  NodeId allocateNode() {
    if (!m_firstFree)
      reserveNodes(1);
    NodeId result = m_firstFree;
    m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(result)]);
    return result;
  }
  Codec &node(NodeId id) { return m_nodes.begin()[id]; }
  NodeId id(const Codec *n) const { return NodeId(n - m_nodes.begin()); }
};
struct DynamicStorage32 : DynamicStorage<0, AnisotropicMetric, CodecRawUint> {};
template <class Storage> struct Tree : Storage {
  unsigned m_numLeaves, m_path;
  NodeId m_root;
  template <class Key>
  NodeId tryInsert(const hkAabb &bounds, Key key, hkResult &result);
};
// src: PC_PDB_2019 0x141f39260
template <>
template <>
NodeId Tree<DynamicStorage32>::tryInsert<unsigned>(const hkAabb &aabb,
                                                   unsigned data,
                                                   hkResult &res) {
  if (!m_firstFree && reserveNodes(1) != HK_SUCCESS) {
    res = HK_FAILURE;
    return ~NodeId(0);
  }
  NodeId leaf = m_firstFree;
  m_firstFree = *reinterpret_cast<const NodeId *>(&m_nodes[int(leaf)]);
  res = HK_SUCCESS;
  Node &entry = node(leaf);
  entry.m_children[0] = 0;
  entry.m_children[1] = data;
  entry.m_aabb = aabb;
  hkAabb bounds = node(leaf).m_aabb;
  NodeId root = m_root;
  if (root) {
    NodeId branch = allocateNode();
    Node *sibling = &node(root);
    Node *parent = &node(branch);
    NodeId left;
    while ((left = sibling->m_children[0]) != 0) {
      Node *children[2] = {&node(left), &node(sibling->m_children[1])};
      sibling->m_aabb.setUnion(sibling->m_aabb, bounds);
      AnisotropicMetric::MetricData metric(bounds);
      sibling = children[metricSelect(metric, children[0], children[1]) != 0];
    }
    NodeId parentId = id(parent);
    if (sibling->m_parent) {
      NodeId old = sibling->m_parent;
      const bool right = node(old).m_children[1] == id(sibling);
      node(old).m_children[right] = parentId;
    } else {
      m_root = parentId;
    }
    parent->m_parent = sibling->m_parent;
    parent->m_children[0] = id(sibling);
    parent->m_children[1] = leaf;
    sibling->m_parent = parentId;
    node(leaf).m_parent = parentId;
    const hkAabb siblingBounds = sibling->m_aabb;
    parent->m_aabb.setUnion(siblingBounds, bounds);
  } else {
    m_root = leaf;
    node(leaf).m_parent = 0;
  }
  ++m_numLeaves;
  return leaf;
}
} // namespace hkcdDynamicTree
}   // namespace f4m_141f39260

// @f4 0x141f395a0
namespace f4m_141f395a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f395a0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f395a0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f395a0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f395a0;

struct DynamicStack_141f395a0 {
    Slot_141f395a0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f395a0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f395a0(int32_t cap);
    __forceinline ~DynamicStack_141f395a0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f395a0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f395a0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f395a0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f395a0(hkLifoAllocator_141f395a0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f395a0(hkLifoAllocator_141f395a0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f395a0::DynamicStack_141f395a0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f395a0* alloc = (hkLifoAllocator_141f395a0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f395a0) + 0x7f) & ~0x7f;
    Slot_141f395a0* p = (Slot_141f395a0*)FastBlockAlloc_141f395a0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f395a0::~DynamicStack_141f395a0() {
    Slot_141f395a0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f395a0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f395a0* alloc = (hkLifoAllocator_141f395a0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f395a0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f395a0));
    }
}

extern "C" void FUN_141f39930(const void* tree, DynamicStack_141f395a0& stack, void* query);

// src: PC_PDB_2019 0x141f395a0
void unary_141f395a0(const void* tree, void* query) {
    DynamicStack_141f395a0 stack(64);
    FUN_141f39930(tree, stack, query);
}
}   // namespace f4m_141f395a0

// @f4 0x141f396d0
namespace f4m_141f396d0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f396d0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f396d0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f396d0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f396d0;

struct DynamicStack_141f396d0 {
    Slot_141f396d0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f396d0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f396d0(int32_t cap);
    __forceinline ~DynamicStack_141f396d0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f396d0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f396d0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f396d0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f396d0(hkLifoAllocator_141f396d0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f396d0(hkLifoAllocator_141f396d0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f396d0::DynamicStack_141f396d0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f396d0* alloc = (hkLifoAllocator_141f396d0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f396d0) + 0x7f) & ~0x7f;
    Slot_141f396d0* p = (Slot_141f396d0*)FastBlockAlloc_141f396d0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f396d0::~DynamicStack_141f396d0() {
    Slot_141f396d0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f396d0) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f396d0* alloc = (hkLifoAllocator_141f396d0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f396d0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f396d0));
    }
}

extern "C" void FUN_141f39b40(const void* tree, DynamicStack_141f396d0& stack, void* query);

// src: PC_PDB_2019 0x141f396d0
void unary_141f396d0(const void* tree, void* query) {
    DynamicStack_141f396d0 stack(64);
    FUN_141f39b40(tree, stack, query);
}
}   // namespace f4m_141f396d0

// @f4 0x141f39800
namespace f4m_141f39800 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f39800 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f39800 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f39800*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

typedef uint32_t Slot_141f39800;

struct DynamicStack_141f39800 {
    Slot_141f39800* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f39800* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f39800(int32_t cap);
    __forceinline ~DynamicStack_141f39800();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f39800 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f39800* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f39800* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f39800(hkLifoAllocator_141f39800* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f39800(hkLifoAllocator_141f39800* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f39800::DynamicStack_141f39800(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f39800* alloc = (hkLifoAllocator_141f39800*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f39800) + 0x7f) & ~0x7f;
    Slot_141f39800* p = (Slot_141f39800*)FastBlockAlloc_141f39800(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f39800::~DynamicStack_141f39800() {
    Slot_141f39800* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f39800) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f39800* alloc = (hkLifoAllocator_141f39800*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f39800(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f39800));
    }
}

extern "C" void FUN_141f39da0(const void* tree, DynamicStack_141f39800& stack, void* query);

// src: PC_PDB_2019 0x141f39800
void unary_141f39800(const void* tree, void* query) {
    DynamicStack_141f39800 stack(64);
    FUN_141f39da0(tree, stack, query);
}
}   // namespace f4m_141f39800
