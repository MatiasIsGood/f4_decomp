// src/f4staging/f4blk_140ad0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <new>
#include <type_traits>

// @f4 0x140ad91e0
namespace f4m_140ad91e0 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_140ad7970(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool FUN_140ad91e0(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        FUN_140ad7970(object);
    }
    return changed;
}
}   // namespace f4m_140ad91e0

// @f4 0x140ad9290
namespace f4m_140ad9290 {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void FUN_1400244d0(BSSpinLock* lock, uint32_t flags);
void FUN_140ad7a40(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        FUN_1400244d0(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool FUN_140ad9290(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        FUN_140ad7a40(object);
    }
    return changed;
}
}   // namespace f4m_140ad9290

// @f4 0x140ad9b30
#pragma push_macro("DEFER")
namespace f4m_140ad9b30 {
class HUDTargetHealthModel;
class HUDEnemyHealthDisplayEvent;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

private:
    const char* text;
};

struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    float healthPercent;
    float actualHealthPercent;
    bool hostile;
    bool legendary;
    bool highLevel;
};

template <class Event>
class BSTValueEventSource {
public:
    bool SetValueIfDifferent(const HUDEnemyHealthDisplayData&);
    void ClearValueIfHasValue();

private:
    void* sinkVtable;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedExchangeAdd(&referenceCount, -1) - 1 & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long referenceCount;
};

class TESObjectREFR {
public:
    unsigned char form[0x20];
    BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {};

namespace ActorUtils {
bool IsLegendaryNPC(const TESObjectREFR&);
}

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (pointer) {
            pointer->handleRef.DecRefCount();
        }
    }

    T* pointer;
};

struct EventSmartPointer;
extern EventSmartPointer* FUN_14023d4b0(EventSmartPointer*, unsigned int);

struct EventSmartPointer {
    ~EventSmartPointer() { FUN_14023d4b0(this, 0); }
    TESObjectREFR* pointer;
};

template <class T>
class DeferredValue {
public:
    DeferredValue() : present(false) {}
    ~DeferredValue() { Clear(); }

    T& Get() { return *reinterpret_cast<T*>(&storage); }

    void Set(const T& value)
    {
        if (present) {
            Get() = value;
        } else {
            new (&storage) T(value);
            present = true;
        }
    }

    void Clear()
    {
        if (present) {
            Get().~T();
            present = false;
        }
    }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool present;
};

template <class T, class Evaluate>
struct Deferred {
    typedef Evaluate Capture;

    explicit Deferred(const Evaluate& function) : evaluate(function) {}

    template <class A, class B>
    Deferred(const A& a, const B& b) : evaluate(a, b) {}

    DeferredValue<T> value;
    Evaluate evaluate;

    const T& Get()
    {
        if (!value.present) {
            value.Set(evaluate());
        }
        return value.Get();
    }
};

template <class T, class Evaluate>
struct OneShotQuery {
    typedef Evaluate Capture;
    explicit OneShotQuery(const Evaluate& function) : evaluated(false), evaluate(function) {}

    T result;
    bool evaluated;
    Evaluate evaluate;
};

typedef OneShotQuery<bool, struct ClearOldTargetCapture> OldTargetQuery;

struct RefHandle {
    uint32_t id;
};

template <class T>
struct EventData {
    DeferredValue<T> data;
    bool changed;
};

struct ModelCapture {
    HUDTargetHealthModel* model;
};

typedef Deferred<EventData<RefHandle>, ModelCapture> RefEvent;
typedef Deferred<EventData<float>, ModelCapture> HealthEvent;
typedef Deferred<bool, ModelCapture> ModelTest;

struct RefEventCapture { RefEvent* event; };
typedef Deferred<bool, RefEventCapture> RefEventTest;
typedef Deferred<RefHandle, RefEventCapture> EventHandle;

struct VATSReleasedCapture {
    HUDTargetHealthModel* model;
    RefEvent* vatsEvent;
};
typedef Deferred<bool, VATSReleasedCapture> VATSReleasedTest;

struct AutoAimClearedCapture {
    HUDTargetHealthModel* model;
    RefEventTest* autoAimChanged;
    RefEventTest* autoAimHasHandle;
};
typedef Deferred<bool, AutoAimClearedCapture> AutoAimClearedTest;

