// src/f4staging/f4blk_140220000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140227030
namespace f4m_140227030 {
struct TESForm;

struct ItemCount {
    TESForm* item;
    uint32_t count;
};

struct ItemCountArray : BSTArrayHeapAllocator, BSTArrayBase {
    ItemCount* begin() const
    {
        ItemCount* first = 0;
        if (size)
            first = static_cast<ItemCount*>(data);
        return first;
    }
    ItemCount* end() const
    {
        ItemCount* last = 0;
        if (size)
            last = static_cast<ItemCount*>(data) + size;
        return last;
    }
};

struct ItemAdder {
    void* unk00;

    int FUN_1401ffdb0(TESForm* item, uint32_t count);
    void FUN_140227030(const ItemCountArray* items);
};

// Passes every item/count pair of the list on, stopping at the first one that fails.
void ItemAdder::FUN_140227030(const ItemCountArray* items)
{
    if (items) {
        for (const ItemCount& entry : *items) {
            if (!FUN_1401ffdb0(entry.item, entry.count))
                break;
        }
    }
}
}   // namespace f4m_140227030

// @f4 0x1402270a0
namespace f4m_1402270a0 {
struct Target;
struct Entry {
    void* key;
    int32_t value;
};

struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

struct Source {
    EntryArray entries;
};

uint32_t FUN_140213e10(Target* target, void* key, int32_t value);

// Passes each entry of the source to the target until one is refused.
void FUN_1402270a0(Target* target, Source* source)
{
    if (source) {
        for (Entry& entry : source->entries) {
            if (!FUN_140213e10(target, entry.key, entry.value))
                break;
        }
    }
}
}   // namespace f4m_1402270a0

// @f4 0x140227110
namespace f4m_140227110 {
class TESForm;

template <class T> class BSScrapArray;
template <class T1, class T2>
struct BSTTuple
{
    T1 first;    // 0x00
    T2 second;   // 0x08
};

namespace Workshop
{
    template <class T>
    void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, unsigned int>>& arArray, T* pItem, unsigned int uiCount);
}

typedef BSTTuple<TESForm*, unsigned int> SharedValPair;

struct PairArray
{
    void* data;              // 0x00
    unsigned int capacity;   // 0x08
    char m_pad00c[4];
    unsigned int size;       // 0x10
};

struct Lambda
{
    BSScrapArray<BSTTuple<TESForm*, unsigned int>>* m_pArray;   // 0x00
};

struct PairRange
{
    SharedValPair* m_pBegin;   // 0x00
    SharedValPair* m_pEnd;     // 0x08
};

inline PairRange GetPairRange(PairArray const* apPairs)
{
    PairRange kRange;
    kRange.m_pEnd = NULL;
    kRange.m_pBegin = NULL;
    if (apPairs->size != 0)
    {
        kRange.m_pBegin = (SharedValPair*)apPairs->data;
        kRange.m_pEnd = kRange.m_pBegin + apPairs->size;
    }
    return kRange;
}

// src: PC_PDB_2019 0x140227110
extern "C" void FUN_140227110(Lambda const& arFunc, PairArray const* apPairs)
{
    if (apPairs == NULL)
        return;

    const PairRange kRange = GetPairRange(apPairs);
    for (SharedValPair* pPair = kRange.m_pBegin; pPair != kRange.m_pEnd; ++pPair)
        Workshop::AggregateItemAndCount<TESForm>(*arFunc.m_pArray, pPair->first, pPair->second);
}
}   // namespace f4m_140227110

// @f4 0x140227180
namespace f4m_140227180 {
struct ArrayElement_140227180;
struct Visitor_140227180;

int FUN_14021ba50(Visitor_140227180* a_visitor, ArrayElement_140227180* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_140227180
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_140227180** begin() { if (!m_size) return 0; return static_cast<ArrayElement_140227180**>(m_block.data); }
	ArrayElement_140227180** end() { if (!m_size) return 0; return static_cast<ArrayElement_140227180**>(m_block.data) + m_size; }
};

struct ArrayOwner_140227180
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_140227180 m_elements;   // 20

	void FUN_140227180(Visitor_140227180* a_visitor);
};

