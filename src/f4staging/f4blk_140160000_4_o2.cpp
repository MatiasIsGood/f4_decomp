// src/f4staging/f4blk_140160000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <stdint.h>

// @f4 0x140164020
namespace f4m_140164020 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140164020Functor {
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
        Unknown140164020Functor functor;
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

class UnknownEvent140164020;
class Unknown140164020;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140164020 {
public:
    virtual ~UnknownSink140164020();
    virtual int ProcessEvent(const UnknownEvent140164020* event, Unknown140164020* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140164020 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140164020*> sinks;
    BSTArray<UnknownSink140164020*> pendingRegisters;
    BSTArray<UnknownSink140164020*> pendingUnregisters;
    int8_t notifying;

    void FUN_140164020(const UnknownEvent140164020* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140164020::FUN_140164020(const UnknownEvent140164020* event)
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
}   // namespace f4m_140164020

// @f4 0x140164320
namespace f4m_140164320 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140164320Functor {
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
        Unknown140164320Functor functor;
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

class UnknownEvent140164320;
class Unknown140164320;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140164320 {
public:
    virtual ~UnknownSink140164320();
    virtual int ProcessEvent(const UnknownEvent140164320* event, Unknown140164320* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140164320 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140164320*> sinks;
    BSTArray<UnknownSink140164320*> pendingRegisters;
    BSTArray<UnknownSink140164320*> pendingUnregisters;
    int8_t notifying;

    void FUN_140164320(const UnknownEvent140164320* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140164320::FUN_140164320(const UnknownEvent140164320* event)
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
}   // namespace f4m_140164320

// @f4 0x140164640
namespace f4m_140164640 {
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

struct PickRefStateChangedEvent;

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

extern BSTGlobalEvent::EventSource<PickRefStateChangedEvent >* g_1458d42c0;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<PickRefStateChangedEvent >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_1458d42c0) {
        g_1458d42c0->~EventSource();
        g_1458d42c0 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140164640

// @f4 0x140164710
namespace f4m_140164710 {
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
void FUN_140164710(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140164710

// @f4 0x1401648c0
namespace f4m_1401648c0 {
struct BSTEventSinkTESHarvestEvent_ItemHarvested;  // BSTEventSink<TESHarvestEvent::ItemHarvested>

// BSTArray<BSTEventSink<TESHarvestEvent::ItemHarvested>*, BSTArrayHeapAllocator>
struct BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1401648c0(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkTESHarvestEvent_ItemHarvestedPtrArray::FUN_1401648c0(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkTESHarvestEvent_ItemHarvested*));
    size -= count;
}
}   // namespace f4m_1401648c0

// @f4 0x140164920
namespace f4m_140164920 {
struct BSTEventSinkPickRefStateChangedEvent;  // BSTEventSink<PickRefStateChangedEvent>

// BSTArray<BSTEventSink<PickRefStateChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkPickRefStateChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140164920(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void BSTEventSinkPickRefStateChangedEventPtrArray::FUN_140164920(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, sizeof(BSTEventSinkPickRefStateChangedEvent*));
    size -= count;
}
}   // namespace f4m_140164920

// @f4 0x140164990
namespace f4m_140164990 {
extern "C" void FUN_141ba47c0(void* self);

struct NiAVObject_140164990 {
    uint8_t unk00[0x132];
    uint16_t scenegraphChange;
    uint8_t unk134[0x10];
    int32_t lastScenegraphChange;
};

extern "C" void FUN_140164990(NiAVObject_140164990* self, int32_t value)
{
    if (value >= -1) {
        uint16_t scenegraphChange = self->scenegraphChange;
        if (value < (int32_t)scenegraphChange) {
            if (self->lastScenegraphChange != value) {
                FUN_141ba47c0(self);
            }
            self->lastScenegraphChange = value;
        }
    }
}
}   // namespace f4m_140164990

// @f4 0x1401649f0
namespace f4m_1401649f0 {
extern "C" {
// src: reasoned
void FUN_1400244d0(BSSpinLock* lock, const char* name);
// src: reasoned
void FUN_1401648c0(void* array, uint32_t index, uint32_t count);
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

    void FUN_1401649f0(BSTEventSink* sink);
};

void BSTEventSource::FUN_1401649f0(BSTEventSink* sink) {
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
            FUN_1401648c0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_1401649f0

// @f4 0x140164c40
namespace f4m_140164c40 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140164c40(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140164c40

// @f4 0x140164c90
namespace f4m_140164c90 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140164c90(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140164c90

// @f4 0x140164ce0
namespace f4m_140164ce0 {
extern void* DAT_142c5a228[];

void** FUN_140164ce0(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142c5a228;
	return apThis;
}
}   // namespace f4m_140164ce0

// @f4 0x140164d00
namespace f4m_140164d00 {
void FUN_140164d00(void* rcx)
{
    *(uintptr_t*)((uintptr_t)rcx + 8) = 0;
}
}   // namespace f4m_140164d00

// @f4 0x140164d10
namespace f4m_140164d10 {
// Does nothing (an empty override or callback).
void FUN_140164d10()
{
}
}   // namespace f4m_140164d10

// @f4 0x140164d20
namespace f4m_140164d20 {
// src: FO4 RTTI identifies BaseFormComponent and TESRaceForm.
class BaseFormComponent{public:virtual ~BaseFormComponent();};class TESRaceForm:public BaseFormComponent{public:void* race;void FUN_140164d20(BaseFormComponent*);};void TESRaceForm::FUN_140164d20(BaseFormComponent* value){TESRaceForm* other=dynamic_cast<TESRaceForm*>(value);if(other)race=other->race;}
}   // namespace f4m_140164d20

// @f4 0x140164d70
namespace f4m_140164d70 {
uint64_t FUN_140153690(uint64_t, uint32_t);
uint64_t FUN_1401549f0(uint64_t, uint64_t);
uint64_t FUN_140152c90(uint32_t);
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
typedef uint64_t (*MemberCallback140164d70_73)(uint64_t);

extern unsigned char DAT_1436d7e80[];
extern unsigned char DAT_1436cb140[];

void FUN_140164d70(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value101 == 0)) {
        const uint32_t value231 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
        outputValue1 = value231;
        const uint64_t callResult361 = FUN_140153690(arg2, (static_cast<uint32_t>(arg2) | 0xffffffffu));
        FUN_1401549f0(reinterpret_cast<uintptr_t>(&outputValue1), callResult361);
        const uint32_t value541 = outputValue1;
        const uint64_t callResult581 = FUN_140152c90(value541);
        const uint64_t callResult901 = FUN_142936c62(callResult581, 0, reinterpret_cast<uintptr_t>(DAT_1436cb140), reinterpret_cast<uintptr_t>(DAT_1436d7e80), 0);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult901;
        if (!(callResult901 != 0)) {
            if (!(arg2 == 0)) {
                const uint64_t value1091 = *reinterpret_cast<const uint64_t*>(arg2);
                (*reinterpret_cast<const MemberCallback140164d70_73*>(value1091 + 0x1c8))(arg2);
            }
        }
    }
}
}   // namespace f4m_140164d70

// @f4 0x140164e30
namespace f4m_140164e30 {
extern "C" void* DAT_1436d62a0;
extern "C" void* DAT_1436cb140;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* dstType, int flag);

extern "C" void* FUN_140164e30(void* obj)
{
    void* result = FUN_142936c62(obj, nullptr, &DAT_1436cb140, &DAT_1436d62a0, 0);
    if (result != nullptr) {
        return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 8);
    }
    return nullptr;
}
}   // namespace f4m_140164e30

// @f4 0x140164e70
namespace f4m_140164e70 {
extern "C" void* DAT_1436d62a0;
extern "C" void* DAT_1436cb140;
extern "C" void* DAT_142c4bb83;
extern "C" void* FUN_142936c62(void* obj, void* type, void* srcType, void* targetType, int flag);

extern "C" void* FUN_140164e70(void* obj)
{
    void* p = FUN_142936c62(obj, nullptr, &DAT_1436cb140, &DAT_1436d62a0, 0);
    if (p != nullptr) {
        void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 8);
        if (q != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(q);
            return reinterpret_cast<void*(*)(void*)>(vtbl[0x3a])(q);
        }
    }
    return &DAT_142c4bb83;
}
}   // namespace f4m_140164e70

// @f4 0x140164ec0
namespace f4m_140164ec0 {
struct Record_140164ec0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
};
bool FUN_140164ec0(Record_140164ec0* record, unsigned __int64 value)
{
    record->unk08 = value;
    return true;
}
}   // namespace f4m_140164ec0

// @f4 0x140164ed0
namespace f4m_140164ed0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_140164ed0(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_140164ed0

// @f4 0x140164ee0
namespace f4m_140164ee0 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140164ee0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140164ee0

// @f4 0x140164f60
namespace f4m_140164f60 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140164f60(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140164f60

// @f4 0x140164ff0
namespace f4m_140164ff0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_140164ff0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140164ff0
