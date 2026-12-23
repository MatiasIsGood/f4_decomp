// src/f4staging/f4blk_140280000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x1402881a0
namespace f4m_1402881a0 {
// An interned string handle.  src: modding community (BSFixedString)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* data;
};

struct CountedObject {
    uint8_t unk00[0x18];
    volatile long refCount;
};

struct CountedPtr {
    CountedPtr(const CountedPtr& other) : object(other.object) {
        CountedObject* held = other.object;
        if (held) {
            _InterlockedIncrement(&held->refCount);
        }
        object = held;
    }

    CountedObject* object;
};

struct NamedBinding {
    NamedBinding(const BSFixedString& name, const CountedPtr& target, void* value) : name(name), target(target), value(value) {}

    BSFixedString name;
    CountedPtr target;
    void* value;
};

// Constructs a binding in place.
void FUN_1402881a0(NamedBinding* where, void* value, const BSFixedString& name, const CountedPtr& target) {
    if (where) {
        new (where) NamedBinding(name, target, value);
    }
}
}   // namespace f4m_1402881a0

// @f4 0x140288d40
namespace f4m_140288d40 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c543e0[];
extern const void* DAT_142c496c8[];

class BSNavmeshInfo;
class BSPathingCell;
class MovementMessage;
class Unknown140288d40NavmeshArray;

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& aRHS);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown140288d40NavmeshArray* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a virtual path.  src: PC_PDB_2019 BSVirtualPathingNode
class BSVirtualPathingNode {
public:
    BSVirtualPathingNode(const BSPathingLocation& aLocation);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
};

// The allocator of a BSTSmallArray with room for 112 bytes in place: the top bit of the capacity word says the items
// are in the local buffer.  src: PC_PDB_2019 BSTSmallArrayHeapAllocator<112>
struct Unknown140288d40Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData[14];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<112>>, its vtable set by hand.
struct Unknown140288d40Functor {
    const void* const* vtable;
    Unknown140288d40Allocator* allocator;
};

// A BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >.
template <class T>
class Unknown140288d40Array {
public:
    T* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<T*>(items);
    }

    template <class A>
    void Construct(uint32_t index, A aArg)
    {
        new (Data() + index) T(aArg);
    }

    // Appends a node built from the argument and returns its index, or -1 when the array could not grow.
    // src: PC_PDB_2019 0x140288d40 (BSTArray<BSVirtualPathingNode,BSTSmallArrayHeapAllocator<112> >::Add<BSPathingLocation>)
    template <class A>
    uint32_t FUN_140288d40(A aP0)
    {
        Unknown140288d40Functor functor;
        functor.vtable = DAT_142c543e0;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            Construct(index, aP0);
        }
        return index;
    }

    Unknown140288d40Allocator allocator;
    BSTArrayBase base;
};

static_assert(sizeof(BSPathingLocation) == 48, "BSPathingLocation");
static_assert(sizeof(BSVirtualPathingNode) == 56, "BSVirtualPathingNode");
static_assert(sizeof(Unknown140288d40Allocator) == 120, "allocator");

template uint32_t Unknown140288d40Array<BSVirtualPathingNode>::FUN_140288d40<BSPathingLocation>(BSPathingLocation aP0);
}   // namespace f4m_140288d40
