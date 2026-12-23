// src/f4staging/f4blk_141f30000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x141f3c010
namespace f4m_141f3c010 {
// src: PC_PDB_2019 0x141f3c010
// Passes the leaf to the raycast collector with the ray's current fraction (direction.w), then writes the
// (possibly shortened) fraction back into direction.w.
class hkVector4f
{
public:
    __m128 m_quad;
};

class hkSimdFloat32
{
public:
    __m128 m_real;
};

class hkAabb
{
public:
    hkVector4f m_min;
    hkVector4f m_max;
};

namespace hkcdDynamicTree {
struct CodecRawUint { char pad[0x28]; unsigned int m_data; };
struct DynamicStorage32;
struct DefaultTree48Storage;
template <class S> struct Tree
{
    struct NodeContext
    {
        hkAabb m_aabb;
        const CodecRawUint* m_node;
        unsigned int m_index;
    };
};
}

struct hkcdRay
{
    hkVector4f m_origin;
    hkVector4f m_direction;
    hkVector4f m_invDirection;
};

namespace hkcdAabbTreeQueries {
class RaycastCollector
{
public:
    virtual ~RaycastCollector();
    virtual unsigned int processLeaf(unsigned int leafKey, const hkAabb& leafAabb, hkSimdFloat32& closestHitFractionInOut) = 0;
};
}

template <class S> struct WrappedRaycastQuery
{
    void processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius);
    hkcdAabbTreeQueries::RaycastCollector* m_collector;
    unsigned int m_hasHit;
};

template <class S>
void WrappedRaycastQuery<S>::processLeaf(const typename hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& leaf, hkcdRay& ray, hkSimdFloat32& radius)
{
    hkSimdFloat32 fraction;
    fraction.m_real = _mm_shuffle_ps(ray.m_direction.m_quad, ray.m_direction.m_quad, 0xff);
    m_hasHit |= m_collector->processLeaf(leaf.m_node->m_data, leaf.m_aabb, fraction);
    __m128 d = ray.m_direction.m_quad;
    ray.m_direction.m_quad = _mm_shuffle_ps(d, _mm_unpackhi_ps(d, fraction.m_real), 0xc4);
}

template void WrappedRaycastQuery<hkcdDynamicTree::DefaultTree48Storage>::processLeaf(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext&, hkcdRay&, hkSimdFloat32&);
}   // namespace f4m_141f3c010

// @f4 0x141f3c070
namespace f4m_141f3c070 {
typedef unsigned int hkUint32;

// Axis-aligned bounding box: min and max corners, each padded to a 16-byte lane.
struct hkAabb
{
    float m_min[4];
    float m_max[4];
};

namespace hkcdDynamicTree
{
    // Storage node of the dynamic tree: a bounding box followed by the packed payload
    // (child indices for internal nodes, the caller's key for leaves).
    class CodecRawUint
    {
    public:
        hkAabb m_aabb;          // 0x00
        hkUint32 m_index;       // 0x20
        hkUint32 m_flags;       // 0x24
        hkUint32 m_key;         // 0x28
    };

    struct DynamicStorage32
    {
    };

    struct DefaultTree48Storage
    {
    };

    template <class STORAGE>
    class Tree
    {
    public:
        // A node visited by a query, with the box and index it was reached with.
        struct NodeContext
        {
            hkAabb m_aabb;              // 0x00
            const CodecRawUint* m_node; // 0x20
            hkUint32 m_index;           // 0x28
        };
    };
}

namespace hkcdAabbTreeQueries
{
    // Receives every pair of leaves whose boxes the tree visits together.
    class AllPairsCollector
    {
    public:
        virtual ~AllPairsCollector() {}

        virtual void addPair(hkUint32 keyA, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a,
                             hkUint32 keyB, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b) = 0;
    };
}

// src: PC_PDB_2019 0x141f3c070
template <class TREE>
class WrappedAllPairsQuery
{
public:
    hkcdAabbTreeQueries::AllPairsCollector* m_collector; // 0x00

    void processLeaves(const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& a, const hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::NodeContext& b)
    {
        m_collector->addPair(a.m_node->m_key, a, b.m_node->m_key, b);
    }
};

template class WrappedAllPairsQuery<hkcdDynamicTree::DefaultTree48Storage>;
}   // namespace f4m_141f3c070

