// src/f4staging/f4blk_140c60000_1_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <math.h>

// @f4 0x140c61110
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140c61110 {
#define NIPOINT3_SPECIAL_MEMBERS

class ActorValueInfo;
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo&) const;
    virtual float GetPermanentActorValue(const ActorValueInfo&) const;
    virtual float GetBaseActorValue(const ActorValueInfo&) const;
    virtual void SetBaseActorValue(const ActorValueInfo&, float);
    virtual void ModBaseActorValue(const ActorValueInfo&, float);
    virtual void ModActorValue(unsigned, const ActorValueInfo&, float);
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
class bhkCharacterController {
public:
    void SetVelocityModifier(const NiPoint3A&, float);
    float GetFallDistance() const;
    void GetPosition(NiPoint3&) const;
    char controllerState[0x328];
    float fFallStartHeight;
};
class Actor {
public:
    char referenceState[0x58];
    ActorValueOwner actorValues;
    bhkCharacterController* GetCharController() const;
};
class ActorValue {
public:
    ActorValueInfo* pABSORB_CHANCE;
    ActorValueInfo* pACTION_POINTS;
    ActorValueInfo* actorValues[48];
    ActorValueInfo* pPOWER_ARMOR_BATTERY;
};
template<class T> class BSTSingletonImplicit { public: static T& QInstance(); };
namespace PowerArmor {
    bool QActorInPowerArmor(const Actor&);
    ActorValueInfo* GetBatteryDamageRateValue();
}
extern Actor* DAT_145aa4388;
extern const NiPoint3 DAT_145c08da0;
extern SettingT<GameSettingCollection> fJetpackTimeToSustained, fJetpackThrustInital, fJetpackThrustSustained;
extern SettingT<GameSettingCollection> fJetpackDrainIntial, fJetpackDrainSustained, fPowerArmorPowerDrainPerActionPoint;
class ActiveEffect {
public:
    float GetMagnitude() const;
    virtual ~ActiveEffect();
    char effectState[0x78];
    float fMagnitude;
    unsigned uiFlags, eConditionStatus;
    unsigned short usUniqueID;
    unsigned eCastingSource;
};
class ValueModifierEffect : public ActiveEffect {
protected:
    Actor* GetTarget();
    virtual void Update(float);
public:
    const ActorValueInfo* pWhichActorValue;
    float fLastAVDelta;
};
class JetpackEffect : public ValueModifierEffect {
    char inputAndMenuState[0x28];
    float fVelocityModAccumulated, fJetpackActiveTime;
    bool bJetpackThrustActive;
    void UpdateJetpack(float&);
public:
    void JetpackStop();
};

// src: PC_PDB_2019 0x140c61110
void JetpackEffect::UpdateJetpack(float& afTimeDelta) {
    Actor* actor = GetTarget();
    const ActorValueInfo& value = *pWhichActorValue;
    float current = actor->actorValues.GetActorValue(value);
    float percent = (current / actor->actorValues.GetPermanentActorValue(value)) * 100.0f;
    if (actor->actorValues.GetActorValue(*pWhichActorValue) < 0.0f)
        percent = 0.0f;

    float thrust = 0.0f, factor = 1.0f;
    if (bJetpackThrustActive) {
        if (fJetpackActiveTime < fJetpackTimeToSustained.uValue.f) {
            factor = (fJetpackTimeToSustained.uValue.f - fJetpackActiveTime) / fJetpackTimeToSustained.uValue.f;
            thrust = fJetpackThrustInital.uValue.f * factor + (1.0f - factor) * fJetpackThrustSustained.uValue.f;
        } else
            thrust = fJetpackThrustSustained.uValue.f;
        fJetpackActiveTime += afTimeDelta;
    }
    float drain = fJetpackActiveTime < fJetpackTimeToSustained.uValue.f
        ? fJetpackDrainIntial.uValue.f * factor + (1.0f-factor)*fJetpackDrainSustained.uValue.f
        : fJetpackDrainSustained.uValue.f;
    float baseDrain = drain;
    drain *= (actor->actorValues.GetPermanentActorValue(*pWhichActorValue) * 0.01f);
    if (PowerArmor::QActorInPowerArmor(*actor) && pWhichActorValue == BSTSingletonImplicit<ActorValue>::QInstance().pACTION_POINTS) {
        float damage = (drain-baseDrain)*fPowerArmorPowerDrainPerActionPoint.uValue.f*afTimeDelta;
        if (ActorValueInfo* rate = PowerArmor::GetBatteryDamageRateValue())
            damage *= DAT_145aa4388->actorValues.GetActorValue(*rate);
        Actor* player = DAT_145aa4388;
        const ActorValueInfo& battery = *BSTSingletonImplicit<ActorValue>::QInstance().pPOWER_ARMOR_BATTERY;
        player->actorValues.ModActorValue(2, battery, damage);
    }
    fMagnitude = -drain;
    ValueModifierEffect::Update(afTimeDelta);
    if (percent > 0.0f && actor->actorValues.GetActorValue(*pWhichActorValue) <= 0.0f)
        thrust *= fabsf(percent / (GetMagnitude() * afTimeDelta));

    bhkCharacterController* controller = actor->GetCharController();
    if (controller) {
        NiPoint3A vconPos;
        vconPos.x = DAT_145c08da0.x;
        vconPos.y = DAT_145c08da0.y;
        fVelocityModAccumulated += (thrust - 100.0f) * 6.8693333f * afTimeDelta;
        vconPos.z = fVelocityModAccumulated;
        controller->SetVelocityModifier(vconPos, afTimeDelta);
        if (fVelocityModAccumulated < 0.0f && controller->GetFallDistance() <= 0.0f) {
            vconPos.z = DAT_145c08da0.z;
            controller->GetPosition(vconPos);
            controller->fFallStartHeight = vconPos.z;
        }
    }
    if (actor->actorValues.GetActorValue(*pWhichActorValue) <= 0.0f)
        JetpackStop();
}
}   // namespace f4m_140c61110
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
