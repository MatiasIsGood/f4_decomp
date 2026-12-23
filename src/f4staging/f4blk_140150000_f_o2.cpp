// src/f4staging/f4blk_140150000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x14015f000
namespace f4m_14015f000 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b0f2e0(void* block, bool aligned);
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

// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    TESLeveledListTESGlobalEntry* FUN_14015f000(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
TESLeveledListTESGlobalEntry* TESLeveledListTESGlobalEntry::FUN_14015f000(uint32_t flags)
{
    next = nullptr;
    if (flags & 1) {
        GetMemoryManager().FUN_141b0f2e0(this, false);
    }
    return this;
}
}   // namespace f4m_14015f000

// @f4 0x14015f050
namespace f4m_14015f050 {
// ExtraOcclusionPlaneRefData constructor. // src: RTTI (owner in pack.json)

extern "C" {
    extern char DAT_142c59d48[];
    extern char DAT_142c4bf38[];
    extern int DAT_1438cce00;
    extern char DAT_1438cc980[];
    void FUN_14015b690(void*);
    void FUN_141b0f450(void*, void*);
    void FUN_141b0f2e0(void*, void*, void*);
}

struct FUN_14015f050 {
    void* vptr;

    FUN_14015f050(int flag);
};

FUN_14015f050::FUN_14015f050(int flag)
{
    vptr = DAT_142c59d48;
    FUN_14015b690(this);
    vptr = DAT_142c4bf38;
    if (flag & 1) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
}
}   // namespace f4m_14015f050

// @f4 0x14015f0c0
namespace f4m_14015f0c0 {
class ScrapHeap;

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const uint8_t& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t UcharArrayScrap::Add(const uint8_t& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint8_t));
    if (index != (uint32_t)-1) {
        new (&static_cast<uint8_t*>(data)[index]) uint8_t(item);
    }
    return index;
}
}   // namespace f4m_14015f0c0

// @f4 0x14015f120
namespace f4m_14015f120 {
// BSTTuple<BGSKeyword*,uint>
struct BSTTupleBGSKeywordUint {
    BSTTupleBGSKeywordUint(const BSTTupleBGSKeywordUint& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint32_t value1;
};
class ScrapHeap;

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add(const BSTTupleBGSKeywordUint& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t BSTTupleBGSKeywordUintArrayScrap::Add(const BSTTupleBGSKeywordUint& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTTupleBGSKeywordUint*>(data)[index]) BSTTupleBGSKeywordUint(item);
    }
    return index;
}
}   // namespace f4m_14015f120

// @f4 0x14015f190
namespace f4m_14015f190 {
// Appends a copy of a_value to a scrap-heap array of 0x58-byte elements; returns the new element's index, or -1 when
// the array could not grow.

struct ArrayElement58
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
};

struct ScrapElementArray
{
	void FUN_14015e180(uint32_t a_index, uint32_t a_count, const ArrayElement58& a_value);
	uint32_t FUN_14015f190(const ArrayElement58& a_value);

	BSScrapArrayAllocator allocator;  // 00
	BSTArrayBase base;                // 18
};

uint32_t ScrapElementArray::FUN_14015f190(const ArrayElement58& a_value)
{
	BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
	uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(ArrayElement58));
	if (index != (uint32_t)-1)
		FUN_14015e180(index, 1, a_value);
	return index;
}
}   // namespace f4m_14015f190

// @f4 0x14015f200
namespace f4m_14015f200 {
struct Uchar;  // uchar
class ScrapHeap;

// BSTArray<uchar, BSScrapArrayAllocator>
struct UcharArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UcharArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 1  /* sizeof(uchar) */);
}
}   // namespace f4m_14015f200

// @f4 0x14015f240
namespace f4m_14015f240 {
class BGSKeyword;
class ScrapHeap;

// BSTTuple<BGSKeyword*, uint>
struct BSTTupleBGSKeywordUint {
    BGSKeyword* first;   // 0x00
    uint32_t second;     // 0x08
};

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
};

// Makes room for one more item at the end, growing the block when needed;
// returns its index, or -1.
uint32_t FUN_14015f240(BSTTupleBGSKeywordUintArrayScrap* array)
{
    uint32_t currentCapacity = array->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    return array->AddUninitialized(allocator, currentCapacity, sizeof(BSTTupleBGSKeywordUint));
}
}   // namespace f4m_14015f240