// @f4 0x141f3c0a0
namespace f4m_141f3c0a0 {
struct QwordArray_141f3b360;

struct QwordArray_141f3c0a0 {
    uint64_t* data;     
    int32_t size;       
    uint32_t flags;     
};

extern uint32_t DAT_14382a4d0;
void FUN_1414d7200(void*,QwordArray_141f3b360*,uint32_t);

uint64_t* FUN_141f3c0a0(QwordArray_141f3c0a0* array)
{
    if (array->size == (int32_t)(array->flags & 0x3fffffff))
        FUN_1414d7200(&DAT_14382a4d0, (QwordArray_141f3b360*)array, 8);

    uint64_t* slot = &array->data[array->size];
    array->size++;
    return slot;
}
}   // namespace f4m_141f3c0a0

// @f4 0x141f3c350
namespace f4m_141f3c350 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

namespace hkcdDynamicTree {

struct AnisotropicMetric {
    static int selectBranch(hkVector4fParameter extent, hkVector4fParameter center,
                            const hkAabb& aabbA, const hkAabb& aabbB) {
        hkAabb boxA = aabbA; hkAabb boxB = aabbB;
        hkVector4f sumA; sumA.setAdd(boxA.m_max, boxA.m_min); sumA.sub(center);
        hkVector4f extA; extA.setSub(boxA.m_max, boxA.m_min); extA.add(extent);
        hkVector4f sumB; sumB.setAdd(boxB.m_max, boxB.m_min); sumB.sub(center);
        hkVector4f extB; extB.setSub(boxB.m_max, boxB.m_min); extB.add(extent);
        hkSimdFloat32 costA = extA.horizontalAdd<3>() * sumA.lengthSquared<3>();
        hkSimdFloat32 costB = extB.horizontalAdd<3>() * sumB.lengthSquared<3>();
        return costA.isGreater(costB) ? 1 : 0;
    }
};

template <typename T>
struct CodecRaw {
    hkAabb m_aabb;
    hkUint32 m_parent;
    hkUint32 m_children[2];
};

struct CodecRawUint : public CodecRaw<unsigned int> {};

template <int N, typename Metric, typename Codec>
struct DynamicStorage : public Metric {
    hkArray<Codec, hkContainerHeapAllocator> m_nodes;
    hkUint32 m_firstFree;

    hkResult reserveNodes(int numNodes);

    hkUint32 getHandle(const Codec* node) const {
        return static_cast<hkUint32>(node - m_nodes.begin());
    }

    Codec* getNode(hkUint32 handle) {
        return m_nodes.begin() + handle;
    }

    void freeNode(int handle) {
        *reinterpret_cast<hkUint32*>(&m_nodes[handle]) = m_firstFree;
        m_firstFree = static_cast<hkUint32>(handle);
    }

    hkUint32 allocNode() {
        if (!m_firstFree) {
            reserveNodes(1);
        }
        hkUint32 handle = m_firstFree;
        m_firstFree = *reinterpret_cast<hkUint32*>(&m_nodes[static_cast<int>(handle)]);
        return handle;
    }
};

template <typename Codec>
struct DefaultDynamicStorage : public DynamicStorage<0, AnisotropicMetric, Codec> {};

struct DynamicStorage32 : public DefaultDynamicStorage<CodecRawUint> {};

template <typename Storage>
struct Tree : public Storage {
    void update(hkUint32 leaf, const hkAabb& aabb);

    hkUint32 m_numLeaves;
    hkUint32 m_path;
    hkUint32 m_root;
};

} // namespace hkcdDynamicTree

