// src/f4staging/f4blk_140bb0000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140bb43e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140bb43e0 {
// src: PC_PDB_2019 0x140bb43e0
#define BSTARRAY_SPECIAL_MEMBERS

class TESBoundObject;

template <class A, class B>
struct BSTTuple {
    BSTTuple() {}
    BSTTuple(const A& a, const B& b) : first(a), second(b) {}
    BSTTuple(const BSTTuple& r) : first(r.first), second(r.second) {}

    A first;
    B second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    BSTArray(const BSTArray& aCopy);
    ~BSTArray() {}

    const T* begin() const {
        const T* p = 0;
        if (this->size) {
            p = static_cast<const T*>(this->data);
        }
        return p;
    }

    const T* end() const {
        const T* p = 0;
        if (this->size) {
            p = static_cast<const T*>(this->data) + this->size;
        }
        return p;
    }

    void push_back(const T& arValue) {
        uint32_t uiIndex = this->AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this),
            this->capacity,
            sizeof(T));
        if (uiIndex != 0xFFFFFFFFu) {
            T* pSlot = static_cast<T*>(this->data) + uiIndex;
            if (pSlot) {
                ::new (pSlot) T(arValue);
            }
        }
    }
};

template <class T, class Allocator>
BSTArray<T, Allocator>::BSTArray(const BSTArray& aCopy) {
    this->InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), aCopy.size, sizeof(T));
    const T* pBegin = aCopy.begin();
    const T* pEnd = aCopy.end();
    for (const T* it = pBegin; it != pEnd; ++it) {
        this->push_back(*it);
    }
}

template BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator>::BSTArray(
    const BSTArray<BSTTuple<TESBoundObject*, unsigned int>, BSTArrayHeapAllocator>& aCopy);
}   // namespace f4m_140bb43e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
