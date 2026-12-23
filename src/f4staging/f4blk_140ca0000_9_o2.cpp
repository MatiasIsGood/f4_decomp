// src/f4staging/f4blk_140ca0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "TESForm.h"
#include "BSTArray_inst.h"

// @f4 0x140ca9030
namespace f4m_140ca9030 {
// FUN_140ca9030: clears a hash table: runs a_destroy on every used entry and marks it free;
// with a_release, also returns the entry block to the allocator and forgets it. The free
// counts are reset to the capacity.

struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

typedef void (*EntryDestroy)(void* a_key, void* a_value);

void FUN_141b14580(void* a_allocator, TableEntry* a_entries);

struct ClearableTable
{
    void FUN_140ca9030(EntryDestroy a_destroy, bool a_release);

    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int good;
    unsigned char pad10[0x8];
    void* allocator;
    TableEntry* entries;
};

void ClearableTable::FUN_140ca9030(EntryDestroy a_destroy, bool a_release)
{
    TableEntry* entry = entries;
    if (entry) {
        unsigned int remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                a_destroy(entry, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (a_release) {
            FUN_141b14580(allocator, entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    good = capacity;
}
}   // namespace f4m_140ca9030

// @f4 0x140ca90d0
namespace f4m_140ca90d0 {
// Runs the visitor over the object's sub-record.  src: reasoned name
extern "C" void FUN_140ca8dd0(void* aContext, void* aObject);

// Runs the visitor with the argument as its context.
// src: reasoned name
void FUN_140ca90d0(void* a1, void* a2, unsigned char a3)
{
    if (a2 == NULL)
        return;

    void* context[2];
    context[0] = a1;
    context[1] = (void*)&a3;
    FUN_140ca8dd0(context, *(void**)((char*)a2 + 0x38));
}
}   // namespace f4m_140ca90d0

// @f4 0x140ca9110
namespace f4m_140ca9110 {
struct A2
{
    uint8_t m_auGap00[0xb8];
    void*   m_pFieldB8;
};

struct Ctx
{
    void*    m_pA1;
    uint8_t* m_pA3;
};

extern "C" void FUN_140ca8e90(void* ctx, void* arg);

void FUN_140ca9110(void* a1, A2* a2, uint8_t a3)
{
    if (!a2)
        return;
    Ctx ctx;
    ctx.m_pA1 = a1;
    ctx.m_pA3 = &a3;
    FUN_140ca8e90(&ctx, a2->m_pFieldB8);
}
}   // namespace f4m_140ca9110

// @f4 0x140ca9150
namespace f4m_140ca9150 {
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

extern HashEntry* FUN_140caa330(HashTable* table, HashEntry* entries);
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
bool FUN_140ca9150(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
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
                HashEntry* freeEntry = FUN_140caa330(table, entries);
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
}   // namespace f4m_140ca9150

// @f4 0x140ca92c0
namespace f4m_140ca92c0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_140caa590(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_140ca9150(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_140ca92c0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ca9150(table, table->entries, keyHash, key, value, extra)) {
        FUN_140caa590(table);
    }
}
}   // namespace f4m_140ca92c0

// @f4 0x140ca9380
namespace f4m_140ca9380 {
extern const char DAT_143788be8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_140ca9380(Entry* entry)
{
    entry->field_10 = DAT_143788be8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ca9380

// @f4 0x140ca93e0
namespace f4m_140ca93e0 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_143788be8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject* FUN_140ca93e0(InitObject* self)
{
    self->vtable = &DAT_143788be8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ca93e0

// @f4 0x140ca9440
namespace f4m_140ca9440 {
void FUN_141b13830(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* FUN_140ca9440(void* apArg1)
{
    FUN_141b13830(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140ca9440

// @f4 0x140ca9480
namespace f4m_140ca9480 {
extern const char DAT_143788be8[];
extern int DAT_1438cce00;
extern char DAT_1438cc980[];
void FUN_141b0f450(char* storage, int* flag);
uint64_t FUN_141b0e470(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* FUN_140ca9480(Entry* entry)
{
    entry->field_10 = DAT_143788be8;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Handle handle = {FUN_141b0e470(DAT_1438cc980), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace f4m_140ca9480

// @f4 0x140ca9540
namespace f4m_140ca9540 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0e470(void*);
void FUN_141b0f450(void*, void*);

void* FUN_140ca9540(void* apArg1)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = FUN_141b0e470(DAT_1438cc980);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace f4m_140ca9540

// @f4 0x140ca9580
namespace f4m_140ca9580 {
// The two handles the object takes from the database.
struct DatabaseHandles_140ca9580
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject_140ca9580
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles_140ca9580 handles; // 0x20
};

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern uint8_t DAT_143788be8;

void FUN_141b0f450(void*, int*);
uint64_t FUN_141b0e470(void*);

// Initializes the object and takes its database handle.
InitObject_140ca9580* FUN_140ca9580(InitObject_140ca9580* self)
{
    self->vtable = &DAT_143788be8;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    DatabaseHandles_140ca9580 handles;
    handles.handle = FUN_141b0e470(&DAT_1438cc980);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace f4m_140ca9580

// @f4 0x140ca9600
namespace f4m_140ca9600 {
void FUN_140ca89c0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* FUN_140ca9600(char* arg0, char* arg1, char* arg2)
{
    *reinterpret_cast<char**>(arg0) = arg2;
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = 0;
    char* value1 = *reinterpret_cast<char**>((arg1 + 0x300));
    if (value1 != 0) {
        FUN_140ca89c0(arg1, arg0);
    }
    return arg0;
}
}   // namespace f4m_140ca9600

// @f4 0x140ca9780
namespace f4m_140ca9780 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);
void FUN_141b13890(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    FUN_141b138c0(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void FUN_140ca9780(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    FUN_141b13890(arena);
}
}   // namespace f4m_140ca9780

// @f4 0x140ca98a0
namespace f4m_140ca98a0 {
struct Entry {
    void* field_00;
    void* field_08;
    void* field_10;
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

void FUN_140caa4a0(void* entry, void* field);
void FUN_141b14580(void* allocator, void* memory);

// Generic: releases the entries of a table and its storage, then clears the table.
void FUN_140ca98a0(Table* table)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    FUN_140caa4a0(entry, &entry->field_08);
                    entry->field_10 = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        FUN_141b14580(table->allocator, table->entries);
        table->count = 0;
        table->field_08 = 0;
        table->entries = 0;
        table->field_0c = 0;
        return;
    }
    table->count = 0;
    table->field_08 = 0;
    table->field_0c = 0;
}
}   // namespace f4m_140ca98a0

// @f4 0x140ca9a60
namespace f4m_140ca9a60 {
extern "C" bool FUN_140332ea0(void* self, void* a, int b);
extern "C" void* FUN_1401a61f0(void* self, int a);
extern "C" void FUN_140ca8940(void* self, void* a);

struct Cls_140ca9a60 {
    void* unk00;
    float unk08;
};

struct Sub_140ca9a60 {
    uint8_t unk00[0x1a];
    uint8_t unk1a;
    uint8_t unk1b[0x2a4 - 0x1b];
    uint16_t unk2a4;
};

struct Inner_140ca9a60 {
    uint8_t unk00[0x54];
    uint16_t unk54;
};

extern "C" int FUN_140ca9a60(Cls_140ca9a60* self, void** value)
{
    Sub_140ca9a60* sub = static_cast<Sub_140ca9a60*>(*value);
    if (sub != nullptr && sub->unk1a == 0x1d) {
        if (FUN_140332ea0(sub, self->unk00, 0)) {
            Inner_140ca9a60* inner = static_cast<Inner_140ca9a60*>(FUN_1401a61f0(value, 0));
            uint16_t v;
            if (inner != nullptr) {
                v = inner->unk54;
            } else {
                v = sub->unk2a4;
            }
            float f = static_cast<float>(static_cast<int>(v));
            f = f + self->unk08;
            self->unk08 = f;
            if (inner != nullptr) {
                FUN_140ca8940(inner, self);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140ca9a60

// @f4 0x140ca9b20
namespace f4m_140ca9b20 {
struct Armor;
struct ArmorInstance;
struct ArmorVisitor;
struct ArmorData;

struct ArmorDispatch
{
    void (*operations[0x2b8 / sizeof(void*)])();
    ArmorInstance* (*getDefaultInstance)(Armor* armor);
};

struct Armor
{
    const ArmorDispatch* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t registrationState;
    uint8_t formType;
};

struct ArmorInstance
{
    uint8_t instanceState[0x30];
    ArmorData* armorData;
};

struct InventoryEntry
{
    Armor* form;
};

ArmorInstance* FUN_1401a61f0(const InventoryEntry* entry, uint32_t stackIndex);
void FUN_140ca8d60(ArmorVisitor* visitor, ArmorData* armorData);

uint32_t FUN_140ca9b20(ArmorVisitor* visitor, const InventoryEntry* entry)
{
    Armor* armor = entry->form;
    if (armor && armor->formType == 0x1d)
    {
        ArmorInstance* instance = FUN_1401a61f0(entry, 0);
        if (!instance)
            instance = armor->dispatch->getDefaultInstance(armor);
        if (instance)
            FUN_140ca8d60(visitor, instance->armorData);
    }
    return 1;
}
}   // namespace f4m_140ca9b20

// @f4 0x140ca9b80
namespace f4m_140ca9b80 {
// src: PC_PDB_2019 return type, with enumerator names inferred from callback behavior.
namespace BSContainer
{
enum ForEachResult { kStop = 0, kContinue = 1 };
}

class Actor;
class BGSDamageType;
class ScrapHeap;

// src: reasoned layout from the scatter table lookup and PC_PDB_2019 SetAt signature.
struct ScatterEntry
{
    BGSDamageType const* key;
    int value;
    ScatterEntry* next;
};

struct ScatterTable
{
    unsigned int flags;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScatterEntry* sentinel;
    ScrapHeap* scrapHeap;
    ScatterEntry* entries;

    struct NoOpPreviousValueFunctor {};

    ScatterEntry const* GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const;
    void SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value);
};

// src: PC_PDB_2019 scatter table lookup and insertion names.
inline ScatterEntry const* ScatterTable::GetAt(ScatterEntry const* buffer, unsigned int hash, void const* key) const
{
    if (!buffer)
        return nullptr;

    const size_t index = static_cast<size_t>(capacity - 1) & static_cast<size_t>(hash);
    ScatterEntry const* entry = &buffer[index];
    // Q14: Keep the lookup result separate from the chain cursor.
    ScatterEntry const* found = nullptr;
    if (entry && entry->next)
    {
        do
        {
            if (entry->key == key)
            {
                found = entry;
                break;
            }
            entry = entry->next;
        } while (entry && entry != sentinel);
    }
    return found;
}

namespace
{
// src: PC_PDB_2019 0x140ca9670 and 0x140ca9b80, with member names inferred from use.
class ResistanceCollection
{
public:
    BSContainer::ForEachResult operator()(TESForm const* apForm, unsigned int auiValue) const;

private:
    Actor const* actor;
    mutable ScatterTable resistances;
};
}

// src: PC_PDB_2019 0x141b10830
namespace BSCRC32
{
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed);
}
bool FUN_140ca9150(ScatterTable* table, ScatterEntry* entries, unsigned int hash,
                   BGSDamageType const* const& key, int const& value,
                   ScatterTable::NoOpPreviousValueFunctor& previousValue);
void FUN_140caa590(ScatterTable* table);

// src: PC_PDB_2019 scatter table hash policy name.
inline unsigned int Hash(TESForm const* form)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(form), 0);
    return hash;
}

inline void ScatterTable::SetAt(unsigned int hash, BGSDamageType const* const& key, int const& value)
{
    NoOpPreviousValueFunctor previousValue;
    while (!FUN_140ca9150(this, entries, hash, key, value, previousValue))
        FUN_140caa590(this);
}

// src: PC_PDB_2019 0x140ca9b80
BSContainer::ForEachResult ResistanceCollection::operator()(TESForm const* apForm, unsigned int auiValue) const
{
    // src: modding community form type identifier for BGSDamageType.
    const unsigned char damageTypeForm = 0x0c;
    if (apForm && auiValue && apForm->cFormType == damageTypeForm)
    {
        ScatterTable* table = &resistances;
        BGSDamageType const* const pdamageType = reinterpret_cast<BGSDamageType const*>(apForm);
        int resistance = 0;
        {
            unsigned int hash;
            BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(apForm), 0);

            ScatterEntry const* found = table->GetAt(table->entries, hash, apForm);
            if (found)
                resistance = found->value;
        }

        const int value = resistance + static_cast<int>(auiValue);
        const unsigned int insertHash = Hash(apForm);
        table->SetAt(insertHash, pdamageType, value);
    }

    return BSContainer::kContinue;
}
}   // namespace f4m_140ca9b80

// @f4 0x140ca9cc0
namespace f4m_140ca9cc0 {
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

void* FUN_140ca9cc0(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140ca9cc0

// @f4 0x140ca9db0
namespace f4m_140ca9db0 {
typedef uint64_t ArenaSlot[2];

// One block of the arena: 32 slots, then the link to the next block.
struct ArenaPage
{
    ArenaSlot slots[32];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    ArenaSlot* writePos;        // 28
    ArenaSlot* readPos;         // 30
    uint32_t count;         // 38
};

void FUN_141b138c0(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        FUN_141b138c0(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void FUN_140ca9db0(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        FUN_141b138c0(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140ca9db0

// @f4 0x140ca9f00
namespace f4m_140ca9f00 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<ActorValueInfo&,float> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleActorValueInfoFloatItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleActorValueInfoFloatItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleActorValueInfoFloatItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            FUN_141b138c0(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_140ca9f00

// @f4 0x140ca9f90
namespace f4m_140ca9f90 {
class ActorValueInfo;
namespace BSContainer {
    enum ForEachResult { kStop, kContinue };
}

// src: PC_PDB_2019 (class name).  Reasoned layout: only the members this function reads.
class BGSEquipSlot {
public:
    bool ConditionRequired(const ActorValueInfo* apActorValue) const;

    uint8_t pad00[0x20];
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> kParentSlots;   // 0x20
    uint32_t uiFlags;                                              // 0x38
    const ActorValueInfo* pConditionActorValue;                    // 0x40
};

// src: PC_PDB_2019 (functor roles).  Reasoned: the base-slot walk skips parents of slots flagged 0x2.
struct CheckSlotFunctor {
    bool operator()(const BGSEquipSlot* apSlot) const { return !((apSlot->uiFlags >> 1) & 1); }
};

struct ConditionSlotFunctor {
    BSContainer::ForEachResult operator()(const BGSEquipSlot* apSlot) const
    {
        return apSlot->pConditionActorValue != rpActorValue ? BSContainer::kContinue : BSContainer::kStop;
    }
    const ActorValueInfo* const& rpActorValue;
};

// The out-of-line instance of BGSEquipSlot::ForEachBaseSlot for these two functors.
extern BSContainer::ForEachResult FUN_140ca8870(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit);

inline BSContainer::ForEachResult ForEachParent(const BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator>& arSlots, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    BGSEquipSlot* const* ppSlot = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data);
    BGSEquipSlot* const* ppEnd = arSlots.size == 0 ? nullptr : static_cast<BGSEquipSlot* const*>(arSlots.data) + arSlots.size;
    for (; ppSlot != ppEnd; ++ppSlot) {
        eResult = FUN_140ca8870(*ppSlot, arCheck, arVisit);
        if (eResult != BSContainer::kContinue) {
            break;
        }
    }
    return eResult;
}

inline BSContainer::ForEachResult ForEachBaseSlot(const BGSEquipSlot* apSlot, const CheckSlotFunctor& arCheck, const ConditionSlotFunctor& arVisit)
{
    if (apSlot->kParentSlots.size != 0) {
        if (!arCheck(apSlot)) {
            return BSContainer::kContinue;
        }
        return ForEachParent(apSlot->kParentSlots, arCheck, arVisit);
    }
    return arVisit(apSlot);
}

// src: PC_PDB_2019 0x140ca9f90
bool BGSEquipSlot::ConditionRequired(const ActorValueInfo* apActorValue) const {
    const ConditionSlotFunctor kVisit = {apActorValue};
    const CheckSlotFunctor kCheck = {};
    return ForEachBaseSlot(this, kCheck, kVisit) == BSContainer::kStop;
}
}   // namespace f4m_140ca9f90
