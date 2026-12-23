// src/f4staging/f4blk_140df0000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <intrin.h>
#include "NiRefObject.h"

// @f4 0x140df7080
namespace f4m_140df7080 {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual float Unk_07(int, __int64);
};
typedef void (*Callback)(__int64, int, __int64, float);

void FUN_140df7080(__int64 obj, __int64 obj2, float x)
{
    float f;
    f = x;
    if (!(f <= (float)0)) {
        if (((VObject*)obj)->Unk_07(2, obj2) < (float)0) goto done;
    }
    if (((unsigned char)((unsigned int)*(int*)((char*)obj2 + 0x16c) >> 26) & 1) == 0) goto done2;
    f = -(float)fabsf(f);
    done:
    ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x30))(obj, 2, obj2, f);
    done2:
    return;
}
}   // namespace f4m_140df7080

// @f4 0x140df7140
namespace f4m_140df7140 {
enum ACTOR_VALUE_MODIFIER {
    AVM_PERMANENT,
    AVM_TEMPORARY,
    AVM_DAMAGE
};

class ActorValueInfo {
public:
    char formData[0x16c];
    uint32_t flags;

    bool DamageCanBePositive() const { return (flags >> 26) & 1; }
};

struct Modifiers {
    bool GetAllZero() const;

    float values[3];
};

class ActorValueStorage {
public:
    const Modifiers* GetModifiers(const ActorValueInfo& value) const;
    Modifiers* AddModifiers(const ActorValueInfo& value);
    void DeleteModifiers(const ActorValueInfo& value);
};

class ModActorValueFunctor {
public:
    Modifiers* modifiers;
    ACTOR_VALUE_MODIFIER type;
    float value;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char otherValues[0xd8];
    ActorValueInfo* health;
};

class Actor {
public:
    void ModActorValue(ACTOR_VALUE_MODIFIER type, const ActorValueInfo& value, float amount, Actor* source);

protected:
    Modifiers* GetLocalModifiers(const ActorValueInfo& value) const;
    template <class Functor>
    void AlterActorValue(const ActorValueInfo& value, Functor& change, Actor* source);

private:
    struct VTable {
        void* formAndReferenceMethods[0x110];
        void (*OnHealthDamage)(Actor*, Actor*, float);
        void* actorMethods[0x20];
        float (*AdjustDamageModifier)(Actor*, const ActorValueInfo&, float);
    };

    const VTable* vtable;
    char actorData[0x330];
    ActorValueStorage actorValues;
};

// src: PC_PDB_2019 0x140df7140
void Actor::ModActorValue(ACTOR_VALUE_MODIFIER type, const ActorValueInfo& value, float amount, Actor* source)
{
    Modifiers* local = GetLocalModifiers(value);
    Modifiers* modifiers = local ? local : const_cast<Modifiers*>(actorValues.GetModifiers(value));
    if (!modifiers && amount != 0.0f) {
        local = GetLocalModifiers(value);
        modifiers = local ? local : actorValues.AddModifiers(value);
    }
    if (!modifiers) {
        return;
    }

    if (type == AVM_DAMAGE) {
        amount = vtable->AdjustDamageModifier(this, value, amount);
    }
    float total = amount + modifiers->values[type];
    if (type == AVM_DAMAGE) {
        if (value.DamageCanBePositive()) {
            if (total >= 0.0f) {
                goto checkEpsilon;
            }
            goto clampModifier;
        }
        if (total > 0.0f) {
            goto clampModifier;
        }
    }
checkEpsilon:
    if (total != 0.0f && !(fabsf(total) > 0.0001f)) {
    clampModifier:
        total = 0.0f;
    }

    ModActorValueFunctor change = {modifiers, type, total};
    AlterActorValue(value, change, source);
    if (&value == ActorValue::QInstance().health && amount < 0.0f) {
        vtable->OnHealthDamage(this, source, amount);
    }
    if (modifiers->GetAllZero() && !GetLocalModifiers(value)) {
        actorValues.DeleteModifiers(value);
    }
}
}   // namespace f4m_140df7140

