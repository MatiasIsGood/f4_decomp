// src/f4staging/f4blk_140560000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>

// @f4 0x14056c020
namespace f4m_14056c020 {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void FUN_14056c020(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace f4m_14056c020

// @f4 0x14056c060
namespace f4m_14056c060 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
};

void* FUN_14056c060(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_14056c060

// @f4 0x14056c070
namespace f4m_14056c070 {
// Returns the object itself.
void* FUN_14056c070(void* self) { return self; }
}   // namespace f4m_14056c070

// @f4 0x14056c080
namespace f4m_14056c080 {
// Returns the object itself.
void* FUN_14056c080(void* self) { return self; }
}   // namespace f4m_14056c080

// @f4 0x14056c090
namespace f4m_14056c090 {
// Returns the object itself.
void* FUN_14056c090(void* self) { return self; }
}   // namespace f4m_14056c090

// @f4 0x14056c0a0
namespace f4m_14056c0a0 {
// Returns the object itself.
void* FUN_14056c0a0(void* self) { return self; }
}   // namespace f4m_14056c0a0

// @f4 0x14056c0b0
namespace f4m_14056c0b0 {
class BSFixedString;
class BGSLocAlias;
extern const BSFixedString DAT_1459da588;

// src: RTTI identifies BGSLocAlias at FUN_14056c0b0. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSLocAlias_QType(const BGSLocAlias*)
{
    return DAT_1459da588;
}
}   // namespace f4m_14056c0b0

// @f4 0x14056c0c0
namespace f4m_14056c0c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056c0c0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0c0

// @f4 0x14056c0d0
namespace f4m_14056c0d0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056c0d0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0d0

// @f4 0x14056c0e0
namespace f4m_14056c0e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056c0e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0e0

// @f4 0x14056c0f0
namespace f4m_14056c0f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056c0f0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056c0f0

// @f4 0x14056c100
namespace f4m_14056c100 {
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
struct WorldCellSecondaryMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag> WorldCellSecondaryScatterTable;

// src: reasoned
extern "C" void FUN_14056c5a0(
    WorldCellSecondaryScatterTable* table,
    WorldCellSecondaryScatterTable::Entry* entries,
    uint32_t hash,
    WorldCellSecondaryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag>::Grow() {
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
                FUN_14056c5a0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14056c100

// @f4 0x14056c210
namespace f4m_14056c210 {
void FUN_14056c210(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_14056c210

// @f4 0x14056c270
namespace f4m_14056c270 {
struct UnkTable_14056c270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14056c270
{
    uint64_t unk00;
    UnkTable_14056c270 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14056b1f0(UnkTable_14056c270* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14056c270(UnkOwner_14056c270* owner, uint64_t* key)
{
    UnkTable_14056c270* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14056b1f0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14056c270

// @f4 0x14056c2c0
namespace f4m_14056c2c0 {
struct UnkTable_14056c2c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14056c2c0
{
    uint64_t unk00;
    UnkTable_14056c2c0 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_14056b2c0(UnkTable_14056c2c0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14056c2c0(UnkOwner_14056c2c0* owner, uint64_t* key)
{
    UnkTable_14056c2c0* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_14056b2c0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14056c2c0

// @f4 0x14056c310
namespace f4m_14056c310 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_14056b1f0(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_14056c310(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_14056c310(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_14056b1f0(table, hash, key, removed);
}
}   // namespace f4m_14056c310

// @f4 0x14056c330
namespace f4m_14056c330 {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool FUN_14056b2c0(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_14056c330(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_14056c330(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_14056b2c0(table, hash, key, removed);
}
}   // namespace f4m_14056c330

// @f4 0x14056c350
namespace f4m_14056c350 {
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned __int64, unsigned) throw();
}
extern void FUN_141b10fc0(BSTArrayBase *) throw();
extern void FUN_141b11250(BSTArrayHeapAllocator *) throw();
extern void FUN_141b0f450(char *, unsigned *) throw();
extern void FUN_141b0f2e0(void *, void *, bool) throw();
extern char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

struct LinkedAliasArray {
  BSTArrayHeapAllocator a;
  BSTArrayBase b;
  ~LinkedAliasArray() throw() {
    if (a.data) {
      a.Deallocate();
      b.size = 0;
    }
    FUN_141b10fc0(&b);
    FUN_141b11250(&a);
  }
  static void operator delete(void *p) throw() {
    if (DAT_1438cce00 != 2)
      FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, p, false);
  }
};

class BGSBaseAlias;

struct LinkedAliasMap {
  struct Entry {
    BGSBaseAlias *key;
    LinkedAliasArray *value;
    Entry *next;
  };
  unsigned storagePolicy, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;

  static unsigned Hash(BGSBaseAlias *key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  __forceinline bool GetAt(BGSBaseAlias *key, LinkedAliasArray *&value) {
    unsigned hash = Hash(key);
    Entry *result = 0;
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor && cursor->next) {
        do {
          if (cursor->key == key) {
            result = cursor;
            break;
          }
          cursor = cursor->next;
        } while (cursor && cursor != sentinel);
      }
    }
    bool found = result != 0;
    if (found)
      value = result->value;
    return found;
  }
  __forceinline void Erase(BGSBaseAlias *key) {
    unsigned hash = Hash(key);
    if (entries) {
      Entry *cursor = entries + (hash & (capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == key) {
            Entry *next = cursor->next;
            if (next == sentinel) {
              if (previous)
                previous->next = sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != sentinel);
      }
    }
  }
};

extern LinkedAliasMap DAT_143714168;

class BGSBaseAlias {
public:
  virtual ~BGSBaseAlias();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual BGSBaseAlias *GetLinkedAlias() throw();
  void DetachFromAlias(BGSBaseAlias *apAlias) throw();
  void RemoveFromLinkedExternalMap();
};

// src: PC_PDB_2019 0x14056c350
void BGSBaseAlias::RemoveFromLinkedExternalMap() {
  DetachFromAlias(GetLinkedAlias());
  LinkedAliasArray *pArray;
  if (DAT_143714168.GetAt(this, pArray) && pArray) {
    DAT_143714168.Erase(this);
    delete pArray;
  }
}
}   // namespace f4m_14056c350

// @f4 0x14056c4f0
namespace f4m_14056c4f0 {
// Chained hash container: bucket count, live entry count, a sentinel node and the bucket array.
struct HashContainer {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t count;
    uint32_t unk0c;
    void* sentinel;
    uint64_t unk18;
    void* buckets;
};

// Hashes a 64-bit value with the given seed and stores the 32-bit result in the low half of hash.
void FUN_141b10830(uint64_t* hash, uint64_t value, uint32_t seed);

// Unlinks the entry whose key matches from the bucket chain and returns whether it was found.
bool FUN_14056b1f0(HashContainer* container, void* buckets, uint32_t hash, const uint64_t* key, uint32_t* out);

bool FUN_14056c4f0(HashContainer* self, const uint64_t* key)
{
    uint32_t out;
    uint64_t hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_14056b1f0(self, self->buckets, (uint32_t)hash, key, &out);
}
}   // namespace f4m_14056c4f0

// @f4 0x14056c540
namespace f4m_14056c540 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_14056b2c0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14056c540(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_14056b2c0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14056c540

// @f4 0x14056c5a0
namespace f4m_14056c5a0 {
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

extern HashEntry* FUN_14056bf00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14056c5a0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14056bf00(table, entries);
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
}   // namespace f4m_14056c5a0

// @f4 0x14056c6f0
namespace f4m_14056c6f0 {
struct HashMap_14056c6f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_14056b590(HashMap_14056c6f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14056c100(HashMap_14056c6f0* map);

void FUN_14056c6f0(HashMap_14056c6f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_14056b590(map, map->entries, keyHash, key, value, &result))
        FUN_14056c100(map);
}
}   // namespace f4m_14056c6f0

// @f4 0x14056c7c0
namespace f4m_14056c7c0 {
// src: PC_PDB_2019 0x14056c7c0
// BGSMovementType::BGSMovementType (Shared/TESForms/Character/BGSMovementType.cpp): an empty movement type, every
// speed zero and a flight angle gain of 0.1.

// src: PC_PDB_2019 (BSFixedString, reduced)
class BSFixedString
{
public:
    BSFixedString() throw();
    ~BSFixedString();

    const char* data;
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    TESForm();
    virtual ~TESForm();

    char unk08[0x1a - 0x08];
    unsigned char formType;   // 1a
    char unk1b[0x20 - 0x1b];
};

namespace Movement
{
    // src: PC_PDB_2019 (Movement::MaxSpeeds, reduced to its 28 speed values)
    struct MaxSpeeds
    {
        MaxSpeeds()
        {
            for (int i = 0; i < 28; ++i) {
                speeds[i] = 0.0f;
            }
        }

        float speeds[28];
    };

    // src: PC_PDB_2019 (Movement::TypeData)
    struct TypeData
    {
        TypeData() : floatHeight(0.0f), flightAngleGain(0.1f) {}

        BSFixedString typeName;   // 00
        MaxSpeeds defaultData;    // 08
        float floatHeight;        // 78
        float flightAngleGain;    // 7c
    };
}

class BGSMovementType : public TESForm
{
public:
    BGSMovementType();
    virtual ~BGSMovementType();

    Movement::TypeData MovementTypeData;   // 20
};

BGSMovementType::BGSMovementType()
{
    formType = 0x83;   // FormType::MOVT
}
}   // namespace f4m_14056c7c0

// @f4 0x14056c8b0
namespace f4m_14056c8b0 {
struct AliasName_14056a6c0;

struct Object2_14056c8b0
{
    void* unk00;                      
};

struct Object_14056c8b0
{
    uint8_t unk00[0x20];              
    void* unk20;                      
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
    float matrix[3][4];               
    uint32_t unk98;                   
    uint32_t unk9c;                   
};

extern float DAT_143713ce0;
extern float DAT_143713cac;
extern float DAT_143713c9c;
AliasName_14056a6c0* FUN_141b41d40(AliasName_14056a6c0*,const char*);
void FUN_141b41e60(void* string);
void FUN_141b41fc0(void* destination, void* string);

void FUN_14056c8b0(Object_14056c8b0* __restrict object)
{
    Object2_14056c8b0 temp;
    void* str = FUN_141b41d40((AliasName_14056a6c0*)&temp, 0);
    FUN_141b41fc0(&object->unk20, str);
    FUN_141b41e60(&temp);

    object->unk2c = 0x42c80000;
    object->unk28 = 0;
    object->unk30 = 0x43c80000;
    object->unk34 = 0x442f0000;
    object->unk38 = 0;

    uint32_t count = 4;

    object->unk3c = 0x42c80000;
    object->unk40 = 0x43c80000;
    object->unk44 = 0x442f0000;
    object->unk48 = 0;

    object->unk4c = 0x42c80000;
    object->unk50 = 0x43c80000;
    object->unk54 = 0x442f0000;
    object->unk58 = 0;

    object->unk5c = 0x42c80000;
    object->unk60 = 0x43c80000;
    object->unk64 = 0x442f0000;

    for (uint32_t i = 0; i < count; ++i) {
        object->matrix[0][i] = DAT_143713ce0;
        object->matrix[1][i] = DAT_143713cac;
        object->matrix[2][i] = DAT_143713c9c;
    }

    object->unk98 = 0;
    object->unk9c = 0x3dcccccd;
}
}   // namespace f4m_14056c8b0

// @f4 0x14056c9a0
namespace f4m_14056c9a0 {
enum ChunkID
{
    CHUNK_OBND = 0x444E424F,
    CHUNK_EDID = 0x44494445,
    CHUNK_VMAD = 0x44414D56,
    CHUNK_OBTE = 0x4554424F,
    CHUNK_OBLT = 0x544C424F,
    CHUNK_OBML = 0x4C4D424F,
    CHUNK_STCP = 0x50435453,
    CHUNK_PTRN = 0x4E525450,
    CHUNK_MNAM = 0x4D414E4D,
    CHUNK_SPED = 0x44455053,
    CHUNK_JNAM = 0x4D414E4A,
    CHUNK_LNAM = 0x4D414E4C,
};

class TESFile
{
public:
    uint8_t FUN_1401312a0();                                      // form type of the current record
    ChunkID FUN_1401316e0();                                      // type of the current chunk
    bool NextChunk();
    void FUN_140131a50(char* buffer);                             // reads the chunk as a string
    bool FUN_1401317f0(void* buffer, uint32_t size);             // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
    uint8_t pad2b2[0x2b8 - 0x2b2];
    uint32_t m_chunkSize;   // 2b8
};

class BGSObjectTemplate
{
public:
    void FUN_140051400(TESFile* file);                            // loads an object template chunk
};

struct ScrapBuffer
{
    void FUN_141b0ecc0(size_t size, size_t alignment);       // constructor: allocates the buffer
    void FUN_141b0ed40();                                         // destructor: frees it

    char* m_data;
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context of this thread

struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf001();
    virtual void vf002();
    virtual void vf003();
    virtual void vf004();
    virtual void vf005();
    virtual void vf006();
    virtual void vf007();
    virtual void ClearData();                                     // slot 8
    virtual bool Load(TESFile* file);                             // slot 9
    virtual void vf00a();
    virtual void vf00b();
    virtual void vf00c();
    virtual void vf00d();
    virtual void vf00e();
    virtual void vf00f();
    virtual void vf010();
    virtual void vf011();
    virtual void vf012();
    virtual void vf013();
    virtual void vf014();
    virtual void vf015();
    virtual void vf016();
    virtual void vf017();
    virtual void vf018();
    virtual void vf019();
    virtual void vf01a();
    virtual void vf01b();
    virtual void vf01c();
    virtual void vf01d();
    virtual void vf01e();
    virtual void vf01f();
    virtual void vf020();
    virtual void vf021();
    virtual void vf022();
    virtual void vf023();
    virtual void vf024();
    virtual void vf025();
    virtual void vf026();
    virtual void vf027();
    virtual void vf028();
    virtual void vf029();
    virtual void vf02a();
    virtual void LoadBoundData(TESFile* file);
    virtual void vf02c();
    virtual void LoadPreviewTransform(TESFile* file);
    virtual void vf02e();
    virtual void vf02f();
    virtual void vf030();
    virtual void vf031();
    virtual void vf032();
    virtual void vf033();
    virtual void vf034();
    virtual void vf035();
    virtual void vf036();
    virtual void vf037();
    virtual void vf038();
    virtual void vf039();
    virtual void vf03a();
    virtual bool SetFormEditorID(const char* editorID);
    virtual void vf03c();
    virtual void vf03d();
    virtual void vf03e();
    virtual void vf03f();
    virtual void vf040();
    virtual void vf041();
    virtual void vf042();
    virtual void vf043();
    virtual BGSObjectTemplate* GetObjectTemplate();

    void FUN_140154520(TESFile* file);                            // loads the record header
    void FUN_140153d70(bool initialized);                         // sets the initialized flag (0x8)
    void FUN_140154230(TESFile* file);                            // loads VMAD
    void FUN_1401544d0(TESFile* file);                            // loads STCP
    void FUN_1401523a0(TESFile* file, void* data, uint32_t size); // copies the chunk into data
    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;      // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;     // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* FUN_140152c90(uint32_t formID);                           // looks a form up by its form ID

class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);
    const char* FUN_141b41fe0() const;                            // the string (c_str)
    BSFixedString* FUN_141b41d40(const char* string);             // constructor
    BSFixedString& FUN_141b41fc0(BSFixedString& other);           // move assignment
    void FUN_141b41e60();                                         // destructor
    uint32_t QLength() const;

    const char* m_data;
};

namespace Movement
{
    // src: symbol map (Movement::MaxSpeeds)
    struct MaxSpeeds
    {
        uint8_t pad00[0x70];
    };
}

// src: RTTI (BGSMovementType)
class BGSMovementType : public TESForm
{
public:
    virtual bool Load(TESFile* file);
    static void LoadMaxSpeeds(TESFile* file, Movement::MaxSpeeds& speeds);

    BSFixedString m_typeName;           // 20
    Movement::MaxSpeeds m_maxSpeeds;    // 28
    float m_floatHeight;                // 98
    float m_flightAngleGain;            // 9c
};

// src: symbol map (BGSMovementType::Load)
bool BGSMovementType::Load(TESFile* file)
{
    FormTypeScope outer(0x62);
    FUN_140154520(file);
    ChunkID chunk = file->FUN_1401316e0();
    while (chunk) {
        switch (chunk) {
        case CHUNK_OBND:
            LoadBoundData(file);
            break;
        case CHUNK_EDID: {
            FormTypeScope scope(0x62);
            ScrapBuffer buffer;
            buffer.FUN_141b0ecc0(file->m_chunkSize, 8);
            char* editorID = buffer.m_data;
            file->FUN_1401317f0(editorID, file->m_chunkSize);
            SetFormEditorID(editorID);
            buffer.FUN_141b0ed40();
            scope.Restore();
            break;
        }
        case CHUNK_VMAD:
            FUN_140154230(file);
            break;
        case CHUNK_MNAM: {
            char buffer[0x104];
            file->FUN_1401317f0(buffer, sizeof(buffer));
            BSFixedString name;
            m_typeName.FUN_141b41fc0(*name.FUN_141b41d40(buffer));
            name.FUN_141b41e60();
            m_typeName.QLength();
            break;
        }
        case CHUNK_SPED:
            LoadMaxSpeeds(file, m_maxSpeeds);
            break;
        case CHUNK_JNAM:
            file->FUN_1401317f0(&m_floatHeight, sizeof(m_floatHeight));
            break;
        case CHUNK_LNAM:
            file->FUN_1401317f0(&m_flightAngleGain, sizeof(m_flightAngleGain));
            break;
        case CHUNK_OBTE:
        case CHUNK_OBLT:
        case CHUNK_OBML: {
            BGSObjectTemplate* objectTemplate = GetObjectTemplate();
            if (objectTemplate)
                objectTemplate->FUN_140051400(file);
            break;
        }
        case CHUNK_STCP:
            FUN_1401544d0(file);
            break;
        case CHUNK_PTRN:
            LoadPreviewTransform(file);
            break;
        }
        if (!file->NextChunk())
            break;
        chunk = file->FUN_1401316e0();
    }
    outer.Restore();
    return true;
}
}   // namespace f4m_14056c9a0

// @f4 0x14056cc20
namespace f4m_14056cc20 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: PC_PDB_2019 (copy constructor as a placeholder)
class BSFixedString
{
public:
    void FUN_141b41d70(const BSFixedString& arOther);   // BSFixedString::BSFixedString(const BSFixedString&)

    bool operator==(const BSFixedString& arOther) const { return m_data == arOther.m_data; }

    const char* m_data;         // 00
};

extern __declspec(thread) uint32_t DAT_146a8c9c0;  // memory context (form type) of this thread

// Saves the thread's form type and sets a new one.  src: reasoned name
struct FormTypeScope
{
    FormTypeScope(uint32_t type) : m_saved(DAT_146a8c9c0) { DAT_146a8c9c0 = type; }
    void Restore() { DAT_146a8c9c0 = m_saved; }
    uint32_t m_saved;
};

class TESFile;

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    static TESForm* GetFormByNumericID(uint32_t auiFormID);
    static void AddCompileIndex(uint32_t& arFormID, TESFile* apFile);
    TESFile* GetFile(int32_t aiIndex);
    // src: symbol map (TESForm::SetInitialized)
    void FUN_140153d70(bool abInitialized);

    bool IsInitialized() const { return (iFormFlags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t iFormFlags;        // 10
    uint8_t pad14[0x1a - 0x14];
    uint8_t cFormType;          // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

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
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey.m_data, 0);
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
            entry->key.FUN_141b41d70(arKey);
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
            free->key.FUN_141b41d70(arKey);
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
            entry->key.FUN_141b41d70(arKey);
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
    __forceinline void SetAt(const typename Traits::KeyType& arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
};

class BGSMovementType;

typedef BSTScatterTableTraits<BSFixedString, BGSMovementType*, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, BGSMovementType*,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    MovementTypeTraits;

extern BSTScatterTable<MovementTypeTraits> DAT_143713cb8;    // the type name -> movement type map

namespace Movement
{
    // src: PC_PDB_2019
    struct TypeData
    {
        BSFixedString sTypeName;            // 00
        uint8_t pad08[0x80 - 0x08];
    };
}

// src: PC_PDB_2019
class BGSMovementType : public TESForm
{
public:
    virtual void InitItemImpl();

    Movement::TypeData MovementTypeData;    // 20
};

// src: PC_PDB_2019 0x14056cc20
void BGSMovementType::InitItemImpl()
{
    FormTypeScope scope(0x62);
    if (!IsInitialized()) {
        DAT_143713cb8.SetAt(MovementTypeData.sTypeName, this);
        FUN_140153d70(true);
    }
    scope.Restore();
}
}   // namespace f4m_14056cc20

// @f4 0x14056cd20
namespace f4m_14056cd20 {
// src: PC_PDB_2019 0x14056cd20

// The file object as far as this loader touches it: the stored format version
// of the record being read sits at offset 0x2B0.
struct TESFile {
    unsigned char m_reserved[0x2B0];
    unsigned short usRecordVersion;

    bool GetChunkData(void* apData, unsigned int auiSize);
};

namespace Movement {

// The seven speed entries of a movement type, four floats each, 112 bytes in total.
struct MaxSpeeds {
    float Speeds[7][4];
};

}

class BGSMovementType {
public:
    static void LoadMaxSpeeds(TESFile* apFile, Movement::MaxSpeeds& arSpeeds);
};

// src: PC_PDB_2019 0x14056cd20
void BGSMovementType::LoadMaxSpeeds(TESFile* apFile, Movement::MaxSpeeds& arSpeeds)
{
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 4; ++j)
            arSpeeds.Speeds[i][j] *= 0.0f;
    }

    if (!apFile)
        return;

    const unsigned short usVersion = apFile->usRecordVersion;

    if (usVersion < 104) {
        float oldSpeeds[17];
        for (int k = 0; k < 17; ++k)
            oldSpeeds[k] = 0.0f;

        if (usVersion <= 27) {
            apFile->GetChunkData(oldSpeeds, 40);
            oldSpeeds[12] = oldSpeeds[8];
            oldSpeeds[13] = oldSpeeds[9];
            oldSpeeds[10] = oldSpeeds[8];
            oldSpeeds[11] = oldSpeeds[9];
        } else if (usVersion < 60) {
            apFile->GetChunkData(oldSpeeds, 44);
            oldSpeeds[12] = oldSpeeds[8];
            oldSpeeds[13] = oldSpeeds[9];
            oldSpeeds[10] = oldSpeeds[8];
            oldSpeeds[11] = oldSpeeds[9];
        } else {
            apFile->GetChunkData(oldSpeeds, 68);
        }

        arSpeeds.Speeds[0][1] = oldSpeeds[0];
        arSpeeds.Speeds[0][2] = oldSpeeds[1];
        arSpeeds.Speeds[1][1] = oldSpeeds[2];
        arSpeeds.Speeds[2][2] = oldSpeeds[5];
        arSpeeds.Speeds[2][1] = oldSpeeds[4];
        arSpeeds.Speeds[1][2] = oldSpeeds[3];
        arSpeeds.Speeds[5][1] = oldSpeeds[10];
        arSpeeds.Speeds[5][2] = oldSpeeds[11];
        arSpeeds.Speeds[5][0] = oldSpeeds[10];
        arSpeeds.Speeds[5][3] = oldSpeeds[11];
        arSpeeds.Speeds[6][2] = oldSpeeds[13];
        arSpeeds.Speeds[6][3] = oldSpeeds[13];
        arSpeeds.Speeds[3][1] = oldSpeeds[6];
        arSpeeds.Speeds[3][2] = oldSpeeds[7];
        arSpeeds.Speeds[4][1] = oldSpeeds[8];
        arSpeeds.Speeds[4][2] = oldSpeeds[9];
        arSpeeds.Speeds[4][0] = oldSpeeds[8];
        arSpeeds.Speeds[4][3] = oldSpeeds[9];
        arSpeeds.Speeds[6][1] = oldSpeeds[12];
        arSpeeds.Speeds[6][0] = oldSpeeds[12];
        arSpeeds.Speeds[2][3] = oldSpeeds[5] * 1.75f;
    } else {
        apFile->GetChunkData(&arSpeeds, sizeof(arSpeeds));
    }
}
}   // namespace f4m_14056cd20

// @f4 0x14056cf30
namespace f4m_14056cf30 {
// addr: 0x14056cf30
// src: public symbol PC_PDB_2019 0x14056cf30
// BGSMovementType::GetMovementTypeFromID(aTypeName)

// BSCRC32::GenerateCRC
extern void FUN_141b10830(uint32_t& crc, unsigned __int64 data, uint32_t seed);

// The type name is an interned string, held and compared as a single pointer.
typedef const void* TypeName_14056cf30;

class BGSMovementType_14056cf30;

struct Entry_14056cf30
{
    TypeName_14056cf30 key;             // 0x00
    BGSMovementType_14056cf30* value;   // 0x08
    Entry_14056cf30* next;              // 0x10
};

extern Entry_14056cf30* DAT_143713cd8;  // entries
extern uint32_t DAT_143713cbc;          // capacity
extern Entry_14056cf30* DAT_143713cc8;  // end-of-chain sentinel

class BGSMovementType_14056cf30
{
public:
    static BGSMovementType_14056cf30* FUN_14056cf30(const TypeName_14056cf30& aTypeName);

    bool IsDeleted() const { return (flags >> 5) & 1; }

    static Entry_14056cf30* Find(uint32_t hash, const TypeName_14056cf30& key)
    {
        Entry_14056cf30* result = 0;
        if (DAT_143713cd8)
        {
            Entry_14056cf30* entry = &DAT_143713cd8[hash & (DAT_143713cbc - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != DAT_143713cc8);
            }
        }
        return result;
    }

    char pad00[0x10];
    uint32_t flags;                     // 0x10
};

BGSMovementType_14056cf30* BGSMovementType_14056cf30::FUN_14056cf30(const TypeName_14056cf30& aTypeName)
{
    BGSMovementType_14056cf30* result = 0;
    uint32_t hash;
    FUN_141b10830(hash, (unsigned __int64)aTypeName, 0);
    Entry_14056cf30* found = Find(hash, aTypeName);
    if (found)
    {
        result = found->value;
        if (result && result->IsDeleted())
            return 0;
    }
    return result;
}
}   // namespace f4m_14056cf30

// @f4 0x14056cfe0
namespace f4m_14056cfe0 {
class TESForm;
class BGSMovementType;

class BGSDefaultObjectManager {
public:
    TESForm* defaultObjects[225];
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSMovementType {
public:
    enum BaseMoveType {
        kWalk = 0,
        kRun = 1,
        kSneak = 2,
        kSprint = 3
    };

    static BGSMovementType* GetDefaultMovementType(BaseMoveType aeType);
};

// src: PC_PDB_2019 0x14056cfe0
BGSMovementType* BGSMovementType::GetDefaultMovementType(BaseMoveType aeType) {
    BGSMovementType* result = nullptr;
    switch (aeType) {
    case kWalk:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[221];
        break;
    case kRun:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[222];
        break;
    case kSneak:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[223];
        break;
    case kSprint:
        result = (BGSMovementType*)BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().defaultObjects[224];
        break;
    }
    return result;
}
}   // namespace f4m_14056cfe0
