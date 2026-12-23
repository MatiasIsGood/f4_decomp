// src/f4staging/f4blk_140ca0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"

// @f4 0x140caa040
namespace f4m_140caa040 {
void FUN_1402f7b50(void* member, uint32_t zero, uint32_t unused);

struct Slot_140caa040
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t unk18;
    uint32_t pad1c;
    void* unk20;
};

struct SlotTable_140caa040
{
    void* unk00;
    Slot_140caa040* slots;
};

void FUN_140caa040(SlotTable_140caa040* table, uint32_t index, uint32_t count)
{
    Slot_140caa040* slot = table->slots + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            FUN_1402f7b50(slot, 0, 0);
            slot->unk10 = 0;
            slot->unk18 = 0xffffffff;
            slot->unk20 = 0;
        }
        ++slot;
    }
}
}   // namespace f4m_140caa040

// @f4 0x140caa180
namespace f4m_140caa180 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140caa180(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140caa180(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140caa180

// @f4 0x140caa200
namespace f4m_140caa200 {
extern "C" {
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool FUN_140caa200(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    FUN_141b10830(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140caa200

// @f4 0x140caa2a0
namespace f4m_140caa2a0 {
struct FUN_140caa2a0_Owner;
struct FUN_140caa2a0_Target;

BSSpinLock* FUN_140e7ace0(FUN_140caa2a0_Owner* owner);
FUN_140caa2a0_Target* FUN_140e7ad00(FUN_140caa2a0_Owner* owner);
void FUN_1400244d0(BSSpinLock* lock, int spins);
void FUN_140ca7fb0(FUN_140caa2a0_Target* target, void* argument);

// Forwards the argument to the owner's target while holding the owner's lock, when it has one.
void FUN_140caa2a0(FUN_140caa2a0_Owner* owner, void* argument)
{
    BSSpinLock* lock = FUN_140e7ace0(owner);
    if (lock) {
        FUN_1400244d0(lock, 0);
    }
    FUN_140caa2a0_Target* target = FUN_140e7ad00(owner);
    if (target) {
        FUN_140ca7fb0(target, argument);
    }
    if (lock) {
        lock->Unlock();
    }
}
}   // namespace f4m_140caa2a0

// @f4 0x140caa330
namespace f4m_140caa330 {
struct HashEntry
{
    uint32_t key;
    void* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

HashEntry* FUN_140caa330(HashTable* table, HashEntry* entries)
{
    HashEntry* freeEntry = nullptr;
    const uint32_t freeCount = table->freeCount;
    if (freeCount != 0)
    {
        const uint32_t mask = table->capacity - 1;
        size_t cursor = table->freeCursor;
        do
        {
            const uint32_t index = static_cast<uint32_t>(cursor - 1) & mask;
            cursor = index;
            table->freeCursor = static_cast<uint32_t>(cursor);
            HashEntry* entry = &entries[index];
            freeEntry = entry->next == nullptr ? entry : freeEntry;
        }
        while (freeEntry == nullptr);
        table->freeCount = freeCount - 1;
    }
    return freeEntry;
}
}   // namespace f4m_140caa330

// @f4 0x140caa3b0
namespace f4m_140caa3b0 {
extern __m128 DAT_145a6bc00;

struct Object
{
    virtual void unknown000() {}
    virtual void unknown008() {}
    virtual void unknown010() {}
    virtual void unknown018() {}
    virtual void unknown020() {}
    virtual void unknown028() {}
    virtual void unknown030() {}
    virtual void unknown038() {}
    virtual void unknown040() {}
    virtual void unknown048() {}
    virtual void unknown050() {}
    virtual void unknown058() {}
    virtual void unknown060() {}
    virtual void unknown068() {}
    virtual void unknown070() {}
    virtual void unknown078() {}
    virtual void unknown080() {}
    virtual void unknown088() {}
    virtual void unknown090() {}
    virtual void unknown098() {}
    virtual void unknown0a0() {}
    virtual void unknown0a8() {}
    virtual void unknown0b0() {}
    virtual void unknown0b8() {}
    virtual void unknown0c0() {}
    virtual void unknown0c8() {}
    virtual void unknown0d0() {}
    virtual void unknown0d8() {}
    virtual void unknown0e0() {}
    virtual void unknown0e8() {}
    virtual void unknown0f0() {}
    virtual void unknown0f8() {}
    virtual void unknown100() {}
    virtual void unknown108() {}
    virtual void unknown110() {}
    virtual void unknown118() {}
    virtual void unknown120() {}
    virtual void unknown128() {}
    virtual void unknown130() {}
    virtual void unknown138() {}
    virtual void unknown140() {}
    virtual void unknown148() {}
    virtual void unknown150() {}
    virtual void unknown158() {}
    virtual void unknown160() {}
    virtual void unknown168() {}
    virtual void unknown170() {}
    virtual void unknown178() {}
    virtual void unknown180() {}
    virtual void unknown188() {}
    virtual void unknown190() {}
    virtual void unknown198(__m128* values, uint8_t flag) {}
};

void FUN_140caa3b0(Object* object, __m128* result)
{
    __m128 values;
    object->unknown198(&values, 1);
    *result = _mm_mul_ps(DAT_145a6bc00, values);
}
}   // namespace f4m_140caa3b0

// @f4 0x140caa3e0
namespace f4m_140caa3e0 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_140caa3e0(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140caa3e0

// @f4 0x140caa4a0
namespace f4m_140caa4a0 {
// Does nothing (an empty override or callback).
void FUN_140caa4a0()
{
}
}   // namespace f4m_140caa4a0

// @f4 0x140caa4b0
namespace f4m_140caa4b0 {
void* FUN_140caa4b0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140caa4b0

// @f4 0x140caa4c0
namespace f4m_140caa4c0 {
void* FUN_140caa4c0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_140caa4c0

// @f4 0x140caa4d0
namespace f4m_140caa4d0 {
namespace ActorUtils {
    class ArmorRatingVisitorBase;
}

// src: RTTI (slot 1 of ActorUtils::ArmorRatingVisitorBase's vtable); the function's name is not known. It does nothing (an empty virtual function).
void FUN_140caa4d0(ActorUtils::ArmorRatingVisitorBase* object)
{
}
}   // namespace f4m_140caa4d0

// @f4 0x140caa4e0
namespace f4m_140caa4e0 {
// The object this getter reads.
struct UnkObject_140caa4e0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
    int32_t unk10;  // +0x10
};

int32_t FUN_140caa4e0(UnkObject_140caa4e0 *object)
{
    return object->unk10;
}
}   // namespace f4m_140caa4e0

// @f4 0x140caa4f0
namespace f4m_140caa4f0 {
class NiAVObject {
public:
    bool FUN_140caa4f0();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::FUN_140caa4f0()
{
    return flags == 0;
}
}   // namespace f4m_140caa4f0

// @f4 0x140caa500
namespace f4m_140caa500 {
extern const uint64_t* FUN_14006b1f0();

// src: REASONED reads the requested slot from the shared object.
uint64_t ReadSharedQwordSlot418() {
    return FUN_14006b1f0()[131];
}
}   // namespace f4m_140caa500

// @f4 0x140caa590
namespace f4m_140caa590 {
// Element of the hashed array (0x18 bytes).
struct Node140caa590 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls140caa590 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node140caa590* f20;     // +0x20 data

    void FUN_140caa590();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_140caa7c0(Cls140caa590*, Node140caa590*, int, Node140caa590*);
extern void FUN_141b14580(void*, void*);

void Cls140caa590::FUN_140caa590()
{
    uint32_t count = f04;
    Node140caa590* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node140caa590* data = (Node140caa590*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node140caa590), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node140caa590* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node140caa590* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_140caa7c0(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_140caa590

// @f4 0x140caa660
namespace f4m_140caa660 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_140caa660(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_140caa660

// @f4 0x140caa6e0
namespace f4m_140caa6e0 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_140caa6e0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_140caa6e0

// @f4 0x140caa770
namespace f4m_140caa770 {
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
    void FUN_140caa770(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140caa770(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 40);
}
}   // namespace f4m_140caa770

// @f4 0x140caa7c0
namespace f4m_140caa7c0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool FUN_140caa7c0(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* FUN_140caa330(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::FUN_140caa7c0(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = FUN_140caa330(this, entries);
            uint32_t existingHash;
            FUN_141b10830(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140caa7c0

// @f4 0x140caa910
namespace f4m_140caa910 {
struct HashMap_140caa910
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140ca9150(HashMap_140caa910* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140caa590(HashMap_140caa910* map);

void FUN_140caa910(HashMap_140caa910* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140ca9150(map, map->entries, keyHash, key, value, &result))
        FUN_140caa590(map);
}
}   // namespace f4m_140caa910

// @f4 0x140caa9a0
namespace f4m_140caa9a0 {
void* FUN_140caa040(void* self, uint32_t auiStart, uint32_t auiCount);
void FUN_1404ddd70(void* self, uint32_t auiStart, uint32_t auiCount);
bool FUN_141b112d0(void* self, uint32_t auiCount, uint32_t auiItemSize);
extern "C" bool FUN_141b11360(void*, uint32_t, uint32_t, uint32_t, uint32_t, uint32_t);

class EquipCountedObject
{
public:
    virtual ~EquipCountedObject();

    long lRefCount;
};

class EquipInstanceObject
{
public:
    virtual void Unused00();
    virtual void DeleteThis();

    long lRefCount;
};

class EquipOwningPointer
{
public:
    void DecRefCount()
    {
        EquipCountedObject* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (lNewCount == 0)
                delete pObject;
        }
    }

    EquipCountedObject* m_pObject;
};

class EquipInstancePointer
{
public:
    void DecRefCount()
    {
        EquipInstanceObject* pObject = m_pObject;
        if (pObject != NULL)
        {
            long lNewCount = _InterlockedDecrement(&pObject->lRefCount);
            if (!lNewCount)
                pObject->DeleteThis();
        }
    }

    EquipInstanceObject* m_pObject;
};

class EquippedItem
{
public:
    void Destroy()
    {
        pInstance.DecRefCount();
        pOwner.DecRefCount();
    }

    uint32_t uiUnk00;
    uint32_t uiUnk04;
    EquipOwningPointer pOwner;
    uint32_t uiUnk10;
    uint32_t uiUnk14;
    uint32_t uiUnk18;
    uint32_t uiUnk1C;
    EquipInstancePointer pInstance;
};

class EquippedArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
    bool FUN_140caa9a0(uint32_t aiNewSize);

    __forceinline void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        EquippedItem* pItem = static_cast<EquippedItem*>(data) + aiStartIndex;
        if (aiCount == 0)
            return;
        size_t uiLeft = aiCount;
        do
        {
            pItem->Destroy();
            ++pItem;
        } while (--uiLeft);
    }
};

bool EquippedArray::FUN_140caa9a0(uint32_t aiNewSize)
{
    bool bResult = true;

    if (aiNewSize == 0)
    {
        if (data != NULL)
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (!capacity)
                bResult = FUN_141b112d0(this, aiNewSize, sizeof(EquippedItem));
            else
                bResult = FUN_141b11360(this, aiNewSize, size, 0, 0, sizeof(EquippedItem));

            if (bResult)
                FUN_140caa040(this, size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            FUN_1404ddd70(this, aiNewSize, size - aiNewSize);
        }
        else
        {
            FUN_140caa040(this, size, aiNewSize - size);
        }
    }

    if (bResult)
        size = aiNewSize;
    return bResult;
}
}   // namespace f4m_140caa9a0

// @f4 0x140caaaf0
namespace f4m_140caaaf0 {
namespace ActorUtils {
class ArmorRatingVisitorBase {
public:
    virtual bool FUN_140caaaf0() const;
};

bool ArmorRatingVisitorBase::FUN_140caaaf0() const
{
    return true;
}
}
}   // namespace f4m_140caaaf0

// @f4 0x140caab00
namespace f4m_140caab00 {
// Stand-in for the paired owner record (Q5 flagged until include/ has the class).
struct Owner_140caab00 {
    void* unk00;       // +0x00
    void* unk08;       // +0x08
    uint32_t f10;      // +0x10
};

void* FUN_140caab00(Owner_140caab00* self, void** dst)
{
    if (self->f10 == 0) {
        *dst = 0;
        return dst;
    }
    *dst = self->unk00;
    return dst;
}
}   // namespace f4m_140caab00

// @f4 0x140caab20
namespace f4m_140caab20 {
struct SourceStruct
{
    uint8_t unk00[24];
};

extern "C" uint64_t* FUN_140caab20(SourceStruct* self, uint64_t* dest)
{
    SourceStruct* pSelf = self;
    uint32_t* pUnk18 = (uint32_t*)((uint8_t*)pSelf + 0x18);

    if (*pUnk18 == 0)
    {
        *dest = 0;
    }
    else
    {
        uint64_t* pUnk08 = (uint64_t*)((uint8_t*)pSelf + 0x8);
        uint64_t val = *pUnk08;
        *dest = val;
    }
    return dest;
}
}   // namespace f4m_140caab20

// @f4 0x140caab40
namespace f4m_140caab40 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* FUN_140caab40(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_140caab40

// @f4 0x140caab70
namespace f4m_140caab70 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint64_t* FUN_140caab70(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk18;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t base = self->unk08;
        uint64_t multiplier = static_cast<uint64_t>(count) * 5;
        *dest = base + (multiplier << 3);
    }

    return dest;
}
}   // namespace f4m_140caab70

// @f4 0x140caad50
namespace f4m_140caad50 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (slot 0 of BSTEventSink<BSCoreMessage::Event>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSTEventSink<BSCoreMessage::Event>* object, unsigned int flags)
{
    object->BSTEventSink<BSCoreMessage::Event>::~BSTEventSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140caad50

// @f4 0x140caada0
namespace f4m_140caada0 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

namespace BSCoreMessage {
    struct Event;
}

template <class TEvent> class BSTEventSink;

// src: RTTI (.?AV?$BSTEventSink@UEvent@BSCoreMessage@@@@)
template <>
class BSTEventSink<BSCoreMessage::Event> {
public:
    virtual ~BSTEventSink() {}
};

// src: RTTI (.?AVGameWarningsSink@BGSGameWarningsHandler@@)
namespace BGSGameWarningsHandler {
    class GameWarningsSink : public BSTEventSink<BSCoreMessage::Event> {
    public:
        virtual ~GameWarningsSink() {}
    };
}

// src: RTTI (slot 0 of BGSGameWarningsHandler::GameWarningsSink's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BGSGameWarningsHandler::GameWarningsSink* object, unsigned int flags)
{
    object->BGSGameWarningsHandler::GameWarningsSink::~GameWarningsSink();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140caada0

// @f4 0x140caae00
namespace f4m_140caae00 {
void FUN_140caaba0(uint32_t, char*, const char*);
extern uint8_t DAT_14378f248;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_140caae00(char* arg0, char* arg1)
{
    uint8_t value1 = DAT_14378f248;
    if (value1 == 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg1);
        if (value2 != 0) {
            if (value2 == 8) {
                char* value3 = *reinterpret_cast<char**>((arg1 + 0x8));
                FUN_140caaba0(4, value3, "ERROR");
            }
            return 0;
        }
        char* value6 = *reinterpret_cast<char**>((arg1 + 0x8));
        FUN_140caaba0(4, value6, "ASSERT");
    }
    return 0;
}
}   // namespace f4m_140caae00

// @f4 0x140caaed0
namespace f4m_140caaed0 {
extern unsigned char* DAT_1458cd0a0;
void FUN_14000eea0(void* apList, void* apObject, unsigned int auiValue);

bool FUN_140caaed0(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_14000eea0(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140caaed0

// @f4 0x140caaf20
namespace f4m_140caaf20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140caaf20(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140caaf20

// @f4 0x140caaf70
namespace f4m_140caaf70 {
extern void FUN_141b10fd0(BSTArrayHeapAllocator *);
extern void FUN_141b10d00(BSTArrayBase *);
struct EditArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  EditArray() {
    FUN_141b10fd0(&storage);
    FUN_141b10d00(&count);
  }
};
struct EditEventLock {
  volatile BSSpinLock lock;
  EditEventLock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
struct EditEventSource {
  EditEventLock lock;
  EditArray sinks, pendingRegistrations, pendingRemovals;
  bool notifying;
  EditEventSource() : notifying(false) {}
};
struct EditMap {
  unsigned long long storageState;
  unsigned state, capacity, freeCount, lastFree;
  const char *sentinel;
  void *allocator;
  void *entries;
  EditMap(const char *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct AppearanceGroup {
  unsigned kind, index, flags, selected;
  float parameters[6];
  BSTArrayHeapAllocator optionStorage;
  BSTArrayBase optionCount;
  struct {
    unsigned long long storageState;
    unsigned state, capacity, freeCount, lastFree;
    const char *sentinel;
    void *allocator;
    void *entries;
  } lookup;
  void FUN_140cb6ab0();
  AppearanceGroup() { FUN_140cb6ab0(); }
};
struct TESNPC;
extern TESNPC *FUN_140119e10(unsigned type);
extern void FUN_140153f00(TESNPC *);
extern const char DAT_143788d60, DAT_1436cdad4, DAT_14377c8b4, DAT_143788d64,
    DAT_143788d68;
extern const char DAT_14377e3f4, DAT_143788d6c, DAT_143788d70, DAT_143788d74;

// src: reasoned from the two appearance-editing sessions allocated by
// LooksMenu.
struct AppearanceEditor : EditEventSource {
  void *actor;
  TESNPC *source;
  TESNPC *preview;
  TESNPC *previous;
  EditArray parts;
  void *currentPart;
  EditArray categories[10];
  EditMap features, presets, colors, shapes, textures, tints, details;
  EditArray choices;
  EditMap choicesById;
  EditArray selectedParts, selectedColors;
  void *currentSelection;
  EditArray changes, pendingChanges;
  int activeIndex;
  AppearanceGroup firstGroup, secondGroup, thirdGroup;
  EditMap edits;
  void *currentEdit;
  bool dirty, editable;
  void *undo;
  void *redo;
  void *editing;
  void *saved;
  void *pending;
  AppearanceEditor(void *actor, bool editable);
};
AppearanceEditor::AppearanceEditor(void *target, bool edit)
    : actor(target), source(0), preview(0), previous(0),
      features(&DAT_143788d60), presets(&DAT_1436cdad4), colors(&DAT_14377c8b4),
      shapes(&DAT_143788d64), textures(&DAT_143788d68), tints(&DAT_14377e3f4),
      details(&DAT_143788d6c), choicesById(&DAT_143788d70), currentSelection(0),
      activeIndex(-1), edits(&DAT_143788d74), currentEdit(0), dirty(false),
      editable(edit), undo(0), redo(0), editing(0), saved(0), pending(0) {
  preview = FUN_140119e10(45);
  FUN_140153f00(preview);
}
}   // namespace f4m_140caaf70
