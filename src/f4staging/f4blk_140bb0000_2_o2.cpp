// src/f4staging/f4blk_140bb0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x140bb20d0
namespace f4m_140bb20d0 {
struct Entry
{
    void* value;
    uint8_t unknown008[0x28];
    uint8_t key;
};

struct Collection
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Key
{
    void* value;
    uint8_t key;
};

int FUN_140bb20d0(Collection* object, Key* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (; startIndex < count; ++startIndex)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value &&
            object->entries[startIndex].key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140bb20d0

// @f4 0x140bb2130
namespace f4m_140bb2130 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

class ScrapHeap;

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator>
template <>
class BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<uint32_t, float>, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>, BSScrapArrayAllocator, BSTTuple<uint32_t, float>>(BSTArray<BSTTuple<uint32_t, float>, BSScrapArrayAllocator>& array, BSTTuple<uint32_t, float>& key, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<uint32_t, float>& item = static_cast<BSTTuple<uint32_t, float>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140bb2130

// @f4 0x140bb21b0
namespace f4m_140bb21b0 {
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

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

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
// src: PC_PDB_2019 0x140bb21b0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


typedef BSTTuple<unsigned int, float> KeyAndValue;

template unsigned int FindFirstGreaterEqualSorted<KeyAndValue, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSScrapArrayAllocator, KeyAndValue>(
    const BSTArray<KeyAndValue, BSScrapArrayAllocator>&, const KeyAndValue&, const TupleUtils::FirstObjectSortingFunctor<unsigned int, float>&, bool&);
}   // namespace f4m_140bb21b0

// @f4 0x140bb2250
namespace f4m_140bb2250 {
// A pair of values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray;

// BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator>
template <>
class BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase {
};

namespace TupleUtils {
// Orders two pairs by their first values.  src: modding community (Buffout 4 PDB)
template <class T1, class T2>
struct FirstObjectSortingFunctor {
    int32_t operator()(const BSTTuple<T1, T2>& a, const BSTTuple<T1, T2>& b) const
    {
        if (a.first > b.first) {
            return 1;
        }
        if (b.first > a.first) {
            return -1;
        }
        return 0;
    }
};
}

// FindFirstGreaterEqualSorted  // src: modding community (Buffout 4 PDB)
template <class T, class Functor, class Allocator, class Key>
uint32_t FindFirstGreaterEqualSorted(BSTArray<T, Allocator>& array, Key& key, Functor& compare);

// Returns the index of the item that compares equal to key in a sorted array, or else the index where key would go.
// src: modding community (Buffout 4 PDB)
template <>
uint32_t FindFirstGreaterEqualSorted<BSTTuple<uint32_t, float>, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>, BSTArrayHeapAllocator, BSTTuple<uint32_t, float>>(BSTArray<BSTTuple<uint32_t, float>, BSTArrayHeapAllocator>& array, BSTTuple<uint32_t, float>& key, TupleUtils::FirstObjectSortingFunctor<uint32_t, float>& compare)
{
    int32_t found = -1;
    int32_t low = 0;
    if (array.size) {
        int32_t high = array.size - 1;
        while (low <= high && found == -1) {
            uint32_t mid = low + ((high - low) >> 1);
            BSTTuple<uint32_t, float>& item = static_cast<BSTTuple<uint32_t, float>*>(array.data)[mid];
            int32_t order = compare(key, item);
            if (order < 0) {
                high = mid - 1;
            } else if (order > 0) {
                low = mid + 1;
            } else {
                found = mid;
            }
        }
    }
    if (found == -1) {
        found = low;
    }
    return found;
}
}   // namespace f4m_140bb2250

// @f4 0x140bb22d0
namespace f4m_140bb22d0 {
template <class First, class Second>
struct BSTTuple {
    First first;
    Second second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t QSize() const { return size; }
    bool QEmpty() const { return size == 0; }
    const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

namespace TupleUtils {
// Orders tuples by their first member.
template <class First, class Second>
struct FirstObjectSortingFunctor {
    bool operator()(const BSTTuple<First, Second>& arLeft, const BSTTuple<First, Second>& arRight) const
    {
        return arRight.first > arLeft.first;
    }
};
}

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
// src: PC_PDB_2019 0x140bb22d0
template <class T, class Functor, class Allocator, class Value>
unsigned int FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Value& arValue, const Functor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    return FindFirstGreaterEqualSortedImpl(arArray, arValue, arFunctor, arbFoundExact);
}


typedef BSTTuple<unsigned int, float> KeyAndValue;

template unsigned int FindFirstGreaterEqualSorted<KeyAndValue, TupleUtils::FirstObjectSortingFunctor<unsigned int, float>, BSTArrayHeapAllocator, KeyAndValue>(
    const BSTArray<KeyAndValue, BSTArrayHeapAllocator>&, const KeyAndValue&, const TupleUtils::FirstObjectSortingFunctor<unsigned int, float>&, bool&);
}   // namespace f4m_140bb22d0

// @f4 0x140bb2370
namespace f4m_140bb2370 {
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

uint32_t FUN_140bae820(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140bb2370(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140bae820(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb2370

// @f4 0x140bb23e0
namespace f4m_140bb23e0 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bb23e0 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140bb23e0* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140bb23e0* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bb23e0 {
    explicit ReadLockGuard140bb23e0(ReadWriteLock140bb23e0* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140bb23e0() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140bb23e0* lock;
};

struct Collection140bb23e0 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bb23e0 lock;  // 78

    void FUN_140bb23e0(void* argument);
};
// Work on the items with `argument`.
void FUN_140bb2370(void* items, void* argument) throw();

// Run FUN_140bb2370 on the items under the read lock.
void Collection140bb23e0::FUN_140bb23e0(void* argument)
{
    ReadLockGuard140bb23e0 guard(&lock);
    FUN_140bb2370(items, argument);
}
}   // namespace f4m_140bb23e0

// @f4 0x140bb2430
namespace f4m_140bb2430 {
class FUN_1402d3310Target;

extern "C" void FUN_140baea90(void* object, void* element);

class ObjectArray
{
public:
    uint32_t FUN_140bb2430(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::FUN_140bb2430(ObjectArray* target)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            FUN_140baea90(*(void**)target, item);
    }
    return 1;
}
}   // namespace f4m_140bb2430

// @f4 0x140bb2490
namespace f4m_140bb2490 {
struct VisitedItemb2490;

// The visitor call for one element; it returns 1 to go on.
int FUN_140bae510(void* a_visitor, VisitedItemb2490** a_item);

// An object holding an array of pointers at +8 (data +8, capacity +0x10, count +0x18).
struct VisitedArrayb2490
{
	void*               unk00;       // 00
	VisitedItemb2490**  m_data;      // 08
	uint32_t            m_capacity;  // 10
	uint32_t            unk14;       // 14
	uint32_t            m_size;      // 18

	bool empty() const { return m_size == 0; }

	// begin() and end() each give null for an empty array.
	VisitedItemb2490** begin() { return empty() ? 0 : m_data; }
	VisitedItemb2490** end() { return empty() ? 0 : m_data + m_size; }

	int FUN_140bb2490(void* a_visitor);
};

// Hands every element to the visitor in order; stops and returns the visitor's result as soon as it is not 1.
int VisitedArrayb2490::FUN_140bb2490(void* a_visitor)
{
	int result = 1;
	for (VisitedItemb2490*& item : *this) {
		result = FUN_140bae510(a_visitor, &item);
		if (result != 1) {
			break;
		}
	}
	return result;
}
}   // namespace f4m_140bb2490

// @f4 0x140bb2500
namespace f4m_140bb2500 {
struct Item;
struct Context;

uint32_t FUN_140bb05d0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140bb2500(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140bb05d0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140bb2500

// @f4 0x140bb2570
namespace f4m_140bb2570 {
struct Entry16 {
    void* item;
    uint64_t extra;
};

struct EntryList {
    Entry16* data;
    uint64_t capacity;
    uint32_t size;
};

struct Registry;
extern Registry* DAT_145a5fc90;
bool FUN_141270710(Registry* registry, void* item);
void FUN_1412704b0(Registry* registry, void* item);

struct Range {
    Range(EntryList* list)
    {
        end = 0;
        begin = 0;
        if (list->size) {
            begin = list->data;
            end = begin + list->size;
        }
    }
    Entry16* end;
    Entry16* begin;
};

uint32_t FUN_140bb2570(EntryList* list)
{
    Range range(list);
    for (Entry16* it = range.begin; it != range.end; ++it) {
        void* item = it->item;
        if (!FUN_141270710(DAT_145a5fc90, item))
            FUN_1412704b0(DAT_145a5fc90, item);
    }
    return 1;
}
}   // namespace f4m_140bb2570

// @f4 0x140bb25f0
namespace f4m_140bb25f0 {
struct Entry
{
    uint64_t first;
    uint32_t second;
};

struct EntryArray
{
    uint8_t unknown000[0x8];
    Entry* begin;
    uint8_t unknown010[0x8];
    uint32_t count;
};

void FUN_140bec360(uint64_t owner, uint64_t value, uint32_t code);

uint32_t FUN_140bb25f0(const EntryArray* array, const uint64_t* owner)
{
    uint32_t count = array->count;
    Entry* last = 0;
    Entry* first = 0;
    if (count != 0)
    {
        first = array->begin;
        last = first + count;
    }
    for (Entry* entry = first; entry != last; ++entry)
        FUN_140bec360(*owner, entry->first, entry->second);
    return 1;
}
}   // namespace f4m_140bb25f0

// @f4 0x140bb2650
namespace f4m_140bb2650 {
struct Item;
struct Context;

uint32_t FUN_140bb0bc0(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t FUN_140bb2650(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = FUN_140bb0bc0(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140bb2650

// @f4 0x140bb26c0
namespace f4m_140bb26c0 {
struct Node {
    uint8_t x;
};

int FUN_140bb3920(Node* node, void* arg);

struct Ctx {
    int* result;
    void* arg;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class Holder {
public:
    int Process(Ctx* ctx);

    NodeArray nodes;
};

int Holder::Process(Ctx* ctx)
{
    int result = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = FUN_140bb3920(node, ctx->arg);
            *ctx->result = v;
        }
        result = *ctx->result;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb26c0

// @f4 0x140bb2740
namespace f4m_140bb2740 {
struct ChunkedQueue_140bb2740
{
    uint64_t unk00;
    uint8_t* chunk;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void** cursor;
    uint32_t remaining;
};

struct Context_140bb2740
{
    void** unk00;
    void* unk08;
    void** unk10;
};

void FUN_140baf0e0(void* a, void* b);

int FUN_140bb2740(ChunkedQueue_140bb2740* queue, Context_140bb2740* context)
{
    uint8_t* chunk = queue->chunk;
    void** cursor = queue->cursor;
    uint32_t remaining = queue->remaining;
    uint8_t* chunkEnd = chunk + 0x100;

    while (remaining != 0)
    {
        --remaining;
        *context->unk00 = *cursor;
        FUN_140baf0e0(context->unk08, *context->unk10);
        ++cursor;
        if ((uint8_t*)cursor >= chunkEnd)
        {
            chunk = *(uint8_t**)(chunk + 0x100);
            if (chunk != 0)
            {
                cursor = (void**)chunk;
                chunkEnd = chunk + 0x100;
            }
        }
    }

    return 1;
}
}   // namespace f4m_140bb2740

// @f4 0x140bb27e0
namespace f4m_140bb27e0 {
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

uint32_t FUN_140baef70(void* context, Entry* entry);

// Calls the check for each entry in order and stops at the first result other than 1.
uint32_t FUN_140bb27e0(EntryArray* entries, void* context)
{
    uint32_t result = 1;
    for (Entry& entry : *entries) {
        result = FUN_140baef70(context, &entry);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb27e0

// @f4 0x140bb2850
namespace f4m_140bb2850 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bb2850 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void FUN_141b10930(ReadWriteLock140bb2850* lock) throw();  // lock for reading
void FUN_141b10bf0(ReadWriteLock140bb2850* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bb2850 {
    explicit ReadLockGuard140bb2850(ReadWriteLock140bb2850* lock) : lock(lock) { FUN_141b10930(lock); }
    ~ReadLockGuard140bb2850() { if (lock) FUN_141b10bf0(lock); }
    ReadWriteLock140bb2850* lock;
};

struct Collection140bb2850 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bb2850 lock;  // 78

    void FUN_140bb2850(void* argument);
};
// Work on the items with `argument`.
void FUN_140bb27e0(void* items, void* argument) throw();

// Run FUN_140bb27e0 on the items under the read lock.
void Collection140bb2850::FUN_140bb2850(void* argument)
{
    ReadLockGuard140bb2850 guard(&lock);
    FUN_140bb27e0(items, argument);
}
}   // namespace f4m_140bb2850

// @f4 0x140bb28a0
namespace f4m_140bb28a0 {
class FUN_1402d3310Target;

extern "C" void FUN_140bae650(void* object, void* element);

class ObjectArray
{
public:
    uint32_t FUN_140bb28a0(ObjectArray* target);

    void** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ObjectArray::FUN_140bb28a0(ObjectArray* target)
{
    void** begin = count == 0 ? 0 : items;
    void** end = count == 0 ? 0 : items + count;
    for (void** element = begin; element != end; ++element)
    {
        void* item = *element;
        if (item)
            FUN_140bae650(*(void**)target, item);
    }
    return 1;
}
}   // namespace f4m_140bb28a0

// @f4 0x140bb2900
namespace f4m_140bb2900 {
struct Node {
    uint8_t data;
};

int FUN_140bb3850(Node* node, void* arg);

struct Ctx {
    int* result;
    void* arg;
};

class NodeArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    Node** begin() const { return empty() ? 0 : static_cast<Node**>(data); }
    Node** end() const { return empty() ? 0 : static_cast<Node**>(data) + size; }
};

class Holder {
public:
    int Run(Ctx* ctx);

    NodeArray nodes;
};

int Holder::Run(Ctx* ctx)
{
    int r = 1;
    for (Node* node : nodes) {
        if (node) {
            int v = FUN_140bb3850(node, ctx->arg);
            *ctx->result = v;
        }
        r = *ctx->result;
        if (r != 1)
            break;
    }
    return r;
}
}   // namespace f4m_140bb2900

// @f4 0x140bb2980
namespace f4m_140bb2980 {
struct Entry_140bb2980
{
    Entry_140bb2980(const Entry_140bb2980& other) throw() : first(other.first), second(other.second) {}
    void* first;
    void* second;
};

int FUN_140baf800(void* visitor, Entry_140bb2980 entry);

struct EntryList_140bb2980
{
    Entry_140bb2980* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140bb2980* begin() { return size == 0 ? 0 : data; }
    Entry_140bb2980* end() { return size == 0 ? 0 : data + size; }
};

// Visits every entry; stops at the first result other than 1 and returns it.
int FUN_140bb2980(EntryList_140bb2980* list, void* visitor)
{
    Entry_140bb2980* it = list->begin();
    Entry_140bb2980* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = FUN_140baf800(visitor, *it);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb2980

// @f4 0x140bb2a10
namespace f4m_140bb2a10 {
struct InventoryEntry;
struct InventoryVisitor;

int32_t FUN_140bb0cd0(InventoryVisitor* visitor, InventoryEntry* entry);

struct InventoryEntries
{
    InventoryEntry** entries;
    void* allocator;
    uint32_t count;

    InventoryEntry** GetIterator(uint32_t index) const
    {
        InventoryEntry** position = 0;
        if (count)
            position = entries + index;
        return position;
    }
};

int32_t FUN_140bb2a10(const InventoryEntries* inventory, InventoryVisitor* visitor)
{
    InventoryEntry** current = inventory->GetIterator(0);
    InventoryEntry** end = inventory->GetIterator(inventory->count);

    int32_t result = 1;
    for (; current != end; ++current)
    {
        result = FUN_140bb0cd0(visitor, *current);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bb2a10

// @f4 0x140bb2a80
namespace f4m_140bb2a80 {
struct Mod;
struct Keyword;
struct Functor;
struct SegmentedArray;
struct Arena;
struct Node;

struct Mod
{
    void* keyword;
};

struct Keyword
{
    uint8_t pad0[0xc0];
    uint16_t index;
};

struct SegmentedArray
{
    void* first;
};

struct Arena
{
    void* data;
};

struct Functor
{
    Keyword** match;
    Arena* arena;
    SegmentedArray* list;
};

struct Node
{
    void* value;
};

extern "C" void* FUN_140569070(int a, unsigned short b);
extern "C" int FUN_140bb1f60(Arena* arena, SegmentedArray* list, void** result);
extern "C" Node* FUN_140bb6510(Arena* arena);

class ModArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    Mod** begin() const { return size == 0 ? 0 : (Mod**)data; }
    Mod** end() const { return size == 0 ? 0 : (Mod**)data + size; }
};

int FUN_140bb2a80(const ModArray* mods, const Functor* functor)
{
    for (Mod* mod : *mods)
    {
        Keyword* keyword = (Keyword*)mod;
        if (keyword == 0)
            continue;
        void* typed = FUN_140569070(2, keyword->index);
        if (typed != *functor->match)
            continue;
        SegmentedArray* list = functor->list;
        Arena* arena = functor->arena;
        void* found;
        if (FUN_140bb1f60(arena, list, &found) != -1)
            continue;
        Node* node = FUN_140bb6510(arena);
        if (node != 0)
            node->value = list->first;
    }
    return 1;
}
}   // namespace f4m_140bb2a80

// @f4 0x140bb2b30
namespace f4m_140bb2b30 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& FUN_14006b1f0();
// lambda operator()
int FUN_140bb0960(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void FUN_140bb2b30(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = FUN_14006b1f0().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!FUN_140bb0960(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!FUN_140bb0960(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140bb2b30

// @f4 0x140bb2c10
namespace f4m_140bb2c10 {
// addr: 0x140bb2c10
// src: public symbol name, PC_PDB_2019 0x140bb2c10
// ActorValue::ForEachActorValue<lambda>(arFunctor, aeType)

struct ActorValueInfo_140bb2c10
{
    char pad000[0x16c];
    unsigned int flags;
    int type;
};

struct AVInfoArray_140bb2c10
{
    ActorValueInfo_140bb2c10** data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

struct ActorValue_140bb2c10
{
    char pad000[0x438];
    AVInfoArray_140bb2c10 avList;
};

struct ActorValueOwnerList_140bb2c10
{
    char pad000[0x998];
    AVInfoArray_140bb2c10 avList;
};

struct Lambda_140bb2c10;

// BSTSingletonImplicit<ActorValue>::QInstance
ActorValue_140bb2c10& FUN_14006b1f0();
// lambda operator()
int FUN_140bb0f40(const Lambda_140bb2c10* functor, ActorValueInfo_140bb2c10* info);
extern ActorValueOwnerList_140bb2c10* DAT_1458cf080;

void FUN_140bb2c10(const Lambda_140bb2c10& arFunctor, int aeType)
{
    if (aeType == 5)
    {
        AVInfoArray_140bb2c10& arr = FUN_14006b1f0().avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info)
            {
                if (!FUN_140bb0f40(&arFunctor, info))
                    return;
            }
        }
    }
    else
    {
        AVInfoArray_140bb2c10& arr = DAT_1458cf080->avList;
        ActorValueInfo_140bb2c10** it = 0;
        if (arr.size)
            it = arr.data;
        ActorValueInfo_140bb2c10** end = 0;
        if (arr.size)
            end = arr.data + arr.size;
        for (; it != end; ++it)
        {
            ActorValueInfo_140bb2c10* info = *it;
            if (info && (aeType == 10 || info->type == aeType) && !(bool)((info->flags >> 1) & 1))
            {
                if (!FUN_140bb0f40(&arFunctor, info))
                    return;
            }
        }
    }
}
}   // namespace f4m_140bb2c10

// @f4 0x140bb2cf0
namespace f4m_140bb2cf0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140bb3540(void* object, Holder** holder);

void FUN_140bb2cf0(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140bb3540(object, &holderPtr);
}
}   // namespace f4m_140bb2cf0

// @f4 0x140bb2d20
namespace f4m_140bb2d20 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void FUN_140bb3740(void* object, Holder** holder);

void FUN_140bb2d20(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    FUN_140bb3740(object, &holderPtr);
}
}   // namespace f4m_140bb2d20

// @f4 0x140bb2d50
namespace f4m_140bb2d50 {
class BGSObjectInstanceExtra;

// The caller's lambda; only its address travels through the adapter and the callee invokes it.
class AttachmentIndexRankFunctor;

// Adapter the mod-index walk reports through: the ignore-collections flag and the caller's functor.
struct IndexRankAdapter
{
    bool* pbIgnoreCollections;
    AttachmentIndexRankFunctor* pFunctor;
};

// BGSObjectInstanceExtra::ForEachModIndexData  // src: PDB 1.10.155
void FUN_140bb3650(BGSObjectInstanceExtra* apThis, IndexRankAdapter*& arpAdapter);

// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<lambda>  // src: PDB 1.10.155
void FUN_140bb2d50(BGSObjectInstanceExtra* apThis, AttachmentIndexRankFunctor* apFunctor, bool abIgnoreCollections)
{
    IndexRankAdapter adapter;
    adapter.pbIgnoreCollections = &abIgnoreCollections;
    adapter.pFunctor = apFunctor;

    IndexRankAdapter* pAdapter = &adapter;
    FUN_140bb3650(apThis, pAdapter);
}
}   // namespace f4m_140bb2d50

// @f4 0x140bb2d80
namespace f4m_140bb2d80 {
struct ObjectArray
{
    uint8_t unknown000[0x20];
    void** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

extern "C" void FUN_140baea90(void* object, void* item);

void FUN_140bb2d80(ObjectArray* array, void* object)
{
    if (array)
    {
        void** begin = array->count == 0 ? 0 : array->data;
        void** end = array->count == 0 ? 0 : array->data + array->count;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                FUN_140baea90(object, *item);
        }
    }
}
}   // namespace f4m_140bb2d80

// @f4 0x140bb2de0
namespace f4m_140bb2de0 {
struct ObjectArray
{
    uint8_t unknown000[0x20];
    void** data;
    uint8_t unknown028[0x8];
    uint32_t count;
};

extern "C" void FUN_140bae650(void* object, void* item);

void FUN_140bb2de0(ObjectArray* array, void* object)
{
    if (array)
    {
        void** begin = array->count == 0 ? 0 : array->data;
        void** end = array->count == 0 ? 0 : array->data + array->count;
        for (void** item = begin; item != end; ++item)
        {
            if (*item)
                FUN_140bae650(object, *item);
        }
    }
}
}   // namespace f4m_140bb2de0

// @f4 0x140bb2e40
namespace f4m_140bb2e40 {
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

uint32_t FUN_140baef70(void* owner, Target* target);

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
        result = FUN_140baef70(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140bb2e40(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140bb2e40

// @f4 0x140bb2ed0
namespace f4m_140bb2ed0 {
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

uint32_t FUN_140bae820(void* owner, Target* target);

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
        result = FUN_140bae820(holder->owner, holder->target);
    }
    return result;
}
// Applies each record in the list to the holder's target until one step returns something other than 1.
uint32_t FUN_140bb2ed0(RecordList* list, Holder* holder)
{
    uint32_t result = 1;
    for (uint32_t index = 0; index < list->size; ++index) {
        result = ApplyRecord(list->data[index], holder);
        if (result != 1)
            index = list->size;
    }
    return result;
}
}   // namespace f4m_140bb2ed0

// @f4 0x140bb2f90
namespace f4m_140bb2f90 {
class TESEnchantableForm {public:
    virtual ~TESEnchantableForm();
    void* field_08;
};

struct Node {
    virtual void* slot_00();
    virtual void* slot_01();
    virtual void* slot_02();
    virtual void* slot_03();
    virtual void* slot_04();
    virtual void* slot_05();
    virtual void* slot_06();
    virtual void* GetTarget();
};

struct Owner {};
struct Output {};

Node* FUN_14008a430(Owner* owner);
void* FUN_140098fd0(Owner* owner);
void FUN_140bb2650(void* target, Output* output);
void FUN_140bb0bc0(Output* output, void* value);

// Casts the form, passes a target and a value to the output.
void FUN_140bb2f90(TESForm* form, Owner* owner, Node* node, Output* output)
{
    TESEnchantableForm* enchantable = dynamic_cast<TESEnchantableForm*>(form);
    if (enchantable) {
        if (!node && owner) {
            node = FUN_14008a430(owner);
        }
        if (node) {
            void* target = node->GetTarget();
            if (target) {
                FUN_140bb2650(target, output);
            }
        }
        void* value = enchantable->field_08;
        if (!value && owner) {
            value = FUN_140098fd0(owner);
        }
        FUN_140bb0bc0(output, value);
    }
}
}   // namespace f4m_140bb2f90
