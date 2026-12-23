// src/f4staging/f4blk_1401a0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include <new>

// @f4 0x1401aa170
namespace f4m_1401aa170 {
struct FUN_1401aa170_Key;
void* FUN_14008afa0(FUN_1401aa170_Key* key);

// Reasoned: looks the key up into the result; returns whether nothing was found.
int32_t FUN_1401aa170(void** result, FUN_1401aa170_Key* key)
{
    void* found = FUN_14008afa0(key);
    *result = found;
    return found == NULL;
}
}   // namespace f4m_1401aa170

// @f4 0x1401aa1a0
namespace f4m_1401aa1a0 {
// Visitor over item stacks: counts the stack toward the total when its owner is the wanted one (or, when allowed, it
// has no owner), and keeps going while items remain to be consumed.

void* FUN_14008afa0(void* a_extra);  // the stack's owner

struct ItemStack
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	void* extra;     // 18
	int32_t count;   // 20
};

struct OwnedCountVisitor
{
	uint32_t FUN_1401aa1a0(ItemStack* a_stack);  // 1: continue, 0: stop

	bool allowUnowned;     // 00
	void* owner;           // 08
	int32_t valueEach;     // 10
	int32_t remaining;     // 14
	int32_t total;         // 18
};

uint32_t OwnedCountVisitor::FUN_1401aa1a0(ItemStack* a_stack)
{
	void* stackOwner = FUN_14008afa0(a_stack->extra);
	bool match = !stackOwner && allowUnowned;
	match |= stackOwner && stackOwner == owner;
	if (match)
		total += a_stack->count * valueEach;
	remaining -= a_stack->count;
	return remaining > 0 ? 1 : 0;
}
}   // namespace f4m_1401aa1a0

// @f4 0x1401aa210
namespace f4m_1401aa210 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x18];
	unsigned __int64 u18;
	unsigned int u20;
};

struct Object
{
	unsigned __int64 u0;
	unsigned int u8;
};

unsigned __int64 FUN_14008a430(unsigned __int64);
unsigned int FUN_140169b10(unsigned __int64, unsigned __int64);

unsigned int FUN_1401aa210(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apArg1->u20;
	unsigned __int64 r0 = FUN_14008a430(apArg1->u18);
	unsigned __int64 v1 = r0;
	unsigned int r1 = FUN_140169b10(apThis->u0, v1);
	apThis->u8 = apThis->u8 + ((unsigned int)r1 * v0);
	return 1;
}
}   // namespace f4m_1401aa210

// @f4 0x1401aa250
namespace f4m_1401aa250 {
// The source object.  src: reasoned name
struct Some
{
    char pad000[0x18];
    void* m_p18;   // 0x18
    unsigned int m_i20;   // 0x20
};

// The owner.  src: reasoned name
struct Self
{
    void* m_p0;   // 0x00
    float m_f8;   // 0x08
};

// Resolves the source.  src: reasoned name
extern "C" void* FUN_14008a430(void* a1);

// Samples the value.  src: reasoned name
extern "C" float FUN_14016a290(void* a1, void* a2);

// Accumulates the sampled value.
// src: reasoned name
int FUN_1401aa250(Self* self, Some* a2)
{
    unsigned int n = a2->m_i20;
    float v = FUN_14016a290(self->m_p0, FUN_14008a430(a2->m_p18));
    float fn = (float)n;
    float acc = v * fn;
    self->m_f8 += acc;
    return 1;
}
}   // namespace f4m_1401aa250

// @f4 0x1401aa2c0
namespace f4m_1401aa2c0 {
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// BGSInventoryItem::Stack::~Stack  // src: PDB 1.10.155
void FUN_1401a56d0(void* stack);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* cbuffer, void* memory, bool aligned);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* cbuffer, void* initFence);

