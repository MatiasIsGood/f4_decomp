// src/f4staging/f4blk_141050000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x1410561c0
namespace f4m_1410561c0 {
class HandleManager;
class ActorValueInfo;
class EffectSetting;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
// Q14: this stand-in has no destructor; the reference it holds is dropped by BSScopedHandleRef below. With the
// release in this destructor the proxy is the only holder and the function is 12 bytes shorter.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: reasoned name (owns one reference to an object looked up by handle and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    // Takes over the reference the pointer already holds.
    explicit BSScopedHandleRef(T* apObject) { this->m_pObject = apObject; }
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtr
{
public:
    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(const CombatHandlePtr<T>& arPtr)
    {
        if (arPtr.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arPtr.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arPtr.pObject;
        }
    }

    // src: reasoned name (the object the proxy stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: reasoned name (the current time of the AI clock)
extern float DAT_145ac7a08;
// src: reasoned name (how long a restore spell is cast before it may be stopped)
extern float DAT_143721d28;

// src: PC_PDB_2019 (AITimeStamp)
// src: reasoned layout (the time it was taken at 0)
class AITimeStamp
{
public:
    // src: reasoned name (the time passed since the stamp was taken)
    float GetElapsedTime() const { return DAT_145ac7a08 - fTime; }

    float fTime;                        // 00
};

// src: PC_PDB_2019 (AITimer)
// src: reasoned layout (the time it was started at 0, how long it runs at 4)
class AITimer
{
public:
    // src: reasoned name (true once the timer has run its time)
    bool IsExpired() const { return DAT_145ac7a08 - fStart >= fTarget; }

    float fStart;                       // 00
    float fTarget;                      // 04
};

// src: PC_PDB_2019 (CombatBlackboardKey<AITimer>)
template <class T>
class CombatBlackboardKey;

// src: reasoned name (the blackboard timer a restore cast waits for)
extern CombatBlackboardKey<AITimer> DAT_145ad7af0;

// src: PC_PDB_2019 (CombatBlackboard)
class CombatBlackboard
{
public:
    // src: PC_PDB_2019 0x1409baf30
    template <class T>
    T GetValue(const CombatBlackboardKey<T>& arKey) const;
};

// src: PC_PDB_2019 (CombatController)
// src: PC_PDB_2019 (the blackboard at 58)
class CombatController
{
public:
    uint64_t unk00;                     // 00
    uint64_t unk08;                     // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    CombatBlackboard* pCombatBlackboard;    // 58
};

// src: modding-community layout (EffectItem: its effect at 10)
class EffectItem
{
public:
    float fMagnitude;                   // 00
    uint32_t uiArea;                    // 04
    uint32_t uiDuration;                // 08
    uint32_t unk0c;                     // 0c
    EffectSetting* pEffectSetting;      // 10
};

// src: PC_PDB_2019 (CombatInventoryItemMagic)
class CombatInventoryItemMagic
{
public:
    uint64_t unk00;                     // 00
    uint64_t unk08;                     // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    EffectItem* pEffect;                // 38
    float fDuration;                    // 40
    float fMagnitude;                   // 44
};

// src: PC_PDB_2019 (CombatMagicCaster; 0x20 bytes)
class CombatMagicCaster
{
public:
    virtual ~CombatMagicCaster();                                       // 00
    virtual void Unk01();                                               // 08
    virtual void Unk02();                                               // 10
    virtual void Unk03();                                               // 18
    virtual void Unk04();                                               // 20
    virtual void Unk05();                                               // 28
    virtual void Unk06();                                               // 30
    virtual bool CheckStopCast(const CombatController* apCombatController);    // 38
    virtual void Unk08();                                               // 40
    virtual void Unk09();                                               // 48
    // src: reasoned name (the actor the caster aims its spell at)
    virtual CombatHandlePtr<Actor> GetTarget(const CombatController* apCombatController);  // 50

    long m_uiRefCount;                                          // 08
    NiPointer<CombatInventoryItemMagic> spMagicItem;            // 10
    void* pMagic;                                               // 18
};

// src: PC_PDB_2019 (CombatMagicCasterRestore; 0x30 bytes)
class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    virtual bool CheckStopCast(const CombatController* apCombatController);

protected:
    // src: PC_PDB_2019 0x141056720
    void CheckTotalMagnitude(const CombatController* apCombatController, float afMagnitude);

public:
    // src: PC_PDB_2019 0x1410563d0
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
        const EffectSetting& arEffect, const ActorValueInfo* apActorValue, bool abCheckStop);