// src: PC_PDB_2019 0x141f3c350
template <>
void hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage32>::update(hkUint32 handle, const hkAabb& aabb)
{
    Tree* tree = this;
    hkcdDynamicTree::CodecRawUint* nodes = tree->m_nodes.begin();
    int rootHandle = static_cast<int>(tree->m_root);
    hkAabb oldAabb = nodes[handle].m_aabb;

    if (handle != static_cast<unsigned int>(rootHandle)) {
        hkcdDynamicTree::CodecRawUint* parent = nodes + nodes[handle].m_parent;
        hkUint32 siblingHandle = parent->m_children[1 - (parent->m_children[1] == handle)];
        hkcdDynamicTree::CodecRawUint* sibling = nodes + siblingHandle;
        if (parent->m_parent) {
            sibling->m_parent = parent->m_parent;
            hkUint32 gpHandle = parent->m_parent;
            hkUint32 sibIdx = tree->getHandle(sibling);
            tree->m_nodes.begin()[gpHandle].m_children[tree->m_nodes.begin()[gpHandle].m_children[1] == nodes[handle].m_parent] = sibIdx;
            tree->freeNode(static_cast<int>(nodes[handle].m_parent));

            hkcdDynamicTree::CodecRawUint* p = tree->getNode(sibling->m_parent);
            do {
                hkUint32 parentHandle = p->m_parent;
                hkUint32 curHandle = tree->getHandle(p);
                hkcdDynamicTree::CodecRawUint* cur = tree->getNode(curHandle);
                hkAabb combined = tree->getNode(cur->m_children[0])->m_aabb;
                combined.includeAabb(tree->getNode(cur->m_children[1])->m_aabb);
                cur->m_aabb = combined;
                hkVector4fComparison maxOk = oldAabb.m_max.lessEqual(combined.m_max);
                hkVector4fComparison minOk = combined.m_min.lessEqual(oldAabb.m_min);
                hkVector4fComparison both;
                both.setAnd(minOk, maxOk);
                if (both.allAreSet<hkVector4ComparisonMask::MASK_XYZ>()) {
                    break;
                }
                p = parentHandle ? tree->getNode(parentHandle) : 0;
            } while (p);
        } else {
            tree->freeNode(rootHandle);
            tree->m_root = tree->getHandle(sibling);
            sibling->m_parent = 0;
        }
    } else {
        tree->m_root = 0;
    }

    tree->m_nodes.begin()[handle].m_aabb = aabb;
    hkAabb leafAabb = tree->m_nodes.begin()[handle].m_aabb;

    hkUint32 curRoot = tree->m_root;
    if (curRoot) {
        hkUint32 newParentHandle = tree->allocNode();
        hkcdDynamicTree::CodecRawUint* newParent = tree->getNode(newParentHandle);

        hkcdDynamicTree::CodecRawUint* node = tree->getNode(curRoot);
        hkUint32 child0 = node->m_children[0];
        if (child0) {
            hkVector4f center;
            center.setAdd(leafAabb.m_max, leafAabb.m_min);
            hkVector4f extent;
            extent.setSub(leafAabb.m_max, leafAabb.m_min);
            do {
                hkcdDynamicTree::CodecRawUint* children[2];
                children[0] = tree->getNode(child0);
                children[1] = tree->getNode(node->m_children[1]);
                node->m_aabb.includeAabb(leafAabb);
                node = children[hkcdDynamicTree::AnisotropicMetric::selectBranch(extent, center, children[0]->m_aabb, children[1]->m_aabb)];
                child0 = node->m_children[0];
            } while (child0);
        }

        hkUint32 npHandle = tree->getHandle(newParent);
        if (node->m_parent) {
            hkUint32 pHandle = node->m_parent;
            hkUint32 nodeHandle = tree->getHandle(node);
            tree->m_nodes.begin()[pHandle].m_children[tree->m_nodes.begin()[pHandle].m_children[1] == nodeHandle] = npHandle;
        } else {
            tree->m_root = npHandle;
        }
        newParent->m_parent = node->m_parent;
        newParent->m_children[0] = tree->getHandle(node);
        newParent->m_children[1] = handle;
        node->m_parent = npHandle;
        tree->m_nodes.begin()[handle].m_parent = npHandle;
        hkAabb newAabb = node->m_aabb;
        newAabb.includeAabb(leafAabb);
        newParent->m_aabb = newAabb;
    } else {
        tree->m_root = handle;
        tree->m_nodes.begin()[handle].m_parent = 0;
    }
}
}   // namespace f4m_141f3c350

// @f4 0x141f3c8a0
namespace f4m_141f3c8a0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2];
    unsigned short ma; // +0xa
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

extern unsigned char DAT_142ea23c8[];

Object* FUN_141f3c8a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142ea23c8;
    if (apArg2 != 0)
    {
        apArg1->m10 = (apArg1->ma != 0);
    }
    return apArg1;
}
}   // namespace f4m_141f3c8a0

// @f4 0x141f3c8d0
namespace f4m_141f3c8d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    void* m18; // +0x18
};

extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea23c8[];
void FUN_141a60380(void*, int);

