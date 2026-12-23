// src/f4staging/f4blk_140e00000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x140e003b0
namespace f4m_140e003b0 {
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

struct BSIntrusiveRefCounted
{
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pPtr;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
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

class TESBoundObject : public TESForm {};
class TESObjectWEAP : public TESBoundObject {};

class BGSObjectInstance
{
public:
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);

    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData> spInstanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
};

class BGSEquipIndex
{
public:
    unsigned int uiIndex;
};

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

    uint32_t uiHandle;   // name is a guess
};

template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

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
    BSSpinLock mLock;
    BSTArray<BSTEventSink<Event>*> pSinksA;
    BSTArray<BSTEventSink<Event>*> pPendingRegistersA;
    BSTArray<BSTEventSink<Event>*> pPendingUnregistersA;
    bool cNotifying;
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
class LOADED_REF_DATA;
class BGSInventoryList;
class ExtraDataList;

struct OBJ_REFR
{
    uint64_t uiUnknown00;  // meaning unknown
    uint64_t uiUnknown08;  // meaning unknown
    uint64_t uiUnknown10;  // meaning unknown
    uint64_t uiUnknown18;  // meaning unknown
    uint64_t uiUnknown20;  // meaning unknown
    uint64_t uiUnknown28;  // meaning unknown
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

    unsigned int uiUnknown08;  // meaning unknown
    unsigned int uiUnknown0C;  // meaning unknown
};

class IPostAnimationChannelUpdateFunctor
{
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
};

class BSMovementDataChangedEvent;
class BSTransformDeltaEvent;
class BSSubGraphActivationUpdate;
class bhkCharacterMoveFinishEvent;
class bhkNonSupportContactEvent;
class bhkCharacterStateChangeEvent;
class MovementMessageUpdateRequestImmediate;
namespace PerkValueEvents { class PerkValueChangedEvent; class PerkEntryUpdatedEvent; }
class ActorCPMEvent;
class BGSLocation;
class AIProcess;
class ActorMover;
class BGSKeyword;
class MovementControllerNPC;
class TESPackage;
class CombatController;
class TESFaction;
class BGSDialogueBranch;
class SpellItem;

template <class T, class Owner>
class NiTFlags
{
public:
    T Flags;  // guess
};

class Actor : public TESObjectREFR,
              public MagicTarget,
              public ActorState,
              public BSTEventSink<BSMovementDataChangedEvent>,
              public BSTEventSink<BSTransformDeltaEvent>,
              public BSTEventSink<BSSubGraphActivationUpdate>,
              public BSTEventSink<bhkCharacterMoveFinishEvent>,
              public BSTEventSink<bhkNonSupportContactEvent>,
              public BSTEventSink<bhkCharacterStateChangeEvent>,
              public IPostAnimationChannelUpdateFunctor,
              public BSTEventSource<MovementMessageUpdateRequestImmediate>,
              public BSTEventSource<PerkValueEvents::PerkValueChangedEvent>,
              public BSTEventSource<PerkValueEvents::PerkEntryUpdatedEvent>,
              public BSTEventSource<ActorCPMEvent>
{
public:
    virtual void WeaponSwingCallBack(BGSEquipIndex aEquipIndex);

    template <class T, int FormType>
    BGSObjectInstanceT<T> GetCurrentItem(BGSEquipIndex aEquipIndex) const;
    void ApplySpell(SpellItem* apSpell, Actor* apCaster, TESBoundObject* apSource);

    NiTFlags<unsigned int, Actor> m_uFlags;  // +2D0
    float fUpdateTargetTimer;                // +2D4
    NiPoint3 EditorLocCoord;                 // +2D8
    NiPoint3 EditorLocRot;                   // +2E4
    TESForm* pEditorLocForm;                 // +2F0
    BGSLocation* pEditorLocation;            // +2F8
    AIProcess* pCurrentProcess;              // +300
    ActorMover* pActorMover;                 // +308
    BGSKeyword* pSpeakingAnimArchType;       // +310
    BSTSmartPointer<MovementControllerNPC> spMovementController;  // +318
    TESPackage* pInitialPackage;             // +320
    CombatController* pCombatController;     // +328
    TESFaction* pVendorFaction;              // +330
    // +338 AVStorage (56 bytes, ActorValueStorage)
    uint64_t uiUnknown338;  // meaning unknown
    uint64_t uiUnknown340;  // meaning unknown
    uint64_t uiUnknown348;  // meaning unknown
    uint64_t uiUnknown350;  // meaning unknown
    uint64_t uiUnknown358;  // meaning unknown
    uint64_t uiUnknown360;  // meaning unknown
    uint64_t uiUnknown368;  // meaning unknown
    BGSDialogueBranch* pExclusiveBranch;     // +370
    uint32_t eCriticalStage;                 // +378 ACTOR_CRITICAL_STAGE, simplified to its 4 bytes
    BSPointerHandle<TESObjectREFR> hDialogueItemTarget;  // +37C
    BSPointerHandle<Actor> hCurrentCombatTarget;         // +380
};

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
                aspObject = 0;
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT
    {
        kApplyWeaponSwingSpell = 0x43   // name is a guess
    };

    static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor* apPerkOwner, ...);
};