struct ClearOldTargetCapture {
    HUDTargetHealthModel* model;
    ModelTest* graceExpired;
    VATSReleasedTest* vatsReleased;
    bool operator()() const;
};

struct EventHandleCapture { EventHandle* handle; };
typedef Deferred<EventSmartPointer, EventHandleCapture> EventRef;
typedef Deferred<NiPointer<TESObjectREFR>, EventHandleCapture> ActivationRef;

struct EventRefCapture {
    RefEvent* event;
    EventRef* ref;
};
typedef Deferred<bool, EventRefCapture> EventRefTest;

struct PickRefCapture { ActivationRef* ref; };
typedef Deferred<Actor*, PickRefCapture> PickActor;

struct PickActorCapture { PickActor* actor; };
typedef Deferred<bool, PickActorCapture> PickActorTest;

struct CommandedActorCapture {};
typedef Deferred<Actor*, CommandedActorCapture> CommandedActor;

struct PickMatchesCommandCapture {
    PickActor* actor;
    CommandedActor* commandedActor;
};
typedef Deferred<bool, PickMatchesCommandCapture> PickMatchesCommandTest;

struct PickCommandAvailabilityCapture {
    PickMatchesCommandTest* matchesCommand;
    PickActorTest* actorIsCommandable;
    PickActorTest* actorCanDoFavor;
};
typedef Deferred<bool, PickCommandAvailabilityCapture> PickCommandAvailabilityTest;

struct PickCommandTargetCapture {
    PickCommandAvailabilityTest* commandAvailable;
    PickActorTest* actorIsOrderTarget;
};
typedef Deferred<bool, PickCommandTargetCapture> PickCommandTargetTest;

struct ActivationPickCapture {
    RefEvent* event;
    ActivationRef* ref;
    PickCommandTargetTest* commandTarget;
};
typedef Deferred<bool, ActivationPickCapture> ActivationPickTest;

enum TargetSource {
    kVATS,
    kAutoAim,
    kActivationPick,
    kNoTarget
};

struct CandidateSourceCapture {
    EventRefTest* validVATS;
    EventRefTest* validAutoAim;
    ActivationPickTest* validActivationPick;
    EventRef* autoAimRef;
    ActivationRef* activationRef;
    TargetSource operator()() const;
};

struct CandidateSourceEvaluator {
    const CandidateSourceCapture* source;
    TargetSource operator()() const { return (*source)(); }
};
typedef Deferred<TargetSource, CandidateSourceEvaluator> CandidateSource;

struct PreferCandidateCapture {
    CandidateSource* candidate;
    HUDTargetHealthModel* model;
    bool operator()() const;
};
typedef Deferred<bool, PreferCandidateCapture> PreferCandidateTest;

struct CandidateHandleCapture {
    CandidateSource* source;
    EventHandle* vats;
    EventHandle* autoAim;
    EventHandle* activation;
};

struct ReplaceTargetCapture {
    PreferCandidateTest* preferCandidate;
    HUDTargetHealthModel* model;
    CandidateHandleCapture* handle;
    bool operator()() const;
};
typedef Deferred<bool, ReplaceTargetCapture> ReplaceTargetTest;

typedef Deferred<NiPointer<TESObjectREFR>, ModelCapture> SelectedRef;
struct SelectedRefCapture {
    SelectedRef* ref;
    Actor* operator()() const;
};
typedef Deferred<Actor*, SelectedRefCapture> SelectedActor;

struct SelectedActorCapture { SelectedActor* actor; };
typedef Deferred<bool, SelectedActorCapture> SelectedActorTest;
typedef Deferred<BSFixedString, SelectedActorCapture> SelectedName;

struct SelectedAngleCapture {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
};
typedef Deferred<int, SelectedAngleCapture> SelectedAngle;
struct AngleCapture { SelectedAngle* angle; };
typedef Deferred<bool, AngleCapture> AngleTest;

struct CrosshairCapture {};
typedef Deferred<RefHandle, CrosshairCapture> CrosshairHandle;
class NiAVObject;
typedef Deferred<NiAVObject*, SelectedActorCapture> SelectedNode;

