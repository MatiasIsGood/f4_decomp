// src/f4staging/f4blk_141040000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14104c030
namespace f4m_14104c030 {
// src: PC_PDB_2019 0x14104c030

class CombatInventoryItem;

// A key/value pair kept in order by the key.
template <class Key, class Value>
struct BSTTuple
{
    Key first;
    Value second;
};

int CompareSortedItems(const BSTTuple<float, CombatInventoryItem*>& arLeft,
                       const BSTTuple<float, CombatInventoryItem*>& arRight);

// BSTArray.h does not declare this one yet.
extern "C" bool FUN_141b10e10(BSTArrayBase* apBase, const BSTArrayBase::IAllocatorFunctor& arFunctor,
                              void* apData, unsigned int auiCapacity, unsigned int auiIndex,
                              unsigned int auiItemSize);

class CombatInventoryItem
{
public:
    uint8_t unk000[0x38];
};

class CombatSortedInventoryItemArray
{
public:
    void InsertItem(CombatInventoryItem* apItem, unsigned int auiIndex, float afScore);

private:
    typedef BSTTuple<float, CombatInventoryItem*> Entry;

    Entry& At(unsigned int auiIndex) { return static_cast<Entry*>(allocator.data)[auiIndex]; }

    BSScrapArrayAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x18
};

// Keeps the array ordered by item score; auiIndex nudges the score so items that
// compare equal stay in the order they were added.
void CombatSortedInventoryItemArray::InsertItem(CombatInventoryItem* apItem, unsigned int auiIndex, float afScore)
{
    Entry item;
    item.first = afScore - auiIndex * 0.0001f;
    item.second = apItem;

    int index = -1;
    int low = 0;
    if (base.size == 0)
    {
        index = low;
    }
    else
    {
        int high = static_cast<int>(base.size) - 1;
        while (low <= high)
        {
            if (index != -1)
                break;

            int mid = low + ((high - low) >> 1);
            int result = CompareSortedItems(item, At(mid));
            if (result > 0)
                low = mid + 1;
            else if (result < 0)
                high = mid - 1;
            else
                index = mid;
        }
        if (index == -1)
            index = low;
        if (index == -1)
            return;
    }

    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    if (!FUN_141b10e10(&base, functor, allocator.data, allocator.capacity, static_cast<unsigned int>(index),
                       sizeof(Entry)))
        return;

    Entry* pSlot = &At(index);
    if (pSlot != 0)
    {
        pSlot->first = item.first;
        pSlot->second = item.second;
    }
}
}   // namespace f4m_14104c030

// @f4 0x14104c140
namespace f4m_14104c140 {
// src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacityAndFlags & 0x80000000) ? static_cast<void*>(local) : heap; }
    uint32_t GetCapacity() const { return capacityAndFlags & 0x7fffffff; }

    uint32_t capacityAndFlags;
    uint32_t unk04;
    union {
        void* heap;
        uint8_t local[N];
    };
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

struct LargeSmallArray {
    void FUN_14104c140(uint32_t count);

    BSTSmallArrayHeapAllocator<0x800> allocator;
    BSTArrayBase base;
};

// Resizes the array to count 16-byte items.
void LargeSmallArray::FUN_14104c140(uint32_t count) {
    FUN_141b10e10(&base, BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x800> >(&allocator), allocator.GetData(), allocator.GetCapacity(), count, 0x10);
}
}   // namespace f4m_14104c140

// @f4 0x14104c190
namespace f4m_14104c190 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14104c190(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_14104c190

// @f4 0x14104c1d0
namespace f4m_14104c1d0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14104c1d0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_14104c1d0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace f4m_14104c1d0

// @f4 0x14104c210
namespace f4m_14104c210 {
// One key of the table: two 64-bit halves.
// src: reasoned name
struct Entry {
    uint64_t first;   // +0x00
    uint64_t second;  // +0x08
};

// The table: entry storage at +0x118 and the count at +0x128.
// src: reasoned name
struct LookupTable {
    char pad0[0x118];
    Entry* entries;  // +0x118
    char pad120[0x128 - 0x120];
    uint32_t count;  // +0x128
};

// Reports whether the key is present.
// src: reasoned name
bool HasEntry(LookupTable* self, const Entry* key)
{
    int32_t found = -1;
    for (uint32_t i = 0; i < self->count && found == -1; ++i) {
        if (key->first == self->entries[i].first && key->second == self->entries[i].second)
            found = static_cast<int32_t>(i);
    }
    return found != -1;
}
}   // namespace f4m_14104c210

// @f4 0x14104c280
namespace f4m_14104c280 {
struct NiPointerCombatInventoryItem;  // NiPointer<CombatInventoryItem>

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerCombatInventoryItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<CombatInventoryItem>) */);
}
}   // namespace f4m_14104c280

