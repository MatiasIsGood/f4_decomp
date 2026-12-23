#include "f4_common.h"
#include "Actor.h"
#include "MemoryManager.h"
#include <intrin.h>

class BGSEquipSlot;
class SpellItem;
class TESContainer;
class TESObjectWEAP;
class TESRace;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue
    };
}

// The lock routines (BSReadWriteLock members, called by address).
void FUN_141b109b0(BSReadWriteLock* apLock);   // LockForWrite
void FUN_141b10930(BSReadWriteLock* apLock);   // LockForRead
void FUN_141b10bf0(BSReadWriteLock* apLock);   // UnlockRead
void FUN_141b10c00(BSReadWriteLock* apLock);   // UnlockWrite

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b109b0(pLock); }
    ~BSAutoWriteLock()
    {
        if (pLock)
            FUN_141b10c00(pLock);
    }

    BSReadWriteLock* pLock;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { FUN_141b10930(pLock); }
    ~BSAutoReadLock()
    {
        if (pLock)
            FUN_141b10bf0(pLock);
    }

    BSReadWriteLock* pLock;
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
    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            if (apObject)
                apObject->IncRefCount();
            T* pPrevious = m_pObject;
            m_pObject = apObject;
            if (pPrevious)
                pPrevious->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// The table of live handles.
struct HandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pObject;
};

extern HandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle,
                                                                 NiPointer<T>& arSmartPointer)
{
    unsigned int uiBits = arHandle.iBits;
    if (uiBits) {
        unsigned int uiIndex = uiBits & 0x1fffff;
        unsigned int uiAge = uiBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[uiIndex];
        arSmartPointer = static_cast<T*>(rEntry.pObject);
        unsigned int uiEntryBits = rEntry.uiBits;
        if (!(uiEntryBits & 0x4000000) || (uiEntryBits & 0x3e00000) != uiAge
            || static_cast<BSHandleRefObject*>(arSmartPointer.m_pObject)->m_uiRefCount >> 11 != uiIndex)
            arSmartPointer = 0;
    } else {
        arSmartPointer = 0;
    }
    return arSmartPointer != 0;
}

extern ActorHandle DAT_1438cce04;   // the empty handle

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

class BGSObjectInstance
{
public:
    ~BGSObjectInstance()
    {
        if (pInstanceData)
            pInstanceData->DecRef();
    }

    TESForm* pObject;                  // 0x0
    TBO_InstanceData* pInstanceData;   // 0x8
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSInventoryItem
{
public:
    static BGSInventoryItem& GetScratchItem();

    TESForm* pObject;   // 0x0
    void* pStackData;   // 0x8
};

// BSTArray<BGSInventoryItem>
class BGSInventoryItemArray
{
public:
    BGSInventoryItem* begin() { BGSInventoryItem* p = 0; if (uiSize) p = pItems; return p; }
    BGSInventoryItem* end() { if (!uiSize) return 0; return pItems + uiSize; }

    BGSInventoryItem* pItems;   // 0x0
    unsigned int uiCapacity;    // 0x8
    unsigned int uiPad0c;
    unsigned int uiSize;        // 0x10
};

// A position in the item array.
class BGSInventoryItemIterator
{
public:
    BGSInventoryItemIterator(BGSInventoryItem* apItem) : pItem(apItem) {}
    bool operator!=(const BGSInventoryItemIterator& arOther) const { return pItem != arOther.pItem; }
    BGSInventoryItemIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    BGSInventoryItem& operator*() const { return *pItem; }

    BGSInventoryItem* pItem;
};

class BGSInventoryList
{
public:
    unsigned char unk00[0x58];
    BGSInventoryItemArray kItems;   // 0x58
    unsigned char unk70[0x8];
    BSReadWriteLock kLock;      // 0x78
};

class CombatController
{
public:
    unsigned char unk000[0x68];
    ActorHandle hAttacker;      // 0x68
    unsigned char unk06c[0x10c];
    Actor* pCachedAttacker;     // 0x178
};

struct EquipSlotData;

// Actor routines called by address.
class CombatActor : public Actor
{
public:
    BGSObjectInstanceT<TESObjectWEAP> FUN_140dffd80() const;   // GetUnarmedWeapon
};
void FUN_140e14500(Actor* apActor, void* apVisitor);            // ForEachSpell
void FUN_140dfe930(Actor* apActor, Actor* apTarget);            // ResetDamagePerSecond
bool FUN_140603fd0(TESRace* apRace);                            // TESRace::QCanUseMeleeWeapons
TESContainer* FUN_1404011f0(TESObjectREFR* apRef);              // TESObjectREFR::HasContainer

class CombatInventoryItem
{
public:
    unsigned char unk00[0x40];
};

class CombatInventoryItemOneHandedBlock : public CombatInventoryItem
{
public:
    CombatInventoryItemOneHandedBlock(TESForm* apObject, float afA, float afB);
    void* operator new(size_t uiSize) { return MemoryManager::Instance().Allocate(uiSize, 0, false); }
};

extern BGSEquipSlot* DAT_1459dc0d0;   // the default one-handed equip slot

class CombatInventory
{
public:
    void Init();
    void Clear();

protected:
    bool AddItem(const BGSObjectInstance& arObjInstance);
    bool AddItem(CombatInventoryItem* apItem, const BGSEquipSlot* apSlot);
    void DetermineEquipment();

public:

