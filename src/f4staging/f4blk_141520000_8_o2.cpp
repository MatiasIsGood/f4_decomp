// src/f4staging/f4blk_141520000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x1415283b0
namespace f4m_1415283b0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

struct TimerEntry {
    const char* label;
    uint32_t ticks;
    uint32_t field_0c;
};

struct TimerBuffer {
    uint64_t field_00;
    TimerEntry* cursor;
    uint64_t field_10;
    TimerEntry* end;
};

struct Context {
    uint8_t field_00[8];
    void* field_08;
};

struct Source {
    uint8_t field_00[0x20];
    uint8_t field_20[0x10];
};

struct Settings {
    uint8_t field_00[0x28];
    void* field_28;
};

struct Flagged {
    uint8_t field_00[8];
    uint8_t flags;
};

struct Table {
    uint8_t field_00[0x10];
    uint8_t field_10[0x10];
};

struct Target {
    uint8_t field_00[0xc0];
    Table* table;
};

extern char DAT_142c630d0;
extern char DAT_142dbd8c8;
extern char DAT_142c4a7c0;
extern __m128 DAT_143828670;
extern uint32_t DAT_145b02f18;

// Query state laid out before the polymorphic part of the object.
struct hknpCollisionQueryCollector {
    Target* target;
    void* field_08;
    Context* context;
    Source* source;
    void* field_20;
    Settings* settings;
    void* field_30;
    Flagged* field_38;
};

// src: Havok 2014.1.0 SDK (hkBaseObject: a class whose only state is its vtable pointer)
struct hkBaseObject {
    const void* vtable;
};

struct ScaleAndTransformCollector : hknpCollisionQueryCollector, hkBaseObject {
    int32_t field_48;
    __m128 field_50;
    __m128 scale;
    __m128 offset;
    const float* transform;
    void* child;
};

void FUN_14153a6c0(void* table, void* source, ScaleAndTransformCollector* collector);
void FUN_141535c00(void* table, void* source, ScaleAndTransformCollector* collector);

inline void RecordTimer(TimerBuffer* timers, const char* label)
{
    if (timers->cursor < timers->end) {
        TimerEntry* __restrict entry = timers->cursor;
        entry->label = label;
        entry->ticks = (uint32_t)__rdtsc();
        timers->cursor = entry + 1;
    }
}

void FUN_1415283b0(Context* context, Source* source, Target* target, Settings* settings, void* first, Flagged* flagged)
{
    TimerBuffer* timers = (TimerBuffer*)TlsGetValue(DAT_145b02f18);
    RecordTimer(timers, "TtCompoundCastRay");

    ScaleAndTransformCollector collector;
    collector.vtable = &DAT_142dbd8c8;
    collector.field_50 = DAT_143828670;
    collector.field_08 = settings->field_28;
    collector.field_38 = flagged;
    collector.field_30 = first;
    collector.field_20 = context->field_08;
    collector.field_48 = 0;
    collector.target = target;
    collector.source = source;
    collector.context = context;
    collector.settings = settings;
    if (flagged->flags & 1)
        FUN_14153a6c0(target->table->field_10, source->field_20, &collector);
    else
        FUN_141535c00(target->table->field_10, source->field_20, &collector);
    collector.vtable = &DAT_142c4a7c0;

    RecordTimer(timers, &DAT_142c630d0);
}
}   // namespace f4m_1415283b0

// @f4 0x141528840
namespace f4m_141528840 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Thread-local slot of the per-thread memory router.
extern unsigned long DAT_145b02960;

struct SimdReal
{
    __m128 real;
    SimdReal() {}
    void operator=(const SimdReal& v) { real = v.real; }
};

// Constant 0.5 in every lane.
extern SimdReal DAT_143828570;

struct Vector4
{
    __m128 quad;
    Vector4() {}
    void operator=(const Vector4& v) { quad = v.quad; }
    void SetAdd(const Vector4& a, const Vector4& b) { quad = _mm_add_ps(a.quad, b.quad); }
    void SetSub(const Vector4& a, const Vector4& b) { quad = _mm_sub_ps(a.quad, b.quad); }
    void SetMul(const Vector4& v, const SimdReal& s) { quad = _mm_mul_ps(v.quad, s.real); }
};

struct Aabb
{
    Vector4 min;
    Vector4 max;
    void GetCenter(Vector4& center) const
    {
        Vector4 sum;
        sum.SetAdd(min, max);
        center.SetMul(sum, DAT_143828570);
    }
    void GetHalfExtents(Vector4& halfExtents) const
    {
        Vector4 extents;
        extents.SetSub(max, min);
        halfExtents.SetMul(extents, DAT_143828570);
    }
};

// Per-thread last-in-first-out allocator used for temporary stack memory.
struct LifoAllocator
{
    const void* const* vtable;
    void* impl;
    int slabSize;
    char* cur;
    char* end;
    char* firstNonLifoEnd;

