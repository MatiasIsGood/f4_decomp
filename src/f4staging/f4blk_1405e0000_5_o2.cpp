// src/f4staging/f4blk_1405e0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BSScrapArray.h"
#include "TESForm.h"

// @f4 0x1405e5000
namespace f4m_1405e5000 {
struct Node
{
    uint32_t* value;
    void* unknown008;
};

void FUN_1405e7880(void* visitor, Node* node);

uint32_t FUN_1405e5000(Node* object, void* context, void* visitor)
{
    if (visitor != NULL)
    {
        Node snapshot;
        snapshot.value = object->value;
        snapshot.unknown008 = object->unknown008;
        FUN_1405e7880(visitor, &snapshot);
    }
    return *object->value;
}
}   // namespace f4m_1405e5000

// @f4 0x1405e5060
namespace f4m_1405e5060 {
extern void* DAT_145a73360;
extern void FUN_140cdc9d0(void* manager, void* item, uint32_t flags);

struct ItemContainer {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    BSTArrayHeapAllocator itemsAlloc;
    BSTArrayBase items;
};

uint32_t FUN_1405e5060(uint32_t** resultPtr, ItemContainer* container) {
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i < container->items.size) {
            FUN_140cdc9d0(DAT_145a73360, static_cast<void**>(container->itemsAlloc.data)[i], 0);
            ++i;
        } else {
            done = true;
        }
    }
    **resultPtr = 1;
    return **resultPtr;
}
}   // namespace f4m_1405e5060

// @f4 0x1405e50e0
namespace f4m_1405e50e0 {
class TESForm
{
public:
    uint8_t pad[0x10];
    uint32_t iFormFlags;   // 0x10
};

class BGSSaveLoadGame
{
public:
    bool LoadForm(TESForm* apForm);
};

extern BGSSaveLoadGame* DAT_145a73360;

struct Topic
{
    uint8_t pad[0x50];
    TESForm** forms;       // 0x50
    uint32_t pad58;
    uint32_t pad5c;
    uint32_t count;        // 0x60
};

struct Lambda_1405e50e0
{
    int& result;

    int FUN_1405e50e0(Topic* apTopic);
};

// src: PC_PDB_2019 0x1405e50e0
int Lambda_1405e50e0::FUN_1405e50e0(Topic* apTopic)
{
    uint32_t i = 0;
    bool done = false;
    while (!done) {
        if (i >= apTopic->count) {
            done = true;
        } else {
            TESForm* form = apTopic->forms[i];
            DAT_145a73360->LoadForm(form);
            form->iFormFlags &= ~0x200000u;
            i++;
        }
    }
    result = 1;
    return result;
}
}   // namespace f4m_1405e50e0

// @f4 0x1405e5180
namespace f4m_1405e5180 {
struct Item_1405e5180
{
    char pad00[0x10];
    uint32_t flags;             // 0x10
};

struct Group_1405e5180
{
    char pad00[0x50];
    Item_1405e5180** items;     // 0x50
    char pad58[8];
    uint32_t count;             // 0x60
};

struct State_1405e5180
{
    volatile int value;
};

extern void* DAT_145a73360;
void FUN_140cdc660(void* manager, Item_1405e5180* item) throw();

struct Owner_1405e5180
{
    State_1405e5180* state;     // 0x00

    int FUN_1405e5180(Group_1405e5180* group);
};

int Owner_1405e5180::FUN_1405e5180(Group_1405e5180* group)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= group->count)
            done = true;
        else
        {
            Item_1405e5180* item = group->items[i];
            FUN_140cdc660(DAT_145a73360, item);
            item->flags &= 0xffdfffff;
            ++i;
        }
    }
    state->value = 1;
    return state->value;
}
}   // namespace f4m_1405e5180

