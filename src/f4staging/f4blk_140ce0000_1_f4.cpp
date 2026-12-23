// src/f4staging/f4blk_140ce0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <new>

// @f4 0x140ce1980
namespace f4m_140ce1980 {
struct Object;

void FUN_141b109b0(void*);
void FUN_141b107a0(unsigned int*, unsigned int, unsigned int);
void FUN_141b10c00(void*);
bool FUN_140ce0d80(void*, void*, unsigned int, unsigned int*, void*);

struct Guard
{
    explicit Guard(void* value) : pLock(value) {}
    ~Guard() throw() { if (pLock != 0) FUN_141b10c00(pLock); }
    void* pLock;
};

bool FUN_140ce1980(Object* obj, unsigned int formID, void* functor)
{
    Guard guard((uint8_t*)obj + 0x30);
    void* handler = functor;
    unsigned int id = formID;
    FUN_141b109b0(guard.pLock);
    uint8_t* base = (uint8_t*)obj + 8;
    unsigned int crc;
    FUN_141b107a0(&crc, id, 0);
    void* data = *(void**)(base + 0x20);
    bool result = FUN_140ce0d80(base, data, crc, &formID, handler);
    return result;
}
}   // namespace f4m_140ce1980

// @f4 0x140ce1aa0
namespace f4m_140ce1aa0 {
struct HandleVal_140ce1aa0 {
    uint32_t raw;
    HandleVal_140ce1aa0() : raw(0) {}
    HandleVal_140ce1aa0(const HandleVal_140ce1aa0& o) : raw(o.raw) {}
};

struct ScatterEntry_140ce1aa0 {
    uint32_t key;
    HandleVal_140ce1aa0 value;
    ScatterEntry_140ce1aa0* next;

    ScatterEntry_140ce1aa0(const uint32_t& newKey, const HandleVal_140ce1aa0& newValue, ScatterEntry_140ce1aa0* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_140ce1aa0;
extern ScatterEntry_140ce1aa0* FUN_140ce35d0(ScatterTable_140ce1aa0* table, ScatterEntry_140ce1aa0* entries);
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140ce1aa0 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140ce1aa0* sentinel;

    bool SetAt(ScatterEntry_140ce1aa0* entries, uint32_t hash, const uint32_t* key, const HandleVal_140ce1aa0* value);
};

// src: PC_PDB_2019 0x140ce1aa0
bool ScatterTable_140ce1aa0::SetAt(ScatterEntry_140ce1aa0* entries, uint32_t hash, const uint32_t* key, const HandleVal_140ce1aa0* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_140ce1aa0* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_140ce1aa0(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140ce1aa0* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_140ce1aa0* freeEntry = FUN_140ce35d0(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b107a0(&existingHash, entry->key, 0);
                    ScatterEntry_140ce1aa0* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_140ce1aa0(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_140ce1aa0), entry, sizeof(ScatterEntry_140ce1aa0));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_140ce1aa0(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140ce1aa0