// @f4 0x140df7350
namespace f4m_140df7350 {
struct ActorValueInfo;
struct Actor;
struct AIProcess;

struct ActorValueChangedEvent140df7350
{
    ActorValueInfo const* info;
    Actor* actor;
};

struct Actor140df7350
{
    uint8_t pad00[0x60];
    uint8_t eventSource[0xb0];
    uint8_t pad110[0x1f0];
    AIProcess* process;
};

struct ActorValueInfo140df7350
{
    uint8_t pad00[0x16c];
    uint32_t flags;
    uint32_t valueType;
};

float FUN_140df90e0(Actor* actor, ActorValueInfo const& info);
float FUN_140e46f80(AIProcess* process, ActorValueInfo const& info);
void FUN_140e47140(AIProcess* process, ActorValueInfo const& info, float delay);
void FUN_14069fd40(ActorValueInfo const& info, Actor* actor, float originalValue, float delta, Actor* source);
void FUN_140c6d380(void* magicTarget, ActorValueInfo const& info);
void FUN_14042bfc0(void* eventSource, ActorValueChangedEvent140df7350 const& event);

struct Actor
{
    void HandleActorValueModified(ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor* apSource);
};

// src: PC_PDB_2019 0x140df7350
void Actor::HandleActorValueModified(ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor* apSource)
{
    float delay = FUN_140df90e0(this, arInfo);
    ActorValueInfo140df7350* info = (ActorValueInfo140df7350*)&arInfo;
    bool positive = ((info->flags >> 26) & 1) != 0;
    bool shouldUpdate;
    if (positive)
        shouldUpdate = afDelta > 0.0f;
    else
        shouldUpdate = afDelta < 0.0f;

    Actor140df7350* actor = (Actor140df7350*)this;
    if (actor->process && shouldUpdate)
    {
        float current = FUN_140e46f80(actor->process, arInfo);
        if (current < delay)
            FUN_140e47140(actor->process, arInfo, delay);
    }

    FUN_14069fd40(arInfo, this, afOriginalValue, afDelta, apSource);

    if (info->valueType == 4)
        FUN_140c6d380(actor->pad110, arInfo);

    ActorValueChangedEvent140df7350 event;
    event.info = &arInfo;
    event.actor = this;
    FUN_14042bfc0(actor->eventSource, event);
}
}   // namespace f4m_140df7350

// @f4 0x140df76c0
namespace f4m_140df76c0 {
class TESRace;
class Actor;

// src: PC_PDB_2019 (class and member names)
class ExtraDataList {
public:
    TESRace* GetPowerArmorRace() const;
};

// src: PC_PDB_2019 (class name)
class ActorValueInfo;

// src: PC_PDB_2019 (class name).  GetActorValue is the second virtual.
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& akInfo) const;
};

// src: PC_PDB_2019 (class name).  Reasoned layout: the left and right mobility condition values.
class ActorValue {
public:
    uint8_t pad000[0x128];
    ActorValueInfo* pLeftMobilityCondition;   // 128
    uint8_t pad130[0x208 - 0x130];
    ActorValueInfo* pRightMobilityCondition;  // 208
};

// src: PC_PDB_2019 (class and member names)
template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

// src: PC_PDB_2019 (namespace and function names)
namespace PowerArmor {
    unsigned char GetMobilityCrippled(const Actor& arActor);
}

// src: PC_PDB_2019 (class and member names).  Reasoned layout.
class Actor {
public:
    unsigned char GetMobilityCrippled() const;

    uint8_t pad000[0x58];
    ActorValueOwner kActorValueOwner;  // 58
    uint8_t pad060[0x100 - 0x60];
    ExtraDataList* pExtraList;         // 100
};

// src: PC_PDB_2019 0x140df76c0
unsigned char Actor::GetMobilityCrippled() const
{
    unsigned char ucCrippled = 0;
    if (pExtraList->GetPowerArmorRace())
        return PowerArmor::GetMobilityCrippled(*this);
    const ActorValueInfo& kLeft = *BSTSingletonImplicit<ActorValue>::QInstance().pLeftMobilityCondition;
    if (kActorValueOwner.GetActorValue(kLeft) <= 0.0f)
        ++ucCrippled;
    const ActorValueInfo& kRight = *BSTSingletonImplicit<ActorValue>::QInstance().pRightMobilityCondition;
    if (kActorValueOwner.GetActorValue(kRight) <= 0.0f)
        return ++ucCrippled;
    return ucCrippled;
}
}   // namespace f4m_140df76c0

