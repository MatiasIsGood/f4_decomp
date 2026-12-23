// src/f4staging/f4blk_140580000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x14058a000
namespace f4m_14058a000 {
struct ArrayObject
{
    int32_t unk0;   
    int32_t count;  
};

void FUN_14058a000(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace f4m_14058a000

// @f4 0x14058a020
namespace f4m_14058a020 {
struct Record_14058a020
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
};
unsigned int FUN_14058a020(const Record_14058a020* record)
{
    return record->unk40 & 0x1u;
}
}   // namespace f4m_14058a020

// @f4 0x14058a030
namespace f4m_14058a030 {
extern void* DAT_143714560;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143714560.
void* FUN_14058a030()
{
    return &DAT_143714560;
}
}   // namespace f4m_14058a030

// @f4 0x14058a040
namespace f4m_14058a040 {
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
struct RegionLocationHandleMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag> RegionLocationScatterTable;

// src: reasoned
extern "C" void FUN_14058a220(
    RegionLocationScatterTable* table,
    RegionLocationScatterTable::Entry* entries,
    uint32_t hash,
    RegionLocationScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, RegionLocationHandleMapTag>::Grow() {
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
                FUN_14058a220(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14058a040

// @f4 0x14058a150
namespace f4m_14058a150 {
struct UnkTable_14058a150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14058a150
{
    uint64_t unk00;
    UnkTable_14058a150 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1405894d0(UnkTable_14058a150* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14058a150(UnkOwner_14058a150* owner, uint64_t* key)
{
    UnkTable_14058a150* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1405894d0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14058a150

// @f4 0x14058a1a0
namespace f4m_14058a1a0 {
uintptr_t FUN_1405894d0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_14058a1a0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_1405894d0(self, a, b, c, scratch);
}
}   // namespace f4m_14058a1a0

// @f4 0x14058a1c0
namespace f4m_14058a1c0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1405894d0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14058a1c0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1405894d0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14058a1c0

// @f4 0x14058a220
namespace f4m_14058a220 {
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

extern HashEntry* FUN_140589f00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14058a220(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140589f00(table, entries);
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
}   // namespace f4m_14058a220

// @f4 0x14058a370
namespace f4m_14058a370 {
struct HashMap_14058a370
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140589680(HashMap_14058a370* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14058a040(HashMap_14058a370* map);

void FUN_14058a370(HashMap_14058a370* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140589680(map, map->entries, keyHash, key, value, &result))
        FUN_14058a040(map);
}
}   // namespace f4m_14058a370

// @f4 0x14058a4a0
namespace f4m_14058a4a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_14058a4a0(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14058a4a0

// @f4 0x14058a4f0
namespace f4m_14058a4f0 {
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

bool FUN_14058a4f0(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14058a4f0

// @f4 0x14058a540
namespace f4m_14058a540 {
struct Object;

struct Object
{
	unsigned short u0;
	unsigned short u2;
};

extern unsigned short DAT_142cbbbc0;

Object* FUN_14058a540(Object* apThis)
{
	apThis->u0 = (unsigned short)DAT_142cbbbc0;
	apThis->u2 = (unsigned short)DAT_142cbbbc0;
	return apThis;
}
}   // namespace f4m_14058a540

// @f4 0x14058a690
namespace f4m_14058a690 {
extern uint8_t DAT_142cb7118[];
extern uint8_t DAT_142cb7370[];
extern void FUN_140140ee0(uint64_t);
extern void FUN_140152030(uint64_t);
extern void FUN_14058c080(uint64_t);
extern void FUN_1405d6510(uint64_t, uint64_t);
extern void FUN_14072aa20(uint64_t);
extern void FUN_141b10fc0(uint64_t);
extern void FUN_141b111f0(uint64_t);
extern void FUN_141b11250(uint64_t);

void FUN_14058a690(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(DAT_142cb7118);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_142cb7370);
  if (argument1[0x15] != 0) {
    FUN_1405d6510((uint64_t)(argument1[0x15]), (uint64_t)(argument1));
  }
  FUN_14058c080((uint64_t)(argument1));
  FUN_14072aa20((uint64_t)(argument1 + 0x18));
  if (argument1[0x12] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0x12));
    *(uint32_t *)(argument1 + 0x14) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x14));
  FUN_141b11250((uint64_t)(argument1 + 0x12));
  if (argument1[0xf] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0xf));
    *(uint32_t *)(argument1 + 0x11) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0x11));
  FUN_141b11250((uint64_t)(argument1 + 0xf));
  if (argument1[0xc] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 0xc));
    *(uint32_t *)(argument1 + 0xe) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0xe));
  FUN_141b11250((uint64_t)(argument1 + 0xc));
  if (argument1[9] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 9));
    *(uint32_t *)(argument1 + 0xb) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 0xb));
  FUN_141b11250((uint64_t)(argument1 + 9));
  if (argument1[6] != 0) {
    FUN_141b111f0((uint64_t)(argument1 + 6));
    *(uint32_t *)(argument1 + 8) = 0;
  }
  FUN_141b10fc0((uint64_t)(argument1 + 8));
  FUN_141b11250((uint64_t)(argument1 + 6));
  FUN_140140ee0((uint64_t)(argument1 + 4));
  FUN_140152030((uint64_t)(argument1));
  return;
}
}   // namespace f4m_14058a690

