// src/f4staging/f4blk_140ef0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140ef40e0
namespace f4m_140ef40e0 {
void FUN_140ef40e0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 16);
    array->elements.size -= count;
}
}   // namespace f4m_140ef40e0

// @f4 0x140ef4140
namespace f4m_140ef4140 {
extern "C" void FUN_1400aa840(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct Node_14028c3f0 {
    Node_14028c3f0* next;
    Node_14028c3f0* prev;
};

struct List_14028c3f0 {
    Node_14028c3f0* head;
    Node_14028c3f0* tail;
};

extern "C" void FUN_140ef4140(List_14028c3f0* self, void (*callback)(void*, void*), void* arg)
{
    Node_14028c3f0* node = self->tail;
    if (node != nullptr) {
        self->tail = node->prev;
        self->head = node->next;
        node->prev = nullptr;
        if (callback != nullptr) {
            callback(node, arg);
            return;
        }
        FUN_1400aa840(node);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, node, false);
        return;
    }
    self->head = nullptr;
}
}   // namespace f4m_140ef4140

// @f4 0x140ef41c0
namespace f4m_140ef41c0 {
struct UnkMap_140ef41c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140ecac60(UnkMap_140ef41c0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140ef41c0(UnkMap_140ef41c0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140ecac60(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140ef41c0

// @f4 0x140ef4210
namespace f4m_140ef4210 {
void FUN_141b10830(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC_140ef4210(uint64_t data)
{
    uint32_t crc;
    FUN_141b10830(crc, data, 0);
    return crc;
}

struct Entry_140ef4210;

class ScatterTable_140ef4210
{
public:
    void FUN_140ef4210(const uint64_t* key);
    void FUN_140ecad30(Entry_140ef4210* entries, uint32_t hash, const uint64_t* key, bool* removed);

    char pad00[0x20];
    Entry_140ef4210* entries;   // 0x20
};

// Looks the key up (removing it) via FUN_140ecad30.
void ScatterTable_140ef4210::FUN_140ef4210(const uint64_t* key)
{
    uint32_t hash;
    FUN_141b10830(hash, *key, 0);
    bool removed;
    FUN_140ecad30(entries, hash, key, &removed);
}
}   // namespace f4m_140ef4210

// @f4 0x140ef4260
namespace f4m_140ef4260 {
struct UnkMap_140ef4260
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140ecae00(UnkMap_140ef4260* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140ef4260(UnkMap_140ef4260* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140ecae00(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140ef4260

// @f4 0x140ef42b0
namespace f4m_140ef42b0 {
struct UnkMap_140ef42b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140ecaef0(UnkMap_140ef42b0* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140ef42b0(UnkMap_140ef42b0* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140ecaef0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140ef42b0

// @f4 0x140ef4320
namespace f4m_140ef4320 {
extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern uint32_t DAT_1438cce04;

struct NiPoint3 {
    __forceinline void Assign(const float& newX, const float& newY, const float& newZ) {
        x = newX;
        y = newY;
        z = newZ;
    }

    float x;
    float y;
    float z;
};

struct ImpactFlags {
    __forceinline void Reset() {
        count = 0;
        unk54 = false;
        unk55 = true;
        unk57 = false;
        unk58 = false;
        unk56 = false;
    }

    uint32_t count;
    bool unk54;
    bool unk55;
    bool unk56;
    bool unk57;
    bool unk58;
};

struct ImpactData {
    void FUN_140ef4320();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    NiPoint3 position;
    NiPoint3 normal;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint32_t sourceHandle;
    uint32_t targetHandle;
    ImpactFlags flags;
};

// Resets the impact record.
void ImpactData::FUN_140ef4320() {
    unk00 = 0;
    unk08 = 0;
    unk10 = 0;
    position.Assign(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    normal.Assign(DAT_145c08da0, DAT_145c08da4, DAT_145c08da8);
    unk30 = 0;
    unk38 = 0;
    unk40 = 0;
    sourceHandle = DAT_1438cce04;
    targetHandle = DAT_1438cce04;
    flags.Reset();
}
}   // namespace f4m_140ef4320

// @f4 0x140ef43b0
namespace f4m_140ef43b0 {
class Actor;

class PlayerControllerXRawChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXRawChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ef43b0(BSTAnimationGraphDataChannel<Actor, float, PlayerControllerXRawChannel>* object)
{
}
}   // namespace f4m_140ef43b0

// @f4 0x140ef43c0
namespace f4m_140ef43c0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void FUN_140ef43c0();
};

void FUN_140f636a0(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140ef43c0()
{
    FUN_140f636a0(&member, item);
}
}   // namespace f4m_140ef43c0

// @f4 0x140ef43d0
namespace f4m_140ef43d0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void FUN_140ef43d0();
};

void FUN_140f63c80(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140ef43d0()
{
    FUN_140f63c80(&member, item);
}
}   // namespace f4m_140ef43d0

// @f4 0x140ef43e0
namespace f4m_140ef43e0 {
class Actor;

class PlayerControllerYRawChannel;

template <class T0, class T1, class T2> class BSTAnimationGraphDataChannel;

// src: RTTI (slot 2 of BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYRawChannel>'s vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140ef43e0(BSTAnimationGraphDataChannel<Actor, float, PlayerControllerYRawChannel>* object)
{
}
}   // namespace f4m_140ef43e0

// @f4 0x140ef43f0
namespace f4m_140ef43f0 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void FUN_140ef43f0();
};

void FUN_140f636a0(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140ef43f0()
{
    FUN_140f636a0(&member, item);
}
}   // namespace f4m_140ef43f0

// @f4 0x140ef4400
namespace f4m_140ef4400 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void FUN_140ef4400();
};

void FUN_140f63d80(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140ef4400()
{
    FUN_140f63d80(&member, item);
}
}   // namespace f4m_140ef4400

// @f4 0x140ef4410
namespace f4m_140ef4410 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x28.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x7];
    Item* item;

    void FUN_140ef4410();
};

void FUN_140f63b70(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140ef4410()
{
    FUN_140f63b70(&member, item);
}
}   // namespace f4m_140ef4410

// @f4 0x140ef4420
namespace f4m_140ef4420 {
void FUN_140f63830(void *adjusted, void *value);

void FUN_140ef4420(void *object) {
  char *bytes = static_cast<char *>(object);
  void *value = *reinterpret_cast<void **>(bytes + 0x48);
  FUN_140f63830(bytes + 0x20, value);
}
}   // namespace f4m_140ef4420

// @f4 0x140ef4430
namespace f4m_140ef4430 {
struct Item;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x20 and an item pointer at +0x40.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Member member;
    char unknown021[0x1f];
    Item* item;

    void FUN_140ef4430();
};

void FUN_140f636a0(Member* member, Item* item);

// Hands the item to the member.
void Owner::FUN_140ef4430()
{
    FUN_140f636a0(&member, item);
}
}   // namespace f4m_140ef4430

// @f4 0x140ef4440
namespace f4m_140ef4440 {
uint32_t FUN_140ef4440(uint32_t count)
{
    uint32_t result = 1;
    uint32_t attempts = result + 30;
    if (count > result)
    {
        while (attempts-- != 0 && (result += result) < count)
        {
        }
    }
    return result;
}
}   // namespace f4m_140ef4440

// @f4 0x140ef4470
namespace f4m_140ef4470 {
struct Arg1;
struct Object;
struct Arg2;

struct Arg1
{
	unsigned int u0;
};

#pragma pack(push, 1)
struct Object
{
	unsigned int u0;
	unsigned __int64 u4;
};
#pragma pack(pop)

struct Arg2
{
	unsigned __int64 u0;
};



void FUN_140ef4470(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg2->u0;
	apThis->u4 = v0;
}
}   // namespace f4m_140ef4470

// @f4 0x140ef4480
namespace f4m_140ef4480 {
struct Arg1;
struct Object;

#pragma pack(push, 1)
struct Arg1
{
	unsigned int u0;
	unsigned __int64 u4;
};
#pragma pack(pop)

#pragma pack(push, 1)
struct Object
{
	unsigned int u0;
	unsigned __int64 u4;
};
#pragma pack(pop)



void FUN_140ef4480(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	unsigned __int64 v0 = apArg1->u4;
	apThis->u4 = v0;
}
}   // namespace f4m_140ef4480

// @f4 0x140ef4490
namespace f4m_140ef4490 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140ef4490(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140ef4490(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140ef4490

// @f4 0x140ef44d0
namespace f4m_140ef44d0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140ef44d0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140ef44d0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_140ef44d0

// @f4 0x140ef4510
namespace f4m_140ef4510 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_140ef4510(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140ef4510(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 280);
}
}   // namespace f4m_140ef4510

// @f4 0x140ef45c0
namespace f4m_140ef45c0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140ee3310(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140ef45c0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140ee3310(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140ef45c0

// @f4 0x140ef4710
namespace f4m_140ef4710 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140ee3370(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140ef4710(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140ee3370(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140ef4710

// @f4 0x140ef4860
namespace f4m_140ef4860 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_140ef4860(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140ef4860

// @f4 0x140ef4a00
namespace f4m_140ef4a00 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140ee3420(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140ef4a00(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140ee3420(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140ef4a00

// @f4 0x140ef4b50
namespace f4m_140ef4b50 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140ee3480(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140ef4b50(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140ee3480(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140ef4b50

// @f4 0x140ef4ca0
namespace f4m_140ef4ca0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140ee34e0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140ef4ca0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140ee34e0(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140ef4ca0

// @f4 0x140ef4df0
namespace f4m_140ef4df0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_140ee3540(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140ef4df0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_140ee3540(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140ef4df0

// @f4 0x140ef4f40
namespace f4m_140ef4f40 {
// Local family reference: task-0820, adapted after independent review to this target's 32-bit key and value byte at node+0xc.
// Reference: FNV nitmapbase.cpp insertion; target key is 32-bit and value is one byte.
struct Node {Node* next;unsigned int key;unsigned char value;};
struct Map {virtual void slot0();virtual unsigned int Hash(unsigned int);virtual bool Equals(unsigned int,unsigned int);virtual void Initialize(Node*,unsigned int,unsigned char);virtual void slot4();virtual Node* Allocate();unsigned int buckets;Node** table;unsigned int count;void FUN_140ef4f40(unsigned int,unsigned char);};
void Map::FUN_140ef4f40(unsigned int key,unsigned char value){unsigned int index=Hash(key);Node* item=table[index];while(item){if(Equals(key,item->key)){item->value=value;return;}item=item->next;}item=Allocate();Initialize(item,key,value);item->next=table[index];table[index]=item;++count;}
}   // namespace f4m_140ef4f40