// BGSInventoryItem::Stack::`scalar deleting destructor'  // src: PDB 1.10.155
void* FUN_1401aa2c0(void* thisPtr, unsigned int flags)
{
    FUN_1401a56d0(thisPtr);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_1401aa2c0

// @f4 0x1401aa330
namespace f4m_1401aa330 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t FUN_1401aa330(PointerArray* array, void* const& item) {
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
}   // namespace f4m_1401aa330

// @f4 0x1401aa390
namespace f4m_1401aa390 {
// The scrap-backed allocator of the array.  src: reasoned name
class BSScrapArrayAllocator
{
public:
    void* m_pHeap;        // 0x00
    void* m_pData;        // 0x08
    uint32_t m_uCapacity; // 0x10
};

// The array: scrap allocator followed by the element count.  src: reasoned name
struct PointerArray
{
    BSScrapArrayAllocator m_kAllocator;  // 0x00
    BSTArrayBase m_kBase;         // 0x18
};

// src: reasoned name — appends a pointer to the array.
uint32_t FUN_1401aa390(PointerArray* self, void** value)
{
    uint32_t capacity = self->m_kAllocator.m_uCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&self->m_kAllocator);

    uint32_t index = self->m_kBase.AddUninitialized(functor, capacity, sizeof(void*));

    void** element = (void**)((uint8_t*)self->m_kAllocator.m_pData + (size_t)index * sizeof(void*));
    if (element)
        *element = *value;

    return index;
}
}   // namespace f4m_1401aa390

// @f4 0x1401aa3f0
namespace f4m_1401aa3f0 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBGSInventoryItemEvent_EventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
}
}   // namespace f4m_1401aa3f0

// @f4 0x1401aa430
namespace f4m_1401aa430 {
struct BGSEquipSlot;  // BGSEquipSlot
class ScrapHeap;

// BSTArray<BGSEquipSlot*, BSScrapArrayAllocator>
struct BGSEquipSlotPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSEquipSlotPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSEquipSlot*));
}
}   // namespace f4m_1401aa430

// @f4 0x1401aa470
namespace f4m_1401aa470 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1401aa470

// @f4 0x1401aa4a0
namespace f4m_1401aa4a0 {
extern bool FUN_14008a6d0(const void *extraData);
// src: RTTI for the functor, reasoned inventory-stack favorite test.
class IsFavoriteFunctor {
public:
  virtual bool operator()(const void *stack);
  uint32_t stackIndex;
};
bool IsFavoriteFunctor::operator()(const void *stack) {
  if (stackIndex-- == 0) {
    return FUN_14008a6d0(*reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(stack) + 0x18));
  }
  return false;
}
}   // namespace f4m_1401aa4a0

// @f4 0x1401aa4c0
namespace f4m_1401aa4c0 {
void FUN_1401aa4c0()
{
}
}   // namespace f4m_1401aa4c0

// @f4 0x1401aa4d0
namespace f4m_1401aa4d0 {
// An object with a 16-bit set of flags at +0x24.
struct FlagHolder_1401aa4d0
{
	void* unk00;             // 00
	void* unk08;             // 08
	void* unk10;             // 10
	void* unk18;             // 18
	int unk20;               // 20
	unsigned short m_flags;  // 24

	unsigned short FUN_1401aa4d0(unsigned short a_mask) const;
};

// The flags that are also set in a_mask.
unsigned short FlagHolder_1401aa4d0::FUN_1401aa4d0(unsigned short a_mask) const
{
	return m_flags & a_mask;
}
}   // namespace f4m_1401aa4d0

// @f4 0x1401aa4e0
namespace f4m_1401aa4e0 {
extern "C" uint32_t FUN_1401aa4e0(uint32_t* self)
{
    uint32_t val = *self;
    uint32_t rax = 0;

    if (val != 0)
    {
        do {
            val &= (val - 1);
            rax++;
        } while (val != 0);
    }

    return rax;
}
}   // namespace f4m_1401aa4e0

// @f4 0x1401aa500
namespace f4m_1401aa500 {
struct FUN_1401aa500_Data
{
    uint8_t unk00[0x10];
    void*   object; // 0x10
};

// Reasoned: whether the data at 0x08 holds an object.
struct FUN_1401aa500_Owner
{
    bool FUN_1401aa500() const;

    uint64_t            unk00;
    FUN_1401aa500_Data* data; // 0x08
};

bool FUN_1401aa500_Owner::FUN_1401aa500() const
{
    return data->object != NULL;
}
}   // namespace f4m_1401aa500

// @f4 0x1401aa510
namespace f4m_1401aa510 {
struct InventoryStack;

struct StackPtr
{
    InventoryStack* stack;

