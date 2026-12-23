// src/f4staging/f4blk_140120000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <cstdint>

// @f4 0x140126030
namespace f4m_140126030 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c57290;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140126030(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c57290;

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
}   // namespace f4m_140126030

// @f4 0x140126080
namespace f4m_140126080 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c56428;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140126080(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c56428;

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
}   // namespace f4m_140126080

// @f4 0x1401260d0
namespace f4m_1401260d0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_1404a1dd0(void* object);

void* FUN_1401260d0(void* object, unsigned int flags)
{
    FUN_1404a1dd0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1401260d0

// @f4 0x140126130
namespace f4m_140126130 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140d13a60(void* object);

void* FUN_140126130(void* object, unsigned int flags)
{
    FUN_140d13a60(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140126130

// @f4 0x140126190
namespace f4m_140126190 {
class BGSLoadFormBuffer {
public:
    void* FUN_140126190(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140d069d0(void* object);

void* BGSLoadFormBuffer::FUN_140126190(unsigned int flags)
{
    FUN_140d069d0(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140126190

// @f4 0x1401261f0
namespace f4m_1401261f0 {
class BGSStoryManagerBranchNode {
public:
    void* FUN_1401261f0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140124e60(void* object);

void* BGSStoryManagerBranchNode::FUN_1401261f0(unsigned int flags)
{
    FUN_140124e60(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1401261f0

// @f4 0x140126250
namespace f4m_140126250 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* apManager, int* apState);

struct Member40
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x38];
	Member40 k40;
};
extern void* DAT_142c56748[];
void FUN_1407f1db0(Object* apThis);
void FUN_14072aa20(void* apThis);
void FUN_140152030(Object* apThis);

Object* FUN_140126250(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142c56748;
	FUN_1407f1db0(apThis);
	FUN_14072aa20(&apThis->k40);
	FUN_140152030(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140126250

// @f4 0x1401262c0
namespace f4m_1401262c0 {
class BGSStoryManagerTreeForm {
public:
    void* FUN_1401262c0(unsigned int flags);
};

extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_140152030(void* object);

void* BGSStoryManagerTreeForm::FUN_1401262c0(unsigned int flags)
{
    FUN_140152030(this);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1401262c0

// @f4 0x140126320
namespace f4m_140126320 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b427e0(void* object);

void* FUN_140126320(void* object, unsigned int flags)
{
    FUN_141b427e0(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140126320

// @f4 0x140126380
namespace f4m_140126380 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b50370(void* object);

void* FUN_140126380(void* object, unsigned int flags)
{
    FUN_141b50370(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140126380

// @f4 0x1401263e0
namespace f4m_1401263e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c56458;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1401263e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c56458;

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
}   // namespace f4m_1401263e0

// @f4 0x140126430
namespace f4m_140126430 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_14012db50(void* object);

void* FUN_140126430(void* object, unsigned int flags)
{
    FUN_14012db50(object);
    if (flags & 1u) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140126430

// @f4 0x140126500
namespace f4m_140126500 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void FUN_140126500(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	while (apCtrl->CompareExchange(0, 0x80000000) != 0)
		arSleep.Wait();
	_mm_mfence();
}
}   // namespace f4m_140126500

// @f4 0x140126580
namespace f4m_140126580 {
class ScrapHeap;

// BSTArray<uint, BSScrapArrayAllocator>
struct UintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(uint32_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UintArrayScrap::Add(uint32_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint32_t));
    new (&static_cast<uint32_t*>(data)[index]) uint32_t(static_cast<uint32_t&&>(item));
    return index;
}
}   // namespace f4m_140126580

// @f4 0x1401265e0
namespace f4m_1401265e0 {
struct BSTEventSinkBGSHotloadCompletedEvent;  // BSTEventSink<BGSHotloadCompletedEvent>

// BSTArray<BSTEventSink<BGSHotloadCompletedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSHotloadCompletedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_1401265e0(BSTEventSinkBGSHotloadCompletedEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBGSHotloadCompletedEventPtrArray::FUN_1401265e0(BSTEventSinkBGSHotloadCompletedEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBGSHotloadCompletedEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBGSHotloadCompletedEvent**>(data)[index]) BSTEventSinkBGSHotloadCompletedEvent*(item);
    }
    return index;
}
}   // namespace f4m_1401265e0

// @f4 0x140126640
namespace f4m_140126640 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_140126640(BSTEventSinkTESDataHandlerPostBuildFileListEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::FUN_140126640(BSTEventSinkTESDataHandlerPostBuildFileListEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkTESDataHandlerPostBuildFileListEvent**>(data)[index]) BSTEventSinkTESDataHandlerPostBuildFileListEvent*(item);
    }
    return index;
}
}   // namespace f4m_140126640

// @f4 0x1401266a0
namespace f4m_1401266a0 {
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
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1401266a0(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_1401266a0

// @f4 0x140126700
namespace f4m_140126700 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_140126700(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_140126700

// @f4 0x140126760
namespace f4m_140126760 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_140126760(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140126760

// @f4 0x1401267c0
namespace f4m_1401267c0 {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t FUN_1401267c0(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace f4m_1401267c0

// @f4 0x140126820
namespace f4m_140126820 {
// An object with an intrusive reference count at +0x30.
struct CountedObject_140126820 {
    void* m_unk00;
    void* m_unk08;
    void* m_unk10;
    void* m_unk18;
    void* m_unk20;
    void* m_unk28;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct CountedPointer_140126820 {
    CountedObject_140126820* m_object;

    CountedPointer_140126820(const CountedPointer_140126820& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A BSTArray of such smart pointers on the heap allocator.
struct CountedPointerArray_140126820 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t FUN_140126820(const CountedPointer_140126820& a_item);
};

// Appends a copy of a_item (taking a reference); returns its index, or -1 when the array could not grow.
uint32_t CountedPointerArray_140126820::FUN_140126820(const CountedPointer_140126820& a_item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(CountedPointer_140126820));
    if (index != 0xFFFFFFFF)
        new (static_cast<CountedPointer_140126820*>(allocator.data) + index) CountedPointer_140126820(a_item);
    return index;
}
}   // namespace f4m_140126820

// @f4 0x140126890
namespace f4m_140126890 {
extern const void* DAT_142c49db8;
extern const void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* a1, void* a2, uint32_t a3, uint32_t a4);
extern void FUN_141b427c0(void* a1, const void* a2);

struct Functor_140039980 {
    const void* vftable;
    void* allocator;
};

uint32_t FUN_140126890(void* a1, const void* a2) {
    Functor_140039980 functor;
    functor.vftable = &DAT_142c49db8;
    functor.allocator = a1;
    uint32_t idx = FUN_141b10d80(static_cast<char*>(a1) + 0x18, &functor, *reinterpret_cast<uint32_t*>(static_cast<char*>(a1) + 0x10), 8);
    functor.vftable = &DAT_142c496c8;
    char* elem = *reinterpret_cast<char**>(static_cast<char*>(a1) + 8) + static_cast<uint64_t>(idx) * 8;
    if (elem) {
        FUN_141b427c0(elem, a2);
    }
    return idx;
}
}   // namespace f4m_140126890

// @f4 0x140126930
namespace f4m_140126930 {
// A growable array of pointers. Freed slots hold null; size is the high-water mark of used slots,
// count the number of non-null slots.
struct PointerList {
    uint64_t header;
    void** items;
    uint16_t capacity;
    uint16_t size;
    uint16_t count;
    uint16_t growBy;
};

void FUN_14012cd50(PointerList* list, uint32_t minCapacity);

// Stores *item in the first free slot, or appends it. Returns the slot index, or -1 for a null item.
uint32_t FUN_140126930(PointerList* list, void* const* item) {
    if (*item == nullptr) {
        return 0xffffffffu;
    }
    for (uint16_t i = 0; i < list->size; ++i) {
        if (list->items[i] == nullptr) {
            list->items[i] = *item;
            ++list->count;
            return i;
        }
    }
    uint32_t index = list->size;
    if (index >= list->capacity) {
        FUN_14012cd50(list, index + list->growBy);
    }
    if (index >= list->size) {
        list->size = static_cast<uint16_t>(index + 1);
        if (*item != nullptr) {
            ++list->count;
        }
    } else if (*item != nullptr) {
        if (list->items[index] == nullptr) {
            ++list->count;
        }
    } else {
        if (list->items[index] != nullptr) {
            --list->count;
        }
    }
    list->items[index] = *item;
    return index;
}
}   // namespace f4m_140126930

// @f4 0x140126a20
namespace f4m_140126a20 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140126a20(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140126a20

// @f4 0x140126ac0
namespace f4m_140126ac0 {
// Chain link: a stored value and the next link.
struct ValueChainNode {
    ValueChainNode(void* initialValue) {
        next = 0;
        value = initialValue;
    }
    void* value;
    ValueChainNode* next;
};


extern char DAT_1438cc980;
extern int DAT_1438cce00;

void* FUN_141b0efd0(void* heap, size_t size, int alignment, bool zeroed);
void FUN_141b0f450(void* heap, int* guard);

// Pushes the current value of the head onto the chain when the head holds one, then stores the new value.
void FUN_140126ac0(ValueChainNode* head, void** source, ValueChainNode* (*makeNode)(void* value, void* context),
                   void* context)
{
    void* value = *source;
    if (value == 0) {
        return;
    }
    if (head->value == 0) {
        head->value = value;
        return;
    }
    ValueChainNode* node;
    if (makeNode != 0) {
        node = makeNode(head->value, context);
    } else {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(&DAT_1438cc980, sizeof(ValueChainNode), 0, false);
        node = memory ? new (memory) ValueChainNode(head->value) : 0;
    }
    node->next = head->next;
    head->next = node;
    head->value = *source;
}
}   // namespace f4m_140126ac0

// @f4 0x140126b60
namespace f4m_140126b60 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, bool a, bool b);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_140126b60 {
    Node_140126b60* next;
    Node_140126b60* prev;
    void* unk10;
};

struct List_140126b60 {
    Node_140126b60* head;
    Node_140126b60* tail;
    uint32_t count;
};

extern "C" void FUN_140126b60(List_140126b60* self, void** value)
{
    if (DAT_1438cce00 != 2U) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    Node_140126b60* node = static_cast<Node_140126b60*>(FUN_141b0efd0(&DAT_1438cc980, 0x18, false, false));
    node->unk10 = *value;
    node->prev = nullptr;
    node->next = self->head;
    if (self->head != nullptr) {
        self->head->prev = node;
        ++self->count;
        self->head = node;
        return;
    }
    ++self->count;
    self->tail = node;
    self->head = node;
}
}   // namespace f4m_140126b60

// @f4 0x140126bf0
namespace f4m_140126bf0 {
extern uint8_t DAT_145a05fd0;
extern uint8_t DAT_142c4a948;
extern uint8_t DAT_142c496c8;
void FUN_141b109b0(void*);
void FUN_141b10c00(void*);

struct RefObj {
    virtual void Destroy(int flag);
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
    uint32_t refCount;
};

struct PtrHolder {
    RefObj* ptr;
};

struct RawFunctor {
    void* vtbl;
    void* owner;
};

class ObjArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t Add(PtrHolder* src);
};

uint32_t ObjArray::Add(PtrHolder* src)
{
    FUN_141b109b0(&DAT_145a05fd0);
    RawFunctor functor;
    functor.vtbl = &DAT_142c4a948;
    functor.owner = this;
    uint32_t index = AddUninitialized(*(IAllocatorFunctor*)&functor, capacity, 8);
    functor.vtbl = &DAT_142c496c8;
    if (index != (uint32_t)-1) {
        RefObj** dest = (RefObj**)data + index;
        if (dest) {
            *dest = src->ptr;
            RefObj* p = src->ptr;
            if (p) {
                _InterlockedIncrement((long*)&p->refCount);
            }
        }
    }
    FUN_141b10c00(&DAT_145a05fd0);
    RefObj* q = src->ptr;
    if (q) {
        if (_InterlockedDecrement((long*)&q->refCount) == 0) {
            q->Destroy(1);
        }
    }
    return index;
}
}   // namespace f4m_140126bf0

// @f4 0x140126ce0
namespace f4m_140126ce0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140126ce0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140126ce0

// @f4 0x140126d40
namespace f4m_140126d40 {
// addr: 0x140126d40
// src: reasoned from disassembly and shared BSTArray RTTI

struct A140126d40 : public BSTArrayHeapAllocator { BSTArrayBase base; };

uint32_t FUN_140126d40(char* bytes, void* item)
{
    A140126d40* arr = reinterpret_cast<A140126d40*>(bytes + 0x18);
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(arr);
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        void** element = (void**)arr->data + index;
        if (element)
            *element = item;
    }
    return index;
}
}   // namespace f4m_140126d40

// @f4 0x140126da0
namespace f4m_140126da0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// BSSimpleList<T*> node: the item and the next node.
struct ListNode140126da0 {
    explicit ListNode140126da0(void* const& value)
    {
        void* copy = value;
        next = NULL;
        item = copy;
    }

    void* item;               // 00
    ListNode140126da0* next;  // 08

    void FUN_140126da0(void* const& value, ListNode140126da0* (*createNode)(void* value, void* context), void* context);
};

// BSSimpleList::push_back: store `value` in the empty head, or append a node (from `createNode` when given).
void ListNode140126da0::FUN_140126da0(void* const& value, ListNode140126da0* (*createNode)(void* value, void* context), void* context)
{
    if (value == NULL)
    {
        return;
    }
    ListNode140126da0* node = this;
    while (node->next != NULL)
    {
        node = node->next;
    }
    if (node->item != NULL)
    {
        if (createNode != NULL)
        {
            node->next = createNode(value, context);
            return;
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        void* memory = FUN_141b0efd0(DAT_1438cc980, sizeof(ListNode140126da0), 0, false);
        node->next = memory ? new (memory) ListNode140126da0(value) : NULL;
        return;
    }
    node->item = value;
}
}   // namespace f4m_140126da0

// @f4 0x140126e70
namespace f4m_140126e70 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140126e70(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140126e70

// @f4 0x140126eb0
namespace f4m_140126eb0 {
struct BSTEventSinkTESDataHandlerPostBuildFileListEvent;  // BSTEventSink<TESDataHandlerPostBuildFileListEvent>

// BSTArray<BSTEventSink<TESDataHandlerPostBuildFileListEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkTESDataHandlerPostBuildFileListEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkTESDataHandlerPostBuildFileListEvent*));
}
}   // namespace f4m_140126eb0

// @f4 0x140126ef0
namespace f4m_140126ef0 {
struct NavMesh;  // NavMesh
class ScrapHeap;

// BSTArray<NavMesh*, BSScrapArrayAllocator>
struct NavMeshPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NavMeshPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NavMesh*));
}
}   // namespace f4m_140126ef0

// @f4 0x140126f30
namespace f4m_140126f30 {
struct TESFile;  // TESFile
class ScrapHeap;

// BSTArray<TESFile*, BSScrapArrayAllocator>
struct TESFilePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFilePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFile*));
}
}   // namespace f4m_140126f30

// @f4 0x140126f70
namespace f4m_140126f70 {
struct TESFile;  // TESFile

// BSTArray<TESFile*, BSTArrayHeapAllocator>
struct TESFilePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFilePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESFile*));
}
}   // namespace f4m_140126f70

// @f4 0x140126fb0
namespace f4m_140126fb0 {
struct TESForm;  // TESForm
class ScrapHeap;

// BSTArray<TESForm*, BSScrapArrayAllocator>
struct TESFormPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESFormPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESForm*));
}
}   // namespace f4m_140126fb0

// @f4 0x140126ff0
namespace f4m_140126ff0 {
struct BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTSmartPointerNavMeshBSTSmartPointerIntrusiveRefCountArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTSmartPointer<NavMesh,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140126ff0
