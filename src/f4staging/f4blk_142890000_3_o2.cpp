// src/f4staging/f4blk_142890000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"

// @f4 0x142893010
namespace f4m_142893010 {
struct KeyObj_142893010 {
    uint32_t key;
};

struct ScatterEntry_142893010 {
    KeyObj_142893010* value;
    ScatterEntry_142893010* next;

    void Set(KeyObj_142893010* const& newValue, ScatterEntry_142893010* nextEntry) {
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable_142893010;
extern ScatterEntry_142893010* FUN_142894a40(ScatterTable_142893010* table, ScatterEntry_142893010* entries);

struct ScatterTable_142893010 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_142893010* sentinel;

    // src: reasoned name (insert intrusive-key object pointer into scatter table without growing)
    bool InsertEntry(ScatterEntry_142893010* entries, uint32_t hash, const uint32_t* key, KeyObj_142893010* const* value);
};

bool ScatterTable_142893010::InsertEntry(ScatterEntry_142893010* entries, uint32_t hash, const uint32_t* key, KeyObj_142893010* const* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_142893010* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_142893010* cur = entry;
            do {
                if (cur->value->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_142893010* freeEntry = FUN_142894a40(this, entries);
                if (freeEntry) {
                    ScatterEntry_142893010* home = &entries[entry->value->key & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_142893010), entry, sizeof(ScatterEntry_142893010));
                        home->next = freeEntry;
                        entry->Set(*value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_142893010

// @f4 0x142893180
namespace f4m_142893180 {
// Reasoned: a hash table that grows until an insert succeeds.
struct FUN_142893180_Table
{
    bool FUN_142892a50(void* entries, uint32_t hash, const uint32_t* key, void* value, void* extra); // tries to insert
    void FUN_142894e10();                                                                         // grows
    void FUN_142893180(const uint32_t* key, void* value, void* extra);

    uint8_t unk00[0x20];
    void*   entries; // 0x20
};

void FUN_142893180_Table::FUN_142893180(const uint32_t* key, void* value, void* extra)
{
    uint32_t hash = *key;
    while (!FUN_142892a50(entries, hash, key, value, extra))
        FUN_142894e10();
}
}   // namespace f4m_142893180

// @f4 0x142893210
namespace f4m_142893210 {
struct Table_142893210
{
    uint8_t pad[0x20];
    void* data;
};

bool FUN_142892bc0(Table_142893210* table, void* data, uint32_t hash, uint32_t* key, void* a, void* b);
void FUN_142894f10(Table_142893210* table);

bool FUN_142893210(Table_142893210* table, uint32_t* key, void* a, void* b)
{
    uint32_t hash = *key;
    bool inserted = FUN_142892bc0(table, table->data, hash, key, a, b);
    while (!inserted)
    {
        FUN_142894f10(table);
        inserted = FUN_142892bc0(table, table->data, hash, key, a, b);
    }
    return inserted;
}
}   // namespace f4m_142893210

// @f4 0x1428932a0
namespace f4m_1428932a0 {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool FUN_142892d30(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void FUN_142895010(SearchTable* table);

// FUN_1428932a0: probes the table, refreshing it until the probe succeeds.
bool FUN_1428932a0(SearchTable* table, const int* keyRef, void* first, void* second)
{
    int key = *keyRef;
    bool found = FUN_142892d30(table, table->entries, key, keyRef, first, second);
    while (!found) {
        FUN_142895010(table);
        found = FUN_142892d30(table, table->entries, key, keyRef, first, second);
    }
    return found;
}
}   // namespace f4m_1428932a0

// @f4 0x142893330
namespace f4m_142893330 {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool FUN_142892ea0(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void FUN_142895110(SearchTable* table);

// FUN_142893330: probes the table, refreshing it until the probe succeeds.
bool FUN_142893330(SearchTable* table, const int* keyRef, void* first, void* second)
{
    int key = *keyRef;
    bool found = FUN_142892ea0(table, table->entries, key, keyRef, first, second);
    while (!found) {
        FUN_142895110(table);
        found = FUN_142892ea0(table, table->entries, key, keyRef, first, second);
    }
    return found;
}
}   // namespace f4m_142893330

// @f4 0x1428933c0
namespace f4m_1428933c0 {
struct SearchTable {
    uint8_t unk_00[0x20];
    void* entries;
};

bool FUN_142893010(SearchTable* table, void* entries, int key, const int* keyRef, void* first, void* second);
void FUN_142895210(SearchTable* table);

// FUN_1428933c0: probes the table, refreshing it until the probe succeeds.
bool FUN_1428933c0(SearchTable* table, const int* keyRef, void* first, void* second)
{
    int key = *keyRef;
    bool found = FUN_142893010(table, table->entries, key, keyRef, first, second);
    while (!found) {
        FUN_142895210(table);
        found = FUN_142893010(table, table->entries, key, keyRef, first, second);
    }
    return found;
}
}   // namespace f4m_1428933c0

// @f4 0x1428939d0
namespace f4m_1428939d0 {
extern "C" void FUN_142894cb0(void* a, void* b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1428939d0 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* ptr20;
};

struct Node_1428939d0 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_1428939d0(Cls_1428939d0* self)
{
    Node_1428939d0* node = static_cast<Node_1428939d0*>(self->ptr20);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    FUN_142894cb0(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_1428939d0*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->ptr20;
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->ptr20 = nullptr;
        self->unk0c = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_1428939d0

// @f4 0x142893a80
namespace f4m_142893a80 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_142894cc0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_142893a80(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_142894cc0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_142893a80

// @f4 0x142893b40
namespace f4m_142893b40 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_142894cd0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_142893b40(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_142894cd0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_142893b40

// @f4 0x142893c00
namespace f4m_142893c00 {
extern "C" void FUN_142894ce0(void* a, void* b);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1428939d0 {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x10];
    void* ptr20;
};

struct Node_1428939d0 {
    void* unk00;
    void* unk08;
};

extern "C" void FUN_142893c00(Cls_1428939d0* self)
{
    Node_1428939d0* node = static_cast<Node_1428939d0*>(self->ptr20);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk08 != nullptr) {
                    void* p = node->unk00;
                    uint32_t val = *reinterpret_cast<uint32_t*>(p);
                    FUN_142894ce0(&val, &p);
                    node->unk08 = nullptr;
                }
                node = reinterpret_cast<Node_1428939d0*>(reinterpret_cast<uint8_t*>(node) + 0x10);
            } while (count != 0);
        }
        void* p20 = self->ptr20;
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p20, false);
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->ptr20 = nullptr;
        self->unk0c = 0;
    } else {
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 4) = 0;
        self->unk0c = 0;
    }
}
}   // namespace f4m_142893c00

// @f4 0x142893cb0
namespace f4m_142893cb0 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

inline void Free_142893cb0(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

struct Key_142893cb0
{
    uint32_t id;
};

struct Entry_142893cb0
{
    Key_142893cb0* key;     // 0x00
    void* value;            // 0x08
};

void FUN_142894cf0(Key_142893cb0* copy, Key_142893cb0** source);

struct Table_142893cb0
{
    char pad00[4];
    uint32_t count;         // 0x04
    uint32_t pad08;
    uint32_t pad0c;
    char pad10[0x10];
    Entry_142893cb0* entries;   // 0x20

    void FUN_142893cb0();
};

void Table_142893cb0::FUN_142893cb0()
{
    Entry_142893cb0* it = entries;
    if (it)
    {
        uint32_t n = count;
        while (n)
        {
            --n;
            if (it->value)
            {
                Key_142893cb0* source = it->key;
                Key_142893cb0 copy;
                copy.id = source->id;
                FUN_142894cf0(&copy, &source);
                it->value = 0;
            }
            ++it;
        }
        Entry_142893cb0* block = entries;
        Free_142893cb0(block);
        count = 0;
        pad08 = 0;
        entries = 0;
        pad0c = 0;
    }
    else
    {
        count = 0;
        pad08 = 0;
        pad0c = 0;
    }
}
}   // namespace f4m_142893cb0

// @f4 0x142893f40
namespace f4m_142893f40 {
extern unsigned char DAT_1461e0900[];
void FUN_141d11140(void*, void*, void*);

int FUN_142893f40(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141d11140(DAT_1461e0900, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893f40

// @f4 0x142893f60
namespace f4m_142893f60 {
extern unsigned char DAT_1461e0900[];
void FUN_141d10bc0(void*, void*, void*);

int FUN_142893f60(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141d10bc0(DAT_1461e0900, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893f60

// @f4 0x142893f80
namespace f4m_142893f80 {
extern unsigned char DAT_1461e0900[];
void FUN_141d10a10(void*, void*, void*);

int FUN_142893f80(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141d10a10(DAT_1461e0900, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893f80

// @f4 0x142893fa0
namespace f4m_142893fa0 {
extern unsigned char DAT_1461e0900[];
void FUN_141d10f10(void*, void*, void*);

int FUN_142893fa0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141d10f10(DAT_1461e0900, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893fa0

// @f4 0x142893fc0
namespace f4m_142893fc0 {
extern unsigned char DAT_1461e0900[];
void FUN_141d10860(void*, void*, void*);

int FUN_142893fc0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_141d10860(DAT_1461e0900, apArg3, apArg3);
    return 1;
}
}   // namespace f4m_142893fc0

// @f4 0x142893fe0
namespace f4m_142893fe0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_142893fe0(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_142893fe0