// Offers every element to the visitor (FUN_14021ba50) in order, stopping at the first one it declines.
void ArrayOwner_140227180::FUN_140227180(Visitor_140227180* a_visitor)
{
	ArrayElement_140227180** it = m_elements.begin();
	ArrayElement_140227180** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!FUN_14021ba50(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_140227180

// @f4 0x1402271e0
namespace f4m_1402271e0 {
struct PowerGrid;
struct GridExporter;
int FUN_14021bde0(GridExporter* exporter, PowerGrid* grid);

struct PowerGridCollection
{
    uint8_t collectionState[0x20];
    PowerGrid** entries;
    uint64_t capacity;
    uint32_t count;

    PowerGrid** Iterator(uint32_t index) const
    {
        PowerGrid** iterator = 0;
        if (count)
            iterator = entries + index;
        return iterator;
    }

    void FUN_1402271e0(GridExporter* exporter) const;
};

void PowerGridCollection::FUN_1402271e0(GridExporter* exporter) const
{
    PowerGrid** current = Iterator(0);
    PowerGrid** end = Iterator(count);
    for (; current != end; ++current)
    {
        if (!FUN_14021bde0(exporter, *current))
            break;
    }
}
}   // namespace f4m_1402271e0

// @f4 0x140227240
namespace f4m_140227240 {
struct ArrayElement_140227240;
struct Visitor_140227240;

int FUN_140210480(Visitor_140227240* a_visitor, ArrayElement_140227240* a_element);

// An array of pointers: the heap block (data, capacity) and the count. begin() and end() are null when it is empty.
struct PointerArray_140227240
{
	BSTArrayHeapAllocator m_block;   // 00
	uint32_t m_size;                 // 10

	ArrayElement_140227240** begin() { if (!m_size) return 0; return static_cast<ArrayElement_140227240**>(m_block.data); }
	ArrayElement_140227240** end() { if (!m_size) return 0; return static_cast<ArrayElement_140227240**>(m_block.data) + m_size; }
};

struct ArrayOwner_140227240
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	PointerArray_140227240 m_elements;   // 20

	void FUN_140227240(Visitor_140227240* a_visitor);
};

// Offers every element to the visitor (FUN_140210480) in order, stopping at the first one it declines.
void ArrayOwner_140227240::FUN_140227240(Visitor_140227240* a_visitor)
{
	ArrayElement_140227240** it = m_elements.begin();
	ArrayElement_140227240** last = m_elements.end();
	for (; it != last; ++it)
	{
		if (!FUN_140210480(a_visitor, *it))
			break;
	}
}
}   // namespace f4m_140227240

// @f4 0x140227300
namespace f4m_140227300 {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }

};

class TESObjectREFR;

// src: PC_PDB_2019 (TESForm::GetFormByNumericID)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

struct BSTObjectArenaScrapAlloc;

// src: PC_PDB_2019 (BSTBTreePolicy)
template <class Key, class Value, class Entry, class Allocator, int NODE_SIZE, int FLAGS>
class BSTBTreePolicy
{
public:
    bool SetAtImpl(const Key& arKey, const Value& arValue);
};

// A set of values in a scrap-heap B-tree.  src: PC_PDB_2019 (BSTScrapSet)
template <class T>
class BSTScrapSet
{
public:
    struct Entry;

    bool Insert(const T& arValue) { return kTree.SetAtImpl(arValue, arValue); }

    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> kTree;
};

// src: PC_PDB_2019 (PowerUtils::PowerGrid: the form IDs of its references at 0x50)
namespace PowerUtils
{
    class PowerGrid
    {
    public:
        char cData[0x50];
        BSTArray<unsigned int> kRefIDs;
    };
}

namespace Workshop
{
    // src: PC_PDB_2019 (Workshop::ExtraData, 88 bytes)
    class ExtraData
    {
    public:
        template <class F>
        void ForEachPowerGrid(const F&& arVisitor);

        char cBSExtraData[0x18];
        PowerUtils::PowerGrid* pCurrentPowerGrid;
        BSTArray<PowerUtils::PowerGrid*> PowerGridA;
    };
}

