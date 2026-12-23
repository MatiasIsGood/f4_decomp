// src/f4staging/f4blk_141b80000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <string.h>

// @f4 0x141b83000
namespace f4m_141b83000 {
extern char DAT_145c07ed8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b83000() const;
};

const void* BGSProcedureRangeExecState::FUN_141b83000() const
{
    return &DAT_145c07ed8;
}
}   // namespace f4m_141b83000

// @f4 0x141b83010
namespace f4m_141b83010 {
extern char DAT_145c07ed0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b83010() const;
};

const void* BGSProcedureRangeExecState::FUN_141b83010() const
{
    return &DAT_145c07ed0;
}
}   // namespace f4m_141b83010

// @f4 0x141b83020
namespace f4m_141b83020 {
extern char DAT_145c07eb8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b83020() const;
};

const void* BGSProcedureRangeExecState::FUN_141b83020() const
{
    return &DAT_145c07eb8;
}
}   // namespace f4m_141b83020

// @f4 0x141b83030
namespace f4m_141b83030 {
extern char DAT_145c07ec0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b83030() const;
};

const void* BGSProcedureRangeExecState::FUN_141b83030() const
{
    return &DAT_145c07ec0;
}
}   // namespace f4m_141b83030

// @f4 0x141b83040
namespace f4m_141b83040 {
// Returns its argument unchanged.
void* FUN_141b83040(void* object)
{
    return object;
}
}   // namespace f4m_141b83040

// @f4 0x141b83050
namespace f4m_141b83050 {
void* FUN_141b83050(void* value)
{
    return value;
}
}   // namespace f4m_141b83050

// @f4 0x141b83060
namespace f4m_141b83060 {
extern char DAT_143847680;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b83060() const;
};

const void* BGSProcedureRangeExecState::FUN_141b83060() const
{
    return &DAT_143847680;
}
}   // namespace f4m_141b83060