// @f4 0x14058a7e0
namespace f4m_14058a7e0 {
class BGSKeywordForm;
class BGSScene;

// src: reasoned layout (8 bytes: the quest-stage table entries are 0x18 long); field names are guesses
struct SCENE_QUESTSTAGEDATA
{
    uint32_t uiQuestStage;
    uint32_t uiFlags;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* apEntries) const { MemoryManager::Instance().Deallocate(apEntries, false); }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy_type;
    typedef Allocator allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    // kept out of line in the game (called through a function reference)
    static void NoOpFunctor(const key_type& arKey, const value_type& arValue);

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    entry_type* pTerminator;
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
public:
    void Clear(bool abFreeMemory = true) { KillTable(BSTScatterTableKernel<Traits>::NoOpFunctor, abFreeMemory); }

private:
    // src: PC_PDB_2019 private template KillTable<F>(F&, bool) (kept copies e.g. 0x14016e430)
    template <class F>
    void KillTable(F& aFunctor, bool abFreeMemory)
    {
        typename Traits::entry_type* pEntry = pTable;
        if (pEntry) {
            unsigned int uiCount = this->uiSize;
            while (uiCount) {
                --uiCount;
                if (pEntry->pNext) {
                    aFunctor(pEntry->key, pEntry->value);
                    pEntry->pNext = 0;
                }
                ++pEntry;
            }
            if (abFreeMemory) {
                Traits::allocator_type::Deallocate(pTable);
                this->uiSize = 0;
                pTable = 0;
            }
        } else {
            this->uiSize = 0;
        }
        this->uiFree = this->uiSize;
        this->uiLastFree = this->uiSize;
    }

protected:
    typename Traits::entry_type* pTable;
};

template <class Key, class Value, class Table>
struct BSTHashMapTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef Table table_type;
};

template <class Traits>
class BSTHashMapBase : public Traits, public Traits::table_type
{
};

template <class Key, class Value>
struct BSTDefaultScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
          BSTScatterTableDefaultHashPolicy<Key>,
          BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> >
{
};

template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap : public BSTHashMapBase<BSTHashMapTraits<Key, Value, Table<Key, Value> > >
{
};

// BSTScatterTableKernel<...SCENE_QUESTSTAGEDATA...>::NoOpFunctor (0x140595bd0): its decorated name is not in the shared
// symbol map, so the quest-stage tables' Clear passes it under its address name
void FUN_140595bd0(const BGSScene* const& arKey, const SCENE_QUESTSTAGEDATA& arValue);

typedef BSTScatterTableTraits<const BGSScene*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const BGSScene*>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BGSScene*, SCENE_QUESTSTAGEDATA, BSTScatterTableDefaultKVStorage> >, 8>
    SceneQuestStageTraits;