// @f4 0x140df7870
namespace f4m_140df7870 {
// src: PC_PDB_2019 0x140df7870
// True when the limb AV is empty and ignore-crippled-limbs is zero.

class ActorValueInfo;

class ActorValue {
public:
	uint8_t _pad[248];
	ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
};

template <typename T>
class BSTSingletonImplicit {
public:
	static T& QInstance();
};

struct ActorValueOwner_vtbl {
	void* slot0;
	float (*GetValue)(void* self, const ActorValueInfo* apActorValue);
};

class ActorValueOwner {
public:
	ActorValueOwner_vtbl* __vftable;
};

class Actor {
public:
	uint8_t _pad[0x58];
	ActorValueOwner actorValueOwner;

	bool IsCrippled(const ActorValueInfo* apActorValue) const;
};

bool Actor::IsCrippled(const ActorValueInfo* apActorValue) const
{
	if (apActorValue) {
		const ActorValueOwner* owner = &actorValueOwner;
		float value = owner->__vftable->GetValue((void*)owner, apActorValue);
		if (!(value > 0.0f)) {
			ActorValue& av = BSTSingletonImplicit<ActorValue>::QInstance();
			float ignoreValue = owner->__vftable->GetValue((void*)owner, av.pIGNORE_CRIPPLED_LIMBS);
			if (ignoreValue == 0.0f) {
				return true;
			}
		}
		return false;
	}
	return false;
}
}   // namespace f4m_140df7870

// @f4 0x140df78f0
namespace f4m_140df78f0 {
// src: PC_PDB_2019 0x140df78f0
class ActorValueInfo;

struct Settings_140df78f0
{
    char pad[0x360];
    unsigned int uiFlags; // +0x360
    bool IsFlag1() const { return (uiFlags >> 1) & 1; }
};
extern Settings_140df78f0* DAT_145a73360;

class TESObjectREFR
{
public:
    float GetWeightInContainer();
};

class Actor : public TESObjectREFR
{
public:
    void ForceUpdateCachedMovementType();
    void NotifyOfActorValueChanged(const ActorValueInfo& arInfo);
    static void CarryWeightModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo, float afOriginalValue, float afDelta, Actor*);
};

class PlayerCharacter : public Actor
{
public:
    void CheckOverEncumbered(bool abForce);
};

extern Actor* DAT_1459d6fd0;           // the player as an Actor
extern PlayerCharacter* DAT_145aa4388; // PlayerCharacter singleton

void Actor::CarryWeightModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo, float afOriginalValue, float afDelta, Actor*)
{
    if (!DAT_145a73360->IsFlag1())
        apActor->ForceUpdateCachedMovementType();
    if (apActor == DAT_1459d6fd0 && afDelta < 0.0f)
    {
        unsigned int uiWeight = (unsigned int)DAT_145aa4388->GetWeightInContainer();
        if (uiWeight <= (unsigned int)afOriginalValue && uiWeight > (unsigned int)(afOriginalValue + afDelta))
            DAT_145aa4388->CheckOverEncumbered(true);
    }
    apActor->NotifyOfActorValueChanged(arInfo);
}
}   // namespace f4m_140df78f0

