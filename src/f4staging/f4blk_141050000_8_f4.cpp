// src/f4staging/f4blk_141050000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "Setting.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"

// @f4 0x141058250
namespace f4m_141058250 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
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
                || (arspObject->m_uiRefCount >> 11) != uiIndex)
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
struct AITimer
{
    float fStartTime, fDuration; // names inferred
};

class CombatController : public CombatEventSource
{
public:
    // Name as CombatAimController::GetAttacker in the symbols.
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }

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

class MagicItem;
class CombatInventoryItemMagic;

class CombatMagicCaster : public NiRefObject
{
public:
    // Vtable slots 0x10 to 0x28 are not named in the symbols.
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual void UnknownVirtual20();
    virtual void UnknownVirtual28();
    virtual bool CheckStartCast(const CombatController* apCombatController);  // vtable +0x30

protected:
    bool CheckCost(const CombatController*) const;
    static bool CheckAlreadyCast(Actor*, const MagicItem*);
    static bool CheckTargetValid(const CombatController*, Actor*, const CombatInventoryItemMagic*);

    NiPointer<CombatInventoryItemMagic> spInventoryItem; // name inferred
    MagicItem* pMagicItem; // name inferred
};

class CombatMagicCasterBoundItem : public CombatMagicCaster
{
public:
    virtual bool CheckStartCast(const CombatController* apCombatController);
};

// src: PC_PDB_2019 0x141058250
bool CombatMagicCasterBoundItem::CheckStartCast(const CombatController* apCombatController)
{
    bool bStart = false;
    CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
    if (CheckCost(apCombatController) && !CheckAlreadyCast(spattacker.pPointer, pMagicItem) &&
        CheckTargetValid(apCombatController, spattacker.pPointer, spInventoryItem))
    {
        bStart = true;
    }
    return bStart;
}
}   // namespace f4m_141058250

// @f4 0x141058640
namespace f4m_141058640 {
template <class T> class NiPointer {

  public:
    T *ptr;
    NiPointer() : ptr(0) {}
    ~NiPointer() {
        if (ptr)
            ptr->DecRefCount();
    }
    void reset() {
        if (ptr) {
            NiPointer<Actor> previous;
            previous.ptr = ptr;
            ptr = 0;
        }
    }
    void Set(T *value) {
        T *old = ptr;
        if (old != value) {
            if (value)
                value->IncRefCount();
            ptr = value;
            if (old)
                old->DecRefCount();
        }
    }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
    unsigned state;
    BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

// GetSmartPointer reads a handle and writes the owning actor pointer through its second argument.
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
    const unsigned bits = aHandle.iBits;
    if (bits) {
        unsigned index = bits & 0x1fffff;
        unsigned age = bits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        spSmartPointerOut.Set(static_cast<Actor *>(entry.object));
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.ptr->m_uiRefCount >> 11) != index)
            spSmartPointerOut.Set(0);
    } else {
        spSmartPointerOut.reset();
    }
    return spSmartPointerOut.ptr != 0;
}
extern const ActorHandle DAT_1438cce04;

template <class T> class CombatHandlePtrProxy {
  public:
    T *pObject;
    ActorHandle hObject;
    CombatHandlePtrProxy(T *ptr, const ActorHandle &h) : pObject(ptr) {
        hObject.iBits = (ptr ? DAT_1438cce04 : h).iBits;
    }
};
typedef CombatHandlePtrProxy<Actor> ActorSource;
template <class T> class CombatHandlePtr {
  public:
    NiPointer<T> spObject;
    T *pObject;
    operator T *() const { return pObject; }
    explicit CombatHandlePtr(const ActorSource &source) {
        if (source.hObject.iBits) {
            FUN_140023870(source.hObject, spObject);
            pObject = spObject.ptr;
        } else {
            pObject = source.pObject;
        }
    }
};

typedef CombatHandlePtr<Actor> ActorRef;
class CombatController {
  public:
    char controllerData[0x68];
    ActorHandle hAttacker, hTarget;
    char combatState[0x108];
    Actor *spCachedAttacker, *spCachedTarget;
    ActorSource Attacker() const {
        ActorHandle attacker = hAttacker;
        return ActorSource(spCachedAttacker, attacker);
    }
    ActorSource Target() const {
        ActorHandle target = hTarget;
        return ActorSource(spCachedTarget, target);
    }
};

class CombatUtilities {
  public:
    static float CalculateDistanceSquared(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2);
    struct CheckDistanceProxy {
        float fDistanceSquared, fOffsetDistance;
        CheckDistanceProxy(float distance, float offset)
            : fDistanceSquared(distance), fOffsetDistance(offset) {}
        // This comparison consumes the temporary, turning the offset into a squared limit.
        bool Exceeds(float range) {
            fOffsetDistance += range;
            fOffsetDistance *= fOffsetDistance;
            return fDistanceSquared > fOffsetDistance;
        }
    };
    static CheckDistanceProxy CheckDistance(const TESObjectREFR *apRef1, const TESObjectREFR *apRef2,
                                            float offset) {
        return CheckDistanceProxy(CalculateDistanceSquared(apRef1, apRef2), offset);
    }
};

