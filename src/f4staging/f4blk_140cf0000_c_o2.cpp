// src/f4staging/f4blk_140cf0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140cfc000
namespace f4m_140cfc000 {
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

extern ScatterEntry* FUN_140cfa4e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140cfc000(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_140cfa4e0(table, entries);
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
}   // namespace f4m_140cfc000

// @f4 0x140cfc160
namespace f4m_140cfc160 {
// src: PC_PDB_2019 0x140cfc160

extern "C" void FUN_141b107a0(uint32_t& crc, uint32_t key, uint32_t seed);
extern "C" int FUN_140cf6410(void* self, void* table, uint32_t crc, const uint32_t& key, const uint32_t& value, void* functor);
extern "C" void FUN_140cfb730(void* self);

struct NoOpFunctor { };
struct Table { uint8_t pad[0x20]; void* entries; };

bool FUN_140cfc160(Table* self, const uint32_t& key, const uint32_t& value)
{
    uint32_t crcRaw;
    FUN_141b107a0(crcRaw, key, 0);
    uint32_t crc = crcRaw;
    NoOpFunctor functor;
    int result = FUN_140cf6410(self, self->entries, crc, key, value, &functor);
    while (result == 0) {
        FUN_140cfb730(self);
        result = FUN_140cf6410(self, self->entries, crc, key, value, &functor);
    }
    return result == 1;
}
}   // namespace f4m_140cfc160

// @f4 0x140cfc200
namespace f4m_140cfc200 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cfc200
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_140cf6000(HashMap_140cfc200* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_140cfb730(HashMap_140cfc200* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_140cfc200(HashMap_140cfc200* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_140cf6000(map, map->entries, hash, key, value, &existed))
    {
        FUN_140cfb730(map);
    }
}
}   // namespace f4m_140cfc200

// @f4 0x140cfc290
namespace f4m_140cfc290 {
struct HashMap_140cfc290
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140cf6170(HashMap_140cfc290* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140cfb840(HashMap_140cfc290* map);

void FUN_140cfc290(HashMap_140cfc290* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140cf6170(map, map->entries, keyHash, key, value, &result))
        FUN_140cfb840(map);
}
}   // namespace f4m_140cfc290

// @f4 0x140cfc320
namespace f4m_140cfc320 {
struct HashMap_140cfc320
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140cf62a0(HashMap_140cfc320* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140cfb950(HashMap_140cfc320* map);

void FUN_140cfc320(HashMap_140cfc320* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140cf62a0(map, map->entries, keyHash, key, value, &result))
        FUN_140cfb950(map);
}
}   // namespace f4m_140cfc320

// @f4 0x140cfc5d0
namespace f4m_140cfc5d0 {
extern "C" void* FUN_140cfabf0(void* ring);
extern "C" void FUN_141b41ed0(void* dst, void* src);
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_140cf9020(void* self, void* item);

struct Cls_140cfc5d0 {
    uint8_t unk00[0x680];
    uint8_t* unk680;
};

struct Item_140cfc5d0 {
    uint32_t unk00;
    uint8_t unk04[4];
    void* unk08;
    void* unk10;
    uint8_t unk18[8];
};

extern "C" bool FUN_140cfc5d0(Cls_140cfc5d0* self, Item_140cfc5d0* out)
{
    void* item;
    if (self->unk680 != nullptr) {
        item = FUN_140cfabf0(self->unk680 + 0x100);
    } else {
        item = nullptr;
    }
    bool result = item != nullptr;
    if (result) {
        Item_140cfc5d0* src = static_cast<Item_140cfc5d0*>(item);
        out->unk00 = src->unk00;
        out->unk08 = src->unk08;
        out->unk10 = src->unk10;
        FUN_141b41ed0(&out->unk18, &src->unk18);
        FUN_141b41e60(&src->unk18);
        FUN_140cf9020(self->unk680 + 0x380, item);
    }
    return result;
}
}   // namespace f4m_140cfc5d0

// @f4 0x140cfc680
namespace f4m_140cfc680 {
extern "C" void* FUN_140cfabf0(void* self);
extern "C" void FUN_141b41d70(void* self, const void* other);
extern "C" void FUN_140cf9020(void* self, void* item);

struct Cls_140cfc680 {
    uint8_t unk00[0x680];
    uint8_t* unk680;
};

struct Item_140cfc680 {
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
    uint8_t unk18[0x18];
};

extern "C" bool FUN_140cfc680(Cls_140cfc680* self, Item_140cfc680* src)
{
    void* rax = FUN_140cfabf0(self->unk680 + 0x380);
    bool dil = rax != nullptr;
    if (dil) {
        Item_140cfc680* rbx;
        if (rax != nullptr) {
            rbx = static_cast<Item_140cfc680*>(rax);
            rbx->unk00 = src->unk00;
            rbx->unk08 = src->unk08;
            rbx->unk10 = src->unk10;
            FUN_141b41d70(&rbx->unk18, &src->unk18);
        } else {
            rbx = nullptr;
        }
        FUN_140cf9020(self->unk680 + 0x100, rbx);
    }
    return dil;
}
}   // namespace f4m_140cfc680

// @f4 0x140cfc8e0
namespace f4m_140cfc8e0 {
extern "C" {
    void FUN_140cfc910(void* param);
    void FUN_140cfe260(void* param2);
}

void FUN_140cfc8e0(void* param) {
    FUN_140cfc910(param);
    FUN_140cfe260((uint8_t*)param + 8);
}
}   // namespace f4m_140cfc8e0

// @f4 0x140cfc910
namespace f4m_140cfc910 {
struct OwnedObject;

void FUN_141b10fc0(void*);
void FUN_141b11250(void*);
void FUN_141b0f2e0(uint64_t*, OwnedObject*, int);
void FUN_141b0f450(uint64_t*, int*);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

// The heap-allocated array owned by one slot of the owner below.
struct SlotArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct SlotEntry
{
    uint64_t unk00;
    SlotArray* array;
    int64_t unk10;
};

struct SlotOwner
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t count;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    SlotEntry* entries;
};

void FUN_140cfc910(OwnedObject* object)
{
    SlotOwner* owner = (SlotOwner*)object;
    SlotEntry* entry = owner->entries;
    if (entry != nullptr)
    {
        uint32_t remaining = owner->count;
        while (remaining--)
        {
            if (entry->unk10 != 0)
            {
                SlotArray* array = entry->array;
                if (array != nullptr)
                {
                    if (array->data != nullptr)
                    {
                        array->Deallocate();
                        array->size = 0;
                    }
                    FUN_141b10fc0(&array->size);
                    FUN_141b11250(array);
                    if (DAT_1438cce00 != 2)
                    {
                        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                    }
                    FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)array, 0);
                }
                entry->unk10 = 0;
            }
            ++entry;
        }
    }
    else
    {
        owner->count = 0;
    }
    owner->unk10 = owner->count;
    owner->unk14 = owner->count;
}
}   // namespace f4m_140cfc910