// src: PC_PDB_2019 0x140e003b0
void Actor::WeaponSwingCallBack(BGSEquipIndex aEquipIndex)
{
    NiPointer<Actor> sptarget;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(BSPointerHandle<Actor>(hCurrentCombatTarget), sptarget);
    if (sptarget)
    {
        BGSObjectInstanceT<TESObjectWEAP> instance = GetCurrentItem<TESObjectWEAP, 43>(aEquipIndex);
        SpellItem* pspell = 0;
        BGSObjectInstance attacker(this, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kApplyWeaponSwingSpell, sptarget, &attacker, &instance, &pspell);
        if (pspell)
            sptarget->ApplySpell(pspell, this, static_cast<TESBoundObject*>(instance.pObject));
    }
}
}   // namespace f4m_140e003b0

// @f4 0x140e00590
namespace f4m_140e00590 {
class TESForm {
public:
    virtual ~TESForm();

private:
    char formFields[0x18];
};

class TESObjectREFR : public TESForm {};
class BGSAction : public TESForm {};
class TESIdleForm;
class BGSAttackData;
class Actor;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCount> class BSTSmartPointer {
    T* object;
};

namespace BSStringPool {
struct Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();

private:
    BSStringPool::Entry* entry;
};

class ActionInput {
public:
    enum ACTIONPRIORITY { kTry = 2 };
    struct Data {
        explicit Data(float value = 0.0f) : value(value) {}
        union {
            float value;
            uint32_t bits;
        };
    };

protected:
    ActionInput(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data);

public:
    virtual ~ActionInput();

private:
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> ref;
    BSTSmartPointer<TESObjectREFR, BSTSmartPointerIntrusiveRefCount> targetRef;
    BGSAction* action;
    ACTIONPRIORITY priority;
    Data data;
};

class ActionOutput {
public:
    ActionOutput() : sequenceType(kNoSequence), idleSequence(nullptr), selectedIdle(nullptr), sequenceIndex(0) {}

private:
    BSFixedString animEvent;
    BSFixedString targetAnimEvent;
    enum SequenceType { kNoSequence };
    SequenceType sequenceType;
    TESIdleForm* idleSequence;
    TESIdleForm* selectedIdle;
    uint32_t sequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
protected:
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, subject, action, target, data), flags(0) {}

public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();

private:
    uint32_t flags;
};

class TESActionData : public BGSActionData {
public:
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* subject, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, subject, action, target, data) {}
    virtual bool DoIt();
};

static_assert(sizeof(TESActionData) == 0x60, "TESActionData layout");

enum DEFAULT_OBJECT { kActionBlockAnticipate = 0x41, kTotalDefaultObjects = 0x18a };

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class BGSDefaultObjectManager : public BSTSingletonImplicit<BGSDefaultObjectManager> {
public:
    char formFields[0x20];
    TESForm* objects[kTotalDefaultObjects];
};

class CombatUtilities {
public:
    static bool IsTargetWithinStrikeAngle(Actor* actor, TESObjectREFR* target, BGSAttackData* attackData, float angleMultiplier,
                                          float* angle, bool checkHeading);
};

extern "C" const float DAT_142c48d60;

class Actor : public TESObjectREFR {
public:
    bool GetBlocking() const;
    void AnticipateHit(Actor* attacker);
};

// src: PC_PDB_2019 0x140e00590
void Actor::AnticipateHit(Actor* attacker)
{
    if (attacker && GetBlocking() &&
        CombatUtilities::IsTargetWithinStrikeAngle(this, attacker, nullptr, DAT_142c48d60, nullptr, false)) {
        const BGSDefaultObjectManager& defaults = BGSDefaultObjectManager::QInstance();
        const TESActionData::Data data;
        BGSAction* action = static_cast<BGSAction*>(defaults.objects[kActionBlockAnticipate]);
        TESActionData actionData(TESActionData::kTry, this, action, nullptr, data);
        actionData.DoIt();
    }
}
}   // namespace f4m_140e00590
