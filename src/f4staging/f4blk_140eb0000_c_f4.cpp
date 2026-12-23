// src/f4staging/f4blk_140eb0000_c_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "Setting.h"
#include <intrin.h>
#include <new>

// @f4 0x140ebc170
namespace f4m_140ebc170 {
class ActorValueInfo;
class TESObjectREFR : public TESForm {
public:
    struct Methods {
        void* formAndReferenceMethods[192];
        bool (*IsDead)(const TESObjectREFR*, bool);
        void* actorMethods[71];
        void (*UseSkill)(TESObjectREFR*, ActorValueInfo*, float, TESForm*);
    };
    const Methods* MethodsTable() const { return *reinterpret_cast<const Methods* const*>(this); }
    const char* GetDisplayFullName();
};
class TESObjectWEAP : public TESForm {
public:
    char weaponComponents[0x198-0x20];
    struct Data { char properties[0x137]; char eType; } WeaponData;
};
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    long refCount;
};
class BGSObjectInstance {
public:
    BGSObjectInstance(const BGSObjectInstance&);
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    ~BGSObjectInstance() {
        TBO_InstanceData* data = spInstanceData;
        if (data && !_InterlockedDecrement(&data->refCount)) delete data;
    }
};
struct HitData {
    enum FlagIndex { CriticalHit = 3, SneakAttack = 11 };
    char impactAndSource[0x58];
    BGSObjectInstance Weapon;
    char damageValues[0xb0-0x68];
    float fSneakAttackBonus;
    char damageMultipliers[0xc4-0xb4];
    unsigned uiFlags;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
};
class TESHitEvent {
public:
    TESObjectREFR* GetTarget() const;
    TESObjectREFR* GetCause() const;
    HitData hitData;
    char remainingHitDataAndHandles[0x100-sizeof(HitData)];
    bool bUsesHitData;
};
enum BSEventNotifyControl { kContinue, kStop };
template<class Event> class BSTEventSource;
template<class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*);
};
class Actor : public TESObjectREFR {
public:
    char actorState[0x490-sizeof(TESForm)];
};
class MenuOpenCloseEvent;
class MenuModeChangeEvent;
class UserEventEnabledEvent;
class OtherEventEnabledEvent;
class PlayerCharacter : public Actor, public BSTEventSink<MenuOpenCloseEvent>,
    public BSTEventSink<MenuModeChangeEvent>, public BSTEventSink<UserEventEnabledEvent>,
    public BSTEventSink<OtherEventEnabledEvent>, public BSTEventSink<TESHitEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const TESHitEvent&, BSTEventSource<TESHitEvent>*);
};
extern SettingT<GameSettingCollection> sCriticalStrike, sSuccessfulSneakAttackMain, sSuccessfulSneakAttackEnd;
extern SettingT<GameSettingCollection> fSneakAttackSkillUsageMelee, fSneakAttackSkillUsageRanged;
class ActorValue { public: char skills[0x228]; ActorValueInfo* pSNEAK; };
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
namespace SendHUDMessage { void ShowHUDMessage(const char*, const char*, bool, bool); }
extern void FUN_140ae2a40();
extern int FormatTextBuffer(char*, size_t, const char*, ...);
namespace CriticalHitEvent {
struct Event { PlayerCharacter* attacker; TESForm* weapon; bool sneak; };
}
template<class Event> class BSTEventSource { public: void Notify(const Event&); };
extern BSTEventSource<CriticalHitEvent::Event>& FUN_140ec2520();

namespace CriticalHitEvent {
inline void Send(PlayerCharacter* attacker, TESForm* weapon, bool sneak) {
    if (attacker) {
        Event event = {attacker, weapon, sneak};
        FUN_140ec2520().Notify(event);
    }
}
}

// src: PC_PDB_2019 0x140ebc170
BSEventNotifyControl PlayerCharacter::ProcessEvent(const TESHitEvent& arEvent, BSTEventSource<TESHitEvent>*) {
    TESObjectREFR* target = arEvent.GetTarget();
    if (target && this == arEvent.GetCause() && this != target &&
        (target->cFormType == 65 ? target : 0) && !target->MethodsTable()->IsDead(target, false) && arEvent.bUsesHitData) {
        if (arEvent.hitData.HasFlag(HitData::CriticalHit)) {
            char pstring[500] = "";
            const char* message = sCriticalStrike.uValue.str;
            FormatTextBuffer(pstring, sizeof(pstring), "%s %s", message, target->GetDisplayFullName());
            SendHUDMessage::ShowHUDMessage(pstring, "UISneakAttack", true, true);
            CriticalHitEvent::Send(this, arEvent.hitData.Weapon.pObject, false);
        }
        if (arEvent.hitData.HasFlag(HitData::SneakAttack)) {
            char pstring[500] = "";
            BGSObjectInstance weapon(arEvent.hitData.Weapon);
            TESObjectWEAP* pweap = static_cast<TESObjectWEAP*>(weapon.pObject);
            float usage = pweap && pweap->WeaponData.eType == 7 ? fSneakAttackSkillUsageRanged.uValue.f : fSneakAttackSkillUsageMelee.uValue.f;
            ActorValueInfo* skill = BSTSingletonImplicit<ActorValue>::QInstance().pSNEAK;
            MethodsTable()->UseSkill(this, skill, usage, pweap);
            FormatTextBuffer(pstring, sizeof(pstring), "%s %.1f%s", sSuccessfulSneakAttackMain.uValue.str,
                arEvent.hitData.fSneakAttackBonus, sSuccessfulSneakAttackEnd.uValue.str);
            SendHUDMessage::ShowHUDMessage(pstring, "UISneakAttack", true, true);
            CriticalHitEvent::Send(this, weapon.pObject, true);
        }
        FUN_140ae2a40();
    }
    return kContinue;
}
}   // namespace f4m_140ebc170