void* FUN_141f3c8d0(Object* apArg1)
{
    apArg1->m0 = DAT_142ea23c8;
    if (apArg1->m18 != 0)
    {
        if (apArg1->m10 != 0)
        {
            FUN_141a60380(apArg1->m18, 1);
        }
    }
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f3c8d0

// @f4 0x141f3c920
namespace f4m_141f3c920 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;
extern const hkVector4 DAT_143828660;

namespace hkcdDynamicTree
{
class DefaultTree48Storage;
}

namespace hkcdStaticTree
{
struct Codec3Axis6
{
    hkUint8 m_xyz[3];
    hkUint8 m_hiData;
    hkUint16 m_loData;
};

struct NodeAllocator
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

class DynamicStorage6
{
    hkArray<Codec3Axis6, NodeAllocator> m_nodes;

protected:
    hkAabb m_domain;
};

template <class Storage>
class Tree : public Storage
{
public:
    template <class DynamicTree>
    void convertFromDynamicTree(const DynamicTree& tree);
};

class DefaultTreeStorage6 : public Tree<DynamicStorage6>
{
public:
    inline DefaultTreeStorage6()
    {
        m_domain.m_min = DAT_143828660;
        m_domain.m_max.setNeg<4>(m_domain.m_min);
    }

    static inline void* operator new(hk_size_t size)
    {
        hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        return router.heap().blockAlloc(static_cast<int>(size));
    }

    static inline void operator delete(void* block, hk_size_t size)
    {
        hkMemoryRouter& router = *static_cast<hkMemoryRouter*>(TlsGetValue(DAT_145b02960));
        router.heap().blockFree(block, static_cast<int>(size));
    }
};
}

class hkcdDynamicAabbTree : public hkReferencedObject
{
    friend class hkcdStaticAabbTree;

    hkBool m_shouldDeleteTree;
    void* m_treePtr;
};

class hkcdStaticAabbTree : public hkReferencedObject
{
public:
    void buildFromDynamicTree(const hkcdDynamicAabbTree* dynTree);

private:
    hkBool m_shouldDeleteTree;
    void* m_treePtr;
};

// src: PC_PDB_2019 0x141f3c920
void hkcdStaticAabbTree::buildFromDynamicTree(const hkcdDynamicAabbTree* dynTree)
{
    using hkcdStaticTree::DefaultTreeStorage6;
    delete static_cast<DefaultTreeStorage6*>(m_treePtr);
    DefaultTreeStorage6* tree = new DefaultTreeStorage6;
    m_treePtr = tree;
    tree->convertFromDynamicTree(*static_cast<const hkcdDynamicTree::DefaultTree48Storage*>(dynTree->m_treePtr));
}
}   // namespace f4m_141f3c920

// @f4 0x141f3ca50
namespace f4m_141f3ca50 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

void FUN_141f3f6c0(void*, void*, void*, void*);

void FUN_141f3ca50(Object* apArg1, void* apArg2, void* apArg3)
{
    __int64 tmp;
    FUN_141f3f6c0(&tmp, apArg1->m18, apArg2, apArg3);
}
}   // namespace f4m_141f3ca50

// @f4 0x141f3cb50
namespace f4m_141f3cb50 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141f3cb50 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141f3cb50 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141f3cb50*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141f3cb50 { uint8_t data[48]; };

struct DynamicStack_141f3cb50 {
    Slot_141f3cb50* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141f3cb50* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141f3cb50(int32_t cap);
    __forceinline ~DynamicStack_141f3cb50();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141f3cb50 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141f3cb50* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141f3cb50* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141f3cb50(hkLifoAllocator_141f3cb50* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141f3cb50(hkLifoAllocator_141f3cb50* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141f3cb50::DynamicStack_141f3cb50(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141f3cb50* alloc = (hkLifoAllocator_141f3cb50*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141f3cb50) + 0x7f) & ~0x7f;
    Slot_141f3cb50* p = (Slot_141f3cb50*)FastBlockAlloc_141f3cb50(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141f3cb50::~DynamicStack_141f3cb50() {
    Slot_141f3cb50* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141f3cb50) + 0x7f) & ~0x7f;
    hkLifoAllocator_141f3cb50* alloc = (hkLifoAllocator_141f3cb50*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141f3cb50(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141f3cb50));
    }
}

struct hkAabb_141f3cb50 {
    __m128 min;
    __m128 max;
};

struct AabbWrap_141f3cb50 {
    void* query;
    uint64_t unk08;
    hkAabb_141f3cb50 aabb;
};

extern "C" void FUN_141f40970(const void* tree, DynamicStack_141f3cb50& stack, AabbWrap_141f3cb50& wrap);

// src: PC_PDB_2019 0x141f3cb50
void aabbOverlaps_141f3cb50(const void* tree, const hkAabb_141f3cb50& aabb, void* query) {
    AabbWrap_141f3cb50 wrap;
    wrap.query = query;
    wrap.aabb = aabb;
    DynamicStack_141f3cb50 stack(64);
    FUN_141f40970(tree, stack, wrap);
}
}   // namespace f4m_141f3cb50