// @f4 0x140cfcb90
namespace f4m_140cfcb90 {
// BGSCellNumericIDArrayMap::RemoveReference
// src: PC_PDB_2019 0x140cfcb90
// src: New Vegas twin BGSCellNumericIDArrayMap::RemoveReference (fnv_decomp fallout/misc/saveload/bgssaveloadreferencesmap.cpp), CC0

namespace BSCRC32
{
	void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* GetData() { return static_cast<T*>(Allocator::data); }
	const T* GetData() const { return static_cast<const T*>(Allocator::data); }

	void Find(const T& item, uint32_t& uiResult) const
	{
		for (int i = 0; (uint32_t)i < size && uiResult == (uint32_t)-1; ++i)
			uiResult = (GetData()[i] == item) ? i : uiResult;
	}
	uint32_t GetIndex(const T& item) const
	{
		uint32_t uiIndex = (uint32_t)-1;
		Find(item, uiIndex);
		return uiIndex;
	}

	void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
	{
		uint32_t uiRemaining = size - auiIndex - auiCount;
		uint32_t uiMove = uiRemaining < auiCount ? uiRemaining : auiCount;
		MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
		size -= auiCount;
	}
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry
{
	Key key;
	Value value;
	BSTScatterTableEntry* pNext;
};

template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
	unsigned int GetHash(const Key& akKey) const
	{
		unsigned int uiHash;
		BSCRC32::GenerateCRC(uiHash, akKey, 0);
		return uiHash;
	}
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
	unsigned __int64 uiPad;
	Entry* pEntries;
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
	typedef Key KeyType;
	typedef Value ValueType;
	typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
	typedef HashPolicy HashPolicyType;
	typedef Allocator AllocatorType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
	typedef typename Traits::KeyType Key;
	typedef typename Traits::ValueType Value;
	typedef typename Traits::EntryType Entry;

