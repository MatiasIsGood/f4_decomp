// src/f4staging/f4blk_140bb0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

// @f4 0x140bbf070
namespace f4m_140bbf070 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140bbf070(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140bbf070

// @f4 0x140bbf130
namespace f4m_140bbf130 {
struct Object {
    virtual void* Destroy(uint32_t flags);
};

struct Holder {
    Object* object;

    Holder(Object* value) : object(value) {}

    void Replace(const Holder& other)
    {
        if (this != &other) {
            if (other.object != object) {
                if (object)
                    object->Destroy(1);
                object = other.object;
            }
        } else if (other.object) {
            other.object->Destroy(1);
        }
    }
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* heap, void* state);
void* FUN_141b0efd0(void* heap, uint64_t size, uint32_t alignment, bool flag);
Object* FUN_1420f1890(void* memory, void* first, void* second);

// Replaces the owned object of a holder with a newly created one.
void FUN_140bbf130(Holder* target, void* first, void* second)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xb0, 0, false);
    target->Replace(Holder(memory ? FUN_1420f1890(memory, first, second) : 0));
}
}   // namespace f4m_140bbf130

// @f4 0x140bbf2a0
namespace f4m_140bbf2a0 {
extern "C" void FUN_140bbbbe0(void *obj);

struct AllocatorStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *DAT_146577eb0;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *FUN_140bbf2a0(unsigned int flag);
};

void *ObjectStub::FUN_140bbf2a0(unsigned int flag)
{
    FUN_140bbbbe0(this);

    if (flag & 1)
        DAT_146577eb0->Free(this);

    return this;
}
}   // namespace f4m_140bbf2a0

// @f4 0x140bbf320
namespace f4m_140bbf320 {
void FUN_1400244d0(BSSpinLock* lock, const char* id);

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140bbf320Functor {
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
        Unknown140bbf320Functor functor;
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

class UnknownEvent140bbf320;
class Unknown140bbf320;

// A receiver of events.  src: RTTI (BSTEventSink)
class UnknownSink140bbf320 {
public:
    virtual ~UnknownSink140bbf320();
    virtual int ProcessEvent(const UnknownEvent140bbf320* event, Unknown140bbf320* source) = 0;
};

// An event source: its sinks, the sinks waiting to be added and removed, and how deep a notification runs.
// src: RTTI (BSTEventSource)
class Unknown140bbf320 {
public:
    BSSpinLock lock;
    BSTArray<UnknownSink140bbf320*> sinks;
    BSTArray<UnknownSink140bbf320*> pendingRegisters;
    BSTArray<UnknownSink140bbf320*> pendingUnregisters;
    int8_t notifying;

    void FUN_140bbf320(const UnknownEvent140bbf320* event);
};

// Sends an event to every sink, first adding the sinks registered meanwhile and afterwards removing the ones
// unregistered meanwhile; a sink that returns non-zero stops the notification.
void Unknown140bbf320::FUN_140bbf320(const UnknownEvent140bbf320* event)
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
}   // namespace f4m_140bbf320

// @f4 0x140bbf720
namespace f4m_140bbf720 {
// FUN_140bbf720: passes the call on to the object held at +0x40.
// src: reasoned (name unknown)
struct Inner_140bbf720 {
    uint64_t unk00;  // 00

    void FUN_140bbfa30();
};

struct Object_140bbf720 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    Inner_140bbf720* inner;  // 40

    void FUN_140bbf720();
};

void Object_140bbf720::FUN_140bbf720()
{
    inner->FUN_140bbfa30();
}
}   // namespace f4m_140bbf720

// @f4 0x140bbf730
namespace f4m_140bbf730 {
void FUN_141b2d3a0(char*, char*);
void FUN_14210ebf0(char*);
void FUN_142107210(char*);
void FUN_140a01aa0(char*, char*);
extern char DAT_143782490[];
extern char DAT_1437824b0[];
extern char DAT_1437824d0[];
extern char* DAT_1437824a0;
extern char* DAT_1437824a8;
extern char* DAT_145a5fa60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bbf730(char* arg0, char* arg1, char* arg2)
{
    char* value1 = DAT_145a5fa60;
    FUN_141b2d3a0(value1, DAT_143782490);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x40));
    if (value3 != 0) {
        FUN_14210ebf0(value3);
    }
    char* value6 = DAT_1437824a0;
    if (value6 != 0) {
        FUN_142107210(value6);
    }
    DAT_1437824a0 = value3;
    DAT_1437824a8 = arg1;
    FUN_140a01aa0(DAT_1437824b0, arg2);
    FUN_140a01aa0(DAT_1437824d0, (arg0 + 0x20));
}
}   // namespace f4m_140bbf730

