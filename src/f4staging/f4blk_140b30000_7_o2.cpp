// src/f4staging/f4blk_140b30000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>

// @f4 0x140b37020
namespace f4m_140b37020 {
struct VirtualTable_140b37020
{
    void* unk00;   
    void* unk08;   
    void* unk10;   
    void* unk18;   
    void* unk20;   
    int32_t unk28;   
    void* unk30;   
};

void FUN_140b37020(void* self)
{
    VirtualTable_140b37020* vtable = static_cast<VirtualTable_140b37020*>(self);
    void (*func)(void*) = static_cast<void (*)(void*)>(vtable->unk20);
    func(static_cast<char*>(vtable->unk30) + vtable->unk28);
}
}   // namespace f4m_140b37020

// @f4 0x140b37030
namespace f4m_140b37030 {
extern "C" void FUN_141b111f0(void* self);

struct Element_140b37030 {
    void* ptr;
};

struct Array_140b37030 {
    Element_140b37030* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void FUN_140b37030(Array_140b37030* self, uint8_t freeMemory)
{
    Element_140b37030* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_140b37030* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    typedef void (*VFunc)(void*, int);
                    VFunc fn = *reinterpret_cast<VFunc*>(*reinterpret_cast<void**>(obj));
                    fn(obj, 1);
                }
                ++p;
            }
        }
        if (freeMemory != 0) {
            FUN_141b111f0(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_140b37030

// @f4 0x140b370b0
namespace f4m_140b370b0 {
extern "C" void FUN_141b111f0(void* self);

struct Element_140b37030 {
    void* ptr;
};

struct Array_140b37030 {
    Element_140b37030* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
};

extern "C" void FUN_140b370b0(Array_140b37030* self, uint8_t freeMemory)
{
    Element_140b37030* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element_140b37030* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                void* obj = p->ptr;
                if (obj != nullptr) {
                    typedef void (*VFunc)(void*, int);
                    VFunc fn = *reinterpret_cast<VFunc*>(*reinterpret_cast<void**>(obj));
                    fn(obj, 1);
                }
                ++p;
            }
        }
        if (freeMemory != 0) {
            FUN_141b111f0(self);
        }
        self->size = 0;
    }
}
}   // namespace f4m_140b370b0

// @f4 0x140b37130
namespace f4m_140b37130 {
inline void* operator new(size_t, void* a_where) { return a_where; }
inline void operator delete(void*, void*) {}

enum CopyEventDataAction { kCopyOnly = 0, kClearEventReceived = 1, kClearValue = 2 };

// True when the masked action still carries the flag's bit.
inline bool IsActionSet(CopyEventDataAction eActionFlag, CopyEventDataAction eFlag)
{
    const CopyEventDataAction eMasked = static_cast<CopyEventDataAction>(eActionFlag & eFlag);
    return (static_cast<uint8_t>(eMasked) & static_cast<uint8_t>(eMasked)) != 0;
}

namespace nsStatsMenuUtils {
class ConditionBoyFunctor {
public:
    uint32_t BodyFlags;
    uint32_t HeadFlags;
};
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
    bool hasValue;       // +0x08
};

template <class T>
class BSTValueEvent {
public:
    BSTOptional<T> OptionalValue;
};

class ConditionBoyEvent : public BSTValueEvent<nsStatsMenuUtils::ConditionBoyFunctor> {};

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
        BSTOptional<nsStatsMenuUtils::ConditionBoyFunctor> OptionalValue;     // +0x00
        bool EventReceived;     // +0x0c
    };

    BSTEventValueData CopyEventData(CopyEventDataAction eActionFlag);

    BSTEventValueData EventDataStruct;     // +0x08
    BSSpinLock DataLock;                   // +0x18
};

// src: PC_PDB_2019 0x140b37130
// Returns a copy of the sink's value and received flag, taken under the lock; the action can clear either afterwards.
template <>
BSTValueEventSink<ConditionBoyEvent>::BSTEventValueData
BSTValueEventSink<ConditionBoyEvent>::CopyEventData(CopyEventDataAction eActionFlag)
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
}   // namespace f4m_140b37130

// @f4 0x140b371d0
namespace f4m_140b371d0 {
struct VirtualObject
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    VirtualObject** elements;
};

void FUN_140b371d0(PointerArray* array, uint32_t index, uint32_t count)
{
    VirtualObject** current = array->elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        VirtualObject* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140b371d0

// @f4 0x140b37220
namespace f4m_140b37220 {
struct VirtualObject
{
    virtual void unknown000(int value) = 0;
};

struct PointerArray
{
    VirtualObject** elements;
};

void FUN_140b37220(PointerArray* array, uint32_t index, uint32_t count)
{
    VirtualObject** current = array->elements + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        VirtualObject* object = *current;
        if (object)
            object->unknown000(1);
        ++current;
    }
}
}   // namespace f4m_140b37220

// @f4 0x140b37290
namespace f4m_140b37290 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140b37290(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140b37290(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_140b37290

// @f4 0x140b372d0
namespace f4m_140b372d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void FUN_140b372d0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_140b372d0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 8);
}
}   // namespace f4m_140b372d0

