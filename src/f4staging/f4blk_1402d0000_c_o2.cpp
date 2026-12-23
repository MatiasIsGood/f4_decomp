// src/f4staging/f4blk_1402d0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x1402dc0a0
namespace f4m_1402dc0a0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1402dbfb0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_1402dc0a0(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1402dbfb0(sorter, data, low, high);
            if (pivot != 0)
                FUN_1402dc0a0(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1402dc0a0

// @f4 0x1402dc180
namespace f4m_1402dc180 {
extern "C" uint32_t FUN_1402dbbf0(void* visitor, uint64_t key);

struct _1402dc180_Entry {
    uint64_t key;
    _1402dc180_Entry* next;
};

struct _1402dc180_Iter {
    _1402dc180_Entry* cur;
    _1402dc180_Entry* end;

    _1402dc180_Iter(_1402dc180_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _1402dc180_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _1402dc180_Entry* entries;

    _1402dc180_Iter Begin() const {
        return _1402dc180_Iter(entries, cap);
    }

    _1402dc180_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _1402dc180_TraverseEntries(_1402dc180_Table* table, void* visitor) {
    _1402dc180_Iter it = table->Begin();
    _1402dc180_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_1402dbbf0(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_1402dc180

// @f4 0x1402dc220
namespace f4m_1402dc220 {
extern uint8_t DAT_142c496c8;

struct Entry {
    uint64_t a;
    uint64_t b;
};

class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

class EntryArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Entry* begin() const { return empty() ? 0 : static_cast<Entry*>(data); }
    Entry* end() const { return empty() ? 0 : static_cast<Entry*>(data) + size; }
};

int FUN_1402dc220(EntryArray* arr, ScrapArray** holder)
{
    for (const Entry& entry : *arr) {
        ScrapArray* dst = *holder;
        uint32_t cap = dst->capacity;
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(dst);
        uint32_t index = dst->AddUninitialized(functor, cap, 8);
        *(void**)&functor = &DAT_142c496c8;
        if (index != 0xffffffff) {
            uint64_t* slot = (uint64_t*)dst->data + index;
            if (slot) {
                *slot = entry.b;
            }
        }
    }
    return 1;
}
}   // namespace f4m_1402dc220

// @f4 0x1402dc2f0
namespace f4m_1402dc2f0 {
void FUN_1402dc450(void* self, void** value);

void FUN_1402dc2f0(void* self, void* value)
{
    void* saved = value;
    FUN_1402dc450((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_1402dc2f0

// @f4 0x1402dc310
namespace f4m_1402dc310 {
struct Entry {
    int key;
    void* value;
    void* link;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && !current->link; }

struct EntryIterator {
    Entry* current;
    Entry* limit;

    void SkipEmpty()
    {
        while (IsEmpty(current, limit))
            ++current;
    }

    void Advance()
    {
        do {
            ++current;
        } while (current < limit && !current->link);
    }
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

struct Visitor {
    uint64_t field_00;
};

int FUN_1402dbd20(Visitor* visitor, int key, void* value);

// Visits each entry that has a link until the callee returns something other than 1.
int FUN_1402dc310(EntryTable* table, Visitor* visitor)
{
    Entry* last = 0;
    EntryIterator it = { 0, 0 };
    if (table->entries) {
        it.current = table->entries;
        it.limit = table->entries + table->count;
        it.SkipEmpty();
    }
    if (table->entries)
        last = table->entries + table->count;
    int result = 1;
    while (it.current != last && result == 1) {
        result = FUN_1402dbd20(visitor, it.current->key, it.current->value);
        it.Advance();
    }
    return result;
}
}   // namespace f4m_1402dc310

// @f4 0x1402dc3b0
namespace f4m_1402dc3b0 {
struct Visitor;
uint32_t FUN_1402dbbf0(Visitor* visitor, void* item);

// One slot of the set: the item and the chain link, which is null while the slot is free.
struct SetEntry {
    void* item;
    SetEntry* next;
};

// Walks the used slots of a set.
struct SetIterator {
    SetIterator() : entry(0), end(0) {}

    void SkipFree()
    {
        while (IsFree()) {
            ++entry;
        }
    }

    // Whether the iterator stands on a slot that holds nothing.
    bool IsFree() const { return entry < end && !entry->next; }

    SetIterator& operator++()
    {
        do {
            ++entry;
        } while (entry < end && !entry->next);
        return *this;
    }

    SetEntry* entry;
    SetEntry* end;
};

// Passes each item on to a visitor.
struct VisitItem {
    uint32_t operator()(void* item) const { return FUN_1402dbbf0(visitor, item); }

    Visitor* visitor;
};

// Scatter table of pointers.  src: modding community (BSTScatterTable layout)
struct PointerSet {
    void FUN_1402dc3b0(VisitItem& functor);

    SetIterator begin()
    {
        SetIterator it;
        if (entries) {
            it.entry = entries;
            it.end = entries + capacity;
            it.SkipFree();
        }
        return it;
    }

    SetEntry* end() { return entries ? entries + capacity : 0; }

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    SetEntry* sentinel;
    uint64_t unk18;
    SetEntry* entries;
};

// Calls the functor for every item of the set until it answers something other than 1 (go on).
void PointerSet::FUN_1402dc3b0(VisitItem& functor)
{
    SetIterator it = begin();
    SetEntry* last = end();
    uint32_t result = 1;
    for (; it.entry != last && result == 1; ++it) {
        result = functor(it.entry->item);
    }
}
}   // namespace f4m_1402dc3b0

// @f4 0x1402dc450
namespace f4m_1402dc450 {
// src: PDB 1.10.155
extern "C" const unsigned char DAT_142c496c8[];
// src: PDB 1.10.155
extern "C" const unsigned char DAT_142c49db8[];

class BGSKeyword;

namespace BGSAudio {
    unsigned int GetSoundKeywordPriority(const BGSKeyword& a_keyword);
}

// src: PDB 1.10.155
struct BSTScatterTableEntry {
    const BGSKeyword* Item;
    BSTScatterTableEntry* pNext;
};

// src: PDB 1.10.155
struct BSTScatterTableBase {
    uint32_t unused00;
    uint32_t uiSize;
    uint8_t  pad08[0x18];
    BSTScatterTableEntry* pTable;
};

// src: PDB 1.10.155
struct RankedKeyword {
    uint32_t First;
    const BGSKeyword* Second;
};

// src: PDB 1.10.155
struct ScrapArrayFunctor {
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

// src: PDB 1.10.155
struct BSScrapArray : BSScrapArrayAllocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct Lambda {
    BSScrapArray* rankedKeywordA;
};

// src: PDB 1.10.155
struct SetForEachConstShimFunctor {
    const Lambda* rFunctor;
};

// src: PC_PDB_2019 0x1402dc450
void FUN_1402dc450(BSTScatterTableBase* set, const SetForEachConstShimFunctor* aFunctor)
{
    BSTScatterTableEntry* pTable = set->pTable;
    BSTScatterTableEntry* end = nullptr;
    BSTScatterTableEntry* current = nullptr;
    BSTScatterTableEntry* scanEnd = nullptr;
    if (pTable != nullptr) {
        current = set->pTable;
        scanEnd = &pTable[set->uiSize];
        while (current < scanEnd ? current->pNext == nullptr : false)
            ++current;
    }
    if (set->pTable != nullptr)
        end = &pTable[set->uiSize];

    while (current != end) {
        const BGSKeyword* keyword = current->Item;
        const Lambda* rFunctor = aFunctor->rFunctor;
        uint32_t soundKeywordPriority = BGSAudio::GetSoundKeywordPriority(*keyword);
        BSScrapArray* rankedKeywordA = rFunctor->rankedKeywordA;
        uint32_t uiAllocSize = rankedKeywordA->capacity;
        uint32_t priority = soundKeywordPriority;

        ScrapArrayFunctor functor;
        functor.vftable = DAT_142c49db8;
        functor.allocator = rankedKeywordA;

        uint32_t index = rankedKeywordA->AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor),
            uiAllocSize,
            sizeof(RankedKeyword));
        functor.vftable = DAT_142c496c8;

        if (index != 0xFFFFFFFFu) {
            uint64_t offset = (uint64_t)index * sizeof(RankedKeyword);
            RankedKeyword* slot = reinterpret_cast<RankedKeyword*>(
                reinterpret_cast<char*>(rankedKeywordA->data) + offset);
            if (slot != nullptr) {
                slot->First = priority;
                slot->Second = keyword;
            }
        }

        do
            ++current;
        while (current < scanEnd && current->pNext == nullptr);
    }
}
}   // namespace f4m_1402dc450

// @f4 0x1402dc570
namespace f4m_1402dc570 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool FUN_1402dc570(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_1402dc570

// @f4 0x1402dc5e0
namespace f4m_1402dc5e0 {
struct ChunkBuffer_1402dc5e0
{
    void* ptr;          // 0x00
    uint32_t count;     // 0x08
    uint8_t* data;      // 0x10: read cursor
    uint16_t id;        // 0x18

    template <class T>
    void Read(T* out)
    {
        for (uint32_t i = 0; i < sizeof(T); ++i)
            reinterpret_cast<uint8_t*>(out)[i] = *data++;
    }
};

ChunkBuffer_1402dc5e0* FUN_141b47f50(ChunkBuffer_1402dc5e0* self) throw();
void FUN_141b47fb0(ChunkBuffer_1402dc5e0* self) throw();

class BGSSoundKeywordMapping
{
public:
    struct ReverbMapTESFileHelper
    {
        uint32_t uiReverbClass;
        uint32_t uiDescriptorFormID;
    };
};

class TESFile
{
public:
    bool GetChunkData(void* buffer, uint32_t size) throw();

    template <class T>
    bool GetChunkDataStructStream(T& aStruct);

    char pad00[0x2b0];
    uint16_t id;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t chunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x1402dc5e0
template <class T>
bool TESFile::GetChunkDataStructStream(T& aStruct)
{
    ChunkBuffer_1402dc5e0 buffer;
    buffer.count = chunkSize;
    FUN_141b47f50(&buffer);
    buffer.data = static_cast<uint8_t*>(buffer.ptr);
    buffer.id = id;
    bool ok = GetChunkData(buffer.ptr, buffer.count);
    if (ok) {
        buffer.Read(&aStruct.uiReverbClass);
        buffer.Read(&aStruct.uiDescriptorFormID);
    }
    FUN_141b47fb0(&buffer);
    return ok;
}

template bool TESFile::GetChunkDataStructStream<BGSSoundKeywordMapping::ReverbMapTESFileHelper>(BGSSoundKeywordMapping::ReverbMapTESFileHelper&);
}   // namespace f4m_1402dc5e0

// @f4 0x1402dc6c0
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_1402dc6c0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void FUN_1402dc6c0(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 24) {
            void*& next = *reinterpret_cast<void**>(entry + 16);
            if (next) {
                destroy(entry, entry + 8);
                next = nullptr;
            }
        }
        if (releaseStorage) {
            unsigned char* storage = entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(DAT_1438cc980, storage, false);
            counts.capacity = 0;
            entries = nullptr;
        }
    } else {
        counts.capacity = 0;
    }
    counts.freeCount = counts.capacity;
    counts.freeOffset = counts.capacity;
}
}   // namespace f4m_1402dc6c0
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402dc780
namespace f4m_1402dc780 {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t field_10;
    uint64_t field_18;
    Entry* entries;
};

extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void FUN_1402dc780(EntryTable* table, void (*callback)(Entry*, Entry*), bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    callback(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* memory = table->entries;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1402dc780

// @f4 0x1402dc840
namespace f4m_1402dc840 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t FUN_1402dbfb0(SortList* list, void* context, uint32_t low, uint32_t high);
void FUN_1402dc0a0(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void FUN_1402dc840(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = FUN_1402dbfb0(list, context, 0, last);
            if (pivot != 0)
                FUN_1402dc0a0(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                FUN_1402dc0a0(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_1402dc840

// @f4 0x1402dc8c0
namespace f4m_1402dc8c0 {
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

extern HashEntry* FUN_1402dde80(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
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
bool FUN_1402dc8c0(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1402dde80(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402dc8c0

// @f4 0x1402dca30
namespace f4m_1402dca30 {
struct ScatterEntry_1402dca30 {
    uint64_t key;
    ScatterEntry_1402dca30* next;

    ScatterEntry_1402dca30(const uint64_t& newKey, ScatterEntry_1402dca30* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable_1402dca30;
extern ScatterEntry_1402dca30* FUN_1402ddee0(ScatterTable_1402dca30* table, ScatterEntry_1402dca30* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_1402dca30 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1402dca30* sentinel;

    bool SetAt(ScatterEntry_1402dca30* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal);
};

// src: PC_PDB_2019 0x1402dca30
bool ScatterTable_1402dca30::SetAt(ScatterEntry_1402dca30* entries, uint32_t hash, const uint64_t* key, const uint64_t* unusedVal) {
    bool result = false;
    if (entries) {
        ScatterEntry_1402dca30* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1402dca30(*key, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1402dca30* cur = entry;
            do {
                if (cur->key == *key) {
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1402dca30* freeEntry = FUN_1402ddee0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1402dca30* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1402dca30(*key, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1402dca30), entry, sizeof(ScatterEntry_1402dca30));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1402dca30(*key, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1402dca30

// @f4 0x1402dcb60
namespace f4m_1402dcb60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_1402dc8c0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_1402de1a0(Object* object);

// Retries an operation until it succeeds.
void FUN_1402dcb60(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_1402dc8c0(object, object->field_20, value, id, arg, extra))
        FUN_1402de1a0(object);
}
}   // namespace f4m_1402dcb60

// @f4 0x1402dcbf0
namespace f4m_1402dcbf0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402de2b0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402dca30(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402dcbf0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402dca30(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402de2b0(table);
    }
}
}   // namespace f4m_1402dcbf0

// @f4 0x1402dcca0
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402dcca0 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1402dcca0(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402dcca0
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402dcd10
#pragma push_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma push_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")
namespace f4m_1402dcd10 {
#ifndef F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
#define F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED
class ScrapHeap;

#endif

extern void FUN_141b10d00(BSTArrayBase* array);

extern void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator,
                          uint32_t count, uint32_t elementSize);

#ifndef F4_ARRAY_STORAGE_DECLARED
#define F4_ARRAY_STORAGE_DECLARED
template <class Allocator>
struct ArrayStorage {
    Allocator allocator;
    BSTArrayBase array;
};
#endif

// Initialize empty backing storage, then allocate space for the requested element count.
ArrayStorage<BSScrapArrayAllocator>* FUN_1402dcd10(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    FUN_141b10d00(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    FUN_141b10d50(&storage->array, allocate, count, 16);
    return storage;
}
}   // namespace f4m_1402dcd10
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x1402dcda0
namespace f4m_1402dcda0 {
void FUN_1402dcee0(void* apThis);

void* FUN_1402dcda0(void* apThis)
{
	FUN_1402dcee0(apThis);
	return apThis;
}
}   // namespace f4m_1402dcda0

// @f4 0x1402dcde0
namespace f4m_1402dcde0 {
void FUN_1402dcee0(void*);

void* FUN_1402dcde0(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402dcee0(ptr);
    return apArg1;
}
}   // namespace f4m_1402dcde0

// @f4 0x1402dce20
namespace f4m_1402dce20 {
void FUN_1402dcee0(void*);

void* FUN_1402dce20(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402dcee0(ptr);
    return apArg1;
}
}   // namespace f4m_1402dce20

// @f4 0x1402dce60
namespace f4m_1402dce60 {
void FUN_1402dcee0(void* apThis);

void* FUN_1402dce60(void* apThis)
{
	FUN_1402dcee0(apThis);
	return apThis;
}
}   // namespace f4m_1402dce60

// @f4 0x1402dcea0
namespace f4m_1402dcea0 {
void FUN_1402dcfe0(void* apThis);

void* FUN_1402dcea0(void* apThis)
{
	FUN_1402dcfe0(apThis);
	return apThis;
}
}   // namespace f4m_1402dcea0

// @f4 0x1402dcee0
namespace f4m_1402dcee0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

struct Entry
{
    void* key;
    void* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    const void* sentinel;
    void* allocator;
    Entry* entries;
};

extern const uint32_t DAT_1436e108c;

inline Entry* AllocateEntries(uint32_t capacity)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, sizeof(Entry) * capacity, 0, false));
}

ScatterTable* FUN_1402dcee0(ScatterTable* table, uint32_t requestedCapacity)
{
    uint32_t capacity;
    if (requestedCapacity)
    {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requestedCapacity && steps--)
            capacity *= 2;
    }
    else
        capacity = 0;

    table->capacity = capacity;
    table->available = capacity;
    table->freeHint = capacity;
    table->sentinel = &DAT_1436e108c;

    Entry* entries = requestedCapacity ? AllocateEntries(capacity) : 0;
    table->entries = entries;
    if (requestedCapacity && entries)
    {
        for (uint32_t remaining = table->capacity; remaining != 0; --remaining, ++entries)
            entries->next = 0;
    }
    return table;
}
}   // namespace f4m_1402dcee0

// @f4 0x1402dcfe0
namespace f4m_1402dcfe0 {
struct HashEntry
{
    uint64_t key;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
    uint64_t field_18;
    HashEntry* entries;
};

extern char DAT_1436e1088;
extern char DAT_1438cc980;
extern int DAT_1438cce00;
extern void FUN_141b0f450(void* heap, int* state);
extern void* FUN_141b0efd0(void* heap, size_t size, uint32_t alignment, bool aligned);

// Initializes an empty scatter table with its capacity rounded up to a power of two and every entry marked free.
HashTable* FUN_1402dcfe0(HashTable* table, uint32_t count)
{
    uint32_t capacity;
    if (count != 0) {
        capacity = 1;
        int bits = 31;
        while (capacity < count) {
            if (bits-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->capacity = capacity;
    table->freeCount = capacity;
    table->freeCursor = capacity;
    table->chainEnd = reinterpret_cast<HashEntry*>(&DAT_1436e1088);
    HashEntry* entries;
    if (count != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<HashEntry*>(FUN_141b0efd0(&DAT_1438cc980, size_t(capacity) << 4, 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (count != 0 && entries && table->capacity) {
        uint32_t remaining = table->capacity;
        for (HashEntry* entry = entries; remaining; --remaining, ++entry)
            entry->next = 0;
    }
    return table;
}
}   // namespace f4m_1402dcfe0
