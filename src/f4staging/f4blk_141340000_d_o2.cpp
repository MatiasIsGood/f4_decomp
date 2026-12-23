// src/f4staging/f4blk_141340000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "BSTArray.h"
#include <new>

// @f4 0x14134d000
namespace f4m_14134d000 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void FUN_140006a20(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_14134d000(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006a20((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_14134d000

// @f4 0x14134d080
namespace f4m_14134d080 {
struct Object_14134d080;

// Receives the forwarded events.
struct EventSource_14134d080
{
    void FUN_140006840(Object_14134d080* object, uint32_t value);
};

struct Manager_14134d080
{
    uint8_t               unk000[0x200];
    EventSource_14134d080 source; // 0x200
};

extern Manager_14134d080* DAT_1438ccfd8;

struct Event_14134d080
{
    uint32_t value; // 0x00
};

// Forwards the event to the manager when the object is set; always returns false.
bool FUN_14134d080(const Event_14134d080* event, Object_14134d080* const* object)
{
    if (*object)
    {
        DAT_1438ccfd8->source.FUN_140006840(*object, event->value);
    }
    return false;
}
}   // namespace f4m_14134d080

// @f4 0x14134d110
namespace f4m_14134d110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14134d110(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14134d110

// @f4 0x14134d160
namespace f4m_14134d160 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_14134d160(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14134d160

// @f4 0x14134d1e0
namespace f4m_14134d1e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_14134d1e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14134d1e0

// @f4 0x14134d200
namespace f4m_14134d200 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_14134d200(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14134d200

// @f4 0x14134d230
namespace f4m_14134d230 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_141350c00(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_14134d230(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_141350c00(entry, 0);
                    } else {
                        FUN_141350c00(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14134d230

// @f4 0x14134d320
namespace f4m_14134d320 {
struct Bucket
{
    uint32_t key;
    void* value;
    Bucket* next;
};

void FUN_14134fb90(Bucket*);

struct HandleTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Bucket* chainEnd;

    bool FUN_14134d320(Bucket* buckets, uint32_t hash, const uint32_t& key);
};

bool HandleTable::FUN_14134d320(Bucket* buckets, uint32_t hash, const uint32_t& key)
{
    bool removed = false;
    if (buckets)
    {
        Bucket* current = buckets + (size_t(capacity - 1) & hash);
        if (current->next)
        {
            uint32_t lookupKey = key;
            Bucket* previous = 0;
            do
            {
                if (current->key == lookupKey)
                {
                    Bucket* next = current->next;
                    removed = true;
                    Bucket* end = chainEnd;
                    if (next == end)
                    {
                        if (previous)
                            previous->next = end;
                        FUN_14134fb90(current);
                    }
                    else
                    {
                        FUN_14134fb90(current);
                        memcpy_s(current, sizeof(Bucket), next, sizeof(Bucket));
                        next->next = 0;
                    }
                    ++freeCount;
                }
                else
                {
                    previous = current;
                    current = current->next;
                }
            } while (!removed && current != chainEnd);
        }
    }
    return removed;
}
}   // namespace f4m_14134d320

// @f4 0x14134d410
namespace f4m_14134d410 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_14134fc00(HandleMapEntry* entry);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntry_14134d410(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_14134fc00(entry);
                    } else {
                        FUN_14134fc00(entry);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14134d410

// @f4 0x14134d500
namespace f4m_14134d500 {
struct HandleMapEntry
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HandleMapEntry* next;
};

struct HandleMap
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    HandleMapEntry* sentinel;
};

void FUN_141350d70(HandleMapEntry* entry, int flags);

// src: reasoned name (removes the entry with the given key from a chained hash map)
bool RemoveHandleMapEntryByKey_14134d500(HandleMap* map, HandleMapEntry* entries, uint32_t hash, const uint32_t* key)
{
    bool removed = false;
    if (entries) {
        HandleMapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry->next) {
            HandleMapEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    HandleMapEntry* next = entry->next;
                    if (next == map->sentinel) {
                        if (previous)
                            previous->next = map->sentinel;
                        FUN_141350d70(entry, 0);
                    } else {
                        FUN_141350d70(entry, 0);
                        memcpy_s(entry, sizeof(HandleMapEntry), next, sizeof(HandleMapEntry));
                        next->next = 0;
                    }
                    ++map->freeCount;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != map->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_14134d500

// @f4 0x14134d640
namespace f4m_14134d640 {
struct Item;
struct Context;

uint32_t FUN_14134cef0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14134d640(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14134cef0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14134d640

// @f4 0x14134d6b0
namespace f4m_14134d6b0 {
struct Item;
struct Context;

uint32_t FUN_14134bf40(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_14134d6b0(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_14134bf40(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14134d6b0

// @f4 0x14134d770
namespace f4m_14134d770 {
struct Entry14134d770;
struct Result14134d770;
struct Manager14134d770;

extern Manager14134d770* DAT_1458d3308;

struct Source14134d770 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual Result14134d770* Create(uint32_t type, Entry14134d770* entry);
};

struct EntryArray14134d770 {
    Entry14134d770** entries;
    uint32_t capacity;
    uint32_t unk0C;
    uint32_t size;

    Entry14134d770** At(uint32_t index) const
    {
        Entry14134d770** entry = 0;
        if (size)
            entry = entries + index;
        return entry;
    }
};

void FUN_141372be0(Manager14134d770* manager, Result14134d770* result);

// Creates a type-0xA0 object from every entry and hands it to the manager.
uint32_t FUN_14134d770(EntryArray14134d770* array, Source14134d770** source)
{
    Entry14134d770** it = array->At(0);
    Entry14134d770** end = array->At(array->size);
    for (; it != end; ++it) {
        if (*it)
            FUN_141372be0(DAT_1458d3308, (*source)->Create(0xa0, *it));
    }
    return 1;
}
}   // namespace f4m_14134d770

// @f4 0x14134d7f0
namespace f4m_14134d7f0 {
struct ConditionEntry { void* object; void* data; void* context; };
struct ConditionArray { BSTArrayHeapAllocator allocator; BSTArrayBase base; };
struct ConditionEvaluation { bool success; void* context; };
extern bool FUN_14134b5e0(ConditionEntry*, void*);
// src: reasoned name; visits conditions until the accumulated result fails.
int EvaluateConditionArray(ConditionArray* conditions, ConditionEvaluation* evaluation)
{
    ConditionEntry* entry = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data);
    ConditionEntry* end = !conditions->base.size ? 0 : static_cast<ConditionEntry*>(conditions->allocator.data) + conditions->base.size;
    if (entry != end) {
    int result;
    do {
        evaluation->success = evaluation->success && FUN_14134b5e0(entry, evaluation->context);
        result = evaluation->success ? 1 : 0;
        if (result != 1)
            break;
        ++entry;
    } while (entry != end);
    return result;
    }
    return 1;
}
}   // namespace f4m_14134d7f0

// @f4 0x14134d8b0
namespace f4m_14134d8b0 {
extern "C" {
    bool __fastcall FUN_141359470(void* stream, uint32_t key);
    int __fastcall FUN_140466520(void* stream, uint32_t size);
    bool __fastcall FUN_14134cc90(void* val, void* stream);
}

struct WriteBuf_14134d8b0 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134d8b0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134d8b0* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (FUN_140466520(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134d8b0* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134d8b0 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134d8b0* stream;
};

struct Entry_14134d8b0 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134d8b0* next;
};

struct Table_14134d8b0 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134d8b0* entries;

    void ForEachSave(Ctx_14134d8b0* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: reasoned name
void Table_14134d8b0::ForEachSave(Ctx_14134d8b0* ctx)
{
    Entry_14134d8b0* cur = 0;
    Entry_14134d8b0* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134d8b0* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && FUN_141359470(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && FUN_14134cc90(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134d8b0

// @f4 0x14134da10
namespace f4m_14134da10 {
extern "C" {
    bool __fastcall FUN_141359470(void* stream, uint32_t key);
    int __fastcall FUN_140466520(void* stream, uint32_t size);
    bool __fastcall FUN_14134bc40(void* val, void* stream);
}

struct WriteBuf_14134da10 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134da10 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134da10* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (FUN_140466520(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134da10* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134da10 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134da10* stream;
};

struct Entry_14134da10 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134da10* next;
};

struct Table_14134da10 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134da10* entries;

    void ForEachSave(Ctx_14134da10* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134da10
void Table_14134da10::ForEachSave(Ctx_14134da10* ctx)
{
    Entry_14134da10* cur = 0;
    Entry_14134da10* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134da10* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && FUN_141359470(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && FUN_14134bc40(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134da10

// @f4 0x14134db70
namespace f4m_14134db70 {
extern "C" {
    bool __fastcall FUN_141359470(void* stream, uint32_t key);
    int __fastcall FUN_140466520(void* stream, uint32_t size);
    bool __fastcall FUN_14134c840(void* val, void* stream);
}

struct WriteBuf_14134db70 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134db70 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134db70* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (FUN_140466520(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134db70* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134db70 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134db70* stream;
};

struct Entry_14134db70 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134db70* next;
};

struct Table_14134db70 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134db70* entries;

    void ForEachSave(Ctx_14134db70* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134db70
void Table_14134db70::ForEachSave(Ctx_14134db70* ctx)
{
    Entry_14134db70* cur = 0;
    Entry_14134db70* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134db70* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && FUN_141359470(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && FUN_14134c840(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134db70

// @f4 0x14134dcd0
namespace f4m_14134dcd0 {
extern "C" {
    bool __fastcall FUN_141359470(void* stream, uint32_t key);
    int __fastcall FUN_140466520(void* stream, uint32_t size);
    bool __fastcall FUN_14134c1a0(void* val, void* stream);
}

struct WriteBuf_14134dcd0 {
    uint64_t f0;
    uint64_t f8;
    uint8_t* cur;
};

struct Stream_14134dcd0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual int WriteRaw(uint32_t size, const void* data);
    uint64_t f08;
    WriteBuf_14134dcd0* buf;
    bool buffered;

    bool WriteU32(uint32_t v) {
        if (buffered && buf) {
            if (FUN_140466520(this, 4) != 0) {
                return false;
            }
            WriteBuf_14134dcd0* b = buf;
            *reinterpret_cast<uint32_t*>(b->cur) = v;
            b->cur += 4;
            return true;
        }
        return WriteRaw(4, &v) == 0;
    }
};

struct Ctx_14134dcd0 {
    bool ok;
    bool useAlt;
    uint8_t pad[6];
    Stream_14134dcd0* stream;
};

struct Entry_14134dcd0 {
    uint32_t key;
    uint32_t pad;
    void* val;
    Entry_14134dcd0* next;
};

struct Table_14134dcd0 {
    uint32_t f0;
    uint32_t capacity;
    uint8_t pad[0x18];
    Entry_14134dcd0* entries;

    void ForEachSave(Ctx_14134dcd0* ctx);
};

// Iterates occupied hash-table entries and serializes each key and entry value.
// src: PC_PDB_2019 0x14134dcd0
void Table_14134dcd0::ForEachSave(Ctx_14134dcd0* ctx)
{
    Entry_14134dcd0* cur = 0;
    Entry_14134dcd0* end = 0;
    if (entries) {
        cur = entries;
        end = entries + capacity;
        bool go = true;
        while (go) {
            if (cur >= end || cur->next != 0) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Entry_14134dcd0* stop = entries ? (entries + capacity) : 0;
    int cont = 1;
    while (cur != stop && cont == 1) {
        uint32_t k = cur->key;
        if (ctx->useAlt) {
            ctx->ok = ctx->ok && FUN_141359470(ctx->stream, k);
        } else {
            ctx->ok = ctx->ok && ctx->stream->WriteU32(k);
        }
        ctx->ok = ctx->ok && cur->val != 0 && FUN_14134c1a0(cur->val, ctx->stream);
        cont = ctx->ok ? 1 : 0;
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
}
}   // namespace f4m_14134dcd0

// @f4 0x14134de30
namespace f4m_14134de30 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to done flags.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class DoneTable {
public:
    struct Entry {
        uint32_t key;
        bool value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SaveItemsDoneFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void FUN_14134de30(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each done flag.  src: modding community (Buffout 4 PDB, name)
struct SaveItemsDoneFunctor {
    // SaveItemsDoneFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult FUN_141350a10(uint32_t key, bool value);

    BSContainer::ForEachResult operator()(uint32_t& key, bool& value) { return FUN_141350a10(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void DoneTable::FUN_14134de30<GameScript::SaveItemsDoneFunctor>(GameScript::SaveItemsDoneFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_14134de30

// @f4 0x14134dee0
namespace f4m_14134dee0 {
extern "C" void FUN_141350010(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_14134dee0(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        FUN_141350010(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134dee0

// @f4 0x14134df50
namespace f4m_14134df50 {
extern "C" void FUN_141350120(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_14134df50(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        FUN_141350120(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134df50

// @f4 0x14134dfc0
namespace f4m_14134dfc0 {
extern "C" void FUN_141350240(void* dst, void* src);
struct Entry {
    uint32_t key;
    uint32_t pad4;
    uint64_t val;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool FUN_14134dfc0(Table* t, Entry* entries, uint32_t hash, uint32_t* keyPtr, void* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint32_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        FUN_141350240(outVal, &found->val);
    }
    return ok;
}
}   // namespace f4m_14134dfc0
