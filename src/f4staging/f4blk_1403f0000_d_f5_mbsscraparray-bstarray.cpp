// src/f4staging/f4blk_1403f0000_d_f5_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSReadWriteLock.h"
#include "TESForm.h"
#include "OBJ_REFR.h"
#include <stdlib.h>

// @f4 0x1403fd150
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1403fd150 {
// Resolves the leveled items of a reference's base object when the reference is first initialised: an actor's
// default and sleep outfits and its instance leveled lists, then every leveled entry of the base object's container
// that the inventory does not already hold, calculated at the reference's level and added as leveled items.
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

namespace BSContainer
{
enum ForEachResult
{
    Stop = 0,
    Continue = 1
};
}

extern bool DAT_1459d6ee0;   // gbInitializing

enum LeveledListAllBelowForce
{
    LLABF_NONE = 0
};
struct INSTANCE_FILTER;

// Q14: the array iterator (the game's inline form)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    BSTArrayIterator(const BSTArrayIterator& aIt) : pCurrent(aIt.pCurrent) {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

    T* pCurrent;
};

// Q14: the engine's array template over an allocator (iteration and ForEach as inline members)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    BSTArrayIterator<T> begin() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() const { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void DestructItems(uint32_t auiStartIndex, uint32_t auiCount)
    {
        T* pItems = static_cast<T*>(this->QBuffer()) + auiStartIndex;
        for (uint32_t i = 0; i < auiCount; ++i)
            pItems[i].~T();
    }

    void Clear(bool abFreeMemory)
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void InitialReserve(uint32_t auiCount)
    {
        BSTArrayBase::InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiCount, sizeof(T));
    }

    template <class F>
    BSContainer::ForEachResult ForEach(F& arFunctor) const
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> pIter = begin(), pEnd = end(); pIter != pEnd; ++pIter)
        {
            eResult = arFunctor(*pIter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    explicit BSScrapArray(uint32_t auiReserveSize) { this->InitialReserve(auiReserveSize); }
};

class TESBoundObject;
class TESObjectREFR;

class ContainerItemExtra
{
public:
    ~ContainerItemExtra();
    void AdjustHealthPercent(float afHealth);

    uint64_t unk00;
    uint64_t unk08;
    float fHealthPerc;   // 10
    uint32_t unk14;
    uint64_t unk18;
};

struct ContainerObject
{
    int iCount;                     // 00
    TESBoundObject* pObj;           // 08
    ContainerItemExtra* pItemData;  // 10
};

class TESContainer : public BaseFormComponent
{
public:
    ContainerObject** pContainerObjectA;   // 08
    uint32_t uiNumContainerObjects;        // 10
};

BaseFormComponent* FUN_140154b60(const TESForm* apForm, uint32_t auiType);   // TESForm::GetFormComponent

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();
};

struct LEVELED_OBJECT_EXTRA
{
    uint64_t unk00;
};

struct CALCED_OBJECT
{
    TESForm* pForm;                                  // 00
    uint32_t uiCount;                                // 08
    uint64_t unk10;                                  // 10
    ContainerItemExtra ItemExtra;                    // 18
    BSScrapArray<LEVELED_OBJECT_EXTRA> ExtraA;       // 38
};

class TESLeveledList : public BaseFormComponent
{
public:
    void CalculateCurrentFormList(unsigned short ausLevel, unsigned short ausCount, BSScrapArray<CALCED_OBJECT>& arCalcedA, LeveledListAllBelowForce aeForce, bool abFirst, INSTANCE_FILTER* apFilter, const char* apName);
};

class TESLevItem : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
    TESLeveledList LeveledList;   // 68
};

class BGSOutfit : public TESForm
{
public:
    BSTArray<TESForm*> OutfitItems;   // 20
};

class TESActorBaseData : public BaseFormComponent
{
public:
    unsigned short GetLevel() const;
};

class TESBoundAnimObject : public TESForm
{
public:
    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060;
};