// @f4 0x1405e5220
namespace f4m_1405e5220 {
struct Item_1405e5220;

struct Source_1405e5220
{
    char pad00[0x50];
    Item_1405e5220** items;         // 0x50
    char pad58[8];
    uint32_t count;                 // 0x60
};

struct Result_1405e5220
{
    int value;
};

struct Context_1405e5220;
extern Context_1405e5220* DAT_145a73360;

void FUN_140cdc9d0(Context_1405e5220* ctx, Item_1405e5220* item, int flag);

struct Owner_1405e5220
{
    Result_1405e5220* result;       // 0x00

    int FUN_1405e5220(Source_1405e5220* source);
};

int Owner_1405e5220::FUN_1405e5220(Source_1405e5220* source)
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= source->count)
            done = true;
        else
        {
            FUN_140cdc9d0(DAT_145a73360, source->items[i], 0);
            ++i;
        }
    }
    result->value = 1;
    return result->value;
}
}   // namespace f4m_1405e5220

// @f4 0x1405e52a0
namespace f4m_1405e52a0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void FUN_1400115b0(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int FUN_1405e52a0(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        FUN_1400115b0(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1405e52a0

// @f4 0x1405e5300
namespace f4m_1405e5300 {
uint64_t FUN_1400ba4a0(uint64_t, uint64_t, uint32_t);
typedef uint64_t (*HelperCallback1405e5300_48)(uint64_t, uint64_t, uint64_t);

void FUN_1405e5300(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint8_t value5 = *reinterpret_cast<const uint8_t*>(value3);
    const uint64_t callResult1 = FUN_1400ba4a0(value4, arg2, static_cast<uint32_t>(value5));
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(value2 + 0x8);
    reinterpret_cast<HelperCallback1405e5300_48>(value9)(value8, value7, callResult1);
    return;
}
}   // namespace f4m_1405e5300

// @f4 0x1405e5380
namespace f4m_1405e5380 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1405e5380(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1405e5380

// @f4 0x1405e53e0
namespace f4m_1405e53e0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1405e53e0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1405e53e0(PointerArray_1405e53e0* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1405e53e0

// @f4 0x1405e5440
namespace f4m_1405e5440 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray_1405e5440 : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t FUN_1405e5440(PointerArray_1405e5440* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_1405e5440

// @f4 0x1405e54a0
namespace f4m_1405e54a0 {
// BSTArray<T*, BSScrapArrayAllocator>::push_back: appends one pointer to a scrap-heap array, returns its index.

template <class T>
class ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t push_back(T value)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t index = AddUninitialized(functor, capacity, sizeof(T));
        if (index != 0xFFFFFFFF) {
            new (static_cast<T*>(data) + index) T(value);
        }
        return index;
    }
};

uint32_t FUN_1405e54a0(ScrapArray<void*>* array, void* item)
{
    return array->push_back(item);
}
}   // namespace f4m_1405e54a0

// @f4 0x1405e5500
namespace f4m_1405e5500 {
struct Entry {
    void* field_00;
    uint32_t field_08;
};

struct ArrayWrapper {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t FUN_1405e5500(ArrayWrapper* array, void* a, uint32_t b)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, capacity, sizeof(Entry));
    if (index != -1) {
        Entry* entry = &static_cast<Entry*>(array->allocator.data)[index];
        if (entry != 0) {
            entry->field_00 = a;
            entry->field_08 = b;
        }
    }
    return index;
}
}   // namespace f4m_1405e5500

// @f4 0x1405e5580
namespace f4m_1405e5580 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1405e5580(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1405e5580

// @f4 0x1405e5630
namespace f4m_1405e5630 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1405e5630(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1405e5630

// @f4 0x1405e56e0
namespace f4m_1405e56e0 {
struct Element;

// An engine array of pointers laid out as the engine's arrays are.
struct ElementArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends the element unless an equal pointer is already present; returns its index.
uint32_t FUN_1405e56e0(ElementArray* array, Element* const& element)
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = 0; i < array->base.size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<Element**>(array->allocator.data)[i] == element) {
            index = i;
        }
    }
    uint32_t result = index;
    if (index == 0xFFFFFFFF) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
        uint32_t slot = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(Element*));
        if (slot != 0xFFFFFFFF) {
            Element** entry = &static_cast<Element**>(array->allocator.data)[slot];
            if (entry) {
                *entry = element;
            }
        }
        result = slot;
    }
    return result;
}
}   // namespace f4m_1405e56e0

