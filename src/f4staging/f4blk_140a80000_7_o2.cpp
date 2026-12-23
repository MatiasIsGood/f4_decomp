// src/f4staging/f4blk_140a80000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSTArray.h"
#include <memory>

// @f4 0x140a87050
namespace f4m_140a87050 {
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

extern Manager* DAT_145a65708;
extern char DAT_145a65780;
extern char* DAT_1458cec18;

void FUN_1400244d0(BSSpinLock* lock, uint32_t spins);
Manager* FUN_140a85d10(void* table, char* name);
void FUN_140a88300(Registry* registry, Request* request);

inline void Release(BSSpinLock* lock)
{
    if (lock) {
        lock->Unlock();
    }
}

// Sends a request carrying the object's value, if it has one, to the shared manager while holding the lock.
void FUN_140a87050(LockedObject* object)
{
    BSSpinLock* lock = &object->lock;
    FUN_1400244d0(lock, 0);
    if (object->hasValue) {
        Request request;
        request.value = object->value;
        request.hasValue = 1;
        if (!DAT_145a65708)
            DAT_145a65708 = FUN_140a85d10(&DAT_145a65780, DAT_1458cec18 + 0x10);
        FUN_140a88300(&DAT_145a65708->registry, &request);
    } else {
        Request request;
        request.hasValue = 0;
        if (!DAT_145a65708)
            DAT_145a65708 = FUN_140a85d10(&DAT_145a65780, DAT_1458cec18 + 0x10);
        FUN_140a88300(&DAT_145a65708->registry, &request);
    }
    Release(lock);
}
}   // namespace f4m_140a87050

// @f4 0x140a87120
namespace f4m_140a87120 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a87120

// @f4 0x140a87150
namespace f4m_140a87150 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkObjectivesInWayOfXPPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140a87150

// @f4 0x140a87180
namespace f4m_140a87180 {
// src: PC_PDB_2019 0x140a87180
// void BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTSmallArrayHeapAllocator<64> >::Clear(bool abFreeMemory)
// (Game/Interface/HUD/HUDQuestNotifications.cpp): deletes the owned targets and, when asked, frees the storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSGFxShaderFXTarget, reduced)
class BSGFxShaderFXTarget
{
public:
    virtual ~BSGFxShaderFXTarget();
};

template void BSTArray<std::unique_ptr<BSGFxShaderFXTarget>, BSTSmallArrayHeapAllocator<64> >::Clear(
    bool abFreeMemory);
}   // namespace f4m_140a87180

// @f4 0x140a87210
namespace f4m_140a87210 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140a86f80(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a87210(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a86f80(source);
}
}   // namespace f4m_140a87210

// @f4 0x140a87270
namespace f4m_140a87270 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts);  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

// src: reasoned name. A BSTValueEventSource<Event> seen as its fields: a 0x1-byte held value, its flag at
// +0x9 and the lock at +0xc.
struct ValueSourceFieldsF9LC {
    void* vtable;            // 00
    char value[0x1];        // 08
    bool present;            // 9
    char pada[0x2];     // a
    BSSpinLock lock;         // c
};

void FUN_140a87050(ValueSourceFieldsF9LC* source) throw();  // sends the (now empty) value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, forgets the held value and tells the sinks.
void FUN_140a87270(ValueSourceFieldsF9LC* source)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->present = false;
    }
    FUN_140a87050(source);
}
}   // namespace f4m_140a87270

// @f4 0x140a87480
namespace f4m_140a87480 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const BSTOptional& a_other) : hasValue(false)
    {
        if (a_other.hasValue) {
            new (&AlignedBuffer) T(a_other.AlignedBuffer);
            hasValue = true;
        }
    }
    void Reset()
    {
        if (hasValue) {
            hasValue = false;
        }
    }

    T AlignedBuffer;     // +0x00
    bool hasValue;       // +0x01
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class ShowingExperienceEvent : public BSTValueEvent<bool> {};

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

template <class T>
class BSTValueEventSink : public BSTEventSink<T> {
public:
    class BSTEventValueData {
    public:
        BSTOptional<bool> OptionalValue;     // +0x00
        bool EventReceived;     // +0x02
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x0c
};

// src: PC_PDB_2019 0x140a87480
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ShowingExperienceEvent>::BSTEventValueData
BSTValueEventSink<ShowingExperienceEvent>::CopyEventData(CopyEventDataAction eActionFlag)
{
    BSAutoLock<BSSpinLock> lock(DataLock);
    BSTEventValueData result(EventDataStruct);
    if (IsActionSet(eActionFlag, kClearEventReceived)) {
        EventDataStruct.EventReceived = false;
    }
    if (IsActionSet(eActionFlag, kClearValue)) {
        EventDataStruct.OptionalValue.Reset();
    }
    return result;
}
}   // namespace f4m_140a87480

// @f4 0x140a87560
namespace f4m_140a87560 {
class Object_140a87560
{
public:
    virtual void Destroy(uint32_t flags);
};

class Array_140a87560
{
public:
    void FUN_140a87560(uint32_t start, uint32_t count);