// @f4 0x141b83070
namespace f4m_141b83070 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b83070(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b83070

// @f4 0x141b83080
namespace f4m_141b83080 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_141b83080(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141b83080

// @f4 0x141b83090
namespace f4m_141b83090 {
class BSReadWriteLock
{
public:
    void FUN_141b109b0() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock_141b83090
{
    explicit BSAutoWriteLock_141b83090(BSReadWriteLock* lock) throw() : lock(lock) { lock->FUN_141b109b0(); }
    ~BSAutoWriteLock_141b83090() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

struct Table_141b83090
{
    char data[0x20];
};

bool FUN_141b7e7e0(Table_141b83090* table, int* key, void** value, void** extra) throw();

struct Owner_141b83090
{
    char pad00[4];
    BSReadWriteLock lock;           // 4
    char pad0c[0x18 - 0xc];
    Table_141b83090 table;          // 0x18

    bool FUN_141b83090(int key, void* value);
};

bool Owner_141b83090::FUN_141b83090(int key, void* value)
{
    BSAutoWriteLock_141b83090 guard(&lock);
    void* extra;
    bool result = FUN_141b7e7e0(&table, &key, &value, &extra);
    return result;
}
}   // namespace f4m_141b83090

// @f4 0x141b830f0
namespace f4m_141b830f0 {
void FUN_141b82040(void*, void*, int);
void FUN_141b826c0(void*, void*, int);

void FUN_141b830f0(void* apArg1, void* apArg2, int apArg3)
{
    FUN_141b82040(apArg1, apArg2, apArg3);
    FUN_141b826c0(apArg1, apArg2, apArg3);
}
}   // namespace f4m_141b830f0

// @f4 0x141b83130
namespace f4m_141b83130 {
struct PointerArray
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t Find(void* item) const
	{
		uint32_t index = 0xFFFFFFFF;
		for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFF; ++i)
		{
			if (static_cast<void**>(allocator.data)[i] == item)
				index = i;
		}
		return index;
	}

	__forceinline void PushBack(void* item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
		if (index != 0xFFFFFFFF)
			new (&static_cast<void**>(allocator.data)[index]) void*(item);
	}

	__forceinline void AddUnique(void* item)
	{
		if (Find(item) == 0xFFFFFFFF)
			PushBack(item);
	}

	__forceinline void RemoveAt(uint32_t index)
	{
		uint32_t size = base.size;
		uint32_t after = size - index - 1;
		uint32_t count = after < 1 ? after : 1;
		base.MoveItems(allocator.data, index, size - count, count, sizeof(void*));
		--base.size;
	}
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);

struct RegistrationLists
{
	BSSpinLock lock;
	PointerArray inactive;
	PointerArray active;
	PointerArray pending;
	uint8_t useActive;
};

// Registers item in the active or inactive list (once) and drops it from the pending list.
void FUN_141b83130(RegistrationLists* lists, void* item)
{
	if (!item)
		return;
	FUN_1400244d0(&lists->lock, 0);
	if (lists->useActive > 0)
		lists->active.AddUnique(item);
	else
		lists->inactive.AddUnique(item);
	uint32_t index = lists->pending.Find(item);
	if (index != 0xFFFFFFFF)
		lists->pending.RemoveAt(index);
	lists->lock.Unlock();
}
}   // namespace f4m_141b83130

// @f4 0x141b832e0
namespace f4m_141b832e0 {
struct TableEntry {
    uint32_t hash;
    uint32_t unk04;
    void* value;
    void* key;
};

class EntryTable {
public:
    void FUN_141b832e0();
    void FUN_141b835b0(TableEntry* entries, uint32_t hash, TableEntry* entry);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t growSize;
    uint32_t threshold;
    void* unk10;
    TableEntry inlineEntries[128];
    TableEntry* entries;
};

void EntryTable::FUN_141b832e0()
{
    uint32_t oldCount = capacity;
    TableEntry* old = entries;
    uint32_t newCount = oldCount ? oldCount * 2 : 0x80;
    TableEntry* fresh = inlineEntries;
    capacity = newCount;
    growSize = newCount;
    entries = fresh;
    threshold = newCount;
    if (fresh && newCount) {
        TableEntry* e = fresh;
        for (uint32_t n = newCount; n; --n) {
            e->key = 0;
            ++e;
        }
    }
    if (old && oldCount) {
        do {
            --oldCount;
            if (old->key)
                FUN_141b835b0(entries, old->hash, old);
            ++old;
        } while (oldCount);
    }
}
}   // namespace f4m_141b832e0

// @f4 0x141b83380
namespace f4m_141b83380 {
// FUN_141b83380: removes a run of strings from an array of BSFixedString, keeping the order. When the run is as long
// as the array, every string is destroyed and the size becomes 0; otherwise the run's strings are destroyed, the
// strings after the run move down over it and the size drops by the run's length. The array uses include/BSTArray.h;
// BSFixedString's destructor is bound by name in the symbol map (its one pointer member as in CommonLibF4).

// src: symbol map (class and destructor names); member after CommonLibF4 BSFixedString.h
class BSFixedString
{
public:
    ~BSFixedString();

    const char* _data;
};

struct FixedStringArray
{
    void FUN_141b83380(uint32_t index, uint32_t count);

    BSFixedString* data() { return static_cast<BSFixedString*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void FixedStringArray::FUN_141b83380(uint32_t index, uint32_t count)
{
    uint32_t size = base.size;
    if (count == size)
    {
        BSFixedString* strings = data();
        if (strings)
        {
            for (uint32_t i = 0; i < size; ++i)
                strings[i].~BSFixedString();
            base.size = 0;
        }
    }
    else
    {
        BSFixedString* strings = data() + index;
        for (uint32_t i = 0; i < count; ++i)
            strings[i].~BSFixedString();
        base.MoveItems(allocator.data, index, index + count, base.size - index - count, sizeof(BSFixedString));
        base.size -= count;
    }
}
}   // namespace f4m_141b83380

// @f4 0x141b83440
namespace f4m_141b83440 {
struct Arg;
struct Table;

// src: reasoned name
struct Key {
    uint32_t id;
};

struct Inner {
    char unknown000[0xc18];
    Table* table;
};

struct Object {
    void* unknown000;
    Inner inner;

    void FUN_141b83440(const Key* key, Arg* arg);
};

void FUN_141b7e0d0(Inner* inner, Table* table, uint32_t id, const Key* key, Arg** arg);

// Forwards the key and argument to the inner table.
void Object::FUN_141b83440(const Key* key, Arg* arg)
{
    Inner* target = &inner;
    Arg* copy = arg;
    FUN_141b7e0d0(target, target->table, key->id, key, &copy);
}
}   // namespace f4m_141b83440

// @f4 0x141b83470
namespace f4m_141b83470 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141b7e0d0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141b83470(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141b7e0d0(a, b, c, d, &value);
}
}   // namespace f4m_141b83470

// @f4 0x141b834a0
namespace f4m_141b834a0 {
uint64_t FUN_141b7e0d0(uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t FUN_141b834a0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint64_t outputValue1;
    outputValue1 = arg3;
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0xc18);
    const uint64_t callResult1 = FUN_141b7e0d0(arg1, value3, value2, arg2, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult1;
}
}   // namespace f4m_141b834a0

// @f4 0x141b834d0
namespace f4m_141b834d0 {
void FUN_141b834d0(void* storage, uint32_t first, uint32_t count)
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
}   // namespace f4m_141b834d0

// @f4 0x141b83530
namespace f4m_141b83530 {
struct FixedString
{
    const char* text;
};

struct NameList;
struct Registry;
struct RegistryEntry;

void FUN_141b41ca0(FixedString* name);
void FUN_141b41e60(FixedString* name);
void FUN_141b82a50(Registry* registry, FixedString* name, RegistryEntry* entry);
uint32_t FUN_141b7e930(NameList* names, const FixedString* name);
void FUN_141b83380(NameList* names, uint32_t index, uint32_t count);

struct Registry
{
    NameList* Names()
    {
        const size_t namesOffset = 0x18;
        return reinterpret_cast<NameList*>(reinterpret_cast<char*>(this) + namesOffset);
    }

    void FUN_141b83530(RegistryEntry* entry);
};

void Registry::FUN_141b83530(RegistryEntry* entry)
{
    FixedString name;
    FUN_141b41ca0(&name);
    FUN_141b82a50(this, &name, entry);
    const uint32_t index = FUN_141b7e930(Names(), &name);
    if (index != static_cast<uint32_t>(-1))
        FUN_141b83380(Names(), index, 1);
    FUN_141b41e60(&name);
}
}   // namespace f4m_141b83530

// @f4 0x141b835b0
namespace f4m_141b835b0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_141b822d0(HashTable* table);

// Inserts an entry into a chained scatter table using the supplied hash.
bool FUN_141b835b0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* freeEntry = FUN_141b822d0(table);
            HashEntry* home = &entries[size_t(bucket->key) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_141b835b0

// @f4 0x141b83770
namespace f4m_141b83770 {
struct BSReadWriteLock
{
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    int32_t lockCount;
};

struct BSWriteLockScope
{
    void Enter(BSReadWriteLock* writeLock) { lock = writeLock; writeLock->LockForWrite(); }
    void Leave() { if (lock) lock->UnlockWrite(); }

    BSReadWriteLock* lock;
};

namespace BSResource
{
    struct IEntryDB;

    struct ExtensionEntry
    {
        uint32_t extension;
        IEntryDB* database;
        ExtensionEntry* next;
    };

    struct ExtensionToDB
    {
        bool FUN_141b83770(unsigned int auiExt, IEntryDB*& arpDB);

        uint32_t flags;
        BSReadWriteLock lock;
        uint32_t pad0C;
        uint64_t pad10;
        uint32_t pad18;
        uint32_t capacity;
        uint32_t freeCount;
        uint32_t freeOffset;
        ExtensionEntry* sentinel;
        uint8_t buckets[0xc30 - 0x30];
        ExtensionEntry* entries;
    };

    bool ExtensionToDB::FUN_141b83770(unsigned int auiExt, IEntryDB*& arpDB)
    {
        BSWriteLockScope writeScope;
        writeScope.Enter(&lock);
        bool removed = false;
        if (entries)
        {
            ExtensionEntry* entry = &entries[auiExt & (capacity - 1)];
            if (entry->next)
            {
                ExtensionEntry* previous = 0;
                do
                {
                    if (entry->extension == auiExt)
                    {
                        arpDB = entry->database;
                        removed = true;
                        ExtensionEntry* next = entry->next;
                        if (next == sentinel)
                        {
                            if (previous)
                                previous->next = sentinel;
                            entry->next = 0;
                        }
                        else
                        {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(ExtensionEntry), next, sizeof(ExtensionEntry));
                            next->next = 0;
                        }
                        ++freeCount;
                        break;
                    }
                    previous = entry;
                    entry = entry->next;
                }
                while (entry != sentinel);
            }
        }
        writeScope.Leave();
        return removed;
    }
}
}   // namespace f4m_141b83770

// @f4 0x141b83900
namespace f4m_141b83900 {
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

void FUN_141b834d0(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void FUN_141b83900(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    FUN_1400244d0(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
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
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            FUN_141b834d0(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    source->lock.Unlock();
}
}   // namespace f4m_141b83900

// @f4 0x141b83b20
namespace f4m_141b83b20 {
// The per-thread "active" markers: a byte flag and a dword counter, at TLS
// offsets 0x9D8 and 0x9DC.  src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8c9d8;
extern "C" __declspec(thread) uint32_t DAT_146a8c9dc;

// Clears the pending work tied to the marker.  src: reasoned name
extern "C" void FUN_141b48050();

// Sets the thread's marker and clears the pending work when it changes.
// Returns the previous marker.  src: reasoned name
uint8_t FUN_141b83b20(uint8_t value)
{
    uint8_t previous = DAT_146a8c9d8;

    if (previous != value)
    {
        if (value && DAT_146a8c9dc != 0)
            FUN_141b48050();

        DAT_146a8c9dc = 0;
    }

    DAT_146a8c9d8 = value;

    return previous;
}
}   // namespace f4m_141b83b20
