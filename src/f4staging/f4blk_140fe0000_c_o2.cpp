// src/f4staging/f4blk_140fe0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140fec300
namespace f4m_140fec300 {
// Reasoned: the object at 0x110 while the count at 0x120 is nonzero, else NULL.
struct FUN_140fec300_Object
{
    void* FUN_140fec300() const;

    uint8_t  unk000[0x110];
    void*    object; // 0x110
    uint8_t  unk118[8];
    uint32_t count;  // 0x120
};

void* FUN_140fec300_Object::FUN_140fec300() const
{
    if (count == 0)
        return NULL;
    return object;
}
}   // namespace f4m_140fec300

// @f4 0x140fec320
namespace f4m_140fec320 {
// FUN_140fec320: returns address 0x110 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_140fec320(void* self) { return (char*)self + 0x110; }
}   // namespace f4m_140fec320

// @f4 0x140fec330
namespace f4m_140fec330 {
int64_t FUN_140fec330(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace f4m_140fec330

// @f4 0x140fec340
namespace f4m_140fec340 {
struct Node_140fec340
{
    void* item;                 // 0x00
    Node_140fec340* next;       // 0x08
};

struct List_140fec340
{
    char pad00[0x10];
    Node_140fec340* head;       // 0x10
};

void* FUN_140fec340(List_140fec340* list, void* key)
{
    Node_140fec340* node = list->head;
    if (key)
    {
        while (node)
        {
            Node_140fec340* current = node;
            node = node->next;
            if (current->item == key)
                break;
        }
    }
    return node ? node->item : 0;
}
}   // namespace f4m_140fec340

// @f4 0x140fec370
namespace f4m_140fec370 {
struct Self140fec370 {
    void* f00; void* f08; void* f10; void* f18; void* f20;
    void* f28; void* f30; void* f38; void* f40; void* f48;
    void* f50; void* f58; void* f60;
    int f68;
    unsigned int low : 4;
    unsigned int value : 1;
};

// src: reasoned - flag bit 4 of the dword at 0x6c
bool FUN_140fec370(Self140fec370* self)
{
    return self->value ? true : false;
}
}   // namespace f4m_140fec370

// @f4 0x140fec380
namespace f4m_140fec380 {
// The object whose float at 0x70 is read.
struct WideFloatHolder
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    float value;
};

float FUN_140fec380(WideFloatHolder* self)
{
    return self->value;
}
}   // namespace f4m_140fec380

// @f4 0x140fec390
namespace f4m_140fec390 {
__int64 FUN_140fec390(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140fec390

// @f4 0x140fec3a0
namespace f4m_140fec3a0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    unsigned char pad70;
    unsigned char pad71;
    unsigned char pad72;
    unsigned char pad73;
    float unk74;
};

float FUN_140fec3a0(C* self)
{
    return self->unk74;
}
}   // namespace f4m_140fec3a0

// @f4 0x140fec8a0
namespace f4m_140fec8a0 {
struct RefObj {
    uint32_t refCount;
};

struct RefArray {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase count;
};

extern bool FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t index, uint32_t itemSize);

bool FUN_140fec8a0(RefArray* self, uint32_t index, RefObj** src)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->alloc);
    bool ok = FUN_141b10e10(&self->count, functor, self->alloc.data, self->alloc.capacity, index, 8);
    if (ok) {
        RefObj** slot = (RefObj**)self->alloc.data + index;
        if (slot) {
            *slot = *src;
            if (*src) _InterlockedIncrement((long*)&(*src)->refCount);
        }
    }
    return ok;
}
}   // namespace f4m_140fec8a0

// @f4 0x140fec920
namespace f4m_140fec920 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140fec920(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_140fec920(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_140fec920

// @f4 0x140fec960
namespace f4m_140fec960 {
struct BSTEventSinkVATSEvents_ModeChange;  // BSTEventSink<VATSEvents::ModeChange>

// BSTArray<BSTEventSink<VATSEvents::ModeChange>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSEvents_ModeChangePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSEvents_ModeChangePtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkVATSEvents_ModeChange*));
}
}   // namespace f4m_140fec960

// @f4 0x140fec990
namespace f4m_140fec990 {
struct BSTEventSinkVATSCommand;  // BSTEventSink<VATSCommand>

// BSTArray<BSTEventSink<VATSCommand>*, BSTArrayHeapAllocator>
struct BSTEventSinkVATSCommandPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTEventSinkVATSCommandPtrArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, sizeof(BSTEventSinkVATSCommand*));
}
}   // namespace f4m_140fec990

// @f4 0x140fec9c0
namespace f4m_140fec9c0 {
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCount;  // BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>

// BSTArray<BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator>
struct BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTSmartPointerVATSCommandBSTSmartPointerIntrusiveRefCountArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(BSTSmartPointer<VATSCommand,BSTSmartPointerIntrusiveRefCount>) */);
}
}   // namespace f4m_140fec9c0

// @f4 0x140fec9f0
namespace f4m_140fec9f0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140fec9f0Functor {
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
        Unknown140fec9f0Functor functor;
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

class UnknownEvent140fec9f0;
class Unknown140fec9f0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140fec9f0 {
public:
    virtual ~UnknownSink140fec9f0();
    virtual int ProcessEvent(const UnknownEvent140fec9f0* event, Unknown140fec9f0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140fec9f0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140fec9f0*> sinks;
    BSTArray<UnknownSink140fec9f0*> pendingRegisters;
    BSTArray<UnknownSink140fec9f0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140fec9f0(const UnknownEvent140fec9f0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140fec9f0::FUN_140fec9f0(const UnknownEvent140fec9f0* event)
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
}   // namespace f4m_140fec9f0

// @f4 0x140feccf0
namespace f4m_140feccf0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140feccf0Functor {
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
        Unknown140feccf0Functor functor;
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

class UnknownEvent140feccf0;
class Unknown140feccf0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140feccf0 {
public:
    virtual ~UnknownSink140feccf0();
    virtual int ProcessEvent(const UnknownEvent140feccf0* event, Unknown140feccf0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140feccf0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140feccf0*> sinks;
    BSTArray<UnknownSink140feccf0*> pendingRegisters;
    BSTArray<UnknownSink140feccf0*> pendingUnregisters;
    int8_t notifying;

    void FUN_140feccf0(const UnknownEvent140feccf0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140feccf0::FUN_140feccf0(const UnknownEvent140feccf0* event)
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
}   // namespace f4m_140feccf0
