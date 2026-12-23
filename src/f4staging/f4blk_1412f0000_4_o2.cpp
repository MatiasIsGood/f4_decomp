// src/f4staging/f4blk_1412f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1412f4210
namespace f4m_1412f4210 {
void FUN_141301670(void*, void*);
uint32_t FUN_1412f6cf0();

void FUN_1412f4210(void* object, void* object2)
{
    if (FUN_1412f6cf0() == -1) {
        FUN_141301670(object, object2);
    }
}
}   // namespace f4m_1412f4210

// @f4 0x1412f4240
namespace f4m_1412f4240 {
struct MagicEffectApplyFilter {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;

    bool operator==(const MagicEffectApplyFilter& other) const {
        return unk00 == other.unk00 && unk08 == other.unk08 && unk0C == other.unk0C;
    }
};

class MagicEffectApplyFilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const MagicEffectApplyFilter& operator[](uint32_t index) const {
        return static_cast<const MagicEffectApplyFilter*>(data)[index];
    }

    uint32_t FUN_141301700(const MagicEffectApplyFilter& arValue);
};

inline uint32_t FindFilter(const MagicEffectApplyFilterArray& arArray, const MagicEffectApplyFilter& arValue, uint32_t aiStartIndex = 0) {
    uint32_t found = 0xffffffffu;
    uint32_t count = arArray.size;
    for (uint32_t i = aiStartIndex; i < count && found == 0xffffffffu; ++i) {
        if (arArray[i] == arValue) {
            found = i;
        }
    }
    return found;
}

// src: PC_PDB_2019 0x1412f4240
uint32_t FUN_1412f4240(MagicEffectApplyFilterArray& arArray, const MagicEffectApplyFilter& arValue) {
    uint32_t found = FindFilter(arArray, arValue);
    if (found == 0xffffffffu) {
        found = arArray.FUN_141301700(arValue);
    }
    return found;
}
}   // namespace f4m_1412f4240

// @f4 0x1412f42c0
namespace f4m_1412f42c0 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1412f42c0: hash a 64-bit value with the supplied seed.
uint32_t FUN_1412f42c0(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1412f42c0

// @f4 0x1412f42e0
namespace f4m_1412f42e0 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1412f42e0(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1412f42e0

// @f4 0x1412f4d80
namespace f4m_1412f4d80 {
struct ScatterTableEntry1412f4d80
{
    uint64_t key;
    ScatterTableEntry1412f4d80* next;
};

extern void FUN_141300aa0(ScatterTableEntry1412f4d80* entry, int flags);   // entry destructor

struct ScatterTable1412f4d80
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f4d80* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f4d80(ScatterTable1412f4d80* table, ScatterTableEntry1412f4d80* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f4d80* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f4d80* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f4d80* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        FUN_141300aa0(entry, 0);
                    } else {
                        FUN_141300aa0(entry, 0);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412f4d80

// @f4 0x1412f4e70
namespace f4m_1412f4e70 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1412f4e70 {
    bool operator==(const ScatterTableKey1412f4e70& other) const { return data == other.data; }
    const void* data;
};
extern void FUN_1412feeb0(ScatterTableKey1412f4e70* key);

struct ScatterTableEntry1412f4e70
{
    ScatterTableKey1412f4e70 key;
    uint64_t value;
    ScatterTableEntry1412f4e70* next;
};

struct ScatterTable1412f4e70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f4e70* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f4e70(ScatterTable1412f4e70* table, ScatterTableEntry1412f4e70* entries, uint32_t hash, const ScatterTableKey1412f4e70* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f4e70* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f4e70* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f4e70* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_1412feeb0(&entry->key);
                    } else {
                        entry->next = 0;
                        FUN_1412feeb0(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412f4e70

// @f4 0x1412f4f70
namespace f4m_1412f4f70 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey1412f4f70 {
    bool operator==(const ScatterTableKey1412f4f70& other) const { return data == other.data; }
    const void* data;
};
extern void FUN_1412fef30(ScatterTableKey1412f4f70* key);

struct ScatterTableEntry1412f4f70
{
    ScatterTableKey1412f4f70 key;
    uint64_t value;
    ScatterTableEntry1412f4f70* next;
};

struct ScatterTable1412f4f70
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry1412f4f70* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_1412f4f70(ScatterTable1412f4f70* table, ScatterTableEntry1412f4f70* entries, uint32_t hash, const ScatterTableKey1412f4f70* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry1412f4f70* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry1412f4f70* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry1412f4f70* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_1412fef30(&entry->key);
                    } else {
                        entry->next = 0;
                        FUN_1412fef30(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_1412f4f70
