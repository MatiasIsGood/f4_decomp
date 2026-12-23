// src/f4staging/f4blk_141040000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x141047240
namespace f4m_141047240 {
// A 16-byte element: a floating-point amount and the value it belongs to.  Which of the two members is the
// floating-point one is not known; the copy loop only shows that one of them is.
struct Item {
    Item(const Item& other) : amount(other.amount), value(other.value) {}

    float amount;
    uint64_t value;
};

// Array that keeps its first elements inside itself and moves to the heap when it grows past them.
// src: modding community (BSTSmallArray layout)
struct SmallArray {
    void FUN_141047240(uint32_t index, uint32_t count, const Item& value);

    Item* GetData() { return local ? reinterpret_cast<Item*>(&storage) : storage.heap; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union Storage {
        Item* heap;
        uint64_t inlineItems;
    } storage;
};

// Constructs count copies of a value starting at an index.
void SmallArray::FUN_141047240(uint32_t index, uint32_t count, const Item& value)
{
    Item* item = &GetData()[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (item) Item(value);
        ++item;
    }
}
}   // namespace f4m_141047240

// @f4 0x141047310
namespace f4m_141047310 {
class ScrapHeap;
class CombatInventoryItem;
template<class T, class U>
struct BSTTuple {
    T first;
    U second;
    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};
typedef BSTTuple<float, CombatInventoryItem*> Entry;

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P0>
    void ConstructItems(unsigned, unsigned, P0);
};

template<> template<>
// src: PC_PDB_2019 0x141047310
void BSTArray<Entry, BSScrapArrayAllocator>::ConstructItems<const Entry&>(
    unsigned aiStartIndex, unsigned aiCount, const Entry& aP0)
{
    Entry* next = static_cast<Entry*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) Entry(aP0);
}
}   // namespace f4m_141047310

// @f4 0x141047510
namespace f4m_141047510 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_141047510(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_141047510

// @f4 0x141047560
namespace f4m_141047560 {
class ActorValueInfo;
class CombatInventoryResourceManager {
public:
    struct ActorValueEntry {
        ActorValueInfo* actorValue;
        unsigned char resourceData[16];
    };
};

class ScrapHeap;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

struct FindResourceFunctor {
    bool operator()(const CombatInventoryResourceManager::ActorValueEntry& entry,
                    const CombatInventoryResourceManager::ActorValueEntry& value) const {
        return entry.actorValue == value.actorValue;
    }
};

template <class Item, class Predicate, class Allocator, class Value>
// src: PC_PDB_2019 0x141047560
unsigned int Find(const BSTArray<Item, Allocator>& arArray, const Value& arValue,
                  unsigned int aiStartIndex, const Predicate& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(arArray[i], arValue))
            found = i;
    }
    return found;
}

typedef CombatInventoryResourceManager::ActorValueEntry ResourceEntry;
template unsigned int Find<ResourceEntry, FindResourceFunctor, BSScrapArrayAllocator, ResourceEntry>(
    const BSTArray<ResourceEntry, BSScrapArrayAllocator>&, const ResourceEntry&,
    unsigned int, const FindResourceFunctor&);
}   // namespace f4m_141047560

// @f4 0x1410475b0
namespace f4m_1410475b0 {
class TESForm;
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};

class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !_InterlockedDecrement(&data->refCount))
            delete data;
    }
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

class CombatInventoryItem {
public:
    unsigned char base[16];
    BGSObjectInstance Item;
};

class CombatEquippedItem {
public:
    CombatInventoryItem* item;
    unsigned char state[8];
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct FindEquippedItemFunctor2 {
    bool operator()(const CombatEquippedItem& equipped, const BGSObjectInstance& value) const {
        BGSObjectInstance instance(equipped.item->Item);
        const bool equal = value.pObject == instance.pObject && value.spInstanceData == instance.spInstanceData;
        return equal;
    }
};

template <class T, class Functor, class Allocator, class V>
unsigned int Find(const BSTArray<T, Allocator>&, const V&, unsigned int, const Functor&);

// src: PC_PDB_2019 0x1410475b0
template <>
unsigned int Find<CombatEquippedItem, FindEquippedItemFunctor2, BSTArrayHeapAllocator, BGSObjectInstance>(
    const BSTArray<CombatEquippedItem, BSTArrayHeapAllocator>& arArray,
    const BGSObjectInstance& arValue, unsigned int aiStartIndex, const FindEquippedItemFunctor2& arFunctor)
{
    unsigned int found = ~0u;
    const unsigned int size = arArray.size;
    for (unsigned int i = aiStartIndex; i < size && found == ~0u; ++i) {
        if (arFunctor(static_cast<const CombatEquippedItem*>(arArray.data)[i], arValue))
            found = i;
    }
    return found;
}
}   // namespace f4m_1410475b0