template <>
inline void BSTScatterTableBase<SceneQuestStageTraits>::Clear(bool abFreeMemory)
{
    KillTable(FUN_140595bd0, abFreeMemory);
}

// the scene tables (static data of BGSScene.cpp; their names are not in the symbol map)
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> DAT_143714658;
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> DAT_143714688;
extern BSTHashMap<const BGSScene*, SCENE_QUESTSTAGEDATA> DAT_1437146b8;
extern BSTHashMap<const BGSScene*, BGSKeywordForm*> DAT_1437146e8;

class BGSScene
{
public:
    static void KillSDM();
};

// src: PC_PDB_2019 0x14058a7e0
void BGSScene::KillSDM()
{
    DAT_143714658.Clear();
    DAT_143714688.Clear();
    DAT_1437146b8.Clear();
    DAT_1437146e8.Clear();
}
}   // namespace f4m_14058a7e0

// @f4 0x14058aa30
namespace f4m_14058aa30 {
class BGSScenePhase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int Find(const T& value) const
    {
        unsigned int index = UINT32_MAX;
        for (unsigned int i = 0; i < this->size && index == UINT32_MAX; ++i) {
            if (static_cast<const T*>(this->data)[i] == value)
                index = i;
        }
        return index;
    }

    void PushBack(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(value);
    }
};

class BGSScene {
public:
    void AddActorAlias(unsigned int aiAliasID);

private:
    unsigned char formAndFlags[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
};

extern "C" unsigned int DAT_143714650; // src: PC_PDB_2019 uiActorProgressionFlagDefaults

// src: PC_PDB_2019 0x14058aa30
void BGSScene::AddActorAlias(unsigned int aiAliasID)
{
    if (aiAliasID != UINT32_MAX && ActorsA.Find(aiAliasID) == UINT32_MAX) {
        ActorsA.PushBack(aiAliasID);
        ActorFlagsA.PushBack(0);
        ActorProgressionFlagsA.PushBack(DAT_143714650);
    }
}
}   // namespace f4m_14058aa30

// @f4 0x14058ab80
namespace f4m_14058ab80 {
class BGSScenePhase;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const
    {
        return static_cast<const T*>(this->data)[index];
    }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = this->size;
        unsigned int index = static_cast<unsigned int>(-1);
        for (unsigned int i = 0; i < count && index == static_cast<unsigned int>(-1); ++i) {
            if ((*this)[i] == value)
                index = i;
        }
        return index;
    }

    void Clear()
    {
        if (this->data) {
            T* items = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < this->size; ++i)
                items[i].~T();
            this->size = 0;
        }
    }

    void RemoveAt(unsigned int index)
    {
        if (this->size == 1) {
            Clear();
        } else {
            this->MoveItems(this->data, index, index + 1, this->size - index - 1, sizeof(T));
            --this->size;
        }
    }
};

class BGSScene {
public:
    void RemoveActorAlias(unsigned int aiAliasID);

private:
    unsigned char formAndFlags[0x30];
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
};

// src: PC_PDB_2019 0x14058ab80
void BGSScene::RemoveActorAlias(unsigned int aiAliasID)
{
    const unsigned int index = ActorsA.Find(aiAliasID);
    if (index < static_cast<unsigned int>(-1)) {
        ActorsA.RemoveAt(index);
        ActorFlagsA.RemoveAt(index);
        ActorProgressionFlagsA.RemoveAt(index);
    }
}
}   // namespace f4m_14058ab80

// @f4 0x14058acc0
namespace f4m_14058acc0 {
class BGSScenePhase;

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](unsigned int index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned int index) const { return static_cast<const T*>(this->data)[index]; }

    unsigned int Find(const T& value) const
    {
        const unsigned int count = this->size;
        unsigned int index = UINT32_MAX;
        for (unsigned int i = 0; i < count && index == UINT32_MAX; ++i) {
            if ((*this)[i] == value)
                index = i;
        }
        return index;
    }

    bool Insert(unsigned int index, const T& value);
    void PushBack(const T& value)
    {
        const T item = value;
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(item);
    }
};

