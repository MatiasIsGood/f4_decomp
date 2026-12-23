// src/f4staging/f4blk_1412e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1412e1050
namespace f4m_1412e1050 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1412def60(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e1050(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412def60(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1412e1050

// @f4 0x1412e11a0
namespace f4m_1412e11a0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1412defc0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e11a0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412defc0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1412e11a0

// @f4 0x1412e12f0
namespace f4m_1412e12f0 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1412df020(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e12f0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412df020(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1412e12f0

// @f4 0x1412e1440
namespace f4m_1412e1440 {
struct ScatterEntry
{
    uint32_t key;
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

extern ScatterEntry* FUN_1412df080(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1412e1440(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1412df080(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_1412e1440

// @f4 0x1412e1590
namespace f4m_1412e1590 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1590
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412da000(HashMap_1412e1590* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412df790(HashMap_1412e1590* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e1590(HashMap_1412e1590* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412da000(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412df790(map);
    }
}
}   // namespace f4m_1412e1590

// @f4 0x1412e1620
namespace f4m_1412e1620 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1620
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412da1e0(HashMap_1412e1620* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412df8a0(HashMap_1412e1620* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e1620(HashMap_1412e1620* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412da1e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412df8a0(map);
    }
}
}   // namespace f4m_1412e1620

// @f4 0x1412e16b0
namespace f4m_1412e16b0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e16b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412da370(HashMap_1412e16b0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412df9b0(HashMap_1412e16b0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e16b0(HashMap_1412e16b0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412da370(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412df9b0(map);
    }
}
}   // namespace f4m_1412e16b0

// @f4 0x1412e1740
namespace f4m_1412e1740 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1740
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412da500(HashMap_1412e1740* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412dfac0(HashMap_1412e1740* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e1740(HashMap_1412e1740* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412da500(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412dfac0(map);
    }
}
}   // namespace f4m_1412e1740

// @f4 0x1412e17d0
namespace f4m_1412e17d0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e17d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412da6e0(HashMap_1412e17d0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412dfbd0(HashMap_1412e17d0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e17d0(HashMap_1412e17d0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412da6e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412dfbd0(map);
    }
}
}   // namespace f4m_1412e17d0

// @f4 0x1412e1860
namespace f4m_1412e1860 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1860
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412da870(HashMap_1412e1860* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412dfce0(HashMap_1412e1860* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e1860(HashMap_1412e1860* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412da870(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412dfce0(map);
    }
}
}   // namespace f4m_1412e1860

// @f4 0x1412e18f0
namespace f4m_1412e18f0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e18f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412daa00(HashMap_1412e18f0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412dfdf0(HashMap_1412e18f0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e18f0(HashMap_1412e18f0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412daa00(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412dfdf0(map);
    }
}
}   // namespace f4m_1412e18f0

// @f4 0x1412e1980
namespace f4m_1412e1980 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1980
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412dab90(HashMap_1412e1980* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412dff00(HashMap_1412e1980* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e1980(HashMap_1412e1980* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412dab90(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412dff00(map);
    }
}
}   // namespace f4m_1412e1980

// @f4 0x1412e1a10
namespace f4m_1412e1a10 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1412e1a10
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1412dad70(HashMap_1412e1a10* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1412e0010(HashMap_1412e1a10* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1412e1a10(HashMap_1412e1a10* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1412dad70(map, map->entries, hash, key, value, &existed))
    {
        FUN_1412e0010(map);
    }
}
}   // namespace f4m_1412e1a10

// @f4 0x1412e1cc0
namespace f4m_1412e1cc0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458cd0a0;

void FUN_14000eea0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_1412e1cc0(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14000eea0((char*)DAT_1458cd0a0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_1412e1cc0

// @f4 0x1412e1d10
namespace f4m_1412e1d10 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1412e1d10 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1412e1d10 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1412e1d10* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1412e1d10* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1412e1d10(void* context, Entry1412e1d10** item)
{
    EntryManager1412e1d10* manager = DAT_1458cd0a0;
    Entry1412e1d10* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1412e1d10

// @f4 0x1412e1d60
namespace f4m_1412e1d60 {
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
int FUN_1412e1d60(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1412e1d60

// @f4 0x1412e1d90
namespace f4m_1412e1d90 {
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
int FUN_1412e1d90(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1412e1d90

// @f4 0x1412e1dc0
namespace f4m_1412e1dc0 {
class BGSBaseAlias;
class BGSRefAlias;
class BGSRefCollectionAlias;
extern BGSBaseAlias *FUN_1412e4b20(unsigned short, unsigned);
extern const BGSBaseAlias *FUN_1405f4950(const BGSBaseAlias *);
extern BGSRefCollectionAlias *FUN_1402ac990(BGSBaseAlias *);
extern BGSRefAlias *FUN_140576c80(BGSBaseAlias *);
extern int FUN_140152c60(unsigned);
extern bool FUN_1403f3850(int);

namespace GameScript {
class HandlePolicy {
public:
    virtual ~HandlePolicy();
    virtual bool HandleIsType(unsigned, unsigned __int64) const;
    virtual bool GetHandleType(unsigned __int64, unsigned &) const;
    virtual bool IsHandleLoaded(unsigned __int64) const;
    virtual bool IsHandleObjectAvailable(unsigned __int64) const;
    virtual bool ShouldAttemptToCleanHandle(unsigned __int64) const;
    virtual unsigned __int64 EmptyHandle() const;
};
}

enum ScriptFormType {
    keyword = 4,
    locationRefType = 5,
    activator = 0x1b,
    talkingActivator = 0x1c,
    flora = 0x29,
    furniture = 0x2a,
    miscItem = 0x23,
    key = 0x2f,
    constructibleObject = 0x8f,
    soulGem = 0x36,
    staticObject = 0x24,
    movableStatic = 0x26,
    reference = 0x40,
    baseAlias = 0xa0,
    refAlias = 0xa1,
    locationAlias = 0xa2,
    refCollectionAlias = 0xa5,
    activeEffect = 0xa3,
    inputEnableLayer = 0xa4
};

// src: PC_PDB_2019 0x1412e1dc0
bool GameScript::HandlePolicy::HandleIsType(unsigned auiType, unsigned __int64 auiHandle) const
{
    bool matches = false;
    if (auiHandle != EmptyHandle()) {
        if (auiType == ~0u) {
            matches = true;
        } else {
            unsigned short kind = static_cast<unsigned short>(auiHandle >> 48);
            if (kind == 0) {
                unsigned short aliasID = static_cast<unsigned short>(auiHandle >> 32);
                bool hasAlias = aliasID != 0xffff;
                if (auiType != baseAlias) {
                    if (auiType == refAlias || auiType == locationAlias || auiType == refCollectionAlias) {
                        if (hasAlias) {
                            BGSBaseAlias *alias = FUN_1412e4b20(aliasID, static_cast<unsigned>(auiHandle));
                            if (alias) {
                                if (auiType == locationAlias)
                                    matches = FUN_1405f4950(alias) != 0;
                                else if (auiType == refCollectionAlias)
                                    matches = FUN_1402ac990(alias) != 0;
                                else if (auiType == refAlias)
                                    matches = FUN_140576c80(alias) != 0;
                            }
                        }
                    } else if (auiType != activeEffect && auiType != inputEnableLayer) {
                        if (auiType == 0) {
                            matches = !hasAlias;
                        } else if (!hasAlias) {
                            int form = FUN_140152c60(static_cast<unsigned>(auiHandle));
                            matches = static_cast<unsigned>(form) == auiType;
                            if (!matches) {
                                switch (auiType) {
                                case keyword: matches = form == locationRefType; break;
                                case activator: matches = form == talkingActivator || form == flora || form == furniture; break;
                                case miscItem: matches = form == key || form == constructibleObject || form == soulGem; break;
                                case staticObject: matches = form == movableStatic; break;
                                case reference: matches = FUN_1403f3850(form); break;
                                }
                            }
                        }
                    }
                } else {
                    matches = hasAlias;
                }
            } else if (kind == 1) {
                matches = auiType == 0 || auiType == reference;
            } else if (kind == 2) {
                matches = auiType == activeEffect;
            } else if (kind == 3) {
                matches = auiType == inputEnableLayer;
            }
        }
    }
    return matches;
}
}   // namespace f4m_1412e1dc0