    uint32_t flags;                 // 0x00; bit 31 = elements stored inline
    uint32_t pad04;
    Object_140a87560* items[1];     // 0x08 inline, or the pointer to heap storage
};

void Array_140a87560::FUN_140a87560(uint32_t start, uint32_t count)
{
    Object_140a87560** base;
    if (flags & 0x80000000)
        base = items;
    else
        base = *(Object_140a87560***)items;
    Object_140a87560** it = base + start;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (*it)
            (*it)->Destroy(1);
        ++it;
    }
}
}   // namespace f4m_140a87560

// @f4 0x140a875e0
namespace f4m_140a875e0 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP* g_145a65700;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDM::KillSDM()
{
    if (g_145a65700) {
        g_145a65700->~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
        g_145a65700 = nullptr;
    }
}
}   // namespace f4m_140a875e0

// @f4 0x140a87610
namespace f4m_140a87610 {
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceObjectivesInWayOfXP* g_145a65708;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer>
struct BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDM::KillSDM()
{
    if (g_145a65708) {
        g_145a65708->~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
        g_145a65708 = nullptr;
    }
}
}   // namespace f4m_140a87610

// @f4 0x140a87640
namespace f4m_140a87640 {
// BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP* g_145a65700;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<BSTValueRequestEvent<ObjectivesInWayOfXP>>>>>
struct BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXPSDMBase::KillSDM()
{
    if (g_145a65700) {
        g_145a65700->~BSTGlobalEvent_EventSourceBSTValueRequestEventObjectivesInWayOfXP();
        g_145a65700 = nullptr;
    }
}
}   // namespace f4m_140a87640

// @f4 0x140a87670
namespace f4m_140a87670 {
// BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>: the singleton object (destroyed through its virtual destructor).
class BSTGlobalEvent_EventSourceObjectivesInWayOfXP {
public:
    virtual ~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
};

extern BSTGlobalEvent_EventSourceObjectivesInWayOfXP* g_145a65708;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>,BSTSingletonSDMOpStaticBuffer<BSTGlobalEvent::EventSource<ObjectivesInWayOfXP>>>>
struct BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSTGlobalEvent_EventSourceObjectivesInWayOfXPSDMBase::KillSDM()
{
    if (g_145a65708) {
        g_145a65708->~BSTGlobalEvent_EventSourceObjectivesInWayOfXP();
        g_145a65708 = nullptr;
    }
}
}   // namespace f4m_140a87670

// @f4 0x140a876a0
namespace f4m_140a876a0 {
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP;  // BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>

// BSTArray<BSTEventSink<BSTValueRequestEvent<ObjectivesInWayOfXP>>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkBSTValueRequestEventObjectivesInWayOfXPPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkBSTValueRequestEventObjectivesInWayOfXP*));
}
}   // namespace f4m_140a876a0

// @f4 0x140a876d0
namespace f4m_140a876d0 {
struct BSTEventSinkObjectivesInWayOfXP;  // BSTEventSink<ObjectivesInWayOfXP>

// BSTArray<BSTEventSink<ObjectivesInWayOfXP>*, BSTArrayHeapAllocator>
struct BSTEventSinkObjectivesInWayOfXPPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkObjectivesInWayOfXPPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkObjectivesInWayOfXP*));
}
}   // namespace f4m_140a876d0

// @f4 0x140a87700
namespace f4m_140a87700 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a87700Functor {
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
        Unknown140a87700Functor functor;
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

class UnknownEvent140a87700;
class Unknown140a87700;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a87700 {
public:
    virtual ~UnknownSink140a87700();
    virtual int ProcessEvent(const UnknownEvent140a87700* event, Unknown140a87700* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a87700 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a87700*> sinks;
    BSTArray<UnknownSink140a87700*> pendingRegisters;
    BSTArray<UnknownSink140a87700*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a87700(const UnknownEvent140a87700* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a87700::FUN_140a87700(const UnknownEvent140a87700* event)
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
}   // namespace f4m_140a87700

// @f4 0x140a87a00
namespace f4m_140a87a00 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a87a00Functor {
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
        Unknown140a87a00Functor functor;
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

class UnknownEvent140a87a00;
class Unknown140a87a00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a87a00 {
public:
    virtual ~UnknownSink140a87a00();
    virtual int ProcessEvent(const UnknownEvent140a87a00* event, Unknown140a87a00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a87a00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a87a00*> sinks;
    BSTArray<UnknownSink140a87a00*> pendingRegisters;
    BSTArray<UnknownSink140a87a00*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a87a00(const UnknownEvent140a87a00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a87a00::FUN_140a87a00(const UnknownEvent140a87a00* event)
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
}   // namespace f4m_140a87a00

// @f4 0x140a87d00
namespace f4m_140a87d00 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a87d00Functor {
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
        Unknown140a87d00Functor functor;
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

class UnknownEvent140a87d00;
class Unknown140a87d00;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a87d00 {
public:
    virtual ~UnknownSink140a87d00();
    virtual int ProcessEvent(const UnknownEvent140a87d00* event, Unknown140a87d00* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a87d00 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a87d00*> sinks;
    BSTArray<UnknownSink140a87d00*> pendingRegisters;
    BSTArray<UnknownSink140a87d00*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a87d00(const UnknownEvent140a87d00* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a87d00::FUN_140a87d00(const UnknownEvent140a87d00* event)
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
}   // namespace f4m_140a87d00