// @f4 0x140df7d80
namespace f4m_140df7d80 {
class ActorValueInfo;

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

// The ActorValue singleton holds one ActorValueInfo pointer per actor value.
class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* pAGGRESSION;
    ActorValueInfo* pAGILITY;
    ActorValueInfo* pAIM_STABILITY;
    ActorValueInfo* pALCHEMY;
    ActorValueInfo* pANIMATION_MULT;
    ActorValueInfo* pARMOR_PERKS;
    ActorValueInfo* pASSISTANCE;
    ActorValueInfo* pATTACK_DAMAGE_MULT;
    ActorValueInfo* pBLINDNESS;
    ActorValueInfo* pBLOCK;
    ActorValueInfo* pBLOODY_MESS;
    ActorValueInfo* pBOW_SPEED_BONUS;
    ActorValueInfo* pBOW_STAGGER_BONUS;
    ActorValueInfo* pBRAIN_CONDITION;
    ActorValueInfo* pCARRY_WEIGHT;
    ActorValueInfo* pCHARISMA;
    ActorValueInfo* pCOMBAT_HEALTH_REGEN_MULT;
    ActorValueInfo* pCONFIDENCE;
    ActorValueInfo* pCRITICAL_CHANCE;
    ActorValueInfo* pDAMAGE_RESISTANCE;
    ActorValueInfo* pDEAFNESS;
    ActorValueInfo* pENCHANTING;
    ActorValueInfo* pENDURANCE;
    ActorValueInfo* pENDURANCE_CONDITION;
    ActorValueInfo* pEXPERIENCE;
    ActorValueInfo* pHEALTH;
    ActorValueInfo* pHEAL_RATE_MULT;
    ActorValueInfo* pIDLE_CHATTER_TIME_MIN;
    ActorValueInfo* pIDLE_CHATTER_TIME_MAX;
    ActorValueInfo* pIGNORE_CRIPPLED_LIMBS;
    ActorValueInfo* pINTELLIGENCE;
    ActorValueInfo* pINVISIBILITY;
    ActorValueInfo* pKARMA;
    ActorValueInfo* pLEFT_ATTACK_CONDITION;
    ActorValueInfo* pLEFT_ITEM_CHARGE;
    ActorValueInfo* pLEFT_MOBILITY_CONDITION;
    ActorValueInfo* pLEFT_WEAPON_SPEED_MULT;
    ActorValueInfo* pLOCKPICKING;
    ActorValueInfo* pLUCK;
    ActorValueInfo* pMASS;
    ActorValueInfo* pMELEE_DAMAGE;
    ActorValueInfo* pMORALITY;
    ActorValueInfo* pMOVEMENT_NOISE_MULT;
    ActorValueInfo* pNIGHT_EYE_BONUS;
    ActorValueInfo* pPERCEPTION;
    ActorValueInfo* pPERCEPTION_CONDITION;
    ActorValueInfo* pPICKPOCKET;
    ActorValueInfo* pPOISON_RESISTANCE;
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
    ActorValueInfo* pPOWER_ARMOR_HEAD_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_TORSO_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_ARM_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_LEFT_LEG_CONDITION;
    ActorValueInfo* pPOWER_ARMOR_RIGHT_LEG_CONDITION;
    ActorValueInfo* pRAD_HEALTH_MAX;
    ActorValueInfo* pRADS;
    ActorValueInfo* pFATIGUE_AP_MAX;
};

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESFile;
class TESFileContainer
{
public:
    TESFile** pFiles;  // name is a guess
};

class TESForm : public BaseFormComponent
{
public:
    TESFileContainer SourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;
};

class BSHandleRefObject : public NiRefObject
{
};

template <class Event>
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

class ActorValueOwner
{
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& arInfo) const;  // parameter name is a guess
};

class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent { class Event; }
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner
{};

enum ACTOR_VALUE_MODIFIER { kDamage = 2 };  // enumerator name is a guess
class Actor : public TESObjectREFR
{
public:
    static void FatigueModifiedCallback(Actor*, const ActorValueInfo&, float, float, Actor*);
    void ModActorValue(ACTOR_VALUE_MODIFIER, const ActorValueInfo&, float, Actor*);
protected:
    static void CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);
};

class BGSEntryPoint
{
public:
    enum ENTRY_POINT { kFatigueToAP = 0x9d };  // name guessed
    static bool HandleEntryPoint(ENTRY_POINT, Actor*, ...);
};

