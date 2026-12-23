// src/f4staging/f4blk_142410000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142419060
namespace f4m_142419060 {
class NiObject {
public:
    void* vtable;
    uint64_t refCount;
};

void FUN_141b42b90(NiObject* object1, NiObject* object2);

NiObject* FUN_142419060(NiObject* object1, NiObject* object2, NiObject* object3)
{
    FUN_141b42b90(object1, object2);
    FUN_141b42b90(reinterpret_cast<NiObject*>(reinterpret_cast<uintptr_t>(object1) + 8), object3);
    return object1;
}
}   // namespace f4m_142419060

// @f4 0x142419090
namespace f4m_142419090 {
uint64_t FUN_141b42b90(uint64_t, uint64_t);

uint64_t FUN_142419090(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141b42b90(arg1, arg3);
    FUN_141b42b90(arg1 + 0x8, arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return arg1;
}
}   // namespace f4m_142419090

// @f4 0x142419100
namespace f4m_142419100 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct ListNode
{
    ListNode* next;
    ListNode* previous;
    void* value;
};

struct ListAllocator
{
    ListNode* FUN_142419100(uint32_t count);
};

ListNode* ListAllocator::FUN_142419100(uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    return static_cast<ListNode*>(FUN_141b0efd0(&DAT_1438cc980, count * sizeof(ListNode), 0, false));
}
}   // namespace f4m_142419100

// @f4 0x142419150
namespace f4m_142419150 {
uint64_t FUN_141b42b90(uint64_t, uint64_t);

void FUN_142419150(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    if (!(arg1 == 0)) {
        FUN_141b42b90(arg1, arg3);
        FUN_141b42b90(arg1 + 0x8, arg4);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    }
}
}   // namespace f4m_142419150

// @f4 0x1424191b0
namespace f4m_1424191b0 {
struct Entry
{
    const void* key;
    void* value;
    Entry* next;
};

struct EntryTable
{
    uint32_t policy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextProbe;
    const Entry* chainEnd;

    Entry* FindBucket(Entry* entries, uint32_t hash) const
    {
        if (!entries)
        {
            return 0;
        }
        const size_t mask = capacity - 1;
        return entries + (mask & hash);
    }
};

Entry* FUN_1424191b0(const EntryTable* table, Entry* entries,
    uint32_t hash, const void* const* key)
{
    Entry* result = 0;
    Entry* entry = table->FindBucket(entries, hash);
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
        }
        while (entry && entry != table->chainEnd);
    }
    return result;
}
}   // namespace f4m_1424191b0

// @f4 0x142419210
namespace f4m_142419210 {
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
void FUN_141b42c70(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_142419210(HashTable* table, uint64_t* key, void* destination)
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
        FUN_141b42c70(destination, &found->value);
    return result;
}
}   // namespace f4m_142419210