// @f4 0x141047680
namespace f4m_141047680 {
struct SearchEntry
{
    void* value;
    uint8_t unknown008[0x8];
};

struct SearchArray
{
    SearchEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct SearchValue
{
    void* value;
};

int FUN_141047680(SearchArray* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_141047680

// @f4 0x1410476d0
namespace f4m_1410476d0 {
class ScrapHeap;
class CombatInventoryItem;

// src: PC_PDB_2019 BSTTuple<float,CombatInventoryItem *>
template <class FirstType, class SecondType>
struct BSTTuple {
    FirstType First;
    SecondType Second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    unsigned int GetSize() const { return size; }

    const T& operator[](unsigned int index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

typedef BSTTuple<float, CombatInventoryItem*> CombatInventoryEntry;
typedef int (*CompareCombatInventoryEntries)(const CombatInventoryEntry&, const CombatInventoryEntry&);

// src: PC_PDB_2019 0x1410476d0
template <class T, class Compare, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
    const Key& arValue, const Compare& arFunctor);

template <>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<CombatInventoryEntry, BSScrapArrayAllocator>& arArray,
    const CombatInventoryEntry& arValue, const CompareCombatInventoryEntries& arFunctor) {
    int match = -1;
    int lower = 0;
    const unsigned int count = arArray.GetSize();
    if (count == 0) {
        match = lower;
    } else {
        int upper = count - 1;
        while (lower <= upper && match == -1) {
            int middle = lower + ((upper - lower) >> 1);
            int comparison = arFunctor(arValue, arArray[middle]);
            if (comparison > 0) {
                lower = middle + 1;
            } else if (comparison < 0) {
                upper = middle - 1;
            } else {
                match = middle;
            }
        }
        if (match == -1)
            match = lower;
    }

    return match;
}
}   // namespace f4m_1410476d0

// @f4 0x141047770
namespace f4m_141047770 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

class ScrapHeap;

// The block of a BSTArray that lives on a scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* m_pHeap;
    void* m_pData;
    uint32_t m_uiCapacity;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->m_pData)[auiIndex]; }
};

template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray,
                                                           const Value& arValue,
                                                           const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }

    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }


        const int iMid = iLow + ((iHigh - iLow) >> 1);
        const int comparison = arFunctor(arValue, arArray[iMid]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }

    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor,
                                         bool& arbFoundExact);

class CombatInventoryItem;

typedef BSTTuple<float, CombatInventoryItem*> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);

// Returns the insertion index and reports whether the value is already present.
// src: PC_PDB_2019 0x141047770
template <>
unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSScrapArrayAllocator, SearchKey>(
    const BSTArray<SearchKey, BSScrapArrayAllocator>& arArray,
    const SearchKey& arValue,
    const CompareKeys& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}
}   // namespace f4m_141047770

// @f4 0x141047810
namespace f4m_141047810 {
// addr: 0x141047810
// src: Fallout 4 PC_PDB_2019 0x141047810 (FindFirstGreaterEqualSorted, BSTTuple of float and CombatInventoryItem pointer, TupleUtils::FirstObjectSortingFunctor, BSTSmallArrayHeapAllocator of 2048 bytes)

class CombatInventoryItem;

// BSTTuple<float, CombatInventoryItem*>
struct CombatItemTuple_141047810 {
    float first;
    CombatInventoryItem* second;
};

// BSTArray<BSTTuple<float, CombatInventoryItem*>, BSTSmallArrayHeapAllocator<2048>>
struct CombatItemArray_141047810 {
    uint32_t capacity;  // the high bit set: the items are in the local buffer
    uint32_t pad04;
    union {
        CombatItemTuple_141047810* heap;
        unsigned char local[2048];
    } storage;
    uint32_t size;

