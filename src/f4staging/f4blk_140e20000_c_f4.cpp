// src/f4staging/f4blk_140e20000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x140e2c100
namespace f4m_140e2c100 {
// src: PC_PDB_2019 0x140e2c100

class AIProcess;
class BGSEquipSlot;

// the lock guarding the process's equipped-item array (null when there is none)
extern "C" BSSpinLock* FUN_140e7ace0(const AIProcess* apProcess);

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        const long lCount = _InterlockedDecrement(&m_uiRefCount);
        if (lCount == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    NiPointer& operator=(const NiPointer& arPointer)
    {
        T* pNew = arPointer.m_pObject;
        T* pOld = m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

class EquippedItemData : public NiRefObject
{
};

class BGSObjectInstance
{
public:
    BGSObjectInstance& operator=(const BGSObjectInstance& arInstance);

    void* pObject;
    void* spInstanceData;
};

struct BGSEquipIndex
{
    bool operator==(const BGSEquipIndex& arIndex) const { return uiIndex == arIndex.uiIndex; }

    unsigned int uiIndex;
};

class EquippedItem
{
public:
    __forceinline EquippedItem& operator=(const EquippedItem& arItem)
    {
        Item = arItem.Item;
        pEquipSlot = arItem.pEquipSlot;
        EquipIndex = arItem.EquipIndex;
        spData = arItem.spData;
        return *this;
    }

    BGSObjectInstance Item;              // +0x00
    const BGSEquipSlot* pEquipSlot;      // +0x10
    BGSEquipIndex EquipIndex;            // +0x18
    NiPointer<EquippedItemData> spData;  // +0x20
};

class EquippedItemArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    EquippedItem& operator[](unsigned int auiIndex) const { return static_cast<EquippedItem*>(data)[auiIndex]; }

    template <class F>
    unsigned int find_if(const F& arFunctor) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        const EquippedItemArray& rItems = *this;
        for (unsigned int i = 0; i < rItems.size && uiIndex == 0xFFFFFFFF; ++i) {
            const EquippedItem& rItem = rItems[i];
            if (arFunctor(rItem))
                uiIndex = i;
        }
        return uiIndex;
    }
};

struct EquipIndexMatches
{
    EquipIndexMatches(const BGSEquipIndex& arIndex) : rIndex(arIndex) {}
    bool operator()(const EquippedItem& arItem) const { return arItem.EquipIndex == rIndex; }
    const BGSEquipIndex& rIndex;
};

class MiddleHighProcessData
{
public:
    char pad00[0x288];
    EquippedItemArray EquippedItems;     // +0x288
};

class AIProcess
{
public:
    bool GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const;

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;  // +0x08
};

bool AIProcess::GetEquippedItem(BGSEquipIndex aEquipIndex, EquippedItem& arItem) const
{
    BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(this));
    MiddleHighProcessData* pData = pMiddleHigh;
    unsigned int uiIndex = pData ? pData->EquippedItems.find_if(EquipIndexMatches(aEquipIndex)) : 0xFFFFFFFF;
    if (pData) {
        if (uiIndex != 0xFFFFFFFF)
            arItem = pMiddleHigh->EquippedItems[uiIndex];
    }
    return uiIndex != 0xFFFFFFFF;
}
}   // namespace f4m_140e2c100

// @f4 0x140e2c630
namespace f4m_140e2c630 {
// src: PC_PDB_2019 0x140e2c630

class Actor;
class AIProcess;

extern "C" BSSpinLock* FUN_140e7ace0(const AIProcess* apProcess);

class BGSEquipSlot
{
public:
    bool CheckForSlotConflict(const BGSEquipSlot* apSlot) const;
};

class BSIntrusiveRefCounted
{
public:
    unsigned int DecRef() const { return _InterlockedDecrement(&lRefCount); }

    mutable volatile long lRefCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pOld = pPtr;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pPtr;
};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    BGSObjectInstance(const BGSObjectInstance& arInstance);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

class EquippedItemData : public NiRefObject
{
};

class EquippedWeaponData : public EquippedItemData
{
public:
    void ReleaseSounds(bool abFade);
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    T* m_pObject;
};

struct BGSEquipIndex
{
    unsigned int uiIndex;
};

extern "C" const BGSEquipIndex DAT_1458e2998;

class EquippedItem
{
public:
    EquippedItem(const BGSObjectInstance& arItem, const BGSEquipSlot* apSlot, BGSEquipIndex aIndex)
        : Item(arItem), pEquipSlot(apSlot), EquipIndex(aIndex) {}

