// src/f4staging/f4blk_1416f0000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1416f0dd0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1416f0dd0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace AnimationSpeedInformationTypes {
struct RequestedSpeed {
    float value;
};
}

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;

    BSTTuple(const BSTTuple& other) : first(other.first), second(other.second) {}
};

template <class T>
class BSTArrayConstIterator {
public:
    BSTArrayConstIterator(const T* ptr) : current(ptr) {}
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    bool operator!=(BSTArrayConstIterator rhs) const { return current != rhs.current; }
private:
    const T* current;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const {
        if (!size) return nullptr;
        return static_cast<const T*>(this->data);
    }
    BSTArrayConstIterator<T> end() const {
        return size ? static_cast<const T*>(this->data) + size : nullptr;
    }
    bool SetAllocSize(uint32_t count) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::SetAllocSize(allocator, this->capacity, count, sizeof(T));
    }
    uint32_t Add(const T& item) {
        uint32_t index = AddUninitialized();
        if (index != UINT32_MAX)
            ConstructItems(index, 1, item);
        return index;
    }
    template <class U, class A>
    bool AppendTo(BSTArray<U, A>& arDestArray) const;

private:
    uint32_t AddUninitialized() {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        return BSTArrayBase::AddUninitialized(allocator, this->capacity, sizeof(T));
    }
    void ConstructItems(uint32_t index, uint32_t count, const T& item) {
        T* slot = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i, ++slot)
            new (slot) T(item);
    }
};

// src: PC_PDB_2019 0x1416f0dd0
template <>
template <>
bool BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>::AppendTo<
    BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>(
    BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator>& arDestArray) const
{
    const uint32_t needed = size + arDestArray.size;
    const bool reserved = arDestArray.capacity >= needed || arDestArray.SetAllocSize(needed);
    if (reserved) {
        for (const auto& item : *this)
            arDestArray.Add(item);
    }
    return reserved;
}
}   // namespace f4m_1416f0dd0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