    const CombatItemTuple_141047810& operator[](uint32_t auiIndex) const
    {
        return (capacity & 0x80000000u ? reinterpret_cast<const CombatItemTuple_141047810*>(storage.local)
                                       : storage.heap)[auiIndex];
    }
};

// TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>: compares the first members.
struct CombatItemCompare_141047810 {
};

// Binary search of a sorted array: the index of an element equal to the value,
// else the index where the value would be inserted.
unsigned int FUN_141047810(const CombatItemArray_141047810& arArray, const CombatItemTuple_141047810& arValue,
                           const CombatItemCompare_141047810& arFunctor)
{
    int iFound = -1;
    if (arArray.size == 0) {
        iFound = 0;
    } else {
        int iHigh = static_cast<int>(arArray.size) - 1;
        int iLow = 0;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = ((iHigh - iLow) >> 1) + iLow;
            const CombatItemTuple_141047810& kElement = arArray[iMid];
            int iResult;
            if (arValue.first > kElement.first) {
                iResult = 1;
            } else if (kElement.first > arValue.first) {
                iResult = -1;
            } else {
                iResult = 0;
            }
            if (iResult <= 0) {
                if (iResult < 0) {
                    iHigh = iMid - 1;
                } else {
                    iFound = iMid;
                }
            } else {
                iLow = iMid + 1;
            }
        }
        if (iFound == -1) {
            iFound = iLow;
        }
    }
    return iFound;
}
}   // namespace f4m_141047810

// @f4 0x1410478a0
namespace f4m_1410478a0 {
// The small-buffer allocator: a 31-bit capacity, a flag for the in-place buffer, then the buffer.  src: PC_PDB_2019 (names)
class BSTSmallArrayHeapAllocatorCore {
public:
    const void* QBuffer() const { return uiUsingInternalBuffer ? &pBuffer : pBuffer; }

    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    void* pBuffer;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }

    union {
        BSTSmallArrayHeapAllocatorCore Core;
        char cStorage[N + sizeof(uint64_t)];
    } ExtendedBuffer;
};
class CombatInventoryItem;
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};
namespace TupleUtils {
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef T value_type;
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(Allocator::QBuffer())[auiIndex]; }
};

template <class T, class F, class Allocator, class K>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const K& arKey, const F& arFunctor, bool& arbFoundExact);

template <class Array, class K, class F>
static inline int SearchRange(const Array& array, const K& key, const F& compare,
                              int low, int high, unsigned int& found, bool& foundExact)
{
    while (low <= high)
    {
        if (found != (unsigned int)-1)
            return low;
        int mid = low + ((high - low) >> 1);
        const typename Array::value_type& elem = array[mid];
        if (!compare(elem, key)) {
            if (compare(key, elem))
                high = mid - 1;
            else {
                found = mid;
                foundExact = true;
            }
        } else
            low = mid + 1;
    }
    return low;
}

// src: PC_PDB_2019 0x1410478a0
template <>
unsigned int FindFirstGreaterEqualSorted<BSTTuple<float, CombatInventoryItem*>, TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>, BSTSmallArrayHeapAllocator<2048>, BSTTuple<float, CombatInventoryItem*>>(const BSTArray<BSTTuple<float, CombatInventoryItem*>, BSTSmallArrayHeapAllocator<2048>>& arArray, const BSTTuple<float, CombatInventoryItem*>& arKey, const TupleUtils::FirstObjectSortingFunctor<float, CombatInventoryItem*>& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iLow = 0;
    unsigned int uiResult = (unsigned int)-1;
    int iHigh = arArray.size;
    if (!iHigh)
        uiResult = iLow;
    else {
        --iHigh;
        iLow = SearchRange(arArray, arKey, arFunctor, iLow, iHigh, uiResult, arbFoundExact);
        if (uiResult == (unsigned int)-1)
            uiResult = iLow;
    }
    return uiResult;
}
}   // namespace f4m_1410478a0

// @f4 0x141047940
namespace f4m_141047940 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T* GetData() const { return static_cast<const T*>(this->data); }
};

class CombatInventoryItem;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Functor, class Allocator, class Value>
__forceinline unsigned int FindFirstGreaterEqualSortedImpl(const BSTArray<T, Allocator>& arArray,
                                                           const Value& arValue,
                                                           const Functor& arFunctor,
                                                           bool& arbFoundExact)
{
    int iFound = -1;
    int iLow = 0;
    if (arArray.QEmpty()) {
        return iLow;
    }

    int iHigh = arArray.QSize() - 1;
    while (iLow <= iHigh) {
        if (iFound != -1) {
            return iFound;
        }

        const T* items = arArray.GetData();
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        const int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }

    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray,
                                         const Value& arValue,
                                         const Functor& arFunctor);