// @f4 0x141f3cc90
namespace f4m_141f3cc90 {
struct hkMemoryAllocator_141f3cc90 {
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
void __fastcall FUN_141f40c90(void* tree, void* stack, void* query);
}

struct Elem_141f3cc90 {
    uint8_t raw[48];
};

struct hkLifoAllocator_141f3cc90 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3cc90 {
    Elem_141f3cc90* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3cc90* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3cc90(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3cc90* lifo = static_cast<hkLifoAllocator_141f3cc90*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3cc90))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3cc90* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3cc90*>(cur);
        } else {
            mem = static_cast<Elem_141f3cc90*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3cc90() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3cc90* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3cc90))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3cc90* lifo = static_cast<hkLifoAllocator_141f3cc90*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f3cc90*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3cc90)));
        }
    }
};

struct Aabb_141f3cc90 {
    __m128 min;
    __m128 max;
};
struct Query_141f3cc90 {
    void* cb;
    uint32_t flag;
    uint32_t pad0c;
    Aabb_141f3cc90 aabb;
};

// Runs a Havok tree AABB overlap query with early-exit support using a LIFO stack.
// src: PC_PDB_2019 0x141f3cc90
void TreeQuery_141f3cc90(void* tree, const Aabb_141f3cc90* aabb, void* cb) {
    Query_141f3cc90 q;
    q.cb = cb;
    q.flag = 1;
    q.aabb = *aabb;
    hkLocalArray_141f3cc90 stack(0x40);
    FUN_141f40c90(tree, &stack, &q);
}
}   // namespace f4m_141f3cc90

// @f4 0x141f3cde0
namespace f4m_141f3cde0 {
struct hkMemoryAllocator_141f3cde0 {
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
void __fastcall FUN_141f3d1f0(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f3cde0 {
    uint8_t raw[96];
};

struct hkLifoAllocator_141f3cde0 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3cde0 {
    Elem_141f3cde0* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3cde0* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3cde0(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3cde0* lifo = static_cast<hkLifoAllocator_141f3cde0*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3cde0))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3cde0* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3cde0*>(cur);
        } else {
            mem = static_cast<Elem_141f3cde0*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3cde0() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3cde0* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3cde0))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3cde0* lifo = static_cast<hkLifoAllocator_141f3cde0*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f3cde0*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3cde0)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a self-overlap binary tree query.
// src: PC_PDB_2019 0x141f3cde0
void hkcdStaticTree_allPairs_self_141f3cde0(void* tree, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f3cde0 stack(0x40);
    FUN_141f3d1f0(true, tree, tree, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f3cde0

// @f4 0x141f3cf30
namespace f4m_141f3cf30 {
struct hkMemoryAllocator_141f3cf30 {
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
void __fastcall FUN_141f3d1f0(bool flag, void* treeA, void* treeB, void* stack, void* cb, void* a5, void* a6);
}

struct Elem_141f3cf30 {
    uint8_t raw[96];
};

struct hkLifoAllocator_141f3cf30 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141f3cf30 {
    Elem_141f3cf30* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141f3cf30* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141f3cf30(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141f3cf30* lifo = static_cast<hkLifoAllocator_141f3cf30*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141f3cf30))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141f3cf30* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141f3cf30*>(cur);
        } else {
            mem = static_cast<Elem_141f3cf30*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141f3cf30() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141f3cf30* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141f3cf30))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141f3cf30* lifo = static_cast<hkLifoAllocator_141f3cf30*>(TlsGetValue(DAT_145b02960));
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
            reinterpret_cast<hkMemoryAllocator_141f3cf30*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141f3cf30)));
        }
    }
};

// Allocates a LIFO-backed traversal stack and runs a two-tree binary overlap query.
// src: PC_PDB_2019 0x141f3cf30
void hkcdStaticTree_allPairs_pair_141f3cf30(void* treeA, void* treeB, void* cb) {
    void* localCb = cb;
    hkLocalArray_141f3cf30 stack(0x40);
    FUN_141f3d1f0(false, treeA, treeB, &stack, &localCb, 0, 0);
}
}   // namespace f4m_141f3cf30