struct SelectedNodeTestCapture {
    CrosshairHandle* crosshairHandle;
    HUDTargetHealthModel* model;
    SelectedNode* node;
};
typedef Deferred<bool, SelectedNodeTestCapture> SelectedNodeTest;

struct VisibilityTarget {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
    ModelTest* vatsSelected;
    SelectedActorTest* actorIsDead;
};

struct VisibilityPredicates {
    AngleTest* outsideAngle;
    SelectedNodeTest* interactionNode;
    SelectedActorTest* inCombat;
    ActivationPickTest* validActivationPick;
};

struct ShowTargetCapture {
    ShowTargetCapture(const VisibilityTarget& givenTarget, const VisibilityPredicates& givenPredicates)
        : target(givenTarget), predicates(givenPredicates)
    {}

    VisibilityTarget target;
    VisibilityPredicates predicates;

    bool operator()() const;
};
typedef Deferred<bool, ShowTargetCapture> ShowTargetTest;

struct RecomputeHostilityCapture {
    HUDTargetHealthModel* model;
    ReplaceTargetTest* targetChanged;
    PreferCandidateTest* preferCandidate;
    SelectedActorTest* actorIsDead;
};
typedef Deferred<bool, RecomputeHostilityCapture> RecomputeHostilityTest;

struct HostilityCapture {
    ModelTest* vatsSelected;
    SelectedActorTest* hostileToPlayer;
    SelectedActorTest* inCombat;
};
typedef Deferred<bool, HostilityCapture> Hostility;

struct DisplayHostilityCapture {
    RecomputeHostilityTest* recomputeHostility;
    Hostility* hostility;
    HUDTargetHealthModel* model;
    bool operator()() const;
};

struct ActorHealthCapture {
    SelectedActorTest* actorIsDead;
    SelectedActor* actor;
};
typedef Deferred<float, ActorHealthCapture> ActorHealth;
struct ScaledHealthCapture { ActorHealth* health; };
typedef Deferred<float, ScaledHealthCapture> ScaledHealth;

struct HealthEventCapture { HealthEvent* event; };
typedef Deferred<float, HealthEventCapture> ForcedHealth;
typedef Deferred<bool, HealthEventCapture> ForcedHealthPresent;

struct UseForcedHealthCapture {
    ModelTest* vatsSelected;
    ForcedHealthPresent* forcedHealthPresent;
};
typedef Deferred<bool, UseForcedHealthCapture> UseForcedHealthTest;

struct DisplayHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ForcedHealth* forcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ActualHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ClearGraceCapture {
    ShowTargetTest* showTarget;
    ModelTest* vatsSelected;
    HUDTargetHealthModel* model;
    EventRefTest* validAutoAim;
    RefEventTest* autoAimChanged;
    bool operator()() const;
};
typedef Deferred<bool, ClearGraceCapture> ClearGraceTest;

struct RestartGraceCapture {
    ClearGraceTest* clearGrace;
    PreferCandidateTest* preferCandidate;
    AutoAimClearedTest* autoAimCleared;
    bool operator()() const;
};

extern bool FUN_140ada940(const ClearOldTargetCapture*);
extern TargetSource FUN_140adb300(const CandidateSourceCapture*);
extern bool FUN_140adb5c0(const ReplaceTargetCapture*);
extern bool FUN_140adc5b0(const RestartGraceCapture*);
extern bool FUN_140adc4a0(const ClearGraceCapture*);
extern bool FUN_140adbc20(const ShowTargetCapture*);
extern const BSFixedString& FUN_140adefc0(SelectedName*);
extern float FUN_140adc350(const DisplayHealthCapture*);
extern float FUN_140adc3f0(const ActualHealthCapture*);
extern bool FUN_140adc040(const DisplayHostilityCapture*);
extern const NiPointer<TESObjectREFR>& FUN_140adec60(SelectedRef*);
extern Actor* FUN_140154ea0(TESObjectREFR*);
extern bool FUN_140adc6e0(const SelectedActorCapture*);
extern uint64_t DAT_145b5b6d8;
extern SettingT<GameSettingCollection> iEnemyHealthDisplayTime;

