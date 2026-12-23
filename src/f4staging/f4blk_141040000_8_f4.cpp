// src/f4staging/f4blk_141040000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x141048330
namespace f4m_141048330 {
struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void FUN_141b10930(Lock* lock);
void FUN_141b10bf0(Lock* lock);
void FUN_141047cc0(Inner* target, void* value);
Manager* FUN_1404011f0();
void* FUN_1401a5f80();
void FUN_141047f10(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        FUN_141b10930(lock);
    }
    ~LockHold() {
        if (lock) FUN_141b10bf0(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void FUN_141048330(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        FUN_141047cc0(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = FUN_1404011f0();
        if (manager) {
            Pair pair;
            pair.first = FUN_1401a5f80();
            pair.second = value;
            FUN_141047f10(manager, &pair);
        }
    }
}
}   // namespace f4m_141048330

// @f4 0x141048620
namespace f4m_141048620 {
class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class MagicItem
{
public:
    float GetCost(class Actor* apCaster) const;
};

// The weapon form: its enchantment and its weapon type.
class TESObjectWEAP : public TESForm
{
public:
    unsigned char unk020[0xb0];
    MagicItem* pEnchantment;   // 0xd0
    unsigned char unk0d8[0x1f7];
    unsigned char cWeaponType;   // 0x2cf
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char unk00[0x10];
        Stack* spNextStack;       // 0x10: BSTSmartPointer<Stack>
        ExtraDataList* spExtra;   // 0x18
    };

    bool IsQuestObject(unsigned int auiStackIndex) const;

    TESForm* pObject;     // 0x0
    Stack* spStackData;   // 0x8: BSTSmartPointer<Stack>
};

struct ScatterEntry;
struct AlwaysMatchFunctor {};
struct NoOpPreviousValueFunctor {};

bool FUN_141047090(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, AlwaysMatchFunctor& arFunctor);
bool FUN_141049040(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, const unsigned int& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
void FUN_14104c630(void* apKernel);

// The set of object instances still to visit.
struct ObjectInstanceSet
{
    void* pVtable;
    unsigned int uiSize;      // 0x8
    unsigned int uiFree;      // 0xc
    unsigned int uiLastFree;  // 0x10
    unsigned int uiPad14;
    ScatterEntry* pSentinel;   // 0x18
    void* pAllocator;                    // 0x20
    ScatterEntry* pEntries;    // 0x28

    bool Remove(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        AlwaysMatchFunctor functor;
        return FUN_141047090(&uiSize, pEntries, uiHash, arKey, functor);
    }
};

// Object instance to count.
struct ObjectInstanceCountMap
{
    unsigned int uiSize;      // 0x0
    unsigned int uiFree;      // 0x4
    unsigned int uiLastFree;  // 0x8
    unsigned int uiPad0c;
    ScatterEntry* pSentinel;   // 0x10
    void* pAllocator;                    // 0x18
    ScatterEntry* pEntries;    // 0x20

    static unsigned int CalculateHash(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        return uiHash;
    }

    void Insert(const BGSObjectInstance& arKey, unsigned int auiValue)
    {
        unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!FUN_141049040(this, pEntries, uiHash, arKey, auiValue, functor))
            FUN_14104c630(this);
    }
};

class CombatInventory
{
public:
    friend struct AddItemFunctor;

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);

public:
    unsigned char unk000[0xf0];
    ObjectInstanceCountMap kItemCounts;   // 0xf0
};

// The captures of the stack visitor that totals the item count.
struct CountStacksFunctor
{
    BGSObjectInstance* pObjInstance;
    float* pCost;
    unsigned int* pCount;
    CombatInventory* pInventory;
};

void FUN_1410487f0(BGSInventoryItem* apItem, CountStacksFunctor* apVisitor);   // BGSInventoryItem::ForEachStack<lambda>

static float GetEnchantmentCost(const BGSObjectInstance& arObjInstance)
{
    TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
    if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
        return pWeapon->pEnchantment->GetCost(nullptr);
    return 0.0f;
}

// The item visitor of CombatInventory::Init (captures the inventory).
struct AddItemFunctor
{
    __forceinline void operator()(const BGSObjectInstance& arObjInstance, BGSInventoryItem& arItem) const
    {
        CombatInventory* pInventory = pThis;
        if ((arItem.pObject->cFormType != 0x30 || !arItem.IsQuestObject(0)) && pInventory->AddItem(arObjInstance))
        {
            unsigned int uiCount = 0;
            float fCost;
            TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
            if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
                fCost = pWeapon->pEnchantment->GetCost(nullptr);
            else
                fCost = 0.0f;
            CountStacksFunctor kVisitor = { const_cast<BGSObjectInstance*>(&arObjInstance), &fCost, &uiCount, pInventory };
            FUN_1410487f0(&arItem, &kVisitor);
            pInventory->kItemCounts.Insert(arObjInstance, uiCount);
        }
    }

