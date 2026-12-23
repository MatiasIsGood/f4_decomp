// src/f4staging/f4blk_140cd0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140cd2000
namespace f4m_140cd2000 {
// An entry of the fixed-size table.  The pointer at +0x10 is null while the
// entry is unused.  src: reasoned name from the 0x18-byte stride and the test.
struct TableSlot {
    uint64_t data[2];
    void*    owner;
};

// The table descriptor: capacity is a power of two, freeCount counts the
// unused entries, and nextSlot is where the previous probe stopped.
// src: reasoned name from the field accesses in the probing loop.
struct TableFreeList {
    uint32_t reserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextSlot;
};

// Take the first free table entry by walking backwards with a mask, or return
// null when the table is empty.  src: reasoned name from the probing loop.
TableSlot* TakeFreeTableSlot(TableFreeList* list, TableSlot* table)
{
    TableSlot* result = nullptr;
    if (list->freeCount != 0) {
        const uint32_t mask = list->capacity - 1;
        uint64_t index = list->nextSlot;
        for (;;) {
            uint32_t slot = uint32_t(index - 1) & mask;
            index = slot;
            list->nextSlot = uint32_t(index);
            TableSlot* candidate = &table[slot];
            if (candidate->owner == nullptr)
                result = candidate;
            if (result != nullptr)
                break;
        }
        list->freeCount = list->freeCount - 1;
    }
    return result;
}
}   // namespace f4m_140cd2000

// @f4 0x140cd2060
namespace f4m_140cd2060 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::RepeaterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::RepeaterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_RepeaterDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd2060

// @f4 0x140cd20c0
namespace f4m_140cd20c0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, `anonymous_namespace'::TransmitterData*>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values `anonymous_namespace'::TransmitterData*: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215Anonymous_namespace_TransmitterDataEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cd20c0

