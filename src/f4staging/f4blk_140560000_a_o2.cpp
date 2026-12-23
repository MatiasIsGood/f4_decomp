// src/f4staging/f4blk_140560000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x14056a030
namespace f4m_14056a030 {
void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_14056a030
{
    uint64_t key;
    uint64_t value;
    HashEntry_14056a030* next;
};

struct HashMap_14056a030
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_14056a030* sentinel;
    uint64_t unk18;
    HashEntry_14056a030* entries;
};

bool FUN_14056a030(HashMap_14056a030* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    HashEntry_14056a030* found = nullptr;
    if (map->entries) {
        HashEntry_14056a030* entry = &map->entries[hash & (map->capacity - 1)];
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
}   // namespace f4m_14056a030

// @f4 0x14056a0d0
namespace f4m_14056a0d0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class BGSKeyword;

const ENUM_FORM_ID kKYWD = static_cast<ENUM_FORM_ID>(0x04);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<BGSKeyword, kKYWD>*)
{
    return kKYWD;
}
}   // namespace f4m_14056a0d0

// @f4 0x14056a0e0
namespace f4m_14056a0e0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14056a0e0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056a0e0

// @f4 0x14056a0f0
namespace f4m_14056a0f0 {
// One bucket of a chained scatter table: the key, its value, and the link to the next
// bucket holding a colliding key. A null link marks the bucket as free.
struct ScatterTableEntry {
    uint64_t key;              // +0x00
    uint64_t value;            // +0x08
    ScatterTableEntry* next;   // +0x10
};

// Header of a chained scatter table: the bucket count, how many buckets are still free,
// the cursor the free-bucket scan starts from, the end-of-chain marker and the buckets.
// src: reasoned name (the find, insert and grow routines next to this one share the layout)
struct ScatterTable {
    uint32_t unk00;               // +0x00
    uint32_t bucketCount;         // +0x04: power-of-two bucket count
    uint32_t freeCount;           // +0x08: buckets still free
    uint32_t freeCursor;          // +0x0C: where the free-bucket scan starts
    ScatterTableEntry* chainEnd;  // +0x10: ends every bucket chain
    uint64_t unk18;               // +0x18
    ScatterTableEntry* buckets;   // +0x20
};

// Steps the table's free cursor down through the bucket array and returns the first free
// bucket reached, or null when the table has none left. A bucket is free while its chain
// link is null.
ScatterTableEntry* FUN_14056a0f0(ScatterTable* table, ScatterTableEntry* entries)
{
    ScatterTableEntry* found = nullptr;
    uint32_t freeCount = table->freeCount;
    if (freeCount != 0) {
        uint32_t mask = table->bucketCount - 1;
        uint32_t index = table->freeCursor;
        do {
            table->freeCursor = (index - 1) & mask;
            ScatterTableEntry* entry = &entries[table->freeCursor];
            index = table->freeCursor;
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = freeCount - 1;
    }
    return found;
}
}   // namespace f4m_14056a0f0

// @f4 0x14056a150
namespace f4m_14056a150 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSKeyword;

const OBJECT_CATEGORY_TYPE kBGSKeywordObjectCategory = static_cast<OBJECT_CATEGORY_TYPE>(4);
typedef ConcreteObjectFormFactory<
    BGSKeyword, static_cast<ENUM_FORM_ID>(0x04),
    static_cast<OBJECT_TYPE>(70), kBGSKeywordObjectCategory> BGSKeywordObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_CATEGORY_TYPE GetObjectCategory(const BGSKeywordObjectFactory*)
{
    return kBGSKeywordObjectCategory;
}
}   // namespace f4m_14056a150