// @f4 0x1424192b0
namespace f4m_1424192b0 {
// BSTScatterTableEntry<BSFixedStringWCS, BSFixedStringWCS>: one slot of the hash table.
struct BSFixedStringWCSBSFixedStringWCSEntry {
    void* key;
    void* value;
    BSFixedStringWCSBSFixedStringWCSEntry* next;
};

// BSTScatterTableKernel for keys BSFixedStringWCS and values BSFixedStringWCS: the counts of a hash table.
struct BSFixedStringWCSBSFixedStringWCSEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringWCSBSFixedStringWCSEntry* GetNewEntry(BSFixedStringWCSBSFixedStringWCSEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringWCSBSFixedStringWCSEntry* BSFixedStringWCSBSFixedStringWCSEntryKernel::GetNewEntry(BSFixedStringWCSBSFixedStringWCSEntry* entries)
{
    BSFixedStringWCSBSFixedStringWCSEntry* entry = nullptr;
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
}   // namespace f4m_1424192b0

// @f4 0x142419310
namespace f4m_142419310 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_142419310(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_142419310

// @f4 0x1424193a0
namespace f4m_1424193a0 {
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
void FUN_1424194c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_1424193a0(ScatterTable* table)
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
			FUN_1424194c0(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_1424193a0

// @f4 0x1424194c0
namespace f4m_1424194c0 {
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

extern ScatterEntry* FUN_1424192b0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1424194c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1424192b0(table, entries);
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
}   // namespace f4m_1424194c0

// @f4 0x142419610
namespace f4m_142419610 {
struct HashMap_142419610
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_142418e60(HashMap_142419610* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1424193a0(HashMap_142419610* map);

void FUN_142419610(HashMap_142419610* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_142418e60(map, map->entries, keyHash, key, value, &result))
        FUN_1424193a0(map);
}
}   // namespace f4m_142419610

// @f4 0x1424196f0
namespace f4m_1424196f0 {
void FUN_14210ebf0(void* object);

struct ObjectSlot
{
    void* object;
};

ObjectSlot* FUN_1424196f0(ObjectSlot* slot, void* replacement)
{
    if (replacement)
        FUN_14210ebf0(replacement);
    slot->object = replacement;
    return slot;
}
}   // namespace f4m_1424196f0

// @f4 0x142419850
namespace f4m_142419850 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x58];
    void* m80; // +0x80
    bool pad88[0x18];
    uint32_t ma0; // +0xa0
    uint8_t pada4[0xc];
    int mb0; // +0xb0
    uint8_t padb4[0x4];
    unsigned char mb8; // +0xb8
    uint8_t padb9[0x1f];
    void* __restrict md8; // +0xd8
};

struct Object2
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

extern unsigned char DAT_142f1a0c0[];
void FUN_1420b9c80(void*, Object2*, void*) throw();
void FUN_1424197d0(void*);

void* FUN_142419850(Object* apArg1)
{
    FUN_1424197d0(apArg1);
    apArg1->m0 = DAT_142f1a0c0;
    Object2* sub;
    sub = (Object2*)&apArg1->mb8;
    sub->m0 = 0;
    (&sub->m8)[0] = 0;
    (&apArg1->md8)[0] = 0;
    apArg1->ma0 = 3;
    apArg1->m80 = 0;
    apArg1->m20 = 0;
    apArg1->mb0 = 0;
    if (0 != (((uint8_t)(sub->m8 >> 6) & 1)))
    {
        auto t1 = sub->m10;
        FUN_1420b9c80(sub->m0, sub, t1);
        sub->m0 = 0;
    }
    sub->m8 = 1;
    return apArg1;
}
}   // namespace f4m_142419850

// @f4 0x142419900
namespace f4m_142419900 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    volatile int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    void* volatile m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x20];
    int m20; // +0x20
};

extern unsigned char DAT_142d274a0[];
extern bool DAT_142f1a1c8[];
void FUN_14210ebf0(void*, void*, Object2*, void*);

Object* FUN_142419900(Object* apArg1, void* apArg2, Object2* apArg3, void* apArg4)
{
    (&apArg1->m0)[0] = DAT_142d274a0;
    (&apArg1->m8)[0] = 1;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m0)[0] = DAT_142f1a1c8;
    (&apArg1->m18)[0] = apArg3;
    
    if (apArg3 != 0)
    {
        (&apArg3->m20)[0] = ((apArg3->m20) + 1) & 0x8fbfffff;
    }
    if (apArg4 != 0)
    {
        FUN_14210ebf0(apArg4, apArg2, apArg3, apArg4);
    }
    (&apArg1->m20)[0] = apArg4;
    return apArg1;
}
}   // namespace f4m_142419900