    AITimeStamp fCastStartTimeStamp;    // 20
    float fTotalMagnitude;              // 24
    const ActorValueInfo* pActorValue;  // 28
};

// src: PC_PDB_2019 0x1410561c0
bool CombatMagicCasterRestore::CheckStopCast(const CombatController* apCombatController)
{
    // Add what was restored since the cast began.
    float fElapsed = fCastStartTimeStamp.GetElapsedTime();
    CheckTotalMagnitude(apCombatController, fElapsed * spMagicItem.m_pObject->fMagnitude);
    // After the minimum cast time, keep casting while the blackboard timer runs.
    if (fElapsed > DAT_143721d28) {
        if (!apCombatController->pCombatBlackboard->GetValue(DAT_145ad7af0).IsExpired())
            return true;
    }
    // Stop once the target no longer needs restoring.
    CombatHandlePtrProxy<Actor> target(GetTarget(apCombatController));
    BSScopedHandleRef<Actor> sptarget(target.spObject.m_pObject);
    // Q14: the effect is taken into a reference first; written inside the call, its loads go through r8 after the
    // controller is moved to rcx.
    const EffectSetting& rEffect = *spMagicItem.m_pObject->pEffect->pEffectSetting;
    return !CheckRestoreTarget(apCombatController, target.GetPointer(), rEffect, pActorValue, true);
}
}   // namespace f4m_1410561c0

// @f4 0x1410563d0
namespace f4m_1410563d0 {
class HandleManager;
class ActorValueInfo;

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

    void* SourceFiles;                // +08 real type TESFileContainer
    unsigned int iFormFlags;          // +10
    unsigned int iFormID;             // +14
    unsigned short sInGameFormFlags;  // +18
    unsigned char cFormType;          // +1A
};

struct __declspec(align(16)) NiPoint3A : public NiPoint3
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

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
    BSTArray<BSTEventSink<Event>*> pSinksA;                // +08
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;     // +20
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;   // +38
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
public:
    bool IsCrippled() const;
    float GetActorValuePercentage(const ActorValueInfo& arActorValue) const;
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
    BSTArray<class CombatAimController*> AimControllerArray;
    class CombatAimController* pActiveAimController;
    class CombatAimController* pCurrentAimController;
    BSTArray<class CombatViewController*> ViewControllerArray;
    class CombatViewController* pActiveViewController;
    BSTArray<NiPointer<class CombatArea> > CombatAreaArray;
    class CombatArea* pActiveCombatArea;
    BSTArray<class CombatTargetSelector*> TargetSelectorArray;
    NiPointer<class CombatTargetSelector> spDefaultTargetSelector;
    class CombatTargetSelector* pActiveTargetSelector;
    BSTArray<NiPointer<class CombatObject> > CombatObjectArray;
    BSTHashMap<BSFixedString, const CombatBehaviorTree*> BehaviorTreeMap;  // real: ..., BSTDefaultScatterTable>
    unsigned int uiCacheCount;
    NiPointer<Actor> spCachedAttacker;
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// Partial layout: one ActorValueInfo* per named actor value, up to HEALTH.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pABSORB_CHANCE;             // +00
    ActorValueInfo* pACTION_POINTS;             // +08
    ActorValueInfo* pAGGRESSION;                // +10
    ActorValueInfo* pAGILITY;                   // +18
    ActorValueInfo* pAIM_STABILITY;             // +20
    ActorValueInfo* pALCHEMY;                   // +28
    ActorValueInfo* pANIMATION_MULT;            // +30
    ActorValueInfo* pARMOR_PERKS;               // +38
    ActorValueInfo* pASSISTANCE;                // +40
    ActorValueInfo* pATTACK_DAMAGE_MULT;        // +48
    ActorValueInfo* pBLINDNESS;                 // +50
    ActorValueInfo* pBLOCK;                     // +58
    ActorValueInfo* pBLOODY_MESS;               // +60
    ActorValueInfo* pBOW_SPEED_BONUS;           // +68
    ActorValueInfo* pBOW_STAGGER_BONUS;         // +70
    ActorValueInfo* pBRAIN_CONDITION;           // +78
    ActorValueInfo* pCARRY_WEIGHT;              // +80
    ActorValueInfo* pCHARISMA;                  // +88
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;  // +90
    ActorValueInfo* pCONFIDENCE;                // +98
    ActorValueInfo* pCRITICAL_CHANCE;           // +A0
    ActorValueInfo* pDAMAGE_RESISTANCE;         // +A8
    ActorValueInfo* pDEAFNESS;                  // +B0
    ActorValueInfo* pENCHANTING;                // +B8
    ActorValueInfo* pENDURANCE;                 // +C0
    ActorValueInfo* pENDURANCE_CONDITION;       // +C8
    ActorValueInfo* pEXPERIENCE;                // +D0
    ActorValueInfo* pHEALTH;                    // +D8
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSMenuDisplayObject : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown
};