// @f4 0x14056a160
namespace f4m_14056a160 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14056a160(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14056a160

// @f4 0x14056a170
namespace f4m_14056a170 {
enum class ENUM_FORM_ID : int32_t;
enum class OBJECT_TYPE;
enum class OBJECT_CATEGORY_TYPE;
template <class Form, ENUM_FORM_ID ID, OBJECT_TYPE Type, OBJECT_CATEGORY_TYPE Category>
class ConcreteObjectFormFactory;
class BGSKeyword;

const OBJECT_TYPE kBGSKeywordObjectType = static_cast<OBJECT_TYPE>(70);
typedef ConcreteObjectFormFactory<
    BGSKeyword, static_cast<ENUM_FORM_ID>(0x04),
    kBGSKeywordObjectType, static_cast<OBJECT_CATEGORY_TYPE>(4)> BGSKeywordObjectFactory;

// src: RTTI and the modding community form factory interface
OBJECT_TYPE GetObjectType(const BGSKeywordObjectFactory*)
{
    return kBGSKeywordObjectType;
}
}   // namespace f4m_14056a170

// @f4 0x14056a180
namespace f4m_14056a180 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_14056a180(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_14056a180

// @f4 0x14056a210
namespace f4m_14056a210 {
// Does nothing (an empty override or callback).
void FUN_14056a210()
{
}
}   // namespace f4m_14056a210

// @f4 0x14056a220
namespace f4m_14056a220 {
// Returns the object itself.
void* FUN_14056a220(void* self) { return self; }
}   // namespace f4m_14056a220

// @f4 0x14056a230
namespace f4m_14056a230 {
// Returns the object itself.
void* FUN_14056a230(void* self) { return self; }
}   // namespace f4m_14056a230

// @f4 0x14056a240
namespace f4m_14056a240 {
extern void* DAT_143713b98;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x143713b98.
void* FUN_14056a240()
{
    return &DAT_143713b98;
}
}   // namespace f4m_14056a240

// @f4 0x14056a250
namespace f4m_14056a250 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056a250(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056a250

// @f4 0x14056a260
namespace f4m_14056a260 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14056a260(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14056a260

// @f4 0x14056a270
namespace f4m_14056a270 {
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
struct CellWorldHandleMapTag;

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
typedef BSTScatterTable<uint64_t, uint64_t, CellWorldHandleMapTag> CellWorldHandleScatterTable;

// src: reasoned
extern "C" void FUN_14056a450(
    CellWorldHandleScatterTable* table,
    CellWorldHandleScatterTable::Entry* entries,
    uint32_t hash,
    CellWorldHandleScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, CellWorldHandleMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, CellWorldHandleMapTag>::Grow() {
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
                FUN_14056a450(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14056a270

// @f4 0x14056a380
namespace f4m_14056a380 {
struct UnkTable_14056a380
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_14056a380
{
    uint64_t unk00;
    UnkTable_14056a380 table;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_1405691d0(UnkTable_14056a380* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void FUN_14056a380(UnkOwner_14056a380* owner, uint64_t* key)
{
    UnkTable_14056a380* table = &owner->table;
    uint32_t hash;
    bool result;
    FUN_141b10830(&hash, *key, 0);
    FUN_1405691d0(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_14056a380

// @f4 0x14056a3d0
namespace f4m_14056a3d0 {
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
    bool FUN_1405691d0(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool FUN_14056a3d0(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::FUN_14056a3d0(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return FUN_1405691d0(table, hash, key, removed);
}
}   // namespace f4m_14056a3d0

// @f4 0x14056a3f0
namespace f4m_14056a3f0 {
struct HashedNameTable
{
    void* header[4];
    void* buckets;
};

extern void FUN_141b10830(unsigned* hashOut, const char* name, int flags);
extern void FUN_1405691d0(HashedNameTable* table, void* buckets, unsigned hash, const char** name, bool* inserted);

// src: reasoned name, twin of 0x140610a00 (hashes the string, then inserts it into the table's buckets)
void InsertHashedName_14056a3f0(HashedNameTable* table, const char** name)
{
    unsigned hash;
    FUN_141b10830(&hash, *name, 0);
    bool inserted;
    FUN_1405691d0(table, table->buckets, hash, name, &inserted);
}
}   // namespace f4m_14056a3f0

// @f4 0x14056a450
namespace f4m_14056a450 {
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

extern HashEntry* FUN_14056a0f0(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_14056a450(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_14056a0f0(table, entries);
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
}   // namespace f4m_14056a450

// @f4 0x14056a5a0
namespace f4m_14056a5a0 {
struct HashMap_14056a5a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1405695f0(HashMap_14056a5a0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_14056a270(HashMap_14056a5a0* map);

void FUN_14056a5a0(HashMap_14056a5a0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405695f0(map, map->entries, keyHash, key, value, &result))
        FUN_14056a270(map);
}
}   // namespace f4m_14056a5a0

// @f4 0x14056a660
namespace f4m_14056a660 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int FUN_14056a660(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14056a660

// @f4 0x14056a690
namespace f4m_14056a690 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int FUN_14056a690(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14056a690

// @f4 0x14056a6c0
namespace f4m_14056a6c0 {
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;
extern const void* const DAT_142cb5488[];
extern const void* const DAT_142cb54d8[];

void FUN_141b0f450(uint64_t* manager, int* state);
void* FUN_141b0efd0(uint64_t* manager, uint64_t size, uint32_t alignment, bool aligned);

struct AliasData_14056a6c0;
AliasData_14056a6c0* FUN_14072aa00(void* memory);

// The pooled string holding the alias name.
struct AliasName_14056a6c0 {
    const char* data;
};

AliasName_14056a6c0* FUN_141b41d40(AliasName_14056a6c0* name, const char* text);

// A location alias being constructed: the base alias fields followed by the location ones.
struct LocationAlias_14056a6c0 {
    const void* dispatch;           // 0x00
    AliasName_14056a6c0 name;       // 0x08
    uint64_t unk10;                 // 0x10
    int32_t unk18;                  // 0x18
    uint32_t unk1c;                 // 0x1c
    uint16_t unk20;                 // 0x20
    uint64_t unk28;                 // 0x28
    uint64_t unk30;                 // 0x30
    uint64_t unk38;                 // 0x38
    AliasData_14056a6c0* data;      // 0x40
    int64_t unk48;                  // 0x48
    int64_t unk50;                  // 0x50
    int32_t unk58;                  // 0x58
};

LocationAlias_14056a6c0* FUN_14056a6c0(LocationAlias_14056a6c0* alias)
{
    alias->dispatch = DAT_142cb5488;
    FUN_141b41d40(&alias->name, 0);
    alias->unk10 = 0;
    alias->unk18 = -1;
    alias->unk1c = 0;
    alias->dispatch = DAT_142cb54d8;
    alias->unk20 = 0;
    alias->unk28 = 0;
    alias->unk30 = 0;
    alias->unk38 = 0;
    alias->unk48 = -1;
    alias->unk50 = -1;
    alias->unk58 = -1;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 8, 0, false);
    alias->data = memory ? FUN_14072aa00(memory) : 0;
    return alias;
}
}   // namespace f4m_14056a6c0

// @f4 0x14056a790
namespace f4m_14056a790 {
// External data declarations  // src: DECLS.txt
extern const unsigned char DAT_142cb5488[]; // BGSBaseAlias::`vftable'  src: PDB 1.10.155
extern const unsigned char DAT_142cb54d8[]; // BGSLocAlias::`vftable'   src: PDB 1.10.155
extern unsigned int DAT_1438cce00;          // MemoryManager fence      src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];       // MemoryManager instance   src: PDB 1.10.155

// Forward declarations
struct TESQuest;
struct BGSLocation;
struct BGSKeyword;

// TESCondition  // src: PDB 1.10.155
struct TESCondition {
    void* head; // +0x00
};

// Callee declarations
extern "C" BSFixedString* FUN_141b41d40(BSFixedString* a_string, const char* a_init); // BSFixedString::BSFixedString  src: PDB 1.10.155
extern "C" void FUN_141b0f450(void* a_buffer, unsigned int* a_fence);                 // MemoryManager::UpdateInitState  src: PDB 1.10.155
extern "C" void* FUN_141b0efd0(void* a_mgr, size_t a_size, unsigned int a_align, bool a_alignReq); // MemoryManager::Allocate  src: PDB 1.10.155
extern "C" TESCondition* FUN_14072aa00(TESCondition* a_cond);                         // TESCondition::TESCondition  src: PDB 1.10.155

// BGSBaseAlias  // src: PDB 1.10.155
struct BGSBaseAlias {
    const void* vftable;      // +0x00
    BSFixedString AliasName;  // +0x08
    TESQuest* pOwningQuest;   // +0x10
    uint32_t uiAliasID;       // +0x18
    uint32_t uiFlags;         // +0x1C
    uint16_t eFillType;       // +0x20
    uint16_t pad22;           // +0x22
    uint32_t pad24;           // +0x24
};

// BGSLocAlias  // src: PDB 1.10.155
struct BGSLocAlias : BGSBaseAlias {
    BGSLocation* pForcedLoc;            // +0x28
    BGSKeyword* pForcedFromAliasFilter; // +0x30
    TESQuest* pExternalQuest;           // +0x38
    TESCondition* pConditions;          // +0x40
    uint32_t uiForcedFromAlias;         // +0x48
    uint32_t uiForcedFromEvent;         // +0x4C
    uint32_t uiForcedEventData;         // +0x50
    uint32_t uiExternalAlias;           // +0x54
    uint32_t uiClosestToAlias;          // +0x58
    uint32_t pad5C;                     // +0x5C

    BGSLocAlias(TESQuest* apQuest, uint32_t aiID);
};

// BGSLocAlias::BGSLocAlias  // src: PDB 1.10.155
BGSLocAlias::BGSLocAlias(TESQuest* apQuest, uint32_t aiID)
{
    this->vftable = DAT_142cb5488;
    FUN_141b41d40(&this->AliasName, nullptr);
    this->pOwningQuest = apQuest;
    this->uiAliasID = aiID;
    this->uiForcedFromAlias = 0xFFFFFFFF;
    this->uiForcedFromEvent = 0xFFFFFFFF;
    this->uiForcedEventData = 0xFFFFFFFF;
    this->uiExternalAlias = 0xFFFFFFFF;
    this->uiClosestToAlias = 0xFFFFFFFF;
    this->vftable = DAT_142cb54d8;
    this->uiFlags = 0;
    this->eFillType = 0;
    this->pForcedLoc = nullptr;
    this->pForcedFromAliasFilter = nullptr;
    this->pExternalQuest = nullptr;

    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = FUN_141b0efd0(DAT_1438cc980, 8, 0, false);
    if (mem != nullptr) {
        this->pConditions = FUN_14072aa00((TESCondition*)mem);
    } else {
        this->pConditions = nullptr;
    }
}
}   // namespace f4m_14056a790

// @f4 0x14056a870
namespace f4m_14056a870 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

// The engine's heap, set up on first use.
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return &DAT_1438cc980;
}

struct BSFixedString;
void FUN_141b41d70(BSFixedString* string, const BSFixedString* source);

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) { FUN_141b41d70(this, &other); }

    void* data;
};

class TESQuest;

// The base of a quest's aliases.  src: RTTI
class BGSBaseAlias {
public:
    BGSBaseAlias(TESQuest* quest, uint32_t id, const BSFixedString& name)
        : aliasName(name), owningQuest(quest), aliasID(id), flags(0), fillType(0)
    {
    }

    virtual void Unknown0();

    BSFixedString aliasName;
    TESQuest* owningQuest;
    uint32_t aliasID;
    uint32_t flags;
    uint16_t fillType;
};

// The conditions an alias is filled by; an 8-byte object built on raw memory by FUN_14072aa00.
struct AliasConditions;
AliasConditions* FUN_14072aa00(AliasConditions* memory);

// A quest alias that stands for a location.  src: RTTI
class BGSLocAlias : public BGSBaseAlias {
public:
    BGSLocAlias(TESQuest* quest, uint32_t id, const BSFixedString& name);

    virtual void Unknown0();

    void* unk28;
    void* unk30;
    void* unk38;
    AliasConditions* conditions;
    int64_t unk48;
    int64_t unk50;
    int32_t unk58;
};

// src: RTTI (the two vtables this constructor installs)
BGSLocAlias::BGSLocAlias(TESQuest* quest, uint32_t id, const BSFixedString& name)
    : BGSBaseAlias(quest, id, name), unk28(0), unk30(0), unk38(0), unk48(-1), unk50(-1), unk58(-1)
{
    void* memory = FUN_141b0efd0(GetMemoryManager(), 8, 0, false);
    conditions = memory ? FUN_14072aa00(static_cast<AliasConditions*>(memory)) : 0;
}
}   // namespace f4m_14056a870

// @f4 0x14056aa90
namespace f4m_14056aa90 {
// Loads one quest alias from the plugin file, from its ALST chunk up to ALED:
// fill type, flags, forced and linked references, and the editor name.

struct TESFile
{
    uint64_t unk000[87];
    uint32_t chunkSize;          // +0x2b8
};

struct WorldCellSecondaryMapTag;

template <class Key, class Value, class Tag>
struct BSTScatterTable
{
    void Grow();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    void*    chainEnd;
    uint64_t unk18;
    void*    entries;            // +0x20
};

typedef BSTScatterTable<uint64_t, uint64_t, WorldCellSecondaryMapTag> AliasRefTable;

struct AliasConditions
{
    void* head;
};

class QuestAlias
{
public:
    bool FUN_14056aa90(TESFile* file);

    void*            vtable;
    uint64_t         name;           // +0x08
    uint64_t         unk10;
    uint32_t         unk18;
    uint32_t         flags;          // +0x1c
    uint16_t         fillType;       // +0x20
    uint16_t         unk22;
    uint32_t         unk24;
    uint64_t         locationID;     // +0x28
    uint64_t         keywordID;      // +0x30
    uint64_t         equipID;        // +0x38
    AliasConditions* conditions;     // +0x40
    uint32_t         forcedRef;      // +0x48
    uint32_t         aliasRef;       // +0x4c
    uint32_t         aliasLink;      // +0x50
    uint32_t         externalRef;    // +0x54
    uint32_t         createRef;      // +0x58
};

int32_t  FUN_1401316e0(TESFile* file);
bool     FUN_140131730(TESFile* file);
bool     FUN_1401317f0(TESFile* file, void* buffer, uint32_t size);
void     FUN_14072aa30(AliasConditions* conditions, TESFile* file);
void*    FUN_14038ad70();
uint32_t FUN_1407ed270(void* quests, uint32_t id);
uint32_t FUN_1407ed300(void* quests, uint32_t id, uint32_t link);
void     FUN_141b41e70(uint64_t* name, const char* text);
void     FUN_141b10830(uint32_t* result, void* key, uint32_t seed);
bool     FUN_14056b590(AliasRefTable* table, void* entries, uint32_t hash, void** key, uint32_t* value, uint32_t* added);
extern AliasRefTable DAT_143714138;

inline uint32_t AliasHash(void* key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

bool QuestAlias::FUN_14056aa90(TESFile* file)
{
    if (!file || FUN_1401316e0(file) != 0x534c4c41)
        return false;
    if (!FUN_140131730(file))
        return false;
    uint32_t value;
    fillType = 0;
    int32_t chunk = FUN_1401316e0(file);
    while (chunk != 0x44454c41) {
        switch (chunk) {
        case 0x41464c41:
            FUN_1401317f0(file, &forcedRef, 4);
            fillType = 2;
            break;
        case 0x41454c41:
            FUN_1401317f0(file, &externalRef, 4);
            break;
        case 0x41445443:
            FUN_14072aa30(conditions, file);
            break;
        case 0x43434c41:
            FUN_1401317f0(file, &createRef, 4);
            break;
        case 0x44464c41:
            {
                FUN_1401317f0(file, &aliasLink, 4);
                uint32_t id = aliasRef;
                if (id != 0xffffffff)
                    aliasLink = FUN_1407ed300(FUN_14038ad70(), id, aliasLink);
                else
                    aliasLink = 0xffffffff;
            }
            break;
        case 0x44494c41:
            {
                char text[0x104];
                FUN_1401317f0(file, text, 0x104);
                FUN_141b41e70(&name, text);
            }
            break;
        case 0x45464c41:
            FUN_1401317f0(file, &aliasRef, 4);
            fillType = 3;
            aliasRef = FUN_1407ed270(FUN_14038ad70(), aliasRef);
            break;
        case 0x49464c41:
            {
                uint32_t ref = 0xffffffff;
                FUN_1401317f0(file, &ref, 4);
                if (ref != 0xffffffff) {
                    void* key = this;
                    uint32_t hash = AliasHash(key);
                    while (!FUN_14056b590(&DAT_143714138, DAT_143714138.entries, hash, &key, &ref, &value))
                        DAT_143714138.Grow();
                }
            }
            break;
        case 0x4c464c41:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                locationID = value;
                fillType = 1;
            }
            break;
        case 0x4d414e42:
            flags |= 1;
            break;
        case 0x4d414e46:
            if (file->chunkSize == 4) {
                FUN_1401317f0(file, &flags, 4);
            } else {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                flags = (uint16_t)value;
            }
            break;
        case 0x4d414e4b:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                keywordID = value;
            }
            break;
        case 0x4d414e4f:
            flags |= 2;
            break;
        case 0x51454c41:
            {
                value = 0;
                FUN_1401317f0(file, &value, 4);
                equipID = value;
                fillType = 4;
            }
            break;
        }
        if (!FUN_140131730(file))
            return false;
        chunk = FUN_1401316e0(file);
    }
    if (fillType == 0 && !conditions->head)
        fillType = 1;
    return true;
}
}   // namespace f4m_14056aa90

// @f4 0x14056aec0
namespace f4m_14056aec0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct BGSLocAlias;

struct BGSLocAlias
{
    void InitItem(void* apOwner);
    uint8_t pad0[0x28];
    int m28; // +0x28
    uint8_t pad2c[0x4];
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
    uint8_t pad3c[0x4];
    void* m40; // +0x40
};

extern unsigned char DAT_1436cb140[];
extern unsigned char DAT_1436cdf48[];
extern unsigned char DAT_1436d13f0[];
extern unsigned char DAT_1436d1598[];
void* FUN_140152c90(int);
void* FUN_140153690(void*, int);
void* FUN_1401549f0(void*, void*);
void* FUN_14072aae0(void*, void*);
void* FUN_142936c62(void*, int, void*, void*, int);

// src: PC_PDB_2019 0x14056aec0
void BGSLocAlias::InitItem(void* apOwner)
{
    int tmp;
    FUN_14072aae0(this->m40, apOwner);
    tmp = this->m28;
    if (this->m28 != 0 && apOwner != 0)
    {
        void* result2 = FUN_140153690(apOwner, -1);
        FUN_1401549f0(&tmp, result2);
        void* result4 = FUN_140152c90(tmp);
        void* result5 = FUN_142936c62(result4, 0, DAT_1436cb140, DAT_1436d13f0, 0);
        (*(void**)&this->m28) = result5;
    }
    tmp = this->m30;
    if (this->m30 != 0 && apOwner != 0)
    {
        void* result6 = FUN_140153690(apOwner, -1);
        FUN_1401549f0(&tmp, result6);
        void* result8 = FUN_140152c90(tmp);
        void* result9 = FUN_142936c62(result8, 0, DAT_1436cb140, DAT_1436cdf48, 0);
        (*(void**)&this->m30) = result9;
    }
    tmp = this->m38;
    if (this->m38 != 0 && apOwner != 0)
    {
        void* result10 = FUN_140153690(apOwner, -1);
        FUN_1401549f0(&tmp, result10);
        void* result12 = FUN_140152c90(tmp);
        void* result13 = FUN_142936c62(result12, 0, DAT_1436cb140, DAT_1436d1598, 0);
        (*(void**)&this->m38) = result13;
    }
}
}   // namespace f4m_14056aec0

// @f4 0x14056aff0
namespace f4m_14056aff0 {
extern "C" void* FUN_1405dd0a0(void* self, uint32_t a);
extern "C" void FUN_1405db890(void* self, uint32_t a, void* b);
extern "C" void FUN_1405db770(void* self, void* b);

struct Cls_14056aff0 {
    void** vtbl;
    uint8_t unk08[8];
    void* unk10;
    uint32_t unk18;
    uint8_t unk1c[0x38];
    uint32_t unk54;
};

struct Sub_14056aff0 {
    uint8_t unk00[0xf4];
    uint8_t unk_f4;
};

extern "C" void FUN_14056aff0(Cls_14056aff0* self)
{
    void* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    if ((static_cast<Sub_14056aff0*>(p)->unk_f4 & 1) == 0) {
        return;
    }
    void* r = reinterpret_cast<void*(*)(void*)>(self->vtbl[4])(self);
    if (r == nullptr) {
        return;
    }
    void* rdi = nullptr;
    if ((static_cast<Sub_14056aff0*>(r)->unk_f4 & 1) != 0) {
        rdi = FUN_1405dd0a0(r, self->unk54);
    }
    void* rax = FUN_1405dd0a0(self->unk10, self->unk18);
    if (rax == rdi) {
        return;
    }
    if (rdi != nullptr) {
        FUN_1405db890(self->unk10, self->unk18, rdi);
        return;
    }
    if (rax != nullptr) {
        FUN_1405db770(self->unk10, self);
    }
}
}   // namespace f4m_14056aff0