// The lambda in Workshop.cpp that gathers the references of a power grid.
class lambda_de8d0b3865768fee91b4c3947348a755
{
public:
    void operator()(const PowerUtils::PowerGrid& arGrid) const
    {
        BSTScrapSet<TESObjectREFR*>& rkSet = rkRefs;
        for (BSTArray<unsigned int>::const_iterator it = arGrid.kRefIDs.begin(), itEnd = arGrid.kRefIDs.end(); it != itEnd; ++it)
        {
            TESObjectREFR* pRef = reinterpret_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(*it));
            if (pRef)
                rkSet.Insert(pRef);
        }
    }

    BSTScrapSet<TESObjectREFR*>& rkRefs;
};

// Calls the visitor for each power grid of the workshop.
// src: PC_PDB_2019 0x140227300
template <class F>
void Workshop::ExtraData::ForEachPowerGrid(const F&& arVisitor)
{
    for (BSTArray<PowerUtils::PowerGrid*>::const_iterator it = PowerGridA.begin(), itEnd = PowerGridA.end(); it != itEnd; ++it)
    {
        if (*it)
            arVisitor(**it);
    }
}

template void Workshop::ExtraData::ForEachPowerGrid<lambda_de8d0b3865768fee91b4c3947348a755>(const lambda_de8d0b3865768fee91b4c3947348a755&& arVisitor);
}   // namespace f4m_140227300

// @f4 0x1402273d0
namespace f4m_1402273d0 {
class Visitor;

extern "C" void FUN_140242160(void* element, Visitor* visitor);

class ObjectArray
{
public:
    void FUN_1402273d0(Visitor* const& visitor);

    uint8_t unknown000[0x20];
    void** items;
    uint8_t unknown028[0x8];
    uint32_t count;
};

void ObjectArray::FUN_1402273d0(Visitor* const& visitor)
{
    void** current = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (; current != end; ++current)
    {
        void* item = *current;
        if (item)
            FUN_140242160(item, visitor);
    }
}
}   // namespace f4m_1402273d0

// @f4 0x140227430
namespace f4m_140227430 {
// addr: 0x140227430
// src: public symbol name, PC_PDB_2019 0x140227430
// ExtraDataList::ForEachPowerLink<SplineUtils::FindOtherEndpointFunc>(arFunc)

class BSReadWriteLock_140227430;
class BSExtraData_140227430;
class BaseExtraList_140227430;
class TESForm_140227430;
struct Handle_140227430;

extern uint32_t DAT_1438cce04;

extern void FUN_141b10930(BSReadWriteLock_140227430* self);
extern void FUN_141b10bf0(BSReadWriteLock_140227430* self);
extern BSExtraData_140227430* FUN_140080680(const BaseExtraList_140227430* self, uint8_t type) throw();
extern TESForm_140227430* FUN_140152c90(uint32_t formId);

struct Handle_140227430 {
    Handle_140227430() : m_value(DAT_1438cce04) {}
    Handle_140227430(const Handle_140227430& o) : m_value(o.m_value) {}
    uint32_t m_value;
};

struct RefHandle_140227430 : Handle_140227430 {
};

class TESForm_140227430 {
public:
    RefHandle_140227430 FUN_140411410();
};

class BSReadWriteLock_140227430 {
public:
    uint32_t m_lock;
    uint32_t m_readerCount;
    uint32_t m_writerThreadId;
};

class BSAutoReadLock_140227430 {
public:
    BSAutoReadLock_140227430(BSReadWriteLock_140227430* l) : lock(l) { FUN_141b10930(lock); }
    ~BSAutoReadLock_140227430() { if (lock) FUN_141b10bf0(lock); }
    BSReadWriteLock_140227430* lock;
};

class BaseExtraList_140227430 {
public:
    uint8_t pad[0x18];
};

struct PowerLink_140227430 {
    uint32_t formId;
    uint32_t linkType;
};

class ExtraPowerLinks_140227430 {
public:
    uint8_t pad00[0x18];
    PowerLink_140227430* data;
    uint8_t pad20[0x8];
    uint32_t size;

