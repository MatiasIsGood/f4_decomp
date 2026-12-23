// src/f4staging/f4blk_1410a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x1410a3160
namespace f4m_1410a3160 {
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
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;               // +08
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags; // +18
    unsigned char cFormType;          // +1A
};

// Only the members this function needs.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
};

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

    // The non-const form also clears the handle when the object is gone.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& arspObject)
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
            {
                ahHandle.iHandle = 0;
                arspObject = 0;
            }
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
    CombatHandlePtrProxy() : pPointer(0) {}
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

    // Looks the object up from a bare handle (the game builds these from CombatTarget entries, see
    // BSTArray::Add<CombatTarget*, CombatHandlePtr<Actor> >; this constructor form is a guess).
    explicit CombatHandlePtr(BSPointerHandle<T> ahHandle)
    {
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spPointer);
        pPointer = spPointer;
    }

    operator T*() const { return pPointer; }

    NiPointer<T> spPointer;  // +00
    T* pPointer;             // +08
};

class CombatController;
class CombatArea;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t uiIndex) { return static_cast<T*>(this->data)[uiIndex]; }
};
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key Key;
    Value Value;
};

template <class Key, class Value>
struct BSTScatterTableEntry : BSTScatterTableDefaultKVStorage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key, class Value> struct BSTScatterTableTraits {};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};

// Scatter table types cut down to the two template arguments this layout needs (the real traits take more).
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
struct BSTScatterTableBase : BSTScatterTableKernel<Key, Value>,
                             BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value> >
{
    BSTScatterTableEntry<Key, Value>* pTable;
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

class AITimer
{
public:
    float fStartTime, fDuration;  // names inferred
};

class CombatEventSource
{
    BSTHashMap<unsigned, BSTSmallArray<CombatDelegateBase, 2>*> Map;
    BSSpinLock Lock;
    unsigned int uiRegisteredEvents;
    unsigned int uiModifiedCount;
};

enum COMBAT_STANCE : unsigned int;

// One entry of CombatGroup::TargetArray (0xD0 bytes); only the handle is used here.
class CombatTarget
{
public:
    BSPointerHandle<Actor> hTarget;  // +00 (name is a guess)
    unsigned int uiUnknown04;        // meaning unknown
    uint64_t uiUnknown08;            // meaning unknown
    uint64_t uiUnknown10;            // meaning unknown
    uint64_t uiUnknown18;            // meaning unknown
    uint64_t uiUnknown20;            // meaning unknown
    uint64_t uiUnknown28;            // meaning unknown
    uint64_t uiUnknown30;            // meaning unknown
    uint64_t uiUnknown38;            // meaning unknown
    uint64_t uiUnknown40;            // meaning unknown
    uint64_t uiUnknown48;            // meaning unknown
    uint64_t uiUnknown50;            // meaning unknown
    uint64_t uiUnknown58;            // meaning unknown
    uint64_t uiUnknown60;            // meaning unknown
    uint64_t uiUnknown68;            // meaning unknown
    uint64_t uiUnknown70;            // meaning unknown
    uint64_t uiUnknown78;            // meaning unknown
    uint64_t uiUnknown80;            // meaning unknown
    uint64_t uiUnknown88;            // meaning unknown
    uint64_t uiUnknown90;            // meaning unknown
    uint64_t uiUnknown98;            // meaning unknown
    uint64_t uiUnknownA0;            // meaning unknown
    uint64_t uiUnknownA8;            // meaning unknown
    uint64_t uiUnknownB0;            // meaning unknown
    uint64_t uiUnknownB8;            // meaning unknown
    uint64_t uiUnknownC0;            // meaning unknown
    uint64_t uiUnknownC8;            // meaning unknown
};

// Only the members this function needs (names from the symbols).
class CombatGroup
{
public:
    unsigned int uiGroupID;              // +00
    unsigned int uiGroupNum;             // +04
    BSTArray<CombatTarget> TargetArray;  // +08
};

class CombatController : public CombatEventSource
{
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

    CombatGroup* pCombatGroup;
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
    BSTArray<class CombatAimController*> AimControllerArray;
    CombatAimController* pActiveAimController;
    CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    CombatViewController* pActiveViewController;
    BSTArray<NiPointer<CombatArea> > CombatAreaArray;
    CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<CombatTargetSelector> spDefaultTargetSelector;
    CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};


// Built once per search; the constructor fills it from the attacker and its combat state.
// Layout from the constructor; the member names are not known.
class CombatTargetSelectorData
{
public:
    CombatTargetSelectorData(Actor* apAttacker, CombatController* apCombatController);

    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
};

class BGSSaveGameBuffer;

class CombatObjectBase : public NiRefObject
{
};

class CombatTargetSelector : public CombatObjectBase
{
public:
    enum PRIORITY : int {};

    // Slots not used here are placeholders (only SaveGame and SelectTarget are named in the symbols).
    virtual void UnknownVirtual10();
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual BSPointerHandle<Actor> SelectTarget() = 0;
    virtual void UnknownVirtual38();
    virtual void UnknownVirtual40();

    static bool IsValidTarget(Actor* apAttacker, Actor* apTarget);

    CombatController* pCombatController;  // +10
    BSPointerHandle<Actor> hTarget;       // +18 the selected target (name is a guess)
    PRIORITY ePriority;                   // +1C
    uint32_t uiUnknown20;                 // meaning unknown
};

class CombatTargetSelectorStandard : public CombatTargetSelector
{
public:
    virtual BSPointerHandle<Actor> SelectTarget();

protected:
    virtual float CalculateTargetScore(Actor* apAttacker, const CombatTarget* apTarget,
                                       const CombatTargetSelectorData& arData) const;

    BSPointerHandle<Actor> FindBestTarget() const;

    AITimer UpdateTimer;  // +28
};

// src: PC_PDB_2019 0x1410a3160
BSPointerHandle<Actor> CombatTargetSelectorStandard::FindBestTarget() const
{
    CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
    BSPointerHandle<Actor> hBestTarget = DAT_1438cce04;
    CombatGroup* pGroup = pCombatController->pCombatGroup;
    uint32_t uiCount = pGroup->TargetArray.size;
    if (uiCount)
    {
        if (uiCount > 1)
        {
            float fBestScore = -3.402823466e+38f;
            CombatTargetSelectorData data(spattacker, pCombatController);
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                const CombatTarget* pTarget = &pGroup->TargetArray[i];
                float fScore = CalculateTargetScore(spattacker, pTarget, data);
                if (fScore > fBestScore)
                {
                    hBestTarget = pTarget->hTarget;
                    fBestScore = fScore;
                }
            }
        }
        else
        {
            const CombatTarget& rTarget = pGroup->TargetArray[0];
            if (CombatTargetSelector::IsValidTarget(spattacker, CombatHandlePtr<Actor>(rTarget.hTarget)))
                hBestTarget = rTarget.hTarget;
        }
    }
    return hBestTarget;
}
}   // namespace f4m_1410a3160
