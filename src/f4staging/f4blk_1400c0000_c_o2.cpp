// src/f4staging/f4blk_1400c0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1400cc000
namespace f4m_1400cc000 {
// src: reasoned name
bool EqualUInt32Arrays(const BSTArrayHeapAllocator* left, const BSTArrayHeapAllocator* right)
{
    const uint32_t count = reinterpret_cast<const BSTArrayBase*>(left + 1)->size;
    bool equal = false;

    if (reinterpret_cast<const BSTArrayBase*>(right + 1)->size == count) {
        equal = true;
        for (uint32_t i = 0; i < count && equal; ++i) {
            equal = static_cast<const uint32_t*>(left->data)[i] ==
                    static_cast<const uint32_t*>(right->data)[i];
        }
    }

    return equal;
}
}   // namespace f4m_1400cc000

// @f4 0x1400cc060
namespace f4m_1400cc060 {
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    bool operator==(const BGSObjectInstance& other) const {
        return other.object == object && other.instanceData == instanceData;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cc060
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> InstanceArray;
template bool CompareArrays<BGSObjectInstance, ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const InstanceArray&, const InstanceArray&, const ArrayEqualFunctor<BGSObjectInstance, BGSObjectInstance>&);
}   // namespace f4m_1400cc060

// @f4 0x1400cc0d0
namespace f4m_1400cc0d0 {
class TESBoundObject;
class TBO_InstanceData;

class BGSObjectInstance {
public:
    TESBoundObject* object;
    TBO_InstanceData* instanceData;

    bool operator==(const BGSObjectInstance& other) const {
        return other.object == object && other.instanceData == instanceData;
    }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cc0d0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef BSTArray<BGSObjectInstance, BSTArrayHeapAllocator> InstanceArray;
template bool CompareArrays<BGSObjectInstance, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const InstanceArray&, const InstanceArray&);
}   // namespace f4m_1400cc0d0

// @f4 0x1400cc140
namespace f4m_1400cc140 {
class ExtraAttachedArrows3D {
public:
    class DataItem {
    public:
        void* arrow;
        void* attachment;
        void* sceneData;

        bool operator==(const DataItem& other) const {
            return arrow == other.arrow && attachment == other.attachment;
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class L, class R>
struct ArrayEqualFunctor {
    bool operator()(const L& left, const R& right) const { return left == right; }
};

template<class T, class F, class A, class B>
// src: PC_PDB_2019 0x1400cc140
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray, const F& arFunctor) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arFunctor(arArray[i], arOtherArray[i]);
    }
    return equal;
}

typedef ExtraAttachedArrows3D::DataItem ArrowItem;
typedef BSTArray<ArrowItem, BSTArrayHeapAllocator> ArrowArray;
template bool CompareArrays<ArrowItem, ArrayEqualFunctor<ArrowItem, ArrowItem>, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const ArrowArray&, const ArrowArray&, const ArrayEqualFunctor<ArrowItem, ArrowItem>&);
}   // namespace f4m_1400cc140

// @f4 0x1400cc1b0
namespace f4m_1400cc1b0 {
class ExtraAttachedArrows3D {
public:
    class DataItem {
    public:
        void* arrow;
        void* attachment;
        void* sceneData;

        bool operator==(const DataItem& other) const {
            return arrow == other.arrow && attachment == other.attachment;
        }
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](unsigned index) const {
        return static_cast<const T*>(this->data)[index];
    }
};

template<class T, class A, class B>
// src: PC_PDB_2019 0x1400cc1b0
bool CompareArrays(const BSTArray<T, A>& arArray, const BSTArray<T, B>& arOtherArray) {
    bool equal = false;
    if (arOtherArray.size == arArray.size) {
        equal = true;
        for (unsigned i = 0; i < arArray.size && equal; ++i)
            equal = arArray[i] == arOtherArray[i];
    }
    return equal;
}

typedef ExtraAttachedArrows3D::DataItem ArrowItem;
typedef BSTArray<ArrowItem, BSTArrayHeapAllocator> ArrowArray;
template bool CompareArrays<ArrowItem, BSTArrayHeapAllocator, BSTArrayHeapAllocator>(
    const ArrowArray&, const ArrowArray&);
}   // namespace f4m_1400cc1b0

// @f4 0x1400cc580
namespace f4m_1400cc580 {
// ForEachResult, the iterator and the Remove helpers below are reasoned names (only ConditionalRemove is from the symbols).
namespace BSContainer {
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

namespace BreakableFXManager {
    // One playing effect. Only its size (0x28) is used here; the field meanings are not confirmed.
    struct ActiveFX {
        void* fx;
        void* owner;
        void* node;
        void* effect;
        void* sound;
    };
}

// Stand-in for the lambda type of the original call site (it has no name in source).
struct ActiveFXRemoveTest;
// The lambda's operator(): sets abDelete for an entry to remove, returns Stop to end the walk.
BSContainer::ForEachResult FUN_1400ca740(const ActiveFXRemoveTest* functor, BreakableFXManager::ActiveFX* item, bool& abDelete);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(BSTArray* array, uint32_t index) : ptr(array->size == 0 ? 0 : static_cast<T*>(array->data) + index) {}
        ~iterator() {}
        bool operator!=(const iterator& other) const { return ptr != other.ptr; }
        T* ptr;
    };