    PowerLink_140227430* range(PowerLink_140227430*& e)
    {
        uint32_t n = size;
        PowerLink_140227430* b = 0;
        if (n) b = data;
        e = 0;
        if (n) e = data + n;
        return b;
    }
};

struct FindOtherEndpointFunc_140227430 {
    uint32_t hRef;
    uint32_t hFoundRef;
    uint32_t FoundLinkType;

    bool operator()(Handle_140227430 h, uint32_t linkType)
    {
        if (h.m_value != hRef) {
            hFoundRef = h.m_value;
            FoundLinkType = linkType;
        }
        return hFoundRef == DAT_1438cce04;
    }
};

class ExtraDataList_140227430 {
public:
    void FUN_140227430(FindOtherEndpointFunc_140227430& arFunc);

    uint64_t refCount;
    BaseExtraList_140227430 ExtraData;
    BSReadWriteLock_140227430 ExtraRWLock;
};

void ExtraDataList_140227430::FUN_140227430(FindOtherEndpointFunc_140227430& arFunc)
{
    ExtraPowerLinks_140227430* links;
    {
        BSAutoReadLock_140227430 guard(&ExtraRWLock);
        links = (ExtraPowerLinks_140227430*)FUN_140080680(&ExtraData, 0xd0);
    }
    if (links) {
        PowerLink_140227430* e;
        PowerLink_140227430* it = links->range(e);
        for (; it != e; ++it) {
            TESForm_140227430* form = FUN_140152c90(it->formId);
            if (!arFunc(form ? form->FUN_140411410() : Handle_140227430(), it->linkType))
                break;
        }
    }
}
}   // namespace f4m_140227430

// @f4 0x140227500
namespace f4m_140227500 {
// A mod entry of the owner's mod list: the mod's form id and its count.
struct ModEntry {
    int formId;
    int count;
};

// The dynamic array of mod entries.  src: RTTI (class key of the array types)
struct ModEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    ModEntry* begin();
    ModEntry* end();
};
inline ModEntry* ModEntryArray::begin() { if (!size) return 0; return static_cast<ModEntry*>(data); }
inline ModEntry* ModEntryArray::end() { if (!size) return 0; return static_cast<ModEntry*>(data) + size; }

// The per-type mod list held by the owner object.
struct ModEntryList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    ModEntryArray entries;  // 0x18
};

// The map from type code to mod list on the owner.
struct TypeMap {
    void* root;
    void* unk08;
    uint64_t* typeFlags;
};

// The object that owns the type map and its lock.
struct OwnerObject {
    uint64_t unk00;
    TypeMap map;      // 0x08
    BSSpinLock lock;  // 0x20
};

void FUN_141b10930(BSSpinLock* lock);
void FUN_141b10bf0(BSSpinLock* lock);

// Holds the owner's lock for the lookup and releases it afterwards.
struct SpinLockHolder {
    explicit SpinLockHolder(BSSpinLock* l) : lock(l) { FUN_141b10930(lock); }
    void Unlock() { if (lock) FUN_141b10bf0(lock); }
    BSSpinLock* lock;
};

extern int DAT_1438cce04;

void* FUN_140080680(TypeMap* map, uint8_t type);
void* FUN_140152c90(int formId);
int* FUN_140411410(void* form, int* out);
int FUN_14023cac0(void* out, int* value, int count);

// Adds the form id of every entry in the owner's mod list to the output.
void FUN_140227500(OwnerObject* owner, void* out)
{
    ModEntryList* list;
    {
        SpinLockHolder holder(&owner->lock);
        list = (ModEntryList*)FUN_140080680(&owner->map, 0xd0);
        holder.Unlock();
    }
    if (!list)
        return;
    ModEntry* first = list->entries.begin();
    ModEntry* last = list->entries.end();
    for (ModEntry* it = first; it != last; ++it) {
        void* form = FUN_140152c90(it->formId);
        int tmp;
        int a;
        int b;
        int* p = form ? &(a = *FUN_140411410(form, &tmp)) : &(b = DAT_1438cce04);
        int value = *p;
        if (FUN_14023cac0(out, &value, it->count) != 1)
            break;
    }
}
}   // namespace f4m_140227500

