// src/f4staging/f4blk_1412f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1412fc3b0
namespace f4m_1412fc3b0 {
struct RefObj_1412fc3b0 {
    volatile long refCount;
};

struct SmartPtr_1412fc3b0 {
    RefObj_1412fc3b0* ptr;
    SmartPtr_1412fc3b0(const SmartPtr_1412fc3b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412fc3b0 {
    uint64_t key;
    SmartPtr_1412fc3b0 value;
    ScatterEntry_1412fc3b0* next;
    ScatterEntry_1412fc3b0(const uint64_t& newKey, const SmartPtr_1412fc3b0& newValue, ScatterEntry_1412fc3b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412fc3b0;
extern ScatterEntry_1412fc3b0* FUN_141302e80(ScatterTable_1412fc3b0* table, ScatterEntry_1412fc3b0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_1412ffea0(SmartPtr_1412fc3b0* dst, const SmartPtr_1412fc3b0* src);

struct ScatterTable_1412fc3b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412fc3b0* sentinel;
    bool SetAt(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable_1412fc3b0::SetAt(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412fc3b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412fc3b0* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_1412ffea0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412fc3b0* freeEntry = FUN_141302e80(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1412fc3b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412fc3b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412fc3b0), entry, sizeof(ScatterEntry_1412fc3b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412fc3b0

// @f4 0x1412fc550
namespace f4m_1412fc550 {
struct RefObj_1412fc3b0 {
    volatile long refCount;
};

struct SmartPtr_1412fc3b0 {
    RefObj_1412fc3b0* ptr;
    SmartPtr_1412fc3b0(const SmartPtr_1412fc3b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412fc3b0 {
    uint64_t key;
    SmartPtr_1412fc3b0 value;
    ScatterEntry_1412fc3b0* next;
    ScatterEntry_1412fc3b0(const uint64_t& newKey, const SmartPtr_1412fc3b0& newValue, ScatterEntry_1412fc3b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412fc3b0;
extern ScatterEntry_1412fc3b0* FUN_141302ee0(ScatterTable_1412fc3b0* table, ScatterEntry_1412fc3b0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_141300020(SmartPtr_1412fc3b0* dst, const SmartPtr_1412fc3b0* src);

struct ScatterTable_1412fc3b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412fc3b0* sentinel;
    bool FUN_1412fc550(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable_1412fc3b0::FUN_1412fc550(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412fc3b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412fc3b0* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141300020(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412fc3b0* freeEntry = FUN_141302ee0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1412fc3b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412fc3b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412fc3b0), entry, sizeof(ScatterEntry_1412fc3b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412fc550

// @f4 0x1412fc6f0
namespace f4m_1412fc6f0 {
struct RefObj_1412fc3b0 {
    volatile long refCount;
};

struct SmartPtr_1412fc3b0 {
    RefObj_1412fc3b0* ptr;
    SmartPtr_1412fc3b0(const SmartPtr_1412fc3b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_1412fc3b0 {
    uint64_t key;
    SmartPtr_1412fc3b0 value;
    ScatterEntry_1412fc3b0* next;
    ScatterEntry_1412fc3b0(const uint64_t& newKey, const SmartPtr_1412fc3b0& newValue, ScatterEntry_1412fc3b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1412fc3b0;
extern ScatterEntry_1412fc3b0* FUN_141302f40(ScatterTable_1412fc3b0* table, ScatterEntry_1412fc3b0* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_141300120(SmartPtr_1412fc3b0* dst, const SmartPtr_1412fc3b0* src);

struct ScatterTable_1412fc3b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_1412fc3b0* sentinel;
    bool FUN_1412fc6f0(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable_1412fc3b0::FUN_1412fc6f0(ScatterEntry_1412fc3b0* entries, uint32_t hash, const uint64_t* key, const SmartPtr_1412fc3b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_1412fc3b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_1412fc3b0* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141300120(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_1412fc3b0* freeEntry = FUN_141302f40(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_1412fc3b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_1412fc3b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_1412fc3b0), entry, sizeof(ScatterEntry_1412fc3b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_1412fc3b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1412fc6f0

// @f4 0x1412fc890
namespace f4m_1412fc890 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141303820(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412fbef0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412fc890(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412fbef0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141303820(table);
    }
}
}   // namespace f4m_1412fc890

// @f4 0x1412fc920
namespace f4m_1412fc920 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141303930(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412fc050(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412fc920(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412fc050(table, table->entries, keyHash, key, value, extra)) {
        FUN_141303930(table);
    }
}
}   // namespace f4m_1412fc920

// @f4 0x1412fc9b0
namespace f4m_1412fc9b0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141303a40(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412fc200(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412fc9b0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412fc200(table, table->entries, keyHash, key, value, extra)) {
        FUN_141303a40(table);
    }
}
}   // namespace f4m_1412fc9b0

// @f4 0x1412fca40
namespace f4m_1412fca40 {
struct Table_1412fca40
{
    char pad00[0x20];
    void* entries;              // 0x20
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
bool FUN_1412fc3b0(Table_1412fca40* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void* extra);
void FUN_141303b50(Table_1412fca40* table);

static inline uint32_t Hash_1412fca40(uint64_t key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// Inserts the key, growing the table with FUN_141303b50 until the insert succeeds.
void FUN_1412fca40(Table_1412fca40* table, const uint64_t* key, void* value, void* extra)
{
    uint32_t hash = Hash_1412fca40(*key);
    while (!FUN_1412fc3b0(table, table->entries, hash, key, value, extra))
        FUN_141303b50(table);
}
}   // namespace f4m_1412fca40

// @f4 0x1412fcad0
namespace f4m_1412fcad0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141303c60(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412fc550(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412fcad0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412fc550(table, table->entries, keyHash, key, value, extra)) {
        FUN_141303c60(table);
    }
}
}   // namespace f4m_1412fcad0

// @f4 0x1412fcb60
namespace f4m_1412fcb60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141303d70(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1412fc6f0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_1412fcb60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1412fc6f0(table, table->entries, keyHash, key, value, extra)) {
        FUN_141303d70(table);
    }
}
}   // namespace f4m_1412fcb60