class BGSScene {
public:
    void AddPhase(BGSScenePhase* apPhase, unsigned int auiIndex);

private:
    unsigned char formAndKeywordData[0x28];
    uint32_t m_uFlags;
    BSTArray<BGSScenePhase*> PhasesA;
    BSTArray<unsigned int> ActorsA;
    BSTArray<unsigned int> ActorFlagsA;
    BSTArray<unsigned int> ActorProgressionFlagsA;
    BSTArray<BGSSceneAction*> ActionsA;
};

// src: PC_PDB_2019 0x14058acc0
void BGSScene::AddPhase(BGSScenePhase* apPhase, unsigned int auiIndex)
{
    if (apPhase && PhasesA.Find(apPhase) == UINT32_MAX) {
        if (auiIndex != UINT32_MAX) {
            PhasesA.Insert(auiIndex, apPhase);
            for (unsigned int i = 0; i < ActionsA.size; ++i) {
                if (ActionsA[i]->iStartPhase >= auiIndex)
                    ++ActionsA[i]->iStartPhase;
                if (ActionsA[i]->iEndPhase >= auiIndex)
                    ++ActionsA[i]->iEndPhase;
            }
        } else {
            PhasesA.PushBack(apPhase);
        }
    }
}
}   // namespace f4m_14058acc0

// @f4 0x14058ae00
namespace f4m_14058ae00 {
struct Holder_14058ae00 {
    uint8_t unk00[0x30];
    uint64_t* data;
    uint32_t capacity;
    uint32_t unk3C;
    BSTArrayBase base;
};

void FUN_14058ae00(Holder_14058ae00* obj, uint64_t val) {
    uint32_t size = obj->base.size;
    int32_t idx = -1;
    for (uint32_t i = 0; i < size && idx == -1; ++i) {
        if (obj->data[i] == val) {
            idx = (int32_t)i;
        }
    }
    if (idx != -1) {
        if (size == 1) {
            if (obj->data) {
                obj->base.size = 0;
            }
        } else {
            obj->base.MoveItems(obj->data, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(uint64_t));
            obj->base.size--;
        }
    }
}
}   // namespace f4m_14058ae00

// @f4 0x14058ae90
namespace f4m_14058ae90 {
extern void* DAT_142c4a948;
extern uint32_t FUN_141b10d80(void* pThis, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);

struct Functor_14058ae90
{
    void* m_o0;
    void* m_o8;
};

struct Array_14058ae90
{
    uint64_t* m_o0;
    uint32_t m_o8;
    uint32_t m_oc;
    uint32_t m_o10;
};

struct This_14058ae90
{
    uint8_t m_o0[0x90];
    Array_14058ae90 m_o90;
};

void FUN_14058ae90(This_14058ae90* pThis, uint64_t ullVal)
{
    if (ullVal == 0)
    {
        return;
    }

    Array_14058ae90* pArr = &pThis->m_o90;
    uint32_t uiFound = 0xFFFFFFFF;
    uint32_t uiCount = pArr->m_o10;
    for (uint32_t i = 0; i < uiCount && uiFound == 0xFFFFFFFF; ++i)
    {
        if (pArr->m_o0[i] == ullVal)
        {
            uiFound = i;
        }
    }

    if (uiFound != 0xFFFFFFFF)
    {
        return;
    }

    Functor_14058ae90 kFunctor;
    kFunctor.m_o0 = &DAT_142c4a948;
    kFunctor.m_o8 = pArr;

    uint32_t uiIndex = FUN_141b10d80(&pArr->m_o10, &kFunctor, pArr->m_o8, 8);
    if (uiIndex != 0xFFFFFFFF)
    {
        uint64_t* pDst = &pArr->m_o0[uiIndex];
        if (pDst != nullptr)
        {
            *pDst = ullVal;
        }
    }
}
}   // namespace f4m_14058ae90

