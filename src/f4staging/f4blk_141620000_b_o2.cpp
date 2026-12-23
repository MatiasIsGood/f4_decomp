// src/f4staging/f4blk_141620000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x14162b0b0
namespace f4m_14162b0b0 {
// src: PC_PDB_2019 0x14162b0b0
typedef unsigned int UInt32;
typedef unsigned long long UInt64;

struct BSStringPool { struct Entry; };

class BSFixedString
{
public:
	BSStringPool::Entry* pData;

	bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
};

namespace BShkbUtils
{
	struct SavedHavokQsTransformData
	{
		float fRotation[4];
		float fTranslation[4];
		float fScale[4];
	};

	struct SavedSyncClipGenData
	{
		SavedHavokQsTransformData StartWS;
		SavedHavokQsTransformData StartMS;
		SavedHavokQsTransformData EndWS;
		float fCurrentLerp;
		bool bLeadChar;
		bool bAtMark;
	};
}

struct BSTScatterTableDefaultKVStorage {};
template <class TKey> struct BSTScatterTableDefaultHashPolicy {};
template <class TEntry> struct BSTScatterTableScrapAllocator {};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
	TKey key;
	TValue value;
	BSTScatterTableEntry<TKey, TValue, TStorage>* pNext;
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, int N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> SyncClipEntry;

template <class TTraits>
class BSTScatterTableKernel
{
public:
	template <class TValue>
	bool GetAt(const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
		UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const;

	UInt32 uiUnk0;
	UInt32 uiSize;
	UInt32 uiFree;
	UInt32 uiLastFree;
	SyncClipEntry* pTerminator;
};

extern "C" void* memcpy(void*, const void*, UInt64);

template <class TTraits>
template <class TValue>
bool BSTScatterTableKernel<TTraits>::GetAt(
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
	UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const
{
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pEntry = 0;

	if (apTable)
	{
		const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pFound =
			&apTable[auiHashValue & (uiSize - 1)];

		if (pFound != 0 && pFound->pNext != 0)
		{
			do
			{
				if (pFound->key == aKey)
				{
					pEntry = pFound;
					break;
				}

				pFound = pFound->pNext;
			}
			while (pFound != 0 && pFound != pTerminator);
		}
	}

	bool bFound = pEntry != 0;

	if (bFound)
		memcpy(&aValue, &pEntry->value, sizeof(TValue));

	return bFound;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData,
	BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
	BSTScatterTableScrapAllocator<SyncClipEntry>, 8> > SyncClipKernel;

template bool SyncClipKernel::GetAt<BShkbUtils::SavedSyncClipGenData>(
	const SyncClipEntry*, UInt32, const BSFixedString&, BShkbUtils::SavedSyncClipGenData&) const;
}   // namespace f4m_14162b0b0

// @f4 0x14162b1b0
namespace f4m_14162b1b0 {
struct HashEntry_14162b1b0 {
    uint64_t key;                      
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    HashEntry_14162b1b0* next;         
};

struct HashTable_14162b1b0 {
    uint32_t unk00;                    
    uint32_t bucketCount;              
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry_14162b1b0* end;          
};

struct Value_14162b1b0 {
    uint32_t data[24];                 
};

bool FUN_14162b1b0(HashTable_14162b1b0* table, HashEntry_14162b1b0* buckets, uint32_t hash, uint64_t* key, Value_14162b1b0* out)
{
    HashEntry_14162b1b0* found = 0;
    if (buckets != 0) {
        HashEntry_14162b1b0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            uint64_t wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->data[0] = found->unk08;
        out->data[1] = found->unk0c;
        out->data[2] = found->unk10;
        out->data[3] = found->unk14;
        out->data[4] = found->unk18;
        out->data[5] = found->unk1c;
        out->data[6] = found->unk20;
        out->data[7] = found->unk24;
        out->data[8] = found->unk28;
        out->data[9] = found->unk2c;
        out->data[10] = found->unk30;
        out->data[11] = found->unk34;
        out->data[12] = found->unk38;
        out->data[13] = found->unk3c;
        out->data[14] = found->unk40;
        out->data[15] = found->unk44;
        out->data[16] = found->unk48;
        out->data[17] = found->unk4c;
        out->data[18] = found->unk50;
        out->data[19] = found->unk54;
        out->data[20] = found->unk58;
        out->data[21] = found->unk5c;
        out->data[22] = found->unk60;
        out->data[23] = found->unk64;
        out->data[24] = found->unk68;
        out->data[25] = found->unk6c;
    }
    return ok;
}
}   // namespace f4m_14162b1b0

// @f4 0x14162b2c0
namespace f4m_14162b2c0 {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.

struct ScatterEntry
{
    unsigned long long key;
    unsigned char value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool FUN_14162b2c0(ScatterTable* table, ScatterEntry* entries, unsigned int hash, const unsigned long long* key, unsigned char* out)
{
    ScatterEntry* entry = table->FindEntry(entries, hash, *key);
    bool found = entry != 0;
    if (found)
        *out = entry->value;
    return found;
}
}   // namespace f4m_14162b2c0

// @f4 0x14162b330
namespace f4m_14162b330 {
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed) throw();

struct Entry_14162b330
{
    uint64_t key;                     // 0x00
    int value;                        // 0x08
    uint32_t pad0c;
    Entry_14162b330* next;            // 0x10
};

struct Table_14162b330
{
    char pad00[0x4];
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry_14162b330* sentinel;        // 0x10
    uint64_t pad18;
    Entry_14162b330* entries;         // 0x20
};

inline Entry_14162b330* Find_14162b330(Table_14162b330* table, Entry_14162b330* entries, uint32_t hash, const uint64_t* key)
{
    Entry_14162b330* result = 0;
    if (entries)
    {
        Entry_14162b330* entry = &entries[hash & (table->capacity - 1)];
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

struct IndexData_14162b330
{
    char pad00[0x10];
    int* indices;                     // 0x10
    int count;                        // 0x18
    int pad1c;
    __m128* values;                   // 0x20
};

struct Data_14162b330
{
    char pad00[0x80];
    Table_14162b330 table;            // 0x80
};

IndexData_14162b330* FUN_1417043a0(void* source) throw();

struct Owner_14162b330
{
    char pad000[0x370];
    Data_14162b330* data;             // 0x370
    void* source;                     // 0x378

    bool FUN_14162b330(const uint64_t* key, __m128* out);
};

bool Owner_14162b330::FUN_14162b330(const uint64_t* key, __m128* out)
{
    IndexData_14162b330* indexData = FUN_1417043a0(source);
    if (indexData)
    {
        Table_14162b330* table = &data->table;
        uint32_t hash;
        FUN_141b10830(&hash, *key, 0);
        Entry_14162b330* found = Find_14162b330(table, table->entries, hash, key);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            *out = indexData->values[indexData->indices[index]];
            return true;
        }
    }
    return false;
}
}   // namespace f4m_14162b330

// @f4 0x14162b520
namespace f4m_14162b520 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b520
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<int>(const BSFixedString& arVarName, int& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index];
    return true;
}
}   // namespace f4m_14162b520

// @f4 0x14162b600
namespace f4m_14162b600 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b600
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<float>(const BSFixedString& arVarName, float& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    float real;
    memcpy(&real, &set->words[index], sizeof(real));
    arVal = real;
    return true;
}
}   // namespace f4m_14162b600

// @f4 0x14162b6e0
namespace f4m_14162b6e0 {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b6e0
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<bool>(const BSFixedString& arVarName, bool& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index] != 0;
    return true;
}
}   // namespace f4m_14162b6e0