    void* FUN_141506f20(int numBytes);
    void FUN_141507190(void* p, int numBytes);

    void* Allocate(int numBytes)
    {
        char* p = cur;
        char* next = p + numBytes;
        if (numBytes <= slabSize && next <= end)
        {
            cur = next;
            return p;
        }
        return FUN_141506f20(numBytes);
    }

    void Free(void* p, int numBytes)
    {
        int alignedSize = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(p) + alignedSize == cur && firstNonLifoEnd != p)
            cur = static_cast<char*>(p);
        else
            FUN_141507190(p, alignedSize);
    }
};

struct MemoryRouter
{
    LifoAllocator stack;
};

inline LifoAllocator& GetStackAllocator()
{
    return static_cast<MemoryRouter*>(TlsGetValue(DAT_145b02960))->stack;
}

class MemoryAllocator
{
public:
    virtual ~MemoryAllocator();
    virtual void* BlockAlloc(int numBytes);
    virtual void BlockFree(void* p, int numBytes);
    virtual void* BufAlloc(int& numBytes);
    virtual void BufFree(void* p, int numBytes);
};

// Heap allocator used by containers.
extern MemoryAllocator DAT_14382a4d0;

// Growable array of 16-bit values on the container heap.
struct UInt16Array
{
    uint16_t* data;
    int size;
    int capacityAndFlags;

    UInt16Array() : data(0), size(0), capacityAndFlags(0x80000000) {}

    void Destroy()
    {
        size = 0;
        if (capacityAndFlags >= 0)
        {
            MemoryAllocator* allocator = &DAT_14382a4d0;
            allocator->BufFree(data, (capacityAndFlags & 0x3fffffff) * 2);
        }
    }
};

inline void* AllocateStack(int numBytes)
{
    return GetStackAllocator().Allocate(numBytes);
}

inline void DeallocateStack(void* p, int numBytes)
{
    GetStackAllocator().Free(p, numBytes);
}

// Array of node indices whose first block lives on the thread's stack allocator.
struct NodeStack : UInt16Array
{
    uint16_t* localMemory;
    int initialCapacity;

    NodeStack(int capacity)
    {
        initialCapacity = capacity;
        data = static_cast<uint16_t*>(AllocateStack((capacity * 2 + 127) & ~127));
        capacityAndFlags = capacity | 0x80000000;
        localMemory = data;
    }

    void ReleaseLocalMemory()
    {
        if (localMemory == data)
            size = 0;
        DeallocateStack(localMemory, (initialCapacity * 2 + 127) & ~127);
    }
};

struct DynamicTree;
struct ClosestCollector;

// Query state for the closest-node search of an AABB against the tree.
struct AabbClosestQuery
{
    ClosestCollector* collector;
    Aabb aabb;
    Vector4 center;
    Vector4 halfExtents;
    SimdReal distance;
    int hits;
};

void FUN_141538ba0(const DynamicTree* tree, NodeStack& stack, AabbClosestQuery& query);

SimdReal FUN_141528840(const DynamicTree* tree, const Aabb& aabb, ClosestCollector* collector, const SimdReal& maxDistance)
{
    AabbClosestQuery query;
    query.collector = collector;
    aabb.GetCenter(query.center);
    aabb.GetHalfExtents(query.halfExtents);
    query.aabb = aabb;
    query.hits = 0;
    query.distance = maxDistance;
    NodeStack stack(64);
    FUN_141538ba0(tree, stack, query);
    // The stack has no destructor: release its block, then the array.
    stack.ReleaseLocalMemory();
    stack.Destroy();
    return query.distance;
}
}   // namespace f4m_141528840

