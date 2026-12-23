// src/f4staging/f4blk_141040000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x141041540
namespace f4m_141041540 {
class ActorValueInfo;
class CombatController;

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arPointer) : m_pObject(arPointer.m_pObject)
    {
        *this = arPointer.m_pObject;
    }
    NiPointer& operator=(T* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        m_pObject = apObject;
        return *this;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BGSEquipSlot : public TESForm {
public:
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;   // 0x20
    unsigned int uiFlags;                                          // 0x38
    ActorValueInfo* pConditionActorValue;                          // 0x40
};

class CombatInventoryItemSlot {
public:
    struct Slots {
        Slots() : usSlots(0), usUnk02(0) {}
        unsigned short usSlots;
        unsigned short usUnk02;
    };

    CombatInventoryItemSlot() : pSlot(0) {}
    CombatInventoryItemSlot(const BGSEquipSlot* apSlot, const Slots& aSlots) : pSlot(apSlot), kSlots(aSlots) {}
    bool IsValid() const { return kSlots.usSlots != 0; }

    const BGSEquipSlot* pSlot;   // 0x0
    Slots kSlots;                // 0x8
};

class BGSObjectInstance {
public:
    TESForm* pObject;            // 0x0
    void* spExtra;               // 0x8
};

class CombatFormObject : public NiRefObject {
public:
    virtual void Unk02() = 0;
};

class CombatInventoryItem : public CombatFormObject {
public:
    virtual void SaveGame(void*) const;
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09() = 0;
    virtual CombatInventoryItem* Clone() const = 0;   // slot 10 (+0x50)

    void Initialize(const CombatInventoryItemSlot& arSlot);

    BGSObjectInstance Item;          // 0x10
    float fScore;                    // 0x20
    unsigned int uiFlags;            // 0x24
    CombatInventoryItemSlot Slot;    // 0x28
};

struct CombatItemHandle;
int FUN_141045940(const NiPointer<CombatInventoryItem>& arLeft, const NiPointer<CombatInventoryItem>& arRight);

class CombatInventory {
public:
    CombatInventoryItemSlot::Slots GetSlots(const BGSEquipSlot* apSlot) const;
protected:
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
public:

    CombatController* pCombatController;                                          // 0x0
    BSTArray<NiPointer<CombatInventoryItem>, BSTArrayHeapAllocator> InventoryArray[7];   // 0x8
};

// BSTArray<T, Allocator>::operator[]
template <class T, class Allocator>
inline const T& ArrayAt(const BSTArray<T, Allocator>& arArray, uint32_t auiIndex)
{
    const T* pData = static_cast<const T*>(arArray.data);
    return pData[auiIndex];
}

template <class T, class Compare, class Allocator, class Key>
inline uint32_t FindFirstGreaterEqualSorted(const BSTArray<T, Allocator>& arArray, const Key& aKey, Compare& aCompare)
{
    uint32_t uiIndex = 0xFFFFFFFF;
    if (!arArray.size)
        uiIndex = 0;
    else
    {
        int iHigh = arArray.size - 1;
        int iLow = 0;
        while (iLow <= iHigh && uiIndex == 0xFFFFFFFF)
        {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCompare = aCompare(aKey, ArrayAt(arArray, static_cast<uint32_t>(iMid)));
            if (iCompare > 0)
                iLow = iMid + 1;
            else if (iCompare < 0)
                iHigh = iMid - 1;
            else
            {
                uiIndex = iMid;
            }
        }
        if (uiIndex == 0xFFFFFFFF)
            uiIndex = iLow;
    }
    return uiIndex;
}

// BSTArray<T, Allocator>::Insert
template <class T, class Allocator>
inline bool ArrayInsert(BSTArray<T, Allocator>& arArray, uint32_t auiIndex, const T& arItem)
{
    BSTArrayAllocatorFunctor<Allocator> kFunctor(&arArray);
    const bool bResult = arArray.InsertUninitialized(kFunctor, arArray.data, arArray.capacity, auiIndex, sizeof(T));
    if (bResult)
        new (static_cast<T*>(arArray.data) + auiIndex) T(arItem);
    return bResult;
}

template <class T, class Compare, class Allocator>
inline uint32_t SortedInsert(BSTArray<T, Allocator>& arArray, const T& arItem, Compare& aCompare)
{
    uint32_t uiIndex = FindFirstGreaterEqualSorted(arArray, arItem, aCompare);
    if (uiIndex != 0xFFFFFFFF) {
        ArrayInsert(arArray, uiIndex, arItem);
    }
    return uiIndex;
}

// src: PC_PDB_2019 0x141041540
bool CombatInventory::AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot)
{
    bool bResult = false;
    if (apItem) {
        NiPointer<CombatInventoryItem> spItem(apItem);
        if (!(apSlot->uiFlags & 1) && apSlot->ParentSlotA.size > 1) {
            const BGSEquipSlot* pFirst = ArrayAt(apSlot->ParentSlotA, 0);
            bResult = AddItem(spItem, pFirst);
            for (uint32_t i = 1; i < apSlot->ParentSlotA.size; ++i) {
                const BGSEquipSlot* pParent = ArrayAt(apSlot->ParentSlotA, i);
                if (AddItem(spItem->Clone(), pParent))
                    bResult = true;
            }
        } else {
            CombatInventoryItemSlot slot;
            const CombatInventoryItemSlot::Slots kSlots = GetSlots(apSlot);
            slot = CombatInventoryItemSlot(apSlot, kSlots);
            if (slot.IsValid()) {
                spItem->Initialize(slot);
                SortedInsert(InventoryArray[spItem->uiFlags & 0xF], spItem, FUN_141045940);
                bResult = true;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_141041540
