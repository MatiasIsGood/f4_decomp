// src/f4staging/f4blk_1405d0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1405d3030
namespace f4m_1405d3030 {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* FUN_141b138a0(BTree* tree, uint32_t size);
bool FUN_1405c8860(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool FUN_1405d3030(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = FUN_1405c8860(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = FUN_141b138a0(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace f4m_1405d3030

// @f4 0x1405d3150
namespace f4m_1405d3150 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1405d3150
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1405c9a50(HashMap_1405d3150* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1405d1450(HashMap_1405d3150* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1405d3150(HashMap_1405d3150* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1405c9a50(map, map->entries, hash, key, value, &existed))
    {
        FUN_1405d1450(map);
    }
}
}   // namespace f4m_1405d3150

// @f4 0x1405d31e0
namespace f4m_1405d31e0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_1405d31e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_1405c9bc0(HashMap_1405d31e0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_1405d1560(HashMap_1405d31e0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_1405d31e0(HashMap_1405d31e0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_1405c9bc0(map, map->entries, hash, key, value, &existed))
    {
        FUN_1405d1560(map);
    }
}
}   // namespace f4m_1405d31e0

// @f4 0x1405d3270
namespace f4m_1405d3270 {
struct HashMap_1405d3270
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1405c9d70(HashMap_1405d3270* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405d1670(HashMap_1405d3270* map);

void FUN_1405d3270(HashMap_1405d3270* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405c9d70(map, map->entries, keyHash, key, value, &result))
        FUN_1405d1670(map);
}
}   // namespace f4m_1405d3270

// @f4 0x1405d3300
namespace f4m_1405d3300 {
struct HashMap_1405d3300
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1405c9ee0(HashMap_1405d3300* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405d1780(HashMap_1405d3300* map);

void FUN_1405d3300(HashMap_1405d3300* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405c9ee0(map, map->entries, keyHash, key, value, &result))
        FUN_1405d1780(map);
}
}   // namespace f4m_1405d3300

// @f4 0x1405d3390
namespace f4m_1405d3390 {
struct HashMap_1405d3390
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_1405ca050(HashMap_1405d3390* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_1405d19a0(HashMap_1405d3390* map);

void FUN_1405d3390(HashMap_1405d3390* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_1405ca050(map, map->entries, keyHash, key, value, &result))
        FUN_1405d19a0(map);
}
}   // namespace f4m_1405d3390

// @f4 0x1405d3470
namespace f4m_1405d3470 {
// Sets the rotation of one slot: written to the attached object's local transform when the
// slot has an object, otherwise kept in the slot itself.
struct NiMatrixRow
{
    float x;
    float y;
    float z;
    float w;

    NiMatrixRow& operator=(const NiMatrixRow& other)
    {
        float newW = other.w;
        float newZ = other.z;
        float newY = other.y;
        float newX = other.x;
        x = newX;
        y = newY;
        z = newZ;
        w = newW;
        return *this;
    }
};

struct NiMatrix3
{
    NiMatrixRow entry[3];
};

struct SlotObject
{
    uint8_t unk00[0x30];
    NiMatrix3 rotate;
};

struct Slot
{
    NiMatrix3 rotate;
    uint8_t unk30[0x58];
    SlotObject* object;
    uint8_t unk90[0x10];
};

struct SlotOwner
{
    uint8_t unk000[0x148];
    Slot* slots;

    void FUN_1405d3470(int index, const NiMatrix3& rotate);
};

void SlotOwner::FUN_1405d3470(int index, const NiMatrix3& rotate)
{
    Slot& slot = slots[index];
    if (slot.object)
        slot.object->rotate = rotate;
    else
        slot.rotate = rotate;
}
}   // namespace f4m_1405d3470

// @f4 0x1405d3570
namespace f4m_1405d3570 {
struct Obj {
    char m_pad_0x0[0xd10];
    void* m_value;
};

void FUN_1405d3570(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d3570

// @f4 0x1405d3580
namespace f4m_1405d3580 {
// src: RTTI .?AVTESActorBase@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TESActorBase {
public:
    virtual void FUN_1405d3580();  // vtable slot 105
};

// Does nothing in this class.
void TESActorBase::FUN_1405d3580()
{
}
}   // namespace f4m_1405d3580

// @f4 0x1405d3590
namespace f4m_1405d3590 {
struct Obj {
    char m_pad_0x0[0x2c8];
    void* m_value;
};

void FUN_1405d3590(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d3590

// @f4 0x1405d35a0
namespace f4m_1405d35a0 {
struct Obj {
    char m_pad_0x0[0x270];
    void* m_value;
};

void FUN_1405d35a0(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d35a0

// @f4 0x1405d35b0
namespace f4m_1405d35b0 {
struct ValuePair
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct Container
{
    uint64_t unknown000[1];
    uint8_t unknown008[0x28];
    uint64_t unknown030[1];
};

void FUN_1405d35b0(Container* container, uint32_t index, const ValuePair* pair)
{
    uint64_t* slot = container->unknown000 + index;
    if (slot != nullptr)
    {
        *slot = pair->unknown000;
    }
    uint64_t value = pair->unknown008;
    ++index;
    container->unknown030[index] = value;
}
}   // namespace f4m_1405d35b0

// @f4 0x1405d35d0
namespace f4m_1405d35d0 {
// Returns the value for the argument.  src: reasoned name
extern "C" void* FUN_140d89690(void* a2, void* aOut);

// The object being updated.  src: reasoned name
struct Self
{
    char pad000[0xd78];
    int m_iD78;  // 0xD78
};

// Copies the argument's value into the object.
// src: reasoned name
void FUN_1405d35d0(Self* self, void* a2)
{
    if (a2 == NULL)
        return;

    int value;
    int* result = (int*)FUN_140d89690(a2, &value);
    self->m_iD78 = *result;
}
}   // namespace f4m_1405d35d0

// @f4 0x1405d3600
namespace f4m_1405d3600 {
struct Object;

struct Object
{
	unsigned short u0;
};

unsigned short FUN_140568ff0(unsigned __int64, unsigned int);

void FUN_1405d3600(Object* apThis, unsigned __int64 auiArg1)
{
	unsigned short r0 = FUN_140568ff0(auiArg1, 2);
	unsigned __int64 v0 = r0;
	apThis->u0 = (unsigned short)v0;
}
}   // namespace f4m_1405d3600

// @f4 0x1405d3640
namespace f4m_1405d3640 {
struct Obj {
    char m_pad_0x0[0x90];
    void* m_value;
};

void FUN_1405d3640(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_1405d3640

// @f4 0x1405d3650
namespace f4m_1405d3650 {
void FUN_1405d3650(unsigned __int64* values, unsigned int index, unsigned __int64 value)
{
    values[static_cast<unsigned __int64>(index + 1u) + 6] = value;
}
}   // namespace f4m_1405d3650

// @f4 0x1405d3660
namespace f4m_1405d3660 {
// src: PC_PDB_2019 0x1405d3660

class NiPoint4
{
public:
    void Set(float ax, float ay, float az, float aw)
    {
        x = ax;
        y = ay;
        z = az;
        w = aw;
    }

    NiPoint4& operator=(const NiPoint4& arOther)
    {
        Set(arOther.x, arOther.y, arOther.z, arOther.w);
        return *this;
    }

    float x; // +0x00
    float y; // +0x04
    float z; // +0x08
    float w; // +0x0c
};

class NiMatrix3
{
public:
    NiMatrix3& operator=(const NiMatrix3& arOther)
    {
        for (int i = 0; i < 3; i++)
        {
            m_pEntry[i] = arOther.m_pEntry[i];
        }
        return *this;
    }

    NiPoint4 m_pEntry[3]; // +0x00
};

class BSFlattenedBoneTree
{
public:
    void SetBoneRotate(int aiBone, const NiMatrix3& arRotate);

    uint32_t unk00; // +0x00
    uint32_t unk04; // +0x04
    uint32_t unk08; // +0x08
    uint32_t unk0c; // +0x0c
    uint32_t unk10; // +0x10
    uint32_t unk14; // +0x14
    uint32_t unk18; // +0x18
    uint32_t unk1c; // +0x1c
    uint32_t unk20; // +0x20
    uint32_t unk24; // +0x24
    uint32_t unk28; // +0x28
    uint32_t unk2c; // +0x2c
    NiMatrix3 m_kLocalRotate; // +0x30
};

class BSFlattenedBoneRef
{
public:
    void SetRotate(const NiMatrix3& arRotate) const;

private:
    BSFlattenedBoneTree* spBaseObj; // +0x00
    int iBone;                      // +0x08
};

void BSFlattenedBoneRef::SetRotate(const NiMatrix3& arRotate) const
{
    if (!spBaseObj)
    {
        return;
    }

    if (iBone >= 0)
    {
        spBaseObj->SetBoneRotate(iBone, arRotate);
        return;
    }

    spBaseObj->m_kLocalRotate = arRotate;
}
}   // namespace f4m_1405d3660

// @f4 0x1405d36f0
namespace f4m_1405d36f0 {
// Stand-in for the owner class until include/ defines it.
struct Owner_1405d36f0 {
    uint8_t unknown0[56];
    int value;
};

// Stores the incoming value into the object's field.
void FUN_1405d36f0(Owner_1405d36f0* p, int value) { p->value = value; }
}   // namespace f4m_1405d36f0

// @f4 0x1405d3700
namespace f4m_1405d3700 {
struct BGSHeadPart;  // BGSHeadPart
class ScrapHeap;

// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};
// BSScrapArrayAllocator::Allocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b112d0(BSScrapArrayAllocator* allocator, uint32_t count, uint32_t itemSize);
// BSScrapArrayAllocator::Reallocate  // src: modding community (Buffout 4 PDB)
bool FUN_141b11360(BSScrapArrayAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// BSTArray<BGSHeadPart*, BSScrapArrayAllocator>
struct BGSHeadPartPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BGSHeadPartPtrArrayScrap::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (data) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else if (newSize > capacity) {
        if (capacity == 0) {
            result = FUN_141b112d0(this, newSize, sizeof(BGSHeadPart*));
        } else {
            result = FUN_141b11360(this, newSize, size, 0, 0, sizeof(BGSHeadPart*));
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_1405d3700

// @f4 0x1405d3790
namespace f4m_1405d3790 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1405d3790 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1405d3790(PointerArray_1405d3790* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1405d3790

// @f4 0x1405d3820
namespace f4m_1405d3820 {
bool FUN_141b10ff0(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1405d3820 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool FUN_1405d3820(PointerArray_1405d3820* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = FUN_141b10ff0(&array->allocator, count, 8);
        } else {
            ok = FUN_141b11070(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1405d3820

// @f4 0x1405d3a10
namespace f4m_1405d3a10 {
// Shifts the slots above index up by one in both 64-bit arrays.
void FUN_1405d3a10(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace f4m_1405d3a10

// @f4 0x1405d3ad0
namespace f4m_1405d3ad0 {
struct ListedObject;

// A BSTArray<ListedObject*> laid out as the engine's arrays are.
struct ListedObjectArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A lock-guarded set of object lists.
struct ObjectLists {
    BSSpinLock lock;
    ListedObjectArray activeObjects;
    ListedObjectArray pendingObjects;
    ListedObjectArray deferredObjects;
    uint8_t deferring;
};

void FUN_1400244d0(BSSpinLock* lock, const char* name);
void FUN_1405d2320(ListedObjectArray* array, uint32_t index, uint32_t count);

void FUN_1405d3ad0(ObjectLists* lists, ListedObject* object)
{
    if (!object) {
        return;
    }
    FUN_1400244d0(&lists->lock, NULL);

    uint32_t index = 0xFFFFFFFF;
    if (lists->deferring > 0) {
        ListedObjectArray& deferred = lists->deferredObjects;
        for (uint32_t i = 0; i < deferred.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(deferred.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index == 0xFFFFFFFF) {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&deferred.allocator);
            uint32_t slot = deferred.base.AddUninitialized(functor, deferred.allocator.capacity, sizeof(ListedObject*));
            if (slot != 0xFFFFFFFF) {
                ListedObject** entry = &static_cast<ListedObject**>(deferred.allocator.data)[slot];
                if (entry) {
                    *entry = object;
                }
            }
        }
    } else {
        ListedObjectArray& active = lists->activeObjects;
        for (uint32_t i = 0; i < active.base.size && index == 0xFFFFFFFF; ++i) {
            if (static_cast<ListedObject**>(active.allocator.data)[i] == object) {
                index = i;
            }
        }
        if (index != 0xFFFFFFFF) {
            FUN_1405d2320(&active, index, 1);
        }
    }

    ListedObjectArray& pending = lists->pendingObjects;
    uint32_t pendingIndex = 0xFFFFFFFF;
    for (int j = 0; static_cast<uint32_t>(j) < pending.base.size && pendingIndex == 0xFFFFFFFF; ++j) {
        if (static_cast<ListedObject**>(pending.allocator.data)[j] == object) {
            pendingIndex = j;
        }
    }
    if (pendingIndex != 0xFFFFFFFF) {
        uint32_t count = 1;
        uint32_t tail = pending.base.size - pendingIndex - 1;
        if (tail < count) {
            count = tail;
        }
        pending.base.MoveItems(pending.allocator.data, pendingIndex, pending.base.size - count, count, sizeof(ListedObject*));
        --pending.base.size;
    }

    uint32_t lockCount = lists->lock.lockCount;
    if (lockCount - 1 == 0) {
        lists->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lists->lock.lockCount, 0, lockCount);
    } else {
        _InterlockedDecrement((long*)&lists->lock.lockCount);
    }
}
}   // namespace f4m_1405d3ad0

// @f4 0x1405d3d30
namespace f4m_1405d3d30 {
// src: REASONED constructs the iterator state, following a next chunk at the end of the current one.
uint64_t* BuildChunkIteratorAtBoundary30_1405d3d30(const uintptr_t* fields, uint64_t* result) {
    const uintptr_t end = fields[6];
    uintptr_t current = fields[5];
    uint64_t empty[2];
    uint64_t occupied[2];
    const uint64_t* selected;
    if (end == current) {
        const uintptr_t chunk = fields[3];
        if (chunk && current >= chunk + 0x30) {
            const uintptr_t next = *reinterpret_cast<const uintptr_t*>(chunk + 0x30);
            current = next ? next : current;
        }
        empty[0] = current;
        empty[1] = 0;
        selected = empty;
    } else {
        occupied[1] = fields[1];
        occupied[0] = occupied[1] ? end : 0;
        selected = occupied;
    }
    result[0] = selected[0];
    result[1] = selected[1];
    return result;
}
}   // namespace f4m_1405d3d30

// @f4 0x1405d3f40
namespace f4m_1405d3f40 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_1405d3f40(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1405d3f40

// @f4 0x1405d3f90
namespace f4m_1405d3f90 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void FUN_14000e040(DispatchSink* sink, Record* record);

bool FUN_1405d3f90(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        FUN_14000e040(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1405d3f90