// @f4 0x1405e5790
namespace f4m_1405e5790 {
template <uint32_t N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;          // 0x00: high bit set = stored inline
    union
    {
        void* heap;
        char local[N];
    };                          // 0x08
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

struct SmallArray_1405e5790 : public BSTSmallArrayHeapAllocator<4>
{
    BSTArrayBase base;          // 0x10
};

void FUN_1405e5790(SmallArray_1405e5790* self, uint32_t count)
{
    uint32_t newSize = self->base.size + count;
    uint32_t capacity = self->capacity & ~0x80000000;
    if (newSize > capacity)
    {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(self);
        FUN_141b10f40(&self->base, functor, capacity, newSize, 4);
    }
}
}   // namespace f4m_1405e5790

// @f4 0x1405e57e0
namespace f4m_1405e57e0 {
class BGSLocation;
class BSScrapArrayAllocator : public BSTArrayBase {
public:
    void* data;
    uint64_t pad10;
    uint64_t pad18;
};

namespace {
struct ItemEntrySorter {};
}

extern int FUN_1405e3b80(const void* self, BGSLocation* apP0, BGSLocation* apP1);

template <class T, class A>
class BSTArray : public A {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef BGSLocation* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x1405e57e0
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSScrapArrayAllocator>(
    BSTArray<ItemPtr,BSScrapArrayAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && FUN_1405e3b80(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && FUN_1405e3b80(&arFunctor, arArray[left], pivot) <= 0)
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
}   // namespace f4m_1405e57e0

// @f4 0x1405e58d0
namespace f4m_1405e58d0 {
// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }

    // Exchanges two elements.
    void SwapItems(uint32_t auiA, uint32_t auiB)
    {
        T& rA = (*this)[auiA];
        T& rB = (*this)[auiB];
        T kTemp = rA;
        rA = rB;
        rB = kTemp;
    }
};

// src: PC_PDB_2019 (TESQuest)
class TESQuest : public TESForm
{
};

namespace
{
    // Orders quests by form id.
    // src: PC_PDB_2019 (anonymous QuestSorter)
    struct QuestSorter
    {
        int operator()(const TESQuest* apA, const TESQuest* apB) const
        {
            if (apA->iFormID > apB->iFormID)
                return 1;
            if (apA->iFormID < apB->iFormID)
                return -1;
            return 0;
        }
    };
}

// Partitions [low, high] around the element at low: smaller or equal ones before it, greater ones after; returns
// the pivot's final index.
// src: PC_PDB_2019 0x1405e58d0
template <class T, class Compare, class Allocator>
uint32_t ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Compare& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex)
{
    uint32_t uiLeft = aiLowIndex;
    T& rPivot = arArray[aiLowIndex];
    uint32_t uiRight = aiHighIndex;
    while (uiLeft < uiRight)
    {
        while (uiLeft < uiRight && arFunctor(arArray[uiRight], rPivot) > 0)
            --uiRight;
        while (uiLeft < uiRight && arFunctor(arArray[uiLeft], rPivot) <= 0)
            ++uiLeft;
        if (uiLeft < uiRight)
            arArray.SwapItems(uiLeft, uiRight);
    }
    arArray.SwapItems(aiLowIndex, uiRight);
    return uiRight;
}

template uint32_t ArrayPartitionRecursive<TESQuest*, QuestSorter, BSScrapArrayAllocator>(BSTArray<TESQuest*, BSScrapArrayAllocator>& arArray,
    const QuestSorter& arFunctor, uint32_t aiLowIndex, uint32_t aiHighIndex);
}   // namespace f4m_1405e58d0

