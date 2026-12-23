// src/f4staging/f4blk_140160000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <new>

// @f4 0x14016b150
namespace f4m_14016b150 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

class TESObjectREFR;
class BGSAction;

class BGSActionData
{
public:
    virtual ~BGSActionData();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BGSActionData* CreateCopy() const;

    TESObjectREFR* pSource;
    TESObjectREFR* pTarget;
    BGSAction* pAction;
    uint32_t eInputType;
    BSFixedString strAnimEvent;
    BSFixedString strTargetEvent;
};

struct ActionMapEntry
{
    BSFixedString key;
    BGSActionData* value;
    ActionMapEntry* next;
};

struct NoOpPreviousValueFunctor
{
};

struct ActionMapKernel
{
    bool FUN_14016b700(ActionMapEntry* apEntries, unsigned int auiHash, const BSFixedString& arKey, BGSActionData* const& arValue, NoOpPreviousValueFunctor& arFunctor);
    void FUN_14016bbe0();
    void Insert(const BSFixedString& arKey, BGSActionData* const& arValue)
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<unsigned __int64>(arKey.pData), 0);
        unsigned int hash = crc;
        NoOpPreviousValueFunctor functor;
        while (!FUN_14016b700(pEntries, hash, arKey, arValue, functor))
            FUN_14016bbe0();
    }

    uint32_t unk00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiGood;
    ActionMapEntry* pSentinel;
    uint64_t uiAllocator;
    ActionMapEntry* pEntries;
};

struct ActionMap
{
    uint64_t unk00;
    ActionMapKernel kernel;
    void Insert(const BSFixedString& arKey, BGSActionData* const& arValue)
    {
        kernel.Insert(arKey, arValue);
    }
};

class BGSAnimationSequencer
{
public:
    uint32_t uiNumSequences;
    ActionMap ActionsM;

private:
    void AddSequence(const BGSActionData& arData);
};

// src: PC_PDB_2019 0x14016b150
void BGSAnimationSequencer::AddSequence(const BGSActionData& arData)
{
    BGSActionData* pCopy = arData.CreateCopy();
    ActionsM.Insert(arData.strAnimEvent, pCopy);
    ++uiNumSequences;
}
}   // namespace f4m_14016b150

// @f4 0x14016b200
namespace f4m_14016b200 {
class BSFixedString;
const char* FUN_141b41fe0(const BSFixedString* name);

// src: compares the first three characters to the literal "NA_" without case sensitivity.
bool HasNAPrefix(const BSFixedString* name)
{
    return _strnicmp(FUN_141b41fe0(name), "NA_", 3) == 0;
}
}   // namespace f4m_14016b200

// @f4 0x14016b230
namespace f4m_14016b230 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aCRC, unsigned __int64 aValue, unsigned int aSeed);
}

class BSFixedString
{
public:
    const void* pData;
};

class ActionOutput
{
public:
    void ClearAnimEvent();
};

class BGSActionData
{
public:
    char pad00[0x28];
    ActionOutput Output;    // 0x28 (ActionOutput base)
};

struct ActionsEntry_14016b230;

// BSTScatterTableKernel<...>::AlwaysMatchExtractValueFunctor
struct AlwaysMatchExtractValueFunctor_14016b230
{
    BGSActionData** pValue;
};

struct ActionsTable_14016b230;

// BSTScatterTableKernel<...>::ConditionalRemoveAt<AlwaysMatchExtractValueFunctor>
bool FUN_14016b520(ActionsTable_14016b230* apThis, ActionsEntry_14016b230* apEntries, unsigned int auiHash,
                   const BSFixedString& aKey, AlwaysMatchExtractValueFunctor_14016b230& arFunctor);

// BSTHashMap<BSFixedString, BGSActionData*> scatter table
struct ActionsTable_14016b230
{
    bool Remove(const BSFixedString& aKey, BGSActionData*& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)aKey.pData, 0);
        AlwaysMatchExtractValueFunctor_14016b230 functor = { &arValue };
        return FUN_14016b520(this, pEntries, uiHash, aKey, functor);
    }

    uint32_t uiPad00;
    uint32_t uiCapacity;            // 0x04
    uint32_t uiFree;                // 0x08
    uint32_t uiLastFree;            // 0x0c
    ActionsEntry_14016b230* pEOL;   // 0x10
    void* pAllocator;               // 0x18
    ActionsEntry_14016b230* pEntries;   // 0x20
};

class BGSAnimationSequencer
{
public:
    BGSActionData* RemoveSequence(const BSFixedString& arEvent);

    unsigned int uiNumSequences;    // 0x00
    char pad04[0x10 - 0x04];
    ActionsTable_14016b230 ActionsM;   // 0x08 BSTHashMap (table at 0x10)
};

