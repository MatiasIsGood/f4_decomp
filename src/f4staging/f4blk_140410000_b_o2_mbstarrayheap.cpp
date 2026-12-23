// src/f4staging/f4blk_140410000_b_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x14041b2f0
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14041b2f0 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x14041b2f0 (function name, parameter and the locals)
// src: PDB 1.10.155 (class, struct, enumeration, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PDB 1.10.155 (base; the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    // Checked downcast: the form itself when its type is T's, otherwise null.
    template <class T>
    T* As()
    {
        if (cFormType == T::kFormType)
            return static_cast<T*>(this);
        return 0;
    }

    uint8_t unknown020[0x48];
};

// src: PDB 1.10.155 (base, the size, 0xa8)
class BGSComponent : public TESBoundObject
{
public:
    uint8_t unknown068[0x40];
};

namespace BGSTypedFormValuePair
{
    // src: PDB 1.10.155 (union)
    union SharedVal
    {
        unsigned int i;
        float f;
    };
}

template <class T, class TAllocator>
class BSTArray;

// src: PDB 1.10.155 (struct)
template <class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// src: PC_PDB_2019 0x140154f60 (GetFormValue, with its parameters apPairs and apForm); src: PDB 1.10.155 (the namespace)
namespace BGSTypedFormValuePair
{
    unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs, const TESForm* apForm);
}

// src: PDB 1.10.155 (class template, member, the dereference)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (members, the nested class Stack with its member uiCount; the size, 0x10)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        uint8_t unknown000[0x20];
        unsigned int uiCount;   // 20
        unsigned short usFlags; // 24
    };

    // src: PC_PDB_2019 0x1401a61d0 (SumStackCounts)
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject; // 00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData; // 08
};

// src: PDB 1.10.155 (base, members; the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    enum { kFormType = 0x23 };

    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA; // 158
    unsigned char* pDisplayIndexA; // 160
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of TESObjectREFR::GetComponentItemCount, at namespace scope; its call operator runs inside the FUN_14041b2f0 instance below.
// src: PDB 1.10.155 (the captured locals' names and kinds)
struct ComponentCountVisit
{
    BGSComponent*& apComponent;
    bool& abCountComponents;
    unsigned int& uicount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESBoundObject* form = arItem.pObject;
        TESObjectMISC* misc = (form && form->cFormType == TESObjectMISC::kFormType) ? form->As<TESObjectMISC>() : 0;
        if (misc)
        {
            BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apPairs = misc->pComponentDataA; // Q14: the misc item's component value array, kept for the bytes (the PDB lists no such local; read at its use instead, the target DIFFERs)
            unsigned int uiValue = BGSTypedFormValuePair::GetFormValue(apPairs, apComponent);
            unsigned int uiClamped = abCountComponents ? uiValue : (uiValue < 1 ? uiValue : 1);
            uicount += arItem.SumStackCounts() * uiClamped;
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (class template, the const iterator)
template <class T>
class BSTArrayConstIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}

    const T* pCurrent;
};

// src: PDB 1.10.155 (class template over the kit's allocator and base: begin, end and the member template ForEach)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    void* QBuffer() { return TAllocator::QBuffer(); }
    const void* QBuffer() const { return TAllocator::QBuffer(); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }

    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0]); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(size == 0 ? 0 : &(*this)[0] + size); }
};

// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_15f9e00c4028d9157d840fec7e58663e> > (functor)
// (src: PDB 1.10.155 0x14041b2f0): the one instance this unit defines; the shared map has no name for it, so it is
// written under its FUN_ name.
BSContainer::ForEachResult FUN_14041b2f0(const BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>& arArray,
                                         const ComponentCountVisit& functor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BSTArrayConstIterator<BGSInventoryItem> iter = arArray.begin(), iterEnd = arArray.end(); iter != iterEnd; ++iter)
    {
        eResult = functor(*iter);
        if (eResult != BSContainer::Continue) break;
    }
    return eResult;
}
}   // namespace f4m_14041b2f0
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