    void Set(InventoryStack* replacement);
};

struct InventoryStack
{
    virtual ~InventoryStack();

    long references;
    StackPtr next;

    void FUN_1401aa510(InventoryStack* stack);
};

inline void StackPtr::Set(InventoryStack* replacement)
{
    InventoryStack* previous = stack;
    if (replacement != previous)
    {
        if (replacement)
            _InterlockedIncrement(&replacement->references);
        stack = replacement;
        if (previous && _InterlockedDecrement(&previous->references) == 0)
            delete previous;
    }
}

void InventoryStack::FUN_1401aa510(InventoryStack* stack)
{
    if (stack)
    {
        stack->next.Set(next.stack);
        next.Set(stack);
    }
}
}   // namespace f4m_1401aa510

// @f4 0x1401aa5f0
namespace f4m_1401aa5f0 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
}
}   // namespace f4m_1401aa5f0

// @f4 0x1401aa620
namespace f4m_1401aa620 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1401aa620Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T>
inline T Min(T a, T b) { return a < b ? a : b; }

// A position in a BSTArray.
template <class T>
class BSTArrayIterator {
public:
    explicit BSTArrayIterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    BSTArrayIterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return BSTArrayIterator<T>(first);
    }
    BSTArrayIterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return BSTArrayIterator<T>(last);
    }

    uint32_t GetItemIndex(const T& item) const
    {
        uint32_t index = (uint32_t)-1;
        for (uint32_t i = 0; i < size && index == (uint32_t)-1; ++i) {
            if (static_cast<T*>(data)[i] == item) {
                index = i;
            }
        }
        return index;
    }

    void Add(const T& item)
    {
        Unknown1401aa620Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = static_cast<T*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    void Clear()
    {
        if (data) {
            size = 0;
        }
    }

    void RemoveFast(uint32_t index)
    {
        uint32_t moved = 1;
        uint32_t count = size - index - 1;
        if (count < moved) {
            moved = count;
        }
        MoveItems(data, index, size - moved, moved, sizeof(T));
        --size;
    }
};

