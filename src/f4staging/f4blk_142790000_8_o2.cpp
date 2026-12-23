// src/f4staging/f4blk_142790000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include <atomic>

// @f4 0x142798040
namespace f4m_142798040 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

int FUN_1426ed210(void* object);
void FUN_1426ebfa0(void* object);

// Releases the held object (FUN_1426ed210); when that was the last reference, destroys it (FUN_1426ebfa0) and frees it on the engine heap.
void FUN_142798040(void** holder)
{
    void* object = *holder;
    if (object && !FUN_1426ed210(object)) {
        FUN_1426ebfa0(object);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
}
}   // namespace f4m_142798040

// @f4 0x1427980a0
namespace f4m_1427980a0 {
// FUN_1427980a0: copy-assign a 24-byte record.  The first member is assigned through its
// ref-counted string operator=, the second through its shared-pointer assignment, and the
// trailing 64-bit value is copied directly.

struct RefStringField {
    void FUN_141b41ed0(const RefStringField& other);
    void* data;
};

struct SharedPtrField {
    void FUN_1427980e0(const SharedPtrField& other);
    void* ptr;
};

struct Record {
    RefStringField first;    // 0x00
    SharedPtrField second;   // 0x08
    uint64_t third;          // 0x10
};

Record* FUN_1427980a0(Record* self, const Record* src) {
    self->first.FUN_141b41ed0(src->first);
    self->second.FUN_1427980e0(src->second);
    self->third = src->third;
    return self;
}
}   // namespace f4m_1427980a0

// @f4 0x1427980e0
namespace f4m_1427980e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t FUN_1413033a0;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void FUN_1412f9a60(void* payload, void* info, bool flag);
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** FUN_1427980e0(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            FUN_1412f9a60(previous->payload, &FUN_1413033a0, true);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, previous, 0);
        }
    }
    return self;
}
}   // namespace f4m_1427980e0

