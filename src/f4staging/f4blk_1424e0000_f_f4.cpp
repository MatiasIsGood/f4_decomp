// src/f4staging/f4blk_1424e0000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x1424ef460
namespace f4m_1424ef460 {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4b9d0[];
extern const void* DAT_142c496c8[];

// A reference-counted object whose count sits at 0x08.  src: RTTI layout of NiRefObject (modding community)
class Unknown1424ef460Object {
public:
    virtual ~Unknown1424ef460Object();

    uint32_t refCount;
};

// Holds a reference to an Unknown1424ef460Object.
class Unknown1424ef460Ref {
public:
    Unknown1424ef460Ref(const Unknown1424ef460Ref& other) : object(other.object)
    {
        if (object) {
            _InterlockedIncrement(reinterpret_cast<long*>(&object->refCount));
        }
    }
    ~Unknown1424ef460Ref()
    {
        Unknown1424ef460Object* held = object;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount))) {
            delete held;
        }
    }

    Unknown1424ef460Object* object;
};

// An item of the array: a held object whose pointer carries a flag in its lowest bit.
struct Unknown1424ef460Item {
    Unknown1424ef460Item(const Unknown1424ef460Ref& ref, bool flag) : ref(ref)
    {
        Bits() &= ~static_cast<uintptr_t>(1);
        Bits() |= static_cast<uintptr_t>(flag);
    }

    uintptr_t& Bits() { return *reinterpret_cast<uintptr_t*>(&ref.object); }

    Unknown1424ef460Ref ref;
};

// The allocator of a BSTSmallArray with room for one item in place: the top bit of the capacity word says the item
// is in the local buffer.  src: RTTI (BSTSmallArrayHeapAllocator)
struct Unknown1424ef460Allocator {
    uint32_t capacity;
    union {
        void* heapData;
        uint64_t localData;
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8>>, its vtable set by hand.
struct Unknown1424ef460Functor {
    const void* const* vtable;
    Unknown1424ef460Allocator* allocator;
};

inline void Unknown1424ef460Construct(Unknown1424ef460Item* item, Unknown1424ef460Ref ref, bool flag)
{
    new (item) Unknown1424ef460Item(ref, flag);
}

// A BSTSmallArray of flagged references.
class Unknown1424ef460 {
public:
    Unknown1424ef460Item* Data()
    {
        void* items;
        if (allocator.capacity & 0x80000000) {
            items = &allocator.heapData;
        } else {
            items = allocator.heapData;
        }
        return static_cast<Unknown1424ef460Item*>(items);
    }
    Unknown1424ef460Item& operator[](uint32_t index) { return Data()[index]; }

    uint32_t FUN_1424ef460(Unknown1424ef460Ref ref, bool flag);

    Unknown1424ef460Allocator allocator;
    BSTArrayBase base;
};

// Adds a flagged reference at the end; returns its index.
uint32_t Unknown1424ef460::FUN_1424ef460(Unknown1424ef460Ref ref, bool flag)
{
    Unknown1424ef460Functor functor;
    functor.vtable = DAT_142c4b9d0;
    functor.allocator = &allocator;
    uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity & 0x7fffffff, 8);
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        Unknown1424ef460Construct(&(*this)[index], ref, flag);
    }
    return index;
}
}   // namespace f4m_1424ef460

// @f4 0x1424ef550
namespace f4m_1424ef550 {
// src: PC_PDB_2019 0x1424ef550

class MovementArbiter;
struct BSTSmartPointerIntrusiveRefCount {};

class MovementControllerAI {
public:
    class ActiveArbiterSmartPtr {
    public:
        unsigned __int64 m_value;
    };
};

struct RefCountedBase {
    void** vtbl;
    volatile long refCount;
};

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
    BSTSmartPointer() throw() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& o) throw() : pPtr(o.pPtr) {
        if (pPtr) _InterlockedIncrement(&((RefCountedBase*)pPtr)->refCount);
    }
    ~BSTSmartPointer() throw() {
        T* p = pPtr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

template <unsigned int NBytes>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heapBuffer;
        char inlineBuffer[NBytes];
    };
    __forceinline void* Data() const {
        return (capacity & 0x80000000u) ? (void*)inlineBuffer : heapBuffer;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class T1, class T2>
    uint32_t Add(T1 aP0, T2 aP1);
};

extern "C" { extern char DAT_142c496c8[]; }

// src: PC_PDB_2019 0x1424ef550
template <class T, class Allocator>
template <class T1, class T2>
uint32_t BSTArray<T, Allocator>::Add(T1 aP0, T2 aP1)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<16> > functor(
        (BSTSmallArrayHeapAllocator<16>*)this);
    uint32_t index = ((BSTArrayBase*)((char*)this + 24))->AddUninitialized(
        functor, ((BSTSmallArrayHeapAllocator<16>*)this)->capacity & 0x7fffffffu, 8);
    *(void**)&functor = (void*)DAT_142c496c8;
    if (index != (uint32_t)-1) {
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount> value(aP0);
        BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>* pv = &value;
        MovementControllerAI::ActiveArbiterSmartPtr* item =
            (MovementControllerAI::ActiveArbiterSmartPtr*)((BSTSmallArrayHeapAllocator<16>*)this)->Data() + index;
        if (item) {
            item->m_value = (unsigned __int64)pv->pPtr;
            if (pv->pPtr) _InterlockedIncrement(&((RefCountedBase*)pv->pPtr)->refCount);
            item->m_value &= ~1ull;
            item->m_value |= (unsigned char)aP1;
        }
    }
    return index;
}

template uint32_t BSTArray<MovementControllerAI::ActiveArbiterSmartPtr, BSTSmallArrayHeapAllocator<16> >::Add<BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool>(BSTSmartPointer<MovementArbiter, BSTSmartPointerIntrusiveRefCount>, bool);
}   // namespace f4m_1424ef550
