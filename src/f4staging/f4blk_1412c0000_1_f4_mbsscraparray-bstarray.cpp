// src/f4staging/f4blk_1412c0000_1_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <new>

// @f4 0x1412c1e00
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1412c1e00 {
// src: PC_PDB_2019 0x1412c1e00
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;
class BGSLocation;

template <class T> class NiPointer
{
public:
    NiPointer(T* pObject = 0) : m_pObject(pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& ptr) : m_pObject(ptr.m_pObject) { T* p = ptr.m_pObject; if (p) p->IncRefCount(); m_pObject = p; }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T> class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    ~BSScrapArray()
    {
        T* pData = static_cast<T*>(this->data);
        if (pData) {
            uint32_t n = this->size;
            for (uint32_t i = 0; i < n; ++i) pData[i].~T();
            this->Deallocate();
            this->size = 0;
        }
    }
    template <class U> void push_back(const U& item)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
        uint32_t uiIndex = this->AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF) new (&static_cast<T*>(this->data)[uiIndex]) T(item);
    }
};

class BGSKeyword
{
public:
    enum KeywordType {};
    static BGSKeyword* GetTypedKeywordByIndex(KeywordType eType, unsigned short usIndex);
};

class BGSLocation
{
public:
    BGSLocation* FindLocationWithKeyword(const BGSKeyword* apKeyword);
};

template <int N> class BGSTypedKeywordValue { public: unsigned short usIndex; };
template <int N> class BGSTypedKeywordValueArray { public: BGSTypedKeywordValue<N>* pArray; uint32_t uiSize; };
class BGSAttachParentArray : public BaseFormComponent, public BGSTypedKeywordValueArray<2> {};

class BGSInventoryItem
{
public:
    class Stack;
    TESBoundObject* pObject;
    Stack* pStackData;
};

namespace Workshop {
    TESObjectREFR* GetWorkshop(TESObjectREFR& arRef);
    void GetWorkshopContainer(TESObjectREFR& arWorkshop, NiPointer<TESObjectREFR>& arContainer);
    void AddOtherContainers(BSScrapArray<NiPointer<TESObjectREFR> >& arContainers, const BGSLocation* apLocation, bool abFlag);
}
namespace UIUtils {
    bool ShouldShowModSlot(const BGSKeyword* apKeyword, const BGSInventoryItem* apItem, const BGSInventoryItem::Stack* apStack, const BSScrapArray<NiPointer<TESObjectREFR> >& arContainers);
}

TESObjectREFR* FUN_140481000(TESObjectREFR* apRef, BGSKeyword* apKeyword);   // TESObjectREFR::GetLinkedRef
BGSLocation* FUN_14040eff0(const TESObjectREFR* apRef);   // TESObjectREFR::GetCurrentLocation

extern BGSKeyword* DAT_1458e34b8;
extern BGSKeyword* DAT_1458dffb0;

struct ShowSlotFunctor
{
    ShowSlotFunctor(const BGSInventoryItem& arItem, const BSScrapArray<NiPointer<TESObjectREFR> >& arContainers, bool& arShow) : rItem(arItem), rContainers(arContainers), rShow(arShow) {}
    bool operator()(BGSKeyword* apKeyword)
    {
        rShow = UIUtils::ShouldShowModSlot(apKeyword, &rItem, rItem.pStackData, rContainers);
        return !rShow;
    }
    const BGSInventoryItem& rItem;
    const BSScrapArray<NiPointer<TESObjectREFR> >& rContainers;
    bool& rShow;
};

bool FUN_1412c1e00(TESObjectREFR* apWorkbenchRef, TESObjectREFR* apInventoryRef, const BGSInventoryItem& arItem, BGSAttachParentArray* apArray)
{
    bool shouldShowASlot = false;
    BSScrapArray<NiPointer<TESObjectREFR> > looseModContainersA;
    ShowSlotFunctor kFunctor(arItem, looseModContainersA, shouldShowASlot);
    TESObjectREFR* pWorkshop = apWorkbenchRef ? Workshop::GetWorkshop(*apWorkbenchRef) : 0;
    TESObjectREFR* pLinked = 0;
    looseModContainersA.push_back(apInventoryRef);
    if (apWorkbenchRef) {
        looseModContainersA.push_back(apWorkbenchRef);
        pLinked = DAT_1458e34b8 ? FUN_140481000(apWorkbenchRef, DAT_1458e34b8) : 0;
        if (pLinked) looseModContainersA.push_back(pLinked);
    }
    if (!pWorkshop && pLinked) pWorkshop = Workshop::GetWorkshop(*pLinked);
    if (pWorkshop) {
        NiPointer<TESObjectREFR> spcont;
        Workshop::GetWorkshopContainer(*pWorkshop, spcont);
        if (spcont) looseModContainersA.push_back(spcont);
        const BGSLocation* pLocation = (pWorkshop && FUN_14040eff0(pWorkshop)) ? FUN_14040eff0(pWorkshop)->FindLocationWithKeyword(DAT_1458dffb0) : 0;
        Workshop::AddOtherContainers(looseModContainersA, pLocation, false);
    }
    if (apArray) {
        for (uint32_t i = 0; i < apArray->uiSize; ++i) {
            if (!kFunctor(BGSKeyword::GetTypedKeywordByIndex((BGSKeyword::KeywordType)2, apArray->pArray[i].usIndex))) break;
        }
    }
    return shouldShowASlot;
}
}   // namespace f4m_1412c1e00
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
