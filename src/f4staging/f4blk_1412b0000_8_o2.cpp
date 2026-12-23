// src/f4staging/f4blk_1412b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1412b8080
namespace f4m_1412b8080 {
void FUN_1412b8080(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 4);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1412b8080

// @f4 0x1412b80e0
namespace f4m_1412b80e0 {
// Stand-in: its values are not used here.
enum INTERFACE_LIGHT_SCHEME {
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x1412b80e0
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<INTERFACE_LIGHT_SCHEME> BSTArray<INTERFACE_LIGHT_SCHEME, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<INTERFACE_LIGHT_SCHEME>);
}   // namespace f4m_1412b80e0

// @f4 0x1412b8180
namespace f4m_1412b8180 {
struct PointerStorage
{
    void** entries;
    uint32_t capacity;
};

bool FUN_141b10ff0(PointerStorage* storage, uint32_t capacity, uint32_t entrySize);
bool FUN_141b11070(PointerStorage* storage, uint32_t capacity, uint32_t count,
                   uint32_t firstMovedEntry, uint32_t firstNewEntry, uint32_t entrySize);

struct PointerArray
{
    PointerStorage storage;
    uint32_t count;

    void Clear()
    {
        if (storage.entries)
            count = 0;
    }

    bool FUN_1412b8180(uint32_t newCount);
};

bool PointerArray::FUN_1412b8180(uint32_t newCount)
{
    bool resized = true;
    if (newCount == 0)
    {
        Clear();
    }
    else if (newCount == count)
    {
        resized = newCount == count;
    }
    else if (newCount > storage.capacity)
    {
        resized = storage.capacity == 0
            ? FUN_141b10ff0(&storage, newCount, sizeof(void*))
            : FUN_141b11070(&storage, newCount, count, 0, 0, sizeof(void*));
    }

    if (resized)
        count = newCount;
    return resized;
}
}   // namespace f4m_1412b8180

// @f4 0x1412b82e0
namespace f4m_1412b82e0 {
uint64_t FUN_1404a8e50();
uint64_t FUN_1412b9090(uint64_t, uint64_t);

extern unsigned char DAT_142d8d2f8[];
extern unsigned char DAT_142d8d310[];
extern uint64_t DAT_145adc510;
extern unsigned char DAT_142d8d2e0[];
extern unsigned char DAT_142d8d2c8[];
extern uint64_t DAT_145a73648;

uint64_t FUN_1412b82e0(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2f8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d310);
    FUN_1404a8e50();
    const uint64_t value4 = DAT_145adc510;
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d2e0);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
        DAT_145a73648 = 0;
        return reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
    }
    FUN_1412b9090((value4 + 16), arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(DAT_142d8d2e0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
    DAT_145a73648 = 0;
    return reinterpret_cast<uintptr_t>(DAT_142d8d2c8);
}
}   // namespace f4m_1412b82e0

// @f4 0x1412b8360
namespace f4m_1412b8360 {
char* FUN_14006b2a0(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_1412b8360(char* p0)
{
    char* r1 = FUN_14006b2a0(p0);
    char* v2 = *reinterpret_cast<char**>((r1 + 0x6C8));
    *reinterpret_cast<char**>((p0 + 0x18)) = v2;
    return 0;
}
}   // namespace f4m_1412b8360

// @f4 0x1412b8390
namespace f4m_1412b8390 {
struct BlurEvent {
    enum BlurEventType : int {
        kStart = 0,
        kStop = 1,
    };

