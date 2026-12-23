// src/f4staging/f4blk_140fd0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140fdb710
namespace f4m_140fdb710 {
struct Elem_140fdb710 {
    uint64_t words[8];
};

extern "C" bool FUN_140fc8c20(Elem_140fdb710* item);

struct Array_140fdb710 : public BSTArrayHeapAllocator, public BSTArrayBase {
    Elem_140fdb710* Data() const { return static_cast<Elem_140fdb710*>(data); }

    Elem_140fdb710* RemoveFastAt(uint32_t idx) {
        uint32_t count = 1;
        uint32_t remain = size - idx - 1;
        if (remain < count) {
            count = remain;
        }
        MoveItems(data, idx, size - count, count, sizeof(Elem_140fdb710));
        if (--size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    Elem_140fdb710* RemoveOrderedAt(uint32_t idx) {
        if (size == 1) {
            if (data) {
                size = 0;
                return 0;
            }
        } else {
            MoveItems(data, idx, idx + 1, size - idx - 1, sizeof(Elem_140fdb710));
            --size;
        }
        if (size == 0) {
            return 0;
        }
        return Data() + idx;
    }

    void ForEachRemovable(void* ctx, bool fastRemove);
};

struct EndIter_140fdb710 {
    Elem_140fdb710* ptr;
    EndIter_140fdb710(const Array_140fdb710* arr)
        : ptr(!arr->size ? 0 : (arr->Data() + arr->size)) {}
    ~EndIter_140fdb710() {}
};

// Iterates array elements and removes entries flagged by the predicate.
// src: PC_PDB_2019 0x140fdb710
void Array_140fdb710::ForEachRemovable(void* ctx, bool fastRemove) {
    (void)ctx;
    Elem_140fdb710* it;
    if (size == 0) {
        it = 0;
    } else {
        it = Data();
    }
    int result = 1;
    while (it != EndIter_140fdb710(this).ptr && result == 1) {
        bool removeItem = !FUN_140fc8c20(it);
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
}   // namespace f4m_140fdb710

// @f4 0x140fdba20
namespace f4m_140fdba20 {
void FUN_140c69b80(void* context, void** slot);

struct SlotTable_140fdba20
{
    void** items;
};

void FUN_140fdba20(SlotTable_140fdba20* table, uint32_t index, uint32_t count, void* context)
{
    void** slot = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot)
        {
            *slot = 0;
            FUN_140c69b80(context, slot);
        }
        ++slot;
    }
}
}   // namespace f4m_140fdba20

// @f4 0x140fdba90
namespace f4m_140fdba90 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140fdba90(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fdba90

// @f4 0x140fdbae0
namespace f4m_140fdbae0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140fdbae0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fdbae0

// @f4 0x140fdbb30
namespace f4m_140fdbb30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140fdbb30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fdbb30

// @f4 0x140fdbb80
namespace f4m_140fdbb80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140fdbb80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140fdbb80

// @f4 0x140fdbbd0
namespace f4m_140fdbbd0 {
struct Arr { void* data; uint8_t unknown8[8]; uint32_t count; };
// Finds the first slot at or after start matching the key, returning its index or -1.
int FUN_140fdbbd0(Arr* arr, void* key, uint32_t start)
{
    int result = -1;
    uint32_t count = arr->count;
    for (uint32_t i = start; i < count && result == -1; ++i) {
        if (((void**)arr->data)[i] == *(void**)key)
            result = i;
    }
    return result;
}
}   // namespace f4m_140fdbbd0

// @f4 0x140fdbc20
namespace f4m_140fdbc20 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt20Stride60FromIndex_140fdbc20(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 24 + 8] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140fdbc20

// @f4 0x140fdbc70
namespace f4m_140fdbc70 {
// addr: 0x140fdbc70
// src: public symbol name, PC_PDB_2019 0x140fdbc70
// BSTArray of enchantments, ForEach with the lambda that releases every
// enchantment of the matching casting type and delivery on the reference.

namespace BSContainer
{
    enum ForEachResult_140fdbc70 : int
    {
        kStop_140fdbc70 = 0,
        kContinue_140fdbc70 = 1
    };
}

class MagicItem;
class TESBoundObject;

class TESObjectREFR_140fdbc70
{
public:
    void FUN_140402290(MagicItem* apItem, TESObjectREFR_140fdbc70* apOther, TESBoundObject* apBound);
};

class EnchantmentItem_140fdbc70
{
public:
    virtual void Unk_000(); virtual void Unk_001(); virtual void Unk_002(); virtual void Unk_003();
    virtual void Unk_004(); virtual void Unk_005(); virtual void Unk_006(); virtual void Unk_007();
    virtual void Unk_008(); virtual void Unk_009(); virtual void Unk_00A(); virtual void Unk_00B();
    virtual void Unk_00C(); virtual void Unk_00D(); virtual void Unk_00E(); virtual void Unk_00F();
    virtual void Unk_010(); virtual void Unk_011(); virtual void Unk_012(); virtual void Unk_013();
    virtual void Unk_014(); virtual void Unk_015(); virtual void Unk_016(); virtual void Unk_017();
    virtual void Unk_018(); virtual void Unk_019(); virtual void Unk_01A(); virtual void Unk_01B();
    virtual void Unk_01C(); virtual void Unk_01D(); virtual void Unk_01E(); virtual void Unk_01F();
    virtual void Unk_020(); virtual void Unk_021(); virtual void Unk_022(); virtual void Unk_023();
    virtual void Unk_024(); virtual void Unk_025(); virtual void Unk_026(); virtual void Unk_027();
    virtual void Unk_028(); virtual void Unk_029(); virtual void Unk_02A(); virtual void Unk_02B();
    virtual void Unk_02C(); virtual void Unk_02D(); virtual void Unk_02E(); virtual void Unk_02F();
    virtual void Unk_030(); virtual void Unk_031(); virtual void Unk_032(); virtual void Unk_033();
    virtual void Unk_034(); virtual void Unk_035(); virtual void Unk_036(); virtual void Unk_037();
    virtual void Unk_038(); virtual void Unk_039(); virtual void Unk_03A(); virtual void Unk_03B();
    virtual void Unk_03C(); virtual void Unk_03D(); virtual void Unk_03E(); virtual void Unk_03F();
    virtual void Unk_040(); virtual void Unk_041(); virtual void Unk_042(); virtual void Unk_043();
    virtual void Unk_044(); virtual void Unk_045(); virtual void Unk_046(); virtual void Unk_047();
    virtual void Unk_048(); virtual void Unk_049(); virtual void Unk_04A(); virtual void Unk_04B();
    virtual void Unk_04C(); virtual void Unk_04D(); virtual void Unk_04E(); virtual void Unk_04F();
    virtual void Unk_050(); virtual void Unk_051(); virtual void Unk_052(); virtual void Unk_053();
    virtual void Unk_054(); virtual void Unk_055(); virtual void Unk_056(); virtual void Unk_057();
    virtual void Unk_058(); virtual void Unk_059(); virtual void Unk_05A(); virtual void Unk_05B();
    virtual void Unk_05C(); virtual void Unk_05D(); virtual void Unk_05E(); virtual void Unk_05F();
    virtual void Unk_060(); virtual void Unk_061(); virtual void Unk_062(); virtual void Unk_063();
    virtual void Unk_064(); virtual void Unk_065(); virtual void Unk_066(); virtual void Unk_067();
    virtual void Unk_068();
    virtual int GetCastingType() const;
    virtual void Unk_06A();
    virtual int GetDelivery() const;
};

struct QuickReleaseLambda_140fdbc70
{
    TESObjectREFR_140fdbc70** m_ppRef;
    TESObjectREFR_140fdbc70** m_ppOther;

    BSContainer::ForEachResult_140fdbc70 operator()(EnchantmentItem_140fdbc70* apItem) const
    {
        if (apItem && apItem->GetCastingType() == 1 && apItem->GetDelivery() == 1)
            (*m_ppRef)->FUN_140402290((MagicItem*)apItem, *m_ppOther, 0);
        return BSContainer::kContinue_140fdbc70;
    }
};

struct EnchantmentIterator_140fdbc70
{
    EnchantmentItem_140fdbc70** m_pCurrent;

    EnchantmentIterator_140fdbc70(EnchantmentItem_140fdbc70** apCurrent) : m_pCurrent(apCurrent) {}
    bool operator!=(const EnchantmentIterator_140fdbc70& arOther) const { return m_pCurrent != arOther.m_pCurrent; }
    EnchantmentIterator_140fdbc70& operator++() { ++m_pCurrent; return *this; }
    EnchantmentItem_140fdbc70*& operator*() const { return *m_pCurrent; }
};

struct EnchantmentArray_140fdbc70
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    EnchantmentIterator_140fdbc70 begin() const
    {
        EnchantmentItem_140fdbc70** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem_140fdbc70**)allocator.data;
        return EnchantmentIterator_140fdbc70(pResult);
    }

    EnchantmentIterator_140fdbc70 end() const
    {
        EnchantmentItem_140fdbc70** pResult = 0;
        if (base.size)
            pResult = (EnchantmentItem_140fdbc70**)allocator.data + base.size;
        return EnchantmentIterator_140fdbc70(pResult);
    }

    BSContainer::ForEachResult_140fdbc70 FUN_140fdbc70(const QuickReleaseLambda_140fdbc70& arFunctor) const;
};

BSContainer::ForEachResult_140fdbc70 EnchantmentArray_140fdbc70::FUN_140fdbc70(const QuickReleaseLambda_140fdbc70& arFunctor) const
{
    EnchantmentIterator_140fdbc70 kIter = begin();
    EnchantmentIterator_140fdbc70 kEnd = end();
    for (; kIter != kEnd; ++kIter)
    {
        if (arFunctor(*kIter) == BSContainer::kStop_140fdbc70)
            return BSContainer::kStop_140fdbc70;
    }
    return BSContainer::kContinue_140fdbc70;
}
}   // namespace f4m_140fdbc70

// @f4 0x140fdbd10
namespace f4m_140fdbd10 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

class TESBoundObject;

// The base of every form.  src: RTTI (TESForm), modding community (layout)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// An item of an inventory.  src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
struct Unknown140fdbd10InventoryItem {
    TESForm* pObject;
    void* pStackData;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140fdbd10Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140fdbd10Functor {
    const void* const* vtable;
    Unknown140fdbd10Allocator* allocator;
};

// A BSScrapArray<uint32_t>.
struct Unknown140fdbd10IndexArray {
    void Add(const uint32_t& item)
    {
        Unknown140fdbd10Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            uint32_t* slot = static_cast<uint32_t*>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    Unknown140fdbd10Allocator allocator;
    BSTArrayBase base;
};

// The lambda's captures, all by reference: the form type looked for, the indices found and the running index.
struct Unknown140fdbd10Lambda {
    const uint32_t* formType;
    Unknown140fdbd10IndexArray* indices;
    uint32_t* index;
};

// A position in a BSTArray.
template <class T>
class Unknown140fdbd10Iterator {
public:
    explicit Unknown140fdbd10Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140fdbd10Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140fdbd10Iterator& other) const { return item != other.item; }

