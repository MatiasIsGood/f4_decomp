// src/f4staging/f4blk_140cb0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140cb3160
namespace f4m_140cb3160 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_140cb3160(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_140cb3160

// @f4 0x140cb31c0
namespace f4m_140cb31c0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_140cb31c0(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140cb31c0

// @f4 0x140cb3220
namespace f4m_140cb3220 {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int FUN_140cb2280(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && FUN_140cb2280(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && FUN_140cb2280(&arFunctor, arArray[left], pivot) <= 0)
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
}   // namespace f4m_140cb3220

// @f4 0x140cb3310
namespace f4m_140cb3310 {
// src: PC_PDB_2019 0x140cb3310

class TESForm {
public:
	void* vfptr;
};

class BGSColorForm : public TESForm {
};

class BGSListForm {
public:
	int GetItemIndex(const TESForm* apForm) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct ColorListOrderFunctor {
	BGSListForm*& rpList;

	int GetIndex(const BGSColorForm* apColor) const
	{
		if (apColor)
			return rpList->GetItemIndex(apColor);
		return -2;
	}

	int operator()(BGSColorForm* apLeft, BGSColorForm* apRight) const
	{
		int iLeft = GetIndex(apLeft);
		int iRight = GetIndex(apRight);
		if (iLeft < iRight)
			return -1;
		return iLeft > iRight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSColorForm*, ColorListOrderFunctor, BSTArrayHeapAllocator>(BSTArray<BGSColorForm*, BSTArrayHeapAllocator>&, const ColorListOrderFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140cb3310

// @f4 0x140cb3490
namespace f4m_140cb3490 {
// src: PC_PDB_2019 0x140cb3490

class TESForm {
public:
	void* vfptr;
};

class BGSHeadPart : public TESForm {
};

class BGSListForm {
public:
	int GetItemIndex(const TESForm* apForm) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct HeadPartListOrderFunctor {
	BGSListForm*& rpList;

	int GetIndex(const BGSHeadPart* apHeadPart) const
	{
		if (apHeadPart)
			return rpList->GetItemIndex(apHeadPart);
		return -2;
	}

	int operator()(BGSHeadPart* apLeft, BGSHeadPart* apRight) const
	{
		int iLeft = GetIndex(apLeft);
		int iRight = GetIndex(apRight);
		if (iLeft < iRight)
			return -1;
		return iLeft > iRight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSHeadPart*, HeadPartListOrderFunctor, BSTArrayHeapAllocator>(BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>&, const HeadPartListOrderFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140cb3490

// @f4 0x140cb3610
namespace f4m_140cb3610 {
struct Item_140cb3610 {
    uint8_t pad00[0xc];
    uint32_t key;               // 0x0c
};

struct ItemArray_140cb3610 {
    Item_140cb3610** data;
    uint32_t capacity;
    uint32_t size;
};

struct ItemCompare_140cb3610 {
    int operator()(const Item_140cb3610* a, const Item_140cb3610* b) const
    {
        if (a->key < b->key)
            return -1;
        if (a->key > b->key)
            return 1;
        return 0;
    }
};

template <class T>
inline void Swap_140cb3610(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

// Quicksort partition step around the item at `lo`; returns the pivot's final index.
uint32_t FUN_140cb3610(ItemArray_140cb3610& items, ItemCompare_140cb3610 compare, uint32_t lo, uint32_t hi)
{
    uint64_t first = lo;
    Item_140cb3610*& pivot = items.data[first];
    while (lo < hi) {
        while (lo < hi && compare(items.data[hi], pivot) > 0)
            --hi;
        while (lo < hi && compare(items.data[lo], pivot) <= 0)
            ++lo;
        if (lo < hi)
            Swap_140cb3610(items.data[lo], items.data[hi]);
    }
    Item_140cb3610** a = &items.data[first];
    Item_140cb3610** b = &items.data[hi];
    Item_140cb3610* tmp = *a;
    *a = *b;
    *b = tmp;
    return hi;
}
}   // namespace f4m_140cb3610

// @f4 0x140cb36e0
namespace f4m_140cb36e0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140cb3220(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140cb36e0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140cb3220(range, items, low, high);
        if (split != 0) {
            FUN_140cb36e0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb36e0

// @f4 0x140cb3770
namespace f4m_140cb3770 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140cb3310(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140cb3770(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140cb3310(range, items, low, high);
        if (split != 0) {
            FUN_140cb3770(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb3770

// @f4 0x140cb3800
namespace f4m_140cb3800 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140cb3490(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140cb3800(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140cb3490(range, items, low, high);
        if (split != 0) {
            FUN_140cb3800(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb3800

// @f4 0x140cb3890
namespace f4m_140cb3890 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_140cb3610(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_140cb3890(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_140cb3610(range, items, low, high);
        if (split != 0) {
            FUN_140cb3890(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb3890

// @f4 0x140cb3920
namespace f4m_140cb3920 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140cb3920: hash a 64-bit value with the supplied seed.
uint32_t FUN_140cb3920(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140cb3920

// @f4 0x140cb3940
namespace f4m_140cb3940 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140cb3940(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140cb3940

// @f4 0x140cb3960
namespace f4m_140cb3960 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_140cb3960: hash a 64-bit value with the supplied seed.
uint32_t FUN_140cb3960(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140cb3960

// @f4 0x140cb3980
namespace f4m_140cb3980 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void FUN_141b10830(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t FUN_140cb3980(Key** key, int flags, Context* context)
{
    Handle handle;
    FUN_141b10830(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140cb3980

// @f4 0x140cb39a0
namespace f4m_140cb39a0 {
// FUN_140cb39a0: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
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

    void FUN_140cb39a0(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::FUN_140cb39a0(bool release)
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
}   // namespace f4m_140cb39a0

// @f4 0x140cb3a30
namespace f4m_140cb3a30 {
void FUN_140cb4020(char*, uint64_t*);
void FUN_141b111f0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140cb3a30(char* arg0, uint8_t arg1)
{
    uint64_t out1;
    FUN_140cb4020(arg0, &out1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value2 != 0) {
        if (arg1 != 0) {
            FUN_141b111f0(arg0);
        }
        *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140cb3a30

// @f4 0x140cb3de0
namespace f4m_140cb3de0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140cb3de0(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3de0

// @f4 0x140cb3e30
namespace f4m_140cb3e30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140cb3e30(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3e30

// @f4 0x140cb3e80
namespace f4m_140cb3e80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140cb3e80(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3e80

// @f4 0x140cb3ed0
namespace f4m_140cb3ed0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140cb3ed0(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3ed0

// @f4 0x140cb3f20
namespace f4m_140cb3f20 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t FUN_140cb3f20(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3f20

// @f4 0x140cb3f70
namespace f4m_140cb3f70 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t FUN_140cb3f70(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3f70

// @f4 0x140cb3fc0
namespace f4m_140cb3fc0 {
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

    uint32_t FUN_140cb3fc0();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::FUN_140cb3fc0()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140cb3fc0
