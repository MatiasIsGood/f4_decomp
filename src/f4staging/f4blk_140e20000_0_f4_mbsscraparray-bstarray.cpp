// src/f4staging/f4blk_140e20000_0_f4_mbsscraparray-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140e203a0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140e203a0 {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESBoundObject;
class AIProcess;
class Actor;

// src: PC_PDB_2019 (BSIntrusiveRefCounted: the intrusive reference count)
class BSIntrusiveRefCounted
{
public:
    long uiRefCount;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Release; verified form, see 0x14000d7d0's users)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefManager<T>::Release(pPtr);
    }

    T* pPtr;
};

// src: PC_PDB_2019 (TBO_InstanceData : BSIntrusiveRefCounted, virtual destructor)
class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

// src: PC_PDB_2019 (BGSObjectInstance: an object and its instance data)
class BGSObjectInstance
{
public:
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;                                   // 0x00
    BSTSmartPointer<TBO_InstanceData> spInstanceData;   // 0x08
};

// src: PC_PDB_2019 (BGSObjectInstanceT<T>)
template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

// src: PC_PDB_2019 (ObjectEquipParams, 32 bytes)
struct ObjectEquipParams
{
    unsigned int uiStackID;                       // 0x00
    unsigned int uiNumber;                        // 0x04
    const class BGSEquipSlot* pEquipSlot;         // 0x08
    const class BGSEquipSlot* pSlotBeingReplaced; // 0x10
    bool bQueueEquip;                             // 0x18
    bool bForceEquip;                             // 0x19
    bool bPlayEquipSounds;                        // 0x1a
    bool bApplyNow;                               // 0x1b
    bool bLocked;                                 // 0x1c
    bool bExtraWasDeleted;                        // 0x1d
};

class BSTIteratorBase
{
public:
    ~BSTIteratorBase() {}
};

// src: PC_PDB_2019 (BSTArray iterator: a pointer to the current element)
template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    BSTArrayIterator(T* apCurrent) : pCurrent(apCurrent) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }
    T& operator*() const { return *pCurrent; }

    T* pCurrent;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->QBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
    }
    void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = (T*)this->QBuffer() + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i, ++pItem)
            pItem->~T();
    }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : (T*)this->QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : (T*)this->QBuffer() + size); }
};

// src: PC_PDB_2019 (BGSEquipSlot, 0x48 bytes)
class BGSEquipSlot : public TESForm
{
public:
    BSTArray<BGSEquipSlot*, BSTArrayHeapAllocator> ParentSlotA;   // 0x20
    unsigned int uiFlags;                                         // 0x38: bit 2 is read here (an item slot)
};

// src: PC_PDB_2019 (BGSEquipIndex)
class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

// src: PC_PDB_2019 (BGSEquipType); the virtual functions before the one used here are numbered
class BGSEquipType
{
public:
    static BGSEquipType* GetFormAsEquipType(TESForm* apForm);

    virtual ~BGSEquipType();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual const BGSEquipSlot* GetEquipSlot(const TBO_InstanceData* apInstanceData) const;   // slot 7 (+0x38)
};

// src: PC_PDB_2019 (TESObjectREFR)
class TESObjectREFR
{
public:
    BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};

// src: PC_PDB_2019 (Actor); only the current process is read here
class Actor : public TESObjectREFR
{
public:
    bool IsAttacking(BGSEquipIndex aEquipIndex) const;
    void InterruptAttack();
    void HandleItemEquip(bool abCheckTwoHanded);
    void ResetDamagePerSecond(Actor* apTarget);

    char cPad00[0x300];
    AIProcess* pCurrentProcess;   // 0x300
};

// src: PC_PDB_2019 (AIProcess)
class AIProcess
{
public:
    void ClearEquippedItem(Actor* apActor, TESForm* apItem, const BGSEquipSlot* apSlot);
};

class NiRefCountedData : public NiRefObject
{
};

// src: PC_PDB_2019 (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    // Q14: the initializer's store is repeated after the count, as in the game's copies (verified form of 0x14075fae0)
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        T* pObject = arOther.m_pObject;
        if (pObject)
            pObject->IncRefCount();
        m_pObject = pObject;
    }
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (EquippedItem, 0x28 bytes; as in the verified 0x140effa80 family)
class EquippedItem
{
public:
    BGSObjectInstance item;              // 0x00
    const BGSEquipSlot* pEquipSlot;      // 0x10
    BGSEquipIndex equipIndex;            // 0x18
    NiPointer<NiRefCountedData> spData;  // 0x20
};