// @f4 0x140cd2120
namespace f4m_140cd2120 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_140cd2120(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_140cd2120

// @f4 0x140cd2170
namespace f4m_140cd2170 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140cd2170(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd2170

// @f4 0x140cd2190
namespace f4m_140cd2190 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140cd2190(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd2190

// @f4 0x140cd21b0
namespace f4m_140cd21b0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140cd21b0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd21b0

// @f4 0x140cd21d0
namespace f4m_140cd21d0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140cd21d0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140cd21d0

// @f4 0x140cd21f0
namespace f4m_140cd21f0 {
// FUN_140cd21f0: the first entry in [a_begin, a_end) whose pointer at +0x18 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140cd21f0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void*    value;  // 18
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140cd21f0(const Entry_140cd21f0* a_it, const Entry_140cd21f0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140cd21f0* FUN_140cd21f0(Entry_140cd21f0* a_begin, Entry_140cd21f0* a_end)
{
    while (IsEmpty_140cd21f0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140cd21f0

// @f4 0x140cd2240
namespace f4m_140cd2240 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cd2240(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((arg2 + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((arg2 + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg2 + 0xC)) = value5;
    }
}
}   // namespace f4m_140cd2240

// @f4 0x140cd2270
namespace f4m_140cd2270 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cd2270(char* arg0, char* arg1, char* arg2)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
        *reinterpret_cast<uint32_t*>(arg2) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x8));
        *reinterpret_cast<uint32_t*>((arg2 + 0x4)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((value1 + 0xC));
        *reinterpret_cast<uint32_t*>((arg2 + 0x8)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value1 + 0x10));
        *reinterpret_cast<uint32_t*>((arg2 + 0xC)) = value5;
    }
}
}   // namespace f4m_140cd2270

// @f4 0x140cd22a0
namespace f4m_140cd22a0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140cd22a0(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140cd22a0

// @f4 0x140cd2520
namespace f4m_140cd2520 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140cd2520 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140cd2520(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140cd2520::FUN_140cd2520(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140cd2520

// @f4 0x140cd2560
namespace f4m_140cd2560 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140cd2560 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140cd2560(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140cd2560::FUN_140cd2560(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140cd2560

// @f4 0x140cd26a0
namespace f4m_140cd26a0 {
bool FUN_141ac8150(void* value);
bool FUN_141ac81a0(void* value);

// src: reasoned; true when either test (FUN_141ac8150, then FUN_141ac81a0) holds. Name unknown.
bool FUN_140cd26a0(void* value)
{
    return FUN_141ac8150(value) || FUN_141ac81a0(value);
}
}   // namespace f4m_140cd26a0

// @f4 0x140cd2730
namespace f4m_140cd2730 {
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent;  // BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyFrequencyDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyFrequencyDetectionEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyFrequencyDetectionEvent*));
}
}   // namespace f4m_140cd2730

// @f4 0x140cd2760
namespace f4m_140cd2760 {
struct BSTEventSinkRadioManager_PipboyRadioTuningEvent;  // BSTEventSink<RadioManager::PipboyRadioTuningEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyRadioTuningEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyRadioTuningEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyRadioTuningEvent*));
}
}   // namespace f4m_140cd2760

// @f4 0x140cd2790
namespace f4m_140cd2790 {
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent;  // BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>

// BSTArray<BSTEventSink<RadioManager::PipboyTransmitterDetectionEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkRadioManager_PipboyTransmitterDetectionEventPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkRadioManager_PipboyTransmitterDetectionEvent*));
}
}   // namespace f4m_140cd2790

// @f4 0x140cd27c0
namespace f4m_140cd27c0 {
void FUN_140cd27c0(void* self)
{
}
}   // namespace f4m_140cd27c0

// @f4 0x140cd27d0
namespace f4m_140cd27d0 {
// Does nothing (an empty override or callback).
void FUN_140cd27d0()
{
}
}   // namespace f4m_140cd27d0

// @f4 0x140cd27e0
namespace f4m_140cd27e0 {
// Does nothing (an empty override or callback).
void FUN_140cd27e0()
{
}
}   // namespace f4m_140cd27e0

// @f4 0x140cd27f0
namespace f4m_140cd27f0 {
// Does nothing (an empty override or callback).
void FUN_140cd27f0()
{
}
}   // namespace f4m_140cd27f0

// @f4 0x140cd2800
namespace f4m_140cd2800 {
// Does nothing (an empty override or callback).
void FUN_140cd2800()
{
}
}   // namespace f4m_140cd2800

// @f4 0x140cd2810
namespace f4m_140cd2810 {
// Does nothing (an empty override or callback).
void FUN_140cd2810()
{
}
}   // namespace f4m_140cd2810

// @f4 0x140cd2820
namespace f4m_140cd2820 {
// Does nothing (an empty override or callback).
void FUN_140cd2820()
{
}
}   // namespace f4m_140cd2820

// @f4 0x140cd2830
namespace f4m_140cd2830 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cd2830Functor {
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
        Unknown140cd2830Functor functor;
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

class UnknownEvent140cd2830;
class Unknown140cd2830;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cd2830 {
public:
    virtual ~UnknownSink140cd2830();
    virtual int ProcessEvent(const UnknownEvent140cd2830* event, Unknown140cd2830* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cd2830 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cd2830*> sinks;
    BSTArray<UnknownSink140cd2830*> pendingRegisters;
    BSTArray<UnknownSink140cd2830*> pendingUnregisters;
    int8_t notifying;

    void FUN_140cd2830(const UnknownEvent140cd2830* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cd2830::FUN_140cd2830(const UnknownEvent140cd2830* event)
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
}   // namespace f4m_140cd2830

// @f4 0x140cd2b30
namespace f4m_140cd2b30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cd2b30Functor {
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
        Unknown140cd2b30Functor functor;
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

class UnknownEvent140cd2b30;
class Unknown140cd2b30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cd2b30 {
public:
    virtual ~UnknownSink140cd2b30();
    virtual int ProcessEvent(const UnknownEvent140cd2b30* event, Unknown140cd2b30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cd2b30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cd2b30*> sinks;
    BSTArray<UnknownSink140cd2b30*> pendingRegisters;
    BSTArray<UnknownSink140cd2b30*> pendingUnregisters;
    int8_t notifying;

    void FUN_140cd2b30(const UnknownEvent140cd2b30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cd2b30::FUN_140cd2b30(const UnknownEvent140cd2b30* event)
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
}   // namespace f4m_140cd2b30

// @f4 0x140cd2e30
namespace f4m_140cd2e30 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140cd2e30Functor {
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
        Unknown140cd2e30Functor functor;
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

class UnknownEvent140cd2e30;
class Unknown140cd2e30;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140cd2e30 {
public:
    virtual ~UnknownSink140cd2e30();
    virtual int ProcessEvent(const UnknownEvent140cd2e30* event, Unknown140cd2e30* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140cd2e30 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140cd2e30*> sinks;
    BSTArray<UnknownSink140cd2e30*> pendingRegisters;
    BSTArray<UnknownSink140cd2e30*> pendingUnregisters;
    int8_t notifying;

    void FUN_140cd2e30(const UnknownEvent140cd2e30* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140cd2e30::FUN_140cd2e30(const UnknownEvent140cd2e30* event)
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
}   // namespace f4m_140cd2e30
