// src/f4staging/f4blk_141320000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14132b890
namespace f4m_14132b890 {
struct Params {
    uint64_t v0, v1, v2, v3, v4;
    Params() {}
    Params(const Params& o) : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3), v4(o.v4) {}
};
extern "C" void FUN_14132cb40(void* self, Params params, bool* result);
void* FUN_14132b890(void* self, Params params)
{
    bool result;
    FUN_14132cb40(self, params, &result);
    return self;
}
}   // namespace f4m_14132b890

// @f4 0x14132b910
namespace f4m_14132b910 {
void FUN_14132cb40(char*, char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_14132b910(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    FUN_14132cb40(arg0, arg3, &out1);
    return arg0;
}
}   // namespace f4m_14132b910

// @f4 0x14132b9a0
namespace f4m_14132b9a0 {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey14132b9a0 {
    bool operator==(const ScatterTableKey14132b9a0& other) const { return data == other.data; }
    const void* data;
};
extern void FUN_14132d950(ScatterTableKey14132b9a0* key);

struct ScatterTableEntry14132b9a0
{
    ScatterTableKey14132b9a0 key;
    uint64_t value;
    ScatterTableEntry14132b9a0* next;
};

struct ScatterTable14132b9a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry14132b9a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove_14132b9a0(ScatterTable14132b9a0* table, ScatterTableEntry14132b9a0* entries, uint32_t hash, const ScatterTableKey14132b9a0* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry14132b9a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry14132b9a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry14132b9a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        FUN_14132d950(&entry->key);
                    } else {
                        entry->next = 0;
                        FUN_14132d950(&entry->key);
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
}   // namespace f4m_14132b9a0

// @f4 0x14132bc70
namespace f4m_14132bc70 {
// src: reasoned name. Copies a five-word descriptor then registers it.
void FUN_14132cb40(void* self, const void* descriptor, void** resultOut);

struct Descriptor
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

void* FUN_14132bc70(void* self, const Descriptor* src)
{
    Descriptor copy = *src;
    void* result;
    FUN_14132cb40(self, &copy, &result);
    return self;
}
}   // namespace f4m_14132bc70

// @f4 0x14132bd70
namespace f4m_14132bd70 {
void FUN_14132c210(void* self, void** value);

void FUN_14132bd70(void* self, void* value)
{
    void* saved = value;
    FUN_14132c210((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14132bd70

// @f4 0x14132bd90
namespace f4m_14132bd90 {
void FUN_14132c060(void* self, void** value);

void FUN_14132bd90(void* self, void* value)
{
    void* saved = value;
    FUN_14132c060((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14132bd90

// @f4 0x14132bdc0
namespace f4m_14132bdc0 {
extern "C" uint32_t FUN_141329800(void* visitor, uint32_t key);

struct _14132bdc0_Entry {
    uint32_t key;
    uint32_t padKey;
    _14132bdc0_Entry* next;
};

struct _14132bdc0_Iter {
    _14132bdc0_Entry* cur;
    _14132bdc0_Entry* end;

    _14132bdc0_Iter(_14132bdc0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _14132bdc0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _14132bdc0_Entry* entries;

    _14132bdc0_Iter Begin() const {
        return _14132bdc0_Iter(entries, cap);
    }

    _14132bdc0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _14132bdc0_TraverseEntries(_14132bdc0_Table* table, void* visitor) {
    _14132bdc0_Iter it = table->Begin();
    _14132bdc0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = FUN_141329800(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace f4m_14132bdc0

// @f4 0x14132be60
namespace f4m_14132be60 {
struct IndexBuffer_14132be60 {
    uint32_t* values;                 
    uint64_t unk08;                   
    uint32_t count;                   
};

struct Source_14132be60 {
    uint64_t unk00;                   
    uint64_t unk08;                   
    uint64_t unk10;                   
    uint64_t unk18;                   
    void** items;                     
    uint64_t unk28;                   
    uint32_t count;                   
    IndexBuffer_14132be60* indices;   
};

struct State_14132be60 {
    uint8_t* result;                  
    void** first;                     
    void** second;                    
};

uint8_t FUN_141328c00(void* a, void* b);
void* FUN_140152c90(uint32_t index);

void FUN_14132be60(Source_14132be60* source, State_14132be60* state)
{
    int ok = 1;
    uint32_t i = 0;

    for (; i < source->count && ok == 1; ++i) {
        void* item = source->items[i];
        void** second = state->second;
        void** first = state->first;
        *state->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(FUN_141328c00)(*first, *second, item);
        ok = (*state->result == 0);
    }

    if (source->indices && ok == 1) {
        for (i = 0; i < source->indices->count && ok == 1; ++i) {
            void* item = FUN_140152c90(source->indices->values[i]);
            void** second = state->second;
            void** first = state->first;
            *state->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(FUN_141328c00)(*first, *second, item);
            ok = (*state->result == 0);
        }
    }
}
}   // namespace f4m_14132be60

// @f4 0x14132bf20
namespace f4m_14132bf20 {
int FUN_141329aa0(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void FUN_14132bf20(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = FUN_141329aa0(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace f4m_14132bf20

// @f4 0x14132bfc0
namespace f4m_14132bfc0 {
// BSTScatterTableEntry  // src: PDB 1.10.155
struct BSTScatterTableEntry
{
    void* key;
    void* value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableBase  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char pad0[4];
    unsigned int uiSize;
    char pad8[24];
    BSTScatterTableEntry* pTable;
};

// <lambda_cfa19c96500b466a7c679b8b487a537f>::operator()  // src: PDB 1.10.155
int FUN_14132a3d0(const void* aFunctor, const void* apKey, void* apValue);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void FUN_14132bfc0(BSTScatterTableBase* apThis, const void* aFunctor)
{
    BSTScatterTableEntry* pTable = apThis->pTable;
    BSTScatterTableEntry* pEnd = nullptr;
    BSTScatterTableEntry* pCurr = nullptr;
    BSTScatterTableEntry* pLast = nullptr;

    if (pTable != nullptr) {
        pCurr = apThis->pTable;
        pLast = &pTable[apThis->uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false) {
            ++pCurr;
        }
    }

    if (apThis->pTable != nullptr) {
        pEnd = &pTable[apThis->uiSize];
    }

    int result = 1;
    while (pCurr != pEnd) {
        if (result != 1) {
            break;
        }
        result = FUN_14132a3d0(aFunctor, pCurr, &pCurr->value);
        do {
            ++pCurr;
        } while (pCurr < pLast && pCurr->pNext == nullptr);
    }
}
}   // namespace f4m_14132bfc0
