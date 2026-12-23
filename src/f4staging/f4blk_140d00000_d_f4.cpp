// src/f4staging/f4blk_140d00000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140d0d310
namespace f4m_140d0d310 {
struct ScatterEntry_140d0d310 {
    uint32_t key;
    uint32_t value;
    ScatterEntry_140d0d310* next;

    ScatterEntry_140d0d310(const uint32_t& newKey, const uint32_t& newValue, ScatterEntry_140d0d310* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140d0d310;
extern ScatterEntry_140d0d310* FUN_140d0f700(ScatterTable_140d0d310* table, ScatterEntry_140d0d310* entries);


struct ScatterTable_140d0d310 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d0d310* sentinel;

    bool SetAt(ScatterEntry_140d0d310* entries, uint32_t hash, const uint32_t* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x140d0d310
bool ScatterTable_140d0d310::SetAt(ScatterEntry_140d0d310* entries, uint32_t hash, const uint32_t* key, const uint32_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d0d310* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140d0d310(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d0d310* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140d0d310* freeEntry = FUN_140d0f700(this, entries);
                if (freeEntry) {
                    uint32_t existingHash = entry->key;
                    ScatterEntry_140d0d310* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140d0d310(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140d0d310), entry, sizeof(ScatterEntry_140d0d310));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140d0d310(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d0d310

// @f4 0x140d0d470
namespace f4m_140d0d470 {
struct ResID_140d0d470 {
    uint32_t file;
    uint32_t ext;
    uint32_t dir;

    bool operator==(const ResID_140d0d470& o) const {
        uint64_t a = (static_cast<uint64_t>(ext) << 32) | file;
        uint64_t b = (static_cast<uint64_t>(o.ext) << 32) | o.file;
        return (a == b) & (dir == o.dir);
    }
};

struct ScatterEntry_140d0d470 {
    ResID_140d0d470 key;
    uint32_t value;
    ScatterEntry_140d0d470* next;

    ScatterEntry_140d0d470(const ResID_140d0d470& newKey, const uint32_t& newVal, ScatterEntry_140d0d470* nextEntry)
        : key(newKey), value(newVal), next(nextEntry) {}
};

struct ScatterTable_140d0d470;
extern "C" ScatterEntry_140d0d470* FUN_140d0f750(ScatterTable_140d0d470* table, ScatterEntry_140d0d470* entries);

struct ScatterTable_140d0d470 {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140d0d470* sentinel;

    bool SetAt(ScatterEntry_140d0d470* entries, uint32_t hash, const ResID_140d0d470* key, const uint32_t* val);
};

// src: PC_PDB_2019 0x140d0d470
bool ScatterTable_140d0d470::SetAt(ScatterEntry_140d0d470* entries, uint32_t hash, const ResID_140d0d470* key, const uint32_t* val) {
    bool result = false;
    if (entries) {
        ScatterEntry_140d0d470* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140d0d470(*key, *val, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140d0d470* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *val;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry_140d0d470* freeEntry = FUN_140d0f750(this, entries);
                if (freeEntry) {
                    ScatterEntry_140d0d470* home = &entries[entry->key.file & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140d0d470(*key, *val, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140d0d470), entry, sizeof(ScatterEntry_140d0d470));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140d0d470(*key, *val, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140d0d470
