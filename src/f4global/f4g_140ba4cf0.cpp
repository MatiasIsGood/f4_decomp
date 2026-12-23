#include "f4_common.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSReadWriteLock.h"
#include <string.h>

// True when a form name has no characters.
inline bool IsEmptyName(const char* apName) { return strlen(apName) == 0; }

class TESBoundObject;
class TESContainer;

namespace BSContainer
{
enum ForEachResult
{
    FER_STOP = 0,
    FER_CONTINUE = 1
};
}

void FUN_141b10830(uint32_t& arHash, uint64_t auiKey, uint32_t auiSeed);
const char* FUN_1401599b0(const TESForm* apForm);

// src: PC_PDB_2019 (BSTScatterTableEntry<TESBoundObject*, unsigned int>)
struct IngredientCountEntry
{
    TESBoundObject* pKey;
    uint32_t uiValue;
    IngredientCountEntry* pNext;
};

struct NoOpPreviousValueFunctor
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<TESBoundObject*>)
inline uint32_t CalculateHash(TESBoundObject* const& arKey)
{
    uint32_t uiHash;
    FUN_141b10830(uiHash, reinterpret_cast<uint64_t>(arKey), 0);
    return uiHash;
}

// src: PC_PDB_2019 (BSTHashMap<TESBoundObject*, unsigned int>)
struct IngredientCountMap
{
    bool Contains(TESBoundObject* const& arKey) const
    {
        uint32_t uiHash;
        FUN_141b10830(uiHash, reinterpret_cast<uint64_t>(arKey), 0);
        if (pEntries)
        {
            IngredientCountEntry* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == arKey)
                        return true;
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return false;
    }

    void Insert(TESBoundObject* const& arKey, const uint32_t& arValue);

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    IngredientCountEntry* pSentinel;
    void* pAllocatorPad;
    IngredientCountEntry* pEntries;
};

bool FUN_140ba7550(IngredientCountMap* apMap, IngredientCountEntry* apEntries, uint32_t auiHash, TESBoundObject* const& arKey, const uint32_t& arValue, NoOpPreviousValueFunctor& arFunctor);
void FUN_140ba84f0(IngredientCountMap* apMap);

inline void IngredientCountMap::Insert(TESBoundObject* const& arKey, const uint32_t& arValue)
{
    uint32_t uiHash = CalculateHash(arKey);
    NoOpPreviousValueFunctor kNoOp;
    while (!FUN_140ba7550(this, pEntries, uiHash, arKey, arValue, kNoOp))
        FUN_140ba84f0(this);
}

// The owner of the ingredient counts.  src: PC_PDB_2019 (PowerArmorModMenu)
struct IngredientCountOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    IngredientCountMap kCounts;
};

// src: PC_PDB_2019 (BGSInventoryItem::Stack)
struct InventoryStack
{
    void* unk00;
    void* unk08;
    InventoryStack* pNextStack;
    void* unk18;
    uint32_t iCount;
};

// src: PC_PDB_2019 (BGSInventoryItem)
struct InventoryItem
{
    TESForm* pObject;
    InventoryStack* pStackData;

    uint32_t GetCount() const
    {
        uint32_t uiCount = 0;
        InventoryStack* pStack = pStackData;
        bool bDone = false;
        while (!bDone && pStack)
        {
            uiCount += pStack->iCount;
            pStack = pStack->pNextStack;
        }
        return uiCount;
    }
};

// src: PC_PDB_2019 (BGSInventoryList)
class BGSInventoryList
{
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    InventoryItem* pItems;
    uint32_t uiCapacity;
    uint32_t uiPad64;
    uint32_t uiSize;
    uint32_t uiPad6C;
    void* unk70;
    BSReadWriteLock kRWLock;
};

// Range-for support of the item list.  src: PC_PDB_2019 (BSTArray iterator)
struct InventoryItemIterator
{
    InventoryItemIterator(InventoryItem* apItem) : pItem(apItem) {}
    InventoryItem& operator*() const { return *pItem; }
    InventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    bool operator!=(const InventoryItemIterator& arOther) const { return pItem != arOther.pItem; }