typedef NiPointer<CombatInventoryItem> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);

// Returns the index of an equal value or the insertion index.
// src: PC_PDB_2019 0x141047940
template <>
unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arArray,
    const SearchKey& arValue,
    const CompareKeys& arFunctor)
{
    bool foundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, foundExact);
}
}   // namespace f4m_141047940

// @f4 0x1410479e0
namespace f4m_1410479e0 {
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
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
    while (iLow <= iHigh) {
        if (iFound != -1) return iFound;
        const T* items = static_cast<const T*>(arArray.data);
        const int iMid = iLow + ((iHigh - iLow) >> 1);
        int comparison = arFunctor(arValue, items[static_cast<uint32_t>(iMid)]);
        if (comparison > 0) {
            iLow = iMid + 1;
        } else if (comparison < 0) {
            iHigh = iMid - 1;
        } else {
            iFound = iMid;
            arbFoundExact = true;
        }
    }
    if (iFound != -1) {
        return iFound;
    }
    return iLow;
}

// Finds the place of a value in a sorted array: the index of an equal item when there is one, otherwise the index
// of the first greater item.
// src: PC_PDB_2019 0x1410479e0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


class CombatInventoryItem;
template<class T> class NiPointer { public: T* ptr; };
typedef NiPointer<CombatInventoryItem> SearchKey;
typedef int (*CompareKeys)(const SearchKey&, const SearchKey&);
template <> unsigned int FindFirstGreaterEqualSorted<SearchKey, CompareKeys, BSTArrayHeapAllocator, SearchKey>(
    const BSTArray<SearchKey, BSTArrayHeapAllocator>& arr, const SearchKey& key, const CompareKeys& cmp, bool& found) {
    found = false;
    return FindFirstGreaterEqualSortedImpl(arr, key, cmp, found);
}
}   // namespace f4m_1410479e0

// @f4 0x141047a90
namespace f4m_141047a90 {
struct Entry16 {
    uint64_t unk00;
    uint64_t unk08;
};

// Walks the items of an EntryArray.
class EntryIterator {
public:
    EntryIterator() : position(0) {}
    Entry16& operator*() const { return *position; }
    EntryIterator& operator++() {
        ++position;
        return *this;
    }
    bool operator!=(const EntryIterator& other) const { return position != other.position; }

    Entry16* position;
};

struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    EntryIterator begin() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry16*>(data);
        }
        return it;
    }
    EntryIterator end() {
        EntryIterator it;
        if (size) {
            it.position = static_cast<Entry16*>(data) + size;
        }
        return it;
    }
};

// What each entry visit gets: a result flag, the entry and the caller's context.
struct EntryVisit {
    bool* result;
    Entry16* entry;
    void* context;
};

void FUN_141048620(Entry16* entry, EntryVisit* visit);

// Visits every entry with context; always succeeds.
uint32_t FUN_141047a90(EntryArray* entries, void* context) {
    for (Entry16& entry : *entries) {
        bool result = false;
        EntryVisit visit = { &result, &entry, context };
        FUN_141048620(&entry, &visit);
    }
    return 1;
}
}   // namespace f4m_141047a90

// @f4 0x141047b10
namespace f4m_141047b10 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141047b10 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock141047b10* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock141047b10* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141047b10 {
    explicit ReadLockGuard141047b10(ReadWriteLock141047b10* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard141047b10() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock141047b10* lock;
};

struct Collection141047b10 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141047b10 lock;  // 78

    void FUN_141047b10(void* argument);
};
// Work on the items with `argument`.
void FUN_141047a90(void* items, void* argument) throw();

// Run FUN_141047a90 on the items under the read lock.
void Collection141047b10::FUN_141047b10(void* argument)
{
    ReadLockGuard141047b10 guard(&lock);
    FUN_141047a90(items, argument);
}
}   // namespace f4m_141047b10