class UnknownEvent1401aa620;
class Unknown1401aa620;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1401aa620 {
public:
    virtual ~UnknownSink1401aa620();
    virtual int ProcessEvent(const UnknownEvent1401aa620* event, Unknown1401aa620* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1401aa620 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1401aa620*> sinks;
    BSTArray<UnknownSink1401aa620*> pendingRegisters;
    BSTArray<UnknownSink1401aa620*> pendingUnregisters;
    int8_t notifying;

    void FUN_1401aa620(const UnknownEvent1401aa620* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1401aa620::FUN_1401aa620(const UnknownEvent1401aa620* event)
{
    FUN_1400244d0(&lock, nullptr);
    if (!notifying && pendingRegisters.size) {
        for (auto& sink : pendingRegisters) {
            if (sinks.GetItemIndex(sink) == (uint32_t)-1) {
                sinks.Add(sink);
            }
        }
        pendingRegisters.Clear();
    }
    ++notifying;
    for (auto& sink : sinks) {
        if (!pendingUnregisters.size || pendingUnregisters.GetItemIndex(sink) == (uint32_t)-1) {
            if (sink->ProcessEvent(event, this)) {
                break;
            }
        }
    }
    if (!--notifying && pendingUnregisters.size) {
        for (auto& sink : pendingUnregisters) {
            uint32_t index = sinks.GetItemIndex(sink);
            if (index != (uint32_t)-1) {
                sinks.RemoveFast(index);
            }
        }
        pendingUnregisters.Clear();
    }
    lock.Unlock();
}
}   // namespace f4m_1401aa620

// @f4 0x1401aaa20
namespace f4m_1401aaa20 {
void FUN_1400244d0(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

// Adds a sink once (to the pending list while an event is being sent) and drops it from the pending removals.
void FUN_1401aaa20(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingRegisters;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        if (list->Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    uint32_t index = source->pendingUnregisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingUnregisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_1401aaa20

// @f4 0x1401aabf0
namespace f4m_1401aabf0 {
struct BSTEventSinkBGSInventoryItemEvent_Event;  // BSTEventSink<BGSInventoryItemEvent::Event>

// BSTArray<BSTEventSink<BGSInventoryItemEvent::Event>*, BSTArrayHeapAllocator>
struct BSTEventSinkBGSInventoryItemEvent_EventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401aabf0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkBGSInventoryItemEvent_EventPtrArray::FUN_1401aabf0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkBGSInventoryItemEvent_Event*));
    size -= count;
}
}   // namespace f4m_1401aabf0

// @f4 0x1401aacc0
namespace f4m_1401aacc0 {
extern "C" {
// src: reasoned
void FUN_1400244d0(BSSpinLock* lock, const char* name);
// src: reasoned
void FUN_1401aabf0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

// src: modding community
template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = removeCount;
        if (tailCount < moveCount) {
            moveCount = tailCount;
        }
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

// src: modding community
struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink; exact owner unverified  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_1401aacc0(BSTEventSink* sink);
};

void BSTEventSource::FUN_1401aacc0(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingUnregisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingUnregisters.Push(sink);
        }
    } else {
        uint32_t sinkIdx = sinks.Find(sink);
        if (sinkIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
            FUN_1401aabf0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1401aacc0

// @f4 0x1401aae60
namespace f4m_1401aae60 {
int FUN_14008a5e0(__int64, int);
unsigned char FUN_14008a6d0(__int64);
unsigned char FUN_14008a700(__int64);

static __forceinline void Help_1(__int64& v1027, __int64& v1005, __int64& v1028, __int64& v1004, __int64& v1029, unsigned char& v1034)
{
    v1027 = (__int64)(*(__int64*)((char*)(v1005) + 16));
    v1028 = (__int64)(*(__int64*)((char*)(v1004) + 24));
    v1029 = (__int64)(*(__int64*)((char*)(v1027) + 24));
    v1034 = (unsigned char)FUN_14008a700((__int64)(v1029));
}
static __forceinline void Help_2(__int64& a2, unsigned int& v1007, __int64& v1008, __int64& a0)
{
    *(unsigned short*)((char*)((__int64)(a2)) + 36) = (unsigned short)((unsigned short)(v1007));
    v1008 = (__int64)(((*(__int64*)((char*)((__int64)(a0)) + 16))));
}

static __forceinline void Help_3(unsigned int& v1009, __int64& v1008, unsigned short& v1010, unsigned short& v1011, unsigned int& v1007, __int64& a2)
{
    v1009 = (unsigned int)(*(unsigned short*)((char*)(v1008) + 36));
    v1010 = (unsigned short)((unsigned short)(v1009) & (unsigned short)7);
    v1011 = (unsigned short)((unsigned short)(v1007) | v1010);
    *(unsigned short*)((char*)((__int64)(a2)) + 36) = (unsigned short)(v1011);
}

void FUN_1401aae60(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1003;
    __int64 v1004;
    __int64 v1005;
    unsigned int v1006;
    
    __int64 v1008;
    unsigned int v1009;
    unsigned short v1010;
    unsigned short v1011;
    __int64 v1012;
    
    unsigned char v1018;
    __int64 v1027;
    __int64 v1028;
    
    unsigned char v1034;
    __int64 v1043;
    unsigned int v1044;
    unsigned char t1;
    v1003 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 16));
    v1004 = (__int64)((__int64)(a2));
    t1 = (unsigned char)((unsigned char)*(unsigned char*)((char*)(v1003) + 36) & (unsigned char)7);
    v1005 = (__int64)((__int64)(a0));
    if (t1 != (unsigned char)0) {
        unsigned int v1007;
        v1006 = (unsigned int)(*(unsigned short*)((char*)((__int64)(a2)) + 36));
        v1007 = (unsigned int)(v1006 & (unsigned int)(-8));
        Help_2(a2, v1007, v1008, a0);
        {
            unsigned int& v1009_in1 = v1009;
            __int64& v1008_in1 = v1008;
            unsigned short& v1010_in1 = v1010;
            unsigned short& v1011_in1 = v1011;
            unsigned int& v1007_in1 = v1007;
            __int64& a2_in1 = a2;
            v1009_in1 = (unsigned int)(*(unsigned short*)((char*)(v1008_in1) + 36));
            v1010_in1 = (unsigned short)((unsigned short)(v1009_in1) & (unsigned short)7);
            v1011_in1 = (unsigned short)((unsigned short)(v1007_in1) | v1010_in1);
            *(unsigned short*)((char*)((__int64)(a2_in1)) + 36) = (unsigned short)(v1011_in1);
        }
    }
    v1012 = (__int64)(*(__int64*)((signed char*)((__int64)(a0)) + 16));
    __int64 v1013;
    v1013 = (__int64)(*(__int64*)((char*)(v1012) + 24));
    v1018 = (unsigned char)FUN_14008a6d0((__int64)(v1013));
    __int64 v1029;
    if (v1018 != (unsigned char)0) {
        Help_1(v1027, v1005, v1028, v1004, v1029, v1034);
        v1043 = (__int64)(v1028);
        v1044 = (unsigned int)(v1034);
        FUN_14008a5e0((__int64)(v1043), (int)((int)(v1044)));
    }
    return;
}
}   // namespace f4m_1401aae60

// @f4 0x1401aaee0
namespace f4m_1401aaee0 {
class ExtraDataList;

extern bool RemoveFavoriteExtraData(ExtraDataList* data);

struct Record_1401aaee0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    ExtraDataList* extraData;
};

// src: reasoned - removes favorite extra data from the record's data list.
bool RemoveFavoriteFromRecord(const void*, const void*, const Record_1401aaee0* record)
{
    return RemoveFavoriteExtraData(record->extraData);
}
}   // namespace f4m_1401aaee0

// @f4 0x1401aaef0
namespace f4m_1401aaef0 {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned __int64 u10;
	unsigned short u18;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_140098ec0(unsigned __int64, unsigned __int64, unsigned int, unsigned int);

void FUN_1401aaef0(Object* apThis, void*, Arg2* apArg2)
{
	FUN_140098ec0(apArg2->u18, apThis->u10, apThis->u18, 0);
}
}   // namespace f4m_1401aaef0

// @f4 0x1401aaf10
namespace f4m_1401aaf10 {
struct Object;
struct Arg2;

struct Object
{
	char pad00[0x10];
	unsigned char u10;
};

struct Arg2
{
	char pad00[0x18];
	unsigned __int64 u18;
};

void FUN_14008a5e0(unsigned __int64, unsigned int);

void FUN_1401aaf10(Object* apThis, void*, Arg2* apArg2)
{
	FUN_14008a5e0(apArg2->u18, apThis->u10);
}
}   // namespace f4m_1401aaf10

// @f4 0x1401aaf20
namespace f4m_1401aaf20 {
class ExtraDataList;
class TESBoundObject;
struct InventoryStack
{
    virtual ~InventoryStack();
    uint32_t refCount;
    InventoryStack* nextStack;
    ExtraDataList* extra;
};

class StackDataWriteFunctor
{
public:
    virtual void WriteDataImpl(TESBoundObject& baseObject, InventoryStack& stack) = 0;
private:
    bool shouldSplitStacks;
    bool transferEquippedToSplitStack;
};

class AlchemyItem;
extern void FUN_14008fce0(ExtraDataList* extra, AlchemyItem* poison, uint32_t count);

class SetPoisonFunctor : public StackDataWriteFunctor
{
public:
    void FUN_1401aaf20(TESBoundObject&, InventoryStack& stack);
private:
    AlchemyItem* poison;
    uint32_t count;
};

void SetPoisonFunctor::FUN_1401aaf20(TESBoundObject&, InventoryStack& stack)
{
    FUN_14008fce0(stack.extra, poison, count);
}
}   // namespace f4m_1401aaf20

// @f4 0x1401aaf40
namespace f4m_1401aaf40 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_1401aaf40 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_1401aaf40(Owner_1401aaf40* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_1401aaf40

// @f4 0x1401aaf90
namespace f4m_1401aaf90 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_1401aaf90(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_1401aaf90

// @f4 0x1401aafc0
namespace f4m_1401aafc0 {
// Returns -1 (all bits set).
int FUN_1401aafc0() { return -1; }
}   // namespace f4m_1401aafc0

// @f4 0x1401aafd0
namespace f4m_1401aafd0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1401aafd0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1401aafd0

// @f4 0x1401aaff0
namespace f4m_1401aaff0 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1401aaff0(void **item);
};

bool HolderStub::FUN_1401aaff0(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1401aaff0
