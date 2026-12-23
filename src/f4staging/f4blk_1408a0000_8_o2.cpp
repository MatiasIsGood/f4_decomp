// src/f4staging/f4blk_1408a0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x1408a8040
namespace f4m_1408a8040 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c496c8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1408a8040(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c496c8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1408a8040

// @f4 0x1408a8090
namespace f4m_1408a8090 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1408a8090(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1408a8090

// @f4 0x1408a80f0
namespace f4m_1408a80f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_1408a80f0(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_1408a80f0

// @f4 0x1408a8150
namespace f4m_1408a8150 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* FUN_1408a8150(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408a8150

// @f4 0x1408a81c0
namespace f4m_1408a81c0 {
// src: modding community (NiRefObject: virtual destructor, DeleteThis at slot 1, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: modding community (NiPointer: one counted reference)
struct NiPointer {
    NiRefObject* object;
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name (the scalar deleting destructor of a heap-allocated holder of one counted reference,
// written out). Drops the reference, deleting the object when it was the last, and returns the holder's memory to
// the engine heap when bit 0 of flags is set.
NiPointer* FUN_1408a81c0(NiPointer* holder, uint32_t flags)
{
    NiRefObject* object = holder->object;
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        object->DeleteThis();
    }
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(holder, false);
    }
    return holder;
}
}   // namespace f4m_1408a81c0

// @f4 0x1408a8230
namespace f4m_1408a8230 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424891c0(void*, int);

void* FUN_1408a8230(void* apArg1, int apArg2)
{
    FUN_1424891c0(apArg1, apArg2);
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
}   // namespace f4m_1408a8230

// @f4 0x1408a8290
namespace f4m_1408a8290 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct CombatArea;
void FUN_140ffb3a0(CombatArea* area);

struct CombatArea
{
    CombatArea* FUN_1408a8290(uint32_t deletionFlags);
};

CombatArea* CombatArea::FUN_1408a8290(uint32_t deletionFlags)
{
    FUN_140ffb3a0(this);
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1408a8290

// @f4 0x1408a82f0
namespace f4m_1408a82f0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140ffb3a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408a82f0(void* apArg1, int apArg2)
{
    FUN_140ffb3a0(apArg1, apArg2);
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
}   // namespace f4m_1408a82f0

// @f4 0x1408a8350
namespace f4m_1408a8350 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1410bf690(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408a8350(void* apArg1, int apArg2)
{
    FUN_1410bf690(apArg1, apArg2);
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
}   // namespace f4m_1408a8350

// @f4 0x1408a83b0
namespace f4m_1408a83b0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* heap, int* state);
void FUN_141b0f2e0(HeapManager* heap, void* block, bool aligned);

struct Object
{
    void FUN_141001480();
    Object* FUN_1408a83b0(uint32_t flags);
};

// Scalar deleting destructor: destroys the object and frees it when bit 0 of the flags is set.
Object* Object::FUN_1408a83b0(uint32_t flags)
{
    FUN_141001480();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1408a83b0

// @f4 0x1408a8410
namespace f4m_1408a8410 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_14103e1f0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1408a8410(void* apArg1, int apArg2)
{
    FUN_14103e1f0(apArg1, apArg2);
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
}   // namespace f4m_1408a8410

// @f4 0x1408a8470
namespace f4m_1408a8470 {
struct CombatState; // src: PDB 1.10.155

extern void FUN_14108c860(CombatState *thisPtr); // CombatState::~CombatState // src: PDB 1.10.155
extern void FUN_141b0f450(unsigned char *param1, unsigned int *param2); // MemoryManager::UpdateInitState // src: PDB 1.10.155
extern void FUN_141b0f2e0(void *param1, CombatState *thisPtr, bool param3); // MemoryManager::Deallocate // src: PDB 1.10.155

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

CombatState *FUN_1408a8470(CombatState *thisPtr, int isDeallocate) // src: PDB 1.10.155
{
    FUN_14108c860(thisPtr);
    if (isDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1408a8470

// @f4 0x1408a8500
namespace f4m_1408a8500 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1408a8500(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1408a8500

// @f4 0x1408a8560
namespace f4m_1408a8560 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1408a8560(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1408a8560

// @f4 0x1408a85c0
namespace f4m_1408a85c0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1408a85c0(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1408a85c0

// @f4 0x1408a8620
namespace f4m_1408a8620 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    void* GetData() { return (capacity & 0x80000000) ? (void*)local : heap; }
    uint32_t GetCapacity() const { return capacity & ~0x80000000; }

    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};

struct CombatDelegateBase
{
    void* pObjectPtr[2];    // CombatPtr
    void* pFunction;        // 0x10
};

class CombatDelegateArray : public BSTSmallArrayHeapAllocator<384>
{
public:
    BSTArrayBase base;

    uint32_t FUN_1408a8620(const CombatDelegateBase& aValue);
};

// src: PC_PDB_2019 0x1408a8620
uint32_t CombatDelegateArray::FUN_1408a8620(const CombatDelegateBase& aValue)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<384> > functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(CombatDelegateBase));
    if (index != 0xffffffff)
    {
        CombatDelegateBase* element = &((CombatDelegateBase*)GetData())[index];
        if (element)
            *element = aValue;
    }
    return index;
}
}   // namespace f4m_1408a8620

// @f4 0x1408a86b0
namespace f4m_1408a86b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1408a86b0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408a86b0

// @f4 0x1408a86f0
namespace f4m_1408a86f0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1408a86f0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408a86f0

// @f4 0x1408a8730
namespace f4m_1408a8730 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1408a8730(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408a8730

// @f4 0x1408a8770
namespace f4m_1408a8770 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1408a8770(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408a8770

// @f4 0x1408a87b0
namespace f4m_1408a87b0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t FUN_1408a87b0(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_1408a87b0

// @f4 0x1408a87f0
namespace f4m_1408a87f0 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x180 bytes inline (count after the inline space).
struct SmallArray180 : public BSTSmallArrayHeapAllocator<0x180>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::AddUninitialized, one instance of the template). Makes room for one more
// 0x18-byte item through the small-array allocator's functor and returns its index, or -1.
uint32_t FUN_1408a87f0(SmallArray180* array)
{
    uint32_t capacity = array->capacityAndFlag & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x180>> allocator(array);
    return array->AddUninitialized(allocator, capacity, 0x18);
}
}   // namespace f4m_1408a87f0

// @f4 0x1408a8830
namespace f4m_1408a8830 {
struct Obj {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void FUN_141b119a0(void*, int, int, int);
void FUN_1408a8830(Obj* self, int b, int c) { FUN_141b119a0(self->m_value, b, c, 384); }
}   // namespace f4m_1408a8830

// @f4 0x1408a8840
namespace f4m_1408a8840 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1408a8840(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1408a8840

// @f4 0x1408a8950
namespace f4m_1408a8950 {
struct CombatAimController;  // CombatAimController

// BSTArray<CombatAimController*, BSTArrayHeapAllocator>
struct CombatAimControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatAimControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408a8950

// @f4 0x1408a8980
namespace f4m_1408a8980 {
struct CombatTargetSelector;  // CombatTargetSelector

// BSTArray<CombatTargetSelector*, BSTArrayHeapAllocator>
struct CombatTargetSelectorPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatTargetSelectorPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408a8980

// @f4 0x1408a89b0
namespace f4m_1408a89b0 {
struct CombatViewController;  // CombatViewController

// BSTArray<CombatViewController*, BSTArrayHeapAllocator>
struct CombatViewControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void CombatViewControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1408a89b0

// @f4 0x1408a89e0
namespace f4m_1408a89e0 {
// Reference-counted combat area: vtable at offset 0, intrusive count at offset 8 // src: PDB 1.10.155
struct CombatArea
{
    virtual void FirstVirtual() {}
    virtual void ReleaseRef() {}
    long uiRefCount;
};

// BSTArrayHeapAllocator::Deallocate // src: PDB 1.10.155
struct CombatAreaArray;
void FUN_141b111f0(CombatAreaArray* apArray);

// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator> // src: PDB 1.10.155
struct CombatAreaArray
{
    CombatArea** pBuffer;
    unsigned __int64 reserved;
    unsigned int iSize;
};

// BSTArray<NiPointer<CombatArea>,BSTArrayHeapAllocator>::Clear // src: PDB 1.10.155
void FUN_1408a89e0(CombatAreaArray* this_, bool abFreeMemory)
{
    CombatArea** pBuffer = this_->pBuffer;
    if (pBuffer != nullptr)
    {
        if (this_->iSize != 0)
        {
            unsigned __int64 i = this_->iSize;
            do
            {
                CombatArea* pObject = *pBuffer;
                if (pObject != nullptr)
                {
                    long oldCount = _InterlockedDecrement(&pObject->uiRefCount);
                    if (oldCount == 0)
                        pObject->ReleaseRef();
                }
                ++pBuffer;
            } while (--i != 0);
        }
        if (abFreeMemory)
            FUN_141b111f0(this_);
        this_->iSize = 0;
    }
}
}   // namespace f4m_1408a89e0

// @f4 0x1408a8a60
namespace f4m_1408a8a60 {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


// Intrusively reference-counted object (count at +8, DeleteThis in slot 1).
class RefCounted_1408a8a60
{
public:
    virtual void Unk00();
    virtual void DeleteThis();      // 0x08

    uint32_t refCount;              // 0x08
};

template <class T>
class SmartPointer_1408a8a60
{
public:
    ~SmartPointer_1408a8a60()
    {
        T* object = pointer;
        if (object && AtomicDecrement((long*)&object->refCount) == 0)
            object->DeleteThis();
    }

    T* pointer;
};

typedef SmartPointer_1408a8a60<RefCounted_1408a8a60> Pointer_1408a8a60;

class PointerArray_1408a8a60 : public BSTArrayHeapAllocator
{
public:
    void FUN_1408a8a60(bool freeMemory);

    BSTArrayBase base;      // 0x10
};

// Releases every element, optionally frees the block, and empties the array.
void PointerArray_1408a8a60::FUN_1408a8a60(bool freeMemory)
{
    Pointer_1408a8a60* element = (Pointer_1408a8a60*)data;
    if (element)
    {
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count; ++i)
            element[i].~Pointer_1408a8a60();
        if (freeMemory)
            Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1408a8a60

// @f4 0x1408a8ae0
namespace f4m_1408a8ae0 {
extern "C" void FUN_1424891c0(void*);
extern "C" void FUN_141b114b0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_1408a8ae0(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_1424891c0(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b114b0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_1408a8ae0

// @f4 0x1408a8b50
namespace f4m_1408a8b50 {
// FUN_1408a8b50: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_1408a8b50 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
    uint64_t buffer30;  // 30
    uint64_t buffer38;  // 38
    uint64_t buffer40;  // 40
    uint64_t buffer48;  // 48
    uint64_t buffer50;  // 50
    uint64_t buffer58;  // 58
    uint64_t buffer60;  // 60
    uint64_t buffer68;  // 68
    uint64_t buffer70;  // 70
    uint64_t buffer78;  // 78
    uint64_t buffer80;  // 80
    uint64_t buffer88;  // 88
    uint64_t buffer90;  // 90
    uint64_t buffer98;  // 98
    uint64_t bufferA0;  // A0
    uint64_t bufferA8;  // A8
    uint64_t bufferB0;  // B0
    uint64_t bufferB8;  // B8
    uint64_t bufferC0;  // C0
    uint64_t bufferC8;  // C8
    uint64_t bufferD0;  // D0
    uint64_t bufferD8;  // D8
    uint64_t bufferE0;  // E0
    uint64_t bufferE8;  // E8
    uint64_t bufferF0;  // F0
    uint64_t bufferF8;  // F8
    uint64_t buffer100;  // 100
    uint64_t buffer108;  // 108
    uint64_t buffer110;  // 110
    uint64_t buffer118;  // 118
    uint64_t buffer120;  // 120
    uint64_t buffer128;  // 128
    uint64_t buffer130;  // 130
    uint64_t buffer138;  // 138
    uint64_t buffer140;  // 140
    uint64_t buffer148;  // 148
    uint64_t buffer150;  // 150
    uint64_t buffer158;  // 158
    uint64_t buffer160;  // 160
    uint64_t buffer168;  // 168
    uint64_t buffer170;  // 170
    uint64_t buffer178;  // 178
    uint64_t buffer180;  // 180
};

struct SmallArray_1408a8b50 {
    void FUN_1408a8b50(bool a_freeMemory);

    SmallArrayAllocator_1408a8b50 allocator;  // 00
    BSTArrayBase              base;       // 188
};

void SmallArray_1408a8b50::FUN_1408a8b50(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.FUN_141b11be0();
        }
        base.size = 0;
    }
}
}   // namespace f4m_1408a8b50

// @f4 0x1408a8b90
namespace f4m_1408a8b90 {
void FUN_1408a8b90(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1408a8b90

// @f4 0x1408a8ba0
namespace f4m_1408a8ba0 {
// Does nothing (an empty override or callback).
void FUN_1408a8ba0()
{
}
}   // namespace f4m_1408a8ba0

// @f4 0x1408a8bb0
namespace f4m_1408a8bb0 {
// Does nothing (an empty override or callback).
void FUN_1408a8bb0()
{
}
}   // namespace f4m_1408a8bb0

// @f4 0x1408a8bc0
namespace f4m_1408a8bc0 {
// Does nothing (an empty override or callback).
void FUN_1408a8bc0()
{
}
}   // namespace f4m_1408a8bc0

// @f4 0x1408a8bd0
namespace f4m_1408a8bd0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*> construct range, one instance of the template). Value-initializes count items
// from index start (null pointers).
void FUN_1408a8bd0(PointerArray* array, uint32_t start, uint32_t count)
{
    void** items = static_cast<void**>(array->data) + start;
    for (uint32_t i = 0; i < count; ++i) {
        new (&items[i]) void*();
    }
}
}   // namespace f4m_1408a8bd0

// @f4 0x1408a8c00
namespace f4m_1408a8c00 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*> construct range, one instance of the template). Value-initializes count items
// from index start (null pointers).
void FUN_1408a8c00(PointerArray* array, uint32_t start, uint32_t count)
{
    void** items = static_cast<void**>(array->data) + start;
    for (uint32_t i = 0; i < count; ++i) {
        new (&items[i]) void*();
    }
}
}   // namespace f4m_1408a8c00

// @f4 0x1408a8c30
namespace f4m_1408a8c30 {
struct FUN_1408a8c30_Array {
    uint32_t flags;
    uint32_t pad04;
    void* data;
};

struct FUN_1408a8c30_Element {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t pad0c;
    uint64_t unk10;
};

extern "C" void FUN_1408a8c30(FUN_1408a8c30_Array* self, uint32_t index, uint32_t count)
{
    FUN_1408a8c30_Element* base;
    if ((self->flags & 0x80000000U) != 0) {
        base = reinterpret_cast<FUN_1408a8c30_Element*>(reinterpret_cast<uint8_t*>(self) + 8);
    } else {
        base = static_cast<FUN_1408a8c30_Element*>(self->data);
    }
    FUN_1408a8c30_Element* elem = reinterpret_cast<FUN_1408a8c30_Element*>(
        reinterpret_cast<uint8_t*>(base) + static_cast<uint64_t>(index) * 0x18);
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                elem->unk00 = 0;
                elem->unk08 = 0xFFFFFFFFU;
                elem->unk10 = 0;
            }
            elem = reinterpret_cast<FUN_1408a8c30_Element*>(reinterpret_cast<uint8_t*>(elem) + 0x18);
            --n;
        } while (n != 0);
    }
}
}   // namespace f4m_1408a8c30

// @f4 0x1408a8c80
namespace f4m_1408a8c80 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_1408a8c80(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_1408a8c80

// @f4 0x1408a8cd0
namespace f4m_1408a8cd0 {
class ForwardTarget;

void* FUN_141b11be0(ForwardTarget* target);  // the forwarded call

// src: reasoned name. An owner holding the target pointer at +0x8.
struct ForwardOwner8 {
    char unk00[0x8];
    ForwardTarget* target;  // 8
};

// src: reasoned name (one instance of a forwarding template). Forwards to the held target.
void* FUN_1408a8cd0(ForwardOwner8* owner)
{
    return FUN_141b11be0(owner->target);
}
}   // namespace f4m_1408a8cd0

// @f4 0x1408a8ce0
namespace f4m_1408a8ce0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1408a8ce0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1408a8ce0

// @f4 0x1408a8d20
namespace f4m_1408a8d20 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1408a8d20(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1408a8d20

// @f4 0x1408a8dc0
namespace f4m_1408a8dc0 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void FUN_1408a8dc0(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_1408a8dc0

// @f4 0x1408a8e10
namespace f4m_1408a8e10 {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class CountedSlotObject {
public:
    virtual ~CountedSlotObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A slot holding a counted reference; destroying it releases the reference.
struct CountedSlot {
    ~CountedSlot()
    {
        CountedSlotObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    CountedSlotObject* object;  // 00
};

// src: reasoned name. An array of counted references whose block is at +0.
struct CountedSlotArray {
    CountedSlot* data;  // 00
};

// src: reasoned name (one instance of a BSTArray template: destroys count items from the index on, each one
// releasing its reference).
void FUN_1408a8e10(CountedSlotArray* array, uint32_t index, uint32_t count)
{
    CountedSlot* slot = array->data + index;
    if (count) {
        uint64_t i = count;
        do {
            slot->~CountedSlot();
            ++slot;
        } while (--i);
    }
}
}   // namespace f4m_1408a8e10

// @f4 0x1408a8e60
namespace f4m_1408a8e60 {
void FUN_1424891c0(void* element);

struct Element56_1408a8e60
{
    uint8_t unk00[0x38];
};

struct ElementOwner_1408a8e60
{
    void* unk00;
    Element56_1408a8e60* elements;
};

void FUN_1408a8e60(ElementOwner_1408a8e60* owner, uint32_t index, uint32_t count)
{
    Element56_1408a8e60* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_1424891c0(element);
        ++element;
    }
}
}   // namespace f4m_1408a8e60

// @f4 0x1408a8fb0
namespace f4m_1408a8fb0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_1408a8fb0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_1408a8fb0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_1408a8fb0
