// src/f4staging/f4blk_141d10000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <new>

// @f4 0x141d1c020
namespace f4m_141d1c020 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* FUN_141d1c020(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_141d1c020

// @f4 0x141d1c030
namespace f4m_141d1c030 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1458d0800;

void FUN_14010d0b0(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141d1c030(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_14010d0b0((char*)DAT_1458d0800 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141d1c030

// @f4 0x141d1c0c0
namespace f4m_141d1c0c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d0800;

void FUN_1400ee860(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141d1c0c0(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d0800);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee860(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d1c0c0

// @f4 0x141d1c110
namespace f4m_141d1c110 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458d0800;

void FUN_1400ee860(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141d1c110(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458d0800);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400ee860(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141d1c110

// @f4 0x141d1c170
namespace f4m_141d1c170 {
uint64_t FUN_141d20100(uint64_t);
uint64_t FUN_141d1e0a0(uint64_t, uint64_t);

uint32_t FUN_141d1c170(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141d20100(arg2 + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        FUN_141d1e0a0(arg2 + 0x300, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace f4m_141d1c170

// @f4 0x141d1c1d0
namespace f4m_141d1c1d0 {
uint64_t FUN_141d20260(uint64_t);
uint64_t FUN_141d1e210(uint64_t, uint64_t);

uint32_t FUN_141d1c1d0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141d20260(arg2 + 0x80);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        FUN_141d1e210(arg2 + 0x380, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace f4m_141d1c1d0

// @f4 0x141d1c230
namespace f4m_141d1c230 {
uint64_t FUN_141d201b0(uint64_t);
uint64_t FUN_141d1e160(uint64_t, uint64_t);

uint32_t FUN_141d1c230(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_141d201b0(arg2 + 0x200);
    if (!(callResult1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(callResult1);
        FUN_141d1e160(arg2 + 0xc00, callResult1);
        return value2;
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(arg1)->fetch_add(1));
    return atomicValue2;
}
}   // namespace f4m_141d1c230

// @f4 0x141d1c2d0
namespace f4m_141d1c2d0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool FUN_141d1c2d0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::FUN_141d1c2d0(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_141d1c2d0

// @f4 0x141d1c340
namespace f4m_141d1c340 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void FUN_141b0f450(PoolAllocator* allocator, int* state);
void FUN_141b0f2e0(PoolAllocator* allocator, void* block, int flags);

void FUN_141d1c340(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_141d1c340

// @f4 0x141d1c400
namespace f4m_141d1c400 {
struct OwnedObject;

// An object released through its own virtual slot.
struct Releasable_141d1c400
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

// One chained hash-table slot.
struct Slot_141d1c400
{
    void* key;                 // 00
    Releasable_141d1c400* value;  // 08
    Slot_141d1c400* next;      // 10
};

// The table: bucket array at 0x20.
struct Table_141d1c400
{
    int unk00;
    uint32_t count;      // 04
    uint32_t limit;      // 08
    uint32_t unk0C;      // 0C
    void* end;           // 10
    int unk18;
    Slot_141d1c400* buckets;  // 20
};

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

// Releases every used slot's value and optionally frees the bucket array.
void FUN_141d1c400(Table_141d1c400* table, int unused, bool freeBuckets)
{
    Slot_141d1c400* slot = table->buckets;
    if (slot != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (slot->next != 0)
            {
                slot->value->unk10();
                slot->next = 0;
            }
            ++slot;
        }
        if (freeBuckets)
        {
            slot = table->buckets;
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, (OwnedObject*)slot, 0);
            table->count = 0;
            table->buckets = 0;
        }
    }
    else
    {
        table->count = 0;
    }
    table->limit = table->count;
    table->unk0C = table->count;
}
}   // namespace f4m_141d1c400

// @f4 0x141d1c4c0
namespace f4m_141d1c4c0 {
extern "C" void* FUN_141d20100(void* self);
extern "C" void FUN_141d1e0a0(void* self, void* ptr);

extern "C" void FUN_141d1c4c0(uint32_t value, void* obj)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(obj);
    void* result = FUN_141d20100(base + 0x300);
    if (result != nullptr) {
        *reinterpret_cast<uint32_t*>(result) = value;
        FUN_141d1e0a0(base + 0x80, result);
    }
}
}   // namespace f4m_141d1c4c0

// @f4 0x141d1c500
namespace f4m_141d1c500 {
extern "C" void* FUN_141d20260(void* self);
extern "C" void FUN_141d1e210(void* self, void* ptr);

extern "C" void FUN_141d1c500(int id, void* obj)
{
    void* result = FUN_141d20260(reinterpret_cast<uint8_t*>(obj) + 0x380);
    if (result != nullptr) {
        *reinterpret_cast<int*>(result) = id;
        FUN_141d1e210(reinterpret_cast<uint8_t*>(obj) + 0x80, result);
    }
}
}   // namespace f4m_141d1c500

// @f4 0x141d1c540
namespace f4m_141d1c540 {
struct LockFreePointerRing;
void PushPointer(LockFreePointerRing* ring, void* pointer);

struct QueueNode {
    uint32_t value;
};

struct NodePool;
QueueNode* FUN_141d201b0(NodePool* pool);

struct ValueQueue;

// Takes a node from the queue's pool, stores value in it and pushes it onto the ring.
void FUN_141d1c540(uint32_t value, ValueQueue* queue) {
    QueueNode* node = FUN_141d201b0(reinterpret_cast<NodePool*>(reinterpret_cast<char*>(queue) + 0xC00));
    if (node) {
        node->value = value;
        PushPointer(reinterpret_cast<LockFreePointerRing*>(reinterpret_cast<char*>(queue) + 0x200), node);
    }
}
}   // namespace f4m_141d1c540

// @f4 0x141d1c580
namespace f4m_141d1c580 {
struct ScatterEntry_141d1c580 {
    uint64_t key;
    uint64_t value;
    ScatterEntry_141d1c580* next;

    ScatterEntry_141d1c580(const uint64_t& newKey, const uint64_t& newValue, ScatterEntry_141d1c580* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable_141d1c580;
extern ScatterEntry_141d1c580* FUN_141d1fb70(ScatterTable_141d1c580* table, ScatterEntry_141d1c580* entries);
extern void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable_141d1c580 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_141d1c580* sentinel;

    bool SetAt(ScatterEntry_141d1c580* entries, uint32_t hash, const uint64_t* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x141d1c580
bool ScatterTable_141d1c580::SetAt(ScatterEntry_141d1c580* entries, uint32_t hash, const uint64_t* key, const uint64_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry_141d1c580* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry_141d1c580(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry_141d1c580* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry_141d1c580* freeEntry = FUN_141d1fb70(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    FUN_141b10830(&existingHash, entry->key, 0);
                    ScatterEntry_141d1c580* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry_141d1c580(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry_141d1c580), entry, sizeof(ScatterEntry_141d1c580));
                        home->next = freeEntry;
                        new (entry) ScatterEntry_141d1c580(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_141d1c580

// @f4 0x141d1c6f0
namespace f4m_141d1c6f0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void FUN_141d20930(ScatterTable* table);
void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t mode);
bool FUN_141d1c580(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void FUN_141d1c6f0(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141d1c580(table, table->entries, keyHash, key, value, extra)) {
        FUN_141d20930(table);
    }
}
}   // namespace f4m_141d1c6f0

// @f4 0x141d1c970
namespace f4m_141d1c970 {
void FUN_141d1c9d0(void* apThis);

void* FUN_141d1c970(void* apThis)
{
	FUN_141d1c9d0(apThis);
	return apThis;
}
}   // namespace f4m_141d1c970

// @f4 0x141d1c990
namespace f4m_141d1c990 {
void FUN_141d1cd70(void* apThis);

void* FUN_141d1c990(void* apThis)
{
	FUN_141d1cd70(apThis);
	return apThis;
}
}   // namespace f4m_141d1c990

// @f4 0x141d1c9b0
namespace f4m_141d1c9b0 {
void FUN_141d1cba0(void* apThis);

void* FUN_141d1c9b0(void* apThis)
{
	FUN_141d1cba0(apThis);
	return apThis;
}
}   // namespace f4m_141d1c9b0

// @f4 0x141d1cf80
namespace f4m_141d1cf80 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* FUN_141d1cf80();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141d1cf80()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}
}   // namespace f4m_141d1cf80

// @f4 0x141d1cfc0
namespace f4m_141d1cfc0 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* FUN_141d1cfc0();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::FUN_141d1cfc0()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace f4m_141d1cfc0
