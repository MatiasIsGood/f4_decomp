// src/f4staging/f4blk_140df0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x140df7020
namespace f4m_140df7020 {
uint64_t FUN_140dfaca0(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_140df7020(uint64_t arg1, uint64_t arg2, float arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value2 = arg2;
    localState1.value1 = (arg1 + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = FUN_140dfaca0((arg1 + 0xffffffffffffffa8ULL), arg2, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}
}   // namespace f4m_140df7020

// @f4 0x140df7050
namespace f4m_140df7050 {
uint64_t FUN_140dfab30(uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_140df7050(uint64_t arg1, uint64_t arg2, float arg3)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
        float value3;
    };
    LocalHelperState1 localState1;
    localState1.value3 = arg3;
    localState1.value2 = arg2;
    localState1.value1 = (arg1 + 0xffffffffffffffa8ULL);
    const uint64_t callResult1 = FUN_140dfab30((arg1 + 0xffffffffffffffa8ULL), arg2, reinterpret_cast<uintptr_t>(&localState1), 0);
    return callResult1;
}
}   // namespace f4m_140df7050

// @f4 0x140df7110
namespace f4m_140df7110 {
void FUN_140df7140(char*, void*, void*, void*, uint64_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void FUN_140df7110(char* p0, void* p1, void* p2, void* p3)
{
    FUN_140df7140((p0 - 0x58), p1, p2, p3, 0x0);
}
}   // namespace f4m_140df7110

// @f4 0x140df72d0
namespace f4m_140df72d0 {
extern "C" void* FUN_140df8ef0(void* self, void* arg);
extern "C" void* FUN_140e25ec0(void* self, void* arg);

extern "C" float FUN_140df72d0(void* self, int index, void* arg)
{
    void* base = reinterpret_cast<uint8_t*>(self) - 0x58;
    void* rbx = arg;
    void* rcx = FUN_140df8ef0(base, arg);
    if (rcx == nullptr) {
        rcx = FUN_140e25ec0(reinterpret_cast<uint8_t*>(base) + 0x338, rbx);
        if (rcx == nullptr) {
            return 0.0f;
        }
    }
    return *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rcx) + static_cast<int64_t>(index) * 4);
}
}   // namespace f4m_140df72d0

// @f4 0x140df7450
namespace f4m_140df7450 {
char* FUN_140df8ef0();
void FUN_140e25ec0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140df7450(char* arg0, char* arg1)
{
    char* result1 = FUN_140df8ef0();
    if (result1 == 0) {
        FUN_140e25ec0((arg0 + 0x338), arg1);
    }
}
}   // namespace f4m_140df7450

// @f4 0x140df7490
namespace f4m_140df7490 {
char* FUN_140df8ef0();
void FUN_140e25f50(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140df7490(char* arg0, char* arg1)
{
    char* result1 = FUN_140df8ef0();
    if (result1 == 0) {
        FUN_140e25f50((arg0 + 0x338), arg1);
    }
}
}   // namespace f4m_140df7490

// @f4 0x140df74d0
namespace f4m_140df74d0 {
char* FUN_140df8ef0();
void FUN_140e260a0(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140df74d0(char* arg0, char* arg1)
{
    char* result1 = FUN_140df8ef0();
    if (result1 == 0) {
        FUN_140e260a0((arg0 + 0x338), arg1);
    }
}
}   // namespace f4m_140df74d0

// @f4 0x140df7510
namespace f4m_140df7510 {
void FUN_140e2bf50(char*);
void FUN_140e25e30(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140df7510(char* arg0, uint8_t arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x300));
    if (value1 != 0) {
        FUN_140e2bf50(value1);
    }
    if (arg1 != 0) {
        FUN_140e25e30((arg0 + 0x338));
    }
}
}   // namespace f4m_140df7510

// @f4 0x140df7560
namespace f4m_140df7560 {
class BGSKeyword;
class ActorValueInfo;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formData[0x18];
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();

private:
    uint32_t refCount;
};

struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent { struct Event; }
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

class TESObjectREFR :
    public TESForm,
    public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>,
    public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>,
    public IAnimationGraphManagerHolder,
    public IKeywordFormBase,
    public ActorValueOwner {
public:
    void RemoveKeyword(const BGSKeyword* keyword);
};

class Actor : public TESObjectREFR {
public:
    void PreDeleteCachedActorValues();
};

class ActorValue {
public:
    unsigned char beforeLeftAttackCondition[0x118];
    ActorValueInfo* leftAttackCondition;
    unsigned char beforeLeftMobilityCondition[8];
    ActorValueInfo* leftMobilityCondition;
    unsigned char beforeRightAttackCondition[0xc8];
    ActorValueInfo* rightAttackCondition;
    unsigned char beforeRightMobilityCondition[8];
    ActorValueInfo* rightMobilityCondition;
    unsigned char beforeAlternateAttackConditions[0x118];
    ActorValueInfo* attackConditionAlt1;
    ActorValueInfo* attackConditionAlt2;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern "C" {
extern BGSKeyword* DAT_1459dbd88;
extern BGSKeyword* DAT_1459dbdc0;
extern BGSKeyword* DAT_1459dbdf8;
extern BGSKeyword* DAT_1459dbe30;
extern BGSKeyword* DAT_1459dbe68;
extern BGSKeyword* DAT_1459dbea0;
}

// src: PC_PDB_2019 0x140df7560
void Actor::PreDeleteCachedActorValues()
{
    const ActorValueInfo& rightAttack = *BSTSingletonImplicit<ActorValue>::QInstance().rightAttackCondition;
    if (!(GetActorValue(rightAttack) > 0.0f))
        RemoveKeyword(DAT_1459dbd88);
    const ActorValueInfo& leftAttack = *BSTSingletonImplicit<ActorValue>::QInstance().leftAttackCondition;
    if (!(GetActorValue(leftAttack) > 0.0f))
        RemoveKeyword(DAT_1459dbdc0);
    const ActorValueInfo& alternateAttack1 = *BSTSingletonImplicit<ActorValue>::QInstance().attackConditionAlt1;
    if (!(GetActorValue(alternateAttack1) > 0.0f))
        RemoveKeyword(DAT_1459dbdf8);
    const ActorValueInfo& alternateAttack2 = *BSTSingletonImplicit<ActorValue>::QInstance().attackConditionAlt2;
    if (!(GetActorValue(alternateAttack2) > 0.0f))
        RemoveKeyword(DAT_1459dbe30);
    const ActorValueInfo& rightMobility = *BSTSingletonImplicit<ActorValue>::QInstance().rightMobilityCondition;
    if (!(GetActorValue(rightMobility) > 0.0f))
        RemoveKeyword(DAT_1459dbe68);
    const ActorValueInfo& leftMobility = *BSTSingletonImplicit<ActorValue>::QInstance().leftMobilityCondition;
    if (!(GetActorValue(leftMobility) > 0.0f))
        RemoveKeyword(DAT_1459dbea0);
}
}   // namespace f4m_140df7560

// @f4 0x140df76a0
namespace f4m_140df76a0 {
struct FUN_140df76a0_Object;
extern FUN_140df76a0_Object* DAT_1459d6fd0; // the current object

// Reasoned: runs the update unless this is the current object.
struct FUN_140df76a0_Object
{
    void FUN_140df8c50();
    void FUN_140df76a0();
};

void FUN_140df76a0_Object::FUN_140df76a0()
{
    if (this != DAT_1459d6fd0)
        FUN_140df8c50();
}
}   // namespace f4m_140df76a0

// @f4 0x140df7770
namespace f4m_140df7770 {
struct Ret {
    char m_pad_0x0[0x8];
    void* m_value;
};

extern "C" void* FUN_14006b1f0();
void* FUN_140df7770() { return *(void**)((char*)FUN_14006b1f0() + 0x8); }
}   // namespace f4m_140df7770

// @f4 0x140df7790
namespace f4m_140df7790 {
class ActorValueInfo;

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char precedingValues[0xf8];
    const ActorValueInfo* ignoreCrippledLimbs;  // src: STRING "IgnoreCrippledLimbs"
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo& value) const;
};

class BGSBodyPart {
public:
    char precedingFields[0x100];
    const ActorValueInfo* conditionValue;
};

class CrippledLimbVisitor {
public:
    CrippledLimbVisitor(const ActorValueOwner& owner, bool& result) : values(owner), crippled(result) {}
    bool operator()(const BGSBodyPart& limb) const
    {
        const ActorValueInfo* conditionValue = limb.conditionValue;
        crippled = conditionValue && !(values.GetActorValue(*conditionValue) > 0.0f);
        return !crippled;
    }

private:
    const ActorValueOwner& values;
    bool& crippled;
};

class BGSBodyPartData {
public:
    enum { kLimbCount = 26 };

