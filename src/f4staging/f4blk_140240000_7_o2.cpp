// src/f4staging/f4blk_140240000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <atomic>
#include <stdint.h>

// @f4 0x1402472c0
namespace f4m_1402472c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402472c0Functor {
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
        Unknown1402472c0Functor functor;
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

class UnknownEvent1402472c0;
class Unknown1402472c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1402472c0 {
public:
    virtual ~UnknownSink1402472c0();
    virtual int ProcessEvent(const UnknownEvent1402472c0* event, Unknown1402472c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1402472c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1402472c0*> sinks;
    BSTArray<UnknownSink1402472c0*> pendingRegisters;
    BSTArray<UnknownSink1402472c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_1402472c0(const UnknownEvent1402472c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1402472c0::FUN_1402472c0(const UnknownEvent1402472c0* event)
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
}   // namespace f4m_1402472c0

// @f4 0x1402475c0
namespace f4m_1402475c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402475c0Functor {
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
        Unknown1402475c0Functor functor;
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

class UnknownEvent1402475c0;
class Unknown1402475c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1402475c0 {
public:
    virtual ~UnknownSink1402475c0();
    virtual int ProcessEvent(const UnknownEvent1402475c0* event, Unknown1402475c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1402475c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1402475c0*> sinks;
    BSTArray<UnknownSink1402475c0*> pendingRegisters;
    BSTArray<UnknownSink1402475c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_1402475c0(const UnknownEvent1402475c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1402475c0::FUN_1402475c0(const UnknownEvent1402475c0* event)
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
}   // namespace f4m_1402475c0

// @f4 0x1402478c0
namespace f4m_1402478c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown1402478c0Functor {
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
        Unknown1402478c0Functor functor;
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

class UnknownEvent1402478c0;
class Unknown1402478c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink1402478c0 {
public:
    virtual ~UnknownSink1402478c0();
    virtual int ProcessEvent(const UnknownEvent1402478c0* event, Unknown1402478c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown1402478c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink1402478c0*> sinks;
    BSTArray<UnknownSink1402478c0*> pendingRegisters;
    BSTArray<UnknownSink1402478c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_1402478c0(const UnknownEvent1402478c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown1402478c0::FUN_1402478c0(const UnknownEvent1402478c0* event)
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
}   // namespace f4m_1402478c0

// @f4 0x140247f00
namespace f4m_140247f00 {
extern "C" void* FUN_14006b1f0();
extern "C" void FUN_1402126e0();
extern "C" void* DAT_1458e0a28;
extern "C" void* DAT_1458e0a30;

extern "C" int FUN_140247f00(void* self, uint32_t* mode)
{
    if (*mode == 2) {
        void* a = FUN_14006b1f0();
        DAT_1458e0a28 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(a) + 0x358);
        void* b = FUN_14006b1f0();
        DAT_1458e0a30 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(b) + 0x368);
        FUN_1402126e0();
    }
    return 0;
}
}   // namespace f4m_140247f00

// @f4 0x140247f40
namespace f4m_140247f40 {
extern "C" {
    void FUN_140210240(void* param);
}

int32_t FUN_140247f40(void* param_rcx, void** param_rdx)
{
    void* ptr = *param_rdx;

    if (ptr != nullptr)
    {
        FUN_140210240(ptr);
        return 0;
    }

    return 0;
}
}   // namespace f4m_140247f40

// @f4 0x140247f60
namespace f4m_140247f60 {
// src: PC_PDB_2019 0x140247f60
// Workshop::WorkshopReferenceEventSink::ProcessEvent: when shared workshop container refills are enabled and the
// event reports the workshop keyword, the workshop reference is looked up and queued for the container refill.

enum BSEventNotifyControl
{
    kContinue = 0
};

class BGSKeyword;

namespace LocationLinked
{
    struct Event
    {
        void* pLocationA;              // 0x00
        void* pLocationB;              // 0x08
        const BGSKeyword* pKeyword;    // 0x10
        bool Linked;                   // 0x18
    };
}

template <class T>
class BSTEventSource;

// The reference-count block a handle-referenced object carries at +0x20.
struct BSHandleRefObject
{
    void** vtable;
    std::atomic<long> refCount;

    // Drops one reference; every 0x400th release deletes the object.
    void DecRefCount()
    {
        long count = refCount.fetch_sub(1) - 1;
        if ((count & 0x3ff) == 0)
        {
            void** vt = vtable;
            ((void (*)(BSHandleRefObject*))vt[1])(this);
        }
    }
};

struct TESForm
{
    void** vtable;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
};

struct TESObjectREFR : TESForm
{
    BSHandleRefObject handleRef;   // 0x20
};

class TaskQueueInterface;

namespace Workshop
{
    class WorkshopReferenceEventSink
    {
    public:
        virtual BSEventNotifyControl ProcessEvent(LocationLinked::Event const& arEvt,
            BSTEventSource<LocationLinked::Event>* apSource);
    };
}

extern bool DAT_1458df5e5;         // shared workshop container refills are enabled
extern BGSKeyword* DAT_1458e01e0;  // the workshop keyword
extern void* DAT_1458dfdbc;        // handle of the workshop reference
extern void* DAT_145ac64f0;        // the task queue

extern "C" bool FUN_14000ab60(void* apHandle, void** appOut);
extern "C" void FUN_140d5f560(TaskQueueInterface* apQueue);

BSEventNotifyControl Workshop::WorkshopReferenceEventSink::ProcessEvent(LocationLinked::Event const& arEvt,
    BSTEventSource<LocationLinked::Event>*)
{
    if (DAT_1458df5e5 && arEvt.pKeyword == DAT_1458e01e0)
    {
        TESObjectREFR* spworkshop = 0;
        FUN_14000ab60(&DAT_1458dfdbc, (void**)&spworkshop);
        TESObjectREFR* ref = spworkshop;
        if (ref)
        {
            FUN_140d5f560((TaskQueueInterface*)DAT_145ac64f0);
            ref->handleRef.DecRefCount();
        }
    }
    return kContinue;
}
}   // namespace f4m_140247f60

// @f4 0x140247fe0
namespace f4m_140247fe0 {
uint64_t FUN_14008dc80(uint64_t, uint64_t, uint8_t);
uint64_t FUN_1401e82a0(uint8_t);

extern uint64_t DAT_1458dff40;
extern uint8_t DAT_1458df5e5;

uint32_t FUN_140247fe0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    if (value1 == 0) {
        return 0;
    }
    const uint64_t value2 = DAT_1458dff40;
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value1 + 0x100);
    const uint64_t callResult1 = FUN_14008dc80(value3, value2, 1);
    if (callResult1 == 0) {
        return 0;
    }
    const uint8_t value5 = DAT_1458df5e5;
    if (value5 == 0) {
        return 0;
    }
    FUN_1401e82a0(1);
    return 0;
}
}   // namespace f4m_140247fe0