// src: PC_PDB_2019 0x140df7d80
void Actor::FatigueModifiedCallback(Actor* apActor, const ActorValueInfo& arInfo,
    float afOriginalValue, float afDelta, Actor* apActorSource)
{
    CheckActorValueDamaged(apActor, arInfo, afOriginalValue, afDelta);
    if (afDelta > 0.0f)
    {
        float ffatigueToAPMult = 0.0f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kFatigueToAP, apActor, &ffatigueToAPMult);
        if (ffatigueToAPMult != 0.0f)
        {
            const ActorValueInfo& actionPoints = *ActorValue::QInstance().pACTION_POINTS;
            apActor->ModActorValue(kDamage, actionPoints, ffatigueToAPMult * afDelta, apActor);
        }
    }

    const ActorValueInfo& fatigueAPMax = *ActorValue::QInstance().pFATIGUE_AP_MAX;
    float maxAP = apActor->GetActorValue(fatigueAPMax);
    const ActorValueInfo& actionPoints = *ActorValue::QInstance().pACTION_POINTS;
    float currentAP = apActor->GetActorValue(actionPoints);
    if (currentAP > maxAP)
    {
        const ActorValueInfo& value = *ActorValue::QInstance().pACTION_POINTS;
        apActor->ModActorValue(kDamage, value, maxAP - currentAP, apActorSource);
    }
}
}   // namespace f4m_140df7d80

// @f4 0x140df7e70
namespace f4m_140df7e70 {
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    static const ActorValueInfo& GetHealth() { return *QInstance().health; }
    static const ActorValueInfo& GetRadHealthMax() { return *QInstance().radHealthMax; }

private:
    char precedingHealth[0xd8];
    ActorValueInfo* health;
    char precedingRadHealthMax[0x1c8 - 0xe0];
    ActorValueInfo* radHealthMax;
};

class Actor;

class BGSEntryPoint {
public:
    enum ENTRY_POINT { kSetRadsToHealthMult = 0x65 };
    static bool HandleEntryPoint(ENTRY_POINT entryPoint, Actor* actor, ...);
};

enum ACTOR_VALUE_MODIFIER { kDamage = 2 };

class Actor {
public:
    static void RadsModifiedCallback(Actor* actor, const ActorValueInfo& value, float oldValue, float delta,
                                     Actor* source);
    void ModActorValue(ACTOR_VALUE_MODIFIER modifier, const ActorValueInfo& value, float delta, Actor* source);

protected:
    static void CheckActorValueDamaged(Actor* actor, const ActorValueInfo& value, float oldValue, float delta);

private:
    struct VirtualFunctions {
        void (*precedingFunctions[0x880 / sizeof(void*)])();
        void (*killIfHealthDepleted)(Actor* actor, Actor* source, float excessDamage);
    };

    const VirtualFunctions* virtualFunctions;
    char precedingActorValueOwner[0x58 - sizeof(VirtualFunctions*)];
    ActorValueOwner actorValueOwner;
};

class PlayerCharacter : public Actor {
public:
    void UpdatePipboyRadNeedle();
};

extern "C" Actor* DAT_1459d6fd0;
extern "C" PlayerCharacter* DAT_145aa4388;

// src: PC_PDB_2019 0x140df7e70
void Actor::RadsModifiedCallback(Actor* actor, const ActorValueInfo& value, float oldValue, float delta, Actor* source)
{
    CheckActorValueDamaged(actor, value, oldValue, delta);
    if (actor == DAT_1459d6fd0) {
        DAT_145aa4388->UpdatePipboyRadNeedle();
    }

    if (delta > 0.0f) {
        float multiplier = 0.0f;
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kSetRadsToHealthMult, actor, &multiplier);
        if (multiplier != 0.0f) {
            actor->ModActorValue(kDamage, ActorValue::GetHealth(), multiplier * delta, actor);
        }
    }

    const float maximum = actor->actorValueOwner.GetActorValue(ActorValue::GetRadHealthMax());
    const float health = actor->actorValueOwner.GetActorValue(ActorValue::GetHealth());
    if (health > maximum) {
        const ActorValueInfo& healthValue = ActorValue::GetHealth();
        const float adjustment = maximum - health;
        actor->ModActorValue(kDamage, healthValue, adjustment, source);
    } else if (health < 0.0f) {
        actor->virtualFunctions->killIfHealthDepleted(actor, source, -health);
    }
}
}   // namespace f4m_140df7e70
