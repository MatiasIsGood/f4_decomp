#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "Actor.h"
#include "AIProcess.h"
#include "BSFixedString.h"
#include "BSTSingletonImplicit.h"
#include <string.h>

enum DEFAULT_OBJECT : int;
class BGSAction;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
// GetHandle writes a handle to the caller's buffer and returns its address.
extern Handle* FUN_140411410(TESObjectREFR* self, Handle* out);
class BGSSynchronizedAnimationManager;
// The manager receives the address of the returned handle as its second argument.
extern bool FUN_140811870(const BGSSynchronizedAnimationManager*, const Handle*);

class TESBoundObject : public TESForm
{
};
class TESCondition
{
  public:
    bool IsTrue(TESObjectREFR*, TESObjectREFR*) const;
};
class TESIdleForm : public TESForm
{
  public:
    TESCondition Conditions;
    char idleState[0x50 - 0x21];
    BSFixedString AnimEventName;
};

template <class T> class NiPointer
{
  public:
    T* m_pObject;
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* value)
    {
        if (m_pObject != value)
        {
            T* old = m_pObject;
            if (value)
                value->IncRefCount();
            m_pObject = value;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    NiPointer& operator=(const NiPointer& rhs)
    {
        if (m_pObject != rhs.m_pObject)
        {
            T* old = m_pObject;
            if (rhs.m_pObject)
                rhs.m_pObject->IncRefCount();
            m_pObject = rhs.m_pObject;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry
{
    unsigned state;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// Both handle lookups write the target through their second argument.
extern bool FUN_14000ab60(Handle& aHandle, RefPointer& spSmartPointerOut);
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const Handle& aHandle, RefPointer& spSmartPointerOut)
{
    unsigned value = aHandle.iBits;
    if (value)
    {
        unsigned index = value & 0x1fffff;
        unsigned age = value & 0x3e00000;
        HandleEntry& entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR*>(entry.spPointer.m_pObject);
        if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
        {
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != 0;
}
struct HighProcessData
{
  public:
    char idleTimers[0x3e4];
    float fIdleTimer;
    char idleSettings[0x410 - 0x3e8];
    TESIdleForm* pIdleToPlay;
    char fileData[8];
    BSFixedString LoadingDynamicIdleFilename;
    unsigned hIdleTarget;
    char idleState[0x571 - 0x42c];
    bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
struct VATS
{
    char state[0x40];
    unsigned eMode;
};
extern BGSSynchronizedAnimationManager* DAT_1459d7608;
extern VATS* DAT_1458e2a30;
extern Actor* DAT_145aa4388;
extern unsigned DAT_1438cce04, DAT_145aa4258;
extern float DAT_14371ace8, DAT_14371acd0;

class ActionInput
{
  public:
    enum ACTIONPRIORITY
    {
        Normal = 2
    };
    struct Data
    {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

  protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data);

  public:
    virtual ~ActionInput();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class ActionOutput
{
  public:
    BSFixedString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput
{
  public:
    virtual ~BGSActionData() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, Actor* source, BGSAction* action, TESObjectREFR* target, Data data)
        : ActionInput(priority, source, action, target, data), uiFlags(0)
    {
    }
};
class TESActionData : public BGSActionData
{
  public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
    TESActionData(ACTIONPRIORITY priority, Actor* source, BGSAction* action, TESObjectREFR* target, Data data)
        : BGSActionData(priority, source, action, target, data)
    {
    }
};

class BGSDefaultObjectManager : public TESForm
{
  public:
    BGSAction* objects[394];
};

// These actor queries take the actor as their only argument.
extern bool FUN_140d89d90(Actor const* self); // IsKnockedOut
extern bool FUN_140d89db0(Actor const* self); // IsKnockedDown

namespace BGSAnimationSystemUtils
{
bool RunActionOnActorGetFile(class Actor& arActor, class TESActionData& arActionData,
                             class BSFixedString& arDynamicAnimationFilename,
                             bool abAllowActiveButReleasedRoots);
}
// The actor's first three bases locate the state without a nullable base conversion.
// Slot 36 supplies the unsigned state tested below.
struct ActorStateMethods
{
    void* preceding[36];
    unsigned (*GetSitSleepState)(ActorState*);
};
struct ActorStateDispatch
{
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState state;
};

static inline bool IsAnimationBlocked(const Actor& actor)
{
    unsigned flags;
    memcpy(&flags, actor.m_uFlags, sizeof flags);
    return (flags >> 31) & 1;
}
__forceinline bool CanPlayIdle(AIProcess* process, Actor& actor, TESIdleForm* idle)
{
    if (!process->pHigh || (&actor == DAT_145aa4388 && DAT_1458e2a30->eMode == 1))
        return false;
    BGSSynchronizedAnimationManager* manager = DAT_1459d7608;
    Handle actorHandle;
    if (FUN_140811870(manager, FUN_140411410(&actor, &actorHandle)))
        return false;
    ActorState& state = reinterpret_cast<ActorStateDispatch&>(actor).state;
    ActorStateMethods* methods = *reinterpret_cast<ActorStateMethods**>(&state);
    switch (methods->GetSitSleepState(&state))
    {
    case 0:
    case 3:
    case 7:
        break;
    default:
        return false;
    }
    return (actor.nLifeState != 6 || idle) && !IsAnimationBlocked(actor) && !FUN_140d89d90(&actor) &&
           !FUN_140d89db0(&actor);
}

// The process arrives first. Its shared layout has no member declaration for this call.
// src: PC_PDB_2019 0x140e35510
bool SetupSpecialIdle(AIProcess* process, Actor& arActor, DEFAULT_OBJECT aeDefaultAction, TESIdleForm* apIdle,
                      bool abTestConditions, TESObjectREFR* apTargetOverride)
{
    bool result = false;
    if (CanPlayIdle(process, arActor, apIdle))
    {
        Handle invalid;
        invalid.iBits = DAT_1438cce04;
        RefPointer sptarget;
        FUN_14000ac90(invalid, sptarget);
        TESObjectREFR* target = apTargetOverride;
        TESObjectREFR* actionTarget = apTargetOverride;
        if (!apTargetOverride)
        {
            {
                RefPointer resolved;
                FUN_14000ab60(process->hTarget, resolved);
                sptarget = resolved;
            }
            target = sptarget.m_pObject;
            actionTarget = process->pItemBeingUsed ? process->pItemBeingUsed->IsReference() : target;
        }
        if (apIdle)
        {
            if (abTestConditions && &apIdle->Conditions && !apIdle->Conditions.IsTrue(&arActor, target))
                return false;
        }
        if (apIdle || process->pHigh->bPickNewIdle)
        {
            BGSDefaultObjectManager& defaults = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
            TESActionData actionData(ActionInput::Normal, &arActor, defaults.objects[aeDefaultAction],
                                     actionTarget, 0.0f);
            if (apIdle)
            {
                actionData.AnimEvent = apIdle->AnimEventName;
                actionData.pAnimObjIdle = apIdle;
            }
            const bool played = BGSAnimationSystemUtils::RunActionOnActorGetFile(
                arActor, actionData, process->pHigh->LoadingDynamicIdleFilename, false);
            if (played && (actionData.pSequence || actionData.pAnimObjIdle))
            {
                HighProcessData* high = process->pHigh;
                if (apIdle)
                    process->pHigh->bSkipVoiceEndIdleStop = true;
                else
                    high->bSkipVoiceEndIdleStop = false;
                process->pHigh->bPickNewIdle = false;
                float timer = DAT_145aa4258 ? DAT_14371ace8 : DAT_14371acd0;
                if (process->pHigh)
                    process->pHigh->fIdleTimer = timer;
                process->pHigh->pIdleToPlay = 0;
                process->pHigh->hIdleTarget = DAT_1438cce04;
            }
            else
            {
                process->pHigh->bPickNewIdle = true;
            }
            result = played;
        }
    }
    return result;
}
