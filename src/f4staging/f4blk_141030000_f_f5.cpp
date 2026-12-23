// src/f4staging/f4blk_141030000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14103f5c0
namespace f4m_14103f5c0 {
class TESForm;

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData() {}
    long uiRefCount;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arOther);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* pData = spInstanceData;
        if (pData)
        {
            if (_InterlockedDecrement(&pData->uiRefCount) == 0)
            {
                delete pData;
            }
        }
    }

    bool operator==(const BGSObjectInstance& arOther) const
    {
        return pObject == arOther.pObject && spInstanceData == arOther.spInstanceData;
    }

    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t auiIndex) const
    {
        return static_cast<const T*>(data)[auiIndex];
    }

    int32_t Find(const T& arItem) const
    {
        int32_t iIndex = -1;
        for (uint32_t i = 0; i < size && iIndex == -1; ++i)
        {
            if (arItem == static_cast<const T*>(data)[i])
            {
                iIndex = static_cast<int32_t>(i);
            }
        }
        return iIndex;
    }
};

class CombatInventoryItemSlot
{
public:
    unsigned int GetSlotCount() const;

    bool CheckSlotsAvailable(uint16_t ausAvailableSlots) const
    {
        return usRequiredSlots != 0
            ? ((usRequiredSlots & ausAvailableSlots) == usRequiredSlots)
            : ((usEquipSlotMask & ausAvailableSlots) != 0 || GetSlotCount() == 1);
    }

    uint64_t pSlotData;
    uint16_t usEquipSlotMask;
    uint16_t usRequiredSlots;
    uint32_t uiPad0C;
};

class CombatInventoryItem
{
public:
    enum CATEGORY
    {
        CATEGORY_MELEE = 0
    };

    BGSObjectInstance GetItem() const
    {
        return Item;
    }

    uint64_t pVtable;
    uint64_t uiRefCount;
    BGSObjectInstance Item;
    float fScore;
    uint32_t uiFlags;
    CombatInventoryItemSlot Slot;
};

class CombatController;

class CombatInventory
{
public:
    CombatInventoryItem* FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY aeCategory) const;

    CombatController* pCombatController;
    BSTArray<CombatInventoryItem*> InventoryArray[7];
    BSTArray<BGSObjectInstance> PrimaryItemArray;
    BSTArray<TESForm*> SecondaryItemArray;
    uint64_t pEquipSlotArray;
    uint64_t uiItemDataMap0;
    uint64_t uiItemDataMap1;
    uint64_t uiItemDataMap2;
    uint64_t uiItemDataMap3;
    uint64_t uiItemDataMap4;
    uint64_t uiItemDataMap5;
    BSTArray<BGSObjectInstance> DefaultEquipmentArray;
    uint64_t uiDesiredEquipment0;
    uint64_t uiDesiredEquipment1;
    uint64_t uiDesiredEquipment2;
    uint64_t uiDesiredEquipment3;
    uint64_t uiDesiredEquipment4;
    uint64_t uiDesiredEquipment5;
    uint64_t uiCurrentEquipment0;
    uint64_t uiCurrentEquipment1;
    uint64_t uiCurrentEquipment2;
    uint64_t uiCurrentEquipment3;
    uint64_t uiCurrentEquipment4;
    uint64_t uiCurrentEquipment5;
    uint64_t uiEquippedItemArray0;
    uint64_t uiEquippedItemArray1;
    uint64_t uiEquippedItemArray2;
    uint64_t uiUpdateTimer;
    float fMaxRange;
    float fOptimalMinRange;
    float fOptimalMaxRange;
    float fActorExtents;
    float fActorCollisionExtents;
    float fEffectiveDistanceMin;
    float fEffectiveDistanceMax;
    float fMaximumOffensiveRange;
    float fMaximumOptimalOffensiveRange;
    float fMinimumRange;
    float fOptimalRangeMult;
    float fDetectionRange;
    unsigned int uiItemRestrictions;
    unsigned short usAvailableEquipSlots;
    unsigned short usDefaultEquipmentSlots;
};

// src: PC_PDB_2019 0x14103f5c0
CombatInventoryItem* CombatInventory::FindCurrentMaximumScoreItem(CombatInventoryItem::CATEGORY aeCategory) const
{
    CombatInventoryItem* pResult = 0;
    const BSTArray<CombatInventoryItem*>& rItems = InventoryArray[aeCategory];
    for (uint32_t i = 0; i < rItems.size; ++i)
    {
        CombatInventoryItem* const& rpItem = rItems[i];
        CombatInventoryItem* pItem = rpItem;
        if (0.0f < pItem->fScore &&
            pItem->Slot.CheckSlotsAvailable(usAvailableEquipSlots) &&
            ((pItem->Slot.usEquipSlotMask & usDefaultEquipmentSlots) == 0 ||
             DefaultEquipmentArray.Find(pItem->GetItem()) != -1))
        {
            pResult = rpItem;
            break;
        }
    }
    return pResult;
}
}   // namespace f4m_14103f5c0