    template<class Visitor> void ForEachBodyPart(const Visitor& visit) const
    {
        bool keepGoing = true;
        for (unsigned int limb = 0; limb < kLimbCount && keepGoing; ++limb) {
            if (const BGSBodyPart* bodyPart = bodyParts[limb])
                keepGoing = visit(*bodyPart);
        }
    }

    char precedingFields[0x58];
    BGSBodyPart* bodyParts[kLimbCount];
};

class Actor {
public:
    bool IsCrippled() const;
    BGSBodyPartData* GetBodyPartData() const;

private:
    char beforeActorValues[0x58];
    ActorValueOwner actorValues;
};

// src: PC_PDB_2019 0x140df7790
bool Actor::IsCrippled() const
{
    bool crippled = false;
    const BGSBodyPartData* bodyPartData = GetBodyPartData();
    if (bodyPartData) {
        const ActorValueInfo& ignoreConditions = *ActorValue::QInstance().ignoreCrippledLimbs;
        const ActorValueOwner& values = actorValues;
        if (!(values.GetActorValue(ignoreConditions) > 0.0f)) {
            const CrippledLimbVisitor visitor(values, crippled);
            bodyPartData->ForEachBodyPart(visitor);
        }
    }
    return crippled;
}
}   // namespace f4m_140df7790

