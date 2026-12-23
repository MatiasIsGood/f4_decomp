// src/f4staging/f4blk_140410000_e_o2_mbstarrayheap.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"

// @f4 0x14041ee60
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace f4m_14041ee60 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PDB 1.10.155 0x14041ee60 (function name, parameter and the locals)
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

// src: PDB 1.10.155 (class template, member, the dereference and GetPtr)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* GetPtr() const { return pPtr; }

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

        uint8_t unknown008[0x18];
        unsigned int uiCount;    // 20
        unsigned short usFlags;  // 24
        uint8_t unknown026[0x2];
    };

    void SetBaseObject(TESBoundObject* apObject, unsigned int auiCount)
    {
        pObject = apObject;
        if (spStackData.GetPtr())
            spStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    // src: PC_PDB_2019 0x1401a61d0 (SumStackCounts)
    unsigned int SumStackCounts() const;

    TESBoundObject* pObject; // 00
    BSTSmartPointer<Stack, BSTSmartPointerIntrusiveRefCount> spStackData; // 08
};

// src: PDB 1.10.155 (base, members; the size, 0x168)
class TESObjectMISC : public TESBoundObject
{
public:
    enum
    {
        kFormType = 0x23
    };

    uint8_t unknown068[0xf0];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentDataA; // 158
    unsigned char* pDisplayIndexA; // 160
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of TESObjectREFR::GetComponentItemCount, at namespace scope; its call operator runs inside the FUN_14041ee60 instance below.
// src: PDB 1.10.155 (the captured locals' names and kinds)
struct ComponentCountVisit
{
    BGSComponent*& apComponent;
    bool& abCountComponents;
    unsigned int& uicount;

    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        TESBoundObject* pForm = arItem.pObject;
        TESObjectMISC* pMisc = (pForm && pForm->cFormType == TESObjectMISC::kFormType) ? pForm->As<TESObjectMISC>() : 0;
        if (pMisc)
        {
            BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponents = pMisc->pComponentDataA; // Q14: the component-data array pointer, kept for the bytes (the PDB lists no such local; read at its use instead, the target DIFFERs)
            unsigned int uiValue = BGSTypedFormValuePair::GetFormValue(pComponents, apComponent);
            unsigned int uiClamped = abCountComponents ? uiValue : (uiValue < 1 ? uiValue : 1);
            uicount += arItem.SumStackCounts() * uiClamped;
        }
        return BSContainer::Continue;
    }
};

class ContainerItemExtra;

// src: PDB 1.10.155 (members; the size, 0x18)
struct ContainerObject
{
    int i_count;                  // 00
    TESBoundObject* pObj;         // 08
    ContainerItemExtra* pItemExtra; // 10
};

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// It is the lambda of TESObjectREFR::ForEachInventoryItem, at namespace scope; its call operator runs inside the FUN_14041ee60 instance below.
// src: PDB 1.10.155 (the captured locals' names and kinds)
struct ContainerItemVisit
{
    BGSInventoryItem& ritem;
    const ComponentCountVisit& arFunctor;

    BSContainer::ForEachResult operator()(ContainerObject* apContObj) const
    {
        if (apContObj)
        {
            ritem.SetBaseObject(apContObj->pObj, apContObj->i_count);
            arFunctor(ritem);
        }
        return BSContainer::Continue;
    }
};

// src: PDB 1.10.155 (class, base, members and the member template ForEachContainerObject; the size, 0x18)
class TESContainer : public BaseFormComponent
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachContainerObject(const TFunctor& arFunc);

    // TESContainer::ForEachContainerObject<<lambda_d6ae7bb7702d96b56d9ec64ca8e16014> > (arFunc) (src: PDB 1.10.155 0x14041ee60): the one instance
    // this unit defines; the shared map has no name for it, so it is written under its FUN_ name.
    BSContainer::ForEachResult FUN_14041ee60(const ContainerItemVisit& arFunc);

    ContainerObject** pContainerObjectsA;   // 08
    unsigned int uiNumContainerObjects;     // 10
};

// src: PDB 1.10.155 0x14041ee60
BSContainer::ForEachResult TESContainer::FUN_14041ee60(const ContainerItemVisit& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (unsigned int uiIndex = 0; uiIndex < uiNumContainerObjects; ++uiIndex)
    {
        eResult = arFunc(pContainerObjectsA[uiIndex]);
        if (eResult != BSContainer::Continue) break;
    }
    return eResult;
}
}   // namespace f4m_14041ee60
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