    bool Matches(const EquippedItem& arItem) const
    {
        return Item.pObject == arItem.Item.pObject &&
            (!arItem.pEquipSlot || pEquipSlot->CheckForSlotConflict(arItem.pEquipSlot));
    }

    BGSObjectInstance Item;
    const BGSEquipSlot* pEquipSlot;
    BGSEquipIndex EquipIndex;
    NiPointer<EquippedItemData> spData;
};

static __forceinline EquippedItem MakeMatchItem(TESForm* apItem, const BGSEquipSlot* apSlot)
{
    const BGSObjectInstance item(apItem, 0);
    return EquippedItem(item, apSlot, DAT_1458e2998);
}

struct EquippedItemMatches
{
    explicit EquippedItemMatches(const EquippedItem& arItem) : rItem(arItem) {}
    bool operator()(const EquippedItem& arItem) const { return arItem.Matches(rItem); }

    const EquippedItem& rItem;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    static size_t ItemOffset(unsigned int auiIndex) { return sizeof(T) * auiIndex; }

    T& ItemAtOffset(size_t itemOffset) const
    {
        return *reinterpret_cast<T*>(static_cast<char*>(this->data) + itemOffset);
    }
    void Remove(unsigned int auiIndex, unsigned int auiCount);

    template <class Predicate>
    unsigned int find_if(const Predicate& arMatches, unsigned int auiStart = 0, size_t startOffset = 0) const
    {
        unsigned int uiIndex = 0xFFFFFFFF;
        const BSTArray& rItems = *this;
        const unsigned int uiSize = rItems.size;
        unsigned int i = auiStart;
        size_t itemOffset = startOffset;
        for (; i < uiSize && uiIndex == 0xFFFFFFFF; ++i, itemOffset += sizeof(T)) {
            if (arMatches(rItems.ItemAtOffset(itemOffset)))
                uiIndex = i;
        }
        return uiIndex;
    }
};

class MiddleHighProcessData
{
public:
    char pad00[0x288];
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;
};

struct InventoryEvent
{
    unsigned int uiType;
    BGSEquipIndex EquipIndex;
};

extern "C" void FUN_140e79aa0(AIProcess* apProcess, const InventoryEvent& arEvent);

class AIProcess
{
public:
    void ClearEquippedItem(Actor* apActor, TESForm* apItem, const BGSEquipSlot* apSlot);

    void* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

void AIProcess::ClearEquippedItem(Actor*, TESForm* apItem, const BGSEquipSlot* apSlot)
{
    if (pMiddleHigh) {
        const EquippedItem matchItem = MakeMatchItem(apItem, apSlot);
        BSAutoLock<BSSpinLock> lock(FUN_140e7ace0(this));

        unsigned int uiIndex = pMiddleHigh->EquippedItems.find_if(EquippedItemMatches(matchItem));
        while (uiIndex != 0xFFFFFFFF) {
            const BSTArray<EquippedItem, BSTArrayHeapAllocator>& rItems = pMiddleHigh->EquippedItems;
            EquippedItem& rItem = static_cast<EquippedItem*>(rItems.data)[uiIndex];
            const size_t itemOffset = rItems.ItemOffset(uiIndex);
            const unsigned char kWeaponFormType = 0x2B;
            if (rItem.Item.pObject->cFormType == kWeaponFormType) {
                static_cast<EquippedWeaponData*>(rItem.spData.m_pObject)->ReleaseSounds(false);
                const InventoryEvent event = {0, rItem.EquipIndex};
                FUN_140e79aa0(this, event);
            }
            pMiddleHigh->EquippedItems.Remove(uiIndex, 1);
            uiIndex = pMiddleHigh->EquippedItems.find_if(EquippedItemMatches(matchItem), uiIndex, itemOffset);
        }
    }
}
}   // namespace f4m_140e2c630

// @f4 0x140e2c880
namespace f4m_140e2c880 {
class Actor;

// Reference counting the engine's scene objects use; the last release calls DeleteThis.
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject && _InterlockedDecrement(&pObject->m_uiRefCount) == 0)
        {
            pObject->DeleteThis();
        }
    }

    T* m_pObject;
};