// @f4 0x140bbf7d0
namespace f4m_140bbf7d0 {
extern "C" void FUN_1420b9c80(void* a, void* b, void* c);
extern "C" void FUN_142107210(void* p);
extern "C" void* DAT_1437824a0;
extern "C" uint32_t DAT_1437824b8;
extern "C" void* DAT_1437824b0;
extern "C" void* DAT_1437824c0;
extern "C" uint32_t DAT_1437824d8;
extern "C" void* DAT_1437824d0;
extern "C" void* DAT_1437824e0;

extern "C" void FUN_140bbf7d0()
{
    void* rcx = DAT_1437824a0;
    if (rcx == nullptr) {
        return;
    }
    uint32_t eax = DAT_1437824b8;
    if ((unsigned char)((unsigned int)eax >> 6) & 1) {
        FUN_1420b9c80(DAT_1437824b0, &DAT_1437824b0, DAT_1437824c0);
        rcx = DAT_1437824a0;
        DAT_1437824b0 = nullptr;
    }
    uint32_t eax2 = DAT_1437824d8;
    DAT_1437824b8 = 0;
    if ((unsigned char)((unsigned int)eax2 >> 6) & 1) {
        FUN_1420b9c80(DAT_1437824d0, &DAT_1437824d0, DAT_1437824e0);
        rcx = DAT_1437824a0;
        DAT_1437824d0 = nullptr;
    }
    DAT_1437824d8 = 0;
    if (rcx != nullptr) {
        FUN_142107210(rcx);
    }
    DAT_1437824a0 = nullptr;
}
}   // namespace f4m_140bbf7d0

// @f4 0x140bbf890
namespace f4m_140bbf890 {
extern unsigned char DAT_143782490[];
extern void* DAT_1437824a0;
extern void* DAT_145a5fa60;

void FUN_141b2d300(void*, void*);
void FUN_141b2d3a0(void*, void*);

void FUN_140bbf890()
{
    if (DAT_1437824a0 != 0) {
        FUN_141b2d300(DAT_145a5fa60, DAT_143782490);
        FUN_141b2d3a0(DAT_145a5fa60, DAT_143782490);
    }
}
}   // namespace f4m_140bbf890

// @f4 0x140bbf990
namespace f4m_140bbf990 {
void FUN_141b282b0(char*);
void FUN_141b41d40(char*, const char*);
void FUN_142936bcc(char*);
void FUN_141b27d50(char*, char*, uint32_t, uint32_t);
extern char DAT_142bc3ab0[];
extern char DAT_145a591f0[];
extern char* DAT_1459da210;
extern uint32_t DAT_145a591f8;
extern uint8_t DAT_1437827d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140bbf990(char* arg0)
{
    char* value1 = DAT_1459da210;
    FUN_141b282b0(value1);
    uint8_t value3 = DAT_1437827d8;
    if (value3 != 0) {
        uint32_t value4 = DAT_145a591f8;
        if ((value4 & 1) == 0) {
            uint32_t value5 = value4 | 1;
            DAT_145a591f8 = value5;
            FUN_141b41d40(DAT_145a591f0, "Move");
            FUN_142936bcc(DAT_142bc3ab0);
        }
        char* value9 = DAT_1459da210;
        uint32_t value10 = 0xC - 0xa;
        FUN_141b27d50(value9, DAT_145a591f0, value10, 0xC);
    }
    *reinterpret_cast<uint8_t*>((arg0 + 0x221)) = 1;
}
}   // namespace f4m_140bbf990

// @f4 0x140bbfa10
namespace f4m_140bbfa10 {
extern void* DAT_1437824a0;

bool FUN_140bbfa10()
{
    return DAT_1437824a0 != 0;
}
}   // namespace f4m_140bbfa10