    CombatInventory* pThis;
};

// The per-item stack visitor of CombatInventory::Init.
struct AddStacksFunctor
{
    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pInstanceData = arStack.spExtra->GetInstanceData();
        if (pInstanceData || !*pbFound)
        {
            BGSObjectInstance objInstance(pItem->pObject, pInstanceData);
            (*pAddItem)(objInstance, *pItem);
        }
        *pbFound = *pbFound || !pInstanceData;
        return BSContainer::Continue;
    }

    bool* pbFound;
    BGSInventoryItem* pItem;
    AddItemFunctor* pAddItem;
};

// src: PC_PDB_2019 0x141048620
BSContainer::ForEachResult FUN_141048620(const BGSInventoryItem* apItem, const AddStacksFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BGSInventoryItem::Stack* pStack = apItem->spStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->spNextStack)
        eResult = arFunctor(*pStack);
    return eResult;
}
}   // namespace f4m_141048620

// @f4 0x1410488a0
namespace f4m_1410488a0 {
class TBO_InstanceData
{
public:
    virtual void DeleteThis(unsigned int auiFlags);   // slot 0: the deleting destructor

    long iRefCount;   // 0x8

    void DecRef()
    {
        if (_InterlockedDecrement(&iRefCount) == 0)
            DeleteThis(1);
    }
};

class ExtraDataList
{
public:
    TBO_InstanceData* GetInstanceData() const;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

class MagicItem
{
public:
    float GetCost(class Actor* apCaster) const;
};

// The weapon form: its enchantment and its weapon type.
class TESObjectWEAP : public TESForm
{
public:
    unsigned char unk020[0xb0];
    MagicItem* pEnchantment;   // 0xd0
    unsigned char unk0d8[0x1f7];
    unsigned char cWeaponType;   // 0x2cf
};

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, const void* __restrict apData, unsigned int auiSize, unsigned int auiSeed);
}

class BGSInventoryItem
{
public:
    struct Stack
    {
        unsigned char unk00[0x10];
        Stack* spNextStack;       // 0x10: BSTSmartPointer<Stack>
        ExtraDataList* spExtra;   // 0x18
    };

    bool IsQuestObject(unsigned int auiStackIndex) const;

    TESForm* pObject;     // 0x0
    Stack* spStackData;   // 0x8: BSTSmartPointer<Stack>
};

struct ScatterEntry;
struct AlwaysMatchFunctor {};
struct NoOpPreviousValueFunctor {};

bool FUN_141047090(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, AlwaysMatchFunctor& arFunctor);
bool FUN_141049040(void* apKernel, ScatterEntry* apEntries, unsigned int auiHash,
                   const BGSObjectInstance& arKey, const unsigned int& arValue,
                   NoOpPreviousValueFunctor& arFunctor);
void FUN_14104c630(void* apKernel);

// The set of object instances still to visit.
struct ObjectInstanceSetTable
{
    unsigned int uiSize;      // 0x8
    unsigned int uiFree;      // 0xc
    unsigned int uiLastFree;  // 0x10
    unsigned int uiPad14;
    ScatterEntry* pSentinel;   // 0x18
    void* pAllocator;                    // 0x20
    ScatterEntry* pEntries;    // 0x28
    bool Remove(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        AlwaysMatchFunctor functor;
        return FUN_141047090(this, pEntries, uiHash, arKey, functor);
    }
};
struct ObjectInstanceSetBase
{
    void* pVtable;
};
struct ObjectInstanceSet : public ObjectInstanceSetBase, public ObjectInstanceSetTable
{
};
// Object instance to count.
struct ObjectInstanceCountMap
{
    unsigned int uiSize;      // 0x0
    unsigned int uiFree;      // 0x4
    unsigned int uiLastFree;  // 0x8
    unsigned int uiPad0c;
    ScatterEntry* pSentinel;   // 0x10
    void* pAllocator;                    // 0x18
    ScatterEntry* pEntries;    // 0x20