    CombatController* pCombatController;   // 0x0
    unsigned char unk008[0xd8];
    const void* pEquipSlotArray;           // 0xe0
    unsigned char unk0e8[0x104];
    BSReadWriteLock Lock;                  // 0x1ec
};

// The item visitor (captures the inventory).
struct AddItemFunctor
{
    CombatInventory* pThis;
};

// The per-item stack visitor.
struct AddStacksFunctor
{
    bool* pbFound;
    BGSInventoryItem* pItem;
    AddItemFunctor* pAddItem;
};

// The container object visitor.
struct AddContainerObjectFunctor
{
    BGSInventoryItem* pScratch;
    AddItemFunctor* pAddItem;
};

void FUN_141048620(BGSInventoryItem* apItem, AddStacksFunctor& arFunctor);            // BGSInventoryItem::ForEachStack<lambda>
void FUN_141047fd0(TESContainer* apContainer, AddContainerObjectFunctor& arFunctor);  // TESContainer::ForEachContainerObject<lambda>

extern const void* DAT_142d5be68;   // ForEachFunctorAdapter<SpellItem&, Actor::ForEachSpellVisitor, lambda>
extern const void* DAT_142d41818;   // Actor::ForEachSpellVisitor

// Actor::ForEachSpellVisitor adapter holding the spell lambda (captures the inventory).
struct AddSpellAdapter
{
    AddSpellAdapter(CombatInventory* apThis) : pVtable(&DAT_142d5be68), pThis(apThis) {}
    ~AddSpellAdapter() { pVtable = &DAT_142d41818; }

    const void* pVtable;
    CombatInventory* pThis;
};

struct CachedActor
{
    CachedActor(Actor* apActor, ActorHandle ahActor) : pActor(apActor), hActor(apActor ? DAT_1438cce04 : ahActor) {}

    Actor* pActor;
    ActorHandle hActor;
};

// An actor and the smart pointer that keeps it alive.
struct ActorPointer
{
    Actor* operator->() const { return pActor; }
    operator Actor*() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

inline ActorPointer GetAttacker(const CombatController* apController)
{
    CachedActor kAttacker(apController->pCachedAttacker, apController->hAttacker);
    ActorPointer kResult;
    if (kAttacker.hActor.iBits) {
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(kAttacker.hActor, kResult.spActor);
        kResult.pActor = kResult.spActor;
    } else {
        kResult.pActor = kAttacker.pActor;
    }
    return kResult;
}

// src: PC_PDB_2019 0x14103e3e0
void CombatInventory::Init()
{
    BSAutoWriteLock lock(Lock);
    ActorPointer spattacker = GetAttacker(pCombatController);
    Actor* pattacker = spattacker;
    pEquipSlotArray = reinterpret_cast<char*>(pattacker->pRace) + 0x5d8;
    Clear();

    AddItemFunctor addItemFunctor = { this };
    BGSInventoryList* pList = pattacker->pInventoryList;
    if (pList) {
        BSAutoReadLock readLock(pList->kLock);
        for (BGSInventoryItemIterator it(pList->kItems.begin()), itEnd(pList->kItems.end()); it != itEnd; ++it) {
            bool bFound = false;
            AddStacksFunctor kFunctor = { &bFound, &*it, &addItemFunctor };
            FUN_141048620(&*it, kFunctor);
        }
    } else {
        TESContainer* pContainer = FUN_1404011f0(pattacker);
        if (pContainer) {
            AddContainerObjectFunctor kFunctor = { &BGSInventoryItem::GetScratchItem(), &addItemFunctor };
            FUN_141047fd0(pContainer, kFunctor);
        }
    }

    AddSpellAdapter addSpellFunctor(this);
    FUN_140e14500(pattacker, &addSpellFunctor);

    BGSObjectInstanceT<TESObjectWEAP> kUnarmed = static_cast<CombatActor*>(pattacker)->FUN_140dffd80();
    AddItem(kUnarmed);

    BGSEquipSlot* pSlot = DAT_1459dc0d0;
    if (pSlot && FUN_140603fd0(pattacker->pRace))
        AddItem(new CombatInventoryItemOneHandedBlock(kUnarmed.pObject, 1.0f, 0.0f), pSlot);

    DetermineEquipment();
    FUN_140dfe930(pattacker, 0);
}