// @f4 0x14058af40
namespace f4m_14058af40 {
struct ListOwner_140058af40_14058af40 {
    uint8_t unk00[0x90];
    void* items;
    uint8_t unk98[8];
    BSTArrayBase array;
};

void FUN_14058af40(ListOwner_140058af40_14058af40* owner, void* value)
{
    BSTArrayBase* array = &owner->array;
    uint32_t count = array->size;
    uint32_t index = 0xffffffff;
    for (uint32_t i = 0; i < count && index == 0xffffffff; ++i) {
        if (static_cast<void**>(owner->items)[i] == value)
            index = i;
    }

    if (index < 0xffffffff) {
        if (array->size == 1) {
            if (owner->items != 0)
                array->size = 0;
        } else {
            array->MoveItems(owner->items, index, index + 1, array->size - index - 1, sizeof(void*));
            --array->size;
        }
    }
}
}   // namespace f4m_14058af40

// @f4 0x14058afe0
namespace f4m_14058afe0 {
extern unsigned char DAT_1437146f4[];
extern unsigned char DAT_143714700[];
extern unsigned char DAT_143714710[];
unsigned char FUN_141b10830(__int64, __int64, int);

bool FUN_14058afe0(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1004;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1014;
    __int64 v1023;
    unsigned int v1024;
    __int64 v1025;
    int v_lh0;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    __int64 v1034;
    __int64 v1035;
    __int64 v1036;
    __int64 v1037;
    __int64 v1038;
    bool v1043;
    __int64 t5;
    __int64 t6;
    v1004 = (__int64)((__int64)(a0) + (__int64)(-32));
    v1005 = (__int64)((__int64)(a2));
    v1006 = (__int64)((__int64)(a1));
    v1007 = (__int64)((__int64)&v_lh0);
    v1008 = (unsigned int)((unsigned int)0);
    v1009 = (__int64)(v1004);
    v1014 = (unsigned char)FUN_141b10830((__int64)(v1007), (__int64)(v1009), (int)((int)(v1008)));
    v1023 = (__int64)((__int64)(*(__int64*)DAT_143714710));
    if (v1023 != (__int64)0) {
        v1024 = (unsigned int)((int)(*(int*)DAT_1437146f4));
        v1025 = (unsigned int)(v_lh0);
        v1026 = (unsigned int)(v1024 - (unsigned int)1);
        v1027 = (__int64)(v1026 & v1025);
        t5 = (__int64)(v1027 << (int)1);
        v1028 = (__int64)(v1027 + t5);
        t6 = (__int64)(v1028 << (int)3);
        v1014 = (__int64)(v1023 + t6);
        if (v1014 != (__int64)0) {
            if ((__int64)*(__int64*)((char*)(v1014) + 16) != (__int64)0) {
                v1029 = (__int64)((__int64)(*(__int64*)DAT_143714700));
                L14058b040:;
                if ((__int64)*(__int64*)((char*)(v1014)) == v1004) goto L14058b065;
                v1014 = (__int64)(*(__int64*)((char*)(v1014) + 16));
                if (v1014 != (__int64)0) {
                    if (v1014 != v1029) goto L14058b040;
                }
            }
        }
    }
    L14058b053:;
    return false;
    L14058b065:;
    if ((uint64_t)v1014 <= (uint64_t)0) goto L14058b053;
    v1034 = (__int64)(*(__int64*)((char*)(v1014) + 8));
    if (v1034 == (__int64)0) goto L14058b053;
    v1035 = (__int64)(*(__int64*)((char*)(v1034) + 8));
    v1036 = (__int64)(v1034 + (__int64)8);
    v1037 = (__int64)(v1005);
    v1038 = (__int64)(v1006);
    v1043 = ((bool (*)(__int64, __int64, __int64, __int64))(*(__int64*)((char*)(v1035) + 8)))((__int64)(v1036), (__int64)(v1038), (__int64)(v1037), (__int64)(v1023));
    return v1043;
}
}   // namespace f4m_14058afe0