    BlurEventType eEventType;
};

enum BSEventNotifyControl : int {
    kBSEventNotifyControl_Continue = 0,
    kBSEventNotifyControl_Stop = 1,
};

template <class T>
class BSTEventSource;

class TESImageSpaceModifier;
class NiAVObject;

class ImageSpaceModifierInstanceForm {
public:
    static ImageSpaceModifierInstanceForm* Trigger(TESImageSpaceModifier*, float, NiAVObject*);  // 0x140396840
    static void Stop(TESImageSpaceModifier*);  // 0x140396c50
};

extern float DAT_142c48d60;

class UIBlurManager {
public:
    virtual BSEventNotifyControl ProcessEvent(const BlurEvent& arEvent, BSTEventSource<BlurEvent>*);

private:
    char reserved0[8];
    TESImageSpaceModifier* pBlurEffect;
    unsigned int uiBlurCount;
    char reserved1[12];
};

// src: PC_PDB_2019 0x1412b8390
BSEventNotifyControl UIBlurManager::ProcessEvent(const BlurEvent& arEvent, BSTEventSource<BlurEvent>*)
{
    switch (arEvent.eEventType) {
    case BlurEvent::kStart:
        if (uiBlurCount == 0)
            ImageSpaceModifierInstanceForm::Trigger(pBlurEffect, DAT_142c48d60, nullptr);
        ++uiBlurCount;
        break;
    case BlurEvent::kStop:
        if (uiBlurCount != 0 && --uiBlurCount == 0)
            ImageSpaceModifierInstanceForm::Stop(pBlurEffect);
        break;
    }

    return kBSEventNotifyControl_Continue;
}
}   // namespace f4m_1412b8390

// @f4 0x1412b83f0
namespace f4m_1412b83f0 {
extern "C" void FUN_140396c50(void*);

struct Self1412b83f0 {
    long long f0;
    long long f1;
    long long f2;
    void* ptr;
};

void FUN_1412b83f0(Self1412b83f0* self)
{
    FUN_140396c50(self->ptr);
}
}   // namespace f4m_1412b83f0

// @f4 0x1412b8400
namespace f4m_1412b8400 {
struct Source {
    char prefix[0x18];
    void* handle;
    uint32_t count;
};

struct Node;
Node* FUN_140396840(void* handle, float scale, void* argument);

void FUN_1412b8400(const Source* source)
{
    if (source->count > 0)
        FUN_140396840(source->handle, 1.0f, 0);
}
}   // namespace f4m_1412b8400

// @f4 0x1412b8430
namespace f4m_1412b8430 {
extern float DAT_142c48d60;

void FUN_140396840(void* target, float a, bool b);

struct NestedCounterOwner_1412b8430
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* target;
    uint32_t depth;
};

void FUN_1412b8430(NestedCounterOwner_1412b8430* owner)
{
    if (owner->depth == 0)
    {
        FUN_140396840(owner->target, DAT_142c48d60, false);
    }
    owner->depth++;
}
}   // namespace f4m_1412b8430

// @f4 0x1412b84d0
namespace f4m_1412b84d0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1412b84d0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b84d0