// @f4 0x141047b60
namespace f4m_141047b60 {
// Each element is tested against two values carried by the caller's context.
int FUN_141047e40(void* element, void* first, void* second);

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
int FUN_141047b60(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_141047e40(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141047b60

// @f4 0x141047be0
namespace f4m_141047be0 {
// src: PC_PDB_2019 0x141047be0

namespace BSContainer {
    enum ForEachResult {
        STOP = 0,
        CONTINUE = 1
    };
}

class TBO_InstanceData;
class CombatInventoryItem;

struct RefCountedBase {
    void** vtbl;                // 0x00
    volatile long refCount;     // 0x08
};

template <class T>
class BSTSmartPointer {
public:
    T* ptr;
    ~BSTSmartPointer() throw()
    {
        T* p = ptr;
        if (p && _InterlockedDecrement(&((RefCountedBase*)p)->refCount) == 0)
            ((void (*)(RefCountedBase*, int))((RefCountedBase*)p)->vtbl[0])((RefCountedBase*)p, 1);
    }
};

class BGSObjectInstance {
public:
    void* pObject;                                        // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;     // 0x08
    BGSObjectInstance(BGSObjectInstance const&);
};

struct CombatItem {
    char pad00[0x10];
    BGSObjectInstance instance;   // 0x10
};

struct LambdaFunctor {
    CombatInventoryItem** out;        // 0x00
    BGSObjectInstance const* target;  // 0x08
};

struct ItemRef {
    CombatItem* p;
    void* dummy;
};

template <class T, class Allocator>
class BSTArrayT : public Allocator, public BSTArrayBase {
public:
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }
};

BSContainer::ForEachResult FUN_141047be0(
    BSTArrayT<BSTSmartPointer<CombatInventoryItem>, BSTArrayHeapAllocator> const* self,
    LambdaFunctor const& functor)
{
    BSTSmartPointer<CombatInventoryItem>* it = self->begin();
    BSTSmartPointer<CombatInventoryItem>* last = self->end();
    BSContainer::ForEachResult result = BSContainer::CONTINUE;
    ItemRef cur;
    for (; it != last; ++it) {
        cur.p = (CombatItem*)it->ptr;
        {
            BGSObjectInstance tmp(cur.p->instance);
            unsigned int eq = (functor.target->pObject == tmp.pObject &&
                       functor.target->spInstanceData.ptr == tmp.spInstanceData.ptr) ? 1u : 0u;
            *functor.out = (*(unsigned char*)&eq) ? (CombatInventoryItem*)cur.p : 0;
        }
        result = (*functor.out == 0) ? BSContainer::CONTINUE : BSContainer::STOP;
        if (result != BSContainer::CONTINUE)
            break;
    }
    return result;
}
}   // namespace f4m_141047be0

// @f4 0x141047cc0
namespace f4m_141047cc0 {
struct Elem_141047cc0 { void* a; void* b; };

struct Arg_141047cc0 {
    void* first;
    char second[8];
};

struct Functor_141047cc0 {
    char* flag;
    Elem_141047cc0* elem;
    void* first;
    void* second;
};

void FUN_1410488a0(Elem_141047cc0* elem, Functor_141047cc0* f);

struct List_141047cc0 {
    Elem_141047cc0* data;
    uint64_t pad08;
    uint32_t size;

    Elem_141047cc0* begin() { return size == 0 ? 0 : data; }
    Elem_141047cc0* end() { return size == 0 ? 0 : data + size; }
};

int FUN_141047cc0(List_141047cc0* list, Arg_141047cc0* arg)
{
    Elem_141047cc0* it = list->begin();
    Elem_141047cc0* last = list->end();
    for (; it != last; ++it) {
        char flag = 0;
        Functor_141047cc0 f;
        f.flag = &flag;
        f.elem = it;
        f.first = arg->first;
        f.second = arg->second;
        FUN_1410488a0(it, &f);
    }
    return 1;
}
}   // namespace f4m_141047cc0

// @f4 0x141047d60
namespace f4m_141047d60 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock141047d60 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock141047d60* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock141047d60* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard141047d60 {
    explicit ReadLockGuard141047d60(ReadWriteLock141047d60* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard141047d60() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock141047d60* lock;
};

struct Collection141047d60 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock141047d60 lock;  // 78

    void FUN_141047d60(void* argument);
};
// Work on the items with `argument`.
void FUN_141047cc0(void* items, void* argument) throw();

// Run FUN_141047cc0 on the items under the read lock.
void Collection141047d60::FUN_141047d60(void* argument)
{
    ReadLockGuard141047d60 guard(&lock);
    FUN_141047cc0(items, argument);
}
}   // namespace f4m_141047d60

// @f4 0x141047db0
namespace f4m_141047db0 {
// Each element is tested against two values carried by the caller's context.
int FUN_1410484e0(void* element, void* first, void* second);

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
int FUN_141047db0(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = FUN_1410484e0(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_141047db0

// @f4 0x141047e40
namespace f4m_141047e40 {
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
uint32_t FUN_141047e40(ItemList* list, void* arg, Key** keyRef)
{
    if (list->entries.base.size != 0) {
        if (list->IsNotFlagged()) {
            uint32_t result = 1;
            for (ItemList* item : list->entries) {
                result = FUN_141047e40(item, arg, keyRef);
                if (result != 1)
                    break;
            }
            return result;
        }
        return 1;
    }
    return list->key != *reinterpret_cast<Key**>(*keyRef);
}
}   // namespace f4m_141047e40

// @f4 0x141047f10
namespace f4m_141047f10 {
struct Stack_141047f10 {
    uint8_t pad00[0x20];
    uint32_t uiCount;
};

struct InventoryItem_141047f10 {
    void* pObject;
    Stack_141047f10* pStacks;
};

struct ContainerObject_141047f10 {
    uint32_t uiCount;
    void* pObject;
};

struct Object_141047f10 {
    void* pFirst;
    void* pSecond;
};

struct Func_141047f10 {
    InventoryItem_141047f10* pItem;
    Object_141047f10* pPair;
};

struct StackFunc_141047f10 {
    bool* pFlag;
    InventoryItem_141047f10* pItem;
    void* pFirst;
    void** pSecond;
};

struct Holder_141047f10 {
    void* vtbl;
    ContainerObject_141047f10** pContainerObjectsA;
    uint32_t uiNumContainerObjects;
};

void FUN_1410488a0(InventoryItem_141047f10*, StackFunc_141047f10*);

// src: PC_PDB_2019 0x141047f10
uint32_t FUN_141047f10(Holder_141047f10* self, const Func_141047f10& arFunc)
{
    for (uint32_t i = 0; i < self->uiNumContainerObjects; ++i) {
        ContainerObject_141047f10* obj = self->pContainerObjectsA[i];
        if (obj) {
            uint32_t count = obj->uiCount;
            InventoryItem_141047f10* item = arFunc.pItem;
            item->pObject = obj->pObject;
            Stack_141047f10* stack = item->pStacks;
            if (stack) {
                stack->uiCount = count < 1 ? 1 : count;
            }
            Object_141047f10* pair = arFunc.pPair;
            InventoryItem_141047f10* target = arFunc.pItem;
            void* first = pair->pFirst;
            bool flag = false;
            StackFunc_141047f10 f;
            f.pFlag = &flag;
            f.pFirst = first;
            f.pSecond = &pair->pSecond;
            f.pItem = target;
            FUN_1410488a0(target, &f);
        }
    }
    return 1;
}
}   // namespace f4m_141047f10

// @f4 0x141047fd0
namespace f4m_141047fd0 {
struct SubState
{
	uint8_t  unk00[0x20];
	uint32_t count;  // 20
};

struct VisitTarget;
struct VisitExtra;

// Arguments handed to the target's visit.
struct VisitArgs
{
	bool*        done;    // 00
	VisitTarget* target;  // 08
	VisitExtra*  extra;   // 10
};

struct VisitTarget
{
	void FUN_141048620(VisitArgs& a_args);

	void*     current;  // 00
	SubState* sub;      // 08
};

struct VisitContext
{
	VisitTarget* target;  // 00
	VisitExtra*  extra;   // 08
};

struct SourceItem
{
	uint32_t count;  // 00
	uint32_t pad04;  // 04
	void*    value;  // 08
};

// src: reasoned - for every item: make it current on the target (count at least 1), then let the target visit it.
struct SourceItemArray
{
	uint32_t FUN_141047fd0(VisitContext& a_context);

	uint64_t     unk00;  // 00
	SourceItem** items;  // 08
	uint32_t     count;  // 10
};

uint32_t SourceItemArray::FUN_141047fd0(VisitContext& a_context)
{
	for (uint32_t i = 0; i < count; ++i) {
		SourceItem* item = items[i];
		if (item) {
			uint32_t itemCount = item->count;
			VisitTarget* target = a_context.target;
			target->current = item->value;
			if (target->sub)
				target->sub->count = itemCount < 1 ? 1 : itemCount;
			bool done = false;
			VisitArgs args = { &done, a_context.target, a_context.extra };
			a_context.target->FUN_141048620(args);
		}
	}
	return 1;
}
}   // namespace f4m_141047fd0