    InventoryItem* pItem;
};

inline InventoryItemIterator begin(BGSInventoryList& arList) { return InventoryItemIterator(arList.uiSize == 0 ? 0 : arList.pItems); }
inline InventoryItemIterator end(BGSInventoryList& arList) { return InventoryItemIterator(arList.uiSize == 0 ? 0 : arList.pItems + arList.uiSize); }

void FUN_141b10930(BSReadWriteLock* apLock);
void FUN_141b10bf0(BSReadWriteLock* apLock);

// src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }

    BSReadWriteLock* pLock;
};

// src: PC_PDB_2019 (TESObjectMISC, its component list)
struct MiscComponentHolder : public TESForm
{
    void* unk20[0x27];
    void* pComponents;
};

uint32_t FUN_140154f60(void* apComponents, TESForm* apComponent);
TESContainer* FUN_1404011f0(TESObjectREFR* apRef);
InventoryItem& FUN_1401a5f80();

// The counting lambda's captures.
struct CountIngredientFunctor
{
    TESBoundObject*& rpIngredient;
    uint32_t& rTotalAvailable;
};

struct ContainerCountFunctor
{
    InventoryItem& rScratchItem;
    CountIngredientFunctor& rCount;
};

void FUN_140ba6740(TESContainer* apContainer, const ContainerCountFunctor& arFunctor);

// src: PC_PDB_2019 (PowerArmorModMenu)
struct PowerArmorModMenuView
{
    void* unk00[0x1c];
    TESObjectREFR* pWorkbenchRef;
};

// The lambda that records how many of one ingredient are available.
struct RecordIngredientFunctor_140ba4cf0
{
    IngredientCountOwner*& rpOwner;
    PowerArmorModMenuView* pMenu;

    BSContainer::ForEachResult operator()(TESForm* apForm, void*) const;
};

// src: PC_PDB_2019 0x140ba4cf0
BSContainer::ForEachResult RecordIngredientFunctor_140ba4cf0::operator()(TESForm* apForm, void*) const
{
    if (!apForm->IsBoundObject() || IsEmptyName(FUN_1401599b0(apForm)))
        return BSContainer::FER_CONTINUE;

    TESBoundObject* pingredient = reinterpret_cast<TESBoundObject*>(apForm);
    if (rpOwner->kCounts.Contains(pingredient))
        return BSContainer::FER_CONTINUE;

    uint32_t totalAvailable = 0;
    CountIngredientFunctor kCount = { pingredient, totalAvailable };
    TESObjectREFR* pRef = pMenu->pWorkbenchRef;
    BGSInventoryList* pList = pRef->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(&pList->kRWLock);
        for (InventoryItem& rItem : *pList)
        {
            InventoryItem* pItem = &rItem;
            TESForm* pObject = pItem->pObject;
            uint32_t uiCount = 0;
            MiscComponentHolder* pMisc = pObject && pObject->cFormType == 0x23 ? static_cast<MiscComponentHolder*>(pObject) : 0;
            TESForm* pComponent = kCount.rpIngredient && reinterpret_cast<TESForm*>(kCount.rpIngredient)->cFormType == 8 ? reinterpret_cast<TESForm*>(kCount.rpIngredient) : 0;
            if (pMisc && pComponent)
            {
                uiCount = FUN_140154f60(pMisc->pComponents, pComponent);
                if (uiCount)
                    uiCount *= pItem->GetCount();
            }
            else if (pObject == reinterpret_cast<TESForm*>(kCount.rpIngredient))
            {
                uiCount += pItem->GetCount();
            }
            kCount.rTotalAvailable += uiCount;
        }
    }
    else
    {
        TESContainer* pContainer = FUN_1404011f0(pRef);
        if (pContainer)
        {
            ContainerCountFunctor kContainerCount = { FUN_1401a5f80(), kCount };
            FUN_140ba6740(pContainer, kContainerCount);
        }
    }

    rpOwner->kCounts.Insert(pingredient, totalAvailable);
    return BSContainer::FER_CONTINUE;
}