// @f4 0x1402275d0
namespace f4m_1402275d0 {
struct ObjectReference;
struct ChangeVisitor;

struct ReadLock
{
    uint32_t owner;
    uint32_t readers;
};

void FUN_141b10930(ReadLock* lock);
void FUN_141b10bf0(ReadLock* lock);

struct ReadAccess
{
    ReadLock* lock;

    explicit ReadAccess(ReadLock& source) : lock(&source) { FUN_141b10930(lock); }
    void Release() { if (lock) FUN_141b10bf0(lock); }
};

struct ChangeEntry
{
    uint32_t formId;
    uint32_t changeFlags;
};

struct ChangeIterator
{
    ChangeEntry* entry;

    explicit ChangeIterator(ChangeEntry* position) : entry(position) {}
    bool operator!=(const ChangeIterator& other) const { return entry != other.entry; }
    void operator++() { ++entry; }
    ChangeEntry* operator->() const { return entry; }
};

struct ChangeList
{
    void* vtable;
    void* next;
    uint8_t type;
    uint32_t flags;
    ChangeEntry* entries;
    uint32_t capacity;
    uint32_t allocationFlags;
    uint32_t count;

    ChangeIterator GetIterator(uint32_t index) const
    {
        ChangeIterator iterator(0);
        if (count)
            iterator.entry = entries + index;
        return iterator;
    }

    ChangeIterator Begin() const { return GetIterator(0); }
    ChangeIterator End() const { return GetIterator(count); }
};

struct ChangeListOwner
{
    void* vtable;
    struct ExtraList
    {
        void* firstEntry;
        void* presenceBits;
        uint64_t mutationState;
    } extra;
    ReadLock lock;
};

struct ReferenceHandle
{
    uint32_t value;
};

extern const ReferenceHandle DAT_1438cce04;

ChangeList* FUN_140080680(ChangeListOwner::ExtraList* extra, uint8_t type);
ObjectReference* FUN_140152c90(uint32_t formId);
ReferenceHandle* FUN_140411410(ObjectReference* object, ReferenceHandle* handle);
int FUN_14023d2f0(ChangeVisitor* visitor, ReferenceHandle* handle, uint32_t flags);

void FUN_1402275d0(ChangeListOwner* owner, ChangeVisitor* visitor)
{
    ReadAccess access(owner->lock);
    ChangeList* list = FUN_140080680(&owner->extra, 0xd0);
    access.Release();

    if (list)
    {
        ChangeIterator entry = list->Begin();
        ChangeIterator end = list->End();
        for (; entry != end; ++entry)
        {
            ReferenceHandle temporary;
            ObjectReference* object = FUN_140152c90(entry->formId);
            const ReferenceHandle& resolved = object
                ? *FUN_140411410(object, &temporary)
                : ReferenceHandle(DAT_1438cce04);
            ReferenceHandle handle = resolved;
            if (FUN_14023d2f0(visitor, &handle, entry->changeFlags) != 1)
                break;
        }
    }
}
}   // namespace f4m_1402275d0

// @f4 0x140227990
namespace f4m_140227990 {
struct SpinLock
{
    uint32_t owner;
    uint32_t depth;
};

struct ExtraDataList
{
    void* first;
    void* presence;
    void* allocator;
};

struct ReferenceInventory
{
    void* methods;
    ExtraDataList extraData;
    SpinLock lock;
};

struct InventoryItem
{
    uint32_t formId;
    uint32_t count;
};

struct InventoryExtra
{
    uint8_t extraHeader[0x18];
    InventoryItem* items;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;

    InventoryItem* Iterator(uint32_t index) const
    {
        InventoryItem* iterator = 0;
        if (count)
            iterator = items + index;
        return iterator;
    }
};

struct InventoryVisitor;
struct Form;
struct FormHandle
{
    uint32_t value;

