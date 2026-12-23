// src/f4staging/f4blk_140a00000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>

// @f4 0x140a09050
namespace f4m_140a09050 {
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent* g_145a60368;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSingleton::KillSDM()
{
    if (g_145a60368) {
        g_145a60368->~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
        g_145a60368 = nullptr;
    }
}
}   // namespace f4m_140a09050

// @f4 0x140a09080
namespace f4m_140a09080 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent* g_145a60360;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSingleton::KillSDM()
{
    if (g_145a60360) {
        g_145a60360->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
        g_145a60360 = nullptr;
    }
}
}   // namespace f4m_140a09080

// @f4 0x140a090b0
namespace f4m_140a090b0 {
// BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent* g_145a60368;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<PlayerActiveEffectIconsEvent>>>>
struct BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEventSDMBase::KillSDM()
{
    if (g_145a60368) {
        g_145a60368->~BSTGlobalEvent_EventSourcePlayerActiveEffectIconsEvent();
        g_145a60368 = nullptr;
    }
}
}   // namespace f4m_140a090b0

// @f4 0x140a090e0
namespace f4m_140a090e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent* g_145a60360;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEventSDMBase::KillSDM()
{
    if (g_145a60360) {
        g_145a60360->~BSTGlobalEvent_EventSourceBSTValueRequestEventPlayerActiveEffectIconsEvent();
        g_145a60360 = nullptr;
    }
}
}   // namespace f4m_140a090e0

