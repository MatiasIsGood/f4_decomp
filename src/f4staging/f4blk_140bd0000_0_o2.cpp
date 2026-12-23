// src/f4staging/f4blk_140bd0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>

// @f4 0x140bd01c0
namespace f4m_140bd01c0 {
extern "C" void FUN_140bcfdb0(void* self, void* param);
extern "C" void* FUN_1404011f0(void* self);
extern "C" void* FUN_1401a5f80();
extern "C" void FUN_140bcfe60(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void FUN_140bd01c0(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        FUN_140bcfdb0(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = FUN_1404011f0(self);
    if (obj != nullptr) {
        void* v = FUN_1401a5f80();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        FUN_140bcfe60(obj, local);
    }
}
}   // namespace f4m_140bd01c0

// @f4 0x140bd0230
namespace f4m_140bd0230 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140bce1a0(Item* item);
};

class ItemArray
{
public:
    void FUN_140bd0230(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::FUN_140bd0230(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->FUN_140bce1a0(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_140bd0230

// @f4 0x140bd02a0
namespace f4m_140bd02a0 {
class Item;

class ItemVisitor
{
public:
    uint32_t FUN_140bce840(Item* item);
};

class ItemArray
{
public:
    void FUN_140bd02a0(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::FUN_140bd02a0(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->FUN_140bce840(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_140bd02a0

// @f4 0x140bd03a0
namespace f4m_140bd03a0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void FUN_140bcfad0(void* object, CallArgs* args);

void FUN_140bd03a0(Object* object, void* source, uint8_t flag)
{
    CallArgs args;
    args.unknown000 = source;
    args.unknown008 = object;
    args.flagPtr = &flag;
    FUN_140bcfad0(&object->unknown018, &args);
}
}   // namespace f4m_140bd03a0

// @f4 0x140bd03d0
namespace f4m_140bd03d0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_140bd03d0(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140bd03d0

// @f4 0x140bd0440
namespace f4m_140bd0440 {
struct SortEntry
{
    uint8_t unknown000[0x10];
};

struct SortArray
{
    SortEntry& operator[](uint32_t index) { return entries[index]; }

    SortEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void FUN_140bcf380(SortArray* array, int index, uint32_t count, void* compare);
void FUN_141b11260(void* first, void* second, void* scratch, uint32_t size);

// Heap sort: builds the heap, then moves the largest entry to the end one at a time.
void FUN_140bd0440(SortArray* array, void* compare)
{
    if (array->count > 1)
    {
        for (int index = static_cast<int>(array->count / 2) - 1; index >= 0; --index)
            FUN_140bcf380(array, index, array->count, compare);

        for (int last = array->count - 1; last > 0; --last)
        {
            SortEntry scratch;
            FUN_141b11260(&(*array)[0], &(*array)[last], &scratch, sizeof(SortEntry));
            FUN_140bcf380(array, 0, last, compare);
        }
    }
}
}   // namespace f4m_140bd0440

// @f4 0x140bd04d0
namespace f4m_140bd04d0 {
// Heap-sorts the pointer array (data at +0x08, count at +0x18) with a_compare: builds the heap, then repeatedly moves
// the top element to the end and sifts down the rest.

template <class T>
inline void Swap(T& a_lhs, T& a_rhs)
{
	T temp = a_lhs;
	a_lhs = a_rhs;
	a_rhs = temp;
}

struct HeapSortArray
{
	void FUN_140bd04d0(void* a_compare);
	void FUN_140bcf490(int32_t a_start, int32_t a_end, void* a_compare);

	uint64_t unk00;   // 00
	void** data;      // 08
	uint64_t unk10;   // 10
	uint32_t count;   // 18
};

void HeapSortArray::FUN_140bd04d0(void* a_compare)
{
	uint32_t size = count;
	if (size > 1) {
		for (int32_t i = static_cast<int32_t>(size >> 1) - 1; i >= 0; --i)
			FUN_140bcf490(i, count, a_compare);
		for (int32_t i = count - 1; i > 0; --i) {
			Swap(data[0], data[i]);
			FUN_140bcf490(0, i, a_compare);
		}
	}
}
}   // namespace f4m_140bd04d0

// @f4 0x140bd0580
namespace f4m_140bd0580 {
bool FUN_140bd0580(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 16ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 0x8) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_140bd0580

// @f4 0x140bd05e0
namespace f4m_140bd05e0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_140bd05e0(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140bd05e0

// @f4 0x140bd0820
namespace f4m_140bd0820 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* FUN_140bd2ae0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140bd0820(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_140bd2ae0(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140bd0820

// @f4 0x140bd0990
namespace f4m_140bd0990 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140bd2f10(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140bd0820(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140bd0990(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140bd0820(table, table->entries, keyHash, key, value, extra)) {
        FUN_140bd2f10(table);
    }
}
}   // namespace f4m_140bd0990

// @f4 0x140bd0a20
namespace f4m_140bd0a20 {
uint32_t FUN_140bcf7c0(uint32_t, char*, char*, uint8_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140bd0a20(uint32_t arg0, char* arg1, char* arg2)
{
    uint8_t out1;
    out1 = 0x0;
    uint32_t result1 = FUN_140bcf7c0(arg0, arg1, arg2, &out1);
    uint32_t value2 = arg0 | 0xffffffff;
    uint8_t value3 = out1;
    uint32_t value4 = value3 != 0 ? result1 : value2;
    return value4;
}
}   // namespace f4m_140bd0a20

// @f4 0x140bd0a50
namespace f4m_140bd0a50 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int FUN_140bce2b0(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int FUN_140bd0a50(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = FUN_140bce2b0(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = FUN_140bd0a50(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140bd0a50

// @f4 0x140bd0b30
namespace f4m_140bd0b30 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140bd0b30 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140bd0b30* FUN_140bd0b30();
};

extern void FUN_141b10d00(void*);

Cls140bd0b30* Cls140bd0b30::FUN_140bd0b30()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140bd0b30

// @f4 0x140bd0b80
namespace f4m_140bd0b80 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bd0b80(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bd0b80

// @f4 0x140bd0ba0
namespace f4m_140bd0ba0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bd0ba0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bd0ba0

// @f4 0x140bd0bc0
namespace f4m_140bd0bc0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bd0bc0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bd0bc0

// @f4 0x140bd0be0
namespace f4m_140bd0be0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls141db1380 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls141db1380* FUN_140bd0be0();
};

extern void FUN_141b10d00(void*);

Cls141db1380* Cls141db1380::FUN_140bd0be0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_140bd0be0

// @f4 0x140bd0c10
namespace f4m_140bd0c10 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bd0c10(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bd0c10

// @f4 0x140bd0c30
namespace f4m_140bd0c30 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140bd0c30(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140bd0c30

// @f4 0x140bd0cb0
namespace f4m_140bd0cb0 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140bd0cb0(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140bd0cb0

// @f4 0x140bd0db0
namespace f4m_140bd0db0 {
uint64_t FUN_140434400(uint64_t);

extern unsigned char DAT_142d26d30[];

uint64_t FUN_140bd0db0(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d26d30);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((arg1 + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x4f)));
    FUN_140434400(arg1);
    return arg1;
}
}   // namespace f4m_140bd0db0

// @f4 0x140bd0e30
namespace f4m_140bd0e30 {
struct TerminalMenuRegistration;
struct UIRegistry;
struct UIRegistryStorage;
struct MenuOpenContext;
struct Menu;
struct MenuContext;

extern UIRegistry* DAT_1458d0898;
extern UIRegistryStorage DAT_145a66dd0;
UIRegistry* FUN_1420419c0(UIRegistryStorage* storage);
Menu* FUN_140bd25e0(const MenuContext& context);
void FUN_142043cf0(UIRegistry* registry, const char* name, Menu* (*create)(const MenuContext&), MenuOpenContext* context);

inline UIRegistry* GetMenuRegistry()
{
    UIRegistry* registry = DAT_1458d0898;
    if (!registry)
    {
        registry = FUN_1420419c0(&DAT_145a66dd0);
        DAT_1458d0898 = registry;
    }
    return registry;
}

TerminalMenuRegistration* FUN_140bd0e30(TerminalMenuRegistration* registration, MenuOpenContext* context)
{
    FUN_142043cf0(GetMenuRegistry(), "TerminalMenu", FUN_140bd25e0, context);
    return registration;
}
}   // namespace f4m_140bd0e30

// @f4 0x140bd0e90
namespace f4m_140bd0e90 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* FUN_1420419c0(UIPool* pool);
Menu* FUN_140bd2660(Argument* argument);
void FUN_142043cf0(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TerminalMenuButtons creator with the UI, creating the UI on first use.  src: STRING "TerminalMenuButtons"
Registration* FUN_140bd0e90(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = FUN_1420419c0(&DAT_145a66dd0);
    FUN_142043cf0(DAT_1458d0898, "TerminalMenuButtons", FUN_140bd2660, argument);
    return registration;
}
}   // namespace f4m_140bd0e90

// @f4 0x140bd0ef0
namespace f4m_140bd0ef0 {
void FUN_140306f10(void* apThis);

void* FUN_140bd0ef0(void* apThis)
{
	FUN_140306f10(apThis);
	return apThis;
}
}   // namespace f4m_140bd0ef0

// @f4 0x140bd0f10
namespace f4m_140bd0f10 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A count of the owners of an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

namespace TerminalMenuUtils {
// Called when a holotape is chosen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class HolotapeSelectionCallback : public BSIntrusiveRefCounted {
public:
    HolotapeSelectionCallback();

    virtual ~HolotapeSelectionCallback();
    BSTArray holotapes;
};

// src: modding community (Buffout 4 PDB)
HolotapeSelectionCallback::HolotapeSelectionCallback()
{
}
}
}   // namespace f4m_140bd0f10

// @f4 0x140bd0fd0
namespace f4m_140bd0fd0 {
struct Task
{
    uint8_t unknown000[0x10];
    uint64_t state;
};

struct Object
{
    void* unknown000;
    Task task;
};

void FUN_141b10fd0(Task* task);
void FUN_141b10d00(uint64_t* state);

Object* FUN_140bd0fd0(Object* object, void* source)
{
    Task* task = &object->task;
    object->unknown000 = source;
    FUN_141b10fd0(task);
    FUN_141b10d00(&task->state);
    return object;
}
}   // namespace f4m_140bd0fd0
