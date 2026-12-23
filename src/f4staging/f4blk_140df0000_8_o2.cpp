// src/f4staging/f4blk_140df0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPointer.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include <stdint.h>

// @f4 0x140df8010
namespace f4m_140df8010 {
uint8_t * FUN_14006b1f0();
bool FUN_140078bb0(uint8_t *, uint8_t *);
void FUN_140c4d370(uint8_t *);
uint8_t * FUN_140c4eb80(uint8_t *);
void FUN_140c63910(uint8_t *, bool);
void FUN_140e14c50(uint8_t *, uint64_t);

struct EffectList {
    uint8_t **items;
    uint64_t unk08;
    uint32_t count;
    uint32_t pad;
    uint8_t busy;

    uint8_t **begin() const { return count == 0 ? 0 : items; }
    uint8_t **end() const { return count == 0 ? 0 : items + count; }
};

// src: PC_PDB_2019 0x140df8010
void FUN_140df8010(uint8_t *a1,uint8_t *a2,float a3,float a4,uint8_t *a5)
{
    if (a3 > 0.0f && !(a3 + a4 > 0.0f)) {
        uint8_t **v9 = (uint8_t **)(a1 + 0x3c8);
        int64_t v8 = 4;
        do {
            uint8_t *self = *v9;
            EffectList *v4;
            uint64_t v2;
            if (((self != (uint8_t *)0x0) && (v4 = *(EffectList **)(self + 0x28), v4 != (EffectList *)0x0)) && (v2 = (*(uint64_t (**)(EffectList *))(*(int64_t *)v4 + 0x348))(v4), (int)v2 == 2)) {
                uint8_t *v3 = FUN_14006b1f0();
                if (FUN_140078bb0(*(uint8_t **)(self + 0x28), *(uint8_t **)(v3 + 0x270))) {
                    FUN_140c63910(self, false);
                }
            }
            v9 = v9 + 1;
            v8 = v8 - 1;
        } while (v8 != 0);
        int64_t *vt = *(int64_t **)(a1 + 0x58);
        float v10 = (*(float (**)(uint8_t *, uint32_t, uint8_t *))((uint8_t *)vt + 0x38))(a1 + 0x58, 2, a2);
        (*(void (**)(uint8_t *, uint32_t, uint8_t *, float))((uint8_t *)vt + 0x30))(a1 + 0x58, 2, a2, -v10);
        FUN_140e14c50(a1, 0);
    }
    else {
        if (!(a4 >= 0.0f)) {
            EffectList *v4 = (EffectList *)(*(uint64_t (**)(uint8_t *))(*(int64_t *)(a1 + 0x110) + 0x38))(a1 + 0x110);
            if (v4 != (EffectList *)0x0) {
                v4->busy = v4->busy + 1;
                uint8_t **it = v4->begin();
                uint8_t **end = v4->end();
                if (it != end) {
                    do {
                        if (((uint8_t *)*it != (uint8_t *)0x0)) {
                            uint8_t *v5 = FUN_140c4eb80((uint8_t *)*it);
                            if (*(int *)(v5 + 0xd0) == 0x20) {
                                uint8_t *this_00 = (uint8_t *)*it;
                                uint8_t *v3 = FUN_14006b1f0();
                                if (*(int64_t *)(this_00 + 0x98) == *(int64_t *)(v3 + 0x270)) {
                                    FUN_140c4d370(this_00);
                                }
                            }
                        }
                        it = it + 1;
                    } while (it != end);
                }
                v4->busy = v4->busy - 1;
            }
        }
    }
}
}   // namespace f4m_140df8010

// @f4 0x140df82b0
namespace f4m_140df82b0 {
class ActorValueInfo;
class Actor;
class TESObjectREFR
{
private:
    friend void FUN_140df82b0(Actor* actor, const ActorValueInfo& info, float oldValue, float change);
    static TESObjectREFR* pPlayerRefr;      // the player reference
};
class Actor : public TESObjectREFR
{
};
class PlayerCharacter : public Actor
{
public:
    void IncRefCount();
    void DecRefCount();
};
extern NiPointer<PlayerCharacter> pPlayer;
void FUN_140eada40(PlayerCharacter* player, float newValue);

// Actor value callback: gives the new value to the player character, for the player only.
void FUN_140df82b0(Actor* actor, const ActorValueInfo&, float oldValue, float change)
{
    if (actor && actor == TESObjectREFR::pPlayerRefr)
        FUN_140eada40(pPlayer, oldValue + change);
}
}   // namespace f4m_140df82b0