// @f4 0x14015f280
namespace f4m_14015f280 {
struct CALCED_OBJECT;  // CALCED_OBJECT
class ScrapHeap;

// BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>
struct CALCED_OBJECTArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t CALCED_OBJECTArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 88  /* sizeof(CALCED_OBJECT) */);
}
}   // namespace f4m_14015f280

// @f4 0x14015f2c0
namespace f4m_14015f2c0 {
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

// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESLeveledList*, TESGlobal*>>
struct TESLeveledListTESGlobalEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_14015f2c0(uint32_t count);
};

// Allocates the entry block for count entries.
void* TESLeveledListTESGlobalEntryAllocator::FUN_14015f2c0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(TESLeveledListTESGlobalEntry), 0, false);
}
}   // namespace f4m_14015f2c0

// @f4 0x14015f310
namespace f4m_14015f310 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_14015f310(bool enable);
};

void NiCamera::FUN_14015f310(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_14015f310

// @f4 0x14015f370
namespace f4m_14015f370 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14015f370(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14015f370

// @f4 0x14015f3e0
namespace f4m_14015f3e0 {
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

    TableEntry* FUN_14015f3e0(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_14015f3e0(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_14015f3e0

// @f4 0x14015f440
namespace f4m_14015f440 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14015f440
{
    uint64_t key;
    uint64_t value;
    HashEntry_14015f440* next;
};

struct HashMap_14015f440
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14015f440* sentinel;
    uint64_t unk18;
    HashEntry_14015f440* entries;
};

bool FUN_14015f440(HashMap_14015f440* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14015f440* found = nullptr;
    if (map->entries) {
        HashEntry_14015f440* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_14015f440

// @f4 0x14015f4f0
namespace f4m_14015f4f0 {
int FUN_14015f4f0()
{
    return 0;
}
}   // namespace f4m_14015f4f0

// @f4 0x14015f500
namespace f4m_14015f500 {
// BSTScatterTableEntry<TESLeveledList*, TESGlobal*>: one slot of the hash table.
struct TESLeveledListTESGlobalEntry {
    void* key;
    void* value;
    TESLeveledListTESGlobalEntry* next;
};

// BSTScatterTableKernel for keys TESLeveledList* and values TESGlobal*: the counts of a hash table.
struct TESLeveledListTESGlobalEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    TESLeveledListTESGlobalEntry* FUN_14015f500(TESLeveledListTESGlobalEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
TESLeveledListTESGlobalEntry* TESLeveledListTESGlobalEntryKernel::FUN_14015f500(TESLeveledListTESGlobalEntry* entries)
{
    TESLeveledListTESGlobalEntry* entry = nullptr;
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
}   // namespace f4m_14015f500

// @f4 0x14015f560
namespace f4m_14015f560 {
// TESLeveledList virtual slot 10 (src: RTTI): a stub that always reports zero.
int FUN_14015f560()
{
    return 0;
}
}   // namespace f4m_14015f560

// @f4 0x14015f570
namespace f4m_14015f570 {
// Hashes one 64-bit value and stores the result through the first pointer.
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t FUN_14015f570(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14015f570

// @f4 0x14015f5e0
namespace f4m_14015f5e0 {
struct DispatchView14015f5e0 { const void* dispatch; void* receiver; };
extern const char DAT_142c49db8[];
void FUN_141b10d50(void* storage, const DispatchView14015f5e0* view, uint32_t index, uint32_t width);

void FUN_14015f5e0(void* self, uint32_t index)
{
    DispatchView14015f5e0 view = { DAT_142c49db8, self };
    FUN_141b10d50(static_cast<unsigned char*>(self) + 0x18, &view, index, 0x10);
}
}   // namespace f4m_14015f5e0

// @f4 0x14015f640
namespace f4m_14015f640 {
void FUN_14015f640()
{
}
}   // namespace f4m_14015f640

// @f4 0x14015f650
namespace f4m_14015f650 {
struct FUN_14015f650_Item
{
    uint8_t unk00[0x60];
    void*    value; // 0x60
};

// Reasoned: the item's value, or this object's default (0x1f8) without an item.
struct FUN_14015f650_Owner
{
    void* FUN_14015f650(const FUN_14015f650_Item* item) const;

    uint8_t unk000[0x1f8];
    void*    defaultValue; // 0x1f8
};

void* FUN_14015f650_Owner::FUN_14015f650(const FUN_14015f650_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}
}   // namespace f4m_14015f650

// @f4 0x14015f670
namespace f4m_14015f670 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_14015f670 {
    uint8_t unknown0[16];
    int value;
};

// Reads the value through argument 1.
int FUN_14015f670(Owner_14015f670* p) { return p->value; }
}   // namespace f4m_14015f670

// @f4 0x14015f680
namespace f4m_14015f680 {
// Returns the object itself.
void* FUN_14015f680(void* self) { return self; }
}   // namespace f4m_14015f680

// @f4 0x14015f690
namespace f4m_14015f690 {
// Returns the object itself.
void* FUN_14015f690(void* self) { return self; }
}   // namespace f4m_14015f690

// @f4 0x14015f6a0
namespace f4m_14015f6a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* FUN_14015f6a0(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_14015f6a0

// @f4 0x14015f6b0
namespace f4m_14015f6b0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
    uint8_t unk29;
};

unsigned int FUN_14015f6b0(UnkObject* self) {
    return self->unk29;
}
}   // namespace f4m_14015f6b0

// @f4 0x14015f6c0
namespace f4m_14015f6c0 {
// Largest value this record's byte-sized field can hold.
uint32_t FUN_14015f6c0()
{
    return 0xff;
}
}   // namespace f4m_14015f6c0

// @f4 0x14015f6d0
namespace f4m_14015f6d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

unsigned int FUN_14015f6d0(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_14015f6d0

// @f4 0x14015f6e0
namespace f4m_14015f6e0 {
// src: reasoned name

extern unsigned char DAT_1436d7a48[];

void* FUN_14015f6e0()
{
    return DAT_1436d7a48;
}
}   // namespace f4m_14015f6e0

// @f4 0x14015f6f0
namespace f4m_14015f6f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14015f6f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015f6f0

// @f4 0x14015f700
namespace f4m_14015f700 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14015f700(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14015f700

// @f4 0x14015f710
namespace f4m_14015f710 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct RecordChunkMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag> RecordChunkScatterTable;

// src: reasoned
extern "C" void FUN_14015f990(
    RecordChunkScatterTable* table,
    RecordChunkScatterTable::Entry* entries,
    uint32_t hash,
    RecordChunkScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, RecordChunkMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_14015f990(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14015f710

// @f4 0x14015f820
namespace f4m_14015f820 {
struct UnkTable_14015f820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14015f820
{
    uint64_t unk00;
    UnkTable_14015f820 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14015e050(UnkTable_14015f820* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14015f820(UnkOwner_14015f820* owner, uint64_t* key)
{
    UnkTable_14015f820* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14015e050(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14015f820

// @f4 0x14015f870
namespace f4m_14015f870 {
uintptr_t FUN_14015e050(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14015f870(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14015e050(self, a, b, c, scratch);
}
}   // namespace f4m_14015f870

// @f4 0x14015f890
namespace f4m_14015f890 {
struct HashEntry
{
    uint64_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t minimumCapacity;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    HashEntry* endOfChain;
    void* allocator;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_14015e050(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, bool* removed);

bool FUN_14015f890(HashTable* table, const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    bool removed;
    return FUN_14015e050(table, table->entries, hash, key, &removed);
}
}   // namespace f4m_14015f890

// @f4 0x14015f8e0
namespace f4m_14015f8e0 {
void FUN_141b10fc0(BSTArrayBase* base) throw();

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    ~BSScrapArray() throw()
    {
        if (data)
        {
            Deallocate();
            base.size = 0;
        }
        FUN_141b10fc0(&base);
    }

    BSTArrayBase base;      // 0x18
};

class ContainerItemExtra
{
public:
    ~ContainerItemExtra() throw();
    char pad[0x20];
};

struct CALCED_ENTRY { char pad[8]; };

struct CALCED_OBJECT
{
    ~CALCED_OBJECT() throw() {}
    char pad00[0x18];
    ContainerItemExtra extra;               // 0x18
    BSScrapArray<CALCED_ENTRY> entries;     // 0x38
};

template <class T, class A>
class BSTArray : public A
{
public:
    void RemoveLast();

    BSTArrayBase base;      // 0x18
};

// src: PC_PDB_2019 0x14015f8e0
template <>
void BSTArray<CALCED_OBJECT, BSScrapArrayAllocator>::RemoveLast()
{
    CALCED_OBJECT* last = (CALCED_OBJECT*)data + (base.size - 1);
    last->~CALCED_OBJECT();
    --base.size;
}
}   // namespace f4m_14015f8e0

// @f4 0x14015f940
namespace f4m_14015f940 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_14015f940(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14015f940(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14015f940

// @f4 0x14015f990
namespace f4m_14015f990 {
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

extern HashEntry* FUN_14015f500(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14015f990(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14015f500(table, entries);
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
}   // namespace f4m_14015f990

// @f4 0x14015fae0
namespace f4m_14015fae0 {
struct HashMap_14015fae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14015e780(HashMap_14015fae0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14015f710(HashMap_14015fae0* map);

void FUN_14015fae0(HashMap_14015fae0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14015e780(map, map->entries, keyHash, key, value, &result))
        FUN_14015f710(map);
}
}   // namespace f4m_14015fae0

// @f4 0x14015fb70
namespace f4m_14015fb70 {
struct BSTTupleBGSKeywordUint;  // BSTTuple<BGSKeyword*,uint>
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BSTTuple<BGSKeyword*,uint>, BSScrapArrayAllocator>
struct BSTTupleBGSKeywordUintArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSTTupleBGSKeywordUintArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, 16  /* sizeof(BSTTuple<BGSKeyword*,uint>) */);
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14015fb70

// @f4 0x14015fd20
namespace f4m_14015fd20 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142c59fa8[];
void FUN_141b41ca0(void* apThis);
void FUN_14015fda0(Object* apThis);

Object* FUN_14015fd20(Object* apThis)
{
	apThis->pVtable = DAT_142c59fa8;
	FUN_141b41ca0(&apThis->k8);
	FUN_14015fda0(apThis);
	return apThis;
}
}   // namespace f4m_14015fd20

// @f4 0x14015fd60
namespace f4m_14015fd60 {
// src: RTTI - the two addresses this stores into the object's first word are, by the
// executable's own symbols, ??_7TESModel@@6B@ and ??_7BaseFormComponent@@6B@, and the function
// it calls in between is a slot of the first of those. So this is the part of a TESModel that
// belongs to TESModel: it runs while the object still answers as a TESModel, releases the
// string the class owns, and ends by leaving the object answering as its base. Its callers are
// the destructors of the forms that derive from it, which is why so many functions call it.
//
// The real name of this function is a destructor, and it cannot be spelled here: reproducing
// the mangled name of a virtual destructor needs a polymorphic class, and a polymorphic class
// owns its own vptr, so neither of the two vptr writes below could be written. It stays the
// placeholder with its provenance.

// A pooled string handle: one machine word, released through the shared five-byte destructor
// thunk. The type is not in include/ yet (Q5).
struct BSFixedString
{
    ~BSFixedString();

    const char* text; // +0x00
};

// A vtable, insofar as this function knows about one: it only ever stores the address of one.
struct Vftable
{
    const void* slot00; // +0x00
};

// src: RTTI (??_7TESModel@@6B@)
extern const Vftable DAT_142c59fa8;
// src: RTTI (??_7BaseFormComponent@@6B@)
extern const Vftable DAT_142c4bf38;

// What a TESModel gives up before the class is done with the object. Not in include/, and no
// name for it here (Q5).
struct TESModel
{
    const Vftable* vftable; // +0x00
    BSFixedString modelPath; // +0x08
};

extern void FUN_14015fe50(TESModel* model);

void FUN_14015fd60(TESModel* model)
{
    model->vftable = &DAT_142c59fa8;
    FUN_14015fe50(model);
    model->modelPath.~BSFixedString();
    model->vftable = &DAT_142c4bf38;
}
}   // namespace f4m_14015fd60

// @f4 0x14015fda0
namespace f4m_14015fda0 {
namespace BSResource
{
    struct ID;
}

void FUN_141b41d40(BSFixedString* a_string, const char* a_text);
BSFixedString* FUN_141b41ed0(BSFixedString* a_this, const BSFixedString* a_other);
void FUN_142b57d10();
int FUN_142936bcc(void (*a_function)());

struct Saved { unsigned int value; };

class BaseFormComponent
{
public:
    virtual void InitializeDataComponent();
};

class TESModel : public BaseFormComponent
{
public:
    virtual void InitializeDataComponent();

    BSFixedString cModel;
    BSResource::ID* pTexturesA;
    BSResource::ID* pMaterialsA;
    unsigned int* pAddonsA;
    unsigned char uiNumTextures;
    unsigned char uiNumTexturesSRGB;
    unsigned char uiNumAddons;
    unsigned char NumMaterials;
    unsigned char cFlags;
};

extern __declspec(thread) unsigned int DAT_146a8c9c0;
extern unsigned int DAT_1458d4178;
extern BSFixedString DAT_1458d4170;
extern const char DAT_142c4bb83[];

// src: PC_PDB_2019 0x14015fda0
void TESModel::InitializeDataComponent()
{
    Saved previous = { DAT_146a8c9c0 };
    DAT_146a8c9c0 = 0x62;

    unsigned int flags = DAT_1458d4178;
    if (!(flags & 1))
    {
        DAT_1458d4178 = flags | 1;
        FUN_141b41d40(&DAT_1458d4170, DAT_142c4bb83);
        FUN_142936bcc(FUN_142b57d10);
    }

    FUN_141b41ed0(&cModel, &DAT_1458d4170);
    pTexturesA = 0;
    pAddonsA = 0;
    pMaterialsA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    uiNumAddons = 0;
    NumMaterials = 0;
    cFlags = 0;
    DAT_146a8c9c0 = previous.value;
}
}   // namespace f4m_14015fda0

// @f4 0x14015fe50
namespace f4m_14015fe50 {
extern "C" uint32_t _tls_index;
// The allocation context of the current thread.  src: reasoned
extern __declspec(thread) int32_t DAT_146a8c9c0;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* initState);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// Sets the thread's allocation context until it is restored.  src: reasoned
struct MemoryContextScope {
    MemoryContextScope(int32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    int32_t saved;
};


class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESModel : public BaseFormComponent {
public:
    virtual void ClearDataComponent();

    void* cModel;
    void* pTexturesA;
    void* pMaterialsA;
    void* pAddonsA;
    uint8_t uiNumTextures;
    uint8_t uiNumTexturesSRGB;
    uint8_t uiNumAddons;
    uint8_t NumMaterials;
};

// src: PC_PDB_2019 0x14015fe50
void TESModel::ClearDataComponent()
{
    MemoryContextScope scope(0x62);
    void* a = pTexturesA;
    GetMemoryManager().Deallocate(a, false);
    void* b = pAddonsA;
    pTexturesA = 0;
    uiNumTextures = 0;
    uiNumTexturesSRGB = 0;
    GetMemoryManager().Deallocate(b, false);
    void* c = pMaterialsA;
    pAddonsA = 0;
    uiNumAddons = 0;
    GetMemoryManager().Deallocate(c, false);
    pMaterialsA = 0;
    NumMaterials = 0;
    scope.Restore();
}
}   // namespace f4m_14015fe50

// @f4 0x14015ff70
namespace f4m_14015ff70 {
// Base of every form component.  src: RTTI
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyComponent(BaseFormComponent* other);  // slot 6
};

// Form component naming a model file.  src: RTTI
class TESModel : public BaseFormComponent
{
public:
    virtual const char* GetModel();            // slot 7
    virtual void SetModel(const char* model);  // slot 8
};

// Model component of a weapon/armor addon.  src: RTTI
class TESModelRDT : public TESModel
{
public:
    void FUN_14015ff70(BaseFormComponent* other);
};

// CopyComponent: takes the model path from another model component.
void TESModelRDT::FUN_14015ff70(BaseFormComponent* other)
{
    TESModel* model = dynamic_cast<TESModel*>(other);
    if (model)
        SetModel(model->GetModel());
}
}   // namespace f4m_14015ff70

// @f4 0x14015ffd0
namespace f4m_14015ffd0 {
uint64_t FUN_1401317f0(uint64_t, uint64_t, uint32_t);

uint32_t FUN_14015ffd0(uint64_t arg1, uint64_t arg2)
{
    uint8_t outputValue1;
    FUN_1401317f0(arg2, reinterpret_cast<uintptr_t>(&outputValue1), 1);
    const uint8_t value2 = outputValue1;
    *reinterpret_cast<uint8_t*>(arg1 + 0x2c) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    return static_cast<uint32_t>(value2);
}
}   // namespace f4m_14015ffd0