inline bool ClearOldTargetCapture::operator()() const { return FUN_140ada940(this); }
inline TargetSource CandidateSourceCapture::operator()() const { return FUN_140adb300(this); }
inline bool ReplaceTargetCapture::operator()() const { return FUN_140adb5c0(this); }
inline Actor* SelectedRefCapture::operator()() const { return FUN_140154ea0(FUN_140adec60(ref).pointer); }
inline bool ShowTargetCapture::operator()() const { return FUN_140adbc20(this); }
inline bool DisplayHostilityCapture::operator()() const { return FUN_140adc040(this); }
inline float DisplayHealthCapture::operator()() const { return FUN_140adc350(this); }
inline float ActualHealthCapture::operator()() const { return FUN_140adc3f0(this); }
inline bool ClearGraceCapture::operator()() const { return FUN_140adc4a0(this); }
inline bool RestartGraceCapture::operator()() const { return FUN_140adc5b0(this); }

class HUDTargetHealthModel {
public:
    void UpdateHUDModel();

private:
    friend struct PreferCandidateCapture;
    unsigned char targetEventSinks[0x80];
    uint64_t graceStart;
    uint64_t graceEnd;
    bool graceActive;
    unsigned char gracePadding[7];
    DeferredValue<RefHandle> target;
    TargetSource targetSource;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> displayEvent;
};

inline bool PreferCandidateCapture::operator()() const { return candidate->Get() <= model->targetSource; }

#define DEFER(Type, name, ...) const Type::Capture name##Capture = { __VA_ARGS__ }; Type name(name##Capture)

