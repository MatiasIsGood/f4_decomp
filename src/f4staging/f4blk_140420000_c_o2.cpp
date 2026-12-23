// src/f4staging/f4blk_140420000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdlib.h>

// @f4 0x14042c2c0
namespace f4m_14042c2c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14042c2c0Functor {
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
        Unknown14042c2c0Functor functor;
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

class UnknownEvent14042c2c0;
class Unknown14042c2c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14042c2c0 {
public:
    virtual ~UnknownSink14042c2c0();
    virtual int ProcessEvent(const UnknownEvent14042c2c0* event, Unknown14042c2c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14042c2c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14042c2c0*> sinks;
    BSTArray<UnknownSink14042c2c0*> pendingRegisters;
    BSTArray<UnknownSink14042c2c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14042c2c0(const UnknownEvent14042c2c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14042c2c0::FUN_14042c2c0(const UnknownEvent14042c2c0* event)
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
}   // namespace f4m_14042c2c0

// @f4 0x14042c5c0
namespace f4m_14042c5c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14042c5c0Functor {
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
        Unknown14042c5c0Functor functor;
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

class UnknownEvent14042c5c0;
class Unknown14042c5c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14042c5c0 {
public:
    virtual ~UnknownSink14042c5c0();
    virtual int ProcessEvent(const UnknownEvent14042c5c0* event, Unknown14042c5c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14042c5c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14042c5c0*> sinks;
    BSTArray<UnknownSink14042c5c0*> pendingRegisters;
    BSTArray<UnknownSink14042c5c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14042c5c0(const UnknownEvent14042c5c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14042c5c0::FUN_14042c5c0(const UnknownEvent14042c5c0* event)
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
}   // namespace f4m_14042c5c0

// @f4 0x14042c8c0
namespace f4m_14042c8c0 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown14042c8c0Functor {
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
        Unknown14042c8c0Functor functor;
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

class UnknownEvent14042c8c0;
class Unknown14042c8c0;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink14042c8c0 {
public:
    virtual ~UnknownSink14042c8c0();
    virtual int ProcessEvent(const UnknownEvent14042c8c0* event, Unknown14042c8c0* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown14042c8c0 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink14042c8c0*> sinks;
    BSTArray<UnknownSink14042c8c0*> pendingRegisters;
    BSTArray<UnknownSink14042c8c0*> pendingUnregisters;
    int8_t notifying;

    void FUN_14042c8c0(const UnknownEvent14042c8c0* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown14042c8c0::FUN_14042c8c0(const UnknownEvent14042c8c0* event)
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
}   // namespace f4m_14042c8c0

// @f4 0x14042cbc0
namespace f4m_14042cbc0 {
// Stand-in for a list node: virtual dispatch through the third slot and the forward link
// right after the table pointer.
class ListNode
{
public:
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10(void* arg);

    ListNode* next;
};

// Stand-in for the owner of the list: only the head pointer at offset 0x18 is used.
struct ListOwner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    ListNode* unk18;
};

// Hands arg to every node of the list.
void FUN_14042cbc0(ListOwner* owner, void* arg)
{
    for (ListNode* node = owner->unk18; node != 0; node = node->next)
        node->Unk10(arg);
}
}   // namespace f4m_14042cbc0

// @f4 0x14042cc00
namespace f4m_14042cc00 {
// A node of the visitor chain: its vtable's second entry receives the
// visitor argument, and the node links to the next one at offset 0x08.
struct VisitorNode {
    virtual void unk00();
    virtual void visit(void* arg);
    VisitorNode* next;
};

// The object that owns the chain; only the head link at 0x18 is used here.
struct VisitorChain {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    VisitorNode* head;
};

void FUN_14042cc00(VisitorChain* chain, void* arg)
{
    VisitorNode* node = chain->head;
    while (node != 0) {
        node->visit(arg);
        node = node->next;
    }
}
}   // namespace f4m_14042cc00

// @f4 0x14042ccb0
namespace f4m_14042ccb0 {
// src: PC_PDB_2019 0x14042ccb0

extern "C" __declspec(thread) unsigned int DAT_146a8c9c0;
extern "C" unsigned int DAT_1459d7588;
extern "C" char DAT_1459d7580[];
extern "C" void* DAT_1459d7590;
extern "C" unsigned int DAT_1459d7598;
extern "C" unsigned int DAT_1459d75a0;
extern "C" void* FUN_141b3d6c0(unsigned __int64 size);
extern "C" void FUN_142b69a10();

extern "C" char DAT_142c892f8[];
extern "C" char DAT_142c89338[];

namespace { typedef struct { static char* QAttachMap(); } SAttach; }

char* SAttach::QAttachMap() // src: PC_PDB_2019 0x14042ccb0
{
    typedef struct { unsigned int v; } Saved;
    Saved saved;
    saved.v = DAT_146a8c9c0;
    DAT_146a8c9c0 = 100;

    unsigned int flags = DAT_1459d75a0;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        DAT_1459d7588 = 0x25;
        DAT_1459d75a0 = flags;
        *(void**)DAT_1459d7580 = DAT_142c892f8;
        DAT_1459d7598 = 0;
        void* mem = FUN_141b3d6c0(0x128);
        DAT_1459d7590 = mem;
        memset(mem, 0, (unsigned __int64)DAT_1459d7588 << 3);
        *(void**)DAT_1459d7580 = DAT_142c89338;
        atexit(&FUN_142b69a10);
    }

    DAT_146a8c9c0 = saved.v;
    return DAT_1459d7580;
}
}   // namespace f4m_14042ccb0

// @f4 0x14042cd80
namespace f4m_14042cd80 {
extern "C" {
    void FUN_1402f7bf0(void* param1, void* param2);
}

void* FUN_14042cd80(void* param1, void* param2) {
    FUN_1402f7bf0(param2, (uint8_t*)param1 + 0x10);
    return param2;
}
}   // namespace f4m_14042cd80

// @f4 0x14042ce20
namespace f4m_14042ce20 {
// FUN_14042ce20: the pointer at +0x80 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14042ce20 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    void*    value;  // 80
};

Inner_14042ce20* FUN_14006b1f0();

void* FUN_14042ce20()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14042ce20

// @f4 0x14042ce50
namespace f4m_14042ce50 {
class TESObjectREFR;

// src: RTTI and CommonLibF4, TESObjectREFR::QCanUpdateSync, slot 0x58.
extern "C" bool FUN_14042ce50(const TESObjectREFR*)
{
    return true;
}
}   // namespace f4m_14042ce50

// @f4 0x14042ce60
namespace f4m_14042ce60 {
// src: REASONED copies the observed fields in order.
uint32_t* CopyDword3CTo0And40To4And44To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[15];
    dest[1] = src[16];
    dest[2] = src[17];
    return dest;
}
}   // namespace f4m_14042ce60

// @f4 0x14042ce80
namespace f4m_14042ce80 {
struct UnkObject {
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
    uint8_t unk70;
};

void* FUN_14042ce80(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_14042ce80

// @f4 0x14042ce90
namespace f4m_14042ce90 {
struct Obj {
    char m_pad[0xb28];
    int m_value;
};

int FUN_14042ce90(Obj* self) { return self->m_value; }
}   // namespace f4m_14042ce90

// @f4 0x14042cea0
namespace f4m_14042cea0 {
struct Object;
struct Arg1;

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	unsigned int u10;
};

struct Arg1
{
	unsigned int u0;
};



unsigned __int64 FUN_14042cea0(Object* apThis, Arg1* apArg1)
{
	apArg1->u0 = apThis->u10;
	return apThis->u8;
}
}   // namespace f4m_14042cea0

// @f4 0x14042ceb0
namespace f4m_14042ceb0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14042cf20(void*);

void FUN_14042ceb0(Object* apArg1)
{
    FUN_14042cf20(&apArg1->m8);
}
}   // namespace f4m_14042ceb0

// @f4 0x14042cec0
namespace f4m_14042cec0 {
struct HashEntry
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int free;
    unsigned int pad0C;
    HashEntry* sentinel;
};

bool FUN_14042cec0(HashTable* table, HashEntry* entries, unsigned int hash, const unsigned int* key)
{
    HashEntry* found = 0;
    HashEntry* entry;
    if (entries) {
        entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next != 0) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14042cec0

// @f4 0x14042cf20
namespace f4m_14042cf20 {
void FUN_141b107a0(unsigned int* hash, unsigned int key, int unused);

struct HashEntry
{
    unsigned int key;     // 0x00
    void* value;          // 0x08
    HashEntry* next;      // 0x10
};

struct HashTable
{
    unsigned int pad;     // 0x00
    unsigned int capacity; // 0x04
    unsigned int free;    // 0x08
    unsigned int grow;    // 0x0C
    HashEntry* eol;       // 0x10
    void* allocator;      // 0x18
    HashEntry* entries;   // 0x20
};

bool FUN_14042cf20(HashTable* table, const unsigned int* key)
{
    unsigned int hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->eol);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14042cf20

// @f4 0x14042cff0
namespace f4m_14042cff0 {
// FUN_14042cff0: the pointer at +0xA8 of the object FUN_14006b1f0 returns.
// src: reasoned (name unknown)
struct Inner_14042cff0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    void*    value;  // A8
};

Inner_14042cff0* FUN_14006b1f0();

void* FUN_14042cff0()
{
    return FUN_14006b1f0()->value;
}
}   // namespace f4m_14042cff0