// @f4 0x1412b8520
namespace f4m_1412b8520 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_1412b8520(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1412b8520

// @f4 0x1412b8570
namespace f4m_1412b8570 {
extern unsigned char DAT_145adc520[];
extern void* DAT_145adc510;
void* FUN_1412b8890(void*, void*);

void FUN_1412b8570(void* apArg1)
{
    if (DAT_145adc510 == 0)
    {
        DAT_145adc510 = FUN_1412b8890(DAT_145adc520, apArg1);
    }
}
}   // namespace f4m_1412b8570

// @f4 0x1412b85a0
namespace f4m_1412b85a0 {
extern unsigned char DAT_145adc520[];
extern void* DAT_145adc510;
void* FUN_1412b8890(void*, void*);

void FUN_1412b85a0(void* apArg1)
{
    if (DAT_145adc510 == 0)
    {
        DAT_145adc510 = FUN_1412b8890(DAT_145adc520, apArg1);
    }
}
}   // namespace f4m_1412b85a0

// @f4 0x1412b85d0
namespace f4m_1412b85d0 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<BlurEvent>*, BSTEventSink<BlurEvent>*>: tells whether two items are the same.
struct BSTEventSinkBlurEventEqualFunctor {
    bool operator()(const BSTEventSinkBlurEvent* a, const BSTEventSinkBlurEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkBlurEventPtrArray& array, BSTEventSinkBlurEvent*& key, BSTEventSinkBlurEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkBlurEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412b85d0

// @f4 0x1412b8630
namespace f4m_1412b8630 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBlurEventPtrArray& array, BSTEventSinkBlurEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBlurEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace f4m_1412b8630

// @f4 0x1412b8700
namespace f4m_1412b8700 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_1412b8700: construct the array allocator and base, then return it.
void* FUN_1412b8700(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_1412b8700

// @f4 0x1412b8740
namespace f4m_1412b8740 {
// The array halves' constructors.  src: BSTArray.h note
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        FUN_141b10fd0(&heap);
        FUN_141b10d00(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1412B8740 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1412B8740();
};

// Starts unlocked with empty lists.
LockedLists1412B8740::LockedLists1412B8740() : flag(false)
{
}
}   // namespace f4m_1412b8740

// @f4 0x1412b8940
namespace f4m_1412b8940 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1412b8940();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBlurEventPtrArray::FUN_1412b8940()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1412b8940

// @f4 0x1412b89a0
namespace f4m_1412b89a0 {
// FUN_1412b89a0: destructor body of a record holding three simple arrays; destroys them from
// last to first.

void FUN_141b10fc0(BSTArrayBase* a_base);
void FUN_141b11250(BSTArrayHeapAllocator* a_allocator);

struct SimpleArray
{
    ~SimpleArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
        FUN_141b11250(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ArrayRecord
{
    void FUN_1412b89a0();

    void* unk00;
    SimpleArray first;
    SimpleArray second;
    SimpleArray third;
};

void ArrayRecord::FUN_1412b89a0()
{
    third.~SimpleArray();
    second.~SimpleArray();
    first.~SimpleArray();
}
}   // namespace f4m_1412b89a0

// @f4 0x1412b8aa0
namespace f4m_1412b8aa0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];
// The event source's singleton pointer.
extern void* DAT_145adc510;

struct EventSource1412b8aa0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10

    void FUN_1412b8aa0();
};
// BSTEventSource destructor.
void FUN_1412b89a0(void* source);

// BSTGlobalEvent::EventSource<...> destructor: destroy the source, become a KillSDMEvent sink, clear the singleton.
void EventSource1412b8aa0::FUN_1412b8aa0()
{
    FUN_1412b89a0(source);
    vftable = DAT_142c4b900;
    DAT_145adc510 = NULL;
}
}   // namespace f4m_1412b8aa0

// @f4 0x1412b8b00
namespace f4m_1412b8b00 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

struct BlurEvent;

// src: RTTI (BSTEventSink<BlurEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* FUN_1412b8b00(unsigned int flags);
};

template <>
void* BSTEventSink<BlurEvent>::FUN_1412b8b00(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1412b8b00

// @f4 0x1412b8b50
namespace f4m_1412b8b50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace DefaultObjectsReadyEvent {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@DefaultObjectsReadyEvent@@@@)
template <>
class BSTEventSink<DefaultObjectsReadyEvent::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<DefaultObjectsReadyEvent::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<DefaultObjectsReadyEvent::Event>* object, unsigned int flags)
{
    object->BSTEventSink<DefaultObjectsReadyEvent::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1412b8b50

// @f4 0x1412b8ba0
namespace f4m_1412b8ba0 {
// vftable of BSTEventSink<BSTGlobalEvent::KillSDMEvent>.  src: RTTI
extern const void* const DAT_142c4b900[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void FUN_141b0f450(void* heap, int* state);
void FUN_141b0f2e0(void* heap, void* block, bool aligned);

// The event source's singleton pointer.
extern void* DAT_145adc510;

struct EventSource1412b8ba0 {
    const void* const* vftable;  // 00
    char pad08[8];
    char source[0x50];           // 10 (BSTEventSource)

    EventSource1412b8ba0* FUN_1412b8ba0(uint32_t flags);
};
// BSTEventSource destructor.
void FUN_1412b89a0(void* source);

// src: RTTI - BSTGlobalEvent::EventSource<BSTValueRequestEvent<ExperienceMeterDisplayEvent> >, virtual function
// slot 0: scalar deleting destructor; clears the singleton.
EventSource1412b8ba0* EventSource1412b8ba0::FUN_1412b8ba0(uint32_t flags)
{
    FUN_1412b89a0(source);
    vftable = DAT_142c4b900;
    DAT_145adc510 = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1412b8ba0

// @f4 0x1412b8c10
namespace f4m_1412b8c10 {
class UIBlurManager;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_1412b82e0(UIBlurManager* manager);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

UIBlurManager* FUN_1412b8c10(UIBlurManager* manager, uint32_t deleteFlags)
{
    FUN_1412b82e0(manager);
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, manager, false);
    }
    return manager;
}
}   // namespace f4m_1412b8c10

// @f4 0x1412b8c70
namespace f4m_1412b8c70 {
// BSTArray<void*, BSTArrayHeapAllocator>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a pointer and hands back its index, or -1 when the array could not grow.
uint32_t FUN_1412b8c70(PtrArray* array, void* const& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1412b8c70

// @f4 0x1412b8cd0
namespace f4m_1412b8cd0 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBlurEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBlurEvent*));
}
}   // namespace f4m_1412b8cd0

// @f4 0x1412b8d10
namespace f4m_1412b8d10 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBlurEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1412b8d10

// @f4 0x1412b8d60
namespace f4m_1412b8d60 {
// BSTGlobalEvent::EventSource<BlurEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlurEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlurEvent();
};

extern BSTGlobalEvent_EventSourceBlurEvent* g_145adc510;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBlurEventSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlurEventSDM::KillSDM()
{
    if (g_145adc510) {
        g_145adc510->~BSTGlobalEvent_EventSourceBlurEvent();
        g_145adc510 = nullptr;
    }
}
}   // namespace f4m_1412b8d60

// @f4 0x1412b8d90
namespace f4m_1412b8d90 {
// BSTGlobalEvent::EventSource<BlurEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBlurEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBlurEvent();
};

extern BSTGlobalEvent_EventSourceBlurEvent* g_145adc510;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BlurEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BlurEvent>>>>
struct BSTGlobalEvent_EventSourceBlurEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBlurEventSDMBase::KillSDM()
{
    if (g_145adc510) {
        g_145adc510->~BSTGlobalEvent_EventSourceBlurEvent();
        g_145adc510 = nullptr;
    }
}
}   // namespace f4m_1412b8d90