// @f4 0x140df82e0
namespace f4m_140df82e0 {
struct Object;
struct Result0;

struct Object
{
	char pad00[0x300];
	unsigned __int64 u300;
};

struct Result0
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

Result0* FUN_14006b1f0();
void FUN_140e47140(unsigned __int64, unsigned __int64, float);

void FUN_140df82e0(Object* apThis, void*, void*, float afArg3)
{
	if (apThis->u300)
	{
	if (afArg3 > 0.0f)
	{
	Result0* r0 = FUN_14006b1f0();
	FUN_140e47140(apThis->u300, r0->ud8, 0.0f);
	}
	}
}
}   // namespace f4m_140df82e0

// @f4 0x140df8330
namespace f4m_140df8330 {
struct WeightEntry;
struct WeightTable;

WeightEntry* FUN_140df96a0(WeightTable* table, void* first, void* second, float weight);
void FUN_140dfbf60(WeightEntry* entry, float* result);

// A table of weights for pairs of objects.
struct WeightTable {
    void FUN_140df8330(void* first, void* second, float weight);
};

// Adds a positive weight to the entry for the pair.
void WeightTable::FUN_140df8330(void* first, void* second, float weight)
{
    if (weight > 0.0f) {
        WeightEntry* entry = FUN_140df96a0(this, first, second, weight);
        float result;
        FUN_140dfbf60(entry, &result);
    }
}
}   // namespace f4m_140df8330

// @f4 0x140df8900
namespace f4m_140df8900 {
class ActorValueInfo
{
public:
    uint8_t pad000[0x78];
    ActorValueInfo* dependentActorValues[15];
    uint8_t pad0F0[0x84];
    uint32_t numDependentActorValues;
};

enum class ACTOR_VALUE_MODIFIER : int32_t;

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float);
    virtual float GetActorValueModifier(ACTOR_VALUE_MODIFIER, const ActorValueInfo&) const;
    virtual void RestoreActorValue(const ActorValueInfo&, float);
};

class BSHandleRefObject : public NiRefObject
{};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent
{
struct Event;
}

template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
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

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

class Actor : public TESObjectREFR
{
public:
    static void SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& actorValue, float oldValue, float delta, Actor* source);
    void NotifyOfActorValueChanged(const ActorValueInfo& actorValue);
};

class PlayerCharacter : public Actor
{};

extern "C" PlayerCharacter* DAT_1459d6fd0;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    uint8_t pad000[0xD8];
    ActorValueInfo* health;
};

class BSFixedString;

enum UI_MESSAGE_TYPE
{
    kUpdate
};

namespace InterfaceStrings
{
const BSFixedString& QPipboyMenu();
const BSFixedString& QLevelUpMenu();
const BSFixedString& QRefreshMenu();
}

class BSUIMessageData
{
public:
    static void SendUIStringMessage(const BSFixedString&, UI_MESSAGE_TYPE, const BSFixedString&);
};

// src: PC_PDB_2019 0x140df8900
void Actor::SPECIALModifiedCallback(Actor* actor, const ActorValueInfo& actorValue, float, float delta, Actor*)
{
    if (actor == DAT_1459d6fd0) {
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QPipboyMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
        BSUIMessageData::SendUIStringMessage(InterfaceStrings::QLevelUpMenu(), kUpdate, InterfaceStrings::QRefreshMenu());
    }

    actor->NotifyOfActorValueChanged(actorValue);
    if (delta >= 0.0f)
        return;

    for (uint32_t index = 0; index < actorValue.numDependentActorValues; ++index) {
        const ActorValueInfo* dependent = index < actorValue.numDependentActorValues ? actorValue.dependentActorValues[index] : nullptr;
        if (dependent == ActorValue::QInstance().health) {
            const ActorValueInfo& healthValue = *ActorValue::QInstance().health;
            delta = actor->GetActorValue(healthValue);
            if (delta > 0.0f)
                continue;
            const ActorValueInfo& healthToRestore = *ActorValue::QInstance().health;
            actor->RestoreActorValue(healthToRestore, 1.0f - delta);
        }
    }
}
}   // namespace f4m_140df8900