// @f4 0x14104c2b0
namespace f4m_14104c2b0 {
struct BGSObjectInstance;  // BGSObjectInstance

// BSTArray<BGSObjectInstance, BSTArrayHeapAllocator>
struct BGSObjectInstanceArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BGSObjectInstanceArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BGSObjectInstance) */);
}
}   // namespace f4m_14104c2b0

// @f4 0x14104c2e0
namespace f4m_14104c2e0 {
struct CombatEquippedItem;  // CombatEquippedItem

// BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
struct CombatEquippedItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatEquippedItemArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(CombatEquippedItem) */);
}
}   // namespace f4m_14104c2e0

// @f4 0x14104c310
namespace f4m_14104c310 {
// Does nothing (an empty override or callback).
void FUN_14104c310()
{
}
}   // namespace f4m_14104c310

// @f4 0x14104c320
namespace f4m_14104c320 {
// Does nothing (an empty override or callback).
void FUN_14104c320()
{
}
}   // namespace f4m_14104c320

// @f4 0x14104c330
namespace f4m_14104c330 {
__int64 FUN_14104c330(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14104c330

// @f4 0x14104c340
namespace f4m_14104c340 {
unsigned int FUN_14104c340(const unsigned int* value)
{
    return *value & 0x7fffffff;
}
}   // namespace f4m_14104c340

// @f4 0x14104c350
namespace f4m_14104c350 {
// A tagged 16-byte header: bit 31 of the tag selects inline storage at offset 8,
// otherwise offset 8 holds a pointer to the storage.
struct TaggedStorage {
    uint32_t tag;
    uint32_t reserved;
    void* storage;
};

void* FUN_14104c350(TaggedStorage* obj) {
    return (obj->tag & 0x80000000u) ? (void*)&obj->storage : obj->storage;
}
}   // namespace f4m_14104c350

// @f4 0x14104c370
namespace f4m_14104c370 {
struct TaggedPointer
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    void* value;
};

void* FUN_14104c370(TaggedPointer* object)
{
    if ((object->flags & 0x80000000u) != 0)
        return &object->value;
    return object->value;
}
}   // namespace f4m_14104c370

// @f4 0x14104c390
namespace f4m_14104c390 {
struct UnkObject_14104c390 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
};

// Low nibble of the flags word at 0x24.
uint32_t FUN_14104c390(UnkObject_14104c390* obj)
{
    return obj->unk24 & 0xf;
}
}   // namespace f4m_14104c390

// @f4 0x14104c3a0
namespace f4m_14104c3a0 {
__int64 FUN_14104c3a0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14104c3a0

// @f4 0x14104c3b0
namespace f4m_14104c3b0 {
// FUN_14104c3b0: returns address 0x5d8 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_14104c3b0(void* self) { return (char*)self + 0x5d8; }
}   // namespace f4m_14104c3b0

// @f4 0x14104c3c0
namespace f4m_14104c3c0 {
struct Object;

struct Object
{
	char pad00[0x8];
	float f8;
};

extern float DAT_145ac7a08;

float FUN_14104c3c0(Object* apThis)
{

	return DAT_145ac7a08 - apThis->f8;
}
}   // namespace f4m_14104c3c0

// @f4 0x14104c3d0
namespace f4m_14104c3d0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    unsigned char pad18;
    unsigned char pad19;
    unsigned char pad1a;
    unsigned char pad1b;
    float unk1c;
};

float FUN_14104c3d0(C* self)
{
    return self->unk1c;
}
}   // namespace f4m_14104c3d0

// @f4 0x14104c3e0
namespace f4m_14104c3e0 {
struct Self14104c3e0 {
    void* f000; void* f008; void* f010; void* f018;
    float value;
};

// src: reasoned - float accessor at offset 0x20
float FUN_14104c3e0(Self14104c3e0* self)
{
    return self->value;
}
}   // namespace f4m_14104c3e0

