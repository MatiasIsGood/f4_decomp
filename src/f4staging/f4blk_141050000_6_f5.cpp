// src/f4staging/f4blk_141050000_6_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x141056960
namespace f4m_141056960 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
struct TESFileContainer
{
    class TESFileArray* pFiles; // inferred from TESForm source-file access
};

class TESForm
{
public:
    virtual ~TESForm();

    TESFileContainer SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : iHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : iHandle(ahHandle.iHandle) {}

    unsigned int iHandle;  // guess
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    unsigned int iBits;          // +00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps one out-of-line copy of it.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        unsigned int iHandle = ahHandle.iHandle;
        if (iHandle)
        {
            unsigned int uiIndex = iHandle & Handle::INDEX_MASK;
            unsigned int uiAge = iHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            arspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.iBits & Handle::IN_USE_BIT) || (rEntry.iBits & Handle::AGE_MASK) != uiAge
                || (arspObject->uiRefCount >> 11) != uiIndex)
                arspObject = 0;
        }
        else
        {
            arspObject = 0;
        }
        return arspObject != 0;
    }
};

extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.iHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>
{
    BSTScatterTableHeapAllocator<Entry> allocator;
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> delegates; // name inferred
    BSSpinLock lock;
    uint64_t uiUnknown38; // meaning unknown
};

enum COMBAT_STANCE : int;

extern float DAT_145ac7a08;  // current AI time (guess)

class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fDuration; }
};

template <class T> class CombatBlackboardKey {};

extern CombatBlackboardKey<AITimer> DAT_145ad7b00;  // the blackboard key of a summon cast timer (guess)

class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class Actor;
class CombatController;

// Layout from its constructor (0x14108c6b0); the names are guesses.
class CombatState
{
public:
    bool CheckTargetEngaged() const;

    uint64_t uiUnknown00;                  // meaning unknown
    uint64_t uiUnknown08;                  // meaning unknown
    uint64_t uiUnknown10;                  // meaning unknown
    CombatController* pCombatController;   // +0x18
    bool bUnknown20;                       // +0x20 meaning unknown
};

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
    bool IsFleeing() const;
};

class MagicItem;
class EffectItem;
class CombatInventoryItemResource;
class BGSSaveFormBuffer;

class CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual ~CombatInventoryItem();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10() = 0;
    virtual void SaveGame(BGSSaveFormBuffer* apBuffer) const;
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual void UnknownVirtual30();
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();
    virtual float CalculateScore(CombatController* apCombatController) const = 0;
    virtual CombatInventoryItem* Clone() const = 0;
    virtual bool CheckBusy(CombatController* apCombatController) const;
    virtual void UnknownVirtual60();
    virtual bool GetResource(CombatController* apCombatController, CombatInventoryItemResource& arResource) const;
    virtual void UnknownVirtual70();
    virtual void UnknownVirtual78();
    virtual void UnknownVirtual80();
    virtual void UnknownVirtual88();
    virtual void UnknownVirtual90();
    virtual void UnknownVirtual98();
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    // Slots this function does not use are placeholders.
    virtual void UnknownVirtualA0() = 0;
    virtual void UnknownVirtualA8() = 0;
    virtual MagicItem* GetMagicItem() const;  // reasoned name: returns the form of the BGSObjectInstance at +0x10

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
    uint64_t uiUnknown30;  // meaning unknown
    EffectItem* pEffect;   // +0x38
    float fDuration;       // +0x40
    float fMagnitude;      // +0x44
    float fCost;           // +0x48
};

extern SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration;

class CombatFormObject : public NiRefObject {};

class CombatMagicCaster : public CombatFormObject
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
        const CombatInventoryItemMagic* apMagicItem);

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

class CombatMagicCasterSummon : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
};

// src: PC_PDB_2019 0x141056960
bool CombatMagicCasterSummon::CheckShouldEquip(const CombatController* apCombatController,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bEquip = false;
    if (!apCombatController->IsFleeing() && apCombatController->pCombatBlackboard->GetValue(DAT_145ad7b00).IsExpired()
        && CheckCost(apCombatController, apMagicItem))
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
        if (!CheckAlreadyCast(spattacker.pPointer, apMagicItem->GetMagicItem())
            && CheckTargetValid(apCombatController, spattacker.pPointer, apMagicItem))
        {
            if (apMagicItem->fDuration > fCombatMagicDefaultLongDuration.uValue.f)
                bEquip = apCombatController->pCombatState->bUnknown20;
            else
                bEquip = apCombatController->pCombatState->CheckTargetEngaged();
        }
    }
    return bEquip;
}
}   // namespace f4m_141056960

// @f4 0x141056ac0
namespace f4m_141056ac0 {
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << IndexBits) - 1,
        AGE_MASK = ((1u << AgeBits) - 1) << IndexBits,
        IN_USE_BIT = 1u << (IndexBits + AgeBits)
    };

    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& ahHandle) : uiHandle(ahHandle.uiHandle) {}

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();   // name is a guess
    long uiRefCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteSelf();
    }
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
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
private:
    T* m_pObject;
};


class TESFile;
struct TESFileContainer { TESFile** pFiles; };
class TESForm
{
public:
    virtual ~TESForm();
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

class HandleManager;
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type.
    static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};


extern const BSPointerHandle<Actor> DAT_1438cce04;  // a null actor handle