// @f4 0x140df8a30
namespace f4m_140df8a30 {
class Actor;
class ActorValueInfo;

namespace ActorValueEvents {
struct ActorValueChangedEvent {
    const ActorValueInfo* pActorValue;
    Actor* pOwner;
};
}

template <class Event>
class BSTEventSource {
public:
    void Notify(const Event& arEvent);
};

class ActorValueInfo {
public:
    const ActorValueInfo* GetDependentActorValue(unsigned int auiIndex) const {
        return auiIndex < uiNumDependentActorValues ? pDependentActorValues[auiIndex] : nullptr;
    }

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    const ActorValueInfo* pDependentActorValues[15];
    void* pUnknownF0;
    void* pUnknownF8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    int iOldActorValue;
    unsigned int uFlags;
    int eAVType;
    unsigned int uiNumDependentActorValues;
};

class Actor {
public:
    void NotifyOfActorValueChanged(const ActorValueInfo& arValueInfo);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    BSTEventSource<ActorValueEvents::ActorValueChangedEvent> ActorValueChangedSource;
};

// src: PC_PDB_2019 0x140df8a30
void Actor::NotifyOfActorValueChanged(const ActorValueInfo& arValueInfo) {
    ActorValueEvents::ActorValueChangedEvent kEvent = { &arValueInfo, this };
    ActorValueChangedSource.Notify(kEvent);
    for (unsigned int i = 0; i < arValueInfo.uiNumDependentActorValues; ++i) {
        const ActorValueInfo* pDependent = arValueInfo.GetDependentActorValue(i);
        if (pDependent) {
            kEvent.pActorValue = pDependent;
            kEvent.pOwner = this;
            ActorValueChangedSource.Notify(kEvent);
        }
    }
}
}   // namespace f4m_140df8a30

// @f4 0x140df8ac0
namespace f4m_140df8ac0 {
class ActorValueInfo {
public:
    char formData[0x16c];
    uint32_t flags;

    bool HasFixedBase() const { return (flags >> 1) & 1; }
    bool IsDerived() const { return (flags >> 15) & 1; }
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& value) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();
    char referenceBases[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {};

class ActorValueStorage {
public:
    void RemoveBaseActorValue(const ActorValueInfo& value);
};

class MiddleHighProcessData;
void FUN_140e92380(MiddleHighProcessData* process, const ActorValueInfo& value);
void FUN_140e923c0(MiddleHighProcessData* process, const ActorValueInfo& value);

class AIProcess {
public:
    char processData[0x58];
    MiddleHighProcessData* middleHigh;
};

template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element = nullptr) : element(element) {}
    const T& operator*() const { return *element; }
    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }
    bool operator!=(const BSTArrayConstIterator& other) const { return element != other.element; }

private:
    const T* element;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(this->data);
        }
        return BSTArrayConstIterator<T>(first);
    }
    BSTArrayConstIterator<T> end() const
    {
        const T* last = nullptr;
        if (size) {
            last = static_cast<const T*>(this->data) + size;
        }
        return BSTArrayConstIterator<T>(last);
    }
};

class TESDataHandler {
public:
    char formArrays[0x998];
    BSTArray<ActorValueInfo*> actorValues;
};

extern TESDataHandler* DAT_1458cf080;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char singletonData[8];
    ActorValueInfo* actionPoints;
    char otherValues[0xc8];
    ActorValueInfo* health;
    char additionalValues[0x160];
    ActorValueInfo* carryWeight;
};

class Actor : public TESObjectREFR {
protected:
    void ResetDerivedActorValues();
    static void CheckActorValueDamaged(Actor* actor, const ActorValueInfo& value, float previous, float delta);

    char actorData[0x2a0];
    AIProcess* currentProcess;
    char combatData[0x30];
    ActorValueStorage actorValues;
};