// @f4 0x140df79a0
namespace f4m_140df79a0 {
class Actor
{
public:
    void ForceUpdateCachedMovementType();
};
struct MovementTypeOwner
{
    bool UpdatesDisabled() const { return (flags >> 1) & 1; }

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8, unk100, unk108, unk110, unk118;
    uint64_t unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8;
    uint64_t unk1e0, unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238;
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288, unk290, unk298;
    uint64_t unk2a0, unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8;
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338, unk340, unk348, unk350, unk358;
    unsigned int flags;         // 0x360
};
extern MovementTypeOwner* DAT_145a73360;

// Actor value callback: a changed value changes the movement type of the actor, unless a global flag holds it back.
void FUN_140df79a0(Actor* actor)
{
    if (!DAT_145a73360->UpdatesDisabled())
        actor->ForceUpdateCachedMovementType();
}
}   // namespace f4m_140df79a0

// @f4 0x140df7ac0
namespace f4m_140df7ac0 {
class ActorValueInfo;
class AIProcess;

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
};

class TESObjectREFRPrimary {
public:
    virtual ~TESObjectREFRPrimary();

private:
    char referenceInterfaces[0x50];
};

class TESObjectREFR : public TESObjectREFRPrimary, public ActorValueOwner {
protected:
    char referenceFields[0xd0];
};

class TESRace {
public:
    char beforeInjuredHealthThreshold[0x1bc];
    float injuredHealthThreshold;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    char beforeHealth[0xd8];
    const ActorValueInfo* health;
};

class Actor : public TESObjectREFR {
public:
    static void HealthModifiedCallback(Actor*, const ActorValueInfo&, float, float, Actor*);
    void SetInjured(bool);
    void NotifyOfActorValueChanged(const ActorValueInfo&);

protected:
    static void CheckActorValueDamaged(Actor*, const ActorValueInfo&, float, float);
    void HandleBleedoutHealthModification(float, float);

private:
    enum LIFE_STATE { kEssentialDown = 7, kBleedout = 8 };
    struct State {
        unsigned preceding : 17;
        unsigned life : 4;
        unsigned remaining : 11;
    } state;
    char beforeActorFlags[0x2d0 - 0x134];
    uint32_t flags;
    bool IsEssential() const { return (flags >> 26) & 1; }
    char beforeCurrentProcess[0x300 - 0x2d4];
    AIProcess* currentProcess;
    char beforeRace[0x418 - 0x308];
    TESRace* race;
};

class PlayerCharacter : public Actor {
public:
    void UpdateLowHealthIMod(float);
};

namespace TESAudio {
void UpdatePlayerHeartbeatSound(float);
}

extern "C" Actor* DAT_1459d6fd0;
extern "C" PlayerCharacter* DAT_145aa4388;
extern "C" const float DAT_142c48d60;
extern "C" const float DAT_14372bac0;
extern "C" float FUN_140e2a1d0(const AIProcess*);
extern "C" void FUN_140e2a1e0(AIProcess*, float);