// @f4 0x142419a30
namespace f4m_142419a30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    void* m18; // +0x18
    uint8_t pad20[0x8];
    void* m28; // +0x28
    unsigned int m30; // +0x30
    uint8_t pad34[0x4];
    void* m38; // +0x38
    uint8_t pad40[0x18];
    void* m58; // +0x58
    unsigned int m60; // +0x60
    uint8_t pad64[0x4];
    void* m68; // +0x68
    uint8_t pad70[0x18];
    void* m88; // +0x88
    void* m90; // +0x90
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned int m8; // +0x8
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
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned int m8; // +0x8
};


extern Object3* DAT_146577eb0;
extern unsigned char DAT_142f1a010[];
void* FUN_1420b9c80(void*, void*, void*);
void FUN_14210ead0(void*);
void* FUN_14210ec90(void*);

void FUN_142419a30(Object* apArg1)
{
    apArg1->m0 = DAT_142f1a010;
    if (apArg1->m90 != 0)
    {
        FUN_14210ec90(apArg1->m90);
    }
    if (apArg1->m88 != 0)
    {
        FUN_14210ec90(apArg1->m88);
    }
    if ((((uint8_t)(apArg1->m60 >> 6) & 1)) != 0)
    {
        FUN_1420b9c80(apArg1->m58, &apArg1->m58, apArg1->m68);
        apArg1->m58 = 0;
    }
    apArg1->m60 = 0;
    if ((((uint8_t)((&apArg1->m30)[0] >> 6) & 1)) != 0)
    {
        FUN_1420b9c80(apArg1->m28, &apArg1->m28, apArg1->m38);
        apArg1->m28 = 0;
    }
    (&apArg1->m30)[0] = 0;
    Object2* sub = (Object2*)(((unsigned __int64)apArg1->m18) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub->m8) == 0)
    {
        DAT_146577eb0->vf12(sub);
    }
    Object4* sub2 = (Object4*)(((unsigned __int64)apArg1->m10) & 0xfffffffffffffffc);
    if (_InterlockedDecrement((long*)&sub2->m8) == 0)
    {
        DAT_146577eb0->vf12(sub2);
    }
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142419a30

// @f4 0x142419b10
namespace f4m_142419b10 {
extern uint8_t DAT_142f1a0c0;

void FUN_14210ec90(void* object);
void FUN_1420b9c80(void* first, void* second, void* third);
void FUN_142419a30(void* object);

struct Handle_142419b10
{
    void* unk00;
    uint32_t flags;
    uint32_t unk0C;
    void* unk10;
};

struct Owner_142419b10
{
    void* vtable;
    char pad08[0xB0];
    Handle_142419b10 handle;
    char padC8[0x8];
    void* unkD8;
    char padE0[0x8];
};

void FUN_142419b10(Owner_142419b10* self)
{
    self->vtable = &DAT_142f1a0c0;

    void* child = self->unkD8;
    if (child != 0)
        FUN_14210ec90(child);

    Handle_142419b10* handle = &self->handle;
    if ((uint8_t)(handle->flags >> 6) & 1)
    {
        FUN_1420b9c80(handle->unk00, handle, handle->unk10);
        handle->unk00 = 0;
    }

    handle->flags = 0;
    FUN_142419a30(self);
}
}   // namespace f4m_142419b10

