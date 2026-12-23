// src/f4staging/f4blk_140a10000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140a1b0d0
namespace f4m_140a1b0d0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140a1b0d0Functor {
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
        Unknown140a1b0d0Functor functor;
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

class UnknownEvent140a1b0d0;
class Unknown140a1b0d0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140a1b0d0 {
public:
    virtual ~UnknownSink140a1b0d0();
    virtual int ProcessEvent(const UnknownEvent140a1b0d0* event, Unknown140a1b0d0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140a1b0d0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140a1b0d0*> sinks;
    BSTArray<UnknownSink140a1b0d0*> pendingRegisters;
    BSTArray<UnknownSink140a1b0d0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140a1b0d0(const UnknownEvent140a1b0d0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140a1b0d0::FUN_140a1b0d0(const UnknownEvent140a1b0d0* event)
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
}   // namespace f4m_140a1b0d0

// @f4 0x140a1b3d0
namespace f4m_140a1b3d0 {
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

// src: reasoned name. An object with a flag at +0x10 guarded by the lock at +0x14.
struct LockedFlagF10L14 {
    char unk00[0x10];
    bool flag;            // 10
    char pad[0x3];
    BSSpinLock lock;      // 14
};

// src: reasoned name (one instance of a template). Reads the flag under the lock.
bool FUN_140a1b3d0(LockedFlagF10L14* object)
{
    BSAutoSpinLock locker(&object->lock);
    return object->flag;
}
}   // namespace f4m_140a1b3d0

// @f4 0x140a1b430
namespace f4m_140a1b430 {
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

// src: reasoned name. BSTValueEventSource<Event> for an eight-byte event, seen as its fields: the held value, its
// flag and the lock guarding them.
struct ValueSourceFields8 {
    void* vtable;      // 00
    uint64_t value;    // 08
    bool present;      // 10
    char pad11[3];     // 11
    BSSpinLock lock;   // 14
};

void FUN_140a1ac80(ValueSourceFields8* source) throw();  // sends the new value to the sinks

// src: reasoned name (one instance of the BSTValueEventSource<Event> template; which event is not recorded where
// it can be read). Under the lock, stores the value (marking it held) and sends it to the sinks.
void FUN_140a1b430(ValueSourceFields8* source, const uint64_t* value)
{
    BSAutoSpinLock locker(&source->lock);
    if (source->present) {
        source->value = *value;
    } else {
        source->value = *value;
        source->present = true;
    }
    FUN_140a1ac80(source);
}
}   // namespace f4m_140a1b430

// @f4 0x140a1b6c0
namespace f4m_140a1b6c0 {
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
bool FUN_140a1b6c0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a1b6c0

// @f4 0x140a1b710
namespace f4m_140a1b710 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a1b710 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a1b710 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a1b710* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry140a1b710* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_140a1b710(void* context, Entry140a1b710** item)
{
    EntryManager140a1b710* manager = DAT_1458cd0a0;
    Entry140a1b710* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a1b710

// @f4 0x140a1bcf0
namespace f4m_140a1bcf0 {
void FUN_140a1be10(void*);
void FUN_140a22b10(void*);

void FUN_140a1bcf0(void* apArg1)
{
    FUN_140a1be10(apArg1);
    FUN_140a22b10(apArg1);
}
}   // namespace f4m_140a1bcf0

// @f4 0x140a1bd20
namespace f4m_140a1bd20 {
struct Widget_140a1bd20;
void FUN_140a21450(Widget_140a1bd20* widget);

struct WidgetArray_140a1bd20
{
    Widget_140a1bd20** data;    // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Widget_140a1bd20** begin() { return size == 0 ? 0 : data; }
    Widget_140a1bd20** end() { return size == 0 ? 0 : data + size; }
};

struct Compass_140a1bd20
{
    uint8_t pad000[0x3b8];
    WidgetArray_140a1bd20 markers;      // 0x3b8
    uint8_t pad3d0[0x530 - 0x3d0];
    WidgetArray_140a1bd20 locations;    // 0x530
    WidgetArray_140a1bd20 quests;       // 0x548

    void FUN_140a1bd20();
};

void Compass_140a1bd20::FUN_140a1bd20()
{
    Widget_140a1bd20** it = markers.begin();
    Widget_140a1bd20** last = markers.end();
    for (; it != last; ++it)
        FUN_140a21450(*it);
    it = locations.begin();
    last = locations.end();
    for (; it != last; ++it)
        FUN_140a21450(*it);
    it = quests.begin();
    last = quests.end();
    for (; it != last; ++it)
        FUN_140a21450(*it);
}
}   // namespace f4m_140a1bd20