// src: PC_PDB_2019 0x140df7ac0
void Actor::HealthModifiedCallback(Actor* actor, const ActorValueInfo& info, float oldHealth, float delta, Actor*)
{
    CheckActorValueDamaged(actor, info, oldHealth, delta);
    if (actor->state.life == kBleedout) {
        actor->HandleBleedoutHealthModification(oldHealth, delta);
    } else if (actor->state.life == kEssentialDown && delta > 0.0f && oldHealth + delta >= DAT_142c48d60 &&
               actor->IsEssential() && !(FUN_140e2a1d0(actor->currentProcess) > 0.0f)) {
        FUN_140e2a1e0(actor->currentProcess, DAT_14372bac0);
    }

    const float thresholdRatio = actor->race->injuredHealthThreshold;
    const ActorValueInfo& health = *ActorValue::QInstance().health;
    const float maxHealth = actor->GetPermanentActorValue(health);
    if (thresholdRatio > 0.0f) {
        const float threshold = maxHealth * thresholdRatio;
        if (threshold >= oldHealth && !(threshold >= oldHealth + delta))
            actor->SetInjured(false);
        else if (!(oldHealth <= threshold) && threshold >= oldHealth + delta)
            actor->SetInjured(true);
    }
    if (actor == DAT_1459d6fd0 && maxHealth > 0.0f) {
        const float healthRatio = (oldHealth + delta) / maxHealth;
        TESAudio::UpdatePlayerHeartbeatSound(healthRatio);
        DAT_145aa4388->UpdateLowHealthIMod(healthRatio);
    }
    actor->NotifyOfActorValueChanged(info);
}
}   // namespace f4m_140df7ac0

// @f4 0x140df7c40
namespace f4m_140df7c40 {
void FUN_140df9500();
unsigned __int64 FUN_140df8a30(unsigned __int64, unsigned __int64);
unsigned char FUN_1409cc980(unsigned __int64);
void FUN_1409cbf70(unsigned __int64, float, float);

void FUN_140df7c40(unsigned __int64 auiArg0, unsigned __int64 auiArg1, float afArg2, float afArg3)
{
	FUN_140df9500();
	unsigned __int64 r1 = FUN_140df8a30(auiArg0, auiArg1);
	unsigned __int64 v0 = r1;
	unsigned char r2 = FUN_1409cc980(auiArg0);
	if ((unsigned char)r2)
	{
	unsigned __int64 v1 = r2;
	FUN_1409cbf70(auiArg0, afArg2, afArg3);
	}
}
}   // namespace f4m_140df7c40

// @f4 0x140df7cb0
namespace f4m_140df7cb0 {
// src: PC_PDB_2019 0x140df7cb0 (Game/AI/Actor_ActorValueOwner.cpp)

class ActorValueInfo;

class ActorValue
{
public:
    char pad000[0x120];
    ActorValueInfo* pRightItemCharge;       // 120
    char pad128[0x200 - 0x128];
    ActorValueInfo* pLeftItemCharge;        // 200
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class MagicItem
{
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008(); virtual void Unk009();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048(); virtual void Unk049();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103(); virtual void Unk104();
    virtual int GetCastingType() const;     // slot 105 (+0x348)
};

class MagicCaster
{
public:
    virtual ~MagicCaster();

    char pad008[0x28 - 0x8];
    MagicItem* pCurrentSpell;               // 28

