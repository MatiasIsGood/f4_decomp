#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSPointerHandle.h"
#include "TESForm.h"
#include "TESObjectREFR.h"

// Names and layouts: src: PDB 1.10.155 unless noted.

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class BGSKeyword;
class TBO_InstanceData;
class TESCondition;
class TESQuest;
class ExtraDataList;
class BGSEncounterZone;

// One bit of a flags word.
template <unsigned Bit>
inline bool TestFlag(unsigned int auiFlags)
{
    return ((auiFlags >> Bit) & 1) != 0;
}

// The keyword test the shared IKeywordFormBase does not name yet (slot 1).
struct IKeywordFormBase_vtbl
{
    void* dtr;
    bool (*HasKeyword)(const IKeywordFormBase* apThis, const BGSKeyword* apKeyword, const TBO_InstanceData* apData);
};

// shared/tesforms/world/bgslocation.h
class BGSLocation : public TESForm
{
public:
    unsigned char pad20[0x18];          // TESFullName's component
    IKeywordFormBase keywords;          // 0x38, BGSKeywordForm's component
    unsigned char pad40[0x30];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hWorldLocMarker;   // 0x70
    unsigned char pad74[0xc0];
    bool bCleared;                      // 0x134
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// The counted pointer the pointer handle manager hands back.
template<class T> class NiPointer
{
public:
    NiPointer() : m_pObject(nullptr) {}

    T* m_pObject;
};

// The form data a condition is checked against.
struct ConditionCheckParams
{
    unsigned char data[0x70];
};

// The alias of a quest that a location is looked for.
class BGSLocAlias
{
public:
    unsigned char pad00[0x1c];
    unsigned int uiFlags;        // 0x1c
    unsigned char pad20[0x20];
    TESCondition* pConditions;   // 0x40
};

// BSTArray<BGSLocation*,BSScrapArrayAllocator>
typedef BSTArray<BGSLocation*, BSScrapArrayAllocator> LocationArray;

// The visitor that collects the locations a quest alias may point at.
class GetAllGoodLocationsFunctor
{
public:
    BSContainer::ForEachResult operator()(TESForm* apForm);

    BGSLocAlias* pAlias;                 // 0x00
    NiPointer<TESObjectREFR> spRef;      // 0x08
    LocationArray* rClearedLocs;         // 0x10
    LocationArray* rUnclearedLocs;       // 0x18
    TESQuest* pQuest;                    // 0x20
    BGSKeyword* pForcedKeyword;          // 0x28
    bool bSetTempData;                   // 0x30
};

// BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>::GetSmartPointer
__declspec(noalias) bool FUN_14000ac90(const ObjectRefHandle& arHandle, NiPointer<TESObjectREFR>& arSmartPointer);
// ExtraDataList::SetLocation
void FUN_140090390(ExtraDataList* apExtraList, BGSLocation* apLocation);
// TESObjectREFR::GetEncounterZone
BGSEncounterZone* FUN_14047f420(TESObjectREFR* apRef);
// TESObjectREFR::SetEncounterZone
void FUN_14047f540(TESObjectREFR* apRef, BGSEncounterZone* apZone);
// TESQuest::CanLocBeAlias
bool FUN_1405dbba0(BGSLocation* apLocation, bool abAllowCleared, bool abAllowReserved);
// ConditionCheckParams::ConditionCheckParams
void FUN_14072a770(ConditionCheckParams* apParams, TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef, const TESQuest* apQuest);
// TESCondition::IsTrue
bool FUN_14072afe0(TESCondition* apCondition, ConditionCheckParams* apParams);

// The engine's inline append to a scrap-heap array.
__forceinline void AddLocation(LocationArray* apArray, BGSLocation* apLocation)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(apArray);
    uint32_t index = apArray->AddUninitialized(functor, apArray->capacity, sizeof(BGSLocation*));
    if (index != 0xFFFFFFFFu)
    {
        BGSLocation** element = (BGSLocation**)((char*)apArray->data + (uint64_t)index * sizeof(BGSLocation*));
        if (element != nullptr)
            *element = apLocation;
    }
}

// src: PC_PDB_2019 0x1405f08a0
BSContainer::ForEachResult GetAllGoodLocationsFunctor::operator()(TESForm* apForm)
{
    BGSLocation* pLocation = (BGSLocation*)apForm;
    if (this->pForcedKeyword != nullptr
        && !(*reinterpret_cast<IKeywordFormBase_vtbl* const*>(&pLocation->keywords))->HasKeyword(&pLocation->keywords, this->pForcedKeyword, nullptr)
        || TestFlag<5>(pLocation->iFormFlags)
        || !FUN_1405dbba0(pLocation, TestFlag<9>(this->pAlias->uiFlags), TestFlag<16>(this->pAlias->uiFlags)))
    {
        return BSContainer::kContinue;
    }

    FUN_140090390(this->spRef.m_pObject->spExtraList.pPtr, pLocation);

    NiPointer<TESObjectREFR> splocref;
    FUN_14000ac90(ObjectRefHandle(pLocation->hWorldLocMarker), splocref);
    if (splocref.m_pObject != nullptr)
    {
        this->spRef.m_pObject->data.Location = splocref.m_pObject->data.Location;
        TESObjectREFR* pRef = this->spRef.m_pObject;
        FUN_14047f540(pRef, FUN_14047f420(splocref.m_pObject));
        this->bSetTempData = true;
    }
    else if (this->bSetTempData)
    {
        this->spRef.m_pObject->data.Location = NiPoint3::ZERO;
        FUN_14047f540(this->spRef.m_pObject, nullptr);
        this->bSetTempData = false;
    }

    ConditionCheckParams paramdata;
    FUN_14072a770(&paramdata, this->spRef.m_pObject, nullptr, this->pQuest);
    TESCondition* pConditions = this->pAlias->pConditions;
    if (FUN_14072afe0(pConditions, &paramdata))
    {
        if (pLocation->bCleared)
            AddLocation(this->rClearedLocs, pLocation);
        else
            AddLocation(this->rUnclearedLocs, pLocation);
    }

    if (splocref.m_pObject == nullptr)
        return BSContainer::kContinue;
    splocref.m_pObject->DecRefCount();
    return BSContainer::kContinue;
}
