// src/f4staging/f4blk_140f20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x140f2e070
namespace f4m_140f2e070 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f2e070(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f2e070

// @f4 0x140f2e0c0
namespace f4m_140f2e0c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140f2e0c0(void* apArg1, int apArg2)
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
}   // namespace f4m_140f2e0c0

// @f4 0x140f2e120
namespace f4m_140f2e120 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_140f2e120(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140f2e120

// @f4 0x140f2e190
namespace f4m_140f2e190 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementDirectControl, vtable slot 0 is its scalar deleting destructor)
class IMovementDirectControl
{
public:
	virtual ~IMovementDirectControl() { FUN_1424ef0d0(this); }

	void* FUN_140f2e190(unsigned int flags);
};

void* IMovementDirectControl::FUN_140f2e190(unsigned int flags)
{
	this->IMovementDirectControl::~IMovementDirectControl();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f2e190

// @f4 0x140f2e1f0
namespace f4m_140f2e1f0 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(void* pool, int* initFlag);
void FUN_141b0f2e0(void* pool, void* block, int flags);

// src: RTTI IMovementMessageInterface
struct IMovementMessageInterface {
    const void* const* vtable;
};

// src: RTTI vtable ??_7IMovementMessageInterface@@6B@
extern const void* const DAT_142d475c0[];
void FUN_1424ef0d0(IMovementMessageInterface* object);

// src: RTTI (scalar deleting destructor, vtable slot 0 of IMovementMessageInterface)
IMovementMessageInterface* IMovementMessageInterface_ScalarDeletingDestructor(IMovementMessageInterface* object, uint32_t flags)
{
    object->vtable = DAT_142d475c0;
    FUN_1424ef0d0(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140f2e1f0

// @f4 0x140f2e250
namespace f4m_140f2e250 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementMotionDrivenControl, vtable slot 0 is its scalar deleting destructor)
class IMovementMotionDrivenControl
{
public:
	virtual ~IMovementMotionDrivenControl() { FUN_1424ef0d0(this); }

	void* FUN_140f2e250(unsigned int flags);
};

void* IMovementMotionDrivenControl::FUN_140f2e250(unsigned int flags)
{
	this->IMovementMotionDrivenControl::~IMovementMotionDrivenControl();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f2e250

// @f4 0x140f2e2b0
namespace f4m_140f2e2b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void FUN_1424ef0d0(void* object);

// src: RTTI (IMovementPlannerDirectControl, vtable slot 0 is its scalar deleting destructor)
class IMovementPlannerDirectControl
{
public:
	virtual ~IMovementPlannerDirectControl() { FUN_1424ef0d0(this); }

	void* FUN_140f2e2b0(unsigned int flags);
};

void* IMovementPlannerDirectControl::FUN_140f2e2b0(unsigned int flags)
{
	this->IMovementPlannerDirectControl::~IMovementPlannerDirectControl();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_140f2e2b0

// @f4 0x140f2e310
namespace f4m_140f2e310 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementQueryAnimDeltas;

void FUN_1424ef160(IMovementQueryAnimDeltas* object);  // IMovementQueryAnimDeltas's destructor

// src: RTTI (slot 0 of IMovementQueryAnimDeltas's vtable, .?AVIMovementQueryAnimDeltas@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementQueryAnimDeltas* object, unsigned int flags)
{
    FUN_1424ef160(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f2e310

// @f4 0x140f2e370
namespace f4m_140f2e370 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class IMovementSelectIdle;

void FUN_142503a80(IMovementSelectIdle* object);  // IMovementSelectIdle's destructor

// src: RTTI (slot 0 of IMovementSelectIdle's vtable, .?AVIMovementSelectIdle@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IMovementSelectIdle* object, unsigned int flags)
{
    FUN_142503a80(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f2e370

// @f4 0x140f2e3d0
namespace f4m_140f2e3d0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object seen only as the parts its destructor destroys.
struct DeletedObject1408183c0 {
    char unk000[0xd0];
    char part058[8];  // D0
};

void FUN_141b41e60(void* part);  // destroys a member

// src: reasoned name (a scalar deleting destructor, written out). Destroys the member at +0xd0,
// then returns the memory to the engine heap when bit 0 of flags is set.
void* FUN_140f2e3d0(DeletedObject1408183c0* object, unsigned int flags)
{
    FUN_141b41e60(object->part058);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f2e3d0

// @f4 0x140f2e430
namespace f4m_140f2e430 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementControllerNPC;

void FUN_140f27610(MovementControllerNPC* object);  // MovementControllerNPC's destructor

// src: RTTI (slot 0 of MovementControllerNPC's vtable, .?AVMovementControllerNPC@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementControllerNPC* object, unsigned int flags)
{
    FUN_140f27610(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f2e430

// @f4 0x140f2e490
namespace f4m_140f2e490 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424891c0(void*, int);

void* FUN_140f2e490(void* apArg1, int apArg2)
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
}   // namespace f4m_140f2e490

// @f4 0x140f2e530
namespace f4m_140f2e530 {
extern void* DAT_142c49db8;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_142488de0(void* a1, const void* a2);

struct Functor_140f2e530 {
    void* m_o0;
    void* m_o8;
};

struct Elem_140f2e530 {
    uint8_t m_o0[0x30];
    uint32_t m_o30;
    uint32_t m_o34;
    uint32_t m_o38;
    uint32_t m_o3c;
};

struct Array_140f2e530 {
    void* m_o0;
    Elem_140f2e530* m_o8;
    uint32_t m_o10;
    uint32_t m_o14;
    uint8_t m_o18[1];
};

uint32_t FUN_140f2e530(Array_140f2e530* a1, const Elem_140f2e530* a2) {
    Functor_140f2e530 functor;
    functor.m_o0 = &DAT_142c49db8;
    functor.m_o8 = a1;
    uint32_t idx = FUN_141b10d80(&a1->m_o18, &functor, a1->m_o10, 0x40);
    functor.m_o0 = &DAT_142c496c8;
    if (idx != 0xffffffff) {
        Elem_140f2e530* elem = a1->m_o8 + idx;
        if (elem) {
            FUN_142488de0(elem, a2);
            elem->m_o30 = a2->m_o30;
            elem->m_o34 = a2->m_o34;
            elem->m_o38 = a2->m_o38;
            elem->m_o3c = a2->m_o3c;
        }
    }
    return idx;
}
}   // namespace f4m_140f2e530

// @f4 0x140f2e5e0
namespace f4m_140f2e5e0 {
// The heap block of a scrap array (memory from the thread's scrap heap).  src: RTTI (class key from
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>)
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;

    uint32_t GetCapacity() const { return capacity; }
};

// An object with an intrusive reference count at +8.
struct RefCountedEntry8 {
    void* m_unk00;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer8 {
    RefCountedEntry8* m_object;

    EntryPointer8(const EntryPointer8& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A scrap array of smart pointers.
struct EntryPointerScrapArray_140f2e5e0 : BSScrapArrayAllocator {
    BSTArrayBase base;

    uint32_t FUN_140f2e5e0(const EntryPointer8& a_item);
};

// Appends a copy of a_item; returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t EntryPointerScrapArray_140f2e5e0::FUN_140f2e5e0(const EntryPointer8& a_item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = base.AddUninitialized(functor, GetCapacity(), sizeof(EntryPointer8));
    if (index != 0xFFFFFFFF)
        new (&static_cast<EntryPointer8*>(data)[index]) EntryPointer8(a_item);
    return index;
}
}   // namespace f4m_140f2e5e0

// @f4 0x140f2e650
namespace f4m_140f2e650 {
struct Counted {
    uint64_t field_00;
    uint32_t refCount;
};

struct CountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140f2e650(CountedArray* array, Counted** value) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        Counted** slot = &static_cast<Counted**>(array->allocator.data)[index];
        if (slot) {
            *slot = *value;
            if (*value) {
                _InterlockedIncrement(reinterpret_cast<long*>(&(*value)->refCount));
            }
        }
    }
    return index;
}
}   // namespace f4m_140f2e650

// @f4 0x140f2e6c0
namespace f4m_140f2e6c0 {
uint64_t FUN_140f300c0();
uint64_t FUN_140f2ce80(uint64_t, uint64_t);
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint32_t FUN_140f2e6c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_140f300c0();
    if (!(callResult1 == 0)) {
        FUN_140f2ce80(callResult1, arg2);
        FUN_141b41d70(callResult1 + 0xd0, arg2 + 0xd0);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(arg2 + 0xd8);
        *reinterpret_cast<uint32_t*>(callResult1 + 0xd8) = value4;
        const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value6 - 1);
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value2 - 1);
}
}   // namespace f4m_140f2e6c0

// @f4 0x140f2e730
namespace f4m_140f2e730 {
struct OptWarpToMessage;  // OptWarpToMessage
class ScrapHeap;

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>
struct OptWarpToMessageArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t OptWarpToMessageArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(OptWarpToMessage) */);
}
}   // namespace f4m_140f2e730

// @f4 0x140f2e770
namespace f4m_140f2e770 {
struct OptWarpToMessage;  // OptWarpToMessage

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>
struct OptWarpToMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t OptWarpToMessageArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(OptWarpToMessage) */);
}
}   // namespace f4m_140f2e770

// @f4 0x140f2e7b0
namespace f4m_140f2e7b0 {
struct BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>
class ScrapHeap;

// BSTArray<BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>, BSScrapArrayAllocator>
struct BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCountArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCountArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f2e7b0

// @f4 0x140f2e7f0
namespace f4m_140f2e7f0 {
struct BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerMovementMessageBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<MovementMessage,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140f2e7f0

// @f4 0x140f2e830
namespace f4m_140f2e830 {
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
    uint64_t v7;
};
struct Arr {
    uint64_t u0;
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140f2e830(Arr* arr, bool freeMem) {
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
}   // namespace f4m_140f2e830

// @f4 0x140f2e8a0
namespace f4m_140f2e8a0 {
extern "C" void FUN_1424891c0(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_140f2e8a0(Arr* arr, bool freeMem) {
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
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140f2e8a0

// @f4 0x140f2e910
namespace f4m_140f2e910 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Object
{
    uint8_t unknown000[0x8];
    RefCounted** entries;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);

void FUN_140f2e910(Object* object, bool flag)
{
    RefCounted** entries = object->entries;
    if (entries != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                RefCounted* entry = *entries;
                if (entry != NULL && _InterlockedDecrement(&entry->refCount) == 0)
                    entry->unknown000(1);
                ++entries;
            } while (--remaining != 0);
        }
        if (flag)
            FUN_141b114b0(object);
        object->count = 0;
    }
}
}   // namespace f4m_140f2e910

// @f4 0x140f2e990
namespace f4m_140f2e990 {
struct RefCountedObject {
    virtual void DeleteThis(uint32_t flags);
    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FUN_140f2e990(RefCountedArray* array, bool freeMemory)
{
    if (array->allocator.data) {
        uint32_t count = array->base.size;
        if (count != 0) {
            size_t remaining = count;
            RefCountedObject** entry = static_cast<RefCountedObject**>(array->allocator.data);
            do {
                RefCountedObject* object = *entry;
                if (object && _InterlockedDecrement(reinterpret_cast<long*>(&object->refCount)) == 0) {
                    object->DeleteThis(1);
                }
                ++entry;
            } while (--remaining != 0);
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace f4m_140f2e990

// @f4 0x140f2ea10
namespace f4m_140f2ea10 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The page allocator of an object arena: aligned pages from the scrap heap.  src: PC_PDB_2019 (class name)
template <uint32_t ALIGN>
struct BSTObjectArenaScrapAlignAlloc {
    void Deallocate(void* block) { heap->Deallocate(block); }

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The engine's ref-counted string handle.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // BSFixedString::~BSFixedString  // src: PC_PDB_2019 0x141b41e60
    ~BSFixedString();
    void* data;
};

// Movement data of an idle result (0xe0 bytes).  src: PC_PDB_2019 (class name); layout src: reasoned
struct IdleResultMovementData {
    uint8_t pad00[0xd0];
    BSFixedString unkD0;
    uint8_t padD8[0x8];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140f2ea10
template <>
void BSTObjectArena<IdleResultMovementData, BSTObjectArenaScrapAlignAlloc<16>, 32>::Clear(bool freePages)
{
    while (size) {
        front->~IdleResultMovementData();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<IdleResultMovementData*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace f4m_140f2ea10

// @f4 0x140f2eb70
namespace f4m_140f2eb70 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_140f30040(void* self, uint8_t flag);

struct Cls_140f2eb70 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    uint32_t unk38;
};

extern "C" void FUN_140f2eb70(Cls_140f2eb70* self, uint8_t flag)
{
    FUN_141b41e60(static_cast<uint8_t*>(self->unk30) + 0xd0);
    uint8_t* limit = static_cast<uint8_t*>(self->unk08) + 0x1c00;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0xe0;
    if (self->unk30 >= limit) {
        FUN_140f30040(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_140f2eb70

// @f4 0x140f2ebd0
namespace f4m_140f2ebd0 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 DAT_145c08da0;

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation;
extern void FUN_142488da0(BSPathingLocation*) throw();
template<class T, class Allocator> class BSTArray;
class BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation() { FUN_142488da0(this); }
};
struct OptWarpToMessage {
    BSPathingLocation Location;
    NiPoint3 Angle;
    unsigned uiMessageCount;
    OptWarpToMessage() : Angle(DAT_145c08da0), uiMessageCount(0) {}
};

class ScrapHeap;
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140f2ebd0
void BSTArray<OptWarpToMessage, BSScrapArrayAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    OptWarpToMessage* next = static_cast<OptWarpToMessage*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) OptWarpToMessage;
}
}   // namespace f4m_140f2ebd0

// @f4 0x140f2ec60
namespace f4m_140f2ec60 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 DAT_145c08da0;

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLocation;
extern void FUN_142488da0(BSPathingLocation*) throw();
template<class T, class Allocator> class BSTArray;
class BSPathingLocation {
    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSPathingCell* spCell;
    unsigned short usTriangle;
    unsigned char uiFlags, uiClientData;
public:
    BSPathingLocation() { FUN_142488da0(this); }
};
struct OptWarpToMessage {
    BSPathingLocation Location;
    NiPoint3 Angle;
    unsigned uiMessageCount;
    OptWarpToMessage() : Angle(DAT_145c08da0), uiMessageCount(0) {}
};


template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x140f2ec60
void BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    OptWarpToMessage* next = static_cast<OptWarpToMessage*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) OptWarpToMessage;
}
}   // namespace f4m_140f2ec60

// @f4 0x140f2ed50
namespace f4m_140f2ed50 {
class BSFixedString;
class FactoryManager_140f2ed50;

class FactoryCreator_140f2ed50
{
public:
    virtual ~FactoryCreator_140f2ed50();
    virtual void* Create();
};

FactoryManager_140f2ed50* FUN_140f2f870();
FactoryCreator_140f2ed50* FUN_140f2f2a0(FactoryManager_140f2ed50* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f2ed50(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f2ed50* creator = FUN_140f2f2a0(FUN_140f2f870(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f2ed50

// @f4 0x140f2ed90
namespace f4m_140f2ed90 {
class BSFixedString;
class FactoryManager_140f2ed90;

class FactoryCreator_140f2ed90
{
public:
    virtual ~FactoryCreator_140f2ed90();
    virtual void* Create();
};

FactoryManager_140f2ed90* FUN_140282470();
FactoryCreator_140f2ed90* FUN_140f2f330(FactoryManager_140f2ed90* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f2ed90(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f2ed90* creator = FUN_140f2f330(FUN_140282470(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f2ed90

// @f4 0x140f2edd0
namespace f4m_140f2edd0 {
class BSFixedString;
class FactoryManager_140f2edd0;

class FactoryCreator_140f2edd0
{
public:
    virtual ~FactoryCreator_140f2edd0();
    virtual void* Create();
};

FactoryManager_140f2edd0* FUN_140f2f950();
FactoryCreator_140f2edd0* FUN_140f2f3c0(FactoryManager_140f2edd0* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f2edd0(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f2edd0* creator = FUN_140f2f3c0(FUN_140f2f950(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f2edd0

// @f4 0x140f2ee50
namespace f4m_140f2ee50 {
// OptWarpToMessage (64 bytes)
struct OptWarpToMessage {
    // OptWarpToMessage::~OptWarpToMessage  // src: modding community (Buffout 4 PDB)
    void FUN_1424891c0();

    uint8_t bytes[64];
};
class ScrapHeap;

// BSTArray<OptWarpToMessage, BSScrapArrayAllocator>
struct OptWarpToMessageArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void OptWarpToMessageArrayScrap::DestructItems(uint32_t start, uint32_t count)
{
    OptWarpToMessage* item = &static_cast<OptWarpToMessage*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1424891c0();
        ++item;
    }
}
}   // namespace f4m_140f2ee50

// @f4 0x140f2ee90
namespace f4m_140f2ee90 {
// OptWarpToMessage (64 bytes)
struct OptWarpToMessage {
    // OptWarpToMessage::~OptWarpToMessage  // src: modding community (Buffout 4 PDB)
    void FUN_1424891c0();

    uint8_t bytes[64];
};

// BSTArray<OptWarpToMessage, BSTArrayHeapAllocator>
struct OptWarpToMessageArray : BSTArrayHeapAllocator, BSTArrayBase {
    void DestructItems(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void OptWarpToMessageArray::DestructItems(uint32_t start, uint32_t count)
{
    OptWarpToMessage* item = &static_cast<OptWarpToMessage*>(data)[start];
    for (uint32_t i = 0; i < count; i++) {
        item->FUN_1424891c0();
        ++item;
    }
}
}   // namespace f4m_140f2ee90

// @f4 0x140f2eed0
namespace f4m_140f2eed0 {
// src: modding community (NiRefObject: virtual destructor, reference count at +8)
class NiRefObject {
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08
};

// src: modding community (NiPointer: drops its reference when it goes away)
class NiPointer {
public:
    ~NiPointer()
    {
        NiRefObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    NiRefObject* object;
};

// src: reasoned name. An array of NiPointers whose block sits at +8.
class NiPointerArray {
public:
    void FUN_140f2eed0(uint32_t start, uint32_t count);

    void* unk00;      // 00
    NiPointer* data;  // 08
};

// Destroys count pointers from index start, dropping their references.
void NiPointerArray::FUN_140f2eed0(uint32_t start, uint32_t count)
{
    NiPointer* item = data + start;
    for (uint32_t i = 0; i < count; ++i) {
        item[i].~NiPointer();
    }
}
}   // namespace f4m_140f2eed0

// @f4 0x140f2ef20
namespace f4m_140f2ef20 {
class NiRefObject
{
public:
    virtual ~NiRefObject();

    volatile long refCount;  // 08

    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }
};

struct RefObjectPtrArray_140f2ef20
{
    NiRefObject** data;  // 00
};

void FUN_140f2ef20(RefObjectPtrArray_140f2ef20* a_array, uint32_t a_start, uint32_t a_count)
{
    NiRefObject** iter = a_array->data + a_start;
    for (uint32_t i = 0; i < a_count; ++i) {
        NiRefObject* object = iter[i];
        if (object) {
            object->DecRefCount();
        }
    }
}
}   // namespace f4m_140f2ef20

// @f4 0x140f2efa0
namespace f4m_140f2efa0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140f2efa0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140f2efa0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140f2efa0
