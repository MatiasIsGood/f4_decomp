// src/f4staging/f4blk_1405a0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x1405ac030
namespace f4m_1405ac030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1405ac030(ManagedObject* const& object)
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
}   // namespace f4m_1405ac030

// @f4 0x1405ac0b0
namespace f4m_1405ac0b0 {
extern void* DAT_1438ccfd8;
extern void FUN_140004050(void* context, void* entry);

bool FUN_1405ac0b0(void*, void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1405ac0b0

// @f4 0x1405ac0d0
namespace f4m_1405ac0d0 {
extern void* DAT_1438ccfd8;

void FUN_140004050(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool FUN_1405ac0d0(void* const& item)
{
    FUN_140004050(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1405ac0d0

// @f4 0x1405ac100
namespace f4m_1405ac100 {
class ScrapHeap;

struct BSScrapArrayOfPointers_1405ac100 {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void** Items() { return static_cast<void**>(allocator.data); }

    uint32_t Find(void* const& item)
    {
        uint32_t index = 0xFFFFFFFF;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && index == 0xFFFFFFFF; ++i) {
            if (Items()[i] == item) {
                index = i;
            }
        }
        return index;
    }

    uint32_t Push(void* const& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(void*));
        if (index != 0xFFFFFFFF) {
            new (&Items()[index]) void*(item);
        }
        return index;
    }

    uint32_t AddUnique(void* const& item);
};

// Returns the index of the item, appending it when the array does not hold it yet.
uint32_t BSScrapArrayOfPointers_1405ac100::AddUnique(void* const& item)
{
    uint32_t index = Find(item);
    if (index == 0xFFFFFFFF) {
        index = Push(item);
    }
    return index;
}
}   // namespace f4m_1405ac100

// @f4 0x1405ac1b0
namespace f4m_1405ac1b0 {
struct ScrapArray_1405ac1b0 : public BSScrapArrayAllocator
{
    BSTArrayBase base;          // 0x18

    void FUN_1405ac1b0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);

void ScrapArray_1405ac1b0::FUN_1405ac1b0(uint32_t count)
{
    uint32_t cap = capacity;
    uint32_t needed = base.size + count;
    if (needed > cap)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        FUN_141b10f40(&base, functor, cap, needed, 8);
    }
}
}   // namespace f4m_1405ac1b0

// @f4 0x1405ac1f0
namespace f4m_1405ac1f0 {
// FUN_1405ac1f0: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void FUN_1405ac1f0(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::FUN_1405ac1f0(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_1405ac1f0

// @f4 0x1405ac3d0
namespace f4m_1405ac3d0 {
extern "C" bool FUN_1405a8de0(void* item, uint32_t flag);

struct Array_1405ac3d0 : public BSTArrayHeapAllocator, public BSTArrayBase {
    void** Data() const { return static_cast<void**>(data); }

    void** RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(void*));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void** RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(void*));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_1405ac3d0 {
    void** ptr;
    EndIter_1405ac3d0(const Array_1405ac3d0* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_1405ac3d0() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x1405ac3d0
void Array_1405ac3d0::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    void** it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_1405ac3d0(this).ptr && result == 1) {
        bool removeItem = (*it && FUN_1405a8de0(*it, 0));
        if (removeItem) {
            uint32_t idx = static_cast<uint32_t>(it - Data());
            if (fastRemove) {
                it = RemoveFastAt(idx);
            } else {
                it = RemoveOrderedAt(idx);
            }
        } else {
            ++it;
        }
    }
}
}   // namespace f4m_1405ac3d0

// @f4 0x1405ac590
namespace f4m_1405ac590 {
int32_t FUN_1405ac590(const void* self, const uint64_t* val, uint32_t startIdx) {
    const uint32_t size = *reinterpret_cast<const uint32_t*>(
        static_cast<const uint8_t*>(self) + 0x18);
    int32_t idx = -1;
    for (uint32_t i = startIdx; i < size && idx == -1; ++i) {
        const uint64_t* data = *reinterpret_cast<uint64_t* const*>(
            static_cast<const uint8_t*>(self) + 8);
        if (data[i] == *val) {
            idx = static_cast<int32_t>(i);
        }
    }
    return idx;
}
}   // namespace f4m_1405ac590

// @f4 0x1405ac5e0
namespace f4m_1405ac5e0 {
struct LookupKey {
    const void* object;
};

struct PointerArray {
    void* vtbl;
    const void** items;
    signed char pad10[8];
    uint32_t size;
};

int FUN_1405ac5e0(PointerArray* array, LookupKey* key)
{
    int found = -1;
    for (unsigned int index = 0; index < array->size; ++index)
    {
        if (found != -1)
            break;
        const void** slot = array->items + index;
        if (*slot == key->object)
            found = index;
    }
    return found;
}
}   // namespace f4m_1405ac5e0

// @f4 0x1405ac630
namespace f4m_1405ac630 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_1405ac630(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_1405ac630

// @f4 0x1405ac680
namespace f4m_1405ac680 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t FUN_1405ac680();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_1405ac680()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_1405ac680

// @f4 0x1405ac6e0
namespace f4m_1405ac6e0 {
struct Node_1405ac6e0;

struct Children_1405ac6e0
{
    char pad00[8];
    Node_1405ac6e0** data;  // 0x08
    char pad10[4];
    uint32_t size;          // 0x14
};

struct Node_1405ac6e0
{
    char pad00[0x30];
    Children_1405ac6e0* children;  // 0x30

    void FUN_1405ac6e0(void* arg);
};

int FUN_1405abd10(void* arg, Node_1405ac6e0* node);

void Node_1405ac6e0::FUN_1405ac6e0(void* arg)
{
    if (FUN_1405abd10(arg, this) == 1 && children)
    {
        uint32_t i = 0;
        bool done = false;
        while (!done)
        {
            if (i >= children->size)
                done = true;
            else
            {
                Node_1405ac6e0* child = children->data[i];
                if (child)
                    child->FUN_1405ac6e0(arg);
                ++i;
            }
        }
    }
}
}   // namespace f4m_1405ac6e0

// @f4 0x1405ac750
namespace f4m_1405ac750 {
struct Node_1405ac6e0;

struct Children_1405ac6e0
{
    char pad00[8];
    Node_1405ac6e0** data;  // 0x08
    char pad10[4];
    uint32_t size;          // 0x14
};

struct Node_1405ac6e0
{
    char pad00[0x30];
    Children_1405ac6e0* children;  // 0x30

    void FUN_1405ac750(void* arg);
};

int FUN_1405ad5a0(void* arg, Node_1405ac6e0* node);

void Node_1405ac6e0::FUN_1405ac750(void* arg)
{
    if (FUN_1405ad5a0(arg, this) == 1 && children)
    {
        uint32_t i = 0;
        bool done = false;
        while (!done)
        {
            if (i >= children->size)
                done = true;
            else
            {
                Node_1405ac6e0* child = children->data[i];
                if (child)
                    child->FUN_1405ac750(arg);
                ++i;
            }
        }
    }
}
}   // namespace f4m_1405ac750

// @f4 0x1405ac7c0
namespace f4m_1405ac7c0 {
// addr: 0x1405ac7c0
// src: public symbol name, PC_PDB_2019 0x1405ac7c0

struct TESConditionItem_1405ac7c0
{
    TESConditionItem_1405ac7c0* pNext;   // 0x00
    uint8_t pad08[0x28];                // 0x08
    uint8_t cFlags;                     // 0x30
};

struct ConditionCheckParams_1405ac7c0
{
    uint8_t pad00[0x64];                // 0x00
    bool bOutDispFailure;               // 0x64
};

bool FUN_1405ad120(const void* apSelf, const TESConditionItem_1405ac7c0& arItem, ConditionCheckParams_1405ac7c0& arParams) throw();
void FUN_14072b170(void* apSelf, ConditionCheckParams_1405ac7c0& arParams) throw();
void FUN_14072b1f0(void* apSelf) throw();

struct ConditionItemIsTrueForActivateObjectCheck_1405ac7c0
{
    const void* pFilter;

    bool operator()(const TESConditionItem_1405ac7c0& arItem, ConditionCheckParams_1405ac7c0& arParams) const throw()
    {
        return FUN_1405ad120(this, arItem, arParams);
    }
};

class TESCondition_1405ac7c0
{
public:
    TESConditionItem_1405ac7c0* pHead;

    struct ScriptScopeData_1405ac7c0
    {
        uint64_t m_data[3];

        ScriptScopeData_1405ac7c0(ConditionCheckParams_1405ac7c0& arParams) throw()
        {
            FUN_14072b170(this, arParams);
        }

        ~ScriptScopeData_1405ac7c0() throw()
        {
            FUN_14072b1f0(this);
        }
    };

    bool FUN_1405ac7c0(ConditionCheckParams_1405ac7c0& aParamData,
        const ConditionItemIsTrueForActivateObjectCheck_1405ac7c0& arIsTrueFunc) const;
};

bool TESCondition_1405ac7c0::FUN_1405ac7c0(ConditionCheckParams_1405ac7c0& aParamData,
    const ConditionItemIsTrueForActivateObjectCheck_1405ac7c0& arIsTrueFunc) const
{
    TESConditionItem_1405ac7c0* pItem = pHead;
    bool bResult = true;
    aParamData.bOutDispFailure = false;
    if (pItem)
    {
        ScriptScopeData_1405ac7c0 scopeData(aParamData);
        bool bCurrent = false;
        bool bInOr = false;
        do
        {
            if (!bInOr)
            {
                bCurrent = arIsTrueFunc(*pItem, aParamData);
                if ((pItem->cFlags & 1) != 0)
                {
                    bInOr = true;
                }
                else
                {
                    bResult &= bCurrent;
                }
            }
            else
            {
                if (!bCurrent)
                {
                    bCurrent = arIsTrueFunc(*pItem, aParamData);
                }
                if ((pItem->cFlags & 1) == 0)
                {
                    bInOr = false;
                    bResult &= bCurrent;
                }
            }
        } while ((bInOr | bResult) && (pItem = pItem->pNext) != 0);
        if (bInOr)
        {
            bResult &= bCurrent;
        }
    }
    return bResult;
}
}   // namespace f4m_1405ac7c0

// @f4 0x1405ac880
namespace f4m_1405ac880 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1405ac880(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405ac880

// @f4 0x1405ac920
namespace f4m_1405ac920 {
// A pointer array laid out as the engine's arrays are.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Removes the first entry equal to the given pointer; returns whether one was found.
bool FUN_1405ac920(PointerArray* array, void** target)
{
    uint32_t index = 0xFFFFFFFF;
    for (int i = 0; static_cast<uint32_t>(i) < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *target) {
            index = i;
        }
    }
    if (index != 0xFFFFFFFF) {
        if (array->base.size == 1) {
            if (array->allocator.data) {
                array->base.size = 0;
            }
        } else {
            uint32_t count = array->base.size - index - 1;
            array->base.MoveItems(array->allocator.data, index, index + 1, count, sizeof(void*));
            --array->base.size;
        }
    }
    return index != 0xFFFFFFFF;
}
}   // namespace f4m_1405ac920

// @f4 0x1405ac9d0
namespace f4m_1405ac9d0 {
class IDLE_ANIM_ROOT;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IDLE_ANIM_ROOT*>: a BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>.
class IDLE_ANIM_ROOTPtrScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IDLE_ANIM_ROOTPtrScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IDLE_ANIM_ROOTPtrScrapArray* IDLE_ANIM_ROOTPtrScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(IDLE_ANIM_ROOT*));
    return this;
}
}   // namespace f4m_1405ac9d0

// @f4 0x1405aca40
namespace f4m_1405aca40 {
class IDLE_ANIM_ROOT;
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
class IDLE_ANIM_ROOTPtrScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IDLE_ANIM_ROOTPtrScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IDLE_ANIM_ROOTPtrScrapBSTArray* IDLE_ANIM_ROOTPtrScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    FUN_141b10d00(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10d50(this, functor, count, sizeof(IDLE_ANIM_ROOT*));
    return this;
}
}   // namespace f4m_1405aca40

// @f4 0x1405acab0
namespace f4m_1405acab0 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1405acab0(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1405acab0

// @f4 0x1405acb30
namespace f4m_1405acb30 {
void* FUN_141b3d6c0(uint32_t size);

// src: RTTI
class IDLE_ANIM_ROOT;

// src: RTTI
template <class K, class V>
class NiTMapItem {
};

// The default allocator of map items.  src: RTTI
template <class Item>
class DFALL {
};

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)FUN_141b3d6c0(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// A string-keyed map that ignores case.  src: RTTI
template <class V>
class BSTCaseInsensitiveStringMap : public StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, V> >, const char*, V>, V> {
public:
    BSTCaseInsensitiveStringMap(uint32_t hashSize, bool copy);
    virtual ~BSTCaseInsensitiveStringMap();
};

template <>
BSTCaseInsensitiveStringMap<IDLE_ANIM_ROOT*>::BSTCaseInsensitiveStringMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>, IDLE_ANIM_ROOT*>(hashSize, copy)
{
}
}   // namespace f4m_1405acb30

// @f4 0x1405acbd0
namespace f4m_1405acbd0 {
class IDLE_ANIM_ROOT;
template <class K, class V> class NiTMapItem;
template <class T> class DFALL;
template <class T> class NiTPointerAllocator;

void* FUN_141b3d6c0(unsigned int size);
void* FUN_142936d38(void* destination, int value, unsigned __int64 size);

template <class Allocator, class K, class V>
class NiTMapBase
{
public:
    virtual ~NiTMapBase();

    NiTMapBase(unsigned int hashSize) : hashSize(hashSize)
    {
        count = 0;
        hashTable = static_cast<NiTMapItem<K, V>**>(FUN_141b3d6c0(hashSize * 8));
        FUN_142936d38(hashTable, 0, sizeof(NiTMapItem<K, V>*) * this->hashSize);
    }

    unsigned int hashSize;
    NiTMapItem<K, V>** hashTable;
    unsigned int count;
};

template <class K, class V>
class NiTMap : public NiTMapBase<DFALL<NiTMapItem<K, V> >, K, V>
{
public:
    NiTMap(unsigned int hashSize);
};

// src: RTTI (vtable ??_7?$NiTMap@PEBDPEAVIDLE_ANIM_ROOT@@@@6B@)
template <>
NiTMap<const char*, IDLE_ANIM_ROOT*>::NiTMap(unsigned int hashSize) : NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT*> >, const char*, IDLE_ANIM_ROOT*>(hashSize)
{
}
}   // namespace f4m_1405acbd0

// @f4 0x1405acc30
namespace f4m_1405acc30 {
extern "C" void *FUN_141b3d6c0(unsigned int bytes);
extern "C" char DAT_142cb9378;

struct MapStub
{
    void *vtable;
    unsigned int bucketCount;
    unsigned int pad0c;
    void *buckets;
    unsigned int size;

    // src: RTTI vtable ??_7?$NiTMapBase@V?$NiTPointerAllocator@_K@@PEBVNiObject@@I@@6B@ - stores the table vtable,
    // allocates the bucket array and clears it.
    MapStub *FUN_1405acc30(unsigned int buckets_);
};

MapStub *MapStub::FUN_1405acc30(unsigned int buckets_)
{
    this->bucketCount = buckets_;
    this->vtable = &DAT_142cb9378;
    this->size = 0;

    void *table = FUN_141b3d6c0(buckets_ * 8);
    this->buckets = table;
    memset(table, 0, (size_t)this->bucketCount * 8);

    return this;
}
}   // namespace f4m_1405acc30

// @f4 0x1405acc80
namespace f4m_1405acc80 {
void* FUN_141b3d6c0(uint32_t size);

// src: RTTI
class IDLE_ANIM_ROOT;

// The map's item allocator.  src: RTTI
template <class T0>
class DFALL {
};

// src: RTTI
template <class T0, class T1>
class NiTMapItem;

// A hash map with a fixed bucket count.  src: RTTI; layout: modding community
template <class Allocator, class K, class V>
class NiTMapBase {
public:
    NiTMapBase(uint32_t hashSize) : m_hashSize(hashSize), m_count(0)
    {
        m_buckets = (void**)FUN_141b3d6c0(sizeof(void*) * hashSize);
        memset(m_buckets, 0, sizeof(void*) * m_hashSize);
    }
    virtual ~NiTMapBase();

    uint32_t m_hashSize;
    void** m_buckets;
    uint32_t m_count;
    Allocator m_allocator;
};

// A string-keyed map that can copy its keys.  src: reasoned name
template <class Parent, class V>
class StringMapBase : public Parent {
public:
    StringMapBase(uint32_t hashSize, bool copy) : Parent(hashSize), m_copy(copy) {}
    virtual ~StringMapBase();

    bool m_copy;
};

// src: RTTI
template <class V>
class NiTStringMap;

// src: RTTI
template <>
class NiTStringMap<IDLE_ANIM_ROOT* > : public StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT* > >, const char*, IDLE_ANIM_ROOT* >, IDLE_ANIM_ROOT* > {
public:
    NiTStringMap(uint32_t hashSize, bool copy);
    virtual ~NiTStringMap();
};

NiTStringMap<IDLE_ANIM_ROOT* >::NiTStringMap(uint32_t hashSize, bool copy)
    : StringMapBase<NiTMapBase<DFALL<NiTMapItem<const char*, IDLE_ANIM_ROOT* > >, const char*, IDLE_ANIM_ROOT* >, IDLE_ANIM_ROOT* >(hashSize, copy)
{
}
}   // namespace f4m_1405acc80

// @f4 0x1405accf0
namespace f4m_1405accf0 {
extern "C" void* DAT_142cb9378;
extern "C" void* DAT_142cb93f8;
extern "C" void* FUN_141b3d6c0(uint32_t size);
extern "C" void* FUN_142936d38(void* dest, int value, size_t count);

struct NiTStringTemplateMap_1405accf0 {
    void* vtable;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;
};

extern "C" NiTStringTemplateMap_1405accf0* FUN_1405accf0(NiTStringTemplateMap_1405accf0* self, uint32_t count, uint8_t flag)
{
    self->vtable = &DAT_142cb9378;
    self->unk08 = count;
    self->unk18 = 0;
    void* mem = FUN_141b3d6c0(count * 8);
    self->unk10 = mem;
    FUN_142936d38(mem, 0, static_cast<size_t>(self->unk08) * 8);
    self->vtable = &DAT_142cb93f8;
    self->unk20 = flag;
    return self;
}
}   // namespace f4m_1405accf0

// @f4 0x1405acda0
namespace f4m_1405acda0 {
struct IDLE_ANIM_ROOT;  // IDLE_ANIM_ROOT
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<IDLE_ANIM_ROOT*, BSScrapArrayAllocator>
struct IDLE_ANIM_ROOTPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1405acda0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void IDLE_ANIM_ROOTPtrArrayScrap::FUN_1405acda0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1405acda0

// @f4 0x1405acdd0
namespace f4m_1405acdd0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1405acdd0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1405acdd0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1405acdd0

// @f4 0x1405ace00
namespace f4m_1405ace00 {
struct TESIdleForm;  // TESIdleForm
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<TESIdleForm*, BSTArrayHeapAllocator>
struct TESIdleFormPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_1405ace00();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESIdleFormPtrArray::FUN_1405ace00()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_1405ace00

// @f4 0x1405acec0
namespace f4m_1405acec0 {
// NiTMap<const char*, IDLE_ANIM_ROOT*> (Gamebryo hash map; hash table at +0x10).  src: RTTI
struct NiTMap_char_IDLE_ANIM_ROOT {
    const void* const* vtable;
    uint32_t m_uiHashSize;
    void** m_ppkHashTable;
};

// vtables of NiTMap and of its NiTMapBase (src: RTTI)
extern const void* const DAT_142cb93b8[];
extern const void* const DAT_142cb9378[];
// RemoveAll of this map type
void FUN_1405adfb0(NiTMap_char_IDLE_ANIM_ROOT* map);
// NiFree
void FUN_141b3d920(void* memory);

// src: RTTI: destructor of NiTMap<const char*, IDLE_ANIM_ROOT*> (NiTMapBase destructor inlined)
void DestroyNiTMap_char_IDLE_ANIM_ROOT(NiTMap_char_IDLE_ANIM_ROOT* map)
{
    map->vtable = DAT_142cb93b8;
    FUN_1405adfb0(map);
    map->vtable = DAT_142cb9378;
    FUN_1405adfb0(map);
    FUN_141b3d920(map->m_ppkHashTable);
}
}   // namespace f4m_1405acec0

// @f4 0x1405acf00
namespace f4m_1405acf00 {
// Frees the map's nodes.  src: reasoned name
extern "C" void FUN_1405adfb0(void* pMap);

// The engine allocator's free.  src: symbol (?NiFree@@YAXPEAX@Z)
extern "C" void FUN_141b3d920(void* pBlock);

// The idle-animation map vtable.  src: RTTI (NiTMapBase instantiation)
extern "C" char DAT_142cb9378[];

// The idle-animation map base.  src: reasoned name
struct IdleAnimMap
{
    void* m_pVtable;      // 0x00
    uint32_t m_uiCount;   // 0x08
    uint32_t m_uiPad0C;   // 0x0c
    void* m_pAt10;        // 0x10
};

// Destroys the map and frees its bucket block.  src: reasoned name
void FUN_1405acf00(IdleAnimMap* pMap)
{
    pMap->m_pVtable = &DAT_142cb9378;
    FUN_1405adfb0(pMap);
    FUN_141b3d920(pMap->m_pAt10);
}
}   // namespace f4m_1405acf00

// @f4 0x1405acf40
namespace f4m_1405acf40 {
extern void* DAT_142cb93f8[];extern void* DAT_142cb93b8[];extern void* DAT_142cb9378[];void FUN_141b3d920(void*);
struct Item{Item* next;const char* key;void* value;};struct Map{void* vtable;unsigned hashSize,field0c;Item** buckets;void* field18;bool copy;void FUN_1405adfb0();void FUN_1405acf40();};void Map::FUN_1405acf40(){vtable=DAT_142cb93f8;if(copy){for(unsigned i=0;i<hashSize;++i){Item* item=buckets[i];while(item){Item* old=item;item=item->next;FUN_141b3d920((void*)old->key);}}}vtable=DAT_142cb93b8;FUN_1405adfb0();vtable=DAT_142cb9378;FUN_1405adfb0();FUN_141b3d920(buckets);}
}   // namespace f4m_1405acf40

// @f4 0x1405acfe0
namespace f4m_1405acfe0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b3d920(void* self);
extern "C" void* DAT_142c8b5e0;

struct NiTLargeArray_1405acfe0 {
    void* vtable;
    void* unk08;
    uint8_t unk10[0x10];
    void* vtable20;
    void* unk28;
    uint8_t unk30[0x10];
    uint8_t unk40[0x10];
};

extern "C" void FUN_1405acfe0(NiTLargeArray_1405acfe0* self)
{
    FUN_141b41e60(&self->unk40);
    void* p28 = self->unk28;
    self->vtable20 = &DAT_142c8b5e0;
    FUN_141b3d920(p28);
    void* p08 = self->unk08;
    self->vtable = &DAT_142c8b5e0;
    FUN_141b3d920(p08);
}
}   // namespace f4m_1405acfe0