// src: PC_PDB_2019 0x140df8ac0
void Actor::ResetDerivedActorValues()
{
    const BSTArray<ActorValueInfo*>& values = DAT_1458cf080->actorValues;
    for (auto first = values.begin(), last = values.end(); first != last; ++first) {
        ActorValueInfo* value = *first;
        if (value && !value->HasFixedBase() && value->IsDerived()) {
            if (currentProcess && currentProcess->middleHigh) {
                FUN_140e92380(currentProcess->middleHigh, *value);
                FUN_140e923c0(currentProcess->middleHigh, *value);
            }
            actorValues.RemoveBaseActorValue(*value);
        }
    }

    const ActorValueInfo& health = *ActorValue::QInstance().health;
    const float permanentHealth = GetPermanentActorValue(health);
    const float currentHealth = GetActorValue(health);
    CheckActorValueDamaged(this, health, permanentHealth, currentHealth - permanentHealth);

    const ActorValueInfo& actionPoints = *ActorValue::QInstance().actionPoints;
    const float permanentActionPoints = GetPermanentActorValue(actionPoints);
    const float currentActionPoints = GetActorValue(actionPoints);
    CheckActorValueDamaged(this, actionPoints, permanentActionPoints, currentActionPoints - permanentActionPoints);

    const ActorValueInfo& carryWeight = *ActorValue::QInstance().carryWeight;
    const float permanentCarryWeight = GetPermanentActorValue(carryWeight);
    const float currentCarryWeight = GetActorValue(carryWeight);
    CheckActorValueDamaged(this, carryWeight, permanentCarryWeight, currentCarryWeight - permanentCarryWeight);
}
}   // namespace f4m_140df8ac0

// @f4 0x140df8c50
namespace f4m_140df8c50 {
class ActorValueInfo {
public:
    char formData[0x16c];
    unsigned uFlags;
    unsigned eAVType;
    bool HasFlag(unsigned bit) const { return ((uFlags >> bit) & 1) != 0; }
};

class ActorValue {
public:
    ActorValueInfo* firstValue;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* precedingHealth[25];
    ActorValueInfo* pHEALTH;
    ActorValueInfo* precedingStamina[44];
    ActorValueInfo* pSTAMINA;
};

struct ActorValueArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    ActorValueInfo** begin() const { return empty() ? 0 : static_cast<ActorValueInfo**>(data); }
    ActorValueInfo** end() const { return empty() ? 0 : static_cast<ActorValueInfo**>(data) + size; }
};
struct TESDataHandler {
    char precedingForms[0x998];
    ActorValueArray actorValues;
};

class Actor;
struct ClearBaseSkill { Actor* actor; };
class CachedValues;
struct AIProcess {
    char processState[0x58];
    CachedValues* pCachedValues;
};
class ActorValueStorage;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
};
extern TESDataHandler* DAT_1458cf080;
extern int FUN_140dfa140(ClearBaseSkill*, ActorValueInfo*);
extern ActorValue& FUN_14006b1f0();
extern void FUN_140e25d20(ActorValueStorage*, const ActorValueInfo&);
extern void FUN_140e92380(CachedValues*, const ActorValueInfo&);
extern void FUN_140e923c0(CachedValues*, const ActorValueInfo&);
extern void FUN_140df9500(Actor*, const ActorValueInfo&, float, float);

class ActorValueStorage {};
class Actor {
    char referenceData[0x58];
    ActorValueOwner valueOwner;
    char referenceAndActorState[0x2a0];
    AIProcess* pCurrentProcess;
    char processState[0x30];
    ActorValueStorage AVStorage;

    void DirtyActorValue(const ActorValueInfo& info) {
        if (pCurrentProcess && pCurrentProcess->pCachedValues) {
            if (info.HasFlag(4)) FUN_140e92380(pCurrentProcess->pCachedValues, info);
            if (info.HasFlag(5)) FUN_140e923c0(pCurrentProcess->pCachedValues, info);
        }
    }
    void CheckActorValueChange(const ActorValueInfo& info) {
        float permanent = valueOwner.GetPermanentActorValue(info);
        float current = valueOwner.GetActorValue(info);
        FUN_140df9500(this, info, permanent, current - permanent);
    }
protected:
    void ClearBaseSkillsAndAttributes();
};

