// src/f4staging/f4blk_140aa0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <cstdint>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140aa0030
namespace f4m_140aa0030 {
extern void* DAT_145a65b10;
extern const void* const DAT_142c4b900[];
void FUN_140a9d180(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfQuickContainerStateRequiresUpdate; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfQuickContainerStateRequiresUpdate(void* object, uint32_t flags) {
    FUN_140a9d180(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b10 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa0030

// @f4 0x140aa00a0
namespace f4m_140aa00a0 {
extern void* DAT_145a65b38;
extern const void* const DAT_142c4b900[];
void FUN_140a9d220(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* allocator, int* initializationState);
void FUN_141b0f2e0(void* allocator, void* storage, bool aligned);

// src: RTTI EventSourceOfRolloverSuppressedEvent; REASONED destroys the object and conditionally releases its storage.
void* DeleteEventSourceOfRolloverSuppressedEvent(void* object, uint32_t flags) {
    FUN_140a9d220(static_cast<unsigned char*>(object) + 0x10);
    *static_cast<const void* const**>(object) = DAT_142c4b900;
    DAT_145a65b38 = nullptr;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140aa00a0

// @f4 0x140aa0110
namespace f4m_140aa0110 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a9da60(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aa0110(void* apArg1, int apArg2)
{
    FUN_140a9da60(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140aa0110

// @f4 0x140aa0170
namespace f4m_140aa0170 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140a90060(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_140aa0170(void* apArg1, int apArg2)
{
    FUN_140a90060(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_140aa0170

// @f4 0x140aa01d0
namespace f4m_140aa01d0 {
class MemoryManager
{
    friend class InventoryUserUIInterfaceEntry;

public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

extern MemoryManager DAT_1438cc980;     // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;      // uiinitFence

namespace InventoryInterface
{
    class Handle
    {
    public:
        ~Handle() throw();

        uint32_t id;
    };
}

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate() throw();

    uint32_t uiCapacity;        // 0x00 (bit 31: local storage)
    char pad04[4];
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* QBuffer() { return (uiCapacity & 0x80000000) ? (void*)Local : Heap; }

    union
    {
        void* Heap;
        char Local[N];
    };
};

// BSTArrayBase with its out-of-line (protected) destructor 0x141b10fc0.
class BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
public:
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTSmallArray() throw()
    {
        if (this->QBuffer())
        {
            this->Deallocate();
            this->size = 0;
        }
    }
};

class InventoryUserUIInterfaceEntry
{
public:
    static void operator delete(void* apMemory)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(apMemory, false);
    }

    void* FUN_140aa01d0(uint32_t auiFlags);

    InventoryInterface::Handle hInvHandle;              // 0x00
    BSTSmallArray<unsigned short, 4> usStackIndexA;     // 0x08
};

// src: PC_PDB_2019 0x140aa01d0 (InventoryUserUIInterfaceEntry::`scalar deleting destructor')
void* InventoryUserUIInterfaceEntry::FUN_140aa01d0(uint32_t auiFlags)
{
    this->InventoryUserUIInterfaceEntry::~InventoryUserUIInterfaceEntry();
    if (auiFlags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_140aa01d0

// @f4 0x140aa0280
namespace f4m_140aa0280 {
extern void* DAT_142c4b9d0;
extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_140aa0280 {
    void* vftable;
    void* allocator;
};

struct SmallArray_140aa0280 {
    uint32_t m_o0;
    uint32_t m_pad;
    uint16_t* m_o8;
    uint8_t m_o10;
};

uint32_t FUN_140aa0280(SmallArray_140aa0280* pThis, uint16_t* pVal) {
    Functor_140aa0280 functor;
    functor.vftable = &DAT_142c4b9d0;
    functor.allocator = pThis;

    uint32_t idx = FUN_141b10d80(&pThis->m_o10, &functor, pThis->m_o0 & 0x7FFFFFFF, 2);
    if (idx != 0xFFFFFFFF) {
        uint16_t* pData = (pThis->m_o0 & 0x80000000) ? (uint16_t*)&pThis->m_o8 : pThis->m_o8;
        uint16_t* pElem = pData + idx;
        if (pElem) {
            *pElem = *pVal;
        }
    }
    return idx;
}
}   // namespace f4m_140aa0280

// @f4 0x140aa0300
namespace f4m_140aa0300 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa0300(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0300

// @f4 0x140aa0360
namespace f4m_140aa0360 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa0360(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0360

// @f4 0x140aa03c0
namespace f4m_140aa03c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa03c0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa03c0

// @f4 0x140aa0420
namespace f4m_140aa0420 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa0420(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0420

// @f4 0x140aa0480
namespace f4m_140aa0480 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa0480(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0480

// @f4 0x140aa04e0
namespace f4m_140aa04e0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa04e0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa04e0

// @f4 0x140aa0540
namespace f4m_140aa0540 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa0540(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0540

// @f4 0x140aa05a0
namespace f4m_140aa05a0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa05a0(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa05a0

// @f4 0x140aa0600
namespace f4m_140aa0600 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa0600(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0600

// @f4 0x140aa0660
namespace f4m_140aa0660 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140aa0660(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140aa0660

// @f4 0x140aa06c0
namespace f4m_140aa06c0 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator
{
    BSTArrayBase count;
};

// Appends a pointer and hands back its index.
uint32_t FUN_140aa06c0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->count.AddUninitialized(allocator, available, sizeof(value));
    new (array->elements + index) void*(value);
    return index;
}
}   // namespace f4m_140aa06c0

// @f4 0x140aa0720
namespace f4m_140aa0720 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator::Deallocate)
class BSScrapArrayAllocator {
public:
    void* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140aa0720Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown140aa0720Stack;
class Unknown140aa0720Indices;

// BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> >::BSTArray(const BSTArray&)  src: f4decomp_symbols.json
void FUN_140a9a000(Unknown140aa0720Indices* array, const Unknown140aa0720Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: up to four indices kept in place, more on the heap.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown140aa0720Indices {
public:
    Unknown140aa0720Indices(const Unknown140aa0720Indices& other) { FUN_140a9a000(this, &other); }

    uint32_t capacityAndFlag;
    void* heapOrLocal;
    BSTArrayBase base;
};

// An inventory stack and the indices that belong to it.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown140aa0720Tuple {
    Unknown140aa0720Tuple(const Unknown140aa0720Tuple& other) : first(other.first), second(other.second) {}

    const Unknown140aa0720Stack* first;
    Unknown140aa0720Indices second;
};

// A BSScrapArray of stack/index pairs.
class Unknown140aa0720Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // Adds a copy of aValue and returns its index.
    // src: PC_PDB_2019 0x140aa0720 (BSTArray<BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >,BSScrapArrayAllocator>::Add)
    uint32_t FUN_140aa0720(const Unknown140aa0720Tuple& aValue);
};

uint32_t Unknown140aa0720Array::FUN_140aa0720(const Unknown140aa0720Tuple& aValue)
{
    Unknown140aa0720Functor functor;
    functor.vtable = DAT_142c49db8;
    functor.allocator = this;
    uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown140aa0720Tuple));
    functor.vtable = DAT_142c496c8;
    if (index != 0xffffffff) {
        new (static_cast<Unknown140aa0720Tuple*>(pBuffer) + index) Unknown140aa0720Tuple(aValue);
    }
    return index;
}
}   // namespace f4m_140aa0720

// @f4 0x140aa07b0
namespace f4m_140aa07b0 {
extern void* DAT_142d18d38;
extern void* DAT_142c496c8;
extern uint32_t __fastcall FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void __fastcall FUN_140aece30(void* a1, void* a2);

struct Functor_140aa07b0 {
    void* m_o0;
    void* m_o8;
};

uint32_t __fastcall FUN_140aa07b0(void* pThis, void* a2) {
    Functor_140aa07b0 functor;
    functor.m_o0 = &DAT_142d18d38;
    functor.m_o8 = pThis;
    uint32_t cap = *reinterpret_cast<uint32_t*>(pThis) & 0x7fffffffu;
    uint32_t idx = FUN_141b10d80(static_cast<uint8_t*>(pThis) + 0x80, &functor, cap, 0x18);
    functor.m_o0 = &DAT_142c496c8;
    uint8_t* base = (*reinterpret_cast<uint32_t*>(pThis) & 0x80000000u)
        ? (static_cast<uint8_t*>(pThis) + 8)
        : *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pThis) + 8);
    uint8_t* elem = base + static_cast<uint64_t>(idx) * 0x18;
    if (elem) {
        FUN_140aece30(elem, a2);
    }
    return idx;
}
}   // namespace f4m_140aa07b0

// @f4 0x140aa08d0
namespace f4m_140aa08d0 {
// BSTArrayBase::InsertUninitialized, bound by address (the shared BSTArrayBase does not declare it yet).
struct BSTArrayBaseInsert : BSTArrayBase {
    bool FUN_141b10e10(const IAllocatorFunctor& arFunctor, void* apBuffer, unsigned int auiAllocSize, unsigned int auiIndex,
                       unsigned int auiElemSize) throw();
};

template <unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned int capacity;
    union {
        void* heap;
        unsigned char local[N];
    } storage;
    void* GetData() { return (capacity & 0x80000000u) ? storage.local : storage.heap; }
    unsigned int GetCapacity() const { return capacity & 0x7fffffffu; }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBaseInsert {
public:
    T& operator[](unsigned int i) { return static_cast<T*>(this->GetData())[i]; }
    void Insert(unsigned int auiIndex, const T& arValue) {
        if (FUN_141b10e10(BSTArrayAllocatorFunctor<Allocator>(this), this->GetData(), this->GetCapacity(), auiIndex, sizeof(T)))
            new (&static_cast<T*>(this->GetData())[auiIndex]) T(arValue);
    }
};

template <class T, unsigned N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> > {};

template <class T, class Allocator>
__forceinline unsigned int BinarySearch(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = ~0u;
    bool bFound = false;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned int>(middle)];
            if (!(arValue > element)) {
                if (element > arValue) {
                    high = middle - 1;
                } else {
                    index = middle;
                    bFound = true;
                }
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    return bFound ? index : ~0u;
}

template <class T, class Allocator>
__forceinline unsigned int SortedInsert(BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = ~0u;
    if (arArray.size == 0) {
        index = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && index == ~0u) {
            int middle = low + ((high - low) >> 1);
            const T& element = arArray[static_cast<unsigned int>(middle)];
            if (!(arValue > element)) {
                if (element > arValue)
                    high = middle - 1;
                else
                    index = middle;
            } else {
                low = middle + 1;
            }
        }
        if (index == ~0u)
            index = low;
    }
    if (index != ~0u)
        arArray.Insert(index, arValue);
    return index;
}

namespace InventoryInterface {
struct Handle {
    unsigned int id;
};
}

class InventoryUserUIInterfaceEntry {
public:
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
    void AddStackID(unsigned int auiStackID);
};

// src: PC_PDB_2019 0x140aa08d0
void InventoryUserUIInterfaceEntry::AddStackID(unsigned int auiStackID)
{
    unsigned short usStackID = static_cast<unsigned short>(auiStackID);
    if (BinarySearch(usStackIndexA, usStackID) == ~0u)
        SortedInsert(usStackIndexA, usStackID);
}
}   // namespace f4m_140aa08d0

// @f4 0x140aa0a60
namespace f4m_140aa0a60 {
extern const void* const DAT_142c4b9d0[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize2(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142c4b9d0, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x2);
}
}   // namespace f4m_140aa0a60

// @f4 0x140aa0aa0
namespace f4m_140aa0aa0 {
struct BSTEventSinkInvInterfaceStateChangeEvent;  // BSTEventSink<InvInterfaceStateChangeEvent>

// BSTArray<BSTEventSink<InvInterfaceStateChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkInvInterfaceStateChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkInvInterfaceStateChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkInvInterfaceStateChangeEvent*));
}
}   // namespace f4m_140aa0aa0

// @f4 0x140aa0ae0
namespace f4m_140aa0ae0 {
struct BSTEventSinkOpenContainerMenuEventData;  // BSTEventSink<OpenContainerMenuEventData>

// BSTArray<BSTEventSink<OpenContainerMenuEventData>*, BSTArrayHeapAllocator>
struct BSTEventSinkOpenContainerMenuEventDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkOpenContainerMenuEventDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkOpenContainerMenuEventData*));
}
}   // namespace f4m_140aa0ae0

// @f4 0x140aa0b20
namespace f4m_140aa0b20 {
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent;  // BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<BlockPipboyOpeningEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa0b20

// @f4 0x140aa0b60
namespace f4m_140aa0b60 {
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent;  // BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<IsPipboyActiveEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventIsPipboyActiveEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa0b60

// @f4 0x140aa0ba0
namespace f4m_140aa0ba0 {
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent;  // BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<RolloverSuppressedEvent>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSTValueRequestEventRolloverSuppressedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSTValueRequestEventRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa0ba0

// @f4 0x140aa0be0
namespace f4m_140aa0be0 {
struct BSTEventSinkBlockPipboyOpeningEvent;  // BSTEventSink<BlockPipboyOpeningEvent>

// BSTArray<BSTEventSink<BlockPipboyOpeningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlockPipboyOpeningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBlockPipboyOpeningEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBlockPipboyOpeningEvent*));
}
}   // namespace f4m_140aa0be0

// @f4 0x140aa0c20
namespace f4m_140aa0c20 {
struct BSTEventSinkIsPipboyActiveEvent;  // BSTEventSink<IsPipboyActiveEvent>

// BSTArray<BSTEventSink<IsPipboyActiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkIsPipboyActiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkIsPipboyActiveEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkIsPipboyActiveEvent*));
}
}   // namespace f4m_140aa0c20

// @f4 0x140aa0c60
namespace f4m_140aa0c60 {
struct BSTEventSinkMenuModeChangeEvent;  // BSTEventSink<MenuModeChangeEvent>

// BSTArray<BSTEventSink<MenuModeChangeEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkMenuModeChangeEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkMenuModeChangeEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkMenuModeChangeEvent*));
}
}   // namespace f4m_140aa0c60

// @f4 0x140aa0ca0
namespace f4m_140aa0ca0 {
struct BSTEventSinkQuickContainerStateRequiresUpdate;  // BSTEventSink<QuickContainerStateRequiresUpdate>

// BSTArray<BSTEventSink<QuickContainerStateRequiresUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkQuickContainerStateRequiresUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkQuickContainerStateRequiresUpdatePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkQuickContainerStateRequiresUpdate*));
}
}   // namespace f4m_140aa0ca0

// @f4 0x140aa0ce0
namespace f4m_140aa0ce0 {
struct BSTEventSinkRolloverSuppressedEvent;  // BSTEventSink<RolloverSuppressedEvent>

// BSTArray<BSTEventSink<RolloverSuppressedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRolloverSuppressedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkRolloverSuppressedEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkRolloverSuppressedEvent*));
}
}   // namespace f4m_140aa0ce0

// @f4 0x140aa0d20
namespace f4m_140aa0d20 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T*>::AddUninitialized, one instance of the template). Makes room for one more
// item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140aa0d20(ScrapPointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140aa0d20

// @f4 0x140aa0d60
namespace f4m_140aa0d60 {
// A BSTArray of 0x20-byte items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapArray20 : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name (BSScrapArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x20-byte item through the scrap allocator's functor and returns its index, or -1.
uint32_t FUN_140aa0d60(ScrapArray20* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, 0x20);
}
}   // namespace f4m_140aa0d60

// @f4 0x140aa0da0
namespace f4m_140aa0da0 {
extern const void* const DAT_142d18d38[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize18(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142d18d38, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x80)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x18);
}
}   // namespace f4m_140aa0da0

// @f4 0x140aa0de0
namespace f4m_140aa0de0 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_140aa0de0(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 120); }
}   // namespace f4m_140aa0de0

// @f4 0x140aa0df0
namespace f4m_140aa0df0 {
void FUN_141b119a0(void*, void*, void*, int);

void FUN_140aa0df0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b119a0(apArg1, apArg2, apArg3, 0x78);
}
}   // namespace f4m_140aa0df0

// @f4 0x140aa0e00
namespace f4m_140aa0e00 {
struct Request {
    uint8_t value;
    uint8_t hasValue;
};

struct Registry {
    char field_00[8];
};

struct Manager {
    char field_00[0x10];
    Registry registry;
};

struct LockedObject {
    char field_00[8];
    uint8_t value;
    uint8_t hasValue;
    char field_0a[2];
    BSSpinLock lock;
};

extern Manager* DAT_145a65b40;
extern char DAT_145a65e60;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a9bc30(void* table, char* name);
void FUN_140aa2ee0(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140aa0e00(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65b40)
            DAT_145a65b40 = FUN_140a9bc30(&DAT_145a65e60, DAT_1458cec18 + 0x10);
        FUN_140aa2ee0(&DAT_145a65b40->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65b40)
            DAT_145a65b40 = FUN_140a9bc30(&DAT_145a65e60, DAT_1458cec18 + 0x10);
        FUN_140aa2ee0(&DAT_145a65b40->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140aa0e00