    void InterruptCast(bool abRefund);
};

class Actor
{
public:
    virtual void Unk000(); virtual void Unk001(); virtual void Unk002(); virtual void Unk003(); virtual void Unk004();
    virtual void Unk005(); virtual void Unk006(); virtual void Unk007(); virtual void Unk008(); virtual void Unk009();
    virtual void Unk010(); virtual void Unk011(); virtual void Unk012(); virtual void Unk013(); virtual void Unk014();
    virtual void Unk015(); virtual void Unk016(); virtual void Unk017(); virtual void Unk018(); virtual void Unk019();
    virtual void Unk020(); virtual void Unk021(); virtual void Unk022(); virtual void Unk023(); virtual void Unk024();
    virtual void Unk025(); virtual void Unk026(); virtual void Unk027(); virtual void Unk028(); virtual void Unk029();
    virtual void Unk030(); virtual void Unk031(); virtual void Unk032(); virtual void Unk033(); virtual void Unk034();
    virtual void Unk035(); virtual void Unk036(); virtual void Unk037(); virtual void Unk038(); virtual void Unk039();
    virtual void Unk040(); virtual void Unk041(); virtual void Unk042(); virtual void Unk043(); virtual void Unk044();
    virtual void Unk045(); virtual void Unk046(); virtual void Unk047(); virtual void Unk048(); virtual void Unk049();
    virtual void Unk050(); virtual void Unk051(); virtual void Unk052(); virtual void Unk053(); virtual void Unk054();
    virtual void Unk055(); virtual void Unk056(); virtual void Unk057(); virtual void Unk058(); virtual void Unk059();
    virtual void Unk060(); virtual void Unk061(); virtual void Unk062(); virtual void Unk063(); virtual void Unk064();
    virtual void Unk065(); virtual void Unk066(); virtual void Unk067(); virtual void Unk068(); virtual void Unk069();
    virtual void Unk070(); virtual void Unk071(); virtual void Unk072(); virtual void Unk073(); virtual void Unk074();
    virtual void Unk075(); virtual void Unk076(); virtual void Unk077(); virtual void Unk078(); virtual void Unk079();
    virtual void Unk080(); virtual void Unk081(); virtual void Unk082(); virtual void Unk083(); virtual void Unk084();
    virtual void Unk085(); virtual void Unk086(); virtual void Unk087(); virtual void Unk088(); virtual void Unk089();
    virtual void Unk090(); virtual void Unk091(); virtual void Unk092(); virtual void Unk093(); virtual void Unk094();
    virtual void Unk095(); virtual void Unk096(); virtual void Unk097(); virtual void Unk098(); virtual void Unk099();
    virtual void Unk100(); virtual void Unk101(); virtual void Unk102(); virtual void Unk103(); virtual void Unk104();
    virtual void Unk105(); virtual void Unk106(); virtual void Unk107(); virtual void Unk108(); virtual void Unk109();
    virtual void Unk110(); virtual void Unk111(); virtual void Unk112(); virtual void Unk113(); virtual void Unk114();
    virtual void Unk115(); virtual void Unk116(); virtual void Unk117(); virtual void Unk118(); virtual void Unk119();
    virtual void Unk120(); virtual void Unk121(); virtual void Unk122(); virtual void Unk123();
    virtual MagicCaster* GetMagicCaster(int aeSource);   // slot 124 (+0x3e0)

    static void ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*);
};

void Actor::ItemChargeModifiedCallback(Actor* apActor, ActorValueInfo const& arInfo, float afOriginalValue, float afDelta, Actor*)
{
    if (apActor)
    {
        if (afOriginalValue > 0.0f && !(afOriginalValue + afDelta > 0.0f))
        {
            MagicCaster* pCaster = 0;
            if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pRightItemCharge)
                pCaster = apActor->GetMagicCaster(0);
            else if (&arInfo == BSTSingletonImplicit<ActorValue>::QInstance().pLeftItemCharge)
                pCaster = apActor->GetMagicCaster(1);
            if (pCaster && pCaster->pCurrentSpell && pCaster->pCurrentSpell->GetCastingType() == 2)
                pCaster->InterruptCast(false);
        }
    }
}
}   // namespace f4m_140df7cb0

// @f4 0x140df7d50
namespace f4m_140df7d50 {
void FUN_140df8a30(void*, void*);
void FUN_140df9500(void*, void*);

void FUN_140df7d50(void* apArg1, void* apArg2)
{
    FUN_140df9500(apArg1, apArg2);
    FUN_140df8a30(apArg1, apArg2);
}
}   // namespace f4m_140df7d50

// @f4 0x140df7fc0
namespace f4m_140df7fc0 {
void FUN_140ec1f40(char*, float, float);
void FUN_140df8a30(char*, char*);
extern char* DAT_1459d6fd0;
extern char* DAT_145aa4388;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140df7fc0(char* arg0, char* arg1, float arg2, float arg3)
{
    char* value1 = DAT_1459d6fd0;
    if (arg0 == value1) {
        char* value2 = DAT_145aa4388;
        FUN_140ec1f40(value2, arg2, arg3);
    }
    FUN_140df8a30(arg0, arg1);
}
}   // namespace f4m_140df7fc0