	bool GetAt(const Key& akKey, Value& arValue) const
	{
		unsigned int uiHash = this->GetHash(akKey);
		const Entry* pFound = 0;
		if (kAllocator.pEntries)
		{
			const Entry* pEntry = &kAllocator.pEntries[uiHash & (uiCapacity - 1)];
			if (pEntry && pEntry->pNext)
			{
				do
				{
					if (pEntry->key == akKey)
					{
						pFound = pEntry;
						break;
					}
					pEntry = pEntry->pNext;
				} while (pEntry && pEntry != pSentinel);
			}
		}
		bool bFound = pFound != 0;
		if (bFound)
			arValue = pFound->value;
		return bFound;
	}

	unsigned int uiPad08;
	unsigned int uiCapacity;
	unsigned int uiFree;
	unsigned int uiGood;
	const Entry* pSentinel;
	typename Traits::AllocatorType kAllocator;
};

typedef BSTArray<unsigned int> NumericIDArray;
typedef BSTScatterTableEntry<unsigned int, NumericIDArray*, BSTScatterTableDefaultKVStorage> NumericIDArrayEntry;
typedef BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, NumericIDArray*, BSTScatterTableDefaultKVStorage,
	BSTScatterTableDefaultHashPolicy<unsigned int>, BSTScatterTableHeapAllocator<NumericIDArrayEntry>, 8> > NumericIDArrayKernel;

class BGSCellNumericIDArrayMap
{
public:
	void RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID);

	unsigned __int64 uiPad00;
	NumericIDArrayKernel kMap;   // 08
};

void BGSCellNumericIDArrayMap::RemoveReference(unsigned int aiCellID, unsigned int aiReferenceID)
{
	NumericIDArray* pnumericIDArray;
	if (kMap.GetAt(aiCellID, pnumericIDArray))
	{
		uint32_t iindex = pnumericIDArray->GetIndex(aiReferenceID);
		if (iindex != (uint32_t)-1)
			pnumericIDArray->RemoveFast(iindex);
	}
}
}   // namespace f4m_140cfcb90

// @f4 0x140cfcc90
namespace f4m_140cfcc90 {
// The end marks of the hash maps.  src: reasoned (.data)
extern uint32_t DAT_1436cdad4;
extern uint32_t DAT_143789f00;
extern uint32_t DAT_143789f04;

// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}

    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}

    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// The references a save knows, by form ID and by cell.  src: modding community (Buffout 4 PDB, name); layout src:
// reasoned
class BGSSaveLoadReferencesMap {
public:
    BGSSaveLoadReferencesMap();

    BSTHashMap<&DAT_1436cdad4> references;
    BSTHashMap<&DAT_143789f00> cellReferences;
    BSTHashMap<&DAT_143789f04> worldReferences;
    BSReadWriteLock lock;
};

// src: modding community (Buffout 4 PDB)
BGSSaveLoadReferencesMap::BGSSaveLoadReferencesMap()
{
}
}   // namespace f4m_140cfcc90

// @f4 0x140cfcd50
namespace f4m_140cfcd50 {
// addr: 0x140cfcd50
// src: PC_PDB_2019 0x140cfcd50
// src: public symbol name, PC_PDB_2019 0x140cfcd50

// NoOpFunctor
void FUN_1400362b0(const uint32_t& key, const uint32_t& value);
// scatter table destructor
void FUN_140cfe260(void* self);

struct ScatterTableBase_140cfcd50 {
    uint32_t hashState;    // 0x00
    uint32_t capacity;     // 0x04
    uint32_t freeCount;    // 0x08
    uint32_t freeOffset;   // 0x0c
    void* endOfChain;      // 0x10
    void* allocator;       // 0x18
    void* entries;         // 0x20
};

struct UIntToUIntMap_140cfcd50 {
    uint32_t hashPolicy;   // 0x00
    uint32_t hashSeed;     // 0x04
    ScatterTableBase_140cfcd50 table;  // 0x08