// @f4 0x1405e59a0
namespace f4m_1405e59a0 {
// src: PC_PDB_2019 0x1405e59a0 (ArrayPartitionRecursive on a BSTArray of pointer handles)
//
// Partition of the handle array between the two indices around the element at the low
// index: the predicate decides which of the two elements has to move, the low element is
// swapped with the high one when neither loop finds a stop, and the pivot is swapped into
// the gap at the end.  The pivot is read through a reference, so its address is taken once.

// One handle of the array: a single 32-bit handle with a user-written copy.
struct Handle {
    unsigned int value;
    Handle(const Handle& rhs) : value(rhs.value) {}
    Handle(unsigned int v) : value(v) {}
};

// The element block of the array.
struct HandleArray {
    Handle* data;
};

int FUN_1405e3a70(void* context, Handle a, Handle b);

void SwapHandles(Handle& left, Handle& right)
{
    unsigned int tmp = right.value;
    right.value = left.value;
    left.value = tmp;
}

unsigned int FUN_1405e59a0(HandleArray* array, void* context, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    unsigned int i = aiLowIndex;
    Handle& pivot = array->data[aiLowIndex];
    if (i < aiHighIndex) {
        for (;;) {
            while (i < aiHighIndex) {
                Handle high(array->data[aiHighIndex]);
                Handle low(pivot);
                if (FUN_1405e3a70(context, high, low) <= 0) {
                    break;
                }
                --aiHighIndex;
            }
            while (i < aiHighIndex) {
                Handle element(array->data[i]);
                Handle low(pivot);
                if (FUN_1405e3a70(context, element, low) > 0) {
                    break;
                }
                ++i;
            }
            if (i >= aiHighIndex) {
                break;
            }
            SwapHandles(array->data[aiHighIndex], array->data[i]);
        }
    }
    SwapHandles(array->data[aiHighIndex], array->data[aiLowIndex]);
    return aiHighIndex;
}
}   // namespace f4m_1405e59a0

