// src/f4staging/f4blk_140610000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <string.h>

// @f4 0x14061c0d0
namespace f4m_14061c0d0 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // allocates from the heap

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// One slot of the owner's list (a pointer), allocated on the engine heap.
struct C0D0Slot {
    void* item;   // 00

    static void* operator new[](size_t size)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    }

    static void operator delete[](void* block)
    {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.FUN_141b0f2e0(block, false);
    }
};

// The owner of the list: its slots at +0x50, size at +0x60 and capacity at +0x64.
struct C0D0Owner {
    char unk00[0x50];          // 00
    C0D0Slot* slots;           // 50
    char unk58[0x08];          // 58
    uint32_t size;             // 60
    uint32_t capacity;         // 64
};

void FUN_14061bf50(C0D0Owner* owner, void* unk);   // prepares the list

// src: reasoned name (inserts into the owner's list; the real name is not known yet).
// Inserts the item at the index (at most the end), moving the later items up; a full list is regrown to twice its
// capacity (at least 2) first.
void FUN_14061c0d0(C0D0Owner* owner, uint32_t index, void* item)
{
    FUN_14061bf50(owner, NULL);
    const uint32_t size = owner->size;
    if (index > size) {
        index = size;
    }
    if (size < owner->capacity) {
        for (uint32_t i = size; i > index; --i) {
            owner->slots[i] = owner->slots[i - 1];
        }
        owner->slots[index].item = item;
        ++owner->size;
        return;
    }
    const uint32_t doubled = owner->capacity * 2;
    owner->capacity = doubled > 2 ? doubled : 2;
    C0D0Slot* slots = new C0D0Slot[owner->capacity];
    for (uint32_t i = 0; i < index; ++i) {
        slots[i] = owner->slots[i];
    }
    slots[index].item = item;
    for (uint32_t i = index; i < owner->size; ++i) {
        slots[i + 1] = owner->slots[i];
    }
    delete[] owner->slots;
    ++owner->size;
    owner->slots = slots;
}
}   // namespace f4m_14061c0d0

// @f4 0x14061c3f0
namespace f4m_14061c3f0 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);
uint64_t FUN_141b0efd0(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_14061d1d0(uint64_t, uint64_t, uint64_t);

void FUN_14061c3f0(int64_t argument1)

{
  uint32_t value1;
  int64_t value2;
  uint64_t value3;
  
  value2 = *(int64_t *)(argument1 + 0x58);
  if (value2 != 0) {
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value2),(uint64_t)(0));
  }
  value1 = *(uint32_t *)(argument1 + 0x60);
  if (DAT_1438cce00 != 2) {
    FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
  }
  value2 = FUN_141b0efd0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)((uint64_t)value1 * 4 + 4),(uint64_t)(0),(uint64_t)(0));
  if (value2 != 0) {
    value3 = FUN_14061d1d0((uint64_t)(value2),(uint64_t)(*(uint64_t *)(argument1 + 0x50)),(uint64_t)(*(uint32_t *)(argument1 + 0x60)));
    *(uint64_t *)(argument1 + 0x58) = value3;
    return;
  }
  *(uint64_t *)(argument1 + 0x58) = 0;
  return;
}
}   // namespace f4m_14061c3f0

// @f4 0x14061c4b0
namespace f4m_14061c4b0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14061c4b0(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14061c4b0

// @f4 0x14061c4e0
namespace f4m_14061c4e0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14061c4e0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14061c4e0

// @f4 0x14061c510
namespace f4m_14061c510 {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* a, const char* b);

struct Vtbl_14061c510 {
    uint8_t unk00[0x1d0];
    const char* (__fastcall* getName)(void* self);
};

struct Obj_14061c510 {
    Vtbl_14061c510* vtable;
};

extern "C" int FUN_14061c510(Obj_14061c510* self, Obj_14061c510* other)
{
    const char* a = other->vtable->getName(other);
    const char* b = self->vtable->getName(self);
    return _stricmp(b, a);
}
}   // namespace f4m_14061c510

// @f4 0x14061c560
namespace f4m_14061c560 {
// Sort comparison of two forms: by the type byte at +0x37 first, then case-insensitively by the text from virtual
// slot 58 (the form's name/editor id). Real name unknown.

extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* lhs, const char* rhs);

class SortedForm14061c560
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetSortName() const;   // slot 58

    uint32_t GetKind() const { return kind; }

    char unk08[0x37 - 0x08];
    uint8_t kind;   // 37
};

int CompareForms14061c560(const SortedForm14061c560* lhs, const SortedForm14061c560* rhs)
{
    uint32_t lhsKind = lhs->GetKind();
    uint32_t rhsKind = rhs->GetKind();
    if (lhsKind == rhsKind)
        return _stricmp(lhs->GetSortName(), rhs->GetSortName());
    return rhsKind > lhsKind ? 1 : -1;
}
}   // namespace f4m_14061c560