class BGSKeywordForm : public BaseFormComponent
{
public:
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
};

class EffectSetting : public TESForm, public TESFullName, public BGSMenuDisplayObject, public BGSKeywordForm
{
public:
    enum Archetype { kStimpak = 0x1F };  // name guessed from the editor archetype list (31 = Stimpak)

    // Only the member this function reads; the other members of the real struct are not declared.
    struct EffectSettingData
    {
        uint64_t uiUnknown00;  // meaning unknown
        uint64_t uiUnknown08;  // meaning unknown
        uint64_t uiUnknown10;  // meaning unknown
        uint64_t uiUnknown18;  // meaning unknown
        uint64_t uiUnknown20;  // meaning unknown
        uint64_t uiUnknown28;  // meaning unknown
        uint64_t uiUnknown30;  // meaning unknown
        uint64_t uiUnknown38;  // meaning unknown
        uint64_t uiUnknown40;  // meaning unknown
        uint64_t uiUnknown48;  // meaning unknown
        uint64_t uiUnknown50;  // meaning unknown
        uint64_t uiUnknown58;  // meaning unknown
        Archetype eArchetype;  // +60 guess
    };

    void* pFilterValidationFunction;  // +60
    void* pFilterValidationItem;      // +68
    EffectSettingData data;           // +70
};

class CombatAIFormulas
{
public:
    static float CalcRestorePercentage(Actor* apActor, const ActorValueInfo* apActorValue);
};

class CombatMagicCaster : public NiRefObject
{
};

class CombatMagicCasterRestore : public CombatMagicCaster
{
public:
    static bool CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
                                   const EffectSetting& arMagicEffect, const ActorValueInfo* apActorValue, bool abStop);
};

// Life state in bits 17-20 of the actor state flags.
enum { kLifeStateMask = 0x1E0000, kLifeStateBleedout = 0x100000 };  // guess: state 8 is bleedout

extern SettingT<GameSettingCollection> fCombatRestoreStopCastThreshold;

// src: PC_PDB_2019 0x1410563d0
bool CombatMagicCasterRestore::CheckRestoreTarget(const CombatController* apCombatController, Actor* apTarget,
                                                  const EffectSetting& arMagicEffect, const ActorValueInfo* apActorValue,
                                                  bool abStop)
{
    bool bResult = false;
    if (apTarget)
    {
        if ((ActorValue::QInstance().pHEALTH == apActorValue && (apTarget->uiStateFlags & kLifeStateMask) == kLifeStateBleedout) ||
            (arMagicEffect.data.eArchetype == EffectSetting::kStimpak && apTarget->IsCrippled()))
        {
            bResult = true;
        }
        else if (apActorValue)
        {
            CombatHandlePtr<Actor> spattacker(apCombatController->GetAttacker());
            float fCurrent = apTarget->GetActorValuePercentage(*apActorValue);
            float fRestore = CombatAIFormulas::CalcRestorePercentage(spattacker.pPointer, apActorValue);
            bResult = (abStop ? fCombatRestoreStopCastThreshold.uValue.f : 0.0f) + fRestore > fCurrent;
        }
    }
    return bResult;
}
}   // namespace f4m_1410563d0

// @f4 0x141056720
namespace f4m_141056720 {
class HandleManager;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};