// @f4 0x14162b7c0
namespace f4m_14162b7c0 {
// FUN_14162b7c0: empties a scatter table with 16-bit keys: every entry in use is handed (key and value) to the given
// function and marked free; when asked, the entry block goes back to the table's scrap allocator (FUN_141b14580,
// ScrapHeap::Deallocate per CommonLibF4 id 923307) and the table is left without entries and capacity (a table without
// entries just loses its capacity); the free count and the free index then take the capacity. The table is a private
// stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words.

class ScrapAllocator
{
public:
    void FUN_141b14580(void* block);   // ScrapHeap::Deallocate (src: CommonLibF4 id 923307)
};

class ScatterTable
{
public:
    struct Value
    {
        uint8_t unknown000[0x6];
    };

    struct Entry
    {
        uint16_t key;
        Value value;
        Entry* next;
    };

    typedef void (*Visit)(const uint16_t& key, const Value& value);

    void FUN_14162b7c0(Visit visit, bool freeMemory);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t unknown010[0x8];
    ScrapAllocator* allocator;
    Entry* entries;
};

void ScatterTable::FUN_14162b7c0(Visit visit, bool freeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                visit(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeMemory)
        {
            allocator->FUN_141b14580(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace f4m_14162b7c0

// @f4 0x14162b860
namespace f4m_14162b860 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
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

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_14162b860(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14162b860

// @f4 0x14162b900
namespace f4m_14162b900 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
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

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_14162b900(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14162b900

// @f4 0x14162b9a0
namespace f4m_14162b9a0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry_14162b9a0
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry_14162b9a0* next;       // 0x18
};

// src: reasoned name
struct HashMap_14162b9a0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_14162b9a0* buckets;    // 0x20
};

typedef void (*EntryCallback_14162b9a0)(MapEntry_14162b9a0* entry, BSFixedString* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_14162b9a0(HashMap_14162b9a0* map, EntryCallback_14162b9a0 callback, bool freeBuckets)
{
    MapEntry_14162b9a0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_14162b9a0

// @f4 0x14162ba60
namespace f4m_14162ba60 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_14162ba60 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* data;
    void* end;
};

struct Node_14162ba60 {
    uint8_t unk00[8];
    uint8_t unk08[0x88];
    void* unk90;
};

extern "C" void FUN_14162ba60(Cls_14162ba60* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node_14162ba60* node = static_cast<Node_14162ba60*>(self->end);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk90 != nullptr) {
                    callback(node, node->unk08);
                    node->unk90 = nullptr;
                    FUN_141b41e60(node);
                }
                node = reinterpret_cast<Node_14162ba60*>(reinterpret_cast<uint8_t*>(node) + 0x98);
            } while (count != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->data, self->end);
            self->count = 0;
            self->end = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t n = self->count;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_14162ba60

// @f4 0x14162bb10
namespace f4m_14162bb10 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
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

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_14162bb10(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_14162bb10

// @f4 0x14162bca0
namespace f4m_14162bca0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_14162bca0 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
    void* unk20;
};

extern "C" void FUN_14162bca0(Cls_14162bca0* self, void (*callback)(void*, void*), uint8_t flag)
{
    void* rsi = self->unk20;
    if (rsi != nullptr) {
        uint32_t ebp = self->count;
        if (ebp != 0) {
            uint8_t* rbx = static_cast<uint8_t*>(rsi) + 8;
            do {
                --ebp;
                if (*reinterpret_cast<void**>(rbx + 0x10) != nullptr) {
                    callback(rsi, rbx);
                    *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    FUN_141b41e60(rbx);
                    FUN_141b41e60(rsi);
                }
                rsi = static_cast<uint8_t*>(rsi) + 0x20;
                rbx += 0x20;
            } while (ebp != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t eax = self->count;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace f4m_14162bca0

// @f4 0x14162bd60
namespace f4m_14162bd60 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_14162bd60 {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Node_14162bd60 {
    uint8_t unk00[0x8];
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" uint32_t FUN_14162bd60(Cls_14162bd60* self, void (*callback)(void*, void*), uint8_t flag)
{
    Node_14162bd60* node = static_cast<Node_14162bd60*>(self->unk20);
    if (node != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (node->unk20 != nullptr) {
                    callback(node, reinterpret_cast<uint8_t*>(node) + 8);
                    node->unk20 = nullptr;
                    FUN_141b41e60(node);
                }
                node = reinterpret_cast<Node_14162bd60*>(reinterpret_cast<uint8_t*>(node) + 0x28);
            } while (n != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace f4m_14162bd60

// @f4 0x14162be00
namespace f4m_14162be00 {
void FUN_141b41e60(void** string);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct MapEntry_14162be00
{
    void* key;                      // 0x00
    void* value;                    // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    MapEntry_14162be00* next;       // 0x28
};

// src: reasoned name
struct HashMap_14162be00
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_14162be00* buckets;    // 0x20
};

typedef void (*EntryCallback_14162be00)(MapEntry_14162be00* entry, void** value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_14162be00(HashMap_14162be00* map, EntryCallback_14162be00 callback, bool freeBuckets)
{
    MapEntry_14162be00* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    FUN_141b41e60(&entry->value);
                    FUN_141b41e60(&entry->key);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_14162be00

// @f4 0x14162bec0
namespace f4m_14162bec0 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void FUN_141b14580(void* heap, void* block) throw();

struct Element_14162bec0
{
    BSFixedString name;         // 0x00
    void* shared;               // 0x08
    char pad10[0x90];
    void* owner;                // 0xa0
};

typedef void (*Callback_14162bec0)(Element_14162bec0* element, void** shared);

struct Owner_14162bec0
{
    char pad00[4];
    uint32_t count;             // 0x04
    uint32_t used;              // 0x08
    uint32_t used2;             // 0x0c
    char pad10[8];
    void* heap;                 // 0x18
    Element_14162bec0* elements; // 0x20

    void FUN_14162bec0(Callback_14162bec0 callback, bool freeMemory);
};

void Owner_14162bec0::FUN_14162bec0(Callback_14162bec0 callback, bool freeMemory)
{
    Element_14162bec0* e = elements;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->owner)
                {
                    callback(e, &e->shared);
                    e->owner = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        if (freeMemory)
        {
            FUN_141b14580(heap, elements);
            count = 0;
            elements = 0;
        }
    }
    else
    {
        count = 0;
    }
    used = count;
    used2 = count;
}
}   // namespace f4m_14162bec0

// @f4 0x14162bf70
namespace f4m_14162bf70 {
struct BSFixedString {
    void* m_pData;
    ~BSFixedString();
};

struct SavedTweenerModifierData {
    unsigned char _pad[0x68];
};

struct ScatterEntry {
    BSFixedString            key;     // +0x00
    SavedTweenerModifierData value;   // +0x08
    unsigned long long       hash;    // +0x70
};                                    // 0x78

struct ScrapHeap {
    void Deallocate(void* p);
};

struct ScatterTable {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned int  num;        // +0x08
    unsigned int  occupied;   // +0x0c
    unsigned char _pad1[8];   // +0x10
    ScrapHeap*    heap;       // +0x18
    ScatterEntry* pTable;     // +0x20

    void KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory);
};

// src: PC_PDB_2019 0x14162bf70
void ScatterTable::KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory)
{
    ScatterEntry* p = this->pTable;
    if (p)
    {
        unsigned int n = this->count;
        while (n--)
        {
            if (p->hash)
            {
                aFunctor(p->key, p->value);
                p->hash = 0;
                p->key.~BSFixedString();
            }
            ++p;
        }
        if (abFreeMemory)
        {
            this->heap->Deallocate(this->pTable);
            this->count = 0;
            this->pTable = 0;
        }
    }
    else
    {
        this->count = 0;
    }
    unsigned int c = this->count;
    this->num = c;
    this->occupied = c;
}
}   // namespace f4m_14162bf70