// src: PC_PDB_2019 0x14016b230
BGSActionData* BGSAnimationSequencer::RemoveSequence(const BSFixedString& arEvent)
{
    BGSActionData* pdata = 0;
    if (uiNumSequences)
    {
        ActionsM.Remove(arEvent, pdata);
        if (pdata)
        {
            pdata->Output.ClearAnimEvent();
            --uiNumSequences;
        }
    }
    return pdata;
}
}   // namespace f4m_14016b230

// @f4 0x14016b2d0
namespace f4m_14016b2d0 {
extern void* DAT_1438ccfd0;

void FUN_140006a20(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14016b2d0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006a20(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016b2d0

// @f4 0x14016b350
namespace f4m_14016b350 {
extern void* DAT_1438ccfd8;

void FUN_140006840(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_14016b350(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_140006840(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14016b350

// @f4 0x14016b3e0
namespace f4m_14016b3e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14016b3e0(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14016b3e0

// @f4 0x14016b430
namespace f4m_14016b430 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14016b430(ManagedObject* const& object)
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
}   // namespace f4m_14016b430

// @f4 0x14016b4b0
namespace f4m_14016b4b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_14016b4b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14016b4b0

// @f4 0x14016b4d0
namespace f4m_14016b4d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14016b4d0(void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14016b4d0

// @f4 0x14016b520
namespace f4m_14016b520 {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (dtor name)
class BSFixedString {
public:
    BSFixedString(const char* string);
    ~BSFixedString();
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

struct ScatterTableEntry14016b520
{
    BSFixedString key;
    uint64_t value;
    ScatterTableEntry14016b520* next;
};

struct ScatterTable14016b520
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14016b520* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks and destroys the entry)
bool ScatterTable_Remove_14016b520(ScatterTable14016b520* table, ScatterTableEntry14016b520* entries, uint32_t hash, const BSFixedString* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14016b520* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14016b520* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry14016b520* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        entry->key.~BSFixedString();
                    } else {
                        entry->next = 0;
                        entry->key.~BSFixedString();
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14016b520

// @f4 0x14016b630
namespace f4m_14016b630 {
struct MemoryManager;
struct FixedString
{
    const char* text;
};

struct StoredValue
{
    virtual void Delete(uint32_t flags);
};

struct Bucket
{
    FixedString key;
    StoredValue* value;
    Bucket* next;

    void Clear()
    {
        if (next)
        {
            if (value)
                value->Delete(1);
            next = 0;
            FUN_141b41e60(&key);
        }
    }

    static void FUN_141b41e60(FixedString* key);
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* sentinel;
    void* allocator;
    Bucket* buckets;
};

extern int32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

__forceinline void FreeBuckets(Bucket* buckets)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, buckets, false);
}

void FUN_14016b630(HashTable* table, void* allocator, bool releaseStorage)
{
    Bucket* bucket = table->buckets;
    if (bucket)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            bucket->Clear();
            ++bucket;
        }
        if (releaseStorage)
        {
            FreeBuckets(table->buckets);
            table->capacity = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeHint = table->capacity;
}
}   // namespace f4m_14016b630

// @f4 0x14016b700
namespace f4m_14016b700 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry_14016b700
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry_14016b700* m_next;     // 10

	ScatterEntry_14016b700(const BSFixedString& a_key, void* const& a_value, ScatterEntry_14016b700* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void FUN_141b10830(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void FUN_14016bab0(ScatterEntry_14016b700* a_entry, ScatterEntry_14016b700* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable_14016b700
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry_14016b700* m_eolPtr;   // 10

	ScatterEntry_14016b700* FUN_14016bb00(ScatterEntry_14016b700* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry_14016b700* Find(ScatterEntry_14016b700* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry_14016b700* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool FUN_14016b700(ScatterEntry_14016b700* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable_14016b700::FUN_14016b700(ScatterEntry_14016b700* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry_14016b700* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry_14016b700(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry_14016b700* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry_14016b700* freeEntry = FUN_14016bb00(a_entries);
				if (freeEntry) {
					unsigned int hash;
					FUN_141b10830(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry_14016b700* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						FUN_14016bab0(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry_14016b700* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry_14016b700), entry, sizeof(ScatterEntry_14016b700));
						prev->m_next = freeEntry;
						FUN_14016bab0(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace f4m_14016b700

// @f4 0x14016b870
namespace f4m_14016b870 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_14016bbe0(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_14016b700(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_14016b870(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14016b700(table, table->entries, keyHash, key, value, extra)) {
        FUN_14016bbe0(table);
    }
}
}   // namespace f4m_14016b870

// @f4 0x14016b900
namespace f4m_14016b900 {
void FUN_141b41d70(void*, void*, void*);

void* FUN_14016b900(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141b41d70(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace f4m_14016b900

// @f4 0x14016b930
namespace f4m_14016b930 {
extern "C" {
void FUN_141b41d70(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* FUN_14016b930(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::FUN_14016b930(uint64_t a, const void* s, const uint64_t& v) {
    FUN_141b41d70(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace f4m_14016b930

// @f4 0x14016b9c0
namespace f4m_14016b9c0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, BGSActionData*>: one slot of the hash table.
struct BSFixedStringBGSActionDataEntry {
    void* key;
    void* value;
    BSFixedStringBGSActionDataEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSActionData*>>
struct BSFixedStringBGSActionDataEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14016b9c0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringBGSActionDataEntryAllocator::FUN_14016b9c0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringBGSActionDataEntry), 0, false);
}
}   // namespace f4m_14016b9c0

// @f4 0x14016ba10
namespace f4m_14016ba10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

extern int DAT_1458d4178;
extern unsigned char DAT_142c4bb83[];
extern unsigned char DAT_1458d4170[];
void* FUN_141b41d40(void*, void*);
void* FUN_141b41ed0(void*, void*);
void* FUN_142936bcc(void (*)());
void FUN_142b57d10();

void FUN_14016ba10(Object* apArg1)
{
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(apArg1, DAT_1458d4170);
    if ((DAT_1458d4178 & 1) == 0)
    {
        DAT_1458d4178 = DAT_1458d4178 | 1;
        FUN_141b41d40(DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }
    FUN_141b41ed0(&apArg1->m8, DAT_1458d4170);
}
}   // namespace f4m_14016ba10

// @f4 0x14016bab0
namespace f4m_14016bab0 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void FUN_141b41d70(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void FUN_14016bab0(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    FUN_141b41d70(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace f4m_14016bab0

// @f4 0x14016bb00
namespace f4m_14016bb00 {
// BSTScatterTableEntry<BSFixedString, BGSActionData*>: one slot of the hash table.
struct BSFixedStringBGSActionDataEntry {
    void* key;
    void* value;
    BSFixedStringBGSActionDataEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BGSActionData*: the counts of a hash table.
struct BSFixedStringBGSActionDataEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBGSActionDataEntry* FUN_14016bb00(BSFixedStringBGSActionDataEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBGSActionDataEntry* BSFixedStringBGSActionDataEntryKernel::FUN_14016bb00(BSFixedStringBGSActionDataEntry* entries)
{
    BSFixedStringBGSActionDataEntry* entry = nullptr;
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
}   // namespace f4m_14016bb00

// @f4 0x14016bbe0
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_14016bbe0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_14016be00(unsigned char* table, void* entries, uint32_t hash, const void* item);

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

void FUN_14016bbe0(unsigned char* table)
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
                FUN_14016be00(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14016bbe0
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x14016bcf0
namespace f4m_14016bcf0 {
// FUN_14016bcf0: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14016bcf0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14016b520(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_14016bcf0
{
	void*           vtbl;   // 00
	Table_14016bcf0 table;  // 08

	void FUN_14016bcf0(void* const& a_key, void* a_value);
};
void Owner_14016bcf0::FUN_14016bcf0(void* const& a_key, void* a_value)
{
	Table_14016bcf0* t = &table;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14016b520(t->entries, hash, a_key, value);
}
}   // namespace f4m_14016bcf0

// @f4 0x14016bd50
namespace f4m_14016bd50 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void FUN_14016b520(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void FUN_14016bd50(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    FUN_14016b520(a, b, c, d, &value);
}
}   // namespace f4m_14016bd50

// @f4 0x14016bd80
namespace f4m_14016bd80 {
struct FUN_14016bd80_Table {
    uint8_t base[0x20];
    void* entries;
};

struct FUN_14016bd80_Hash {
    uint32_t value;
};

void FUN_141b10830(FUN_14016bd80_Hash* result, uint64_t key, int seed);
void* FUN_14016b520(FUN_14016bd80_Table* table, void* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);

// Hashes the key and looks it up in the table's entry storage together with the supplied value.
void* FUN_14016bd80(FUN_14016bd80_Table* table, const uint64_t* key, uint64_t value)
{
    FUN_14016bd80_Hash hash;
    FUN_141b10830(&hash, *key, 0);
    uint64_t pending = value;
    return FUN_14016b520(table, table->entries, hash.value, key, &pending);
}
}   // namespace f4m_14016bd80

// @f4 0x14016be00
namespace f4m_14016be00 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_14016bb00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14016be00(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14016bb00(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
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
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14016be00

// @f4 0x14016bf50
namespace f4m_14016bf50 {
struct HashMap_14016bf50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14016b700(HashMap_14016bf50* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14016bbe0(HashMap_14016bf50* map);

void FUN_14016bf50(HashMap_14016bf50* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14016b700(map, map->entries, keyHash, key, value, &result))
        FUN_14016bbe0(map);
}
}   // namespace f4m_14016bf50