// src: PC_PDB_2019 0x140ad9b30
void HUDTargetHealthModel::UpdateHUDModel()
{
    DEFER(ModelTest, graceExpired, this);
    DEFER(RefEvent, vatsEvent, this);
    DEFER(VATSReleasedTest, vatsReleased, this, &vatsEvent);
    DEFER(RefEvent, autoAimEvent, this);
    DEFER(RefEventTest, autoAimChanged, &autoAimEvent);
    DEFER(RefEventTest, autoAimHasHandle, &autoAimEvent);
    DEFER(AutoAimClearedTest, autoAimCleared, this, &autoAimChanged, &autoAimHasHandle);
    DEFER(OldTargetQuery, clearOldTarget, this, &graceExpired, &vatsReleased);
    if (clearOldTarget.evaluate()) {
        target.Clear();
        targetSource = kNoTarget;
        graceActive = false;
    }

    DEFER(RefEvent, activationEvent, this);
    DEFER(EventHandle, vatsHandle, &vatsEvent);
    DEFER(EventHandle, autoAimHandle, &autoAimEvent);
    DEFER(EventHandle, activationHandle, &activationEvent);
    DEFER(EventRef, vatsRef, &vatsHandle);
    DEFER(EventRef, autoAimRef, &autoAimHandle);
    DEFER(ActivationRef, activationRef, &activationHandle);
    DEFER(EventRefTest, validVATS, &vatsEvent, &vatsRef);
    DEFER(EventRefTest, validAutoAim, &autoAimEvent, &autoAimRef);
    DEFER(PickActor, activationActor, &activationRef);
    DEFER(PickActorTest, activationIsCommandable, &activationActor);
    DEFER(CommandedActor, commandedActor);
    DEFER(PickMatchesCommandTest, activationMatchesCommand, &activationActor, &commandedActor);
    DEFER(PickActorTest, activationCanDoFavor, &activationActor);
    DEFER(PickActorTest, activationIsOrderTarget, &activationActor);
    DEFER(PickCommandAvailabilityTest, commandAvailable, &activationMatchesCommand, &activationIsCommandable,
          &activationCanDoFavor);
    DEFER(PickCommandTargetTest, commandTarget, &commandAvailable, &activationIsOrderTarget);
    DEFER(ActivationPickTest, validActivationPick, &activationEvent, &activationRef, &commandTarget);

    const CandidateSourceCapture resolveCandidate = {
        &validVATS, &validAutoAim, &validActivationPick, &autoAimRef, &activationRef
    };
    DEFER(CandidateSource, candidate, &resolveCandidate);
    DEFER(PreferCandidateTest, preferCandidate, &candidate, this);
    CandidateHandleCapture candidateHandle = { &candidate, &vatsHandle, &autoAimHandle, &activationHandle };
    if (preferCandidate.Get()) {
        targetSource = candidate.Get();
    }

    DEFER(ReplaceTargetTest, targetChanged, &preferCandidate, this, &candidateHandle);
    targetChanged.Get();

    DEFER(SelectedRef, selectedRef, this);
    DEFER(SelectedActor, selectedActor, &selectedRef);
    DEFER(SelectedActorTest, inCombat, &selectedActor);
    DEFER(SelectedActorTest, hostileToPlayer, &selectedActor);
    DEFER(SelectedActorTest, actorIsDead, &selectedActor);
    DEFER(SelectedAngle, selectedAngle, this, &selectedActor);
    DEFER(AngleTest, outsideAngle, &selectedAngle);
    DEFER(CrosshairHandle, crosshairHandle);
    DEFER(SelectedNode, selectedNode, &selectedActor);
    DEFER(SelectedNodeTest, interactionNode, &crosshairHandle, this, &selectedNode);
    DEFER(ModelTest, vatsSelected, this);
    const VisibilityTarget visibilityTarget = { this, &selectedActor, &vatsSelected, &actorIsDead };
    const VisibilityPredicates visibilityPredicates = { &outsideAngle, &interactionNode, &inCombat, &validActivationPick };
    ShowTargetTest showTarget(visibilityTarget, visibilityPredicates);
    DEFER(SelectedName, selectedName, &selectedActor);
    DEFER(RecomputeHostilityTest, recomputeHostility, this, &targetChanged, &preferCandidate, &actorIsDead);
    DEFER(Hostility, hostility, &vatsSelected, &hostileToPlayer, &inCombat);
    typedef OneShotQuery<bool, DisplayHostilityCapture> HostilityQuery;
    DEFER(HostilityQuery, displayHostility, &recomputeHostility, &hostility, this);
    DEFER(ActorHealth, actorHealth, &actorIsDead, &selectedActor);
    DEFER(ScaledHealth, scaledHealth, &actorHealth);
    DEFER(HealthEvent, forcedHealthEvent, this);
    DEFER(ForcedHealth, forcedHealth, &forcedHealthEvent);
    DEFER(ForcedHealthPresent, forcedHealthPresent, &forcedHealthEvent);
    DEFER(UseForcedHealthTest, useForcedHealth, &vatsSelected, &forcedHealthPresent);
    typedef OneShotQuery<float, DisplayHealthCapture> DisplayHealthQuery;
    typedef OneShotQuery<float, ActualHealthCapture> ActualHealthQuery;
    DEFER(DisplayHealthQuery, displayHealth, &useForcedHealth, &forcedHealth, &scaledHealth);
    DEFER(ActualHealthQuery, actualHealth, &useForcedHealth, &scaledHealth);

    DEFER(ClearGraceTest, clearGrace, &showTarget, &vatsSelected, this, &validAutoAim, &autoAimChanged);
    typedef OneShotQuery<bool, RestartGraceCapture> RestartGraceQuery;
    DEFER(RestartGraceQuery, restartGrace, &clearGrace, &preferCandidate, &autoAimCleared);
    if (restartGrace.evaluate()) {
        const uint64_t start = DAT_145b5b6d8;
        const uint32_t duration = static_cast<uint32_t>(iEnemyHealthDisplayTime.uValue.i);
        graceStart = start;
        graceEnd = DAT_145b5b6d8 + duration;
        graceActive = true;
    } else if (graceActive && clearGrace.Get()) {
        graceActive = false;
    }

    typedef OneShotQuery<bool, SelectedActorCapture> HighLevelQuery;
    DEFER(HighLevelQuery, highLevel, &selectedActor);
    if (showTarget.Get()) {
        HUDEnemyHealthDisplayData data;
        data.name = FUN_140adefc0(&selectedName);
        data.healthPercent = displayHealth.evaluate();
        data.actualHealthPercent = actualHealth.evaluate();
        data.hostile = displayHostility.evaluate();
        data.legendary = ActorUtils::IsLegendaryNPC(*selectedActor.Get());
        data.highLevel = FUN_140adc6e0(&highLevel.evaluate);
        displayEvent.SetValueIfDifferent(data);
    } else {
        target.Clear();
        targetSource = kNoTarget;
        displayEvent.ClearValueIfHasValue();
    }
}

#undef DEFER
}   // namespace f4m_140ad9b30
#pragma pop_macro("DEFER")