// @f4 0x140a09110
namespace f4m_140a09110 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a09110(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a09110

// @f4 0x140a09140
namespace f4m_140a09140 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void FUN_140a09140(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace f4m_140a09140

// @f4 0x140a09170
namespace f4m_140a09170 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a09170Functor {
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
        Unknown140a09170Functor functor;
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

class UnknownEvent140a09170;
class Unknown140a09170;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a09170 {
public:
    virtual ~UnknownSink140a09170();
    virtual int ProcessEvent(const UnknownEvent140a09170* event, Unknown140a09170* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a09170 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a09170*> sinks;
    BSTArray<UnknownSink140a09170*> pendingRegisters;
    BSTArray<UnknownSink140a09170*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a09170(const UnknownEvent140a09170* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a09170::FUN_140a09170(const UnknownEvent140a09170* event)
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
}   // namespace f4m_140a09170

// @f4 0x140a09530
namespace f4m_140a09530 {
void FUN_140a09490();

int FUN_140a09530()
{
    FUN_140a09490();
    return 0;
}
}   // namespace f4m_140a09530

// @f4 0x140a09540
namespace f4m_140a09540 {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* DAT_145a60368;
void FUN_14002fe80(void* target, void* source);

// src: REASONED; Runs the callback and releases the static object.
int FUN_140a09540(void* source, void*, void* target) {
    FUN_14002fe80(target, source);
    if (DAT_145a60368) {
        DAT_145a60368->Destroy(false);
        DAT_145a60368 = nullptr;
    }
    return 0;
}
}   // namespace f4m_140a09540

// @f4 0x140a09580
namespace f4m_140a09580 {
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

template <class T0>
class BSTValueRequestEvent;
struct PlayerActiveEffectIconsEvent;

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

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent > >* g_145a60360;  // the singleton, in a static buffer

// src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerActiveEffectIconsEvent > >::ProcessEvent(KillSDMEvent& event,
                                                                     BSTEventSource<KillSDMEvent>* source)
{
    source->FUN_14002fe80(this);
    if (g_145a60360) {
        g_145a60360->~EventSource();
        g_145a60360 = nullptr;
    }
    return BSEventNotifyControl_Continue;
}
}   // namespace f4m_140a09580

// @f4 0x140a095c0
namespace f4m_140a095c0 {
class HUDActiveEffectsDisplay;

bool FUN_140a095c0(const HUDActiveEffectsDisplay*)
{
    return false;
}
}   // namespace f4m_140a095c0

// @f4 0x140a095d0
namespace f4m_140a095d0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* FUN_140a095d0(void* object)
{
    return object;
}
}   // namespace f4m_140a095d0

// @f4 0x140a095e0
namespace f4m_140a095e0 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* FUN_140a095e0(void* object)
{
    return object;
}
}   // namespace f4m_140a095e0

// @f4 0x140a095f0
namespace f4m_140a095f0 {
struct StaticObject;

extern StaticObject DAT_145a603e0;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FUN_140a095f0()
{
    return &DAT_145a603e0;
}
}   // namespace f4m_140a095f0

// @f4 0x140a09600
namespace f4m_140a09600 {
struct StaticObject;

extern StaticObject DAT_145a60370;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FUN_140a09600()
{
    return &DAT_145a60370;
}
}   // namespace f4m_140a09600

// @f4 0x140a09610
namespace f4m_140a09610 {
// src: reasoned name. An object with a uint8_t field at +0x28.
struct FieldHolder_u8_28 {
    char unk00[0x28];
    uint8_t field;  // 28
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_140a09610(const FieldHolder_u8_28* holder)
{
    return holder->field;
}
}   // namespace f4m_140a09610

// @f4 0x140a09620
namespace f4m_140a09620 {
// Returns the object itself: an accessor that hands back its own address.
// src: reasoned name from what the bytes do
void* FUN_140a09620(void* object)
{
    return object;
}
}   // namespace f4m_140a09620

// @f4 0x140a09630
namespace f4m_140a09630 {
// src: reasoned name. An object with a uint8_t field at +0x20.
struct FieldHolder_u8_20 {
    char unk00[0x20];
    uint8_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_140a09630(const FieldHolder_u8_20* holder)
{
    return holder->field;
}
}   // namespace f4m_140a09630

// @f4 0x140a09640
namespace f4m_140a09640 {
// src: reasoned name. An object with a uint8_t field at +0x20.
struct FieldHolder_u8_20 {
    char unk00[0x20];
    uint8_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t FUN_140a09640(const FieldHolder_u8_20* holder)
{
    return holder->field;
}
}   // namespace f4m_140a09640

// @f4 0x140a09650
namespace f4m_140a09650 {
extern void* DAT_145a60368;

bool FUN_140a09650()
{
    return DAT_145a60368 != 0;
}
}   // namespace f4m_140a09650

// @f4 0x140a09660
namespace f4m_140a09660 {
extern void* DAT_145a60360;

bool FUN_140a09660()
{
    return DAT_145a60360 != 0;
}
}   // namespace f4m_140a09660

// @f4 0x140a09670
namespace f4m_140a09670 {
extern void* DAT_145a60368;

void* FUN_140a09670()
{
    return DAT_145a60368;
}
}   // namespace f4m_140a09670

// @f4 0x140a09680
namespace f4m_140a09680 {
// A global singleton pointer.
extern void* DAT_145a60360;

// Returns the singleton stored at DAT_145a60360.
void* FUN_140a09680()
{
    return DAT_145a60360;
}
}   // namespace f4m_140a09680

// @f4 0x140a09690
namespace f4m_140a09690 {
extern void* DAT_145a60368;

void* FUN_140a09690()
{
    return DAT_145a60368;
}
}   // namespace f4m_140a09690

// @f4 0x140a096a0
namespace f4m_140a096a0 {
extern void* DAT_145a60360;

void* FUN_140a096a0()
{
    return DAT_145a60360;
}
}   // namespace f4m_140a096a0

// @f4 0x140a096b0
namespace f4m_140a096b0 {
struct StaticObject;

extern StaticObject DAT_145a60368;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FUN_140a096b0()
{
    return &DAT_145a60368;
}
}   // namespace f4m_140a096b0

// @f4 0x140a096c0
namespace f4m_140a096c0 {
struct StaticObject;

extern StaticObject DAT_145a60360;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FUN_140a096c0()
{
    return &DAT_145a60360;
}
}   // namespace f4m_140a096c0

// @f4 0x140a096d0
namespace f4m_140a096d0 {
// Returns the object it was handed unchanged.
void* FUN_140a096d0(void* object)
{
    return object;
}
}   // namespace f4m_140a096d0

// @f4 0x140a096e0
namespace f4m_140a096e0 {
// Returns the object it was called on unchanged.
void* FUN_140a096e0(void* self)
{
    return self;
}
}   // namespace f4m_140a096e0

// @f4 0x140a096f0
namespace f4m_140a096f0 {
// Returns the object pointer it is given.
void* FUN_140a096f0(void* object)
{
    return object;
}
}   // namespace f4m_140a096f0

// @f4 0x140a09700
namespace f4m_140a09700 {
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
void FUN_140a09700(EventSinkLists* source, void* sink)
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
}   // namespace f4m_140a09700

// @f4 0x140a098d0
namespace f4m_140a098d0 {
void FUN_140a098d0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a098d0

// @f4 0x140a09930
namespace f4m_140a09930 {
void FUN_140a09930(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_140a09930

// @f4 0x140a099b0
namespace f4m_140a099b0 {
// src: reasoned name. An optional value with its flag at +0x20.
struct OptionalAssignedF20 {
    char value[0x20];  // 00
    bool present;       // 20
};

void FUN_140a09f90(OptionalAssignedF20* optional, const void* value);  // assigns over the held value
void FUN_140a09f60(OptionalAssignedF20* optional, const void* value);  // constructs the value in place

// src: reasoned name (one instance of an optional assignment template). Assigns over the held value, or
// constructs it and marks it held when the optional is empty.
void FUN_140a099b0(OptionalAssignedF20* optional, const void* value)
{
    if (optional->present) {
        FUN_140a09f90(optional, value);
    } else {
        FUN_140a09f60(optional, value);
        optional->present = true;
    }
}
}   // namespace f4m_140a099b0

// @f4 0x140a09a10
namespace f4m_140a09a10 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a098d0(void* array, uint32_t index, uint32_t count);
}

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    FUN_1400244d0(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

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

struct BSTEventSink;

// BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    void FUN_140a09a10(BSTEventSink* sink);
};

void BSTEventSource::FUN_140a09a10(BSTEventSink* sink) {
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
            FUN_140a098d0(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140a09a10

// @f4 0x140a09c70
namespace f4m_140a09c70 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_140a09c70(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a09c70

// @f4 0x140a09cc0
namespace f4m_140a09cc0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a09cc0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a09cc0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a09cc0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a09cc0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a09cc0(void* context, Entry140a09cc0** item)
{
    EntryManager140a09cc0* manager = DAT_1458cd0a0;
    Entry140a09cc0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a09cc0

// @f4 0x140a09d10
namespace f4m_140a09d10 {
// src: reasoned — constant 2
int FUN_140a09d10()
{
    return 2;
}
}   // namespace f4m_140a09d10

// @f4 0x140a09d20
namespace f4m_140a09d20 {
extern uint32_t DAT_14375c9d0;  // the stored level

// src: reasoned name. Returns the stored level, at most 2.
uint32_t FUN_140a09d20()
{
    uint32_t level = DAT_14375c9d0;
    uint32_t limit = 2;
    return level > limit ? limit : level;
}
}   // namespace f4m_140a09d20

// @f4 0x140a09d40
namespace f4m_140a09d40 {
extern uint32_t DAT_14375c9d0;  // the stored level

// src: reasoned name. Stores the level, at most 2.
void FUN_140a09d40(uint32_t level)
{
    uint32_t limit = 2;
    DAT_14375c9d0 = level > limit ? limit : level;
}
}   // namespace f4m_140a09d40

// @f4 0x140a09d60
namespace f4m_140a09d60 {
uint64_t FUN_140c421c0();
uint64_t FUN_140a0a980(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_140a09d60(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value3 == 0) {
        const uint64_t callResult1 = FUN_140c421c0();
        *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(callResult1);
        const uint64_t callResult2 = FUN_140a0a980(arg2);
        *reinterpret_cast<uint32_t*>(arg1 + 0xc) = static_cast<uint32_t>(callResult2);
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value3)->value);
    const uint64_t callResult1 = FUN_140c421c0();
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = static_cast<uint32_t>(callResult1);
    const uint64_t callResult2 = FUN_140a0a980(arg2);
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = static_cast<uint32_t>(callResult2);
    return arg1;
}
}   // namespace f4m_140a09d60

// @f4 0x140a09dc0
namespace f4m_140a09dc0 {
struct MagicItemData_140a09dc0
{
    char pad00[0x70];
    uint32_t flags;                   // 0x70
    char pad74[0xc8 - 0x74];
    float baseDuration;               // 0xc8
};

class EffectItem
{
public:
    char pad00[0x10];
    MagicItemData_140a09dc0* setting; // 0x10
    int GetDuration() const throw();
};

struct ActiveEffect_140a09dc0
{
    char pad00[0x50];
    EffectItem* pEffect;    // 0x50
};

struct SmartPtr_140a09dc0
{
    ActiveEffect_140a09dc0* ptr;
};

bool FUN_140c422e0(const SmartPtr_140a09dc0& effect, float duration);

struct PlayerActiveEffectData
{
    SmartPtr_140a09dc0 spEffect;      // 0x00
    uint32_t eEffectID;               // 0x08
    uint32_t eColor;                  // 0x0c

    bool ShouldDisplayOnPipboy() const;
};

// src: PC_PDB_2019 0x140a09dc0
bool PlayerActiveEffectData::ShouldDisplayOnPipboy() const
{
    float duration = 0.0f;
    if (spEffect.ptr && spEffect.ptr->pEffect)
    {
        EffectItem* item = spEffect.ptr->pEffect;
        float base = (item->setting->flags & 0x600) == 0 ? item->setting->baseDuration : 0.0f;
        duration = (float)item->GetDuration() + base;
    }
    return FUN_140c422e0(spEffect, duration);
}
}   // namespace f4m_140a09dc0

// @f4 0x140a09ed0
namespace f4m_140a09ed0 {
struct Base_140a09ed0
{
    char pad00[0x70];
    uint32_t flags;         // 0x70
    char pad74[0xc8 - 0x74];
    float value;            // 0xC8
};

struct Inner_140a09ed0
{
    char pad00[0x10];
    Base_140a09ed0* base;   // 0x10
};

struct Outer_140a09ed0
{
    char pad00[0x50];
    Inner_140a09ed0* inner; // 0x50
};

int FUN_14006d290(Inner_140a09ed0* inner);

float FUN_140a09ed0(Outer_140a09ed0** self)
{
    float result = 0.0f;
    Outer_140a09ed0* outer = *self;
    if (outer) {
        Inner_140a09ed0* inner = outer->inner;
        if (inner) {
            if (!(inner->base->flags & 0x600))
                result = inner->base->value;
            return (float)FUN_14006d290(inner) + result;
        }
    }
    return result;
}
}   // namespace f4m_140a09ed0

// @f4 0x140a09f60
namespace f4m_140a09f60 {
// src: reasoned name. A 0x20-byte plain record copied as a block.
struct Block20 {
    char bytes[0x20];

    Block20* FUN_140a09f60(const Block20* other);
};

// Copies the other record (one instance of a block-copy helper) and returns this.
Block20* Block20::FUN_140a09f60(const Block20* other)
{
    memcpy_s(this, 0x20, other, 0x20);
    return this;
}
}   // namespace f4m_140a09f60

// @f4 0x140a09f90
namespace f4m_140a09f90 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, size_t destinationSize, const void* source,
                                                      size_t count);

// src: reasoned name. A 0x20-byte value copied whole.
struct AssignedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name (operator= on the 0x20-byte value). Copies the other value with memcpy_s unless it is this one;
// returns this one.
AssignedBlock20* FUN_140a09f90(AssignedBlock20* value, const AssignedBlock20* other)
{
    if (value != other) {
        memcpy_s(value, sizeof(AssignedBlock20), other, sizeof(AssignedBlock20));
    }
    return value;
}
}   // namespace f4m_140a09f90

// @f4 0x140a09fc0
namespace f4m_140a09fc0 {
// src: reasoned name. A 0x20-byte value compared whole.
struct ComparedBlock20 {
    char bytes[0x20];  // 00
};

// src: reasoned name (operator== on the 0x20-byte value). Whether both values hold the same bytes.
bool FUN_140a09fc0(const ComparedBlock20* first, const ComparedBlock20* second)
{
    return memcmp(first, second, sizeof(ComparedBlock20)) == 0;
}
}   // namespace f4m_140a09fc0
