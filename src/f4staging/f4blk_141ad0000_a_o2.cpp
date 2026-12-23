// src/f4staging/f4blk_141ad0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x141ada0b0
namespace f4m_141ada0b0 {
struct RefObj_141ada0b0 {
    volatile long refCount;
};

struct SmartPtr_141ada0b0;
extern "C" {
void FUN_141ae1100(RefObj_141ada0b0* obj, uint32_t flags);
}

struct SmartPtr_141ada0b0 {
    RefObj_141ada0b0* ptr;
    __forceinline SmartPtr_141ada0b0& operator=(const SmartPtr_141ada0b0& other) {
        RefObj_141ada0b0* old = ptr;
        RefObj_141ada0b0* p = other.ptr;
        if (p != old) {
            if (p) { _InterlockedIncrement(&p->refCount); }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                FUN_141ae1100(old, 1);
            }
        }
        return *this;
    }
    SmartPtr_141ada0b0(const SmartPtr_141ada0b0& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ada0b0 {
    uint32_t key;
    SmartPtr_141ada0b0 value;
    ScatterEntry_141ada0b0* next;
    ScatterEntry_141ada0b0(const uint32_t& newKey, const SmartPtr_141ada0b0& newValue, ScatterEntry_141ada0b0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada0b0;
extern ScatterEntry_141ada0b0* FUN_141ae46e0(ScatterTable_141ada0b0* table, ScatterEntry_141ada0b0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ada0b0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada0b0* sentinel;
    bool SetAt(ScatterEntry_141ada0b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada0b0* value);
};

// src: PC_PDB_2019 0x141ada0b0
bool ScatterTable_141ada0b0::SetAt(ScatterEntry_141ada0b0* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada0b0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada0b0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada0b0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada0b0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141ada0b0* freeEntry = FUN_141ae46e0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_141ada0b0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada0b0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada0b0), entry, sizeof(ScatterEntry_141ada0b0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada0b0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada0b0

// @f4 0x141ada270
namespace f4m_141ada270 {
struct RefObj_141ada270 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_141ada270 {
    RefObj_141ada270* ptr;

    __forceinline SmartPtr_141ada270& operator=(const SmartPtr_141ada270& other) {
        RefObj_141ada270* old = ptr;
        RefObj_141ada270* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_141ada270(const SmartPtr_141ada270& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ada270 {
    uint32_t key;
    SmartPtr_141ada270 value;
    ScatterEntry_141ada270* next;

    ScatterEntry_141ada270(const uint32_t& newKey, const SmartPtr_141ada270& newValue, ScatterEntry_141ada270* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada270;
extern ScatterEntry_141ada270* FUN_141ae4740(ScatterTable_141ada270* table, ScatterEntry_141ada270* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ada270 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada270* sentinel;

    bool SetAt(ScatterEntry_141ada270* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada270* value);
};

// src: PC_PDB_2019 0x141ada270
bool ScatterTable_141ada270::SetAt(ScatterEntry_141ada270* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141ada270* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada270* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada270(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada270* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141ada270* freeEntry = FUN_141ae4740(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_141ada270* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada270(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada270), entry, sizeof(ScatterEntry_141ada270));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada270(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada270

// @f4 0x141ada450
namespace f4m_141ada450 {
struct NiRefObj_141ada450 {
    virtual ~NiRefObj_141ada450();
    virtual void DeleteThis();
    volatile long refCount;
};

struct NiPtr_141ada450 {
    NiRefObj_141ada450* ptr;

    __forceinline NiPtr_141ada450& operator=(const NiPtr_141ada450& other) {
        NiRefObj_141ada450* old = ptr;
        NiRefObj_141ada450* p = other.ptr;
        if (old != p) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                old->DeleteThis();
            }
        }
        return *this;
    }

    NiPtr_141ada450(const NiPtr_141ada450& other) : ptr(other.ptr) {
        NiRefObj_141ada450* p = other.ptr;
        if (p) {
            _InterlockedIncrement(&p->refCount);
        }
        ptr = p;
    }
};

struct ScatterEntry_141ada450 {
    uint32_t key;
    NiPtr_141ada450 value;
    ScatterEntry_141ada450* next;

    ScatterEntry_141ada450(const uint32_t& newKey, const NiPtr_141ada450& newValue, ScatterEntry_141ada450* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada450;
extern ScatterEntry_141ada450* FUN_141ae47a0(ScatterTable_141ada450* table, ScatterEntry_141ada450* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141ada450 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada450* sentinel;

    bool SetAt(ScatterEntry_141ada450* entries, uint32_t hash, const uint32_t* key, const NiPtr_141ada450* value);
};

// src: PC_PDB_2019 0x141ada450
bool ScatterTable_141ada450::SetAt(ScatterEntry_141ada450* entries, uint32_t hash, const uint32_t* key, const NiPtr_141ada450* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada450* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada450(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada450* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141ada450* freeEntry = FUN_141ae47a0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_141ada450* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada450(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada450), entry, sizeof(ScatterEntry_141ada450));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada450(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada450

// @f4 0x141ada620
namespace f4m_141ada620 {
struct RefObj_141ada620 {
    volatile long refCount;
};

struct SmartPtr_141ada620 {
    RefObj_141ada620* ptr;
    SmartPtr_141ada620(const SmartPtr_141ada620& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141ada620 {
    uint64_t key;
    SmartPtr_141ada620 value;
    ScatterEntry_141ada620* next;
    ScatterEntry_141ada620(const uint64_t& newKey, const SmartPtr_141ada620& newValue, ScatterEntry_141ada620* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141ada620;
extern ScatterEntry_141ada620* FUN_141ae4800(ScatterTable_141ada620* table, ScatterEntry_141ada620* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void FUN_141adf640(SmartPtr_141ada620* dst, const SmartPtr_141ada620* src);

struct ScatterTable_141ada620 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141ada620* sentinel;
    bool SetAt(ScatterEntry_141ada620* entries, uint32_t hash, const uint64_t* key, const SmartPtr_141ada620* value);
};

// src: PC_PDB_2019 0x141ada620
bool ScatterTable_141ada620::SetAt(ScatterEntry_141ada620* entries, uint32_t hash, const uint64_t* key, const SmartPtr_141ada620* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141ada620* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141ada620(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141ada620* cur = entry;
            do {
                if (cur->key == *key) {
                    FUN_141adf640(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_141ada620* freeEntry = FUN_141ae4800(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141ada620* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141ada620(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141ada620), entry, sizeof(ScatterEntry_141ada620));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141ada620(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada620

// @f4 0x141ada7c0
namespace f4m_141ada7c0 {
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

extern HashEntry* FUN_141ae4860(HashTable* table, HashEntry* entries);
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
bool FUN_141ada7c0(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_141ae4860(table, entries);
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
}   // namespace f4m_141ada7c0

// @f4 0x141ada930
namespace f4m_141ada930 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* FUN_141ae48c0(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool FUN_141ada930(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::FUN_141ada930(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = FUN_141ae48c0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141ada930

// @f4 0x141adac40
namespace f4m_141adac40 {
struct RefObj_141adac40 {
    volatile long refCount;
};

extern "C" {
extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(MemoryManager* mm, uint32_t* state);

}

struct SmartPtr_141adac40 {
    RefObj_141adac40* ptr;

    __forceinline SmartPtr_141adac40& operator=(const SmartPtr_141adac40& other) {
        RefObj_141adac40* old = ptr;
        RefObj_141adac40* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                DAT_1438cc980.Deallocate(old, false);
            }
        }
        return *this;
    }

    SmartPtr_141adac40(const SmartPtr_141adac40& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry_141adac40 {
    uint32_t key;
    SmartPtr_141adac40 value;
    ScatterEntry_141adac40* next;

    ScatterEntry_141adac40(const uint32_t& newKey, const SmartPtr_141adac40& newValue, ScatterEntry_141adac40* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141adac40;
extern ScatterEntry_141adac40* FUN_141ae4970(ScatterTable_141adac40* table, ScatterEntry_141adac40* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_141adac40 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141adac40* sentinel;

    bool SetAt(ScatterEntry_141adac40* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141adac40* value);
};

// src: PC_PDB_2019 0x141adac40
bool ScatterTable_141adac40::SetAt(ScatterEntry_141adac40* entries, uint32_t hash, const uint32_t* key, const SmartPtr_141adac40* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141adac40* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141adac40(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141adac40* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141adac40* freeEntry = FUN_141ae4970(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_141adac40* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141adac40(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141adac40), entry, sizeof(ScatterEntry_141adac40));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141adac40(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141adac40

// @f4 0x141adae20
namespace f4m_141adae20 {
struct Arg;
void FUN_141ad87c0(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_141adae20(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_141ad87c0(a, b, c, d, false);
}
}   // namespace f4m_141adae20

// @f4 0x141adae40
namespace f4m_141adae40 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141ad98e0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6760(Object* object);

// Retries an operation until it succeeds.
void FUN_141adae40(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141ad98e0(object, object->field_20, value, id, arg, extra))
        FUN_141ae6760(object);
}
}   // namespace f4m_141adae40

// @f4 0x141adaed0
namespace f4m_141adaed0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141ad9a50(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6870(Object* object);

// Retries an operation until it succeeds.
void FUN_141adaed0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141ad9a50(object, object->field_20, value, id, arg, extra))
        FUN_141ae6870(object);
}
}   // namespace f4m_141adaed0

// @f4 0x141adaf60
namespace f4m_141adaf60 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141ad9bc0(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6980(Object* object);

// Retries an operation until it succeeds.
void FUN_141adaf60(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141ad9bc0(object, object->field_20, value, id, arg, extra))
        FUN_141ae6980(object);
}
}   // namespace f4m_141adaf60

// @f4 0x141adaff0
namespace f4m_141adaff0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void FUN_141b107a0(Key* key, uint32_t id, uint32_t flag);
bool FUN_141ad9d30(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void FUN_141ae6a90(Object* object);

// Retries an operation until it succeeds.
void FUN_141adaff0(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    FUN_141b107a0(&key, *id, 0);
    uint32_t value = key.value;
    while (!FUN_141ad9d30(object, object->field_20, value, id, arg, extra))
        FUN_141ae6a90(object);
}
}   // namespace f4m_141adaff0
