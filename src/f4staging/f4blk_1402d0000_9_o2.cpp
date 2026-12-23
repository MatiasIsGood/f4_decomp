// src/f4staging/f4blk_1402d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x1402d9330
namespace f4m_1402d9330 {
struct BGSSoundCategory;

struct SoundCategoryEntry {
  BGSSoundCategory* key;
  float value;
  SoundCategoryEntry* next;
};

template <typename T>
inline void SwapValue(T& x, T& y) {
  T tmp = x;
  x = y;
  y = tmp;
}

struct SoundCategoryTable {
  uint32_t field00;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t freeList;
  uint64_t eolPtr;
  uint64_t allocatorField;
  SoundCategoryEntry* entries;
};

struct SoundCategoryMapHeader {
  uint64_t pad00;
};

struct SoundCategoryMap : SoundCategoryMapHeader, SoundCategoryTable {
  void Swap(SoundCategoryMap* other) {
    SoundCategoryTable* a = this;
    SoundCategoryTable* b = other;
    SwapValue(a->capacity, b->capacity);
    SwapValue(a->freeCount, b->freeCount);
    SwapValue(a->freeList, b->freeList);
    SwapValue(a->eolPtr, b->eolPtr);
    SwapValue(a->entries, b->entries);
  }

};

struct BGSSoundCategorySnapshot;

struct InitItemLambda {
  BGSSoundCategorySnapshot* self;
  uint32_t* itemID;
  SoundCategoryMap* initMap;
};

struct BGSSoundCategorySnapshot {
  char pad00[8];
  uint32_t formFlags;
  char pad14[0xC];
  SoundCategoryMap CategoryMultM;
  virtual void InitItemImpl();
};

// Callees by address (placeholder names).
void FUN_1402d9e10(SoundCategoryTable* table, uint32_t initialCapacity) throw();
void FUN_1402da0b0(SoundCategoryTable* table) throw();
uint32_t FUN_1402d9650(InitItemLambda* fn, BGSSoundCategory* category, float multiplier) throw();
void FUN_140153d70(BGSSoundCategorySnapshot* form, bool set) throw();

// src: PC_PDB_2019 0x1402d9330
void BGSSoundCategorySnapshot::InitItemImpl() {
  bool done = ((formFlags >> 3) & 1) != 0;
  if (done)
    return;
  uint32_t uitempID = 0;
  SoundCategoryMap initMap;
  FUN_1402d9e10(&initMap, CategoryMultM.capacity - CategoryMultM.freeCount);
  InitItemLambda fn = {this, &uitempID, &initMap};
  SoundCategoryEntry* it = 0;
  SoundCategoryEntry* last = 0;
  if (CategoryMultM.entries) {
    last = CategoryMultM.entries + CategoryMultM.capacity;
    it = CategoryMultM.entries;
    for (;;) {
      bool stop = it >= last || it->next;
      if (stop)
        break;
      ++it;
    }
  }
  SoundCategoryEntry* end;
  if (CategoryMultM.entries)
    end = CategoryMultM.entries + CategoryMultM.capacity;
  else
    end = 0;
  uint32_t keepGoing = 1;
  while (it != end && keepGoing == 1) {
    keepGoing = FUN_1402d9650(&fn, it->key, it->value);
    do { ++it; } while (it < last && !it->next);
  }
  CategoryMultM.Swap(&initMap);
  FUN_140153d70(this, true);
  FUN_1402da0b0(&initMap);
}
}   // namespace f4m_1402d9330

// @f4 0x1402d94b0
namespace f4m_1402d94b0 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_1402d94b0
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    MapEntry_1402d94b0* next;       // 0x10
};

// src: reasoned name
struct HashMap_1402d94b0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1402d94b0* buckets;    // 0x20
};

// The object that embeds the table.  src: reasoned name
struct TableOwner_1402d94b0
{
    uint64_t unk00;                 // 0x00
    uint64_t unk08;                 // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    HashMap_1402d94b0 table;        // 0x28
};

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_1402da890(MapEntry_1402d94b0* entry, uint64_t* value);
void FUN_141b0f450(void* global, int* flag);
void FUN_141b0f2e0(void* global, void* block, bool mode);