// @f4 0x14061c5e0
namespace f4m_14061c5e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void FUN_140006a20(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14061c5e0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_140006a20(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14061c5e0

// @f4 0x14061c660
namespace f4m_14061c660 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14061c660(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14061c660

// @f4 0x14061c6f0
namespace f4m_14061c6f0 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void FUN_1400041b0(DispatchSink* sink, Record* record);

bool FUN_14061c6f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_1400041b0(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14061c6f0

// @f4 0x14061c740
namespace f4m_14061c740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14061c740(ManagedObject* const& object)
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
}   // namespace f4m_14061c740

// @f4 0x14061c800
namespace f4m_14061c800 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14061c800(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14061c800

// @f4 0x14061c820
namespace f4m_14061c820 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_14061c820(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14061c820

// @f4 0x14061c850
namespace f4m_14061c850 {
// Orders two elements: negative when the first sorts before the second.
// src: reasoned name
typedef int (*ElementCompare)(void* left, void* right);

// Moves one element down a binary heap until both children are ordered before it.
// src: reasoned name
void SiftDown(BSTArrayHeapAllocator* allocator, uint32_t index, uint32_t count, ElementCompare compare)
{
    void* item = ((void**)allocator->data)[index];
    uint32_t parent = index;
    uint32_t child = index * 2 + 1;
    if (child < count)
    {
        do
        {
            uint32_t right = child + 1;
            if (right < count && compare(((void**)allocator->data)[child], ((void**)allocator->data)[right]) < 0)
                child = right;
            void** base = (void**)allocator->data;
            if (compare((base + child)[0], item) < 0)
                break;
            ((void**)allocator->data)[parent] = ((void**)allocator->data)[child];
            parent = child;
            child = child * 2 + 1;
        } while (child < count);
    }
    ((void**)allocator->data)[parent] = item;
}
}   // namespace f4m_14061c850

// @f4 0x14061c910
namespace f4m_14061c910 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_14061c910: hash a 64-bit value with the supplied seed.
uint32_t FUN_14061c910(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_14061c910

// @f4 0x14061c930
namespace f4m_14061c930 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14061c930(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_14061c930

// @f4 0x14061c950
namespace f4m_14061c950 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_14061c950(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14061c950

// @f4 0x14061ca80
namespace f4m_14061ca80 {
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
bool FUN_14061ca80(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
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
}   // namespace f4m_14061ca80

// @f4 0x14061caf0
namespace f4m_14061caf0 {
class TESForm;
class FormArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
void FUN_14061c850(FormArray& arArray, int iIndex, unsigned iSize, int (&arFunctor)(TESForm*, TESForm*));
// src: PC_PDB_2019 0x14061caf0
void FUN_14061caf0(FormArray& arArray, int (&arFunctor)(TESForm*, TESForm*))
{
    unsigned iSize = arArray.size;
    if (iSize > 1)
    {
        int i = (iSize >> 1) - 1;
        for (; i >= 0; --i)
            FUN_14061c850(arArray, i, arArray.size, arFunctor);
        int iLast = arArray.size - 1;
        __int64 iEnd = iLast;
        if (iLast > 0)
        {
            do
            {
                TESForm* pFirst = static_cast<TESForm**>(arArray.data)[0];
                TESForm** pBuffer = static_cast<TESForm**>(arArray.data);
                pBuffer[0] = pBuffer[iEnd];
                pBuffer[iEnd] = pFirst;
                FUN_14061c850(arArray, 0, iLast--, arFunctor);
                --iEnd;
            } while (iLast > 0);
        }
    }
}
}   // namespace f4m_14061caf0

// @f4 0x14061cb90
namespace f4m_14061cb90 {
// Clears a scatter table: hands every occupied entry's key and value to a_destroy and unlinks it, optionally returns
// the entry storage to the pooled heap, then resets the free counters to the capacity.

struct HeapPool
{
	void FUN_141b0f450(int32_t* a_initState);
	void FUN_141b0f2e0(void* a_memory, int32_t a_flags);
};

extern HeapPool DAT_1438cc980;
extern int32_t DAT_1438cce00;

static inline void PoolFree(void* a_memory)
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	DAT_1438cc980.FUN_141b0f2e0(a_memory, 0);
}

struct TableEntry
{
	uint64_t key;      // 00
	uint64_t value;    // 08
	TableEntry* next;  // 10
};

typedef void (*EntryDestroyer)(uint64_t& a_key, uint64_t& a_value);

struct ScatterTable
{
	void FUN_14061cb90(EntryDestroyer a_destroy, bool a_release);

	uint32_t unk00;        // 00
	uint32_t capacity;     // 04
	uint32_t freeCount;    // 08
	uint32_t freeOffset;   // 0C
	TableEntry* eolPtr;    // 10
	uint64_t unk18;        // 18
	TableEntry* entries;   // 20
};

void ScatterTable::FUN_14061cb90(EntryDestroyer a_destroy, bool a_release)
{
	if (entries) {
		TableEntry* entry = entries;
		uint32_t remaining = capacity;
		while (remaining) {
			--remaining;
			if (entry->next) {
				a_destroy(entry->key, entry->value);
				entry->next = 0;
			}
			++entry;
		}
		if (a_release) {
			PoolFree(entries);
			capacity = 0;
			entries = 0;
		}
	} else {
		capacity = 0;
	}
	freeCount = capacity;
	freeOffset = capacity;
}
}   // namespace f4m_14061cb90

// @f4 0x14061cc50
namespace f4m_14061cc50 {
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

void FUN_14061cc50(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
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
}   // namespace f4m_14061cc50

// @f4 0x14061cd10
namespace f4m_14061cd10 {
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

extern HashEntry* FUN_14061e220(HashTable* table, HashEntry* entries);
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
bool FUN_14061cd10(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_14061e220(table, entries);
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
}   // namespace f4m_14061cd10

// @f4 0x14061ce80
namespace f4m_14061ce80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14061e670(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14061cd10(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14061ce80(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14061cd10(table, table->entries, keyHash, key, value, extra)) {
        FUN_14061e670(table);
    }
}
}   // namespace f4m_14061ce80
