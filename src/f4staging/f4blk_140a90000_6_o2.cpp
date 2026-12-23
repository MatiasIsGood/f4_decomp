// src/f4staging/f4blk_140a90000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140a96050
namespace f4m_140a96050 {
// A small array of 16-bit indices that keeps up to four of them inline.  src: reasoned name
struct SmallIndexArray {
    const uint16_t* Data() const {
        return (capacity & 0x80000000) ? inlineData : heapData;
    }

    uint32_t capacity;
    union {
        uint16_t* heapData;
        uint16_t inlineData[4];
    };
    uint32_t size;
};

// The owner of the index list.  src: reasoned name
struct IndexListOwner {
    void* vtable;
    SmallIndexArray indices;
};

int FUN_140a959a0(void* context, void* item, uint32_t position);

// Visits every item, forwarding only those whose position is in the owner's index list.  src: reasoned name
struct IndexedItemVisitor {
    int operator()(void* item);

    IndexListOwner* owner;
    uint32_t* nextIndex;
    uint32_t* position;
    void* context;
};

int IndexedItemVisitor::operator()(void* item)
{
    int result = 1;
    if (owner->indices.Data()[*nextIndex] == *position) {
        result = FUN_140a959a0(context, item, *position);
        ++*nextIndex;
        if (result == 1 && *nextIndex == owner->indices.size) {
            result = 0;
        }
    }
    ++*position;
    return result;
}
}   // namespace f4m_140a96050

// @f4 0x140a960f0
namespace f4m_140a960f0 {
class VisitContext;

// src: reasoned name. A list of 16-bit indices kept inline when the flag bit of its capacity word is set.
struct SmallIndexList {
    char unk00[8];
    uint32_t capacityFlags;  // 08
    char unk0C[4];
    union {
        uint16_t local[4];   // 10
        uint16_t* heap;      // 10
    };
    uint32_t size;           // 18

    const uint16_t* data() const
    {
        return (capacityFlags & 0x80000000) ? local : heap;
    }
};

// src: reasoned name. A functor that visits the items whose position is named by the next index of the list.
struct IndexListVisitor {
    SmallIndexList* list;   // 00
    uint32_t* next;         // 08
    uint32_t* position;     // 10
    VisitContext* context;  // 18
};

uint32_t FUN_140a95a50(VisitContext* context, void* item, uint32_t position);  // visits the item

// src: reasoned name (one instance of a functor template). Visits the item when its position is the next listed
// index, stopping (0) once the list is used up; counts the position either way and returns 1 to go on.
uint32_t FUN_140a960f0(IndexListVisitor* visitor, void* item)
{
    uint32_t result = 1;
    if (visitor->list->data()[*visitor->next] == *visitor->position) {
        result = FUN_140a95a50(visitor->context, item, *visitor->position);
        ++*visitor->next;
        if (result == 1 && *visitor->next == visitor->list->size) {
            result = 0;
        }
    }
    ++*visitor->position;
    return result;
}
}   // namespace f4m_140a960f0

// @f4 0x140a96190
namespace f4m_140a96190 {
// Per-item callback: 1 for no item. Otherwise points the first captured object at the item's data (and gives its
// child the item's count, at least 1), hands it to the second captured object (+0x10, with its +0x1c reset) for
// FUN_140a98c50, and returns whether the threshold DAT_14372a848 is above the result (+0x18). Real names unknown.

extern const float DAT_14372a848;

struct Item140a96190
{
    uint32_t count;   // 00
    void* data;       // 08
};

struct Child140a96190
{
    char unk00[0x20];
    uint32_t count;   // 20
};

struct First140a96190
{
    void Set(void* newData, uint32_t count)
    {
        data = newData;
        if (child)
            child->count = count < 1 ? 1 : count;
    }

    void* data;              // 00
    Child140a96190* child;   // 08
};

struct Second140a96190;
void FUN_140a98c50(First140a96190* first, Second140a96190* second);

struct Second140a96190
{
    bool Evaluate(First140a96190* newFirst)
    {
        first = newFirst;
        unk1c = 0;
        FUN_140a98c50(newFirst, this);
        return DAT_14372a848 > result;
    }

    char unk00[0x10];
    First140a96190* first;   // 10
    float result;            // 18
    uint32_t unk1c;          // 1c
};


struct Callback140a96190
{
    uint32_t operator()(const Item140a96190* item) const;

    First140a96190* first;     // 00
    Second140a96190* second;   // 08
};

uint32_t Callback140a96190::operator()(const Item140a96190* item) const
{
    uint32_t result = 1;
    if (item) {
        first->Set(item->data, item->count);
        result = second->Evaluate(first);
    }
    return result;
}
}   // namespace f4m_140a96190

// @f4 0x140a96a70
namespace f4m_140a96a70 {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// src: reasoned name. One 0x18-byte element of the compared arrays.
struct CompareElement18 {
    char bytes[0x18];
};

bool FUN_140aed0b0(const CompareElement18* left, const CompareElement18* right);  // whether two elements are equal

// A small array of 0x18-byte elements keeping up to 0x78 bytes inline (count at +0x80).
struct SmallElementArray78 : public BSTSmallArrayHeapAllocator<0x78>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::operator==, one instance of the template). Whether both arrays have the
// same count and equal elements in order.
bool FUN_140a96a70(const SmallElementArray78* array, const SmallElementArray78* other)
{
    bool equal = array->size == other->size;
    for (uint32_t i = 0; equal && i < array->size; ++i) {
        const CompareElement18* theirs = (other->capacityAndFlag & 0x80000000)
                                             ? reinterpret_cast<const CompareElement18*>(other->inlineData)
                                             : static_cast<const CompareElement18*>(other->heapData);
        const CompareElement18* ours = (array->capacityAndFlag & 0x80000000)
                                           ? reinterpret_cast<const CompareElement18*>(array->inlineData)
                                           : static_cast<const CompareElement18*>(array->heapData);
        equal = FUN_140aed0b0(&ours[i], &theirs[i]);
    }
    return equal;
}
}   // namespace f4m_140a96a70

// @f4 0x140a96af0
namespace f4m_140a96af0 {
// The object whose state is refreshed; its type is not in the shared headers.
struct TrackedObject;

void FUN_140aa1640(TrackedObject* object);
bool FUN_140aa43b0(TrackedObject* object);

bool FUN_140a96af0(TrackedObject* object, int force) {
    if (force && !FUN_140aa43b0(object))
        return false;
    FUN_140aa1640(object);
    return true;
}
}   // namespace f4m_140a96af0

// @f4 0x140a96b20
namespace f4m_140a96b20 {
void FUN_140aa5f10(void* first, void* second, uint32_t mode);  // the mode-0 step
bool FUN_140aa60e0(void* first, void* second, uint32_t mode);  // every other mode

// src: reasoned name (one instance of a template). Mode 0 runs 0x140aa5f10 and succeeds; other modes go to 0x140aa60e0.
bool FUN_140a96b20(void* first, void* second, uint32_t mode)
{
    if (mode == 0) {
        FUN_140aa5f10(first, second, mode);
        return true;
    }
    return FUN_140aa60e0(first, second, mode);
}
}   // namespace f4m_140a96b20