// The range query takes the two actors without a receiver.
extern float FUN_1410b8360(Actor *apAttacker, TESObjectREFR *apTarget);
extern SettingT<GameSettingCollection> fCombatMagicArmorDistanceMax;
class CombatMagicCaster {
  public:
    virtual bool CheckStopCast(const CombatController *apCombatController);
};
class CombatMagicCasterArmor : public CombatMagicCaster {
  public:
    virtual bool CheckStopCast(const CombatController *apCombatController);
};
// src: PC_PDB_2019 0x141058640
bool CombatMagicCasterArmor::CheckStopCast(const CombatController *apCombatController) {
    bool result = false;
    ActorRef spattacker(apCombatController->Attacker());
    ActorRef sptarget(apCombatController->Target());
    float fRange = FUN_1410b8360(sptarget, spattacker);
    if (!(fRange > 0.0f) ||
        CombatUtilities::CheckDistance(spattacker, sptarget, fCombatMagicArmorDistanceMax.Float())
            .Exceeds(fRange))
        result = true;
    return result;
}
}   // namespace f4m_141058640

// @f4 0x141058cb0
namespace f4m_141058cb0 {
class HandleManager;

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteSelf();  // name is a guess

    unsigned int uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement((long*)&uiRefCount) & 0x3FF) == 0)
            DeleteSelf();
    }
};

// Only the members this function needs. No virtual function of TESForm is called here.
class TESForm
{
public:
    virtual ~TESForm();

    void* SourceFiles;                // +08 real type TESFileContainer
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};

template <class T>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

template <class Event>
class BSTEventSource
{
public:
    BSSpinLock mLock;                                      // +00
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pSinksA;                // +08
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingRegistersA;     // +20
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> pPendingUnregistersA;   // +38
    signed char cNotifying;                                // +50
};

class IAnimationGraphManagerHolder
{
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
namespace ActorValueEvents { class ActorValueChangedEvent; }
class TESObjectCELL;
class TESBoundObject;
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    NiPoint3A Angle;                    // +00 guess
    NiPoint3A Location;                 // +10 guess
    TESBoundObject* pObjectReference;   // +20 guess
};

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner,
                      public BSTEventSource<ActorValueEvents::ActorValueChangedEvent>
{
public:
    TESObjectCELL* pParentCell;                  // +B8
    OBJ_REFR data;                               // +C0
    LOADED_REF_DATA* pLoadedData;                // +F0
    BGSInventoryList* pInventoryList;            // +F8
    BSTSmartPointer<ExtraDataList> spExtraList;  // +100
    unsigned short usRefScale;                   // +108
    unsigned char eModelState;                   // +10A
    bool bPredestroyed;                          // +10B
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
};

class ActorState
{
public:
    virtual ~ActorState();

    unsigned int uiStateFlags;  // +08 name guessed; bits 17-20 hold the life state
    unsigned int uiUnknown0C;   // meaning unknown
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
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

extern CombatBlackboardKey<AITimer> DAT_145ad7b30;  // the blackboard key of a reanimate cast timer (guess)

class CombatBlackboard
{
public:
    template <class T> T GetValue(const CombatBlackboardKey<T>& aKey) const;
};

class Actor;
class CombatController;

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
};

class CombatFormObject : public NiRefObject {};

class CombatMagicCaster : public CombatFormObject
{
protected:
    static bool CheckCost(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);
    static bool CheckAlreadyCast(Actor* apActor, const MagicItem* apMagicItem);

    NiPointer<CombatInventoryItemMagic> spMagicItem;
    MagicItem* pMagic;
};

class CombatProjectileAimController;

class CombatMagicCasterReanimate : public CombatMagicCaster
{
public:
    static bool CheckShouldEquip(const CombatController* apCombatController, const CombatInventoryItemMagic* apMagicItem);

protected:
    static BSPointerHandle<Actor> FindTarget(const CombatController* apCombatController,
        const CombatInventoryItemMagic* apMagicItem);

    NiPointer<CombatProjectileAimController> spAimController;  // +20
    BSPointerHandle<Actor> hTarget;                            // +28
};

// Life state in bits 17-20 of the actor state flags.
enum { kLifeStateMask = 0x1E0000, kLifeStateReanimated = 0x80000 };  // guess: state 4 is reanimated

// src: PC_PDB_2019 0x141058cb0
bool CombatMagicCasterReanimate::CheckShouldEquip(const CombatController* apCombatController,
    const CombatInventoryItemMagic* apMagicItem)
{
    bool bEquip = false;
    CombatHandlePtr<Actor> spattacker(CombatHandlePtrProxy<Actor>(apCombatController->spCachedAttacker, apCombatController->hAttacker));
    if (!apCombatController->IsFleeing() && (spattacker.pPointer->uiStateFlags & kLifeStateMask) != kLifeStateReanimated
        && apCombatController->pCombatBlackboard->GetValue(DAT_145ad7b30).IsExpired()
        && CheckCost(apCombatController, apMagicItem)
        && !CheckAlreadyCast(spattacker.pPointer, apMagicItem->GetMagicItem()))
    {
        if (FindTarget(apCombatController, apMagicItem).iHandle)
            bEquip = true;
    }
    return bEquip;
}
}   // namespace f4m_141058cb0