// src: PC_PDB_2019 (PlayerCharacter); only the last one-hand item array is read here
class PlayerCharacter : public Actor
{
public:
    void ClearLastOneHandItems();
    const EquippedItem& GetLastOneHandItem(unsigned int auiIndex) const;

    char cPad308[0xc98 - 0x308];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> LastOneHandItemArray;   // 0xc98
};

extern Actor* DAT_1459d6fd0;             // TESObjectREFR::pPlayerRefr (a private static in the map)
extern NiPointer<PlayerCharacter> pPlayer;   // src: PC_PDB_2019 0x145aa4388
extern __declspec(thread) const BGSEquipSlot* DAT_146a8c8c8;   // the thread's slot being replaced

// src: PC_PDB_2019 (ActorEquipManager)
class ActorEquipManager
{
protected:
    template <class T, class P>
    void Unequip(Actor* apEquipper, T apEquipItem, P& arParams);
    template <class T, class P>
    void DoUnequip(Actor* apEquipper, T apEquipItem, P& arParams) const;
    void RestoreLastOneHandItem(Actor* apEquipper, const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot);
};

// src: PC_PDB_2019 0x140e203a0
template <>
void ActorEquipManager::Unequip<BGSObjectInstanceT<TESBoundObject>, ObjectEquipParams>(
    Actor* apEquipper, BGSObjectInstanceT<TESBoundObject> apEquipItem, ObjectEquipParams& arParams)
{
    const BGSEquipSlot* pEquipSlot;
    BGSEquipType* pEquipType = BGSEquipType::GetFormAsEquipType(apEquipItem.pObject);
    if (pEquipType)
    {
        const TBO_InstanceData* pInstanceData;
        {   // Q14: the instance copy in its own scope: the game reads its instance data from the copy and releases the
            // copy before the virtual call (a temporary in the call's argument would be released after it)
            BGSObjectInstance instance(apEquipItem);
            pInstanceData = instance.spInstanceData.pPtr;
        }
        pEquipSlot = pEquipType->GetEquipSlot(pInstanceData);
    }
    else
    {
        pEquipSlot = 0;
    }

    bool bRestoreOneHandItems = false;
    BGSEquipIndex equipIndex = apEquipper->GetEquipIndex(pEquipSlot);
    if (!arParams.bQueueEquip && apEquipper->IsAttacking(equipIndex))
    {
        int iFormType = apEquipItem.pObject->cFormType;
        if (iFormType == 43 || iFormType == 44)   // WEAP, AMMO
            apEquipper->InterruptAttack();
    }

    if (pEquipSlot)
    {
        if (arParams.pEquipSlot)
            pEquipSlot = arParams.pEquipSlot;
        else
            arParams.pEquipSlot = pEquipSlot;

        if (!arParams.bQueueEquip)
        {
            if (apEquipper->pCurrentProcess)
                apEquipper->pCurrentProcess->ClearEquippedItem(apEquipper, apEquipItem.pObject, pEquipSlot);
            bool bItemSlot = (pEquipSlot->uiFlags >> 2) & 1;
            if (bItemSlot && !DAT_146a8c8c8)
            {
                apEquipper->HandleItemEquip(true);
                bRestoreOneHandItems = apEquipper == DAT_1459d6fd0 && pEquipSlot->ParentSlotA.size > 1;
            }
        }
    }

    DoUnequip(apEquipper, apEquipItem, arParams);

    if (!arParams.bQueueEquip)
    {
        if (bRestoreOneHandItems)
        {
            BSTArray<EquippedItem, BSScrapArrayAllocator> lastOneHandItemsA;
            for (unsigned int i = 0; i < pPlayer->LastOneHandItemArray.size; ++i)
            {
                const EquippedItem& rItem = pPlayer->GetLastOneHandItem(i);
                unsigned int uiIndex = lastOneHandItemsA.AddUninitialized(
                    BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&lastOneHandItemsA), lastOneHandItemsA.QAllocSize(),
                    sizeof(EquippedItem));
                if (uiIndex != (unsigned int)-1)
                    new (&((EquippedItem*)lastOneHandItemsA.QBuffer())[uiIndex]) EquippedItem(rItem);
            }
            pPlayer->ClearLastOneHandItems();

            for (EquippedItem& rItem : lastOneHandItemsA)
                RestoreLastOneHandItem(apEquipper, rItem.item, rItem.pEquipSlot);
        }
        apEquipper->ResetDamagePerSecond(0);
    }
}
}   // namespace f4m_140e203a0
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
