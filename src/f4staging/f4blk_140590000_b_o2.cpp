// src/f4staging/f4blk_140590000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x14059b000
namespace f4m_14059b000 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_14059b000(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14059b000

// @f4 0x14059b0a0
namespace f4m_14059b0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14059b0a0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14059b0a0

// @f4 0x14059b0e0
namespace f4m_14059b0e0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14059b0e0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14059b0e0

// @f4 0x14059b180
namespace f4m_14059b180 {
// Does nothing (an empty override or callback).
void FUN_14059b180()
{
}
}   // namespace f4m_14059b180

// @f4 0x14059b190
namespace f4m_14059b190 {
// Reasoned: true while bit 21 of the flags at 0x10 is clear.
struct FUN_14059b190_Object
{
    bool FUN_14059b190() const;
    bool IsFlag21() const { return (bool)flag21; }

    uint8_t  unk00[0x10];
    uint32_t unkLow : 21; // 0x10
    uint32_t flag21 : 1;
    uint32_t unkHigh : 10;
};

bool FUN_14059b190_Object::FUN_14059b190() const
{
    return IsFlag21() ? false : true;
}
}   // namespace f4m_14059b190

// @f4 0x14059b1a0
namespace f4m_14059b1a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* FUN_14059b1a0(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14059b1a0

// @f4 0x14059b1b0
namespace f4m_14059b1b0 {
struct Record_14059b1b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14059b1b0(const Record_14059b1b0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 22);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1b0

// @f4 0x14059b1c0
namespace f4m_14059b1c0 {
struct Record_14059b1c0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14059b1c0(const Record_14059b1c0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 17);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1c0

// @f4 0x14059b1d0
namespace f4m_14059b1d0 {
struct Record_14059b1d0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14059b1d0(const Record_14059b1d0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 12);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1d0

// @f4 0x14059b1e0
namespace f4m_14059b1e0 {
struct Record_14059b1e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14059b1e0(const Record_14059b1e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 20);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1e0

// @f4 0x14059b1f0
namespace f4m_14059b1f0 {
// src: reasoned name - the object whose level field this accessor returns.
class LevelHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float unk28;
};

float FUN_14059b1f0(LevelHolder* object)
{
    return object->unk28;
}
}   // namespace f4m_14059b1f0

// @f4 0x14059b200
namespace f4m_14059b200 {
// The object whose value this accessor exposes; only the fields before the
// returned one are named here.
struct UnkLevelHolder_14059b200
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint64_t unk20;    // 20
    uint32_t unk28;    // 28
    float unk2C;       // 2C
};

float FUN_14059b200(UnkLevelHolder_14059b200* self)
{
    return self->unk2C;
}
}   // namespace f4m_14059b200

// @f4 0x14059b210
namespace f4m_14059b210 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

void* FUN_14059b210(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_14059b210

// @f4 0x14059b220
namespace f4m_14059b220 {
struct Record_14059b220
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char FUN_14059b220(const Record_14059b220* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 14);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b220

// @f4 0x14059b230
namespace f4m_14059b230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* FUN_14059b230(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14059b230

// @f4 0x14059b240
namespace f4m_14059b240 {
extern void* DAT_1437149e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437149e0.
void* FUN_14059b240()
{
    return &DAT_1437149e0;
}
}   // namespace f4m_14059b240

// @f4 0x14059b250
namespace f4m_14059b250 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t FUN_14059b250(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_14059b250

// @f4 0x14059b260
namespace f4m_14059b260 {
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
struct ActorInventoryMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag> ActorInventoryScatterTable;

// src: reasoned
extern "C" void FUN_14059b390(
    ActorInventoryScatterTable* table,
    ActorInventoryScatterTable::Entry* entries,
    uint32_t hash,
    ActorInventoryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag>::Grow() {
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
                FUN_14059b390(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14059b260

// @f4 0x14059b390
namespace f4m_14059b390 {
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

extern HashEntry* FUN_14059b0e0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14059b390(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14059b0e0(table, entries);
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
}   // namespace f4m_14059b390

// @f4 0x14059b4e0
namespace f4m_14059b4e0 {
struct HashMap_14059b4e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14059ab10(HashMap_14059b4e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14059b260(HashMap_14059b4e0* map);

void FUN_14059b4e0(HashMap_14059b4e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14059ab10(map, map->entries, keyHash, key, value, &result))
        FUN_14059b260(map);
}
}   // namespace f4m_14059b4e0

// @f4 0x14059b580
namespace f4m_14059b580 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSSceneActionDialogue;

// src: PC_PDB_2019 (layout from the code)
struct FOVDATA
{
    float fFOV;                 // 00
    float fChangeRate;          // 04
};

typedef BSTScatterTableTraits<BGSSceneActionDialogue*, FOVDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue*, FOVDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FOVDataTraits;

extern BSTScatterTable<FOVDataTraits> DAT_143714980;        // dialogue action -> camera FOV data

// src: PC_PDB_2019
class BGSSceneActionDialogue
{
public:
    void SetFOVChangeRate(float afChange);
};

// src: PC_PDB_2019 0x14059b580
void BGSSceneActionDialogue::SetFOVChangeRate(float afChange)
{
    FOVDATA fovdata;
    if (DAT_143714980.GetAt(this, fovdata) && fovdata.fFOV > 0.0f) {
        fovdata.fChangeRate = afChange;
        DAT_143714980.SetAt(this, fovdata);
    }
}
}   // namespace f4m_14059b580

// @f4 0x14059b9a0
namespace f4m_14059b9a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14059b9a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059b9a0

// @f4 0x14059b9f0
namespace f4m_14059b9f0 {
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

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_14059b9f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059b9f0

// @f4 0x14059bb30
namespace f4m_14059bb30 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;         // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                          // looks a form up by its form ID

class TESPackage : public TESForm
{
public:
    int32_t FUN_140718fa0();                                      // package type
};

class BGSScene : public TESForm
{
};

// stand-in: BSTArray<TESPackage*> (the template is not in include/ yet)
class PackageArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    TESPackage** data_() const { return static_cast<TESPackage**>(data); }

    void RemoveAt(uint32_t index)
    {
        if (size == 1) {
            if (data)
                size = 0;
        } else {
            MoveItems(data, index, index + 1, size - index - 1, sizeof(TESPackage*));
            --size;
        }
    }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void FUN_140597710(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionPackage)
class BGSSceneActionPackage : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint64_t unk20;                 // 20
    PackageArray m_packages;        // 28
};

// src: RTTI (vtable slot 2 of BGSSceneActionPackage)
void BGSSceneActionPackage::InitItem(BGSScene* scene)
{
    FUN_140597710(scene);
    for (uint32_t i = 0; i < m_packages.size; ++i) {
        uint32_t formID = (uint32_t)(uintptr_t)m_packages.data_()[i];
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        if (formID) {
            TESForm* form = FUN_140152c90(formID);
            if (form && form->m_formType == 0x52 && ((TESPackage*)form)->FUN_140718fa0() != 4)
                m_packages.data_()[i] = (TESPackage*)form;
            else
                formID = 0;
        }
        if (!formID) {
            m_packages.RemoveAt(i);
            --i;
        }
    }
}
}   // namespace f4m_14059bb30

// @f4 0x14059bc40
namespace f4m_14059bc40 {
// src: RTTI .?AVBGSSceneActionPackage@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneActionPackage {
public:
    virtual uint32_t FUN_14059bc40();  // vtable slot 8
};

// Returns the constant 1 for this class.
uint32_t BGSSceneActionPackage::FUN_14059bc40()
{
    return 1;
}
}   // namespace f4m_14059bc40

// @f4 0x14059bf50
namespace f4m_14059bf50 {
class DispatchInterface14059bf50_c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t FUN_14059bf50(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14059bf50_c*>(arg1)->Invoke();
    if (static_cast<uint8_t>(callResult1) != 0) {
        return callResult1;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x14) = (*reinterpret_cast<const uint8_t*>(arg1 + 0x14) | 2);
    return callResult1;
}
}   // namespace f4m_14059bf50
