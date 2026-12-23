// src/f4staging/f4blk_140620000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"

// @f4 0x14062b020
namespace f4m_14062b020 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_14062b020(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14062b020

// @f4 0x14062b0c0
namespace f4m_14062b0c0 {
struct FUN_14062b0c0_Entry {
    uint64_t key;
    uint64_t first;
    uint64_t second;
    FUN_14062b0c0_Entry* next;
};

struct FUN_14062b0c0_Table {
    uint32_t reserved;
    uint32_t capacity;
    uint64_t pad;
    FUN_14062b0c0_Entry* sentinel;
    uint64_t reserved2;
    FUN_14062b0c0_Entry* entries;
};

struct FUN_14062b0c0_Value {
    uint64_t first;
    uint64_t second;
};

struct FUN_14062b0c0_Hash {
    uint32_t value;
};

void FUN_141b10830(FUN_14062b0c0_Hash* result, uint64_t key, int seed);

// Hashes the key, finds its entry in the table and copies the stored pair to the output; false when absent.
bool FUN_14062b0c0(FUN_14062b0c0_Table* table, const uint64_t* key, FUN_14062b0c0_Value* value)
{
    FUN_14062b0c0_Hash hash;
    FUN_141b10830(&hash, *key, 0);
    FUN_14062b0c0_Entry* result = 0;
    if (table->entries) {
        FUN_14062b0c0_Entry* entry = &table->entries[(table->capacity - 1) & hash.value];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found) {
        value->first = result->first;
        value->second = result->second;
    }
    return found;
}
}   // namespace f4m_14062b0c0

// @f4 0x14062b160
namespace f4m_14062b160 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b42850(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_14062b160(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141b42850(destination, &found->value);
    return result;
}
}   // namespace f4m_14062b160

// @f4 0x14062b200
namespace f4m_14062b200 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_141b41ed0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_14062b200(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_141b41ed0(destination, &found->value);
    return result;
}
}   // namespace f4m_14062b200

