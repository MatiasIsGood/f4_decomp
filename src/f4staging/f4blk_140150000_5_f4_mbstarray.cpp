// src/f4staging/f4blk_140150000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x140155000
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140155000 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

template <class T1, class T2>
struct BSTTuple {
    BSTTuple(T1 aFirst, unsigned int aSecond) : first(aFirst)
    {
        second.i = aSecond;
    }

    T1 first;
    T2 second;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void* operator new(size_t aSize)
    {
        return MemoryManager::Instance().Allocate(aSize, 0, false);
    }

    T* begin()
    {
        return !size ? 0 : static_cast<T*>(this->data);
    }

    T* end()
    {
        return !size ? 0 : static_cast<T*>(this->data) + size;
    }

    T* AddUninitializedSlot()
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, this->capacity, static_cast<uint32_t>(sizeof(T)));
        if (idx != static_cast<uint32_t>(-1)) {
            return static_cast<T*>(this->data) + idx;
        }
        return 0;
    }
};

namespace BGSTypedFormValuePair {

union SharedVal {
    unsigned int i;
    float f;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> PairArray;

static inline Pair* FindPair(PairArray* apPairs, const TESForm* apForm)
{
    Pair* found = 0;
    if (apPairs) {
        Pair* it = apPairs->begin();
        Pair* end = apPairs->end();
        for (; it != end; ++it) {
            if (it->first == apForm) {
                found = it;
                break;
            }
        }
    }
    return found;
}

// src: PC_PDB_2019 0x140155000
void SetFormValue(PairArray*& arpPairs, const TESForm* apForm, unsigned int auiValue)
{
    Pair* found = FindPair(arpPairs, apForm);
    if (found) {
        found->second.i = auiValue;
        return;
    }

    if (!arpPairs) {
        arpPairs = new PairArray();
    }

    Pair* slot = arpPairs->AddUninitializedSlot();
    if (slot) {
        new (slot) Pair(const_cast<TESForm*>(apForm), auiValue);
    }
}

} // namespace BGSTypedFormValuePair
}   // namespace f4m_140155000
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140155140
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140155140 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESForm;

// src: PC_PDB_2019 (BSTTuple<A,B>: two members)
template <class A, class B>
struct BSTTuple
{
    BSTTuple() {}
    BSTTuple(const A& arFirst, const B& arSecond) : first(arFirst), second(arSecond) {}
    BSTTuple(const BSTTuple& arOther) : first(arOther.first), second(arOther.second) {}

    A first;    // 0x0
    B second;   // 0x8
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: reasoned (the engine's heap new, inline: the game calls MemoryManager::Allocate(size, 0, false) directly)
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }

    // null at both ends when empty (the game tests the size for each)
    T* begin() { return size == 0 ? 0 : static_cast<T*>(data); }
    T* end() { return size == 0 ? 0 : static_cast<T*>(data) + size; }

    // src: reasoned (BSTArray::Add: AddUninitialized, then copy-construct the item in place)
    void Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
        {
            T* pItem = static_cast<T*>(data) + uiIndex;
            if (pItem)
                ::new (pItem) T(arItem);
        }
    }
};

namespace BGSTypedFormValuePair
{
// src: PC_PDB_2019 (BGSTypedFormValuePair::SharedVal: the value as a float or an integer)
union SharedVal
{
    float fValue;
    unsigned int uiValue;
};

typedef BSTTuple<TESForm*, SharedVal> Pair;
typedef BSTArray<Pair, BSTArrayHeapAllocator> PairArray;

void SetFormValueFloat(PairArray*& arpPairs, const TESForm* apForm, float afValue);

// src: reasoned name (the pair for a form, or none)
inline Pair* FindPair(PairArray* apPairs, const TESForm* apForm)
{
    Pair* pResult = 0;
    if (apPairs)
    {
        for (Pair* pPair = apPairs->begin(), *pEnd = apPairs->end(); pPair != pEnd; ++pPair)
        {
            if (pPair->first == apForm)
            {
                pResult = pPair;
                break;
            }
        }
    }
    return pResult;
}
}

// src: PC_PDB_2019 0x140155140
void BGSTypedFormValuePair::SetFormValueFloat(PairArray*& arpPairs, const TESForm* apForm, float afValue)
{
    Pair* pPair = FindPair(arpPairs, apForm);
    if (pPair)
        pPair->second.fValue = afValue;
    else
    {
        if (!arpPairs)
            arpPairs = new PairArray;
        // Q14: the pair is filled member by member (the float goes into the union through memory and is copied as an
        // integer, as in the game; building it with the two-argument constructor from a SharedVal adds a second temporary)
        Pair kPair;
        kPair.first = const_cast<TESForm*>(apForm);
        kPair.second.fValue = afValue;
        arpPairs->Add(kPair);
    }
}
}   // namespace f4m_140155140
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
