// src/f4staging/f4blk_140b70000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140b755a0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140b755a0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSPlatform
{
    class BSUserContent
    {
    public:
        BSUserContent& operator=(const BSUserContent& other);

    private:
        unsigned char opaqueState[0x158];
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t newSize);

    template <class U, class OtherAllocator>
    bool CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const;

    bool empty() const { return size == 0; }
    const T* begin() const { return empty() ? 0 : static_cast<const T*>(data); }
    const T* end() const { return empty() ? 0 : static_cast<const T*>(data) + size; }
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    bool Reserve(uint32_t newCapacity)
    {
        if (capacity < newCapacity)
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            return SetAllocSize(functor, capacity, newCapacity, sizeof(T));
        }
        return true;
    }

    void Append(const T& value)
    {
        uint32_t index;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            index = AddUninitialized(functor, capacity, sizeof(T));
        }
        if (index != static_cast<uint32_t>(-1))
            ConstructItems<const T&>(index, 1, value);
    }

private:
    template <class Arg> void ConstructItems(uint32_t index, uint32_t count, Arg&& value);
};

// src: PC_PDB_2019 0x140b755a0
template <class T, class Allocator>
template <class U, class OtherAllocator>
bool BSTArray<T, Allocator>::CopyTo(BSTArray<U, OtherAllocator>& arDestArray) const
{
    if (arDestArray.size >= this->size)
    {
        struct Iterator { const T* rz_it; };
        Iterator it = { this->begin() };
        const T* last = this->end();
        uint32_t copyIndex = 0;
        for (; it.rz_it != last; ++it.rz_it)
            arDestArray[copyIndex++] = *it.rz_it;
        arDestArray.SetSize(this->size);
        return true;
    }

    if (!arDestArray.Reserve(this->size))
        return false;

    const uint32_t destSize = arDestArray.size;
    struct Iterator2 { const T* rz_it; };
    Iterator2 it2 = { this->begin() };
    const T* last2 = this->end();
    uint32_t appendIndex = 0;
    for (; it2.rz_it != last2; ++it2.rz_it)
    {
        if (appendIndex < destSize)
            arDestArray[appendIndex++] = *it2.rz_it;
        else
            arDestArray.Append(*it2.rz_it);
    }
    return true;
}

template bool BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>::
    CopyTo<BSPlatform::BSUserContent, BSTArrayHeapAllocator>(
        BSTArray<BSPlatform::BSUserContent, BSTArrayHeapAllocator>& arDestArray) const;
}   // namespace f4m_140b755a0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