    T* item;
};

// BSContainer::ForEachResult
enum Unknown140fdbd10Result {
    kStop = 0,
    kContinue = 1
};

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140fdbd10
class Unknown140fdbd10Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem> begin()
    {
        Unknown140fdbd10InventoryItem* first = nullptr;
        if (size) {
            first = static_cast<Unknown140fdbd10InventoryItem*>(data);
        }
        return Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem>(first);
    }
    Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem> end()
    {
        Unknown140fdbd10InventoryItem* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown140fdbd10InventoryItem*>(data) + size;
        }
        return Unknown140fdbd10Iterator<Unknown140fdbd10InventoryItem>(last);
    }

    // BSTArray<BGSInventoryItem>::ForEach<lambda>  src: PC_PDB_2019 0x140fdbd10
    Unknown140fdbd10Result FUN_140fdbd10(const Unknown140fdbd10Lambda& functor);
};

// Collects the index of every item whose form has the type looked for.
Unknown140fdbd10Result Unknown140fdbd10Array::FUN_140fdbd10(const Unknown140fdbd10Lambda& functor)
{
    for (auto& item : *this) {
        if (item.pObject && item.pObject->formType == *functor.formType) {
            functor.indices->Add(*functor.index);
        }
        ++*functor.index;
    }
    return kContinue;
}
}   // namespace f4m_140fdbd10