// src: PC_PDB_2019 0x140df8c50
void Actor::ClearBaseSkillsAndAttributes() {
    {
        ClearBaseSkill visitor = { this };
        ActorValueArray& values = DAT_1458cf080->actorValues;
        for (auto it = values.begin(), end = values.end(); it != end; ++it) {
            ActorValueInfo* info = *it;
            if (info && info->eAVType == 2 && !info->HasFlag(1) && !FUN_140dfa140(&visitor, info))
                break;
        }
    }
    FUN_140e25d20(&AVStorage, *FUN_14006b1f0().pHEALTH);
    FUN_140e25d20(&AVStorage, *FUN_14006b1f0().pACTION_POINTS);
    FUN_140e25d20(&AVStorage, *FUN_14006b1f0().pSTAMINA);
    DirtyActorValue(*FUN_14006b1f0().pHEALTH);
    DirtyActorValue(*FUN_14006b1f0().pACTION_POINTS);
    DirtyActorValue(*FUN_14006b1f0().pSTAMINA);
    CheckActorValueChange(*FUN_14006b1f0().pHEALTH);
    CheckActorValueChange(*FUN_14006b1f0().pACTION_POINTS);
    CheckActorValueChange(*FUN_14006b1f0().pSTAMINA);
}
}   // namespace f4m_140df8c50

// @f4 0x140df8ef0
namespace f4m_140df8ef0 {
uint64_t FUN_14006b1f0();

uint64_t FUN_140df8ef0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = FUN_14006b1f0();
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(callResult1 + 0xd8);
    if (!(arg2 != value2)) {
        return arg1 + 0x444;
    }
    const uint64_t callResult2 = FUN_14006b1f0();
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(callResult2 + 0x8);
    if (!(arg2 != value4)) {
        return arg1 + 0x450;
    }
    const uint64_t callResult3 = FUN_14006b1f0();
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(callResult3 + 0x240);
    if (!(arg2 != value6)) {
        return arg1 + 0x45c;
    }
    const uint64_t callResult4 = FUN_14006b1f0();
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(callResult4 + 0x1d0);
    if (!(arg2 != value8)) {
        return arg1 + 0x468;
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140df8ef0

// @f4 0x140df8f90
namespace f4m_140df8f90 {
class ActorValueInfo;
class Actor;

// src: PC_PDB_2019 (Modifiers: the temporary, permanent and damage modifiers of an actor value)
struct Modifiers
{
    float GetSum() const;

    float fTemporary;  // 00
    float fPermanent;  // 04
    float fDamage;     // 08
};

// src: PC_PDB_2019 (ActorValueStorage, Actor::AVStorage at 0x338)
class ActorValueStorage
{
public:
    const Modifiers* GetModifiers(const ActorValueInfo& arInfo) const;
};

// src: RTTI (ActorValueOwner interface; slot 3 returns the base value)
class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetPermanentActorValue(const ActorValueInfo& arInfo) const;
    virtual float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};

// src: PC_PDB_2019 (Actor: ActorValueOwner base at 0x58, AVStorage at 0x338)
class Actor
{
public:
    float GetActorValueUncached(const ActorValueInfo& arInfo) const;

protected:
    Modifiers* GetLocalModifiers(const ActorValueInfo& arInfo) const;

    const ActorValueOwner* AsActorValueOwner() const
    {
        return reinterpret_cast<const ActorValueOwner*>(reinterpret_cast<const char*>(this) + 0x58);
    }
    const ActorValueStorage& GetAVStorage() const
    {
        return *reinterpret_cast<const ActorValueStorage*>(reinterpret_cast<const char*>(this) + 0x338);
    }
};

// src: PC_PDB_2019 0x140df8f90
float Actor::GetActorValueUncached(const ActorValueInfo& arInfo) const
{
    float fBase = AsActorValueOwner()->GetBaseActorValue(arInfo);
    const Modifiers* pModifiers = GetLocalModifiers(arInfo);
    if (!pModifiers)
        pModifiers = GetAVStorage().GetModifiers(arInfo);
    return fBase + (pModifiers ? pModifiers->GetSum() : 0.0f);
}
}   // namespace f4m_140df8f90