// @f4 0x140b37310
namespace f4m_140b37310 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140b37310Functor {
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
        Unknown140b37310Functor functor;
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

class UnknownEvent140b37310;
class Unknown140b37310;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140b37310 {
public:
    virtual ~UnknownSink140b37310();
    virtual int ProcessEvent(const UnknownEvent140b37310* event, Unknown140b37310* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140b37310 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140b37310*> sinks;
    BSTArray<UnknownSink140b37310*> pendingRegisters;
    BSTArray<UnknownSink140b37310*> pendingUnregisters;
    int8_t notifying;

    void FUN_140b37310(const UnknownEvent140b37310* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140b37310::FUN_140b37310(const UnknownEvent140b37310* event)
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
}   // namespace f4m_140b37310

// @f4 0x140b37610
namespace f4m_140b37610 {
// The pointer/flag pair copied between containers.
struct ValueRef {
    void* ptr;       // +0x00
    uint8_t flag;    // +0x08
};

struct Container {
    uint64_t unk00;     // +0x00
    void* valuePtr;     // +0x08
    uint8_t valueFlag;  // +0x10
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t dirty;      // +0x14
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    BSSpinLock lock;    // +0x18
};

// The interlocked helpers operate on long-sized storage.
typedef long Long32;

// Acquires the container's spin lock before touching its value reference.
void FUN_1400244d0(BSSpinLock* lock, uint32_t count);

void FUN_140b37610(Container* self, ValueRef* other)
{
    BSSpinLock* lock = &self->lock;
    FUN_1400244d0(lock, 0);

    ValueRef* dest = reinterpret_cast<ValueRef*>(&self->valuePtr);
    if (other != dest) {
        if (other->flag) {
            dest->ptr = other->ptr;
            if (!dest->flag)
                dest->flag = 1;
        } else {
            if (dest->flag)
                dest->flag = 0;
        }
    }
    self->dirty = 1;

    if (lock) {
        uint32_t oldCount = lock->lockCount;
        uint32_t nextCount = oldCount - 1;
        if (nextCount == 0) {
            lock->owningThread = nextCount;
            _mm_mfence();
            _InterlockedCompareExchange((Long32*)&lock->lockCount,
                                        static_cast<Long32>(nextCount), static_cast<Long32>(oldCount));
        } else {
            _InterlockedDecrement((Long32*)&lock->lockCount);
        }
    }
}
}   // namespace f4m_140b37610

// @f4 0x140b376b0
namespace f4m_140b376b0 {
void FUN_140b37610();

int FUN_140b376b0()
{
    FUN_140b37610();
    return 0;
}
}   // namespace f4m_140b376b0

// @f4 0x140b37720
namespace f4m_140b37720 {
extern "C" void FUN_1400244d0(BSSpinLock* lock, const char* name);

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
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void FUN_140b37720(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b37720(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b37720

// @f4 0x140b378e0
namespace f4m_140b378e0 {
extern "C" {
void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_140a62360(void* array, uint32_t index, uint32_t count);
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

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::UnregisterSink instantiation; exact owner unverified
    void FUN_140b378e0(BSTEventSink* sink);
};

void BSTEventSource::FUN_140b378e0(BSTEventSink* sink) {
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
            FUN_140a62360(&sinks, sinkIdx, 1);
        }
    }

    uint32_t regIdx = pendingRegisters.Find(sink);
    if (regIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingRegisters.RemoveFast(regIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace f4m_140b378e0

// @f4 0x140b37b50
namespace f4m_140b37b50 {
extern "C" void FUN_141b42770(void* self, void* other);
extern "C" void* DAT_145a60be0;

struct Cls_140b37b50 {
    uint8_t unk00[8];
    bool field_08;
    bool field_09;
};

extern "C" Cls_140b37b50* FUN_140b37b50(Cls_140b37b50* self, void* other)
{
    FUN_141b42770(self, static_cast<uint8_t*>(other) + 8);
    self->field_08 = *static_cast<void**>(other) != DAT_145a60be0;
    if (*static_cast<void**>(other) == DAT_145a60be0 &&
        (static_cast<uint8_t*>(*reinterpret_cast<void**>(static_cast<uint8_t*>(other) + 0x18))[0x20] & 1) > 0) {
        self->field_09 = true;
        return self;
    }
    self->field_09 = false;
    return self;
}
}   // namespace f4m_140b37b50

// @f4 0x140b37eb0
namespace f4m_140b37eb0 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// FUN_140b37eb0: notify the optional object, then report success.
int FUN_140b37eb0(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140b37eb0

// @f4 0x140b37ee0
namespace f4m_140b37ee0 {
// src: PDB 1.10.155  (BGSBaseAlias_vtbl)
struct BGSBaseAlias
{
    virtual void Destroy() {}
    virtual bool Load(void*) { return false; }
    virtual void InitItem(void*) {}
    virtual void* QType() { return nullptr; }
    virtual void* QExternalQuest() { return nullptr; }
    virtual void ClearExternalQuest() {}
    virtual void UpdateFromExternalAlias() {}
    virtual void* GetLinkedAlias() { return nullptr; }
};

// Callback that refreshes an alias from its external source; result is a ForEachRes.
// src: PDB 1.10.155
__int64 FUN_140b37ee0(BGSBaseAlias* apAlias)
{
    if (apAlias != nullptr)
        apAlias->UpdateFromExternalAlias();
    return 1;
}
}   // namespace f4m_140b37ee0

// @f4 0x140b37f10
namespace f4m_140b37f10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140b37f10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140b37f10

// @f4 0x140b37fc0
namespace f4m_140b37fc0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140b37fc0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140b37fc0