// @f4 0x14104c3f0
namespace f4m_14104c3f0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float FUN_14104c3f0(C* self)
{
    return self->unk18;
}
}   // namespace f4m_14104c3f0

// @f4 0x14104c400
namespace f4m_14104c400 {
// src: REASONED tests whether any selected bits of the field are set.
bool WordAt1E8HasMaskBits(const uint16_t* fields, uint16_t mask) {
    return (fields[244] & mask) != 0;
}
}   // namespace f4m_14104c400

// @f4 0x14104c410
namespace f4m_14104c410 {
extern "C" void FUN_1402f7bf0(void* out, void* src);

struct RefCounted_14104c410 {
    void* vtable;
    volatile long refCount;
};

struct Handle_14104c410 {
    void* ptr;
    RefCounted_14104c410* ref;
};

extern "C" uint64_t FUN_14104c410(void* self)
{
    Handle_14104c410 handle;
    FUN_1402f7bf0(&handle, reinterpret_cast<uint8_t*>(self) + 0x10);

    RefCounted_14104c410* ref = handle.ref;
    uint64_t result = static_cast<uint64_t>(*reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(handle.ptr) + 0x14)) << 32;
    result ^= reinterpret_cast<uint64_t>(ref);

    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vtable = reinterpret_cast<void**>(ref->vtable);
            typedef void (*ReleaseFunc)(RefCounted_14104c410*, int);
            ReleaseFunc func = reinterpret_cast<ReleaseFunc>(vtable[0]);
            func(ref, 1);
        }
    }

    return result;
}
}   // namespace f4m_14104c410

// @f4 0x14104c630
namespace f4m_14104c630 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10740(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_14104c630
{
    unsigned int key[4];
    void* value[1];
    Entry_FUN_14104c630* next;
};

struct Table_FUN_14104c630
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14104c630* entries;
};

void FUN_14104cee0(Table_FUN_14104c630* table, Entry_FUN_14104c630* entries, unsigned int hash, Entry_FUN_14104c630* source);

void FUN_14104c630(Table_FUN_14104c630* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14104c630* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14104c630* entries = (Entry_FUN_14104c630*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14104c630), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14104c630* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10740(&hash, e->key, sizeof(e->key), 0);
                FUN_14104cee0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14104c630

// @f4 0x14104c750
namespace f4m_14104c750 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10740(unsigned int* hash, const void* data, unsigned int size, unsigned int seed);

struct Entry_FUN_14104c750
{
    unsigned int key[4];
    Entry_FUN_14104c750* next;
};

struct Table_FUN_14104c750
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_14104c750* entries;
};

void FUN_14104d080(Table_FUN_14104c750* table, Entry_FUN_14104c750* entries, unsigned int hash, Entry_FUN_14104c750* source);

void FUN_14104c750(Table_FUN_14104c750* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_14104c750* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_14104c750* entries = (Entry_FUN_14104c750*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_14104c750), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_14104c750* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10740(&hash, e->key, sizeof(e->key), 0);
                FUN_14104d080(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_14104c750

// @f4 0x14104c890
namespace f4m_14104c890 {
// The base of reference-counted engine objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class CombatInventoryItem : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: modding community (Buffout 4 PDB)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>
struct NiPointerCombatInventoryItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Remove(uint32_t index, uint32_t count);  // BSTArray::Remove  // src: modding community (Buffout 4 PDB)
};

// src: PC_PDB_2019 0x14104c890
// Removes count items from index: releases them and closes the gap (removing them all just empties the array).
void NiPointerCombatInventoryItemArray::Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        if (data) {
            NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data;
            uint32_t total = size;
            for (uint32_t i = 0; i < total; i++) {
                items[i].~NiPointer<CombatInventoryItem>();
            }
            size = 0;
        }
    } else {
        NiPointer<CombatInventoryItem>* items = (NiPointer<CombatInventoryItem>*)data + index;
        for (uint32_t i = 0; i < count; i++) {
            items[i].~NiPointer<CombatInventoryItem>();
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(NiPointer<CombatInventoryItem>));
        size -= count;
    }
}
}   // namespace f4m_14104c890

