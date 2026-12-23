// src/f4staging/f4blk_142550000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x142556ee0
namespace f4m_142556ee0 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> > and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_143036148[];
extern const void* DAT_142c496c8[];

// The core of BSTSmallArrayHeapAllocator: the capacity with a "local storage" flag in the top bit.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
class BSTSmallArrayHeapAllocatorCore {
public:
    uint32_t capacityAndFlag;
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<576> >, its vtable set by hand.
struct Unknown142556ee0Functor {
    const void* const* vtable;
    BSTSmallArrayHeapAllocatorCore* allocator;
};

class BSNavmeshInfo;
class BSPathingCell;
class MovementMessage;

// The zero point (NiPoint3::ZERO).
extern const NiPoint3 DAT_145c08da0;

// A place on the navmeshes.  src: PC_PDB_2019 BSPathingLocation (layout), f4decomp_symbols.json (constructor, destructor)
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);
    ~BSPathingLocation();

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const void* pNavMeshes;
    BSPathingCell* spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// A node of a path.  src: PC_PDB_2019 BSPathingNode (layout), f4decomp_symbols.json (constructor)
class BSPathingNode {
public:
    BSPathingNode(const BSPathingLocation& location, const NiPoint3& tangent);

    BSPathingLocation Location;
    MovementMessage* spActionAtNode;
    NiPoint3 Tangent;
};

// A BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >.
class Unknown142556ee0Array {
public:
    BSPathingNode* GetData()
    {
        BSPathingNode* pData;
        if (allocator.capacityAndFlag & 0x80000000) {
            pData = reinterpret_cast<BSPathingNode*>(&local);
        } else {
            pData = heap;
        }
        return pData;
    }

    void ConstructItem(uint32_t index, BSPathingLocation a0) { new (&GetData()[index]) BSPathingNode(a0, DAT_145c08da0); }

    // BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::Add<BSPathingLocation>  src: PC_PDB_2019 0x142556ee0
    uint32_t FUN_142556ee0(BSPathingLocation aP0);

    BSTSmallArrayHeapAllocatorCore allocator;
    union {
        BSPathingNode* heap;
        uint8_t local[576];
    };
    BSTArrayBase base;
};

// Adds a node at aP0.
uint32_t Unknown142556ee0Array::FUN_142556ee0(BSPathingLocation aP0)
{
    Unknown142556ee0Functor functor;
    functor.vtable = DAT_143036148;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacityAndFlag & 0x7fffffff, sizeof(BSPathingNode));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        ConstructItem(index, aP0);
    }
    return index;
}
}   // namespace f4m_142556ee0

// @f4 0x142556fb0
namespace f4m_142556fb0 {
class BSPathingLocation {
public:
    BSPathingLocation(const BSPathingLocation& other);
    ~BSPathingLocation();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

struct BSTSmartPointerIntrusiveRefCount {};

class MovementMessage {
public:
    virtual ~MovementMessage();
    uint32_t refCount;
};

template <class T, class RefPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;

    BSTSmartPointer(const BSTSmartPointer& other) : pPtr(other.pPtr) {
        if (pPtr) {
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->refCount));
        }
    }

    ~BSTSmartPointer() {
        T* ptr = pPtr;
        if (ptr && _InterlockedDecrement(reinterpret_cast<long*>(&ptr->refCount)) == 0) {
            delete ptr;
        }
    }
};

class BSPathingNode {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
};

template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[Size];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class P0, class P1>
    unsigned int Add(P0 aP0, P1 aP1);

private:
    template <class P0, class P1>
    void ConstructItems(unsigned int index, unsigned int count, P0 aP0, P1 aP1);
};

// src: PC_PDB_2019 0x142556fb0
template <class T, class Allocator>
template <class P0, class P1>
unsigned int BSTArray<T, Allocator>::Add(P0 aP0, P1 aP1) {
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
    if (index != 0xFFFFFFFFu) {
        ConstructItems(index, 1, aP0, aP1);
    }
    return index;
}

template unsigned int BSTArray<BSPathingNode, BSTSmallArrayHeapAllocator<576> >::Add<BSPathingLocation, BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> >(BSPathingLocation, BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount>);
}   // namespace f4m_142556fb0