class TESNPC : public TESBoundAnimObject, public TESActorBaseData
{
public:
    uint64_t unk070, unk078, unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0;
    uint64_t unk0d8, unk0e0, unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0;
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0;
    TESLevItem* pDeathItem;   // 1f8
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260;
    uint64_t unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0, unk2a8;
    BGSOutfit* pDefOutfit;     // 2b0
    BGSOutfit* pSleepOutfit;   // 2b8
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    uint64_t unk08;
    BSTArray<TESLevItem*>* pLeveledListA;   // 10
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSInventoryList
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50;
    BSTArray<BGSInventoryItem> DataA;   // 58
    uint64_t unk70;
    BSReadWriteLock DataLock;           // 78
};

// Q14: the read lock held for a scope
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

class lambda_f5aeb87ce47e6d80026f2fe45e791488
{
public:
    unsigned short& icalclevel;
    TESObjectREFR* pThis;

    void operator()(TESLevItem* apLevItem) const;
};

class lambda_6ec201c2adb406eeed91e54e5ad0562b
{
public:
    const lambda_f5aeb87ce47e6d80026f2fe45e791488& calclistandaddifneeded;
    TESObjectREFR* pThis;

    BSContainer::ForEachResult FUN_140417320(TESLevItem* apLevItem) const;
    BSContainer::ForEachResult operator()(TESLevItem* apLevItem) const { return FUN_140417320(apLevItem); }
};

class lambda_d0eca7524bd4f51b826874015cd14ae7;

class TESObjectREFR : public TESForm
{
public:
    class AddOutfitFunctor
    {
    public:
        BSContainer::ForEachResult operator()(TESForm* apForm);

        TESObjectREFR* pRef;
        BGSOutfit* pOutfit;
        unsigned short usLevel;
    };

    class FindLeveledItemObjectFunctor
    {
    public:
        explicit FindLeveledItemObjectFunctor(uint32_t auiFormID) : uiFormID(auiFormID), pObject(0), pStack(0), uiStackIndex(0xffffffff), uiCount(0) {}

        uint32_t uiFormID;          // 00
        TESBoundObject* pObject;    // 08
        void* pStack;               // 10
        uint32_t uiStackIndex;      // 18
        uint32_t uiCount;           // 1c
    };

    void InitLeveledItems();
    // Q14: the actor's base NPC
    TESNPC* QBaseNPC() const { return reinterpret_cast<TESNPC*>(data.pObjectReference); }
    TESNPC* GetActorNPC()
    {
        TESObjectREFR* pActor = cFormType == 0x41 ? this : 0;
        return pActor ? QBaseNPC() : 0;
    }
    unsigned short GetCalcLevel(bool abAdjustLevel) const;
    void AddObjectsAsLeveledItem(const BSScrapArray<CALCED_OBJECT>& arCalcedA, int aiLevItemID, BGSOutfit* apOutfit);

    uint64_t unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078;
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0;
    class TESObjectCELL* pParentCell;    // b8
    OBJ_REFR data;                       // c0
    void* pLoadedData;                   // f0
    BGSInventoryList* pInventoryList;    // f8
    ExtraDataList* spExtraList;          // 100
};

class lambda_d0eca7524bd4f51b826874015cd14ae7
{
public:
    BGSInventoryItem& rScratch;
    TESObjectREFR::FindLeveledItemObjectFunctor& findIt;
};

template <>
template <>
BSContainer::ForEachResult BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::ForEach<TESObjectREFR::FindLeveledItemObjectFunctor>(TESObjectREFR::FindLeveledItemObjectFunctor& arFunctor) const;

void FUN_14041ecb0(const TESContainer* apContainer, lambda_d0eca7524bd4f51b826874015cd14ae7& arFunctor);   // TESContainer::ForEachContainerObject

enum
{
    FORM_NPC = 0x2b,
    FORM_LVLI = 0x38,
    FORM_ACHR = 0x41
};

