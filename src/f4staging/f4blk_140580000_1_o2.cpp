// src/f4staging/f4blk_140580000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1405810c0
namespace f4m_1405810c0 {
struct Entry_1405810c0;

// A hash table keyed by pointers (hashed by address / 8).
struct Table_1405810c0
{
    bool FUN_1405801c0(Entry_1405810c0* entries, uint32_t hash, void* const* key, void* value, void* extra); // tries to insert
    void FUN_140585a40();                                                                                // grows the table
    void FUN_1405810c0(void* const* key, void* value, void* extra);

    uint8_t          unk00[0x20];
    Entry_1405810c0* entries; // 0x20
};

// Inserts the key, growing the table until it fits.
void Table_1405810c0::FUN_1405810c0(void* const* key, void* value, void* extra)
{
    uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(*key) >> 3);
    while (!FUN_1405801c0(entries, hash, key, value, extra))
    {
        FUN_140585a40();
    }
}
}   // namespace f4m_1405810c0

// @f4 0x140581160
namespace f4m_140581160 {
extern "C" bool FUN_140580340(void* map, void* table, uint32_t hash, void* entry, void* arg5, void* arg6);
extern "C" void FUN_140585b50(void* map);

// A hash-map key: the stored hash lives in the high bits of its first word.
// src: reasoned name
struct HashKey
{
    uint64_t m_uiHashAndFlags;  // 0x00
};

// The open-addressed table used by the map: the bucket array sits at 0x20.
// src: reasoned name
struct HashTable
{
    uint8_t m_auGap00[0x20];    // 0x00
    void* m_pBuckets;           // 0x20
};

// src: reasoned name — inserts one key, growing the table when it is full.
void Hash_InsertEntry(HashTable* self, HashKey* key, void* arg3, void* arg4)
{
    uint32_t hash = (uint32_t)(key->m_uiHashAndFlags >> 3);

    while (!FUN_140580340(self, self->m_pBuckets, hash, key, arg3, arg4))
        FUN_140585b50(self);
}
}   // namespace f4m_140581160

// @f4 0x140581200
namespace f4m_140581200 {
struct KeyObject;
struct MappedObject;

struct Entry
{
    KeyObject* key;
    MappedObject* value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    bool FUN_140581200(KeyObject* const& key, MappedObject* const& value, bool& inserted);
    bool FUN_1405804c0(Entry* buckets, uint32_t hash, KeyObject* const& key,
                       MappedObject* const& value, bool& inserted);
    void FUN_140585c60();
};

bool ScatterTable::FUN_140581200(KeyObject* const& key, MappedObject* const& value, bool& inserted)
{
    const uint32_t hash = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(key) >> 3);
    bool success = FUN_1405804c0(entries, hash, key, value, inserted);
    while (!success)
    {
        FUN_140585c60();
        success = FUN_1405804c0(entries, hash, key, value, inserted);
    }
    return success;
}
}   // namespace f4m_140581200

// @f4 0x1405812a0
namespace f4m_1405812a0 {
extern bool FUN_140580640(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_140585d70(void* table);

void FUN_1405812a0(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_140580640(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_140585d70(table);
    }
}
}   // namespace f4m_1405812a0

// @f4 0x140581340
namespace f4m_140581340 {
extern bool FUN_1405807c0(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_140585e80(void* table);

void FUN_140581340(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_1405807c0(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_140585e80(table);
    }
}
}   // namespace f4m_140581340

// @f4 0x1405813e0
namespace f4m_1405813e0 {
extern bool FUN_140580940(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_140585f90(void* table);

void FUN_1405813e0(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_140580940(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_140585f90(table);
    }
}
}   // namespace f4m_1405813e0

// @f4 0x140581480
namespace f4m_140581480 {
extern bool FUN_140580ac0(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_1405860a0(void* table);

void FUN_140581480(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_140580ac0(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_1405860a0(table);
    }
}
}   // namespace f4m_140581480

// @f4 0x140581520
namespace f4m_140581520 {
extern bool FUN_140580c40(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_1405861b0(void* table);

void FUN_140581520(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_140580c40(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_1405861b0(table);
    }
}
}   // namespace f4m_140581520

// @f4 0x1405815c0
namespace f4m_1405815c0 {
extern bool FUN_140580dc0(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_1405862c0(void* table);

void FUN_1405815c0(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_140580dc0(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_1405862c0(table);
    }
}
}   // namespace f4m_1405815c0

// @f4 0x140581660
namespace f4m_140581660 {
extern bool FUN_140580f40(void* table, void* entries, uint32_t hash, const uint64_t* key, void* v1, void* v2);
extern void FUN_1405863d0(void* table);

void FUN_140581660(void* table, const uint64_t* key, void* v1, void* v2)
{
    uint8_t* base = static_cast<uint8_t*>(table);
    uint32_t hash = static_cast<uint32_t>(*key >> 3);
    while (!FUN_140580f40(table, *reinterpret_cast<void**>(base + 0x20), hash, key, v1, v2)) {
        FUN_1405863d0(table);
    }
}
}   // namespace f4m_140581660

// @f4 0x140581730
namespace f4m_140581730 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140581730(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140581730

// @f4 0x140581750
namespace f4m_140581750 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140581750(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140581750

// @f4 0x140581770
namespace f4m_140581770 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_140581770(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_140581770