void FUN_1402d94b0(TableOwner_1402d94b0* owner)
{
    MapEntry_1402d94b0* entry = owner->table.buckets;
    if (entry != 0) {
        uint32_t remaining = owner->table.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    FUN_1402da890(entry, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        entry = owner->table.buckets;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, entry, false);
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.buckets = 0;
        owner->table.unk0c = 0;
    } else {
        owner->table.count = 0;
        owner->table.unk08 = 0;
        owner->table.unk0c = 0;
    }
}
}   // namespace f4m_1402d94b0

// @f4 0x1402d9650
namespace f4m_1402d9650 {
class TESFile;
class TESForm;
class BGSSoundCategory;

TESFile* FUN_140153690(TESForm* form, int index);
void FUN_1401549f0(uint32_t* formId, TESFile* file);
TESForm* FUN_140152c90(uint32_t formId);
void* FUN_142936c62(void* object, int offset, void* fromRtti, void* toRtti, int isReference);
void FUN_141b10830(uint32_t* crc, uint64_t data, uint32_t seed);
bool FUN_1402d9b00(void* table, void* entries, uint32_t hash, uint64_t* key, float* value, uint16_t* result);
void FUN_1402da920(void* table);

extern "C" char DAT_1436cb140;
extern "C" char DAT_1436d14d8;

struct Table_1402d9650
{
    char pad00[0x20];
    void* entries;
};

struct Context_1402d9650
{
    char pad00[8];
    Table_1402d9650 table;
};

struct Binding_1402d9650
{
    TESForm* form;
    uint32_t* idOut;
    Context_1402d9650* context;

    int FUN_1402d9650(uint64_t value, float amount);
};

// src: PC_PDB_2019 0x1402d9650
int Binding_1402d9650::FUN_1402d9650(uint64_t value, float amount)
{
    TESForm* owner = form;
    uint32_t* id = idOut;
    BGSSoundCategory* category = (BGSSoundCategory*)value;
    uint32_t formId = (uint32_t)value;
    *id = formId;
    if (formId != 0 && owner)
    {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        category = (BGSSoundCategory*)FUN_142936c62(
            FUN_140152c90(*id), 0, &DAT_1436cb140, &DAT_1436d14d8, 0);
        value = (uint64_t)category;
        if (!category)
            return 1;
    }
    Table_1402d9650* table = &context->table;
    uint16_t result;
    uint32_t hashValue;
    FUN_141b10830(&hashValue, (uint64_t)category, 0);
    uint32_t hash = hashValue;
    if (!FUN_1402d9b00(table, table->entries, hash, &value, &amount, &result))
    {
        do
        {
            FUN_1402da920(table);
        } while (!FUN_1402d9b00(table, table->entries, hash, &value, &amount, &result));
    }
    return 1;
}
}   // namespace f4m_1402d9650

