// src/f4staging/f4blk_140c90000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140c9b170
namespace f4m_140c9b170 {
// One entry of the hash map: key, value, chain link.
struct Entry140c9b170 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140c9b170* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140c9b170 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140c9b170* sentinel;   // 10 (end of chain)

    Entry140c9b170* FUN_140c9b170(Entry140c9b170* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140c9b170* ScatterTable140c9b170::FUN_140c9b170(Entry140c9b170* entries, uint32_t hash, const uint32_t& key)
{
    Entry140c9b170* result = NULL;
    if (entries != NULL)
    {
        Entry140c9b170* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140c9b170

// @f4 0x140c9b220
namespace f4m_140c9b220 {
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

    TableEntry* FUN_140c9b220(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c9b220(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c9b220

// @f4 0x140c9b280
namespace f4m_140c9b280 {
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

    TableEntry* FUN_140c9b280(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c9b280(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace f4m_140c9b280

// @f4 0x140c9b2e0
namespace f4m_140c9b2e0 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140c9b2e0(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c9b2e0(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140c9b2e0

// @f4 0x140c9b340
namespace f4m_140c9b340 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140c9b340(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140c9b340(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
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
}   // namespace f4m_140c9b340

// @f4 0x140c9b3f0
namespace f4m_140c9b3f0 {
void FUN_141b107a0(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140c9b3f0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140c9b3f0* next;
};

struct HashMap_140c9b3f0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140c9b3f0* sentinel;
    uint64_t unk18;
    HashMapEntry_140c9b3f0* entries;
};

bool FUN_140c9b3f0(const HashMap_140c9b3f0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    FUN_141b107a0(&hash, a_key, 0);

    const HashMapEntry_140c9b3f0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140c9b3f0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140c9b3f0

// @f4 0x140c9b480
namespace f4m_140c9b480 {
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct _140c9b480_Entry {
    uint64_t val;
    _140c9b480_Entry* next;
};

struct _140c9b480_Table {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    _140c9b480_Entry* sentinel;
    uint64_t f18;
    _140c9b480_Entry* entries;

    // Looks up a 64-bit key in the scatter table and stores it on hit.
    // src: reasoned name
    bool Find_140c9b480(const uint64_t* key, uint64_t* out);
};

bool _140c9b480_Table::Find_140c9b480(const uint64_t* key, uint64_t* out) {
    uint32_t h;
    FUN_141b10830(&h, *key, 0);
    _140c9b480_Entry* found = 0;
    if (entries) {
        _140c9b480_Entry* cur = &entries[h & (capacity - 1)];
        if (cur && cur->next) {
            uint64_t k = *key;
            do {
                if (cur->val == k) {
                    found = cur;
                    break;
                }
                cur = cur->next;
            } while (cur && cur != sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *out = found->val;
    }
    return ok;
}
}   // namespace f4m_140c9b480

// @f4 0x140c9b510
namespace f4m_140c9b510 {
struct BGSScene;

struct SceneScatterEntry {
    const BGSScene* key;
    float value;
    SceneScatterEntry* next;
};

struct SceneScatterTable {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneScatterEntry* sentinel;
    uint8_t pad18[0x8];
    SceneScatterEntry* entries;
};

extern void FUN_141b10830(unsigned int* hash, uint64_t key, unsigned int seed);

struct SceneScatterTableBase {
    bool GetAtImpl(BGSScene const* const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140c9b510
bool SceneScatterTableBase::GetAtImpl(BGSScene const* const& aKey, float& aValue) const
{
    unsigned int hash;
    FUN_141b10830(&hash, (uint64_t)aKey, 0);
    SceneScatterEntry* result = 0;
    SceneScatterEntry* entries = ((const SceneScatterTable*)this)->entries;
    if (entries) {
        SceneScatterEntry* entry = &entries[hash & (((const SceneScatterTable*)this)->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ((const SceneScatterTable*)this)->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_140c9b510

// @f4 0x140c9b5b0
namespace f4m_140c9b5b0 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140c9b5b0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140c9b5b0* next;
};

struct HashMap_140c9b5b0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140c9b5b0* sentinel;
    uint64_t unk18;
    HashEntry_140c9b5b0* entries;
};

bool FUN_140c9b5b0(HashMap_140c9b5b0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_140c9b5b0* found = nullptr;
    if (map->entries) {
        HashEntry_140c9b5b0* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_140c9b5b0

// @f4 0x140c9b650
namespace f4m_140c9b650 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_140c98ea0(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_140c9b650(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_140c98ea0(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_140c9b650

// @f4 0x140c9b6f0
namespace f4m_140c9b6f0 {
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
    uint64_t field_18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);
extern void FUN_140c98f90(void* destination, uintptr_t* source);

// Looks up a key in a chained scatter table and copies the value out if it is present.
bool FUN_140c9b6f0(HashTable* table, const uint32_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[size_t(hash) & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->chainEnd);
        }
    }
    bool present = found != 0;
    if (present) {
        FUN_140c98f90(destination, &found->value);
    }
    return present;
}
}   // namespace f4m_140c9b6f0

// @f4 0x140c9b790
namespace f4m_140c9b790 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_140c9b790(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_140c9b790

// @f4 0x140c9b820
namespace f4m_140c9b820 {
extern char* DAT_145a6b0d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c9b820()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[13](value1);
    }
    return false;
}
}   // namespace f4m_140c9b820

// @f4 0x140c9b840
namespace f4m_140c9b840 {
namespace BSISoundCategoryUtils { enum FadeType { kFadeCount = 6 }; }

class BSISoundCategory
{
public:
    virtual ~BSISoundCategory();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;   // slot 6
};

class SoundCategoryFormBase
{
public:
    virtual ~SoundCategoryFormBase();
    char pad08[0x28];
};

// A set of flag bits stored in an integer of type U.
template <class E, class U>
class BSTEnumSet
{
public:
    bool IsSet(E aeFlag) const { return (uiBits & aeFlag) != 0; }

    U uiBits;
};

namespace BSISoundCategoryFlags
{
enum Flag { kMuted = 1, kMutedINI = 2, kPaused = 4, kPausedINI = 8 };
}

class BGSSoundCategory : public SoundCategoryFormBase, public BSISoundCategory
{
public:
    BGSSoundCategory* pNext;   // 0x38
    char pad40[0x30];
    BSTEnumSet<BSISoundCategoryFlags::Flag, unsigned short> kFlags;   // 0x70
};

extern BSISoundCategory* DAT_145a6b0d8;

namespace
{
class NonDialogSubCategory : public BSISoundCategory
{
public:
    virtual unsigned short GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const;

    char pad08[8];
    unsigned short usAttenuation[6];   // 0x10
    bool bFade0;
    bool bFade1;
    bool bFade2;
    bool bFade3;
};
}

// src: PC_PDB_2019 0x140c9b840
unsigned short NonDialogSubCategory::GetCategoryAttenuation(BSISoundCategoryUtils::FadeType aeType) const
{
    unsigned int uiTotal = 0;
    if (aeType < BSISoundCategoryUtils::kFadeCount)
    {
        uiTotal = usAttenuation[static_cast<unsigned int>(aeType)];
    }
    else if (aeType == BSISoundCategoryUtils::kFadeCount)
    {
        if (bFade0 || bFade2 || bFade1 || bFade3)
        {
            uiTotal = 4000;
        }
        else
        {
            const unsigned short* pIter = usAttenuation;
            const unsigned short* pEnd = pIter + 6;
            for (; pIter != pEnd; ++pIter)
                uiTotal += *pIter;
            for (BGSSoundCategory* pCategory = static_cast<BGSSoundCategory*>(DAT_145a6b0d8); uiTotal < 4000 && pCategory; pCategory = pCategory->pNext)
            {
                if (pCategory->kFlags.IsSet(BSISoundCategoryFlags::kPaused) || pCategory->kFlags.IsSet(BSISoundCategoryFlags::kMuted))
                {
                    uiTotal = 4000;
                    break;
                }
                for (unsigned int i = 0; i < 6; ++i)
                {
                    if (i > 2)
                        uiTotal += pCategory->GetCategoryAttenuation(static_cast<BSISoundCategoryUtils::FadeType>(i));
                }
            }
        }
    }
    if (uiTotal > 10000)
        return 10000;
    return static_cast<unsigned short>(uiTotal);
}
}   // namespace f4m_140c9b840

// @f4 0x140c9b940
namespace f4m_140c9b940 {
extern char* DAT_145a6b0d8;
extern float DAT_142c48d60;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_140c9b940()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[4](value1);
    }
    float value2 = DAT_142c48d60;
    return value2;
}
}   // namespace f4m_140c9b940

// @f4 0x140c9b960
namespace f4m_140c9b960 {
extern char* DAT_145a6b0d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_140c9b960()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[2](value1);
    }
    return 0.0f;
}
}   // namespace f4m_140c9b960

// @f4 0x140c9b980
namespace f4m_140c9b980 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_140c9b980(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140c9b980

// @f4 0x140c9b990
namespace f4m_140c9b990 {
int64_t FUN_140c9b990(const uint64_t *const *left,
                      const uint64_t *const *right) {
  return *right - *left;
}
}   // namespace f4m_140c9b990

// @f4 0x140c9b9a0
namespace f4m_140c9b9a0 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry_140c9b9a0 { uint64_t key; ScatterEntry_140c9b9a0* next; };

struct ScatterTable_140c9b9a0 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_140c9b9a0* sentinel;
    uint8_t pad18[8];
    ScatterEntry_140c9b9a0* entries;

    __forceinline ScatterEntry_140c9b9a0* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        ScatterEntry_140c9b9a0* result = 0;
        if (entries) {
            ScatterEntry_140c9b9a0* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c9b9a0 {
    uint8_t pad0[0x8];
    ScatterTable_140c9b9a0 table;
};

// src: reasoned name (hash-set membership test)
bool ScatterSetContains_140c9b9a0(Owner_140c9b9a0* owner, const uint64_t& key)
{
    return owner->table.find(key) ? true : false;
}
}   // namespace f4m_140c9b9a0

// @f4 0x140c9ba30
namespace f4m_140c9ba30 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140c9ba30 { uint32_t key; Entry_140c9ba30* next; };

struct Table_140c9ba30 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140c9ba30* sentinel;
    uint8_t pad18[0x8];
    Entry_140c9ba30* entries;

    __forceinline Entry_140c9ba30* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_140c9ba30* result = 0;
        if (entries) {
            Entry_140c9ba30* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140c9ba30 {
    uint8_t pad0[0x8];
    Table_140c9ba30 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_140c9ba30(Owner_140c9ba30* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_140c9ba30

// @f4 0x140c9bad0
namespace f4m_140c9bad0 {
extern char* DAT_145a6b0d8;
extern float DAT_142c5442c;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
float FUN_140c9bad0()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value3 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<float (***)(char*)>(value1))[12](value1);
    }
    float value2 = DAT_142c5442c;
    return value2;
}
}   // namespace f4m_140c9bad0

// @f4 0x140c9baf0
namespace f4m_140c9baf0 {
// BSTScatterTableEntry<uint, BSSoundHandle*>: one slot of the hash table.
struct UintBSSoundHandleEntry {
    uint32_t key;
    void* value;
    UintBSSoundHandleEntry* next;
};

// BSTScatterTableKernel for keys uint and values BSSoundHandle*: the counts of a hash table.
struct UintBSSoundHandleEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSSoundHandleEntry* GetNewEntry(UintBSSoundHandleEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSSoundHandleEntry* UintBSSoundHandleEntryKernel::GetNewEntry(UintBSSoundHandleEntry* entries)
{
    UintBSSoundHandleEntry* entry = nullptr;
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
}   // namespace f4m_140c9baf0

// @f4 0x140c9bb50
namespace f4m_140c9bb50 {
struct HashEntry_140c9bb50
{
    uint64_t value;     // 00
    HashEntry_140c9bb50* next;    // 08
};

struct HashTable_140c9bb50
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c9bb50* FUN_140c9bb50(HashTable_140c9bb50* table, HashEntry_140c9bb50* entries)
{
    HashEntry_140c9bb50* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c9bb50* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c9bb50

// @f4 0x140c9bba0
namespace f4m_140c9bba0 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_140c9bba0(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_140c9bba0(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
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
}   // namespace f4m_140c9bba0

// @f4 0x140c9bc00
namespace f4m_140c9bc00 {
// BSTScatterTableEntry<BGSScene*, float>: one slot of the hash table.
struct BGSSceneFloatEntry {
    void* key;
    float value;
    BGSSceneFloatEntry* next;
};

// BSTScatterTableKernel for keys BGSScene* and values float: the counts of a hash table.
struct BGSSceneFloatEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSSceneFloatEntry* GetNewEntry(BGSSceneFloatEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSSceneFloatEntry* BGSSceneFloatEntryKernel::GetNewEntry(BGSSceneFloatEntry* entries)
{
    BGSSceneFloatEntry* entry = nullptr;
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
}   // namespace f4m_140c9bc00

// @f4 0x140c9bc60
namespace f4m_140c9bc60 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* FUN_140c9bc60(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_140c9bc60

// @f4 0x140c9bcc0
namespace f4m_140c9bcc0 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<`anonymous_namespace'::ChildMarkerSet,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerAnonymous_namespace_ChildMarkerSetBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_140c9bcc0

// @f4 0x140c9bd20
namespace f4m_140c9bd20 {
// BSTScatterTableEntry<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>>, BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry {
    uint32_t key;
    void* value;
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5>> and values BSTSmartPointer<TESAudio::`anonymous_namespace'::RepeaterData,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSPointerHandleTESObjectREFRBSUntypedPointerHandle215BSTSmartPointerTESAudio_Anonymous_namespace_RepeaterDataBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_140c9bd20

// @f4 0x140c9bd80
namespace f4m_140c9bd80 {
struct HashEntry_140c9bd80
{
    uint64_t value;     // 00
    HashEntry_140c9bd80* next;    // 08
};

struct HashTable_140c9bd80
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140c9bd80* FUN_140c9bd80(HashTable_140c9bd80* table, HashEntry_140c9bd80* entries)
{
    HashEntry_140c9bd80* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140c9bd80* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140c9bd80

// @f4 0x140c9bdd0
namespace f4m_140c9bdd0 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140c9bdd0(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c9bdd0

// @f4 0x140c9bdf0
namespace f4m_140c9bdf0 {
// FUN_140c9bdf0: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9bdf0 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9bdf0(const Entry_140c9bdf0* a_it, const Entry_140c9bdf0* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9bdf0* FUN_140c9bdf0(Entry_140c9bdf0* a_begin, Entry_140c9bdf0* a_end)
{
    while (IsEmpty_140c9bdf0(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9bdf0

// @f4 0x140c9be10
namespace f4m_140c9be10 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140c9be10(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c9be10

// @f4 0x140c9be30
namespace f4m_140c9be30 {
// FUN_140c9be30: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9be30 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9be30(const Entry_140c9be30* a_it, const Entry_140c9be30* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9be30* FUN_140c9be30(Entry_140c9be30* a_begin, Entry_140c9be30* a_end)
{
    while (IsEmpty_140c9be30(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9be30

// @f4 0x140c9be50
namespace f4m_140c9be50 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_140c9be50(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_140c9be50

// @f4 0x140c9be70
namespace f4m_140c9be70 {
// FUN_140c9be70: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_140c9be70 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_140c9be70(const Entry_140c9be70* a_it, const Entry_140c9be70* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_140c9be70* FUN_140c9be70(Entry_140c9be70* a_begin, Entry_140c9be70* a_end)
{
    while (IsEmpty_140c9be70(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_140c9be70

// @f4 0x140c9be90
namespace f4m_140c9be90 {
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
    uint64_t unk60;
    uint64_t unk68;
    void* unk70;
};

void* FUN_140c9be90(UnkObject* self) {
    return self->unk70;
}
}   // namespace f4m_140c9be90

// @f4 0x140c9bea0
namespace f4m_140c9bea0 {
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
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    void* unk78;
};

void* FUN_140c9bea0(UnkObject* self) {
    return self->unk78;
}
}   // namespace f4m_140c9bea0

// @f4 0x140c9beb0
namespace f4m_140c9beb0 {
extern char* DAT_145a6b0d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FUN_140c9beb0()
{
    char* value1 = DAT_145a6b0d8;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        return (*reinterpret_cast<bool (***)(char*)>(value1))[14](value1);
    }
    return false;
}
}   // namespace f4m_140c9beb0

// @f4 0x140c9bfb0
namespace f4m_140c9bfb0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140c9bfb0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140c9bfb0

// @f4 0x140c9bfd0
namespace f4m_140c9bfd0 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_140c9bfd0(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_140c9bfd0
