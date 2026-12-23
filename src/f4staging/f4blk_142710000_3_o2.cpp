// src/f4staging/f4blk_142710000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>

// @f4 0x1427137c0
namespace f4m_1427137c0 {
struct FixedStr_1427137c0 {
    void* pData;
};

struct RefObj_1427137c0 {
    volatile long refCount;
};

struct SmartPtr_1427137c0 {
    RefObj_1427137c0* ptr;
    __forceinline SmartPtr_1427137c0(const SmartPtr_1427137c0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void FUN_141b41d70(FixedStr_1427137c0* dst, const FixedStr_1427137c0* src);
void FUN_1427159f0(SmartPtr_1427137c0* dst, const SmartPtr_1427137c0* src);
}

struct ScatterEntry_1427137c0;
extern "C" void FUN_1427166a0(ScatterEntry_1427137c0* dst, ScatterEntry_1427137c0* next, const FixedStr_1427137c0* key, const SmartPtr_1427137c0* value);

struct ScatterEntry_1427137c0 {
    FixedStr_1427137c0 key;
    SmartPtr_1427137c0 value;
    ScatterEntry_1427137c0* next;

    __forceinline ScatterEntry_1427137c0(ScatterEntry_1427137c0* nextEntry, const FixedStr_1427137c0& newKey, const SmartPtr_1427137c0& newValue)
        : value(newValue) {
        FUN_141b41d70(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap_1427137c0 {
    void* pData;
    __forceinline FixedStrWrap_1427137c0(const FixedStrWrap_1427137c0& o) {
        FUN_141b41d70((FixedStr_1427137c0*)this, (const FixedStr_1427137c0*)&o);
    }
};

struct ScatterEntryB_1427137c0 {
    FixedStrWrap_1427137c0 key;
    SmartPtr_1427137c0 value;
    ScatterEntryB_1427137c0* next;

    __forceinline ScatterEntryB_1427137c0(ScatterEntryB_1427137c0* nextEntry, const FixedStrWrap_1427137c0& newKey, const SmartPtr_1427137c0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_1427137c0;
extern ScatterEntryB_1427137c0* FUN_142716e70(ScatterTable_1427137c0* table, ScatterEntryB_1427137c0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_1427137c0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB_1427137c0* sentinel;
    bool SetAt(ScatterEntryB_1427137c0* entries, uint32_t hash, const FixedStrWrap_1427137c0* key, const SmartPtr_1427137c0* value);
};

// src: PC_PDB_2019 0x1427137c0
bool ScatterTable_1427137c0::SetAt(ScatterEntryB_1427137c0* entries, uint32_t hash, const FixedStrWrap_1427137c0* key, const SmartPtr_1427137c0* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB_1427137c0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB_1427137c0(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB_1427137c0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    FUN_1427159f0(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB_1427137c0* freeEntry = FUN_142716e70(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntryB_1427137c0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1427166a0((ScatterEntry_1427137c0*)freeEntry, (ScatterEntry_1427137c0*)entry->next, (const FixedStr_1427137c0*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB_1427137c0), entry, sizeof(ScatterEntryB_1427137c0));
                        home->next = freeEntry;
                        FUN_1427166a0((ScatterEntry_1427137c0*)entry, (ScatterEntry_1427137c0*)sentinel, (const FixedStr_1427137c0*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_1427137c0

// @f4 0x142713940
namespace f4m_142713940 {
struct FixedStr_142713940;
extern "C" void FUN_141b41d70(FixedStr_142713940* dst, const FixedStr_142713940* src);
struct FixedStr_142713940 {
    void* pData;
    __forceinline FixedStr_142713940(const FixedStr_142713940& o) { FUN_141b41d70(this, &o); }
};
struct RefObj_142713940 {
    uint64_t unk00;
    volatile long refCount;
};
struct ValT_142713940 {
    RefObj_142713940* ptr;
    __forceinline ValT_142713940(const ValT_142713940& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142713940;
extern "C" void FUN_142716650(ScatterEntry_142713940* dst, ScatterEntry_142713940* next, const FixedStr_142713940* key, const ValT_142713940* value);

struct ScatterEntry_142713940 {
    FixedStr_142713940 key;
    ValT_142713940 value;
    ScatterEntry_142713940* next;
    __forceinline ScatterEntry_142713940(ScatterEntry_142713940* nextEntry, const FixedStr_142713940& newKey, const ValT_142713940& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142713940;
extern ScatterEntry_142713940* FUN_142716e10(ScatterTable_142713940* table, ScatterEntry_142713940* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142713940 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142713940* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142713940* entries, uint32_t hash, const FixedStr_142713940* key, const ValT_142713940* value);
};

// src: PC_PDB_2019 0x142713940
int ScatterTable_142713940::SetAtIfNotPresent(ScatterEntry_142713940* entries, uint32_t hash, const FixedStr_142713940* key, const ValT_142713940* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142713940* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142713940(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142713940* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142713940* freeEntry = FUN_142716e10(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142713940* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_142716650(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142713940), entry, sizeof(ScatterEntry_142713940));
                        home->next = freeEntry;
                        FUN_142716650(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142713940

// @f4 0x142713ab0
namespace f4m_142713ab0 {
struct FixedStr_142713ab0;
extern "C" void FUN_141b41d70(FixedStr_142713ab0* dst, const FixedStr_142713ab0* src);
struct FixedStr_142713ab0 {
    void* pData;
    __forceinline FixedStr_142713ab0(const FixedStr_142713ab0& o) { FUN_141b41d70(this, &o); }
};
struct RefObj_142713ab0 {
    uint64_t unk00;
    volatile long refCount;
};
struct ValT_142713ab0 {
    RefObj_142713ab0* ptr;
    __forceinline ValT_142713ab0(const ValT_142713ab0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_142713ab0;
extern "C" void FUN_1427166f0(ScatterEntry_142713ab0* dst, ScatterEntry_142713ab0* next, const FixedStr_142713ab0* key, const ValT_142713ab0* value);

struct ScatterEntry_142713ab0 {
    FixedStr_142713ab0 key;
    ValT_142713ab0 value;
    ScatterEntry_142713ab0* next;
    __forceinline ScatterEntry_142713ab0(ScatterEntry_142713ab0* nextEntry, const FixedStr_142713ab0& newKey, const ValT_142713ab0& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_142713ab0;
extern ScatterEntry_142713ab0* FUN_142716ed0(ScatterTable_142713ab0* table, ScatterEntry_142713ab0* entries);
extern void FUN_141b10830(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable_142713ab0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142713ab0* sentinel;
    int SetAtIfNotPresent(ScatterEntry_142713ab0* entries, uint32_t hash, const FixedStr_142713ab0* key, const ValT_142713ab0* value);
};

// src: PC_PDB_2019 0x142713ab0
int ScatterTable_142713ab0::SetAtIfNotPresent(ScatterEntry_142713ab0* entries, uint32_t hash, const FixedStr_142713ab0* key, const ValT_142713ab0* value) {
    int result = 0;
    if (entries) {
        ScatterEntry_142713ab0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_142713ab0(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry_142713ab0* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_142713ab0* freeEntry = FUN_142716ed0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key.pData, 0);
                    ScatterEntry_142713ab0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        FUN_1427166f0(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142713ab0), entry, sizeof(ScatterEntry_142713ab0));
                        home->next = freeEntry;
                        FUN_1427166f0(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142713ab0

// @f4 0x142713c20
namespace f4m_142713c20 {
void FUN_141b10830(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_140bc0110_142713c20
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int FUN_142713940(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void FUN_142717260();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool FUN_142713c20(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_140bc0110_142713c20::FUN_142713c20(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = FUN_142713940(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        FUN_142717260();
        result = FUN_142713940(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace f4m_142713c20

// @f4 0x142713cc0
namespace f4m_142713cc0 {
struct HashEntry;
struct HashValue;
struct InternedName
{
    const char* text;
};

struct NameTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;

    bool FUN_142713cc0(const InternedName& key, const HashValue& value, HashEntry** result);
};

void FUN_141b10830(uint32_t* hash, const char* key, uint32_t seed);
int32_t FUN_142713ab0(NameTable* table, HashEntry* entries, uint32_t hash, const InternedName& key, const HashValue& value, HashEntry** result);
void FUN_142717400(NameTable* table);

bool NameTable::FUN_142713cc0(const InternedName& key, const HashValue& value, HashEntry** result)
{
    uint32_t hashOutput;
    FUN_141b10830(&hashOutput, key.text, 0);
    const uint32_t hash = hashOutput;
    int32_t status = FUN_142713ab0(this, entries, hash, key, value, result);
    while (!status)
    {
        FUN_142717400(this);
        status = FUN_142713ab0(this, entries, hash, key, value, result);
    }
    return status == 1;
}
}   // namespace f4m_142713cc0

// @f4 0x142713d60
namespace f4m_142713d60 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_142717330(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_1427137c0(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_142713d60(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1427137c0(table, table->entries, keyHash, key, value, extra)) {
        FUN_142717330(table);
    }
}
}   // namespace f4m_142713d60
