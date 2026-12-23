// src/f4staging/f4blk_142720000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>
#include <stdio.h>
#include <atomic>

// @f4 0x142725070
namespace f4m_142725070 {
extern char DAT_14307d1b0[];
struct Context_14279c650 {
    void* name;   // 00
    void* other;  // 08
};
const char* FUN_141b41fe0(void* name);
void FUN_1400431d0(char* buffer, uint32_t size, const char* format, ...);
void FUN_141b41e70(void* message, const char* text);

// Builds the message (format at 0x143082940) for the context's two names.
void FUN_142725070(Context_14279c650* context, void* message)
{
    char text[0x400];
    FUN_1400431d0(text, 0x400, DAT_14307d1b0, FUN_141b41fe0(context->name), FUN_141b41fe0(context->other));
    FUN_141b41e70(message, text);
}
}   // namespace f4m_142725070

// @f4 0x142725100
namespace f4m_142725100 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307d1d8[];
const char* FUN_141b41fe0(void* name);
int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void FUN_142725100(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    FUN_1400431d0(buffer, sizeof(buffer), DAT_14307d1d8, FUN_141b41fe0(handle->name));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142725100

// @f4 0x142725160
namespace f4m_142725160 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307d220[];
const char* FUN_141b41fe0(void* name);
int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void FUN_142725160(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    FUN_1400431d0(buffer, sizeof(buffer), DAT_14307d220, FUN_141b41fe0(handle->name));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_142725160

// @f4 0x1427251c0
namespace f4m_1427251c0 {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char DAT_14307d248[];
const char* FUN_141b41fe0(void* name);
int FUN_1400431d0(char* buffer, size_t bufferSize, const char* format, ...);
void FUN_141b41e70(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void FUN_1427251c0(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    FUN_1400431d0(buffer, sizeof(buffer), DAT_14307d248, FUN_141b41fe0(handle->name));
    FUN_141b41e70(out, buffer);
}
}   // namespace f4m_1427251c0

// @f4 0x142725230
namespace f4m_142725230 {
const char* FUN_141b41fe0(const BSFixedString* str);
void FUN_141b41e70(BSFixedString* str, const char* text);
int FUN_1400431d0(char* buffer, size_t size, const char* format, ...);
extern BSFixedString DAT_14671e948;
extern const char DAT_14307d280[];

// Reports a state-name conflict while loading a compiled script: names both states, or "<empty state>" for the
// empty one, and writes the formatted message into the error string.
struct StateConflictReporter142725230 {
    const BSFixedString* thisState;
    const BSFixedString* otherState;
    const BSFixedString* name;

    void operator()(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x142725230
void StateConflictReporter142725230::operator()(BSFixedString& arsError) const
{
    char sthisStateName[0x400];
    char sotherStateName[0x400];
    char serrorString[0x400];
    if (thisState->pData == DAT_14671e948.pData) {
        strcpy_s(sthisStateName, 0x400, "<empty state>");
    } else {
        FUN_1400431d0(sthisStateName, 0x400, "state \"%s\"", FUN_141b41fe0(thisState));
    }
    if (otherState->pData == DAT_14671e948.pData) {
        strcpy_s(sotherStateName, 0x400, "<empty state>");
    } else {
        FUN_1400431d0(sotherStateName, 0x400, "state \"%s\"", FUN_141b41fe0(otherState));
    }
    FUN_1400431d0(serrorString, 0x400, DAT_14307d280, FUN_141b41fe0(name), sthisStateName, sotherStateName);
    FUN_141b41e70(&arsError, serrorString);
}
}   // namespace f4m_142725230

// @f4 0x142725480
namespace f4m_142725480 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_142725480(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_142725480

// @f4 0x1427254f0
namespace f4m_1427254f0 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool FUN_1427254f0(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace f4m_1427254f0

// @f4 0x142725560
namespace f4m_142725560 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_142725560
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_142725560(HashTableHeader_142725560* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_142725560

// @f4 0x1427255d0
namespace f4m_1427255d0 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader_1427255d0
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool FUN_1427255d0(HashTableHeader_1427255d0* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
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
}   // namespace f4m_1427255d0

// @f4 0x142725640
namespace f4m_142725640 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_142725640(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142725640

// @f4 0x1427256e0
namespace f4m_1427256e0 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_1427256e0(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_1427256e0

// @f4 0x142725780
namespace f4m_142725780 {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void FUN_141b14580(void* allocator, void* memory);
extern void FUN_141b41e60(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void FUN_142725780(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    FUN_141b41e60(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            FUN_141b14580(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace f4m_142725780

// @f4 0x142725820
namespace f4m_142725820 {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,
//     BSTScatterTableDefaultHashPolicy<BSFixedString>,
//     BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage> >,8> >::KillTable
// src: PDB 1.10.155

namespace BSScript { namespace UnlinkedTypes { struct Function; } }

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function *,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key;                 // +0
    BSScript::UnlinkedTypes::Function *Value; // +8
    KillTableEntry *pNext;                    // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;                   // +0
    unsigned int uiSize;          // +4
    unsigned int uiFree;          // +8
    unsigned int uiLastFree;      // +0xC
    KillTableEntry *pTerminator;  // +0x10
    void *pThreadScrapHeap;       // +0x18
    KillTableEntry *pTable;       // +0x20
};

typedef void (__fastcall *KillTableFunctor)(const KillTableFixedString *key,
                                            BSScript::UnlinkedTypes::Function *const *value);

void __fastcall FUN_141b41e60(KillTableFixedString *str);  // BSFixedString::~BSFixedString // src: PDB 1.10.155
void __fastcall FUN_141b14580(void *pHeap, void *pMemory);  // ScrapHeap::Deallocate // src: PDB 1.10.155

void __fastcall FUN_142725820(KillTableScatterTable *table, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                FUN_141b41e60(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            FUN_141b14580(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace f4m_142725820

// @f4 0x1427258c0
namespace f4m_1427258c0 {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry_1427258c0
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry_1427258c0* next;       // 0x18
};

// src: reasoned name
struct HashMap_1427258c0
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry_1427258c0* buckets;    // 0x20
};

typedef void (*EntryCallback_1427258c0)(MapEntry_1427258c0* entry, BSFixedString* value);

void FUN_141b14580(void* allocator, void* memory);

void FUN_1427258c0(HashMap_1427258c0* map, EntryCallback_1427258c0 callback, bool freeBuckets)
{
    MapEntry_1427258c0* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            FUN_141b14580(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_1427258c0

// @f4 0x142725980
namespace f4m_142725980 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b14580(void* a, void* b);

struct Cls_142725980 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem_142725980 {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[0xc];
    void* unk18;
};

extern "C" void FUN_142725980(Cls_142725980* self, void (*fn)(void*, void*), uint8_t flag)
{
    Elem_142725980* elem = static_cast<Elem_142725980*>(self->unk20);
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk18 != nullptr) {
                    fn(elem, &elem->unk08);
                    elem->unk18 = nullptr;
                    std::atomic_signal_fence(std::memory_order_seq_cst);
                    uint32_t v = elem->unk08;
                    uint32_t d = v - 1;
                    if (d <= 1 || v == 8) {
                        FUN_141b41e60(&elem->unk0c);
                    }
                    FUN_141b41e60(elem);
                }
                elem = reinterpret_cast<Elem_142725980*>(reinterpret_cast<uint8_t*>(elem) + 0x20);
            } while (count != 0);
        }
        if (flag != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace f4m_142725980

// @f4 0x142725a50
namespace f4m_142725a50 {
extern "C" void FUN_1427089f0(void* self);
extern "C" void FUN_141b14580(void* a, void* b);
extern "C" void FUN_141b41e60(void* self);

struct Cls_142725a50 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem_142725a50 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void FUN_142725a50(Cls_142725a50* self, void* a2, uint8_t a3)
{
    Elem_142725a50* rbx = static_cast<Elem_142725a50*>(self->unk20);
    uint32_t r14d = 0;
    uint8_t r15b = a3;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    void* rbp = rbx->unk08;
                    if (rbp != nullptr) {
                        FUN_1427089f0(rbp);
                        FUN_141b14580(*reinterpret_cast<void**>(static_cast<uint8_t*>(rbp) - 8), static_cast<uint8_t*>(rbp) - 8);
                    }
                    rbx->unk10 = nullptr;
                    FUN_141b41e60(rbx);
                }
                rbx = reinterpret_cast<Elem_142725a50*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
        if (r15b != 0) {
            FUN_141b14580(self->unk18, self->unk20);
            self->unk04 = r14d;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14d;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace f4m_142725a50

// @f4 0x142725b00
namespace f4m_142725b00 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725b00(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725b00

// @f4 0x142725b90
namespace f4m_142725b90 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725b90(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725b90

// @f4 0x142725c20
namespace f4m_142725c20 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725c20(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725c20

// @f4 0x142725cb0
namespace f4m_142725cb0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725cb0(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725cb0

// @f4 0x142725d40
namespace f4m_142725d40 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725d40(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725d40

// @f4 0x142725dd0
namespace f4m_142725dd0 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725dd0(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725dd0

// @f4 0x142725e60
namespace f4m_142725e60 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725e60(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725e60

// @f4 0x142725ef0
namespace f4m_142725ef0 {
// BSFixedString-style cached message text.
struct CachedString {
    const char* data;
};

// Stack-built BSScript::Internal::CachedErrorMessageImpl<const char*>: vtable, captured text, cached message.
// src: RTTI
struct CachedErrorMessage {
    const void* const* vtable;
    const char* capture;
    CachedString message;
};

void FUN_14270a120(CachedErrorMessage* message);
void FUN_14270a140(CachedErrorMessage* message);
void FUN_141b41ca0(CachedString* text);
void FUN_141b41e60(CachedString* text);

extern const void* DAT_142d8dce0[];

struct ErrorLogger {
    void FUN_14270ab20(CachedErrorMessage* message, const void* context, int severity);
    void FUN_142725ef0(const char* text, const void* context, int severity);
};

// Wraps a plain C string in a cached error message, logs it and destroys the message again.
void ErrorLogger::FUN_142725ef0(const char* text, const void* context, int severity)
{
    CachedErrorMessage message;
    FUN_14270a120(&message);
    message.vtable = DAT_142d8dce0;
    message.capture = text;
    FUN_141b41ca0(&message.message);
    FUN_14270ab20(&message, context, severity);
    FUN_141b41e60(&message.message);
    FUN_14270a140(&message);
}
}   // namespace f4m_142725ef0

// @f4 0x142725f80
namespace f4m_142725f80 {
extern "C" {
extern uint8_t DAT_142d8dce0[];
void FUN_14270a120(void* ptr);
void FUN_141b41ca0(void* ptr);
void FUN_14270ab20(void* self, void* tmp, void* arg2, uint32_t arg3);
void FUN_141b41e60(void* ptr);
void FUN_14270a140(void* ptr);
}

void FUN_142725f80(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    FUN_14270a120(tmp);
    tmp[1] = arg1;
    tmp[0] = DAT_142d8dce0;
    FUN_141b41ca0(tmp + 2);
    FUN_14270ab20(self, tmp, arg2, arg3);
    FUN_141b41e60(tmp + 2);
    FUN_14270a140(tmp);
}
}   // namespace f4m_142725f80