// @f4 0x1402d9780
namespace f4m_1402d9780 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1402d9780: hash a 64-bit value with the supplied seed.
uint32_t FUN_1402d9780(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402d9780

// @f4 0x1402d97a0
namespace f4m_1402d97a0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1402d97a0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1402d97a0

// @f4 0x1402d97d0
namespace f4m_1402d97d0 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A sound category.  src: RTTI
class BGSSoundCategory;

// A hash table: sound categories to volumes.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class CategoryTable {
public:
    struct Entry {
        BGSSoundCategory* key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_98ab87200f8649546c6d225ac662a3d2_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_1402d97d0(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_98ab87200f8649546c6d225ac662a3d2_: the work done on each category (its type has no name in C++).
struct Work98ab8720 {
    // _lambda_98ab87200f8649546c6d225ac662a3d2_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_1402d9650(BGSSoundCategory* key, float value);

    BSContainer::ForEachResult operator()(BGSSoundCategory*& key, float& value) { return FUN_1402d9650(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void CategoryTable::FUN_1402d97d0<Work98ab8720>(Work98ab8720& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_1402d97d0

// @f4 0x1402d98d0
namespace f4m_1402d98d0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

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
    bool GetChunkDataStructStream_1402d98d0(T& aStruct);

    char pad00[0x2b0];
    uint16_t id;            // 0x2b0
    uint16_t pad2b2[3];
    uint32_t chunkSize;     // 0x2b8
};

// src: PC_PDB_2019 0x1402d98d0
template <class T>
bool TESFile::GetChunkDataStructStream_1402d98d0(T& aStruct)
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

template bool TESFile::GetChunkDataStructStream_1402d98d0<BGSSoundKeywordMapping::ReverbMapTESFileHelper>(BGSSoundKeywordMapping::ReverbMapTESFileHelper&);
}   // namespace f4m_1402d98d0

// @f4 0x1402d99c0
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundCategory_DEFINED")
namespace f4m_1402d99c0 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundCategory_DEFINED
#define F4_FORM_REFERENCE_BGSSoundCategory_DEFINED
class BGSSoundCategory : public TESForm {};
#endif

extern TESFile* FUN_140153690(TESForm* owner, int index);
extern void FUN_1401549f0(uint32_t& id, TESFile* file);
extern TESForm* FUN_140152c90(uint32_t id);

bool FUN_1402d99c0(FormReference<BGSSoundCategory>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        FUN_1401549f0(id, FUN_140153690(owner, -1));
        TESForm* form = FUN_140152c90(id);
        reference.form = dynamic_cast<BGSSoundCategory*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402d99c0
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundCategory_DEFINED")

// @f4 0x1402d9a40
namespace f4m_1402d9a40 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct HashEntry
{
    void* key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

typedef void (*DestroyEntry)(void** key, void** value);

void FUN_1402d9a40(HashTable* table, DestroyEntry destroyEntry, bool freeStorage)
{
    HashEntry* entry = table->entries;
    if (entry)
    {
        uint32_t remaining = table->capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                destroyEntry(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeStorage)
        {
            HashEntry* storage = table->entries;
            if (DAT_1438cce00 != 2)
            {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, storage, false);
            table->capacity = 0;
            table->entries = 0;
        }
    }
    else
    {
        table->capacity = 0;
    }
    table->freeCount = table->capacity;
    table->freeCursor = table->capacity;
}
}   // namespace f4m_1402d9a40

// @f4 0x1402d9b00
namespace f4m_1402d9b00 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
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

extern HashEntry* FUN_1402da750(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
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
bool FUN_1402d9b00(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_1402da750(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b10830(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_1402d9b00

// @f4 0x1402d9c70
namespace f4m_1402d9c70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_1402da920(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1402d9b00(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1402d9c70(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1402d9b00(table, table->entries, keyHash, key, value, extra)) {
        FUN_1402da920(table);
    }
}
}   // namespace f4m_1402d9c70

// @f4 0x1402d9d10
namespace f4m_1402d9d10 {
void FUN_1402d9e10(void* apThis);

void* FUN_1402d9d10(void* apThis)
{
	FUN_1402d9e10(apThis);
	return apThis;
}
}   // namespace f4m_1402d9d10

// @f4 0x1402d9d50
namespace f4m_1402d9d50 {
void FUN_1402d9e10(void*);

void* FUN_1402d9d50(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402d9e10(ptr);
    return apArg1;
}
}   // namespace f4m_1402d9d50

// @f4 0x1402d9d90
namespace f4m_1402d9d90 {
void FUN_1402d9e10(void*);

void* FUN_1402d9d90(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    FUN_1402d9e10(ptr);
    return apArg1;
}
}   // namespace f4m_1402d9d90

// @f4 0x1402d9dd0
namespace f4m_1402d9dd0 {
void FUN_1402d9e10(void* apThis);

void* FUN_1402d9dd0(void* apThis)
{
	FUN_1402d9e10(apThis);
	return apThis;
}
}   // namespace f4m_1402d9dd0

// @f4 0x1402d9e10
namespace f4m_1402d9e10 {
extern char DAT_1436e0f78;
extern int DAT_1438cce00;
extern char DAT_1438cc980;
void FUN_141b0f450(void* manager, void* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* FUN_1402d9e10(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &DAT_1436e0f78;
    Entry* entries;
    if (requested != 0) {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        entries = static_cast<Entry*>(FUN_141b0efd0(&DAT_1438cc980, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace f4m_1402d9e10

// @f4 0x1402d9fd0
namespace f4m_1402d9fd0 {
class TESForm;
class BGSSoundCategorySnapshot;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151bd0(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void FUN_140151c30(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void FUN_140151af0(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<BGSSoundCategorySnapshot, 152>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    FUN_140151bd0(152, this);
}
}   // namespace f4m_1402d9fd0
