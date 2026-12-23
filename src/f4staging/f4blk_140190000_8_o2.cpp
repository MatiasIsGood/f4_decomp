// src/f4staging/f4blk_140190000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <type_traits>
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140198020
namespace f4m_140198020 {
extern "C" void FUN_141b13830(void* q);
extern "C" void* FUN_141b138a0(void* q, size_t size);
extern "C" void FUN_1401950e0(void* q);
extern "C" uint8_t DAT_1436d4100;

struct _140198020_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140198020 {
    uint64_t f00;
    _140198020_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140198020_Page {
    _140198020_Entry* items[128];
    _140198020_Page* next;
};

struct _140198020_Iter {
    _140198020_Entry** cur;
    _140198020_Page* page;

    _140198020_Iter(_140198020_Entry** c, _140198020_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140198020_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _140198020_Alloc {
    uint64_t unk00;
    _140198020_Alloc() { FUN_141b13830(this); }
};

struct _140198020_ChunkQueue {
    _140198020_Alloc alloc;
    _140198020_Page* head;
    _140198020_Page** tailNext;
    _140198020_Page* tail;
    _140198020_Page* freeList;
    _140198020_Entry** tailEnd;
    _140198020_Entry** headPtr;
    uint32_t count;

    _140198020_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140198020_ChunkQueue() {
        FUN_1401950e0(this);
    }

    _140198020_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140198020_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140198020_Page*)FUN_141b138a0(this, sizeof(_140198020_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_140198020_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140198020_Entry** EndPtr() const {
        _140198020_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140198020_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140198020_Iter(EndPtr(), NULL)
            : _140198020_Iter(head ? headPtr : NULL, head);
    }

    _140198020_Iter End() const {
        return _140198020_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140198020::RehashClearTombstones() {
    if (count != 0) {
        _140198020_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140198020_Entry* const* slot = &buckets[i];
            _140198020_Entry* e = *slot;
            if (e && e != (_140198020_Entry*)&DAT_1436d4100) {
                _140198020_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140198020_Iter it = queue.Begin();
        _140198020_Iter end = queue.End();
        while (it != end) {
            _140198020_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140198020_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_140198020

// @f4 0x1401982a0
namespace f4m_1401982a0 {
struct ResourceTable;
struct ResourceKey;
struct ResourceHandle;
struct RequestOptions;

struct ResourceManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    ResourceTable& GetTable()
    {
        return *reinterpret_cast<ResourceTable*>(&tableStorage);
    }

    uintptr_t tableStorage;
};

enum ResourceResult
{
    kReportFailure = 6
};

extern void (*DAT_1436d8c38)();

ResourceResult FUN_1401982f0(ResourceTable* table, void* requestContext, const ResourceKey* key,
                             ResourceHandle* handle, bool create, uint32_t flags,
                             const RequestOptions* options);

ResourceResult FUN_1401982a0(ResourceManager* manager, const ResourceKey* key,
                             ResourceHandle* handle, bool create, uint32_t flags,
                             const RequestOptions* options)
{
    const ResourceResult result = FUN_1401982f0(&manager->GetTable(), 0, key, handle, create,
                                               flags, options);
    if (result == kReportFailure)
    {
        DAT_1436d8c38();
    }
    return result;
}
}   // namespace f4m_1401982a0

// @f4 0x1401982f0
namespace f4m_1401982f0 {
struct Container {
    char field_00[0x80];
    char sub_80[1];
};

void* FUN_1401936c0(void* table, void* key, void* callback);
void* FUN_140193a50(void* table, void* key, void*** ref);
void FUN_140195840(void* slot, int value);
void* FUN_140196000(void* table, void* key);
int FUN_140198510(Container* container, void* arg, void* item, void** slot, int number, void* extra);
void FUN_141b71700(void** handle);
void FUN_141b715e0(void* handle);
bool FUN_141b72000(void* handle, void* key);
void FUN_140197380();

// Finds or creates an entry for a key, then hands it on.
int FUN_1401982f0(Container* container, void* arg, void* key, void** slot, bool flag, int number, void* extra)
{
    void* item;
    if (flag) {
        item = FUN_1401936c0(container->sub_80, key, &FUN_140197380);
    } else {
        item = FUN_140196000(container->sub_80, key);
        if (!item) {
            void* handle;
            FUN_141b71700(&handle);
            if (FUN_141b72000(handle, key)) {
                void** handleRef = &handle;
                item = FUN_140193a50(container->sub_80, key, &handleRef);
            }
            FUN_141b715e0(handle);
        }
    }
    if (!item)
        return 1;
    if (*slot == item)
        FUN_140195840(slot, 0);
    return FUN_140198510(container, arg, item, slot, number, extra);
}
}   // namespace f4m_1401982f0

// @f4 0x1401983f0
namespace f4m_1401983f0 {
void FUN_1401982f0(void* object, int index, void* source, void* context, uint8_t flag, uint32_t count, void* data);

void FUN_1401983f0(void* object, void* source, void* context, uint8_t flag, uint32_t count, void* data)
{
    FUN_1401982f0(object, 0, source, context, flag, count, data);
}
}   // namespace f4m_1401983f0

// @f4 0x140198510
namespace f4m_140198510 {
int FUN_141b6d750(void* object, uint64_t key, int* status, int value);
void FUN_140195840(void* other, uint64_t key);
int FUN_140197ac0(void* object, void* first, uint64_t key, int value, void* extra);

// Generic: forwards to a helper, then takes the second helper's result when the status is 1.
int FUN_140198510(void* object, void* first, uint64_t key, void* other, int value, void* extra) {
    int status = 0;
    int result = FUN_141b6d750(object, key, &status, value);
    FUN_140195840(other, key);
    if (status == 1) {
        return FUN_140197ac0(object, first, key, value, extra);
    }
    return result;
}
}   // namespace f4m_140198510

// @f4 0x1401985a0
namespace f4m_1401985a0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* FUN_141b138a0(SlotQueue* queue, unsigned long long size);

void** FUN_1401985a0(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(FUN_141b138a0(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_1401985a0

// @f4 0x140198660
namespace f4m_140198660 {
// A lookup key: two words compared as one 64-bit value plus a third word compared on its own.
struct EntryKey
{
    uint32_t id;
    uint32_t group;
    uint32_t variant;

    uint64_t GroupAndId() const
    {
        return (static_cast<uint64_t>(group) << 32) | id;
    }

    bool operator==(const EntryKey& other) const
    {
        return (GroupAndId() == other.GroupAndId()) & (variant == other.variant);
    }
};

// An open-addressed table of EntryKey: the bucket array, its power-of-two capacity and an entry count.
// An empty bucket holds null; a removed entry is left behind as the tombstone the caller passes in.
struct EntryTable
{
    uint64_t entryCount;
    EntryKey** buckets;
    uint32_t capacity;

    EntryKey** FUN_140198660(const EntryKey& key, const EntryKey* deleted);
};

// Probes the table for key and returns the bucket that holds it, or, when there is none, the bucket where the
// key should be inserted: the first empty or tombstone bucket met on the way. The probe sequence advances as
// index * 5 + 1 masked to the capacity, and at most capacity buckets are visited.
EntryKey** EntryTable::FUN_140198660(const EntryKey& key, const EntryKey* deleted)
{
    uint32_t remaining = capacity;
    const uint32_t hash = key.id;
    const uint32_t mask = remaining - 1;
    EntryKey** result = 0;
    uint32_t index = hash & mask;
    do
    {
        EntryKey* entry = buckets[index];
        if (!entry)
        {
            // Empty bucket: a usable insertion point, and the search stops here.
            if (!result)
                result = &buckets[index];
            remaining = 1;
        }
        else if (entry == deleted)
        {
            // Tombstone: remember it as an insertion point but keep looking for the key itself.
            if (!result)
                result = &buckets[index];
            index = (index * 5 + 1) & mask;
        }
        else if (*entry == key)
        {
            // The key is already stored here.
            result = &buckets[index];
            remaining = 1;
        }
        else
        {
            index = (index * 5 + 1) & mask;
        }
    } while (--remaining);
    return result;
}
}   // namespace f4m_140198660

// @f4 0x140198720
namespace f4m_140198720 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140198720(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140198720(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140198720

// @f4 0x1401987a0
namespace f4m_1401987a0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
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

extern HashEntry* FUN_140197160(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_1401987a0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140197160(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_1401987a0

// @f4 0x1401988f0
namespace f4m_1401988f0 {
struct HashMap_1401988f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140194400(HashMap_1401988f0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140197c90(HashMap_1401988f0* map);

void FUN_1401988f0(HashMap_1401988f0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140194400(map, map->entries, keyHash, key, value, &result))
        FUN_140197c90(map);
}
}   // namespace f4m_1401988f0

// @f4 0x140198980
namespace f4m_140198980 {
struct RefObject_140198980 {
    virtual void unk00();
    virtual void unk08() = 0;

    uint64_t field08;
    long refCount;
};

struct HolderSlot_140198980 {
    uint64_t unk00[9];
    RefObject_140198980* current;
};

struct RefHolder_140198980 {
    uint64_t unk00[11];
    HolderSlot_140198980* slot;
};

void FUN_140198980(RefHolder_140198980* holder, RefObject_140198980* object)
{
    HolderSlot_140198980* slot = holder->slot;
    RefObject_140198980* previous = slot->current;

    if (previous != object) {
        if (object != 0)
            _InterlockedIncrement((long*)&object->field08);

        slot->current = object;

        if (previous != 0 && _InterlockedDecrement((long*)&previous->field08) == 0)
            previous->unk08();
    }
}
}   // namespace f4m_140198980

// @f4 0x1401989b0
namespace f4m_1401989b0 {
// An object with a position pointer at +0xb8.  src: reasoned name
struct Object {
    char unknown000[0xb8];
    NiPoint3* position;

    void FUN_1401989b0(const NiPoint3* value);
};

// Copies the value into the position.
void Object::FUN_1401989b0(const NiPoint3* value)
{
    *position = *value;
}
}   // namespace f4m_1401989b0

// @f4 0x1401989d0
namespace f4m_1401989d0 {
void FUN_1401989d0(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xc8) = value;
}
}   // namespace f4m_1401989d0

// @f4 0x1401989e0
namespace f4m_1401989e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void FUN_1401989e0(UnkObject* self, void* value) {
    self->unk30 = value;
}
}   // namespace f4m_1401989e0

// @f4 0x1401989f0
namespace f4m_1401989f0 {
void FUN_1401989f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>(arg1) = ((static_cast<uint64_t>(static_cast<uint32_t>(arg3)) << 0x20) | (arg2 >> 0x20));
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = ((arg2 << 0x20) | static_cast<uint64_t>(static_cast<uint32_t>(arg4)));
}
}   // namespace f4m_1401989f0

// @f4 0x140198a20
namespace f4m_140198a20 {
void FUN_140198a20(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0x190) = value;
}
}   // namespace f4m_140198a20

// @f4 0x140198a30
namespace f4m_140198a30 {
// Reasoned: four points stored by component (x at 0x00, y at 0x10, z at 0x20); sets point i.
struct FUN_140198a30_Points
{
    void FUN_140198a30(uint32_t index, float x, float y, float z);

    float x[4]; // 0x00
    float y[4]; // 0x10
    float z[4]; // 0x20
};

void FUN_140198a30_Points::FUN_140198a30(uint32_t index, float px, float py, float pz)
{
    z[index] = pz;
    x[index] = px;
    y[index] = py;
}
}   // namespace f4m_140198a30

// @f4 0x140198a50
namespace f4m_140198a50 {
struct ThreeInts {
    int first;
    int second;
    int third;
    int fourth;
};

void FUN_140198a50(ThreeInts* ptr, int value)
{
    ptr->second = value;
    ptr->third = value;
    ptr->fourth = value;
}
}   // namespace f4m_140198a50

// @f4 0x140198a60
namespace f4m_140198a60 {
// An object with a position vector at 0x60.
// src: reasoned name
struct PositionedObject {
    uint8_t pad00[0x60];
    float x;  // 0x60
    float y;  // 0x64
    float z;  // 0x68
};

// Stores the position of the object.
// src: reasoned name
void PositionedObject_SetPosition(PositionedObject* self, float x, float y, float z)
{
    self->x = x;
    self->y = y;
    self->z = z;
}
}   // namespace f4m_140198a60

// @f4 0x140198a70
namespace f4m_140198a70 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_140198a70(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_140198a70

// @f4 0x140198a80
namespace f4m_140198a80 {
struct Object {
    uint8_t pad0[0x8];
    void* ptr;
};

void FUN_140198a80(Object* obj, void** ptr)
{
    obj->ptr = *ptr;
}
}   // namespace f4m_140198a80

// @f4 0x140198a90
namespace f4m_140198a90 {
void FUN_140198a90(void* self, float value)
{
    *reinterpret_cast<float*>(static_cast<unsigned char*>(self) + 0xf4) = value;
}
}   // namespace f4m_140198a90

// @f4 0x140198aa0
namespace f4m_140198aa0 {
void FUN_140198aa0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x170);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
    if (!(value2 == 0)) {
        *reinterpret_cast<uint8_t*>(value2 + 0x51) = static_cast<uint8_t>(static_cast<uint8_t>(arg3) == 0);
    }
}
}   // namespace f4m_140198aa0

// @f4 0x140198ac0
namespace f4m_140198ac0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140198ac0 {
    volatile long raw;
};

bool FUN_140198ac0(LockVal_140198ac0* lockVal, uint32_t* spinCount) {
    LockVal_140198ac0 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140198ac0 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140198ac0

// @f4 0x140198b90
namespace f4m_140198b90 {
struct RefOwner;

bool FUN_141b6e600(void* ref, bool flag, uint32_t type, void* owner);
void FUN_140196e80(void* list, void* ref, void* owner);

struct RefHolder
{
    void* ref;
};

struct Owner
{
    char pad[0x100];
    void* list;
};

int FUN_140198b90(Owner* owner, RefHolder* holder, bool flag, uint32_t type)
{
    int result = 1;
    void* ref = holder->ref;
    if (ref)
    {
        if (!FUN_141b6e600(ref, flag, type, owner))
        {
            FUN_140196e80(&owner->list, ref, owner);
        }
        uint32_t v = *(uint32_t*)((uint8_t*)ref + 0xc) & 0x70000000;
        if (v == 0x30000000 || v == 0x40000000)
            result = 0;
    }
    return result;
}
}   // namespace f4m_140198b90

// @f4 0x140198cb0
namespace f4m_140198cb0 {
extern void* DAT_1458cd0a0;

void FUN_14000eea0(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool FUN_140198cb0(const uint32_t& key, void* const& item)
{
    if (item) {
        FUN_14000eea0(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140198cb0

// @f4 0x140198d00
namespace f4m_140198d00 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140198d00(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140198d00

// @f4 0x140198d70
namespace f4m_140198d70 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int FUN_140198d70(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140198d70

// @f4 0x140198dd0
namespace f4m_140198dd0 {
// FUN_140198dd0: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140198dd0;

class Checker_140198dd0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140198dd0* a_item);  // 20
};

struct Callback_140198dd0 {
    bool*              result;   // 00
    Checker_140198dd0* checker;  // 08

    uint32_t FUN_140198dd0(void* a_key, Item_140198dd0* a_item);
};

uint32_t Callback_140198dd0::FUN_140198dd0(void* a_key, Item_140198dd0* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140198dd0

// @f4 0x140198e10
namespace f4m_140198e10 {
uint64_t FUN_141b10d00(uint64_t);
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint64_t FUN_140198e10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x18) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x8) = 0;
    FUN_141b10d00((arg1 + 0x18));
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value5;
    FUN_141b41d70(arg1 + 0x28, arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = arg2;
    return arg1;
}
}   // namespace f4m_140198e10