// Reference counting for plain engine objects; the last release deletes the object.
class BSIntrusiveRefCounted
{
public:
    virtual ~BSIntrusiveRefCounted();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
    T * pReleased = pObject;
    if (pReleased)
    {
        const auto t735 = _InterlockedDecrement(& pReleased->uiRefCount);
        if (t735 == 0)
        {
            delete pReleased;
        }
    }
}

    T* pObject;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
};

class EquippedItemData : public NiRefObject
{
};

class EquippedWeaponData : public EquippedItemData
{
public:
    void ReleaseSounds(bool abImmediate);
};

// The base object of an equipped item; only the form type byte is read here.
struct EquippedObject
{
    void* pVtable;                  // +0x00
    void* pSourceFiles;             // +0x08
    uint32_t uiFormFlags;           // +0x10
    uint32_t uiFormID;              // +0x14
    uint16_t usInGameFlags;         // +0x18
    uint8_t ucFormType;             // +0x1a
};

// One entry of the equipped item list (40 bytes).
struct EquippedItem
{
    EquippedObject* pObject;                        // +0x00
    BSTSmartPointer<TBO_InstanceData> spInstance;   // +0x08
    uint64_t uiEquipSlot;                           // +0x10
    uint32_t uiStackID;                             // +0x18
    NiPointer<EquippedItemData> spData;             // +0x20
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(T* apEntry) : pEntry(apEntry) {}
        ~const_iterator() {}

        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }
        T& operator*() const { return *pEntry; }
        const_iterator& operator++()
        {
            ++pEntry;
            return *this;
        }

    protected:
        T* pEntry;
    };

    class iterator : public const_iterator
    {
    public:
        explicit iterator(T* apEntry) : const_iterator(apEntry) {}
        ~iterator() {}
    };
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Clear()
    {
    if (this->data)
    {
        const auto t912 = this->data;
        DestructItems(static_cast < T * >(t912), size);
        this->Deallocate();
        size = 0;
    }
}

private:
    static void DestructItems(T* apItems, uint32_t auiCount)
    {
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            apItems[i].~T();
        }
    }
};

struct MiddleHighProcessData
{
    uint8_t aDataBeforeEquippedItems[0x280];                        // +0x000, not used here
    BSSpinLock EquippedItemsLock;                                   // +0x280
    BSTArray<EquippedItem, BSTArrayHeapAllocator> EquippedItems;    // +0x288
};

// What changed in the actor's inventory.
struct InventoryEvent
{
    uint32_t eType;     // +0x00
    uint32_t uiStackID; // +0x04
};

class AIProcess
{
public:
    void ClearEquippedItems(Actor* apActor);

    BSSpinLock* FUN_140e7ace0();                            // the equipped item list's lock
    void FUN_140e79aa0(const InventoryEvent& arEvent);      // NotifyInventoryEvent

    void* pMiddleLow;                       // +0x00
    MiddleHighProcessData* pMiddleHigh;     // +0x08
};

enum
{
    kFormType_Weapon = 0x2b
};

// src: PC_PDB_2019 0x140e2c880
void AIProcess::ClearEquippedItems(Actor* apActor)
{
    if (pMiddleHigh == nullptr)
    {
        return;
    }
    BSAutoLock < BSSpinLock > kLock(FUN_140e7ace0());
    BSTArray < EquippedItem, BSTArrayHeapAllocator > & rItems = pMiddleHigh->EquippedItems;
    for (BSTArray < EquippedItem, BSTArrayHeapAllocator >::iterator it = rItems.begin(), end = rItems.end(); it != end; ++ it)
    {
        EquippedItem & rItem = * it;
        const auto ucType = rItem.pObject->ucFormType;
        if (kFormType_Weapon == ucType)
        {
            static_cast < EquippedWeaponData * >(rItem.spData.m_pObject)->ReleaseSounds(false);
            InventoryEvent kEvent;
            kEvent.uiStackID = rItem.uiStackID;
            kEvent.eType = 0;
            FUN_140e79aa0(kEvent);
        }
    }
    pMiddleHigh->EquippedItems.Clear();
}
}   // namespace f4m_140e2c880
