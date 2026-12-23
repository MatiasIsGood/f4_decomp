// src/f4staging/f4blk_141cb0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x141cbe190
namespace f4m_141cbe190 {
void FUN_141cf0a50(void*);

uint32_t FUN_141cbe190(void*, void*, void* object)
{
    FUN_141cf0a50(object);
    return 1;
}
}   // namespace f4m_141cbe190

// @f4 0x141cbe1b0
namespace f4m_141cbe1b0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_141cbe1b0(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_141cbe1b0

// @f4 0x141cbe200
namespace f4m_141cbe200 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141cbe200(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141cbe200

// @f4 0x141cbe270
namespace f4m_141cbe270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cbc5b0(void*, int);

void* FUN_141cbe270(void* apArg1, int apArg2)
{
    FUN_141cbc5b0(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cbe270

// @f4 0x141cbe2d0
namespace f4m_141cbe2d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141cbbd80(void*, int);

void* FUN_141cbe2d0(void* apArg1, int apArg2)
{
    FUN_141cbbd80(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cbe2d0

// @f4 0x141cbe330
namespace f4m_141cbe330 {
class NiRefObject {
public:
    virtual ~NiRefObject();
    volatile long refCount;
};

struct NiPointer {
    __forceinline NiPointer(const NiPointer& other) {
        object = other.object;
        NiRefObject* value = other.object;
        if (value) {
            _InterlockedIncrement(&value->refCount);
        }
        object = value;
    }
    NiRefObject* object;
};

struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t FUN_141cbe330(const NiPointer& value);
};

// Appends value.
uint32_t PointerArray::FUN_141cbe330(const NiPointer& value) {
    uint32_t cap = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, cap, sizeof(NiPointer));
    new (&static_cast<NiPointer*>(data)[index]) NiPointer(value);
    return index;
}
}   // namespace f4m_141cbe330

// @f4 0x141cbe3a0
namespace f4m_141cbe3a0 {
struct NiPointerBSMultiBoundRoom;  // NiPointer<BSMultiBoundRoom>

// BSTArray<NiPointer<BSMultiBoundRoom>, BSTArrayHeapAllocator>
struct NiPointerBSMultiBoundRoomArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSMultiBoundRoomArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSMultiBoundRoom>) */);
}
}   // namespace f4m_141cbe3a0

// @f4 0x141cbe3e0
namespace f4m_141cbe3e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_141cbe3e0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_141cbe3e0

// @f4 0x141cbe430
namespace f4m_141cbe430 {
struct RefBase_141cbe430 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_141cbe430 {
    RefBase_141cbe430* obj;
};
struct Elem16_141cbe430 {
    RefBase_141cbe430* obj;
    uint64_t unk08;
};

struct ScrapArr_141cbe430 {
    Elem8_141cbe430* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_141cbe430(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_141cbe430::FUN_141cbe430(bool freeMem) {
    Elem8_141cbe430* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_141cbe430

// @f4 0x141cbe4d0
namespace f4m_141cbe4d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141cbe4d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141cbe4d0

// @f4 0x141cbe520
namespace f4m_141cbe520 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_141cbe520(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141cbe520

// @f4 0x141cbe580
namespace f4m_141cbe580 {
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

    TableEntry* FUN_141cbe580(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_141cbe580(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_141cbe580

// @f4 0x141cbe5e0
namespace f4m_141cbe5e0 {
void FUN_141b10830(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool FUN_141cbe5e0(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_141cbe5e0

// @f4 0x141cbe680
namespace f4m_141cbe680 {
// BSTScatterTableEntry<void*, BSCompoundFrustum*>: one slot of the hash table.
struct VoidBSCompoundFrustumEntry {
    void* key;
    void* value;
    VoidBSCompoundFrustumEntry* next;
};

// BSTScatterTableKernel for keys void* and values BSCompoundFrustum*: the counts of a hash table.
struct VoidBSCompoundFrustumEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    VoidBSCompoundFrustumEntry* GetNewEntry(VoidBSCompoundFrustumEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
VoidBSCompoundFrustumEntry* VoidBSCompoundFrustumEntryKernel::GetNewEntry(VoidBSCompoundFrustumEntry* entries)
{
    VoidBSCompoundFrustumEntry* entry = nullptr;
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
}   // namespace f4m_141cbe680

// @f4 0x141cbe6e0
namespace f4m_141cbe6e0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_141cbe6e0(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_141cbe6e0

// @f4 0x141cbe770
namespace f4m_141cbe770 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_141cbe770(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_141cbe770

// @f4 0x141cbe7a0
namespace f4m_141cbe7a0 {
struct NiPointerNiNode;  // NiPointer<NiNode>

// BSTArray<NiPointer<NiNode>, BSTArrayHeapAllocator>
struct NiPointerNiNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerNiNodeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<NiNode>) */);
}
}   // namespace f4m_141cbe7a0

// @f4 0x141cbe7d0
namespace f4m_141cbe7d0 {
// Does nothing (an empty override or callback).
void FUN_141cbe7d0()
{
}
}   // namespace f4m_141cbe7d0

// @f4 0x141cbe7e0
namespace f4m_141cbe7e0 {
void* FUN_141cbe7e0(void* value)
{
    return value;
}
}   // namespace f4m_141cbe7e0

// @f4 0x141cbe7f0
namespace f4m_141cbe7f0 {
// Returns its argument unchanged.
void* FUN_141cbe7f0(void* object)
{
    return object;
}
}   // namespace f4m_141cbe7f0

// @f4 0x141cbe800
namespace f4m_141cbe800 {
// lea rax, [rcx + 0x18]. // src: reasoned name

void* FUN_141cbe800(void* self)
{
    return (char*)self + 0x18;
}
}   // namespace f4m_141cbe800

// @f4 0x141cbe810
namespace f4m_141cbe810 {
extern char DAT_14384e288;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141cbe810() const;
};

const void* BGSProcedureRangeExecState::FUN_141cbe810() const
{
    return &DAT_14384e288;
}
}   // namespace f4m_141cbe810

// @f4 0x141cbe820
namespace f4m_141cbe820 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_141cbe820(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cbe820

// @f4 0x141cbe830
namespace f4m_141cbe830 {
// lea rax, [rcx + 8]. // src: reasoned name

void* FUN_141cbe830(void* self)
{
    return (char*)self + 8;
}
}   // namespace f4m_141cbe830

// @f4 0x141cbe840
namespace f4m_141cbe840 {
struct Obj {
    char m_pad[0x140];
    int m_value;
};

int FUN_141cbe840(Obj* self) { return self->m_value; }
}   // namespace f4m_141cbe840

// @f4 0x141cbe850
namespace f4m_141cbe850 {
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
void FUN_141cbebe0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_141cbe850(ScatterTable* table)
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
			FUN_141cbebe0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_141cbe850

// @f4 0x141cbe960
namespace f4m_141cbe960 {
// FUN_141cbe960: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141cbe960
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141cbd5a0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_141cbe960
{
	void*           vtbl;   // 00
	Table_141cbe960 table;  // 08

	void FUN_141cbe960(void* const& a_key, void* a_value);
};
void Owner_141cbe960::FUN_141cbe960(void* const& a_key, void* a_value)
{
	Table_141cbe960* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141cbd5a0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141cbe960

// @f4 0x141cbe9c0
namespace f4m_141cbe9c0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_141cbd5a0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_141cbe9c0(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_141cbd5a0(a, b, c, d, &value);
}
}   // namespace f4m_141cbe9c0

// @f4 0x141cbe9f0
namespace f4m_141cbe9f0 {
// FUN_141cbe9f0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_141cbe9f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_141cbd5a0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_141cbe9f0(void* const& a_key, void* a_value);
};

void Table_141cbe9f0::FUN_141cbe9f0(void* const& a_key, void* a_value)
{
	Table_141cbe9f0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_141cbd5a0(t->entries, hash, a_key, value);
}
}   // namespace f4m_141cbe9f0

// @f4 0x141cbea50
namespace f4m_141cbea50 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_141cbea50 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_141cbea50(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_141cbea50::FUN_141cbea50(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_141cbea50

// @f4 0x141cbeaf0
namespace f4m_141cbeaf0 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_141cbeaf0 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_141cbeaf0(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_141cbeaf0::FUN_141cbeaf0(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_141cbeaf0

// @f4 0x141cbeb90
namespace f4m_141cbeb90 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141cbeb90(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141cbeb90(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141cbeb90

// @f4 0x141cbebe0
namespace f4m_141cbebe0 {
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

extern ScatterEntry* FUN_141cbe680(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_141cbebe0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_141cbe680(table, entries);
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
}   // namespace f4m_141cbebe0

// @f4 0x141cbed30
namespace f4m_141cbed30 {
struct HashMap_141cbed30
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141cbdbb0(HashMap_141cbed30* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141cbe850(HashMap_141cbed30* map);

void FUN_141cbed30(HashMap_141cbed30* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141cbdbb0(map, map->entries, keyHash, key, value, &result))
        FUN_141cbe850(map);
}
}   // namespace f4m_141cbed30

// @f4 0x141cbee40
namespace f4m_141cbee40 {
class BSOcclusionShape;

int FUN_141cbee40(const BSOcclusionShape*)
{
    return 0;
}
}   // namespace f4m_141cbee40

// @f4 0x141cbee50
namespace f4m_141cbee50 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    int m20;
    float m24;
    float m28;
    float m2c;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    float m44;
    float m48;
    float m4c;
    int m50;
};

struct Object2
{
    uint8_t pad0[0x10];
    int m10;
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    int m20;
    float m24;
    float m28;
    float m2c;
    int m30;
    float m34;
    float m38;
    float m3c;
    int m40;
    float m44;
    float m48;
    float m4c;
    int m50;
    unsigned char m54;
};

void FUN_141cbee50(Object* apArg1, Object2* apArg2)
{
    apArg2->m10 = apArg1->m10;
    apArg2->m14 = apArg1->m14;
    apArg2->m18 = apArg1->m18;
    (&apArg2->m54)[0] = 1;
    float z2 = apArg1->m2c;
    float y2 = apArg1->m28;
    float x2 = apArg1->m24;
    apArg2->m20 = apArg1->m20;
    apArg2->m24 = x2;
    apArg2->m28 = y2;
    apArg2->m2c = z2;
    float value8 = apArg1->m34;
    float value7 = apArg1->m38;
    float value6 = apArg1->m3c;
    apArg2->m30 = apArg1->m30;
    apArg2->m34 = value8;
    apArg2->m38 = value7;
    apArg2->m3c = value6;
    float value12 = apArg1->m44;
    float value11 = apArg1->m48;
    float value10 = apArg1->m4c;
    apArg2->m40 = apArg1->m40;
    apArg2->m44 = value12;
    apArg2->m48 = value11;
    apArg2->m4c = value10;
    (&apArg2->m54)[0] = 1;
    apArg2->m50 = apArg1->m50;
}
}   // namespace f4m_141cbee50

// @f4 0x141cbeef0
namespace f4m_141cbeef0 {
class NiObject {
public:
    virtual ~NiObject();
    uint64_t refCount;
protected:
    NiObject();
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& p) { x=p.x; y=p.y; z=p.z; }
};
class NiPoint4 {
public:
    void Set(float a,float b,float c,float d) { x=a; y=b; z=c; w=d; }
    float x,y,z,w;
};
class NiMatrix3 {
public:
    NiMatrix3(const NiMatrix3& matrix) {
        for(unsigned int i=0;i<3;++i) {
            const NiPoint4& row=matrix.m_pEntry[i];
            m_pEntry[i].Set(row.x,row.y,row.z,row.w);
        }
    }
    NiPoint4 m_pEntry[3];
};
extern const NiPoint3 DAT_145c08da0;
extern const NiMatrix3 DAT_143848810;
class BSOcclusionShape : public NiObject {
public:
    BSOcclusionShape();
    virtual ~BSOcclusionShape();
    NiPoint3A kCenter;
    NiMatrix3 kRotation;
    int kCullResult;
    bool bDirtyVertices;
};
// src: PC_PDB_2019 0x141cbeef0
BSOcclusionShape::BSOcclusionShape()
    : kCenter(DAT_145c08da0),kRotation(DAT_143848810),kCullResult(0),bDirtyVertices(true) {}
}   // namespace f4m_141cbeef0