// @f4 0x142419b90
namespace f4m_142419b90 {
uint64_t FUN_14210ead0(uint64_t);
uint64_t FUN_1420c6790(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

uint64_t FUN_142419b90(uint64_t arg1)
{
    uint64_t result;
    const uint64_t value91 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value91 == 0)) {
        FUN_14210ec90(value91);
    }
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value231 == 0)) {
        if (!((static_cast<uint8_t>(value231) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value231 - 0x1;
        } else {
            const uint32_t value581 = *reinterpret_cast<const uint32_t*>(value231 + 0x20);
            if (!((value581 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value231 + 0x20) = (value581 - 1);
                FUN_1420c6790(value231);
            }
        }
    }
    result = FUN_14210ead0(arg1);
    return result;
}
}   // namespace f4m_142419b90

// @f4 0x142419c60
namespace f4m_142419c60 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_142419c60(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419c60

// @f4 0x142419ca0
namespace f4m_142419ca0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_142419ca0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419ca0

// @f4 0x142419ce0
namespace f4m_142419ce0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_142419ce0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419ce0

// @f4 0x142419d20
namespace f4m_142419d20 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_142419a30(void* apThis);

void* FUN_142419d20(void* apThis, unsigned int auiFlags)
{
	FUN_142419a30(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419d20

// @f4 0x142419d60
namespace f4m_142419d60 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_142419b10(void* apThis);

void* FUN_142419d60(void* apThis, unsigned int auiFlags)
{
	FUN_142419b10(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419d60

// @f4 0x142419da0
namespace f4m_142419da0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* DAT_146577eb0;
void FUN_14210ead0(void* apThis);

void* FUN_142419da0(void* apThis, unsigned int auiFlags)
{
	FUN_14210ead0(apThis);
	if (auiFlags & 1)
		DAT_146577eb0->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_142419da0

// @f4 0x142419de0
namespace f4m_142419de0 {
uint64_t FUN_14210ead0(uint64_t);
class DispatchInterface142419de0_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t FUN_1420c6790(uint64_t);
uint64_t FUN_14210ec90(uint64_t);

extern uint64_t DAT_146577eb0;

uint64_t FUN_142419de0(uint64_t arg1, uint32_t arg2)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value131 == 0)) {
        FUN_14210ec90(value131);
    }
    const uint64_t value291 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (!(value291 == 0)) {
        if (!((static_cast<uint8_t>(value291) & 1) == 0)) {
            *reinterpret_cast<uint64_t*>(arg1 + 0x18) = value291 - 0x1;
        } else {
            const uint32_t value531 = *reinterpret_cast<const uint32_t*>(value291 + 0x20);
            if (!((value531 & 0x3fffff) == 0)) {
                *reinterpret_cast<uint32_t*>(value291 + 0x20) = (value531 - 1);
                FUN_1420c6790(value291);
            }
        }
    }
    FUN_14210ead0(arg1);
    if (!((static_cast<uint8_t>(arg2) & 1) == 0)) {
        const uint64_t value871 = DAT_146577eb0;
        const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
        reinterpret_cast<DispatchInterface142419de0_64*>(value871)->Invoke(arg1);
    }
    return arg1;
}
}   // namespace f4m_142419de0

// @f4 0x142419e60
namespace f4m_142419e60 {
struct Object;
class Type_146577eb0;

struct Object
{
	void** pVtable;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12(Object*);
};

extern Type_146577eb0* DAT_146577eb0;
extern void* DAT_142eb8ff8[];
void FUN_14210ead0();

Object* FUN_142419e60(Object* apThis, unsigned int auiArg1)
{
	apThis->pVtable = DAT_142eb8ff8;
	FUN_14210ead0();
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	DAT_146577eb0->V12(apThis);
	}
	return apThis;
}
}   // namespace f4m_142419e60

// @f4 0x142419eb0
namespace f4m_142419eb0 {
extern void FUN_14210ecb0(void* object);

// src: reasoned - releases the referenced object when the stored pointer is nonnull.
void ReleaseOptionalObject(const void*, void* const* object)
{
    if (*object)
        FUN_14210ecb0(*object);
}
}   // namespace f4m_142419eb0

// @f4 0x142419ec0
namespace f4m_142419ec0 {
extern const char DAT_142f16e18[];

struct GFxValue_142419ec0
{
  void* pObjectInterface;
  unsigned int Type;
  unsigned int reserved;
  union
  {
    char* pString;
    unsigned __int64 storage[2];
  } mValue;
};

struct ASValue_142419ec0
{
  int Flags;
  unsigned int reserved;
  union
  {
    void* pWeakProxy;
    unsigned __int64 storage;
  } Bonus;
  unsigned __int64 data[2];
};

struct ASStringNode_142419ec0
{
  char reserved[0x18];
  unsigned int refCount;
};

struct ASString_142419ec0
{
  ASStringNode_142419ec0* node;
};

struct Namespace_142419ec0
{
  char reserved[0x20];
  unsigned int refCount;
};

struct Multiname_142419ec0
{
  void* reserved;
  Namespace_142419ec0* nameSpace;
  ASValue_142419ec0 name;
};

struct SpriteLayout_142419ec0
{
  unsigned int table[0x1b];
  unsigned char reserved;
  unsigned char entryIndex;
  unsigned char reservedTail[2];
};

struct Entry_142419ec0
{
  void* reserved;
  unsigned __int64 fallback;
  unsigned __int64 primary;
};

struct VM_142419ec0
{
  char reserved0[0xa8];
  unsigned char HandleException;
  char reserved1[0xff];
  Namespace_142419ec0* globalNamespace;
};

struct MovieRoot_142419ec0
{
  char reserved0[0x48];
  VM_142419ec0* vm;
  char reserved1[0x318];
  void* strings;
};

struct Movie_142419ec0
{
  char reserved[0x18];
  MovieRoot_142419ec0* root;
};

struct FunctionHandler_142419ec0;

namespace Scaleform
{
template <class T>
struct Ptr
{
  T* pObject;
  Ptr(const Ptr& other);
};

namespace GFx
{
struct Sprite;

namespace AS3
{
struct IMEManager
{
  char reserved0[0x18];
  Ptr<Movie_142419ec0> pMovie;
  char reserved1[0x68];
  Ptr<FunctionHandler_142419ec0> CustomFuncLanguageBar;

  virtual void ASRootMovieCreated(Ptr<Sprite> spr);
};
}
}
}

struct InvokeObject_142419ec0
{
  virtual void unused0() = 0;
  virtual void unused1() = 0;
  virtual void unused2() = 0;
  virtual unsigned char* Invoke(ASString_142419ec0* name, Multiname_142419ec0* multiname, ASValue_142419ec0* result) = 0;
};

extern "C"
{
void FUN_1420ff120(Movie_142419ec0*, GFxValue_142419ec0*, FunctionHandler_142419ec0*, void*);
void FUN_14209ed00(MovieRoot_142419ec0*, GFxValue_142419ec0*, ASValue_142419ec0*);
void FUN_1420b9c80(void*, GFxValue_142419ec0*, char*);
void FUN_1420bcdf0(VM_142419ec0*);
void FUN_1420c6790(Namespace_142419ec0*);
void FUN_1420c6890(ASValue_142419ec0*);
void FUN_1420c6b30(ASValue_142419ec0*);
void FUN_14210ecb0(void*);
ASStringNode_142419ec0* FUN_1421abf60(void*, const char*);
void FUN_1421aca00(ASStringNode_142419ec0*);
void FUN_142065bd0(ASValue_142419ec0*, ASString_142419ec0*);
void FUN_142061100(Multiname_142419ec0*, Namespace_142419ec0*, ASValue_142419ec0*);
}

// src: PC_PDB_2019 0x142419ec0
void Scaleform::GFx::AS3::IMEManager::ASRootMovieCreated(Scaleform::Ptr<Scaleform::GFx::Sprite> spr)
{
  FunctionHandler_142419ec0* functionHandler = CustomFuncLanguageBar.pObject;
  Movie_142419ec0* movie = pMovie.pObject;
  GFxValue_142419ec0 function;
  ASValue_142419ec0 asFunction;
  ASValue_142419ec0 name;
  Multiname_142419ec0 multiname;
  Scaleform::GFx::AS3::IMEManager* thisa;
  MovieRoot_142419ec0* movieRoot;
  VM_142419ec0* vm;

  function.pObjectInterface = nullptr;
  function.Type = 0;
  asFunction.Flags = 0;
  asFunction.Bonus.pWeakProxy = nullptr;
  movieRoot = movie->root;
  vm = movieRoot->vm;
  FUN_1420ff120(movie, &function, functionHandler, nullptr);
  FUN_14209ed00(movieRoot, &function, &asFunction);

  char* callbackData = reinterpret_cast<char*>(&reinterpret_cast<SpriteLayout_142419ec0*>(spr.pObject)->table[reinterpret_cast<SpriteLayout_142419ec0*>(spr.pObject)->entryIndex]);
  if (callbackData != nullptr)
  {
    thisa = reinterpret_cast<Scaleform::GFx::AS3::IMEManager*>(FUN_1421abf60(movieRoot->strings, DAT_142f16e18));
    ++reinterpret_cast<ASStringNode_142419ec0*>(thisa)->refCount;
    FUN_142065bd0(&name, reinterpret_cast<ASString_142419ec0*>(&thisa));
    FUN_142061100(&multiname, movieRoot->vm->globalNamespace, &name);

    int nameFlags = name.Flags;
    if ((nameFlags & 0x1f) > 9)
    {
      unsigned char nameTag = static_cast<unsigned char>(static_cast<unsigned int>(nameFlags) >> 9);
      if ((nameTag & 1) != 0)
        FUN_1420c6b30(&name);
      else
        FUN_1420c6890(&name);
    }

    ASStringNode_142419ec0* stringNode = reinterpret_cast<ASStringNode_142419ec0*>(thisa);
    if (--stringNode->refCount == 0)
      FUN_1421aca00(stringNode);

    Entry_142419ec0* entry = reinterpret_cast<Entry_142419ec0*>(callbackData);
    unsigned __int64 functionAddress = entry->primary;
    unsigned __int64 normalizedAddress = functionAddress;
    if (functionAddress == 0)
      normalizedAddress = entry->fallback;
    if ((normalizedAddress & 1) != 0)
      --normalizedAddress;
    if (normalizedAddress != 0)
    {
      if (functionAddress == 0)
        functionAddress = entry->fallback;
      if ((functionAddress & 1) != 0)
        --functionAddress;
      InvokeObject_142419ec0* invokeObject = reinterpret_cast<InvokeObject_142419ec0*>(functionAddress);
      if (*invokeObject->Invoke(reinterpret_cast<ASString_142419ec0*>(&thisa), &multiname, &asFunction) == 0 && vm->HandleException != 0)
        FUN_1420bcdf0(vm);
    }

    int multinameFlags = multiname.name.Flags;
    if ((multinameFlags & 0x1f) > 9)
    {
      unsigned char multinameTag = static_cast<unsigned char>(static_cast<unsigned int>(multinameFlags) >> 9);
      if ((multinameTag & 1) != 0)
        FUN_1420c6b30(&multiname.name);
      else
        FUN_1420c6890(&multiname.name);
    }

    Namespace_142419ec0* object = multiname.nameSpace;
    if (object != nullptr && (reinterpret_cast<unsigned __int64>(object) & 1) == 0)
    {
      unsigned int refCount = object->refCount;
      if ((refCount & 0x3fffff) != 0)
      {
        object->refCount = refCount - 1;
        FUN_1420c6790(object);
      }
    }
  }

  int functionFlags = asFunction.Flags;
  if ((functionFlags & 0x1f) > 9)
  {
    unsigned char functionTag = static_cast<unsigned char>(static_cast<unsigned int>(functionFlags) >> 9);
    if ((functionTag & 1) != 0)
      FUN_1420c6b30(&asFunction);
    else
      FUN_1420c6890(&asFunction);
  }

  unsigned char functionType = static_cast<unsigned char>(function.Type >> 6);
  if ((functionType & 1) != 0)
  {
    FUN_1420b9c80(function.pObjectInterface, &function, function.mValue.pString);
    function.pObjectInterface = nullptr;
  }
  function.Type = 0;

  if (spr.pObject != nullptr)
    FUN_14210ecb0(spr.pObject);
}
}   // namespace f4m_142419ec0
