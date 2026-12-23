// src/f4staging/f4blk_140c90000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <stdint.h>

// @f4 0x140c980c0
namespace f4m_140c980c0 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void FUN_140c980c0(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    FUN_141b10fc0(&self->base);
    FUN_141b11250(self);
}
}   // namespace f4m_140c980c0

// @f4 0x140c98170
namespace f4m_140c98170 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140c9c900(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140c98170(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140c9c900(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c98170

// @f4 0x140c98230
namespace f4m_140c98230 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_140c9c910(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140c98230(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140c9c910(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c98230

// @f4 0x140c982f0
namespace f4m_140c982f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140c9c920(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140c982f0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140c9c920(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c982f0

// @f4 0x140c983b0
namespace f4m_140c983b0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

void FUN_140c9c930(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_140c983b0(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_140c9c930(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140c983b0

// @f4 0x140c98450
namespace f4m_140c98450 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140c9c940(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140c98450(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140c9c940(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140c98450

// @f4 0x140c98530
namespace f4m_140c98530 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_140c9c970(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_140c98530(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_140c9c970(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_140c98530

// @f4 0x140c98610
namespace f4m_140c98610 {
extern "C" void FUN_140c2c9e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Holder_140c98610 {
    uint64_t unk00;
    void* ptr;
};

extern "C" void FUN_140c98610(Holder_140c98610* self)
{
    void* p = self->ptr;
    if (p != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(p)) == 0) {
            FUN_140c2c9e0(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_140c98610

// @f4 0x140c98670
namespace f4m_140c98670 {
// src: reasoned (refcounted block: count at 0x00, handle at 0x04)
struct SharedBlock_140c98670
{
    volatile long refCount; // 0x00
    int32_t       handle;   // 0x04, -1 when unset
};

extern uint8_t DAT_1438cc980[];   // the block allocator
extern int32_t DAT_1438cce00;     // its init state, 2 once ready

void FUN_141ac8a60(int32_t* handle, uint32_t timeoutMs);
void FUN_141b0f450(void* allocator, int32_t* state);
void FUN_141b0f2e0(void* allocator, void* block, int flags);

// src: reasoned
struct Holder_140c98670
{
    void FUN_140c98670();

    void*                  unk00;
    SharedBlock_140c98670* block; // 0x08
};

// Drops the holder's reference; the last reference closes the handle and frees the block.
void Holder_140c98670::FUN_140c98670()
{
    SharedBlock_140c98670* b = block;
    if (b && _InterlockedDecrement(&b->refCount) == 0)
    {
        if (b->handle != -1)
        {
            FUN_141ac8a60(&b->handle, 500);
        }
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, b, 0);
    }
}
}   // namespace f4m_140c98670

// @f4 0x140c98730
namespace f4m_140c98730 {
extern "C" void FUN_140c2c9e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct FUN_140c98730_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct FUN_140c98730_Ref
{
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void FUN_140c98730(FUN_140c98730_Struct* self)
{
    FUN_140c98730_Ref* p = reinterpret_cast<FUN_140c98730_Ref*>(self->unk08);
    self->unk10 = 0;
    if (p != nullptr)
    {
        if (_InterlockedDecrement(&p->refCount) == 0)
        {
            FUN_140c2c9e0(reinterpret_cast<uint8_t*>(p) + 0x10);
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, p, false);
        }
    }
}
}   // namespace f4m_140c98730

// @f4 0x140c98790
namespace f4m_140c98790 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141ac8a60(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c98790(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x8));
    *reinterpret_cast<char**>((arg0 + 0x10)) = 0;
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                FUN_141ac8a60((value1 + 0x4), 0x1F4);
            }
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c98790

// @f4 0x140c988d0
namespace f4m_140c988d0 {
// Does nothing (an empty override or callback).
void FUN_140c988d0()
{
}
}   // namespace f4m_140c988d0

// @f4 0x140c988e0
namespace f4m_140c988e0 {
// Does nothing (an empty override or callback).
void FUN_140c988e0()
{
}
}   // namespace f4m_140c988e0

// @f4 0x140c988f0
namespace f4m_140c988f0 {
// Does nothing (an empty override or callback).
void FUN_140c988f0()
{
}
}   // namespace f4m_140c988f0

// @f4 0x140c98900
namespace f4m_140c98900 {
// Does nothing (an empty override or callback).
void FUN_140c98900()
{
}
}   // namespace f4m_140c98900

// @f4 0x140c98910
namespace f4m_140c98910 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140c983b0(void*);

void FUN_140c98910(Object* apArg1)
{
    FUN_140c983b0(&apArg1->m8);
}
}   // namespace f4m_140c98910

// @f4 0x140c98920
namespace f4m_140c98920 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140c98230(void*);

void FUN_140c98920(Object* apArg1)
{
    FUN_140c98230(&apArg1->m8);
}
}   // namespace f4m_140c98920

// @f4 0x140c98930
namespace f4m_140c98930 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140c98530(void*);

void FUN_140c98930(Object* apArg1)
{
    FUN_140c98530(&apArg1->m8);
}
}   // namespace f4m_140c98930

// @f4 0x140c98940
namespace f4m_140c98940 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_140c98230(void*);

void FUN_140c98940(Object* apArg1)
{
    FUN_140c98230(&apArg1->m8);
}
}   // namespace f4m_140c98940

// @f4 0x140c98950
namespace f4m_140c98950 {
// src: PC_PDB_2019 0x140c98950
namespace TESAudio
{
    enum CategoryDuckingType : int;
}

struct BSTSetKeyValuePolicy;
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Key, class Value, class Policy> struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    // src: reasoned from heap-backed entry storage
    size_t allocationSize;
    Entry* entries;
};

template <class Key, class Value, class Policy, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits
{
    typedef Hash HashPolicy;
    typedef Allocator AllocatorType;
    typedef BSTScatterTableEntry<Key, Value, Policy> Entry;
};

template <class Traits>
class BSTScatterTableBase : public Traits
{
protected:
    ~BSTScatterTableBase();

    // src: reasoned from scatter table storage and free slot tracking
    typename Traits::HashPolicy hash;
    unsigned capacity;
    unsigned freeCount;
    unsigned lastFree;
    typename Traits::Entry* sentinel;
    typename Traits::AllocatorType allocator;
};

template <class Key, class Value, class Policy, template <class> class Hash,
          template <class> class Allocator, unsigned Alignment>
class BSTScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, Policy, Hash<Key>,
          Allocator<BSTScatterTableEntry<Key, Value, Policy> >, Alignment> >
{};

template <class Key, template <class> class Hash, template <class> class Allocator>
struct BSTSetTraits
{
    typedef BSTScatterTable<Key, Key, BSTSetKeyValuePolicy, Hash, Allocator, 8> Table;
};

template <class Traits>
class BSTSetBase : public Traits, public Traits::Table
{
public:
    ~BSTSetBase();
};

typedef BSTSetTraits<TESAudio::CategoryDuckingType, BSTScatterTableDefaultHashPolicy,
                     BSTScatterTableHeapAllocator> DuckingTraits;

static_assert(sizeof(BSTSetBase<DuckingTraits>) == 48, "Unexpected ducking set size");

// src: PC_PDB_2019 0x140c98950
template <>
BSTSetBase<DuckingTraits>::~BSTSetBase()
{
}
}   // namespace f4m_140c98950

// @f4 0x140c98960
namespace f4m_140c98960 {
// Does nothing (an empty override or callback).
void FUN_140c98960()
{
}
}   // namespace f4m_140c98960

// @f4 0x140c98970
namespace f4m_140c98970 {
// Does nothing (an empty override or callback).
void FUN_140c98970()
{
}
}   // namespace f4m_140c98970

// @f4 0x140c98980
namespace f4m_140c98980 {
// Does nothing (an empty override or callback).
void FUN_140c98980()
{
}
}   // namespace f4m_140c98980

// @f4 0x140c98990
namespace f4m_140c98990 {
extern void* DAT_1459da110;

void FUN_140c98990()
{
    DAT_1459da110 = 0;
}
}   // namespace f4m_140c98990

// @f4 0x140c989a0
namespace f4m_140c989a0 {
extern void* DAT_1459da110;

void FUN_140c989a0()
{
    DAT_1459da110 = 0;
}
}   // namespace f4m_140c989a0

// @f4 0x140c989b0
namespace f4m_140c989b0 {
// Does nothing (an empty override or callback).
void FUN_140c989b0()
{
}
}   // namespace f4m_140c989b0

// @f4 0x140c989c0
namespace f4m_140c989c0 {
// FUN_140c989c0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140c989c0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140c989c0 {
    void FUN_140c989c0();

    SmallArrayAllocator_140c989c0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140c989c0::FUN_140c989c0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140c989c0

// @f4 0x140c98a00
namespace f4m_140c98a00 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_140c2c9e0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c98a00(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            FUN_140c2c9e0((value1 + 0x10));
            int value4 = DAT_1438cce00;
            if (value4 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c98a00

// @f4 0x140c98a60
namespace f4m_140c98a60 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void FUN_141ac8a60(char*, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140c98a60(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            uint32_t value3 = *reinterpret_cast<uint32_t*>((value1 + 0x4));
            if (value3 != 0xFFFFFFFF) {
                FUN_141ac8a60((value1 + 0x4), 0x1F4);
            }
            int value5 = DAT_1438cce00;
            if (value5 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace f4m_140c98a60

// @f4 0x140c98ac0
namespace f4m_140c98ac0 {
extern "C" int DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);

extern "C" void FUN_140c98ac0(void** self)
{
    long* ptr = reinterpret_cast<long*>(*self);
    if (ptr != nullptr) {
        if (_InterlockedDecrement(ptr) == 0) {
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
        }
    }
}
}   // namespace f4m_140c98ac0

// @f4 0x140c98b20
namespace f4m_140c98b20 {
void FUN_140024120(char*);
void FUN_141c91ef0(char*);
extern char DAT_142c4a930[];
extern char* DAT_145edb528;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c98b20(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142c4a930;
    FUN_140024120(arg0);
    char* value2 = DAT_145edb528;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (arg0 + 0x8));
    FUN_141c91ef0((arg0 + 0x8));
}
}   // namespace f4m_140c98b20

// @f4 0x140c98b60
namespace f4m_140c98b60 {
uint64_t FUN_14010a0a0();
class DispatchInterface140c98b60_30 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_141c91ef0(uint64_t);
class DispatchInterface140c98b60_51 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142c556f0[];
extern uint64_t DAT_145b5be58;

uint64_t FUN_140c98b60(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_142c556f0);
    FUN_14010a0a0();
    const uint64_t value3 = DAT_145b5be58;
    reinterpret_cast<DispatchInterface140c98b60_30*>(value3)->Invoke(arg1 + 0x18);
    FUN_141c91ef0(arg1 + 0x18);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c556f0);
    FUN_14010a0a0();
    const uint64_t value9 = DAT_145b5be58;
    reinterpret_cast<DispatchInterface140c98b60_51*>(value9)->Invoke(arg1);
    return FUN_141c91ef0(arg1);
}
}   // namespace f4m_140c98b60

// @f4 0x140c98c80
namespace f4m_140c98c80 {
// An INI setting entry.  src: RTTI (SettingT<INISettingCollection>)
struct IniSetting_140c98c80 {
    void* vtable;          // 0x00
    uint8_t unk08[0x60];
};

// The collection that settings register with.  src: RTTI
struct IniSettingCollection_140c98c80 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(IniSetting_140c98c80* setting);   // 0x10
};

struct IniSettingGroup_140c98c80 {
    uint8_t unk00[8];
    IniSetting_140c98c80 settings[4];   // 0x08, stride 0x68
};

extern void* DAT_142c4a930[];
extern IniSettingCollection_140c98c80* DAT_145edb528;

void FUN_140024120();
void FUN_141c91ef0(IniSetting_140c98c80* setting);

static inline void Destroy_140c98c80(IniSetting_140c98c80* setting)
{
    setting->vtable = DAT_142c4a930;
    FUN_140024120();
    DAT_145edb528->unk10(setting);
    FUN_141c91ef0(setting);
}

void FUN_140c98c80(IniSettingGroup_140c98c80* group)
{
    Destroy_140c98c80(&group->settings[3]);
    Destroy_140c98c80(&group->settings[2]);
    Destroy_140c98c80(&group->settings[1]);
    Destroy_140c98c80(&group->settings[0]);
}
}   // namespace f4m_140c98c80

// @f4 0x140c98d60
namespace f4m_140c98d60 {
void FUN_140024120(char*);
void FUN_141c91ef0(char*);
extern char DAT_142c4a930[];
extern char* DAT_145edb528;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140c98d60(char* arg0)
{
    *reinterpret_cast<char**>((arg0 + 0x8)) = DAT_142c4a930;
    FUN_140024120(arg0);
    char* value2 = DAT_145edb528;
    char* value3 = *reinterpret_cast<char**>(value2);
    (*reinterpret_cast<void (***)(char*, char*)>(value2))[2](value2, (arg0 + 0x8));
    FUN_141c91ef0((arg0 + 0x8));
}
}   // namespace f4m_140c98d60

// @f4 0x140c98de0
namespace f4m_140c98de0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140c98de0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140c98de0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140c98de0

// @f4 0x140c98e30
namespace f4m_140c98e30 {
// Does nothing (an empty override or callback).
void FUN_140c98e30()
{
}
}   // namespace f4m_140c98e30

// @f4 0x140c98e40
namespace f4m_140c98e40 {
// Object whose vtable is installed here (src: RTTI BSTEventSink<MainStatus::StageEvent>).
struct BSTEventSink_MainStatus_StageEvent {
    const void* const* vtable;
};

// vtable of BSTEventSink<MainStatus::StageEvent> (src: RTTI .?AV?$BSTEventSink@UStageEvent@MainStatus@@@@)
extern const void* const DAT_142c4df38[];

// src: RTTI (constructor of BSTEventSink<MainStatus::StageEvent> with nothing to do but install its vtable)
void ConstructBSTEventSink_MainStatus_StageEvent(BSTEventSink_MainStatus_StageEvent* object)
{
    object->vtable = DAT_142c4df38;
}
}   // namespace f4m_140c98e40

// @f4 0x140c98e50
namespace f4m_140c98e50 {
struct Object_140c98e50
{
    Object_140c98e50& FUN_140c98e50(const Object_140c98e50& other);

    void* value; // 0x00
};

// Assignment.
Object_140c98e50& Object_140c98e50::FUN_140c98e50(const Object_140c98e50& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_140c98e50

// @f4 0x140c98e60
namespace f4m_140c98e60 {
void FUN_140c98f90(uint32_t*, uint32_t*);

void* FUN_140c98e60(void* apArg1, void* apArg2)
{
    uint32_t value = *(uint32_t*)(apArg2);
    *(uint32_t*)(apArg1) = value;
    FUN_140c98f90((uint32_t*)((uint8_t*)apArg1 + 8), (uint32_t*)((uint8_t*)apArg2 + 8));
    *(void**)((uint8_t*)apArg1 + 0x10) = *(void**)((uint8_t*)apArg2 + 0x10);
    return apArg1;
}
}   // namespace f4m_140c98e60

// @f4 0x140c98ea0
namespace f4m_140c98ea0 {
extern "C" void FUN_140c2c9e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140c98ea0 {
    volatile long refCount;
};

struct Cls_140c98ea0 {
    RefCounted_140c98ea0* ptr;
};

extern "C" Cls_140c98ea0* FUN_140c98ea0(Cls_140c98ea0* self, RefCounted_140c98ea0** src)
{
    RefCounted_140c98ea0* rax = *src;
    RefCounted_140c98ea0* rdi = self->ptr;
    if (rax != rdi) {
        if (rax != nullptr) {
            _InterlockedIncrement(&rax->refCount);
        }
        self->ptr = rax;
        if (rdi != nullptr) {
            if (_InterlockedDecrement(&rdi->refCount) == 0) {
                FUN_140c2c9e0(reinterpret_cast<uint8_t*>(rdi) + 0x10);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, rdi, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140c98ea0

// @f4 0x140c98f20
namespace f4m_140c98f20 {
extern "C" void FUN_140c2c9e0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct RefCounted_140c98f20 {
    volatile long refCount;
};

struct Cls_140c98f20 {
    RefCounted_140c98f20* ptr;
};

extern "C" Cls_140c98f20* FUN_140c98f20(Cls_140c98f20* self, RefCounted_140c98f20* value)
{
    RefCounted_140c98f20* old = self->ptr;
    if (value != old) {
        if (value != nullptr) {
            _InterlockedIncrement(&value->refCount);
        }
        self->ptr = value;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                FUN_140c2c9e0(reinterpret_cast<uint8_t*>(old) + 0x10);
                if (DAT_1438cce00 != 2U) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, old, false);
            }
        }
    }
    return self;
}
}   // namespace f4m_140c98f20

// @f4 0x140c98f90
namespace f4m_140c98f90 {
extern "C" {
    void FUN_141ac8a60(void* a, uint32_t size);
    void FUN_141b0f2e0(void* a, void* b, void* c);
    void FUN_141b0f450(void* a, void* b);
}

extern int32_t DAT_1438cce00;
extern char DAT_1438cc980;

struct RefObj {
    volatile long refCount;
    int32_t unk04;
};

struct RefPtr {
    RefObj* ptr;
};

RefPtr& FUN_140c98f90(RefPtr* self, const RefPtr& other) {
    RefObj* newPtr = other.ptr;
    RefObj* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr)
            _InterlockedIncrement(&newPtr->refCount);
        self->ptr = newPtr;
        if (oldPtr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                if (oldPtr->unk04 != -1)
                    FUN_141ac8a60(&oldPtr->unk04, 0x1F4);
                if (DAT_1438cce00 != 2)
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                FUN_141b0f2e0(&DAT_1438cc980, oldPtr, 0);
            }
        }
    }
    return *self;
}
}   // namespace f4m_140c98f90
