// src/f4staging/f4blk_140410000_e_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESForm.h"
#include <new>

// @f4 0x14041e7e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14041e7e0 {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSComponent : public TESForm {};

template <class K, class V>
struct BSTTuple;

namespace BGSTypedFormValuePair {
    union SharedVal;
    unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apPairs, const TESForm* apForm);
}

class TESObjectMISC : public TESForm {
public:
    unsigned char unk20[0x158 - 0x20];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pComponentData;
};

typedef BSTArray<TESForm*, BSScrapArrayAllocator> FormScrapArray;

struct ContainerObject {
    unsigned int uiCount;
    TESForm* pObject;
};

struct EntryData {
    unsigned char unk00[0x20];
    unsigned int uiCount;
};

struct CurrentEntry {
    TESForm* pObject;
    EntryData* pData;
    TESForm* QObject() const { return pObject; }
};

struct ComponentFilter {
    BGSComponent*& rpComponent;
    FormScrapArray& rFound;
};

class TESContainer {
public:
    template <class F>
    BSContainer::ForEachResult ForEachContainerObject(const F& arFunc);

    unsigned char unk00[8];
    ContainerObject** pContainerObjectsA;
    unsigned int uiNumContainerObjects;
};

__forceinline void SetCurrent(CurrentEntry& arCurrent, ContainerObject& arObject)
{
    unsigned int count = arObject.uiCount;
    arCurrent.pObject = arObject.pObject;
    if (arCurrent.pData)
        arCurrent.pData->uiCount = count < 1 ? 1 : count;
}

__forceinline unsigned int AddUninitialized(FormScrapArray& arArray)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&arArray);
    return arArray.AddUninitialized(functor, arArray.QAllocSize(), sizeof(TESForm*));
}

__forceinline void Push(FormScrapArray& arArray, TESForm* const& arItem)
{
    unsigned int slot = AddUninitialized(arArray);
    if (slot != 0xffffffff) {
        new (static_cast<TESForm**>(arArray.data) + slot) TESForm*(arItem);
    }
}

__forceinline unsigned int Find(const FormScrapArray& arArray, TESForm* const& arItem)
{
    unsigned int index = 0xffffffff;
    for (unsigned int i = 0; i < arArray.size && index == 0xffffffff; ++i)
        if (static_cast<TESForm* const*>(arArray.data)[i] == arItem)
            index = i;
    return index;
}

__forceinline void AddUniqueForm(CurrentEntry& arCurrent, ComponentFilter& arFilter)
{
    TESObjectMISC* misc = arCurrent.QObject() && arCurrent.QObject()->cFormType == 0x23   // ENUM_FORM_ID kMISC
        ? static_cast<TESObjectMISC*>(arCurrent.QObject()) : 0;
    if (misc && BGSTypedFormValuePair::GetFormValue(misc->pComponentData, arFilter.rpComponent)) {
        TESForm* item = arCurrent.pObject;
        FormScrapArray& found = arFilter.rFound;
        if (Find(found, item) == 0xffffffff)
            Push(found, item);
    }
}

namespace {
class Collect {
public:
    CurrentEntry& rCurrent;
    ComponentFilter& rFilter;

    __forceinline BSContainer::ForEachResult operator()(ContainerObject& arObject) const
    {
        SetCurrent(rCurrent, arObject);
        AddUniqueForm(rCurrent, rFilter);
        return BSContainer::kContinue;
    }
};
}

// src: PC_PDB_2019 0x14041e7e0
template <class F>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const F& arFunc)
{
    for (unsigned int i = 0; i < uiNumContainerObjects; ++i) {
        ContainerObject* object = pContainerObjectsA[i];
        if (object) {
            if (arFunc(*object) == BSContainer::kStop)
                return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<Collect>(const Collect&);
}   // namespace f4m_14041e7e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