template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}

  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) throw() { this->value = bits; }
  BSPointerHandle(const BSPointerHandle &h) throw() { this->value = h.value; }
  const unsigned *Raw() const { return &this->value; }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class ActorValueInfo;
class ActorValueOwner {
public:
  virtual ~ActorValueOwner() throw();
  virtual float GetActorValue(const ActorValueInfo *) const;
  virtual float GetPermanentActorValue(const ActorValueInfo *) const;
  virtual float GetBaseActorValue(const ActorValueInfo *) const;
  float GetBaseActorValueNoThrow(const ActorValueInfo *apInfo) const throw() {
    return GetBaseActorValue(apInfo);
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0x58 - 0x30];
  ActorValueOwner avOwner;   // 58
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0x60];
  unsigned : 17;
  unsigned lifeState : 4;    // 130
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;

struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, ActorHandle h) throw()
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ~ActorRef() throw() {}
  explicit ActorRef(const ActorSource &source) throw() {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};


extern float DAT_145ac7a08;
class AITimer {
public:
  float fStartTime, fTargetTime;
  void Start(float t) throw() {
    fStartTime = DAT_145ac7a08;
    fTargetTime = t;
  }
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T>
  void Set(const CombatBlackboardKey<T> &arKey, const T &arData) throw();
};
extern const CombatBlackboardKey<AITimer> DAT_145ad7af0;

class ActorValue {
public:
  char pad00[0xd8];
  ActorValueInfo *health;   // d8
};
template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

class CombatController {
public:
  char state[0x58];
  CombatBlackboard *pBlackboard;   // 58
  char state2[0x8];
  unsigned hAttacker, hTarget;     // 68
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;   // 178
  ActorSource Attacker() const throw() {
    return ActorSource(spCachedAttacker, ActorHandle(hAttacker));
  }
};
class CombatAIFormulas {
public:
  static float CalcRestorePercentage(Actor *apActor, const ActorValueInfo *apActorValue) throw();
  static float CalcRestoreRestrictTime(const ActorValueInfo *apActorValue) throw();
};
extern float DAT_143722010;

class CombatMagicCaster {
public:
  virtual ~CombatMagicCaster();
  virtual void CasterMethod1();
  virtual void CasterMethod2();
  virtual void CasterMethod3();
  virtual void CasterMethod4();
  virtual void CasterMethod5();
  virtual void CasterMethod6();
  virtual void CasterMethod7();
  virtual void CasterMethod8();
  virtual void CasterMethod9();
  virtual ActorSource GetTarget(const CombatController *apCombatController) const;
  ActorSource GetTargetNoThrow(const CombatController *apCombatController) const throw() {
    return GetTarget(apCombatController);
  }
  char caster[0x18];
};
class CombatMagicCasterRestore : public CombatMagicCaster {
protected:
  void CheckTotalMagnitude(const CombatController *apCombatController, float afAdditionalMagnitude);

  float fCastStartTimeStamp;           // 20
  float fTotalMagnitude;               // 24
  const ActorValueInfo *pActorValue;   // 28
};

// src: PC_PDB_2019 0x141056720
void CombatMagicCasterRestore::CheckTotalMagnitude(const CombatController *apCombatController,
                                                   float afAdditionalMagnitude) {
  ActorRef spattacker(apCombatController->Attacker());
  ActorRef sptarget(GetTarget(apCombatController));
  Actor *pTarget = sptarget.actor;
  if (pTarget) {
    ActorValue &rActorValue = BSTSingletonImplicit<ActorValue>::QInstance();
    if (rActorValue.health != pActorValue || pTarget->lifeState != 8) {
      float fPercent = CombatAIFormulas::CalcRestorePercentage(spattacker.actor, pActorValue) + DAT_143722010;
      float fMaxMagnitude = pActorValue ? pTarget->avOwner.GetBaseActorValueNoThrow(pActorValue) * fPercent : 0.0f;
      if (afAdditionalMagnitude + fTotalMagnitude > fMaxMagnitude) {
        AITimer restrictTimer;
        restrictTimer.Start(CombatAIFormulas::CalcRestoreRestrictTime(pActorValue));
        apCombatController->pBlackboard->Set(DAT_145ad7af0, restrictTimer);
        fTotalMagnitude = 0.0f;
      }
    }
  }
}
}   // namespace f4m_141056720
