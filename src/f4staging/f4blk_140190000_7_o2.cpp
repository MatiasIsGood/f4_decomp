// src/f4staging/f4blk_140190000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>

// @f4 0x140197070
namespace f4m_140197070 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* FUN_1401936c0(char* table, void* key, void (*callback)());
extern void FUN_140197380();
extern void* FUN_140196000(char* table, void* key);
extern void FUN_141b71700(Handle* handle);
extern bool FUN_141b72000(void* value, void* key);
extern void* FUN_140193a50(char* table, void* key, Handle** handle);
extern void FUN_141b715e0(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool FUN_140197070(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = FUN_1401936c0(&owner->table, key, FUN_140197380);
    } else {
        entry = FUN_140196000(&owner->table, key);
        if (!entry) {
            Handle handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle.value, key)) {
                Handle* pointer = &handle;
                entry = FUN_140193a50(&owner->table, key, &pointer);
            }
            FUN_141b715e0(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_140197070

// @f4 0x140197160
namespace f4m_140197160 {
// BSTScatterTableEntry<unsigned___int64, GrassType*>: one slot of the hash table.
struct Unsigned___int64GrassTypeEntry {
    uint64_t key;
    void* value;
    Unsigned___int64GrassTypeEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values GrassType*: the counts of a hash table.
struct Unsigned___int64GrassTypeEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    Unsigned___int64GrassTypeEntry* FUN_140197160(Unsigned___int64GrassTypeEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
Unsigned___int64GrassTypeEntry* Unsigned___int64GrassTypeEntryKernel::FUN_140197160(Unsigned___int64GrassTypeEntry* entries)
{
    Unsigned___int64GrassTypeEntry* entry = nullptr;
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
}   // namespace f4m_140197160

// @f4 0x140197270
namespace f4m_140197270 {
struct DispatchView140197270 { const void* dispatch; void* receiver; };
extern const char DAT_142c4a948[];
void FUN_141b10d50(void* storage, const DispatchView140197270* view, uint32_t index, uint32_t width);

void FUN_140197270(void* self, uint32_t index)
{
    DispatchView140197270 view = { DAT_142c4a948, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x10, &view, index, 8);
}
}   // namespace f4m_140197270

// @f4 0x1401972f0
namespace f4m_1401972f0 {
struct NiPointerBSInstanceTriShape;  // NiPointer<BSInstanceTriShape>

// BSTArray<NiPointer<BSInstanceTriShape>, BSTArrayHeapAllocator>
struct NiPointerBSInstanceTriShapeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerBSInstanceTriShapeArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<BSInstanceTriShape>) */);
}
}   // namespace f4m_1401972f0

// @f4 0x140197350
namespace f4m_140197350 {
// Does nothing (an empty override or callback).
void FUN_140197350()
{
}
}   // namespace f4m_140197350

// @f4 0x140197360
namespace f4m_140197360 {
// Does nothing (an empty override or callback).
void FUN_140197360()
{
}
}   // namespace f4m_140197360

// @f4 0x140197370
namespace f4m_140197370 {
// Does nothing (an empty override or callback).
void FUN_140197370()
{
}
}   // namespace f4m_140197370

// @f4 0x140197380
namespace f4m_140197380 {
// Does nothing (an empty override or callback).
void FUN_140197380()
{
}
}   // namespace f4m_140197380

// @f4 0x140197390
namespace f4m_140197390 {
// Does nothing (an empty override or callback).
void FUN_140197390()
{
}
}   // namespace f4m_140197390

// @f4 0x1401973a0
namespace f4m_1401973a0 {
extern void (*DAT_1436d8c38)(void);

void FUN_1401973a0(void)
{
    DAT_1436d8c38();
    return;
}
}   // namespace f4m_1401973a0

// @f4 0x1401973b0
namespace f4m_1401973b0 {
extern "C" bool FUN_141b6e600(void* self, uint8_t arg2, uint32_t arg3, void* arg4);
extern "C" void FUN_140196e80(void* self, void* arg2, void* arg3);

extern "C" void FUN_1401973b0(void* self, void* arg2, uint8_t arg3, uint32_t arg4, void* arg5)
{
    if (!FUN_141b6e600(arg2, arg3, arg4, arg5)) {
        FUN_140196e80(self, arg2, arg5);
    }
}
}   // namespace f4m_1401973b0

// @f4 0x140197420
namespace f4m_140197420 {
// The result of a lookup: the found entry plus the query options it was found with.  src: reasoned name
struct QueryResult {
    void* entry;      // 0x00

    uint8_t flag0 : 1;   // 0x08
    uint8_t flag1 : 1;
    uint8_t flag2 : 1;
    uint8_t flag3 : 1;
    uint8_t flag4 : 1;
    uint8_t flag5 : 1;
    uint8_t rest : 2;

    uint8_t pad[7];
};

// Keeps the global lookup table alive for the duration of the query.  src: reasoned name
struct RefGuard {
    void* value;
    uint8_t pad[8];
};

struct QueryOwner {
    uint8_t unknown00[0x100];
    uint8_t map[0x20];
};

void FUN_141b41ca0(RefGuard* guard);
void FUN_141b41e60(RefGuard* guard);
void* FUN_140197520(void* map, uint32_t id, QueryResult* result);
bool FUN_14000e330(void* self, void* entry, QueryResult* result, bool flag);

// Looks the id up, feeds every match to the handler until one accepts it, and reports whether the id was found.
// src: reasoned name
bool queryEntries(QueryOwner* self, uint32_t id, bool flag)
{
    QueryResult result;
    QueryResult& query = result;
    memset(&query.entry, 0, sizeof(query.entry));
    query.flag0 = true;
    query.flag1 = false;
    query.flag2 = true;
    query.flag3 = true;
    query.flag4 = false;
    query.flag5 = true;

    RefGuard guard;
    FUN_141b41ca0(&guard);

    void* entry = FUN_140197520(self->map, id, &query);
    bool found = entry != 0;
    if (found) {
        if (!FUN_14000e330(self, entry, &query, flag)) {
            entry = FUN_140197520(self->map, id, &query);
            while (entry) {
                if (FUN_14000e330(self, entry, &query, flag))
                    break;
                entry = FUN_140197520(self->map, id, &query);
            }
        }
    }

    FUN_141b41e60(&guard);
    return found;
}
}   // namespace f4m_140197420

// @f4 0x140197520
namespace f4m_140197520 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct CacheObject;
struct ObjectHandle { CacheObject* object; };

struct CacheEntry
{
    uint64_t priorityKey;
    CacheEntry* root;
    CacheEntry* left;
    CacheEntry* right;
    CacheEntry* sibling;
    uintptr_t parentAndMark;
    CacheEntry** lookupSlot;
    CacheObject* object;

    CacheEntry* Parent() const
    {
        return reinterpret_cast<CacheEntry*>(parentAndMark & ~uintptr_t(1));
    }

    CacheEntry* Predecessor()
    {
        CacheEntry* child = this;
        CacheEntry* result = 0;
        if (right)
        {
            result = right;
            while (result->left)
                result = result->left;
        }
        else
        {
            for (CacheEntry* parent = Parent(); parent && !result;)
            {
                if (parent->left == child)
                    result = parent;
                else
                {
                    child = parent;
                    parent = parent->Parent();
                }
            }
        }
        return result;
    }
};

struct EntryProperties
{
    uint32_t key;
    uint32_t options;
    uint8_t enabled : 1;
    uint8_t persistent : 1;
    uint8_t requested : 1;
    uint8_t ready : 1;
    uint8_t resident : 1;
    uint8_t retained : 1;
    ObjectHandle attachment;
};

ObjectHandle* FUN_141b41ed0(ObjectHandle* target, const ObjectHandle* source);

inline void CopyProperties(EntryProperties& target, const EntryProperties& source)
{
    target.key = source.key;
    target.options = source.options;
    target.enabled = source.enabled;
    target.persistent = source.persistent;
    target.requested = source.requested;
    target.ready = source.ready;
    target.resident = source.resident;
    target.retained = source.retained;
    FUN_141b41ed0(&target.attachment, &source.attachment);
}

struct CacheLock
{
    long state;

    void Acquire()
    {
        unsigned int waits = 0;
        while (_InterlockedCompareExchange(&state, 1, 0))
        {
            if (waits < 10000)
            {
                ++waits;
                Sleep(0);
            }
            else
                Sleep(1);
        }
        _mm_mfence();
    }

    void Release()
    {
        _mm_mfence();
        _InterlockedExchange(&state, 0);
    }
};

struct ObjectCache
{
    CacheEntry* lookup[8192];
    CacheEntry entries[4096];
    unsigned char pendingQueue[0x10200];
    unsigned char freeQueue[0x10200];
    EntryProperties properties[4096];
    CacheLock lock;
    unsigned char treeState[0x8c];
    CacheEntry* firstEntry;
    CacheEntry* vacantSlot;
    uint32_t entryCount;
};

bool FUN_14000dd90(ObjectCache* cache, CacheEntry** discarded);
CacheEntry* FUN_140197780(ObjectCache* cache, CacheEntry** discarded);
void FUN_14000ecd0(CacheEntry* entry);
void FUN_14000ebd0(ObjectCache* cache, CacheEntry** discarded);

struct CacheLockScope
{
    CacheLock* lock;

    void Enter(CacheLock* target)
    {
        lock = target;
        lock->Acquire();
    }

    void Leave()
    {
        if (lock)
            lock->Release();
    }
};

CacheObject* FUN_140197520(ObjectCache* cache, uint32_t cutoff, EntryProperties* properties)
{
    CacheObject* object = 0;
    CacheEntry* discarded = 0;
    FUN_14000dd90(cache, &discarded);
    CacheLock* lock = &cache->lock;
    do
    {
        lock->Acquire();
        CacheEntry* entry = FUN_140197780(cache, &discarded);
        if (entry && uint32_t(entry->priorityKey >> 32) <= cutoff)
        {
            object = entry->object;
            uint32_t index = uint32_t(entry - cache->entries);
            CopyProperties(*properties, cache->properties[index]);
            entry->object = 0;
            if (entry == cache->firstEntry)
                cache->firstEntry = entry->Predecessor();
            FUN_14000ecd0(entry);
            *entry->lookupSlot = (&cache->vacantSlot)[0];
            CacheEntry* previous = discarded;
            entry->lookupSlot = 0;
            --cache->entryCount;
            discarded = entry;
            entry->right = previous;
        }
        if (lock)
            lock->Release();
    } while (!object && FUN_14000dd90(cache, &discarded));
    FUN_14000ebd0(cache, &discarded);
    return object;
}
}   // namespace f4m_140197520

// @f4 0x140197780
namespace f4m_140197780 {
struct TrackedTreeObj_140197780 {
    uint32_t fields0[3];
    uint32_t flags;
};

struct TaggedRBNode_140197780 {
    uint64_t fields0[2];
    TaggedRBNode_140197780* left;
    TaggedRBNode_140197780* right;
    uint64_t keyValue;
    uintptr_t parentAndColor;
    void** backPtr;
    TrackedTreeObj_140197780* obj;

    TaggedRBNode_140197780* GetParent() const {
        return reinterpret_cast<TaggedRBNode_140197780*>(parentAndColor & ~static_cast<uintptr_t>(1));
    }
};

struct RBTreeOwner_140197780 {
    uint8_t headerData[0x88490];
    TaggedRBNode_140197780* minNode;
    void* sentinel;
    uint32_t count;
};

extern void FUN_14000ecd0(TaggedRBNode_140197780* node);

// src: reasoned name (prune expired RB-tree front entries onto free list)
TaggedRBNode_140197780* PruneExpiredTreeNodes_140197780(RBTreeOwner_140197780* owner, TaggedRBNode_140197780** freeList) {
    TaggedRBNode_140197780* cur = owner->minNode;
    while (cur != 0) {
        TrackedTreeObj_140197780* obj = cur->obj;
        if (obj != 0) {
            uint32_t st = obj->flags & 0x70000000u;
            if (st != 0x30000000u && st != 0x40000000u && st != 0x50000000u) {
                break;
            }
        }
        TaggedRBNode_140197780* child = cur;
        TaggedRBNode_140197780* next = 0;
        if (cur->right != 0) {
            next = cur->right;
            while (next->left != 0) {
                next = next->left;
            }
        } else {
            TaggedRBNode_140197780* parent = cur->GetParent();
            while (parent != 0 && next == 0) {
                if (parent->left == child) {
                    next = parent;
                } else {
                    child = parent;
                    parent = parent->GetParent();
                }
            }
        }
        if (cur == owner->minNode) {
            owner->minNode = next;
        }
        FUN_14000ecd0(cur);
        *cur->backPtr = owner->sentinel;
        cur->backPtr = 0;
        --owner->count;
        cur->right = *freeList;
        *freeList = cur;
        cur = next;
    }
    return cur;
}
}   // namespace f4m_140197780

// @f4 0x140197c90
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140197c90 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_1401987a0(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_140197c90(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_1401987a0(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140197c90
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x140197e10
namespace f4m_140197e10 {
// FUN_140197e10: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140197e10
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140193ef0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140197e10
{
	void*           vtbl;   // 00
	Table_140197e10 table;  // 08

	void FUN_140197e10(void* const& a_key, void* a_value);
};
void Owner_140197e10::FUN_140197e10(void* const& a_key, void* a_value)
{
	Table_140197e10* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140193ef0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140197e10

// @f4 0x140197e70
namespace f4m_140197e70 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_140193ef0(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_140197e70(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_140193ef0(a, b, c, d, &value);
}
}   // namespace f4m_140197e70

// @f4 0x140197ea0
namespace f4m_140197ea0 {
// FUN_140197ea0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140197ea0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_140193ef0(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_140197ea0(void* const& a_key, void* a_value);
};

void Table_140197ea0::FUN_140197ea0(void* const& a_key, void* a_value)
{
	Table_140197ea0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_140193ef0(t->entries, hash, a_key, value);
}
}   // namespace f4m_140197ea0

// @f4 0x140197f00
namespace f4m_140197f00 {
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
struct PointerArray_140197f00 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_140197f00(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_140197f00::FUN_140197f00(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_140197f00

// @f4 0x140197fa0
namespace f4m_140197fa0 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void FUN_141b138c0(List* list, Entry* entry);

void FUN_140197fa0(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        FUN_141b138c0(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_140197fa0