// @f4 0x140fdbdf0
namespace f4m_140fdbdf0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140fdbdf0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140fdbdf0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140fdbdf0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140fdbdf0 {
    explicit ReadLockGuard140fdbdf0(ReadWriteLock140fdbdf0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140fdbdf0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140fdbdf0* lock;
};

struct Collection140fdbdf0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140fdbdf0 lock;  // 78

    void FUN_140fdbdf0(void* argument);
};
// Work on the items with `argument`.
void FUN_140fdbd10(void* items, void* argument) throw();

// Run FUN_140fdbd10 on the items under the read lock.
void Collection140fdbdf0::FUN_140fdbdf0(void* argument)
{
    ReadLockGuard140fdbdf0 guard(&lock);
    FUN_140fdbd10(items, argument);
}
}   // namespace f4m_140fdbdf0

// @f4 0x140fdbe40
namespace f4m_140fdbe40 {
struct Item;
struct Context;

uint32_t FUN_140fda060(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140fdbe40(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140fda060(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140fdbe40

// @f4 0x140fdbeb0
namespace f4m_140fdbeb0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A form; its type sits at 0x1a.  src: PC_PDB_2019 (TESForm layout)
class TESForm {
public:
    void* vtable;
    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

// The scrap-heap block of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140fdbeb0Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140fdbeb0Functor {
    const void* const* vtable;
    Unknown140fdbeb0Allocator* allocator;
};

// A BSScrapArray of indices.
struct Unknown140fdbeb0Indices {
    void Add(const uint32_t& value)
    {
        Unknown140fdbeb0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (static_cast<uint32_t*>(allocator.data) + index) uint32_t(value);
        }
    }

    Unknown140fdbeb0Allocator allocator;
    BSTArrayBase base;
};

// The data shared by a stack of items.  src: PC_PDB_2019 (BGSInventoryItem::Stack layout)
struct Unknown140fdbeb0Stack {
    void* vtable;
    uint32_t refCount;
    void* next;
    void* extra;
    uint32_t count;
};

// An object and its stacks.  src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    Unknown140fdbeb0Stack* pStackData;
};

// One entry of a container.  src: PC_PDB_2019 (ContainerObject layout)
class ContainerObject {
public:
    int i_count;
    TESBoundObject* pObj;
    void* pItemExtra;
};

namespace BSContainer {
enum ForEachResult {
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

// What the inner visit captures: the form type looked for, the array collecting the indices and the running index.
struct Unknown140fdbeb0Match {
    const uint32_t& formType;
    Unknown140fdbeb0Indices& indices;
    uint32_t& index;
};

// Records the index of the item when its object has the form type; counts the item either way.
inline void Visit(const BGSInventoryItem& item, Unknown140fdbeb0Match& match)
{
    if (item.pObject && item.pObject->cFormType == match.formType) {
        match.indices.Add(match.index);
    }
    ++match.index;
}

// What the visit captures: the item to fill and the inner visit.
struct Unknown140fdbeb0Visit {
    BGSInventoryItem& item;
    Unknown140fdbeb0Match& match;
};

// The objects of a container.  src: PC_PDB_2019 (TESContainer layout)
class TESContainer {
public:
    BSContainer::ForEachResult FUN_140fdbeb0(const Unknown140fdbeb0Visit& arFunc);

    void* vtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

// Visits every container entry: fills the item with the entry's object and count (at least 1) and records the
// index of each entry whose object has the form type.  src: PC_PDB_2019 0x140fdbeb0
BSContainer::ForEachResult TESContainer::FUN_140fdbeb0(const Unknown140fdbeb0Visit& arFunc)
{
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            uint32_t count = object->i_count;
            BGSInventoryItem& item = arFunc.item;
            item.pObject = object->pObj;
            if (item.pStackData) {
                if (count < 1) {
                    count = 1;
                }
                item.pStackData->count = count;
            }
            Visit(arFunc.item, arFunc.match);
        }
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_140fdbeb0