// src: PC_PDB_2019 0x1403fd150
void TESObjectREFR::InitLeveledItems()
{
    DAT_1459d6ee0 = true;
    TESNPC* pActorData = GetActorNPC();
    unsigned short usLevel;
    if (pActorData)
        usLevel = pActorData->GetLevel();
    else
        usLevel = GetCalcLevel(true);
    unsigned short icalclevel = usLevel;

    lambda_f5aeb87ce47e6d80026f2fe45e791488 calclistandaddifneeded = { icalclevel, this };
    TESNPC* pNPC = GetActorNPC();
    if (pNPC)
    {
        AddOutfitFunctor add = { this, pNPC->pDefOutfit, icalclevel };
        if (add.pOutfit)
            add.pOutfit->OutfitItems.ForEach(add);
        add.pOutfit = pNPC->pSleepOutfit;
        if (add.pOutfit)
            add.pOutfit->OutfitItems.ForEach(add);

        TBO_InstanceData* pInstanceData = spExtraList->GetInstanceData();
        if (pInstanceData && pInstanceData->pLeveledListA)
        {
            lambda_6ec201c2adb406eeed91e54e5ad0562b addlist = { calclistandaddifneeded, this };
            pInstanceData->pLeveledListA->ForEach(addlist);
        }
    }

    uint32_t uiCount = 0;
    TESContainer* pContainer = data.pObjectReference ? static_cast<TESContainer*>(FUN_140154b60(reinterpret_cast<TESForm*>(data.pObjectReference), 'TNCC')) : 0;
    ContainerObject** ppObjects;
    if (pContainer)
    {
        uiCount = pContainer->uiNumContainerObjects;
        ppObjects = pContainer->pContainerObjectA;
    }
    else
        ppObjects = 0;

    for (uint32_t i = 0; i < uiCount; ++i)
    {
        ContainerObject* pEntry = ppObjects[i];
        TESForm* pObj = reinterpret_cast<TESForm*>(pEntry->pObj);
        if (!pObj)
            continue;
        ENUM_FORM_ID eType = static_cast<ENUM_FORM_ID>(pObj->cFormType);
        switch (eType)
        {
        case FORM_NPC:
            calclistandaddifneeded(static_cast<TESNPC*>(pObj)->pDeathItem);
            break;
        case FORM_LVLI:
        {
            FindLeveledItemObjectFunctor findIt(pObj->GetFormID());
            BGSInventoryList* pInventory = pInventoryList;
            if (pInventory)
            {
                BSAutoReadLock locker(pInventory->DataLock);
                pInventory->DataA.ForEach(findIt);
            }
            else
            {
                TESContainer* pBaseContainer = data.pObjectReference ? static_cast<TESContainer*>(FUN_140154b60(reinterpret_cast<TESForm*>(data.pObjectReference), 'TNCC')) : 0;
                if (pBaseContainer)
                {
                    lambda_d0eca7524bd4f51b826874015cd14ae7 find = { BGSInventoryItem::GetScratchItem(), findIt };
                    FUN_14041ecb0(pBaseContainer, find);
                }
            }
            if (!findIt.pObject)
            {
                BSScrapArray<CALCED_OBJECT> calcobjA(16);
                static_cast<TESLevItem*>(pObj)->LeveledList.CalculateCurrentFormList(icalclevel, (unsigned short)abs(pEntry->iCount), calcobjA, LLABF_NONE, true, 0, 0);
                if (pEntry->pItemData && pEntry->pItemData->fHealthPerc != 1.0f)
                {
                    for (uint32_t j = 0; j < calcobjA.size; ++j)
                        calcobjA[i].ItemExtra.AdjustHealthPercent(pEntry->pItemData->fHealthPerc);
                }
                AddObjectsAsLeveledItem(calcobjA, pObj->GetFormID(), 0);
            }
            break;
        }
        }
    }

    DAT_1459d6ee0 = false;
}
}   // namespace f4m_1403fd150
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