// @f4 0x140ebc3f0
#pragma push_macro("REFR_SLOT")
#pragma push_macro("REFR_SLOTS")
namespace f4m_140ebc3f0 {
enum BSEventNotifyControl { kContinue };
enum DEFAULT_OBJECT { kActionSheathe = 0x39 };
enum ACTOR_ACTION_TYPE { kMovementAction = 1 };

class ActionInput {
public:
    enum ACTIONPRIORITY { kNormal = 1 };
};

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

class TESObjectREFR;
class BGSScene {
public:
    void EvaluateOutsideActorAction(const TESObjectREFR* actor, ACTOR_ACTION_TYPE type, bool disabled);
};

class AIProcess {
public:
    bool GetIgnoringCombat() const;
    void SetIgnoringCombat(bool ignore);
};

class UserEventEnabledEvent {
public:
    enum Flag { kMovement = 1, kFighting = 0x40, kSneaking = 0x80 };
    uint32_t enabled;
    uint32_t previouslyEnabled;
    uint32_t reason;
};

template <class T> class BSTEventSource {
public:
    void Notify(const T& event);
};

template <class T> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& event, BSTEventSource<T>* source) = 0;
};

struct PickRefStateChangedEvent {
    bool refresh;
    bool force;
};

class BSTGlobalEvent {
public:
    template <class T> class EventSource {
    public:
        EventSource(void* registrar);

        char registration[0x10];
        BSTEventSource<T> source;
    };
    char header[0x10];
    char registrar;
};

typedef BSTGlobalEvent::EventSource<PickRefStateChangedEvent> PickRefEventSource;
extern "C" BSTGlobalEvent* DAT_1458cec18;
extern "C" PickRefEventSource* DAT_1458d42c0;
extern "C" char DAT_1458d42d0[];
extern "C" PlayerControls* DAT_1459da218;

class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    // The inherited virtual methods before the scene accessor.
#define REFR_SLOT(n) virtual void ReservedReferenceMethod##n()
#define REFR_SLOTS(n) REFR_SLOT(n##0); REFR_SLOT(n##1); REFR_SLOT(n##2); REFR_SLOT(n##3); REFR_SLOT(n##4); REFR_SLOT(n##5); REFR_SLOT(n##6); REFR_SLOT(n##7); REFR_SLOT(n##8); REFR_SLOT(n##9)
    REFR_SLOTS(0);
    REFR_SLOTS(1);
    REFR_SLOTS(2);
    REFR_SLOTS(3);
    REFR_SLOTS(4);
    REFR_SLOTS(5);
    REFR_SLOTS(6);
    REFR_SLOTS(7);
    REFR_SLOTS(8);
    REFR_SLOT(90);
#undef REFR_SLOTS
#undef REFR_SLOT
    virtual BGSScene* GetCurrentScene();
};

class Actor : public TESObjectREFR {
public:
    void StopSneaking();
    int GetWeaponState() const { return weaponState; }

protected:
    char referenceState[0x134 - sizeof(TESObjectREFR)];
    uint32_t stateFlag : 1;
    uint32_t weaponState : 3;
    uint32_t otherStateFlags : 28;
    char actorProcessState[0x300 - 0x138];
    AIProcess* currentProcess;
    char otherActorState[0x4a0 - 0x308];
};

class PlayerCharacter : public Actor, public BSTEventSink<UserEventEnabledEvent> {
protected:
    virtual BSEventNotifyControl ProcessEvent(const UserEventEnabledEvent& event, BSTEventSource<UserEventEnabledEvent>* source);
};

// src: PC_PDB_2019 0x140ebc3f0
BSEventNotifyControl PlayerCharacter::ProcessEvent(const UserEventEnabledEvent& event, BSTEventSource<UserEventEnabledEvent>*)
{
    if (event.reason != 2) {
        if (!(event.enabled & UserEventEnabledEvent::kSneaking))
            StopSneaking();
        if (!(event.enabled & UserEventEnabledEvent::kFighting) && (event.previouslyEnabled & UserEventEnabledEvent::kFighting) && GetWeaponState() >= 3)
            DAT_1459da218->DoAction(kActionSheathe, ActionInput::kNormal);
    }

    AIProcess* process = currentProcess;
    if (process) {
        const bool wasMoving = (event.previouslyEnabled & UserEventEnabledEvent::kMovement) != 0;
        const bool canMove = (event.enabled & UserEventEnabledEvent::kMovement) != 0;
        if (event.reason == 3 || process->GetIgnoringCombat()) {
            BGSScene* scene = GetCurrentScene();
            if (!canMove && wasMoving) {
                if (scene)
                    scene->EvaluateOutsideActorAction(this, kMovementAction, true);
                process->SetIgnoringCombat(true);
            } else if (canMove && !wasMoving) {
                if (scene)
                    scene->EvaluateOutsideActorAction(this, kMovementAction, false);
                process->SetIgnoringCombat(false);
            }
        }
    }

    PickRefStateChangedEvent refresh = {true, true};
    PickRefEventSource* source = DAT_1458d42c0;
    if (!source) {
        source = new (DAT_1458d42d0) PickRefEventSource(&DAT_1458cec18->registrar);
        DAT_1458d42c0 = source;
    }
    source->source.Notify(refresh);
    return kContinue;
}
}   // namespace f4m_140ebc3f0
#pragma pop_macro("REFR_SLOT")
#pragma pop_macro("REFR_SLOTS")