// @f4 0x14062b2a0
namespace f4m_14062b2a0 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_14062b2a0(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14062b2a0

// @f4 0x14062b340
namespace f4m_14062b340 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_14062b340(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_14062b340

// @f4 0x14062b3e0
namespace f4m_14062b3e0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14062b3e0(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14062b3e0

// @f4 0x14062b3f0
namespace f4m_14062b3f0 {
enum class ENUM_FORM_ID : int32_t;
template <class Form, ENUM_FORM_ID ID>
class ConcreteFormFactory;
class TESTopicInfo;

const ENUM_FORM_ID kINFO = static_cast<ENUM_FORM_ID>(0x4F);

// src: RTTI and the modding community form factory interface
ENUM_FORM_ID GetFormID(const ConcreteFormFactory<TESTopicInfo, kINFO>*)
{
    return kINFO;
}
}   // namespace f4m_14062b3f0

// @f4 0x14062b400
namespace f4m_14062b400 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_14062b400(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_14062b400

// @f4 0x14062b410
namespace f4m_14062b410 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* FUN_14062b410(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_14062b410

// @f4 0x14062b420
namespace f4m_14062b420 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b420(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b420

// @f4 0x14062b480
namespace f4m_14062b480 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b480(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b480

// @f4 0x14062b4e0
namespace f4m_14062b4e0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b4e0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b4e0

// @f4 0x14062b540
namespace f4m_14062b540 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b540(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b540

// @f4 0x14062b5a0
namespace f4m_14062b5a0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b5a0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b5a0

// @f4 0x14062b600
namespace f4m_14062b600 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b600(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b600

// @f4 0x14062b660
namespace f4m_14062b660 {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* FUN_14062b660(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace f4m_14062b660

// @f4 0x14062b6b0
namespace f4m_14062b6b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b6b0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b6b0

// @f4 0x14062b710
namespace f4m_14062b710 {
// A slot in the probe table: two reserved words followed by a key pointer.
// A NULL key marks the slot as free.  src: reasoned name from the field layout
struct ProbeEntry {
    void* slot0;
    void* slot8;
    void* key;  // +0x10, NULL marks a free slot
};

// The probe table header.  src: reasoned name from the field layout
struct ProbeTable {
    uint32_t unk00;
    uint32_t mask;    // +4, index wrap mask
    uint32_t count;   // +8, live entry count
    uint32_t cursor;  // +0xc, last probed slot
};

// Finds the next free slot, records it as the cursor and decrements the count.
// FUN_14062b710 (name unknown)
ProbeEntry* FUN_14062b710(ProbeTable* table, ProbeEntry* entries)
{
    ProbeEntry* found = nullptr;
    uint32_t count = table->count;
    if (count != 0) {
        uint32_t mask = table->mask - 1;
        uint64_t index = table->cursor;
        do {
            // Wrap backwards through the table until a slot with a NULL key is found.
            uint32_t next = ((uint32_t)index - 1) & mask;
            index = next;
            table->cursor = (uint32_t)index;
            ProbeEntry* entry = &entries[next];
            if (entry->key == nullptr) {
                found = entry;
            }
        } while (found == nullptr);
        table->count = count - 1;
    }
    return found;
}
}   // namespace f4m_14062b710

// @f4 0x14062b770
namespace f4m_14062b770 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_14062b770(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14062b770

// @f4 0x14062b7d0
namespace f4m_14062b7d0 {
struct ScatterEntry
{
    void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTableState
{
    uint32_t sizePolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;

    ScatterEntry* FUN_14062b7d0(ScatterEntry* entries);
};

ScatterEntry* ScatterTableState::FUN_14062b7d0(ScatterEntry* entries)
{
    const uint32_t available = freeCount;
    ScatterEntry* result = 0;
    if (available != 0)
    {
        const uint32_t mask = capacity - 1;
        size_t hint = freeSlotHint;
        do
        {
            const uint32_t index = static_cast<uint32_t>(hint - 1) & mask;
            hint = index;
            ScatterEntry* candidate = &entries[index];
            freeSlotHint = static_cast<uint32_t>(hint);
            if (!candidate->next)
                result = candidate;
        } while (!result);
        freeCount = available - 1;
    }
    return result;
}
}   // namespace f4m_14062b7d0

// @f4 0x14062b830
namespace f4m_14062b830 {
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
    void* unk58;
};

void* FUN_14062b830(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14062b830

// @f4 0x14062b840
namespace f4m_14062b840 {
// addr: 0x140cd2190
// src: reasoned name

struct Node140cd2190 {
    char pad[0x10];
    void* field10;
};

Node140cd2190* FUN_14062b840(Node140cd2190* cur, Node140cd2190* end)
{
    auto keepGoing = [](Node140cd2190* c, Node140cd2190* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node140cd2190*)((char*)cur + 0x18);
    return cur;
}
}   // namespace f4m_14062b840

// @f4 0x14062b860
namespace f4m_14062b860 {
extern void* DAT_1459db518;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1459db518.
void* FUN_14062b860()
{
    return &DAT_1459db518;
}
}   // namespace f4m_14062b860

// @f4 0x14062b870
namespace f4m_14062b870 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_14062b870(Context* context, Key** key)
{
    Handle handle;
    FUN_141b10830(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_14062b870

// @f4 0x14062bc00
namespace f4m_14062bc00 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14062bc00 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14062bc00(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14062bc00::FUN_14062bc00(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14062bc00

// @f4 0x14062bdb0
namespace f4m_14062bdb0 {
// Does nothing (an empty override or callback).
void FUN_14062bdb0()
{
}
}   // namespace f4m_14062bdb0

// @f4 0x14062bdc0
namespace f4m_14062bdc0 {
// Does nothing (an empty override or callback).
void FUN_14062bdc0()
{
}
}   // namespace f4m_14062bdc0

// @f4 0x14062bdd0
namespace f4m_14062bdd0 {
// Does nothing (an empty override or callback).
void FUN_14062bdd0()
{
}
}   // namespace f4m_14062bdd0

// @f4 0x14062bde0
namespace f4m_14062bde0 {
// Does nothing (an empty override or callback).
void FUN_14062bde0()
{
}
}   // namespace f4m_14062bde0

// @f4 0x14062bdf0
namespace f4m_14062bdf0 {
// Does nothing (an empty override or callback).
void FUN_14062bdf0()
{
}
}   // namespace f4m_14062bdf0

// @f4 0x14062be00
namespace f4m_14062be00 {
// Does nothing (an empty override or callback).
void FUN_14062be00()
{
}
}   // namespace f4m_14062be00

// @f4 0x14062be10
namespace f4m_14062be10 {
// Does nothing (an empty override or callback).
void FUN_14062be10()
{
}
}   // namespace f4m_14062be10

// @f4 0x14062be20
namespace f4m_14062be20 {
// Does nothing (an empty override or callback).
void FUN_14062be20()
{
}
}   // namespace f4m_14062be20

// @f4 0x14062be30
namespace f4m_14062be30 {
// Does nothing (an empty override or callback).
void FUN_14062be30()
{
}
}   // namespace f4m_14062be30

// @f4 0x14062be40
namespace f4m_14062be40 {
// Does nothing (an empty override or callback).
void FUN_14062be40()
{
}
}   // namespace f4m_14062be40

// @f4 0x14062be50
namespace f4m_14062be50 {
// Does nothing (an empty override or callback).
void FUN_14062be50()
{
}
}   // namespace f4m_14062be50

// @f4 0x14062be60
namespace f4m_14062be60 {
struct Obj { char m_pad[1]; };
Obj* FUN_14062be60(Obj* self) { return (Obj*)((char*)self + 0x190); }
}   // namespace f4m_14062be60

// @f4 0x14062be70
namespace f4m_14062be70 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void FUN_14062bef0(void*);

void FUN_14062be70(Object* apArg1)
{
    FUN_14062bef0(&apArg1->m8);
}
}   // namespace f4m_14062be70

// @f4 0x14062be80
namespace f4m_14062be80 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_14062be80
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_14062be80(HashTableHeader_14062be80* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace f4m_14062be80

// @f4 0x14062bef0
namespace f4m_14062bef0 {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void FUN_141b10830(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table: the key, its value and the next entry of the chain (none marks a free slot).
struct ScatterEntry_14062bef0
{
	unsigned __int64 m_key;           // 00
	unsigned __int64 m_value;         // 08
	ScatterEntry_14062bef0* m_next;   // 10
};

// A scatter (open hash) table keyed by an eight-byte value: the capacity at +4 (a power of two), the chain end marker
// at +0x10 and the entries at +0x20.
struct ScatterTable_14062bef0
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry_14062bef0* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry_14062bef0* m_entries;     // 20

	bool FUN_14062bef0(const unsigned __int64& a_key) const;
};

// Whether the table holds the key.
bool ScatterTable_14062bef0::FUN_14062bef0(const unsigned __int64& a_key) const
{
	unsigned int hash;
	FUN_141b10830(&hash, a_key, 0);
	ScatterEntry_14062bef0* found = 0;
	if (m_entries)
	{
		ScatterEntry_14062bef0* entry = &m_entries[hash & (m_capacity - 1)];
		if (entry && entry->m_next)
		{
			do
			{
				if (entry->m_key == a_key)
				{
					found = entry;
					break;
				}
				entry = entry->m_next;
				if (!entry)
					break;
			} while (entry != m_sentinel);
		}
	}
	return found ? true : false;
}
}   // namespace f4m_14062bef0