    FormHandle() {}
    explicit FormHandle(uint32_t id) : value(id) {}
};

extern uint32_t DAT_1438cce04;
void FUN_141b10930(SpinLock* lock);
void FUN_141b10bf0(SpinLock* lock);
InventoryExtra* FUN_140080680(ExtraDataList* list, uint8_t type);
Form* FUN_140152c90(uint32_t formId);
const FormHandle* FUN_140411410(Form* form, FormHandle* output);
uint32_t FUN_1402034a0(InventoryVisitor* visitor, const FormHandle* form, uint32_t count);

struct ReadGuard
{
    SpinLock* lock;

    void Enter(SpinLock* target)
    {
        lock = target;
        FUN_141b10930(lock);
    }

    void Leave()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }
};

void FUN_140227990(ReferenceInventory* inventory, InventoryVisitor* visitor)
{
    ReadGuard guard;
    guard.Enter(&inventory->lock);
    InventoryExtra* extra = FUN_140080680(&inventory->extraData, 0xd0);
    guard.Leave();

    if (extra)
    {
        InventoryItem* item = extra->Iterator(0);
        InventoryItem* end = extra->Iterator(extra->count);
        for (; item != end; ++item)
        {
            Form* form = FUN_140152c90(item->formId);
            FormHandle resolved;
            const FormHandle& handle = form ? FormHandle(*FUN_140411410(form, &resolved)) : FormHandle(DAT_1438cce04);
            FormHandle argument(handle);
            if (FUN_1402034a0(visitor, &argument, item->count) != 1)
                break;
        }
    }
}
}   // namespace f4m_140227990

// @f4 0x140227b40
namespace f4m_140227b40 {
void FUN_1400244d0(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

struct BSAutoLock_140227b40
{
    explicit BSAutoLock_140227b40(BSSpinLock* lock) throw() : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoLock_140227b40() throw()
    {
        if (lock)
        {
            uint32_t expected = lock->lockCount;
            uint32_t count = expected - 1;
            if (0 == count)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, count, expected);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

struct Visitor_140227b40;
struct Item_140227b40;

int FUN_14021b2a0(Visitor_140227b40* visitor, Item_140227b40* item) throw();

struct Container_140227b40
{
    int FUN_140227b40(Visitor_140227b40* visitor) throw();

    char pad00[0x70];
    Item_140227b40** items;     // 0x70
    char pad78[0x80 - 0x78];
    int count;                  // 0x80
    char pad84[0xc0 - 0x84];
    BSSpinLock lock;            // 0xc0
};

int Container_140227b40::FUN_140227b40(Visitor_140227b40* visitor) throw()
{
    BSAutoLock_140227b40 guard(&lock);
    int result = 1;
    for (int i = count - 1; i >= 0; --i)
    {
        if (result != 1)
            break;
        Item_140227b40* item = items[i];
        result = FUN_14021b2a0(visitor, item);
    }
    return result;
}
}   // namespace f4m_140227b40

// @f4 0x140227be0
namespace f4m_140227be0 {
// The object holding the element list and the lock at +0xc0.  src: reasoned name
struct Object
{
    uint8_t pad000[0x70];
    void**  items;     // +0x70
    uint8_t pad078[8];
    int32_t count;     // +0x80
    uint8_t pad084[0x3c];
    BSSpinLock lock;   // +0xc0
};

// The filtered part of an element, at +0x50.  src: reasoned name
struct ElementFilter
{
    virtual void slot0();
    virtual bool slot1(void* owner, bool flag) throw();
};

// One element of the list.  src: reasoned name
struct Element
{
    uint8_t       pad000[0x50];
    ElementFilter filter;   // +0x50
};

// The argument carrying the target container.  src: reasoned name
struct Argument
{
    void* container;   // +0x00
};

// The global owner the filter is called with.  src: reasoned name
extern "C" void* DAT_1458dfde8;

extern "C" void FUN_1400244d0(BSSpinLock* lock, uint32_t unused) throw();
extern "C" void* FUN_14024b470(void* container) throw();

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock) throw()
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0)
    {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    }
    else
    {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds the spin lock for the duration of the call.  src: reasoned name
struct ScopedLock
{
    explicit ScopedLock(BSSpinLock* lock) throw() : m_pLock(lock) { FUN_1400244d0(lock, 0); }
    ~ScopedLock() throw()
    {
        if (m_pLock != NULL)
            Unlock(m_pLock);
    }
    BSSpinLock* m_pLock;
};

// Collects the elements whose filter accepts the global owner.  src: reasoned name
int32_t FUN_140227be0(Object* self, Argument* argument) throw()
{
    ScopedLock guard(&self->lock);

    for (int32_t i = self->count - 1; i >= 0; --i)
    {
        Element* element = (Element*)self->items[i];

        if (DAT_1458dfde8 != NULL)
        {
            if (element->filter.slot1(DAT_1458dfde8, false))
            {
                void** slot = (void**)FUN_14024b470(argument->container);
                if (slot != NULL)
                    *slot = element;
            }
        }
    }

    return 1;
}
}   // namespace f4m_140227be0

// @f4 0x140227f40
namespace f4m_140227f40 {
class TESForm;

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T>
class BSScrapArray;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(this->data);
        }
        return first;
    }