    static unsigned int CalculateHash(const BGSObjectInstance& arKey)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, &arKey, sizeof(arKey), 0);
        return uiHash;
    }

    void Insert(const BGSObjectInstance& arKey, unsigned int auiValue)
    {
        unsigned int uiHash = CalculateHash(arKey);
        NoOpPreviousValueFunctor functor;
        while (!FUN_141049040(this, pEntries, uiHash, arKey, auiValue, functor))
            FUN_14104c630(this);
    }
};

class CombatInventory
{
public:
    friend struct AddItemFunctor;

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);

public:
    unsigned char unk000[0xf0];
    ObjectInstanceCountMap kItemCounts;   // 0xf0
};

// The captures of the stack visitor that totals the item count.
struct CountStacksFunctor
{
    BGSObjectInstance* pObjInstance;
    float* pCost;
    unsigned int* pCount;
    CombatInventory* pInventory;
};

void FUN_1410487f0(BGSInventoryItem* apItem, CountStacksFunctor* apVisitor);   // BGSInventoryItem::ForEachStack<lambda>

static float GetEnchantmentCost(const BGSObjectInstance& arObjInstance)
{
    TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
    if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
        return pWeapon->pEnchantment->GetCost(nullptr);
    return 0.0f;
}

// The item visitor of CombatInventory::Init (captures the inventory).
struct AddItemFunctor
{
    __forceinline void operator()(const BGSObjectInstance& arObjInstance, BGSInventoryItem& arItem) const
    {
        CombatInventory* pInventory = pThis;
        if ((arItem.pObject->cFormType != 0x30 || !arItem.IsQuestObject(0)) && pInventory->AddItem(arObjInstance))
        {
            unsigned int uiCount = 0;
            float fCost;
            TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
            if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
                fCost = pWeapon->pEnchantment->GetCost(nullptr);
            else
                fCost = 0.0f;
            CountStacksFunctor kVisitor = { const_cast<BGSObjectInstance*>(&arObjInstance), &fCost, &uiCount, pInventory };
            FUN_1410487f0(&arItem, &kVisitor);
            pInventory->kItemCounts.Insert(arObjInstance, uiCount);
        }
    }

    __forceinline void CountItem(const BGSObjectInstance& arObjInstance, BGSInventoryItem& arItem) const
    {
        CombatInventory* pInventory = pThis;
        unsigned int uiCount = 0;
        float fCost;
        TESObjectWEAP* pWeapon = static_cast<TESObjectWEAP*>(arObjInstance.pObject);
        if (pWeapon->cFormType == 0x2b && pWeapon->cWeaponType == 8)
            fCost = pWeapon->pEnchantment->GetCost(nullptr);
        else
            fCost = 0.0f;
        CountStacksFunctor kVisitor = { const_cast<BGSObjectInstance*>(&arObjInstance), &fCost, &uiCount, pInventory };
        FUN_1410487f0(&arItem, &kVisitor);
        pInventory->kItemCounts.Insert(arObjInstance, uiCount);
    }

    CombatInventory* pThis;
};

// The per-item stack visitor of CombatInventory::Update: items seen before are only re-counted.
struct UpdateStacksFunctor
{
    __forceinline BSContainer::ForEachResult operator()(BGSInventoryItem::Stack& arStack) const
    {
        TBO_InstanceData* pInstanceData = arStack.spExtra->GetInstanceData();
        if (pInstanceData || !*pbFound)
        {
            BGSObjectInstance objInstance(pItem->pObject, pInstanceData);
            if (!pRemaining->Remove(objInstance))
                (*pAddItem)(objInstance, *pItem);
            else
                pAddItem->CountItem(objInstance, *pItem);
        }
        *pbFound = *pbFound || !pInstanceData;
        return BSContainer::Continue;
    }

    bool* pbFound;
    BGSInventoryItem* pItem;
    ObjectInstanceSet* pRemaining;
    AddItemFunctor* pAddItem;
};

// src: PC_PDB_2019 0x1410488a0
BSContainer::ForEachResult FUN_1410488a0(const BGSInventoryItem* apItem, const UpdateStacksFunctor& arFunctor)
{
    BSContainer::ForEachResult eResult = BSContainer::Continue;
    for (BGSInventoryItem::Stack* pStack = apItem->spStackData; eResult == BSContainer::Continue && pStack; pStack = pStack->spNextStack)
        eResult = arFunctor(*pStack);
    return eResult;
}
}   // namespace f4m_1410488a0