    void RemoveFast(uint32_t index, uint32_t count)
    {
        uint32_t moveCount = count;
        if (size - index - count < count)
            moveCount = size - index - count;
        MoveItems(this->data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }

    void RemoveAt(uint32_t index, uint32_t count)
    {
        if (size == count) {
            if (this->data)
                size = 0;
        } else {
            MoveItems(this->data, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    template <class F>
    void ConditionalRemove(const F& aFunctor, bool abRemoveFast);
};

struct ActiveFXRemoveTest {
};

// src: PC_PDB_2019 0x1400cc580
template <>
template <>
void BSTArray<BreakableFXManager::ActiveFX, BSTArrayHeapAllocator>::ConditionalRemove<ActiveFXRemoveTest>(const ActiveFXRemoveTest& aFunctor, bool abRemoveFast)
{
    iterator it(this, 0);
    BSContainer::ForEachResult result = BSContainer::Continue;
    while (it != iterator(this, size) && result == BSContainer::Continue) {
        bool bshouldDelete = false;
        result = FUN_1400ca740(&aFunctor, it.ptr, bshouldDelete);
        if (bshouldDelete) {
            uint32_t index;
            if (abRemoveFast) {
                index = (uint32_t)(it.ptr - static_cast<BreakableFXManager::ActiveFX*>(data));
                RemoveFast(index, 1);
                it = iterator(this, index);
            } else {
                index = (uint32_t)(it.ptr - static_cast<BreakableFXManager::ActiveFX*>(data));
                RemoveAt(index, 1);
                it = iterator(this, index);
            }
        } else {
            it.ptr++;
        }
    }
}
}   // namespace f4m_1400cc580

// @f4 0x1400ccd20
namespace f4m_1400ccd20 {
struct FixedString_1400ccd20
{
    void* data;
    void* unk08;
};

void FUN_141b41d70(void* destination, const FixedString_1400ccd20* source);

struct Slot_1400ccd20
{
    void* unk00;
    void* unk08;
};

struct Owner_1400ccd20
{
    Slot_1400ccd20* slots;
};

void FUN_1400ccd20(Owner_1400ccd20* owner, uint32_t index, uint32_t count, const FixedString_1400ccd20* source)
{
    Slot_1400ccd20* slot = (Slot_1400ccd20*)((char*)owner->slots + ((uint64_t)index << 4));
    for (uint32_t i = 0; i < count; ++i)
    {
        if (slot != 0)
        {
            FUN_141b41d70(slot, source);
            slot->unk08 = source->unk08;
        }
        ++slot;
    }
}
}   // namespace f4m_1400ccd20

// @f4 0x1400cce20
namespace f4m_1400cce20 {
extern "C" void FUN_140031370(void* entry, const void* value);

// src: reasoned name
void ApplyValueToEntryRange(void* storage, uint32_t first, uint32_t count, const void* value)
{
    if (*static_cast<const uint32_t*>(storage) & 0x80000000u)
        storage = static_cast<uint8_t*>(storage) + 8;
    else
        storage = *reinterpret_cast<void**>(static_cast<uint8_t*>(storage) + 8);

    uintptr_t entry = static_cast<uintptr_t>(first) * 0x70 +
                      reinterpret_cast<uintptr_t>(storage);
    if (count)
    {
        size_t remaining = count;
        do
        {
            if (entry)
                FUN_140031370(reinterpret_cast<void*>(entry), value);
            entry += 0x70;
        } while (--remaining);
    }
}
}   // namespace f4m_1400cce20

// @f4 0x1400ccef0
namespace f4m_1400ccef0 {
void* FUN_141b41fe0(void* context);
void FUN_14003b0a0(void* item, void* arg, uint32_t flags);

struct Item118_1400ccef0
{
    uint8_t unk000[0x108];
    void* unk108;
    uint32_t unk110;
    uint8_t unk114[4];
};

struct ItemTable_1400ccef0
{
    uint64_t unk00;
    Item118_1400ccef0* items;
};

void FUN_1400ccef0(ItemTable_1400ccef0* table, uint32_t index, uint32_t count, void* context)
{
    Item118_1400ccef0* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (item)
        {
            void* value = FUN_141b41fe0(context);
            item->unk108 = 0;
            item->unk110 = 0;
            FUN_14003b0a0(item, value, 0);
        }
        ++item;
    }
}
}   // namespace f4m_1400ccef0

// @f4 0x1400ccf70
namespace f4m_1400ccf70 {
struct BSFixedString;
void FUN_141b41d70(BSFixedString* string, const BSFixedString* source) throw();

// A pooled, shared string.  src: modding community
struct BSFixedString {
    BSFixedString(const BSFixedString& other) throw() { FUN_141b41d70(this, &other); }

    void* data;
};

// Two strings that belong together.
struct StringPair {
    StringPair(const BSFixedString& first, const BSFixedString& second) throw() : first(first), second(second) {}

    BSFixedString first;
    BSFixedString second;
};

struct StringPairArray {
    void FUN_1400ccf70(uint32_t start, uint32_t count, const BSFixedString& first, const BSFixedString& second);

    StringPair* data;
};

// Builds `count` elements starting at index `start`, each as a copy of the two strings.
void StringPairArray::FUN_1400ccf70(uint32_t start, uint32_t count, const BSFixedString& first,
                                    const BSFixedString& second)
{
    StringPair* elements = &data[start];
    for (uint32_t i = 0; i < count; ++i) {
        new (&elements[i]) StringPair(first, second);
    }
}
}   // namespace f4m_1400ccf70
