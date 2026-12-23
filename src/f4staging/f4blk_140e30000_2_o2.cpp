// src/f4staging/f4blk_140e30000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140e32010
namespace f4m_140e32010 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e32010(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140e32010

// @f4 0x140e32060
namespace f4m_140e32060 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140e32060(ManagedObject* const& object)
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
}   // namespace f4m_140e32060

// @f4 0x140e320e0
namespace f4m_140e320e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_140e320e0(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140e320e0

// @f4 0x140e32100
namespace f4m_140e32100 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* apManager, void* apArg);

bool FUN_140e32100(void* apArg)
{
	FUN_140004050(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140e32100

// @f4 0x140e32190
namespace f4m_140e32190 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void FUN_140011500(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_140e32190(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_140011500(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140e32190

// @f4 0x140e321d0
namespace f4m_140e321d0 {
void FUN_1400115b0(void* apArg1);

int FUN_140e321d0(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    FUN_1400115b0(apArg1);
    return 1;
}
}   // namespace f4m_140e321d0

// @f4 0x140e32260
namespace f4m_140e32260 {
class TESForm;

struct ContainerEntry {
    uint32_t count;
    TESForm* form;
};

struct InventoryStack {
    void* dispatch;
    uint64_t referenceState;
    InventoryStack* next;
    void* extraData;
    uint32_t count;
};

struct InventoryItem {
    TESForm* object;
    InventoryStack* stack;
};

struct PackageObjectQuery {
    void* location;
    uint32_t type;
};

struct PackageObjectSearch {
    const PackageObjectQuery* query;
    bool found;
};

struct SearchContainerEntry {
    InventoryItem& item;
    PackageObjectSearch& search;
};

bool FUN_1401a6c20(const InventoryItem* item, uint32_t stackIndex);
bool FUN_14071e0c0(TESForm* form, uint32_t type);

uint32_t FUN_140e32260(SearchContainerEntry* visitor, const ContainerEntry* entry)
{
    uint32_t result = 1;
    if (entry) {
        InventoryItem& item = visitor->item;
        TESForm* form = entry->form;
        uint32_t count = entry->count;
        item.object = form;
        if (item.stack) {
            if (count < result)
                count = result;
            item.stack->count = count;
        }

        InventoryItem& current = visitor->item;
        PackageObjectSearch& search = visitor->search;
        if (!FUN_1401a6c20(&current, 0)) {
            uint32_t type = search.query->type;
            if (type)
                FUN_14071e0c0(current.object, type);
        }
        result = !search.found;
    }
    return result;
}
}   // namespace f4m_140e32260

// @f4 0x140e323f0
namespace f4m_140e323f0 {
struct Form_140e323f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140e323f0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_140e323f0** form);

struct Functor_140e323f0
{
    const uint8_t* formType;
    Collector_140e323f0** collector;

    uint32_t operator()(Form_140e323f0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_140e323f0(Functor_140e323f0* self, Form_140e323f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140e323f0

// @f4 0x140e32470
namespace f4m_140e32470 {
class ScrapHeap;

class TESPackage;

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef TESPackage* ItemPtr;
typedef int ItemOrder(TESPackage*, TESPackage*);

// src: PC_PDB_2019 0x140e32470
template <>
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && arFunctor(arArray[last], pivot) > 0)
            --last;
        while (left < last && arFunctor(arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140e32470

// @f4 0x140e32560
namespace f4m_140e32560 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_140e32470(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_140e32560(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_140e32470(sorter, data, low, high);
            if (pivot != 0)
                FUN_140e32560(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_140e32560

// @f4 0x140e32660
namespace f4m_140e32660 {
class BGSEquipSlot;
class TESForm;
class TBO_InstanceData;
class BGSObjectInstance;
extern void FUN_1402f7bf0(BGSObjectInstance*, const BGSObjectInstance&) throw();
class BGSObjectInstance {
public:
    TESForm* object;
    TBO_InstanceData* instanceData;
    BGSObjectInstance(const BGSObjectInstance& other) { FUN_1402f7bf0(this, other); }
};
class EquippedItemData {
public:
    virtual ~EquippedItemData();
    long refCount;
};
template<class T>
class NiPointer {
    T* pointer;
public:
    NiPointer(const NiPointer& other) : pointer(other.pointer) {
        T* object = other.pointer;
        if (object)
            _InterlockedIncrement(&object->refCount);
        pointer = object;
    }
};
class EquippedItem {
public:
    BGSObjectInstance item;
    const BGSEquipSlot* equipSlot;
    unsigned equipIndex;
    NiPointer<EquippedItemData> data;
};
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned, unsigned, Arg);
};
template<> template<>
// src: PC_PDB_2019 0x140e32660
void BSTArray<EquippedItem,BSTArrayHeapAllocator>::ConstructItems<const EquippedItem&>(
    unsigned aiStartIndex, unsigned aiCount, const EquippedItem& aP0)
{
    EquippedItem* next = static_cast<EquippedItem*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) EquippedItem(aP0);
}
}   // namespace f4m_140e32660

// @f4 0x140e326e0
namespace f4m_140e326e0 {
extern "C" bool FUN_1405640f0(void* a, void* b);

struct Cls_140e326e0 {
    void* unk00;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" uint32_t FUN_140e326e0(Cls_140e326e0* self, void** key, uint32_t start)
{
    uint32_t count = self->count;
    uint32_t idx = 0xFFFFFFFF;
    uint32_t i = start;
    if (i < count) {
        uint64_t offset = static_cast<uint64_t>(i) * 0x28;
        do {
            if (idx != 0xFFFFFFFF) {
                break;
            }
            void* table = self->unk00;
            void* k = *key;
            void* item = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(table) + offset + 0x10);
            if (FUN_1405640f0(item, k)) {
                idx = i;
            }
            ++i;
            offset += 0x28;
        } while (i < count);
    }
    return idx;
}
}   // namespace f4m_140e326e0

// @f4 0x140e32760
namespace f4m_140e32760 {
class TESBoundObject;
class TBO_InstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance {
    TESBoundObject* object;
    TBO_InstanceData* instanceData;
};
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    unsigned EquipIndex;
    EquippedItemData* spData;
};
extern bool FUN_1405640f0(const BGSEquipSlot*, const BGSEquipSlot*);
namespace {
struct SearchEquippedItemsFunctor {
    bool operator()(const EquippedItem& item, const EquippedItem& value) const {
        return item.Item.object == value.Item.object &&
            (!value.pEquipSlot || FUN_1405640f0(item.pEquipSlot, value.pEquipSlot));
    }
};
}
template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned i) const { return static_cast<const T*>(this->data)[i]; }
};

template<class T, class F, class Allocator, class V>
// src: PC_PDB_2019 0x140e32760
unsigned Find(const BSTArray<T, Allocator>& arArray, const V& arValue, unsigned aiStartIndex, const F& arFunctor) {
    unsigned found = ~0u;
    unsigned size = arArray.size;
    for (unsigned i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

template unsigned Find<EquippedItem, SearchEquippedItemsFunctor, BSTArrayHeapAllocator, EquippedItem>(
    const BSTArray<EquippedItem, BSTArrayHeapAllocator>&, const EquippedItem&, unsigned, const SearchEquippedItemsFunctor&);
}   // namespace f4m_140e32760

// @f4 0x140e327f0
namespace f4m_140e327f0 {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt18Stride28FromIndex(const BSTArrayHeapAllocator* entries, const uint32_t* key, uint32_t start) {
    const auto* base = reinterpret_cast<const BSTArrayBase*>(entries + 1);
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < base->size && result == UINT32_MAX; ++i) {
        const uint32_t* data = static_cast<const uint32_t*>(entries->data);
        if (data[static_cast<size_t>(i) * 10 + 6] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace f4m_140e327f0

// @f4 0x140e32840
namespace f4m_140e32840 {
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance { void* pObject; void* spInstanceData; };
struct BGSEquipIndex { unsigned int iIndex; };
class EquippedItem
{
public:
    bool operator>(const EquippedItem& arOther) const { return EquipIndex.iIndex > arOther.EquipIndex.iIndex; }
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    EquippedItemData* spData;
};
template <class T>
struct ArrayQuickSortFunctor
{
    int operator()(const T& a, const T& b) const
    {
        if (a > b)
            return 1;
        if (b > a)
            return -1;
        return 0;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::data)[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor);

// src: PC_PDB_2019 0x140e32840
template <>
unsigned int FindFirstGreaterEqualSorted<EquippedItem, ArrayQuickSortFunctor<EquippedItem>, BSTArrayHeapAllocator, EquippedItem>(const BSTArray<EquippedItem, BSTArrayHeapAllocator>& arArray, const EquippedItem& arKey, const ArrayQuickSortFunctor<EquippedItem>& arFunctor)
{

    int iFound = -1;
    int iLow = 0;
    if (arArray.size)
    {
        int iHigh = arArray.size - 1;
        while (iLow <= iHigh)
        {
            if (iFound != -1)
                return iFound;
            int iMid = iLow + ((iHigh - iLow) >> 1);
            int iResult = arFunctor(arKey, arArray[iMid]);
            if (iResult < 0)
                iHigh = iMid - 1;
            else if (iResult > 0)
                iLow = iMid + 1;
            else
            {
                iFound = iMid;
            }
        }
    }
    if (iFound != -1)
        return iFound;
    return iLow;
}
}   // namespace f4m_140e32840

// @f4 0x140e328d0
namespace f4m_140e328d0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template<class T>
struct ArrayQuickSortFunctor {
    bool operator()(const T& left, const T& right) const { return right > left; }
};
// The search itself; the caller has already cleared the exact-match flag.
template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }
    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh && iFound == -1) {
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        if (!arFunctor(arArray[iMid], arValue)) {
            if (arFunctor(arValue, arArray[iMid])) {
                iHigh = iMid - 1;
            } else {
                iFound = iMid;
                arbFoundExact = true;
            }
        } else {
            iLow = iMid + 1;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x140e328d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class TESBoundObject;
class BGSInstanceData;
class BGSEquipSlot;
class EquippedItemData;
struct BGSObjectInstance { TESBoundObject* object; BGSInstanceData* instanceData; };
class BGSEquipIndex { public: unsigned index; };
template<class T> class NiPointer { public: T* pointer; };
class EquippedItem {
public:
    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
    bool operator>(const EquippedItem& other) const { return EquipIndex.index > other.EquipIndex.index; }
};
typedef EquippedItem SearchKey;
typedef ArrayQuickSortFunctor<SearchKey> CompareKeys;
template unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>&, const SearchKey&, const CompareKeys&, bool&);
}   // namespace f4m_140e328d0

// @f4 0x140e32970
namespace f4m_140e32970 {
struct Node_140e32970 {
    char pad[0x1a];
    uint8_t type;
};

struct Entry_140e32970 {
    Node_140e32970* node;   // 0x00
    char pad[0x10];
    uint32_t id;            // 0x18
    uint32_t pad2;
    void* target;           // 0x20
};

struct EntryArray_140e32970 {
    Entry_140e32970* data;
    uint64_t cap;
    uint32_t size;

    Entry_140e32970* begin() { return size == 0 ? 0 : data; }
    Entry_140e32970* end() { return size == 0 ? 0 : data + size; }
};

struct Request_140e32970 {
    uint32_t kind;
    uint32_t id;
};

void FUN_140e6f680(void* target, uint32_t flags);
void FUN_140e79aa0(void* context, Request_140e32970* req);

int FUN_140e32970(EntryArray_140e32970* self, void** context)
{
    Entry_140e32970* it = self->begin();
    Entry_140e32970* last = self->end();
    for (; it != last; ++it) {
        void* ctx = *context;
        if (it->node->type == 0x2b) {
            FUN_140e6f680(it->target, 0);
            Request_140e32970 req;
            req.kind = 0;
            req.id = it->id;
            FUN_140e79aa0(ctx, &req);
        }
    }
    return 1;
}
}   // namespace f4m_140e32970

// @f4 0x140e32a10
namespace f4m_140e32a10 {
// Each element is tested against two values carried by the caller's context.
int FUN_140e32e10(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int FUN_140e32a10(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_140e32e10(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32a10

// @f4 0x140e32a90
namespace f4m_140e32a90 {
// FUN_140e32a90: visits every ref-counted entry of an array with a visitor,
// stopping at the first result other than 1 (continue).

struct RefCounted
{
	void* vtable;
	uint32_t refCount;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* a_object) : object(a_object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	NiPointer(const NiPointer& a_rhs) : object(a_rhs.object)
	{
		if (object)
			_InterlockedIncrement((long*)&object->refCount);
	}

	~NiPointer()
	{
		if (object && _InterlockedDecrement((long*)&object->refCount) == 0)
			object = 0;
	}

	T* object;
};

struct EntryArray
{
	struct iterator
	{
		iterator(RefCounted** a_ptr) : ptr(a_ptr) {}
		bool operator!=(const iterator& a_rhs) const { return ptr != a_rhs.ptr; }
		iterator& operator++() { ++ptr; return *this; }
		RefCounted* operator*() const { return *ptr; }

		RefCounted** ptr;
	};

	iterator begin() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data); }
	iterator end() { return iterator(size == 0 ? 0 : (RefCounted**)allocator.data + size); }

	BSTArrayHeapAllocator allocator;
	uint32_t size;
};

uint32_t FUN_140e31cd0(void* visitor, NiPointer<RefCounted> entry);

uint32_t FUN_140e32a90(EntryArray* entries, void* visitor)
{
	uint32_t result = 1;
	for (EntryArray::iterator it = entries->begin(), last = entries->end(); it != last; ++it) {
		result = [&it, visitor]() { return FUN_140e31cd0(visitor, NiPointer<RefCounted>(*it)); }();
		if (result != 1)
			break;
	}
	return result;
}
}   // namespace f4m_140e32a90

// @f4 0x140e32b30
namespace f4m_140e32b30 {
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseAttempts) throw();  // BSSpinLock::Lock (spins, then yields)

// Holds a spin lock for its lifetime; the last release of the owning thread clears the owner first.
class BSAutoSpinLock {
public:
    explicit BSAutoSpinLock(BSSpinLock* lock) : lock(lock) { FUN_1400244d0(lock, 0); }
    ~BSAutoSpinLock()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0) {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

    BSSpinLock* lock;
};

extern BSSpinLock DAT_1458d0658;  // the lock these calls share

// src: reasoned name. The object whose part at +0x18 is worked on under the lock.
struct LockedPartOwner {
    char unk00[0x18];
    char part[8];  // 18
};

void FUN_140e32a90(void* part, void* argument) throw();  // the work done under the lock

// src: reasoned name (one instance of a template). Runs 0x1409c7060 on the part at +0x18 with the argument while
// holding the shared lock.
void FUN_140e32b30(LockedPartOwner* owner, void* argument)
{
    BSAutoSpinLock locker(&DAT_1458d0658);
    FUN_140e32a90(owner->part, argument);
}
}   // namespace f4m_140e32b30

// @f4 0x140e32ba0
namespace f4m_140e32ba0 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140e33960(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140e32ba0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140e33960(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32ba0

// @f4 0x140e32c10
namespace f4m_140e32c10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e32c10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e32c10* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e32c10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e32c10 {
    explicit ReadLockGuard140e32c10(ReadWriteLock140e32c10* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e32c10() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e32c10* lock;
};

struct Collection140e32c10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e32c10 lock;  // 78

    void FUN_140e32c10(void* argument);
};
// Work on the items with `argument`.
void FUN_140e32ba0(void* items, void* argument) throw();

// Run FUN_140e32ba0 on the items under the read lock.
void Collection140e32c10::FUN_140e32c10(void* argument)
{
    ReadLockGuard140e32c10 guard(&lock);
    FUN_140e32ba0(items, argument);
}
}   // namespace f4m_140e32c10

// @f4 0x140e32c60
namespace f4m_140e32c60 {
// A 16-byte element; its fields are not used by this function.
struct Entry {
    uint64_t field_00;
    uint64_t field_08;
};

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct EntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* begin() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data); }
    Entry* end() const { return base.size == 0 ? 0 : static_cast<Entry*>(allocator.data) + base.size; }
};

uint32_t FUN_140e33a70(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140e32c60(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140e33a70(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32c60

// @f4 0x140e32cd0
namespace f4m_140e32cd0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e32cd0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e32cd0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e32cd0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e32cd0 {
    explicit ReadLockGuard140e32cd0(ReadWriteLock140e32cd0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e32cd0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e32cd0* lock;
};

struct Collection140e32cd0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e32cd0 lock;  // 78

    void FUN_140e32cd0(void* argument);
};
// Work on the items with `argument`.
void FUN_140e32c60(void* items, void* argument) throw();

// Run FUN_140e32c60 on the items under the read lock.
void Collection140e32cd0::FUN_140e32cd0(void* argument)
{
    ReadLockGuard140e32cd0 guard(&lock);
    FUN_140e32c60(items, argument);
}
}   // namespace f4m_140e32cd0

// @f4 0x140e32d20
namespace f4m_140e32d20 {
struct Form_140e32d20;

struct ItemStack_140e32d20
{
    Form_140e32d20* form;
    uint64_t state;
};

struct StackArray_140e32d20 : BSTArrayHeapAllocator, BSTArrayBase
{
    ItemStack_140e32d20* begin() { if (size == 0) return 0; return static_cast<ItemStack_140e32d20*>(data); }
    ItemStack_140e32d20* end() { if (size == 0) return 0; return static_cast<ItemStack_140e32d20*>(data) + size; }
    int FUN_140e32d20(struct VisitState_140e32d20* visitor);
};

struct ItemRequirements_140e32d20
{
    char pad00[8];
    uint32_t expected;                // 0x08
};

struct VisitState_140e32d20
{
    ItemRequirements_140e32d20* required;
    bool found;                     // 0x08
};

bool FUN_1401a6c20(const ItemStack_140e32d20* stack, unsigned index);
bool FUN_14071e0c0(Form_140e32d20* a, uint32_t b);

int StackArray_140e32d20::FUN_140e32d20(VisitState_140e32d20* visitor)
{
    ItemStack_140e32d20* it = begin();
    ItemStack_140e32d20* last = end();
    int result = 1;
    for (; it != last; ++it)
    {
        if (!FUN_1401a6c20(it, 0) && visitor->required->expected)
            FUN_14071e0c0(it->form, visitor->required->expected);
        result = visitor->found == 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140e32d20

// @f4 0x140e32dc0
namespace f4m_140e32dc0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140e32dc0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140e32dc0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140e32dc0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140e32dc0 {
    explicit ReadLockGuard140e32dc0(ReadWriteLock140e32dc0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140e32dc0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140e32dc0* lock;
};

struct Collection140e32dc0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140e32dc0 lock;  // 78

    void FUN_140e32dc0(void* argument);
};
// Work on the items with `argument`.
void FUN_140e32d20(void* items, void* argument) throw();

// Run FUN_140e32d20 on the items under the read lock.
void Collection140e32dc0::FUN_140e32dc0(void* argument)
{
    ReadLockGuard140e32dc0 guard(&lock);
    FUN_140e32d20(items, argument);
}
}   // namespace f4m_140e32dc0

// @f4 0x140e32e10
namespace f4m_140e32e10 {
struct ItemList;
struct Key;

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    ItemList** begin() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data); }
    ItemList** end() const { return base.size == 0 ? 0 : static_cast<ItemList**>(allocator.data) + base.size; }
};

struct ItemList {
    void* field_00[4];
    ItemArray entries;
    uint32_t flags;
    uint32_t field_3c;
    Key* key;

    bool IsNotFlagged() const { return ((~(flags >> 1)) & 1) != 0; }
};

// Checks each child recursively until one returns something other than 1.
uint32_t FUN_140e32e10(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_140e32e10(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_140e32e10

// @f4 0x140e32ee0
namespace f4m_140e32ee0 {
extern bool FUN_1401a6c20(const void* item, uint32_t stackIndex);
extern bool FUN_14071e0c0(void* form, uint32_t packageObjectType);

struct ContainerObject
{
    uint32_t uiCount;
    void* pObject;
};

struct InventoryStack
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t uiCount;
};

struct InventoryItem
{
    void* pObject;
    InventoryStack* pStack;
};

struct PackageTarget
{
    uint64_t unk00;
    uint32_t uiObjectType;
};

struct VisitorState
{
    PackageTarget* pTarget;
    bool bFound;
};

struct ContainerVisitor
{
    InventoryItem* pItem;
    VisitorState* pState;

    uint32_t operator()(ContainerObject* pObject) const
    {
        uint32_t result = 1;
        if (pObject)
        {
            InventoryItem* item = pItem;
            uint32_t count = pObject->uiCount;
            item->pObject = pObject->pObject;
            InventoryStack* stack = item->pStack;
            if (stack)
            {
                if (count < 1)
                    count = 1;
                stack->uiCount = count;
            }

            InventoryItem* checkItem = pItem;
            VisitorState* state = pState;
            if (!FUN_1401a6c20(checkItem, 0))
            {
                uint32_t objectType = state->pTarget->uiObjectType;
                if (objectType != 0)
                {
                    FUN_14071e0c0(checkItem->pObject, objectType);
                }
            }
            result = state->bFound == false ? 1 : 0;
        }
        return result;
    }
};

struct TESContainer
{
    void* pVtable;
    ContainerObject** pContainerObjectsA;
    uint32_t uiNumContainerObjects;

    uint32_t FUN_140e32ee0(const ContainerVisitor& arFunc);
};

// src: PC_PDB_2019 0x140e32ee0
uint32_t TESContainer::FUN_140e32ee0(const ContainerVisitor& arFunc)
{
    uint32_t result = 1;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        result = arFunc(pContainerObjectsA[i]);
        if (result != 1)
            i = uiNumContainerObjects;
    }
    return result;
}
}   // namespace f4m_140e32ee0

// @f4 0x140e32fb0
namespace f4m_140e32fb0 {
struct Inner {
    uint8_t field_00[0x20];
    uint32_t limit;
};

struct Target {
    void* field_00;
    Inner* inner;
};

struct Record {
    uint32_t count;
    uint32_t field_04;
    void* source;
};

struct RecordList {
    uint64_t field_00;
    Record** data;
    uint32_t size;
};

struct Holder {
    Target* target;
    void* owner;
};

uint32_t FUN_140e33a70(void* owner, Target* target);

// Applies one record to the holder's target; a missing record succeeds.
inline uint32_t ApplyRecord(Record* record, Holder* holder)
{
    uint32_t result = 1;
    if (record) {
        Target* target = holder->target;
        uint32_t count = record->count;
        target->field_00 = record->source;
        if (target->inner)
            target->inner->limit = count < 1 ? 1 : count;
        result = FUN_140e33a70(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140e32fb0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140e32fb0