// @f4 0x1405e5aa0
namespace f4m_1405e5aa0 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1405e57e0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_1405e5aa0(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1405e57e0(sorter, data, low, high);
            if (pivot != 0)
                FUN_1405e5aa0(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1405e5aa0

// @f4 0x1405e5b30
namespace f4m_1405e5b30 {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t FUN_1405e58d0(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void FUN_1405e5b30(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = FUN_1405e58d0(sorter, data, low, high);
            if (pivot != 0)
                FUN_1405e5b30(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace f4m_1405e5b30

// @f4 0x1405e5bc0
namespace f4m_1405e5bc0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int FUN_1405e59a0(SortedRange* range, void* items, unsigned int low, unsigned int high);

void FUN_1405e5bc0(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = FUN_1405e59a0(range, items, low, high);
        if (split != 0) {
            FUN_1405e5bc0(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_1405e5bc0

// @f4 0x1405e5c50
namespace f4m_1405e5c50 {
extern "C" {
void FUN_141b10830(uint32_t* out, uint64_t value, uint32_t seed);
}

// FUN_1405e5c50: hash a 64-bit value with the supplied seed.
uint32_t FUN_1405e5c50(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1405e5c50

// @f4 0x1405e5c70
namespace f4m_1405e5c70 {
void FUN_141b10830(uint32_t*, uint64_t, uint32_t);

uint32_t FUN_1405e5c70(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    FUN_141b10830(&value, *source, scale);
    return value;
}
}   // namespace f4m_1405e5c70

// @f4 0x1405e5c90
namespace f4m_1405e5c90 {
// BSTArray<T, Allocator>: the allocator's block members come first, the
// element-count base second.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

namespace BSContainer {
// src: PDB 1.10.155
template <class T>
class ArrayElementDeleter {
};
}  // namespace BSContainer

// src: PDB 1.10.155 (anonymous namespace in TESQuest.obj)
struct SharedConditionCache;

// BSTArray<SharedConditionCache *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<SharedConditionCache>>  // src: PDB 1.10.155
void FUN_1405e7280(BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>* arArray,
                   BSContainer::ArrayElementDeleter<SharedConditionCache>* deleter);

// ClearArray<SharedConditionCache,BSTArrayHeapAllocator>  // src: PDB 1.10.155
void FUN_1405e5c90(BSTArray<SharedConditionCache*, BSTArrayHeapAllocator>* arArray, bool abFreeMemory)
{
    BSContainer::ArrayElementDeleter<SharedConditionCache> deleter;
    FUN_1405e7280(arArray, &deleter);
    if (arArray->data != nullptr) {
        if (abFreeMemory) {
            arArray->Deallocate();
        }
        arArray->size = 0;
    }
}
}   // namespace f4m_1405e5c90

// @f4 0x1405e5cd0
namespace f4m_1405e5cd0 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_140574810(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_1405e5cd0(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_140574810(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_1405e5cd0

// @f4 0x1405e5da0
namespace f4m_1405e5da0 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_140577380(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_1405e5da0(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_140577380(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_1405e5da0

// @f4 0x1405e5e70
namespace f4m_1405e5e70 {
struct Element;

struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Element** begin() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data); }
    Element** end() const { return base.size == 0 ? 0 : static_cast<Element**>(allocator.data) + base.size; }
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_1405f8e40(Element* element);
void FUN_141b0f450(char* heap, int* state);
void FUN_141b0f2e0(char* heap, void* memory, bool aligned);

// Destroys and frees every element, then optionally releases the array's storage.
void FUN_1405e5e70(ElementList* list, bool freeStorage)
{
    for (Element* element : *list) {
        if (element) {
            FUN_1405f8e40(element);
            if (DAT_1438cce00 != 2)
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            FUN_141b0f2e0(&DAT_1438cc980, element, false);
        }
    }
    if (list->allocator.data) {
        if (freeStorage)
            list->allocator.Deallocate();
        list->base.size = 0;
    }
}
}   // namespace f4m_1405e5e70

// @f4 0x1405e5f40
namespace f4m_1405e5f40 {
// The allocator whose heap is the first pointer of the table.  src: reasoned name
struct EntryAllocator
{
    void* m_pHeap;  // +0x00
};

// One node of the table's overflow list.  src: reasoned name
struct EntryNode
{
    uint8_t m_auGap00[0x30];
    EntryNode* m_pNext;  // +0x30
};

// The inline array holder handed to the sub-object release.  src: reasoned name
struct EntryBlock
{
    void* m_pData;  // +0x00
};

// A counted table of entries: allocator, count, inline block, overflow list.
// src: reasoned name
struct EntryTable
{
    EntryAllocator m_allocator;  // +0x00
    int32_t m_iCount;            // +0x08
    uint8_t m_auGap0c[0x04];
    EntryBlock m_block;          // +0x10
    EntryNode* m_pHead;          // +0x18
};

extern "C" void FUN_1405e5fa0(EntryTable* self, EntryBlock* apBlock, void* apArg, bool aFlag);
extern "C" void FUN_141b138c0(EntryTable* self, EntryNode* apNode);

// Releases the block contents and, when asked, frees every overflow node,
// then resets the entry count.  src: reasoned name
void EntryTable_Release(EntryTable* self, void* apArg, bool aFlag)
{
    FUN_1405e5fa0(self, &self->m_block, apArg, aFlag);
    if (aFlag)
    {
        EntryNode* pNode = self->m_pHead;
        while (pNode)
        {
            // Take the node out of the list before the free call can touch it.
            EntryNode* pCur = pNode;
            pNode = pNode->m_pNext;
            FUN_141b138c0(self, pCur);
        }
    }
    self->m_iCount = 0;
}
}   // namespace f4m_1405e5f40

// @f4 0x1405e5fa0
namespace f4m_1405e5fa0 {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void FUN_141b138c0(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void FUN_1405e5fa0(TreeOwner* owner, TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                FUN_1405e5fa0(owner, child, context, release);
                ++child;
                --count;
            } while (count != 0);
            FUN_1405e5fa0(owner, child, context, release);
        }
        if (release) {
            FUN_141b138c0(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *slot = 0;
}
}   // namespace f4m_1405e5fa0