// @f4 0x140bbfc50
namespace f4m_140bbfc50 {
extern unsigned char* DAT_1438ccfd8;
void FUN_140006840(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bbfc50(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006840(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bbfc50

// @f4 0x140bbfcd0
namespace f4m_140bbfcd0 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140bbfcd0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bbfcd0

// @f4 0x140bbfd60
namespace f4m_140bbfd60 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140bbfd60(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bbfd60

// @f4 0x140bbfd80
namespace f4m_140bbfd80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void FUN_140004050(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool FUN_140bbfd80(EventSink* sink)
{
    FUN_140004050(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bbfd80

// @f4 0x140bbfdd0
namespace f4m_140bbfdd0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bbfdd0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bbfdd0

// @f4 0x140bbfe20
namespace f4m_140bbfe20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140bbfe20(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bbfe20

// @f4 0x140bbfe80
namespace f4m_140bbfe80 {
struct Entry_140bbfe80
{
    uint32_t key;               // 0x00
    uint32_t pad04;
    uint32_t value;             // 0x08
    uint8_t flag;               // 0x0c
    uint8_t active;             // 0x0d
    uint8_t pad0e[10];
};

struct Group_140bbfe80
{
    Entry_140bbfe80* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
    uint32_t pad14;

    Entry_140bbfe80* begin() { return size == 0 ? 0 : data; }
    Entry_140bbfe80* end() { return size == 0 ? 0 : data + size; }
};

struct Request_140bbfe80
{
    char pad00[8];
    int index;                  // 0x08
};

void FUN_140bc0480(Request_140bbfe80* request, Entry_140bbfe80* entry, uint32_t value, uint8_t flag);

struct Table_140bbfe80
{
    char pad00[8];
    Group_140bbfe80* groups;    // 0x08

    void FUN_140bbfe80(Request_140bbfe80* request);
};

void Table_140bbfe80::FUN_140bbfe80(Request_140bbfe80* request)
{
    Group_140bbfe80& group = groups[request->index];
    Entry_140bbfe80* it = group.begin();
    Entry_140bbfe80* last = group.end();
    for (; it != last; ++it)
    {
        if (it->active)
            FUN_140bc0480(request, it, it->value, it->flag);
    }
}
}   // namespace f4m_140bbfe80

// @f4 0x140bbff00
namespace f4m_140bbff00 {
struct HashEntry_140bbff00
{
    uint64_t key;                     // 0x00
    HashEntry_140bbff00* next;        // 0x08: null when the slot is empty
};

struct HashTable_140bbff00
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04: power of two
    char pad08[0x8];
    HashEntry_140bbff00* sentinel;    // 0x10: end of a chain
};

void FUN_141b41ed0(void* dst, const void* src) throw();

inline HashEntry_140bbff00* Find_140bbff00(HashTable_140bbff00* table, HashEntry_140bbff00* entries, uint32_t hash, const uint64_t* key)
{
    HashEntry_140bbff00* result = 0;
    if (entries)
    {
        HashEntry_140bbff00* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool FUN_140bbff00(HashTable_140bbff00* table, HashEntry_140bbff00* entries, uint32_t hash, const uint64_t* key, void* out)
{
    HashEntry_140bbff00* found = Find_140bbff00(table, entries, hash, key);
    bool ok = found != 0;
    if (ok)
        FUN_141b41ed0(out, &found->key);
    return ok;
}
}   // namespace f4m_140bbff00

// @f4 0x140bbff70
namespace f4m_140bbff70 {
struct Manager140bbff70 {
    char pad00[0x10];
    char items[1];  // 10
};

struct Source140bbff70 {
    char pad00[0x10];
    char data[1];   // 10
};

// The lazily created manager, the source it is built from, and the creator.
extern Manager140bbff70* DAT_145a65870;
extern Source140bbff70* DAT_1458cec18;
extern char DAT_145a65960[];
Manager140bbff70* FUN_140a8c400(void* storage, void* source);
void FUN_140bc08f0(void* items, void* item);

// Add `item` to the manager, creating the manager on first use.
void FUN_140bbff70(void* item)
{
    Manager140bbff70* manager = DAT_145a65870;
    if (manager == NULL)
    {
        manager = FUN_140a8c400(DAT_145a65960, DAT_1458cec18->data);
        DAT_145a65870 = manager;
    }
    FUN_140bc08f0(manager->items, item);
}
}   // namespace f4m_140bbff70

// @f4 0x140bbffc0
namespace f4m_140bbffc0 {
extern "C" {
void* __fastcall FUN_141b41d70(void* dst, const void* src);
void* __fastcall FUN_14054f0b0(void* table, void* entries);
void __fastcall FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

struct FixedStr {
    const char* data;
    __forceinline FixedStr(const FixedStr& o) { FUN_141b41d70(this, &o); }
};
struct ScatterEntry {
    FixedStr key;
    ScatterEntry* next;
    __forceinline ScatterEntry(const FixedStr& k, ScatterEntry* n) : key(k), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x140bbffc0
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const FixedStr& val, void* functor);
};

int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const FixedStr& val, void* functor) {
    (void)val;
    (void)functor;
    int result = 0;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = -1;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(FUN_14054f0b0(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    FUN_141b10830(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140bbffc0