// @f4 0x1415289d0
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1415289d0 {
// hkcdDynamicTree::Tree<DynamicStorage16>::collectLeavesWithCollector<UpdateNodeToLeafMapping>: walk the leaves
// under a node left to right without a stack and record each leaf's node index in the shape instance it refers to.
// Havok 2014.1 unit: /Ox /Ob1 /Oi /Ot /GF /MD /GS- /fp:fast /GR.
#define HK_DISABLE_MATH_CONSTRUCTORS

class hkcdDynamicTree
{
public:
    // Private stand-in for the 32-byte node with 16-bit links: an AABB whose minimum's w holds the parent and
    // whose maximum's w holds the two children (a leaf has no first child and keeps its data in the second).
    struct Node16
    {
        hkReal m_min[3];
        hkUint16 m_parent;
        hkUint16 m_pad;
        hkReal m_max[3];
        hkUint16 m_children[2];
    };

    struct DynamicStorage16
    {
        typedef hkUint16 Index;
        typedef Node16 Node;

        __forceinline const Node& getNode(Index i) const { return m_nodes[i]; }

        Node* m_nodes;
    };

    template <typename STORAGE>
    class Tree : public STORAGE
    {
    public:
        typedef typename STORAGE::Index Index;

        __forceinline bool isInternal(Index i) const { return this->getNode(i).m_children[0] != 0; }
        __forceinline Index getChild(Index i, int c) const { return this->getNode(i).m_children[c]; }
        __forceinline Index getParent(Index i) const { return this->getNode(i).m_parent; }

        // Private stand-in: the next node of a left-to-right walk under root (0 when done).
        __forceinline Index nextLeftNode(Index root, Index node) const
        {
            if (isInternal(node))
            {
                return getChild(node, 0);
            }
            Index prev = node;
            Index parent = this->getNode(node).m_parent;
            while (parent != root && getChild(parent, 1) == prev)
            {
                prev = parent;
                parent = this->getNode(parent).m_parent;
            }
            Index next = parent ? getChild(parent, 1) : prev;
            if (parent == root && next == prev)
            {
                return 0;
            }
            return next;
        }

        template <typename COLLECTOR>
        void collectLeavesWithCollector(Index node, COLLECTOR& collector) const;
    };
};

// Private stand-in: only the instance array (+0x60, 0x80-byte instances) is touched here.
struct hknpDynamicCompoundShapeInstanceStandIn
{
    hkUint8 m_pad0[0x3c];
    hkUint32 m_leafIndex;
    hkUint8 m_pad40[0x40];
};

class hknpDynamicCompoundShape
{
public:
    hkUint8 m_pad0[0x60];
    hknpDynamicCompoundShapeInstanceStandIn* m_instances;
};

struct hknpDynamicCompoundShapeInternals
{
    // Private stand-in: stores each leaf's node index (tagged 0x3f000000) in the instance the leaf refers to.
    struct UpdateNodeToLeafMapping
    {
        template <typename TREE>
        __forceinline void append(const TREE& tree, typename TREE::Index leaf)
        {
            const hkInt16 instanceId = (hkInt16)tree.getChild(leaf, 1);
            m_shape->m_instances[instanceId].m_leafIndex = leaf | 0x3f000000;
        }

        hknpDynamicCompoundShape* m_shape;
    };
};

typedef hkcdDynamicTree::Tree<hkcdDynamicTree::DynamicStorage16> hkcdDynamicTree16;

// src: PC_PDB_2019 0x1415289d0
template <>
template <>
void hkcdDynamicTree16::collectLeavesWithCollector<hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping>(Index node, hknpDynamicCompoundShapeInternals::UpdateNodeToLeafMapping& collector) const
{
    if (node)
    {
        if (isInternal(node))
        {
            const Index parent = node;
            node = getChild(parent, 0);
            while (node)
            {
                if (!isInternal(node))
                {
                    collector.append(*this, node);
                }
                const Index next = nextLeftNode(parent, node);
                node = next;
            }
        }
        else
        {
            collector.append(*this, node);
        }
    }
}
}   // namespace f4m_1415289d0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x141528ec0
namespace f4m_141528ec0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void bufFree(void* pointer, int32_t bytes);
};

struct hkContainerHeapAllocator {
    __forceinline hkMemoryAllocator& Get() {
        return *reinterpret_cast<hkMemoryAllocator*>(this);
    }

    void* vtable;
};

extern hkContainerHeapAllocator DAT_14382a4d0;

template <class T>
struct hkArray {
    __forceinline ~hkArray() {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0) {
            DAT_14382a4d0.Get().bufFree(data, (capacityAndFlags & 0x3fffffff) * sizeof(T));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }

    T* data;
    int32_t size;
    int32_t capacityAndFlags;
};

struct Section {
    hkArray<uint16_t> indices;
    uint8_t unk10[0x30];
};

// Destroys count sections, last first.
void FUN_141528ec0(Section* sections, int32_t count) {
    for (int32_t i = count - 1; i >= 0; --i) {
        sections[i].~Section();
    }
}
}   // namespace f4m_141528ec0

// @f4 0x141528f40
namespace f4m_141528f40 {
class FUN_141528f40_Allocator {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Free(void* block, uint32_t size);
};

extern FUN_141528f40_Allocator DAT_14382a4d0;

struct FUN_141528f40_Element {
    void* data;
    uint32_t unknown8;
    uint32_t capacity;
    char unknown10[8];

    void Clear()
    {
        unknown8 = 0;
        if ((int)capacity >= 0) {
            FUN_141528f40_Allocator* allocator = &DAT_14382a4d0;
            allocator->Free(data, (capacity & 0x3fffffff) * 2);
        }
        data = 0;
        capacity = 0x80000000;
    }
};

// Clears the first count elements, last to first, freeing each one's heap block.
void FUN_141528f40(FUN_141528f40_Element* elements, int count)
{
    for (int index = count - 1; index >= 0; index--) {
        elements[index].Clear();
    }
}
}   // namespace f4m_141528f40