// @f4 0x14104c970
namespace f4m_14104c970 {
struct Ref_141352db0 {
    virtual void Destroy(uint32_t flags);
    long refCount;
};

struct Item_141352db0 {
    uint64_t unk00;
    Ref_141352db0* ptr;
};

struct Arr_141352db0 {
    Item_141352db0* data;
    uint32_t capacity;
    uint32_t unk0C;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x141352db0
void FUN_14104c970(Arr_141352db0* arr, uint32_t index, uint32_t count) {
    uint32_t size = arr->base.size;
    if (count == size) {
        Item_141352db0* it = arr->data;
        if (it) {
            if (size) {
                Ref_141352db0** pIt = &it->ptr;
                size_t i = size;
                do {
                    Ref_141352db0* p = *pIt;
                    if (p && _InterlockedDecrement(&p->refCount) == 0) {
                        p->Destroy(1);
                    }
                    pIt += 2;
                    --i;
                } while (i);
            }
            arr->base.size = 0;
        }
        return;
    }
    Item_141352db0* it = arr->data + index;
    if (count) {
        size_t i = count;
        do {
            Ref_141352db0* p = it->ptr;
            if (p && _InterlockedDecrement(&p->refCount) == 0) {
                p->Destroy(1);
            }
            ++it;
            --i;
        } while (i);
    }
    uint32_t moveCount = arr->base.size - index - count;
    arr->base.MoveItems(arr->data, index, index + count, moveCount, sizeof(Item_141352db0));
    arr->base.size -= count;
}
}   // namespace f4m_14104c970

// @f4 0x14104ca60
namespace f4m_14104ca60 {
extern "C" long _InterlockedDecrement(long volatile* value);

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount() {
        const unsigned newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0)
            DeleteThis();
    }

private:
    long refCount;
};

template <class T> class NiPointer {
public:
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }

private:
    T* ptr;
};

class CombatInventoryItem : public NiRefObject {};
class CombatEquippedItem {
    NiPointer<CombatInventoryItem> item;
    unsigned char state[8];
};
template <class T, class Allocator> class BSTArray;
template <> class BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>
    : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Remove(unsigned int aiIndex, unsigned int aiHowMany);
};

// src: PC_PDB_2019 0x14104ca60
void BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>::Remove(unsigned int aiIndex, unsigned int aiHowMany)
{
    typedef CombatEquippedItem Item;
    if (aiHowMany == size) {
        Item* item = static_cast<Item*>(data);
        if (item) {
            const unsigned total = size;
            for (unsigned i = 0; i < total; ++i)
                item[i].~Item();
            size = 0;
        }
    } else {
        Item* item = static_cast<Item*>(data) + aiIndex;
        if (aiHowMany) {
            size_t count = aiHowMany;
            do {
                item->~Item();
                ++item;
            } while (--count);
        }
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(Item));
        size -= aiHowMany;
    }
}
}   // namespace f4m_14104ca60

// @f4 0x14104cb50
namespace f4m_14104cb50 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_141047090(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_14104cb50(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_141047090(table, entries, count, key, &removed);
}
}   // namespace f4m_14104cb50

// @f4 0x14104cb70
namespace f4m_14104cb70 {
class CombatInventoryItem;

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    T* object;
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14104cb70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<NiPointer<CombatInventoryItem> > BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<NiPointer<CombatInventoryItem> >);
}   // namespace f4m_14104cb70