// @f4 0x1412b8dc0
namespace f4m_1412b8dc0 {
struct BSTEventSinkBlurEvent;  // BSTEventSink<BlurEvent>

// BSTArray<BSTEventSink<BlurEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBlurEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBlurEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBlurEvent*));
}
}   // namespace f4m_1412b8dc0

// @f4 0x1412b8df0
namespace f4m_1412b8df0 {
// What an event sink tells its source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    BSEventNotifyControl_Continue = 0,
    BSEventNotifyControl_Stop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(Event& event, BSTEventSource<Event>* source) = 0;
};

struct BlurEvent;

namespace BSTGlobalEvent {
// Sent when the singletons are torn down.  src: RTTI
struct KillSDMEvent;
}

// The source of KillSDM events.  src: RTTI
template <>
class BSTEventSource<BSTGlobalEvent::KillSDMEvent> {
public:
    // BSTEventSource<BSTGlobalEvent::KillSDMEvent>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void FUN_14002fe80(BSTEventSink<BSTGlobalEvent::KillSDMEvent>* sink);
};

namespace BSTGlobalEvent {
// The global source of one event type: a singleton that removes itself when the singletons are torn down.
// src: RTTI
template <class Event>
class EventSource : public BSTEventSink<KillSDMEvent> {
public:
    BSEventNotifyControl ProcessEvent(KillSDMEvent& event, BSTEventSource<KillSDMEvent>* source);
};
}

extern BSTGlobalEvent::EventSource<BlurEvent >* g_145adc510;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BlurEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145adc510) {
        g_145adc510->~EventSource();
        g_145adc510 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_1412b8df0

// @f4 0x1412b8e80
namespace f4m_1412b8e80 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_1412b8e80(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_1412b8e80