// A cached pointer, or the handle to look it up by when there is no cached pointer.
// The class names are from the symbols; the member names are guesses.
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apPointer, BSPointerHandle<T> ahHandle) : pPointer(apPointer), hHandle(apPointer ? DAT_1438cce04 : ahHandle) {}

    T* pPointer;                 // +00
    BSPointerHandle<T> hHandle;  // +08
};

// Holds the object of a CombatHandlePtrProxy alive while it is used (layout from Add<CombatHandlePtr> at
// 0x1410332f0; the member names are guesses).
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hHandle.uiHandle)
        {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPointer);
            pPointer = spPointer;
        }
        else
        {
            pPointer = arProxy.pPointer;
        }
    }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Simplified scatter table: the real templates take more parameters (BSTScatterTableTraits<Key, Value,
// BSTScatterTableDefaultKVStorage, ...>); field names and offsets are the real ones.
template <class Key, class Value>
struct BSTScatterTableKernel : BSTScatterTableTraits<Key, Value>, BSTScatterTableDefaultHashPolicy<Key>
{
    typedef BSTScatterTableEntry<Key, Value> Entry;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    Entry* pTerminator;
};

template <class Key, class Value>
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    Entry* pTable;
};

template <class Key, class Value> struct BSTHashMapTraits {};

template <class Key, class Value>
class BSTHashMap : public BSTHashMapTraits<Key, Value>, public BSTScatterTableBase<Key, Value>
{
};

class BSFixedString;
class CombatDelegateBase;
template <class T, int N> class BSTSmallArray;
class CombatBehaviorTree;
class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

enum COMBAT_STANCE : int;

extern float DAT_145ac7a08;  // current AI time (guess)

class AITimer
{
public:
    float fStartTime;  // name inferred
    float fDuration;   // name inferred

    bool IsExpired() const { return DAT_145ac7a08 - fStartTime >= fDuration; }
};

template <class T> class CombatBlackboardKey {};

extern CombatBlackboardKey<AITimer> DAT_145ad7b00;  // the blackboard key of a summon cast timer (guess)

class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class Actor;
class CombatController;

// Layout from its constructor (0x14108c6b0); the names are guesses.
class CombatState
{
public:
    bool CheckTargetEngaged() const;

    BSTArray<class CombatUnreachableTarget, BSTArrayHeapAllocator> unreachableTargets;
    CombatController* pCombatController;   // +0x18
    bool uiUnknown20; // meaning unknown
};

class CombatController : public CombatEventSource
{
public:
    class CombatGroup* pCombatGroup;
    class CombatState* pCombatState;
    class CombatInventory* pCombatInventory;
    class CombatBlackboard* pCombatBlackboard;
    class CombatBehaviorController* pBehaviorController;
    BSPointerHandle<Actor> hAttacker;
    BSPointerHandle<Actor> hTarget;
    BSPointerHandle<Actor> hLastTarget;
    COMBAT_STANCE eCurrentStance;
    COMBAT_STANCE eDesiredStance;
    class TESCombatStyle* pCurrentCombatStyle;
    AITimer UpdateTimer;
    float fLowMovementDelta;
    BSTArray<class CombatAimController*, BSTArrayHeapAllocator> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*, BSTArrayHeapAllocator> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea>, BSTArrayHeapAllocator> CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*, BSTArrayHeapAllocator> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject>, BSTArrayHeapAllocator> CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

class BGSObjectInstance
{
public:
    TESForm* pObject;
    BSTSmartPointer<class TBO_InstanceData> spInstanceData;
};

class CombatInventoryItemSlot
{
public:
    const class BGSEquipSlot* pEquipSlot;
    unsigned short uiUnknown08; // meaning unknown
    unsigned short uiUnknown0A; // meaning unknown
};

class CombatInventoryItem : public NiRefObject
{
    BGSObjectInstance object;
    float fUnknown20; // meaning unknown
    unsigned int uiFlags;
    CombatInventoryItemSlot slot;
};

class CombatInventoryItemMagic : public CombatInventoryItem
{
public:
    class EffectItem* pEffect;
    float fDuration;
};

class MagicItem;
extern SettingT<GameSettingCollection> fCombatMagicDefaultLongDuration;

class CombatFormObject : public NiRefObject {};

class CombatMagicCaster : public CombatFormObject
{
protected:
    bool CheckCost(const CombatController* apCombatController) const;
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);
    static bool CheckTargetValid(const CombatController* apCombatController, Actor* apTarget,
        const CombatInventoryItemMagic* apMagicItem);

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

class CombatMagicCasterSummon : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141056ac0
bool CombatMagicCasterSummon::CheckStartCast(const CombatController* apCombatController)
{
    bool startCast = false;
    if (apCombatController->pCombatBlackboard->GetValue(DAT_145ad7b00).IsExpired())
    {
        CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(
            apCombatController->spCachedAttacker, apCombatController->hAttacker));
        if (CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.pPointer, pMagic)
            && CheckTargetValid(apCombatController, spattacker.pPointer, spMagicItem))
        {
            if (spMagicItem->fDuration > fCombatMagicDefaultLongDuration.uValue.f)
                startCast = apCombatController->pCombatState->uiUnknown20;
            else
                startCast = apCombatController->pCombatState->CheckTargetEngaged();
        }
    }
    return startCast;
}
}   // namespace f4m_141056ac0