// @f4 0x14104cbe0
namespace f4m_14104cbe0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_14104cbe0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_14104c970(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_14104cbe0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_14104c970(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14104cbe0

// @f4 0x14104cc50
namespace f4m_14104cc50 {
void FUN_141b10740(unsigned long long* id, const unsigned int* key, int flags, int mode);
void FUN_141047090(void* self, void* list, unsigned int id, const unsigned int* key, unsigned int* entry);

struct Inner_14104cc50 {
    char unk00[0x20];                     
    void* list;                           
};

struct Outer_14104cc50 {
    char unk00[8];                        
    Inner_14104cc50 unk08;                
};

void FUN_14104cc50(Outer_14104cc50* container, const unsigned int* key)
{
    Inner_14104cc50* inner = &container->unk08;
    unsigned int entry;
    unsigned long long id;
    FUN_141b10740(&id, key, 16, 0);
    FUN_141047090(inner, inner->list, (unsigned int)id, key, &entry);
}
}   // namespace f4m_14104cc50

// @f4 0x14104cca0
namespace f4m_14104cca0 {
class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    virtual void DeleteThis();

    volatile long refCount;
};

struct SmartPtr_14104cca0 {
    ~SmartPtr_14104cca0()
    {
        BSIntrusiveRefCounted* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0) {
            object->DeleteThis();
        }
    }

    BSIntrusiveRefCounted* ptr;
};

struct Iterator {
    Iterator(SmartPtr_14104cca0* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    SmartPtr_14104cca0* ptr;
};

struct SmartPtrArray {
    Iterator FUN_14104cca0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    SmartPtr_14104cca0* Data() { return static_cast<SmartPtr_14104cca0*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator SmartPtrArray::FUN_14104cca0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    Data()[index].~SmartPtr_14104cca0();
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(SmartPtr_14104cca0));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14104cca0

// @f4 0x14104cd60
namespace f4m_14104cd60 {
// Reference-counted object: the count at +8, deletion through the second virtual; DecRefCount returns the new count.
class NiRefObject
{
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	volatile long m_refCount;  // 08
};

template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A BSTArray of counted pointers.
struct PointerArray_14104cd60 : public BSTArrayHeapAllocator, public BSTArrayBase
{
	void FUN_14104cd60(uint32_t a_index, uint32_t a_count);
};

// Removes a_count elements from a_index: releases them, then moves the last elements of the array into the gap.
void PointerArray_14104cd60::FUN_14104cd60(uint32_t a_index, uint32_t a_count)
{
	uint32_t tail = size - a_index - a_count;
	uint32_t moveCount = tail < a_count ? tail : a_count;
	NiPointer<NiRefObject>* items = static_cast<NiPointer<NiRefObject>*>(data) + a_index;
	for (uint32_t i = 0; i < a_count; ++i)
		items[i].Release();
	MoveItems(data, a_index, size - moveCount, moveCount, sizeof(NiPointer<NiRefObject>));
	size -= a_count;
}
}   // namespace f4m_14104cd60

// @f4 0x14104ce00
namespace f4m_14104ce00 {
struct CacheKey
{
    uint64_t id;
    const void* resource;
};

struct CacheEntry;
struct CacheAllocator;

struct ResourceCache
{
    uint32_t capacityLimit;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    CacheEntry* chainEnd;
    CacheAllocator* allocator;
    CacheEntry* entries;

    bool FUN_14104ce00(const CacheKey& key);
};

void FUN_141b10740(uint32_t* hash, const void* data, uint32_t length, uint32_t seed);
bool FUN_141047090(ResourceCache* cache, CacheEntry* entries, uint32_t hash,
                   const CacheKey& key, bool* removed);

bool ResourceCache::FUN_14104ce00(const CacheKey& key)
{
    uint32_t hash;
    FUN_141b10740(&hash, &key, sizeof(key), 0);
    bool removed;
    return FUN_141047090(this, entries, hash, key, &removed);
}
}   // namespace f4m_14104ce00

// @f4 0x14104ce90
namespace f4m_14104ce90 {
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
    void FUN_14104ce90(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14104ce90(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_14104ce90

// @f4 0x14104cee0
namespace f4m_14104cee0 {
struct HashEntry
{
    uint32_t key;
    uint32_t field_04;
    uint64_t field_08;
    uint64_t field_10;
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

extern void FUN_141b10740(uint32_t* result, const HashEntry* key, uint32_t size, uint32_t seed);

// Inserts an entry into a chained scatter table that uses a free-slot cursor.
bool FUN_14104cee0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    if (entries) {
        uint32_t mask = table->capacity - 1;
        HashEntry* bucket = &entries[size_t(hash) & mask];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
            return true;
        }
        HashEntry* freeEntry = 0;
        uint32_t count = table->freeCount;
        if (count) {
            do {
                table->freeCursor = (table->freeCursor - 1) & mask;
                HashEntry* candidate = &entries[table->freeCursor];
                if (!candidate->next)
                    freeEntry = candidate;
            } while (!freeEntry);
            table->freeCount = count - 1;
        }
        uint32_t residentHash;
        FUN_141b10740(&residentHash, bucket, 0x10, 0);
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
        return true;
    }
    return false;
}
}   // namespace f4m_14104cee0