    T* end()
    {
        T* last = nullptr;
        if (size) {
            last = static_cast<T*>(this->data) + size;
        }
        return last;
    }
};

namespace Workshop
{
template <class T>
void AggregateItemAndCount(BSScrapArray<BSTTuple<T*, uint32_t> >& items, T* item, uint32_t count);
}

typedef BSTTuple<TESForm*, uint32_t> ComponentEntry;

class BGSConstructibleObject
{
public:
    char base[0x50];
    BSTArray<ComponentEntry, BSTArrayHeapAllocator>* requiredItems;
};

struct ComponentGatherer
{
    BSScrapArray<ComponentEntry>* items;
};

void FUN_140227f40(BGSConstructibleObject* object, ComponentGatherer& gatherer)
{
    if (object->requiredItems) {
        for (ComponentEntry& entry : *object->requiredItems) {
            Workshop::AggregateItemAndCount(*gatherer.items, entry.first, entry.second);
        }
    }
}
}   // namespace f4m_140227f40

// @f4 0x140227fb0
namespace f4m_140227fb0 {
// FUN_140227fb0: removes the referenced objects listed by the caller's slot array.
// src: reasoned name from the executable's control flow (slot list + refcounted entry table).

// A reference-counted object. The low half of refAndFlags is the count and the high half is a flag word.
struct F4RefObject {
    void* vtable;
    long refAndFlags;
};

// One 0x80-byte entry of the object table.
struct F4Entry {
    char reserved[0x50];
    F4RefObject* object;
    char tail[0x28];
};

struct F4Table {
    F4Entry* entries;
    int32_t count;
};

struct F4Holder {
    F4Table* table;
};

struct F4Remover {
    char reserved[8];
    int32_t* slots;
    char pad[8];
    int32_t count;
};

typedef void (*F4DestroyFn)(F4RefObject*);

int FUN_140227fb0(F4Remover* remover, F4Holder* holder)
{
    for (int32_t remaining = remover->count - 1; remaining >= 0; --remaining) {
        int32_t index = remover->slots[remaining];
        F4Table* table = holder->table;
        F4Entry* entries = table->entries;
        size_t byteOffset = (size_t)index * sizeof(F4Entry);

        F4RefObject* object = entries[index].object;
        if (object != nullptr && (uint16_t)(object->refAndFlags >> 16) != 0) {
            uint32_t oldValue, newValue;
            do {
                oldValue = (uint32_t)object->refAndFlags;
                newValue = (oldValue & 0xFFFF0000u) | ((oldValue - 1u) & 0xFFFFu);
            } while (_InterlockedCompareExchange(&object->refAndFlags,
                                                 (long)newValue, (long)oldValue) != (long)oldValue);
            if ((uint16_t)newValue == 0)
                ((F4DestroyFn)((void**)object->vtable)[3])(object);
        }

        entries[index].object = nullptr;
        --table->count;
        int32_t last = table->count;
        if (last != index) {
            uint64_t* src = (uint64_t*)&table->entries[last];
            uint64_t* dst = (uint64_t*)((char*)table->entries + byteOffset);
            for (uint32_t k = 0; k < 16; ++k)
                dst[k] = src[k];
        }
    }
    return 1;
}
}   // namespace f4m_140227fb0