// @f4 0x142798160
namespace f4m_142798160 {
// FUN_142798160: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to FUN_1413033a0 and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

typedef void (*EntryCallback)(void* key, void* value);

void FUN_1413033a0(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void FUN_1412f9a60(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.FUN_1412f9a60(FUN_1413033a0, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& FUN_142798160(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::FUN_142798160(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace f4m_142798160

// @f4 0x142798300
namespace f4m_142798300 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    uint8_t m10; // +0x10
    unsigned int FUN_142798300(Object2* apArg2);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual uint32_t vf5(int, void*);
    uint8_t pad8[0x8];
    Object5* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
};

struct Object6
{
    void* __restrict m0; // +0x0
};

int FUN_140466520(void*, int);

unsigned int Object::FUN_142798300(Object2* apArg2)
{
    void* tmp;
    int value5;
    Object4* value;
    Object5* value2;
    void* value3;
    if (this->m10 != 0) {
        tmp = this->m8->vf8(apArg2->m0);
        value = this->m0;
        if (value->m18 != 0 && value->m10 != 0)
        {
            if ((FUN_140466520(value, 8 + 0)) != 0)
            {
                goto L_82;
            }
            value2 = value->m10;
            value3 = value->m10->m10;
            value->m10->m10->m0 = tmp;
            (*(__int64*)&value2->m10) += 8;
            value5 = 1 + 0;
            goto L_84;
        }
        if ((value->vf5(8, &tmp)) != 0)
        {
            goto L_82;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        value5 = 1;
        goto L_84;
    }
    L_82: ;
    value5 = 0;
    L_84: ;
    this->m10 = value5;
    return ((uint8_t)value5 != 0);
}
}   // namespace f4m_142798300

// @f4 0x1427983a0
namespace f4m_1427983a0 {
extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void FUN_141b0f2e0(void* manager, void* block, bool alignedBlock);
void FUN_141b41e60(void* string) throw();   // BSFixedString destructor
void FUN_14270a140(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { FUN_141b41e60(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { FUN_14270a140(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3a5d9d4f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3a5d9d4f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3a5d9d4f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3a5d9d4f* CachedErrorMessageImpl_3a5d9d4f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3a5d9d4f::~CachedErrorMessageImpl_3a5d9d4f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace f4m_1427983a0

// @f4 0x142798410
namespace f4m_142798410 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142798410(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142798410

// @f4 0x142798470
namespace f4m_142798470 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_142798470(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_142798470

// @f4 0x142798540
namespace f4m_142798540 {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_142798540(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace f4m_142798540

// @f4 0x142798600
namespace f4m_142798600 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_142798600(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_142798600(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_142798600

// @f4 0x142798660
namespace f4m_142798660 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1427980e0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_142798660(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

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
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_1427980e0(destination, &found->value);
    return result;
}
}   // namespace f4m_142798660

// @f4 0x142798700
namespace f4m_142798700 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void DAT_142b57d10();

void FUN_141b41d40(StringHandle* handle, const char* text);
void FUN_142936bcc(void (*function)());
void FUN_142796b60(void* owner, StringHandle* name);
void* FUN_141b41ed0(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* FUN_142798700(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        FUN_141b41d40(&DAT_1458d4170, &DAT_142c4bb83);
        FUN_142936bcc(DAT_142b57d10);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        FUN_142796b60(object->owner, &object->name);
    }
    return FUN_141b41ed0(destination, &object->name);
}
}   // namespace f4m_142798700

// @f4 0x142798780
namespace f4m_142798780 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_142798780

// @f4 0x142798880
namespace f4m_142798880 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_142798bf0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_142798880(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_142798bf0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_142798880

// @f4 0x142798990
namespace f4m_142798990 {
struct UnkTable_142798990
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_142798990
{
    uint64_t unk00;
    UnkTable_142798990 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_142796e30(UnkTable_142798990* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_142798990(UnkOwner_142798990* owner, uint64_t* key)
{
    UnkTable_142798990* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_142796e30(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_142798990

// @f4 0x1427989e0
namespace f4m_1427989e0 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_142796e30(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_1427989e0(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_1427989e0(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_142796e30(table, hash, key, removed);
}
}   // namespace f4m_1427989e0

// @f4 0x142798a00
namespace f4m_142798a00 {
extern "C" {
    void FUN_141b10830(uint32_t* outHash, uint64_t key, int seed);
    void FUN_141b41ed0(void* dst, const void* src);
    void FUN_1427980e0(void* dst, const void* src);
    void FUN_14275b830(void* slot);
}

struct Entry_142798a00 {
    uint64_t key;
    uint64_t val;
    Entry_142798a00* next;
};

struct Iter_142798a00 {
    Entry_142798a00* cur;
    Entry_142798a00* end;
};


struct Table_142798a00 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry_142798a00* sentinel;
    uint64_t pad18;
    Entry_142798a00* entries;

    // src: reasoned name
    Iter_142798a00 ScatterTable_Erase_142798a00(Iter_142798a00 pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter_142798a00 Table_142798a00::ScatterTable_Erase_142798a00(Iter_142798a00 pos)
{
    Entry_142798a00* cur = pos.cur;
    if (cur) {
        Entry_142798a00* next = cur->next;
        if (next) {
            Entry_142798a00* toFree;
            if (next == sentinel) {
                uint32_t h;
                FUN_141b10830(&h, cur->key, 0);
                Entry_142798a00* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                FUN_141b41ed0(cur, next);
                FUN_1427980e0(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            FUN_14275b830(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry_142798a00* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter_142798a00 ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace f4m_142798a00

// @f4 0x142798b00
namespace f4m_142798b00 {
struct HashMap_142798b00
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_142796e30(HashMap_142798b00* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_142798b00(HashMap_142798b00* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_142796e30(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_142798b00

// @f4 0x142798b80
namespace f4m_142798b80 {
void FUN_141b41ed0(void* apThis, void* apOther);
void FUN_1427980e0(void* apThis, void* apOther);

void FUN_142798b80(char* apThis, char* apOther)
{
	FUN_141b41ed0(apThis, apOther);
	FUN_1427980e0(apThis + 8, apOther + 8);
}
}   // namespace f4m_142798b80

// @f4 0x142798bb0
namespace f4m_142798bb0 {
void FUN_141b41ed0(void* apThis, void* apOther);
void FUN_1427980e0(void* apThis, void* apOther);

void FUN_142798bb0(char* apThis, void* apA, void* apB)
{
	FUN_141b41ed0(apThis, apA);
	FUN_1427980e0(apThis + 8, apB);
}
}   // namespace f4m_142798bb0

// @f4 0x142798bf0
namespace f4m_142798bf0 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_142798780(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_142798bf0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_142798780(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_142798bf0

// @f4 0x142798d40
namespace f4m_142798d40 {
struct ScatterTable142798d40;

extern void FUN_141b10830(unsigned int* hash, const void* key, unsigned int seed);
extern bool FUN_142797870(ScatterTable142798d40* table, void* entries, unsigned int hash, const void** key,
                          void* value, bool* existed);
extern void FUN_142798880(ScatterTable142798d40* table);

struct ScatterTable142798d40 {
    char header[0x20];
    void* entries;
};

// src: reasoned name (hash the key, insert, grow the table until the insert succeeds)
void ScatterTable142798d40_Insert(ScatterTable142798d40* table, const void** key, void* value)
{
    unsigned int hashOut;
    FUN_141b10830(&hashOut, *key, 0);
    unsigned int hash = hashOut;
    bool existed;
    while (!FUN_142797870(table, table->entries, hash, key, value, &existed)) {
        FUN_142798880(table);
    }
}
}   // namespace f4m_142798d40

// @f4 0x142798ef0
namespace f4m_142798ef0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_143082888;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void FUN_141b0f450(void* pool, int* initState);
void* FUN_141b0e470(void* pool);
void* FUN_141b13f70(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b13f70(FUN_141b0e470(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_52f4adbe_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &DAT_143082888;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace f4m_142798ef0

// @f4 0x142798f90
namespace f4m_142798f90 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_52f4adbe...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void FUN_141b0f450(void* singleton, int* state);
void* FUN_141b0e470(void* manager);
void FUN_141b14580(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b14580(FUN_141b0e470(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda52f4adbeFuncImpl
{
    virtual Lambda52f4adbeFuncImpl* _Copy(void* where) = 0;
    virtual Lambda52f4adbeFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda52f4adbeFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda52f4adbeFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_142798f90

// @f4 0x142798ff0
namespace f4m_142798ff0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_1427966f0(void*);

void FUN_142798ff0(Object* apArg1)
{
    FUN_1427966f0(&apArg1->m8);
}
}   // namespace f4m_142798ff0