    struct Entry_140cfcd50 {
        uint32_t key;
        uint32_t value;
        void* link;
    };
};

struct CellReferenceTable_140cfcd50 {
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    void* endOfChain;
    void* allocator;
    void* entries;
};

struct BGSCellNumericIDArrayMap_140cfcd50 {
    uint32_t cellId;
    uint32_t referenceCount;
    CellReferenceTable_140cfcd50 table;  // 0x08

    // Clear
    void FUN_140cfc910();
};

struct WorldspaceCellMap_140cfcd50 {
    uint32_t hashPolicy;
    uint32_t hashSeed;
    ScatterTableBase_140cfcd50 table;  // 0x08

    struct Entry_140cfcd50 {
        uint32_t key;
        uint32_t pad04;
        BGSCellNumericIDArrayMap_140cfcd50* value;  // 0x08
        void* link;                       // 0x10
    };
};

class MemoryManager_140cfcd50 {
public:
    // Deallocate
    void FUN_141b0f2e0(void* p, bool aligned);

    friend void operator delete(void* p);

protected:
    // UpdateInitState
    static void FUN_141b0f450(char* pBuffer, unsigned int* pFence);
};

extern MemoryManager_140cfcd50 DAT_1438cc980;
extern unsigned int DAT_1438cce00;

inline void operator delete(void* p) {
    if (DAT_1438cce00 != 2)
        MemoryManager_140cfcd50::FUN_141b0f450((char*)&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.FUN_141b0f2e0(p, false);
}

class BGSSaveLoadReferencesMap_140cfcd50 {
public:
    // Clear
    void FUN_140cfcd50();

private:
    UIntToUIntMap_140cfcd50 MovedReferencesMap;                  // 0x00
    BGSCellNumericIDArrayMap_140cfcd50 InteriorReferencesMap;    // 0x30
    WorldspaceCellMap_140cfcd50 WorldspaceReferencesMap;         // 0x60
    BSSpinLock Lock;                                   // 0x90
};

// BGSSaveLoadReferencesMap::Clear
void BGSSaveLoadReferencesMap_140cfcd50::FUN_140cfcd50()
{
    ScatterTableBase_140cfcd50& mtable = MovedReferencesMap.table;
    if (mtable.entries) {
        uint32_t remaining = mtable.capacity;
        if (remaining) {
            UIntToUIntMap_140cfcd50::Entry_140cfcd50* entry = static_cast<UIntToUIntMap_140cfcd50::Entry_140cfcd50*>(mtable.entries);
            do {
                --remaining;
                if (entry->link) {
                    FUN_1400362b0(entry->key, entry->value);
                    entry->link = 0;
                }
                ++entry;
            } while (remaining);
        }
    }
    else {
        mtable.capacity = 0;
    }
    mtable.freeCount = mtable.capacity;
    mtable.freeOffset = mtable.capacity;

    InteriorReferencesMap.FUN_140cfc910();

    ScatterTableBase_140cfcd50& wtable = WorldspaceReferencesMap.table;
    if (wtable.entries) {
        uint32_t remaining = wtable.capacity;
        if (remaining) {
            WorldspaceCellMap_140cfcd50::Entry_140cfcd50* entry = static_cast<WorldspaceCellMap_140cfcd50::Entry_140cfcd50*>(wtable.entries);
            do {
                --remaining;
                if (entry->link) {
                    BGSCellNumericIDArrayMap_140cfcd50* cellMap = entry->value;
                    if (cellMap) {
                        cellMap->FUN_140cfc910();
                        FUN_140cfe260(&cellMap->table);
                        operator delete(cellMap);
                    }
                    entry->link = 0;
                }
                ++entry;
            } while (remaining);
        }
    }
    else {
        wtable.capacity = 0;
    }
    wtable.freeCount = wtable.capacity;
    wtable.freeOffset = wtable.capacity;
}
}   // namespace f4m_140cfcd50
