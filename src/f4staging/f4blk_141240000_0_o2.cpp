// src/f4staging/f4blk_141240000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <float.h>
#include <stdint.h>

// @f4 0x141240070
namespace f4m_141240070 {
class AIProcess;
class ActorMover;
class BGSKeyword;
class BGSLocation;
class CombatController;
class MovementControllerNPC;
class TESFaction;
class TESPackage;

// src: PC_PDB_2019 (base class extents and Actor fields)
class TESObjectREFR : public TESForm {
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64;
};

class MagicTarget {
public:
    virtual ~MagicTarget();
    uint64_t : 64;
    uint64_t : 64;
};

// src: PC_PDB_2019 (ActorState base extent)
class ActorState {
public:
    virtual void unresolvedVfunc0();
    virtual void unresolvedVfunc1();
    virtual void unresolvedVfunc2();
    virtual void unresolvedVfunc3();
    virtual void unresolvedVfunc4();
    virtual void unresolvedVfunc5();
    virtual void unresolvedVfunc6();
    virtual float GetMovementSpeed() const;  // src: reasoned from the movement-speed threshold

private:
    uint32_t movementFlags;
    uint32_t actionFlags;
};

// src: reasoned partial layout for the race flags
class TESRace : public TESForm {
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    unsigned int raceFlags;

    bool UsesCrippledAttackCooldown() const  // src: reasoned from the cooldown calculation
    {
        return ((raceFlags >> 19) & 1u) != 0;
    }
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState {
    // Unmodeled event interfaces and event sources.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
    unsigned int m_uFlags;
    float fUpdateTargetTimer;
    NiPoint3 EditorLocCoord;
    NiPoint3 EditorLocRot;
    TESForm* pEditorLocForm;
    BGSLocation* pEditorLocation;
    AIProcess* pCurrentProcess;
    ActorMover* pActorMover;
    BGSKeyword* pSpeakingAnimArchType;
    MovementControllerNPC* spMovementController;
    TESPackage* pInitialPackage;
    CombatController* pCombatController;
    TESFaction* pVendorFaction;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    TESRace* pRace;
};

// src: RTTI (intrusive reference count and instance data types)
struct BSIntrusiveRefCounted {
    unsigned int refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pointer; }

private:
    T* pointer;
};

// src: reasoned from the weapon overrides and bolt charge time
class TESObjectWEAP : public TESForm {
public:
    struct RangedData {
        uint64_t : 64;
        float boltChargeTime;
    };

    struct InstanceData : public TBO_InstanceData {
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64;
        RangedData* rangedData;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
        uint64_t : 64; uint64_t : 64;
        unsigned int flags;

        bool HasChargingAttack() const
        {
            return (flags & (1u << 9)) != 0;
        }
    };

private:
    // Other weapon form components precede the default instance data.
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64; uint64_t : 64;
    uint64_t : 64; uint64_t : 64; uint64_t : 64;
public:
    InstanceData weaponData;

    float GetBoltChargeTime(const InstanceData* instanceData) const;

};

// src: PC_PDB_2019 (object instance layout and template)
class BGSObjectInstance {
public:
    TESForm* object;
    BSTSmartPointer<TBO_InstanceData> instanceData;
};

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance {
public:
    const T* GetObject() const { return static_cast<const T*>(object); }
    const typename T::InstanceData* GetInstanceData() const
    {
        return static_cast<const typename T::InstanceData*>(instanceData.get());
    }
};

class CombatAIFormulas {
public:
    static float CalcRangedGunCooldownTime(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
    static float CalcRangedModifiedOffensiveMult(Actor& actor);
    static float CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
    static float Interpolate(float value, float min, float mid, float max,
                             float minResult, float midResult, float maxResult);
};

class CombatFormulas {
public:
    static unsigned int GetNumCrippledAttackConditions(const Actor& actor);
};

namespace BSRandom {
    float Float(float min, float max);
}

float LerpByFactor(float factor, float max, float min);
float MapRangeClamped(float value, float min, float max, float minResult, float maxResult);

extern const float DAT_142c7f024;
extern const float DAT_142c48d60;

inline float TESObjectWEAP::GetBoltChargeTime(const InstanceData* instanceData) const
{
    float chargeTime = DAT_142c7f024;
    const RangedData* rangedData;
    if ((instanceData && (rangedData = instanceData->rangedData)) ||
        (rangedData = weaponData.rangedData)) {
        chargeTime = rangedData->boltChargeTime;
    }
    return chargeTime;
}

// src: PC_PDB_2019 (game settings)
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunChargeCooldownTimeMult;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledMultipleTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownCrippledSingleTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedThreshold;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMax;
extern SettingT<GameSettingCollection> fCombatRangedGunMovementSpeedMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownMovementSpeedMultMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeVarianceMult;

// src: reasoned from the race gate and crippled attack count
// Q14: Keep the random draws in their respective return branches.
static inline float CalcCrippledCooldown(const Actor& actor)
{
    if (actor.pRace->UsesCrippledAttackCooldown()) {
        const unsigned int conditions = CombatFormulas::GetNumCrippledAttackConditions(actor);
        if (conditions > 1) {
            return BSRandom::Float(fCombatRangedGunCooldownCrippledMultipleTimeMin.uValue.f,
                                   fCombatRangedGunCooldownCrippledMultipleTimeMax.uValue.f);
        }
        if (conditions != 0) {
            return BSRandom::Float(fCombatRangedGunCooldownCrippledSingleTimeMin.uValue.f,
                                   fCombatRangedGunCooldownCrippledSingleTimeMax.uValue.f);
        }
    }
    return 0.0f;
}

// src: PC_PDB_2019 0x141240070
float CombatAIFormulas::CalcRangedGunCooldownTime(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon)
{
    const float offense = CalcRangedModifiedOffensiveMult(*apActor);
    const float maxCooldown = LerpByFactor(offense, fCombatRangedGunCooldownTimeMax.uValue.f,
                                         fCombatRangedGunCooldownTimeMin.uValue.f);
    const float cooldown = BSRandom::Float(0.0f, BSRandom::Float(0.0f, maxCooldown));

    const TESObjectWEAP::InstanceData* instanceData = arWeapon.GetInstanceData();
    // Q14: Select the charging-attack flag separately in each branch.
    bool usesChargingAttack;
    if (instanceData) {
        usesChargingAttack = instanceData->HasChargingAttack();
    } else {
        usesChargingAttack = arWeapon.GetObject()->weaponData.HasChargingAttack();
    }

    float chargeCooldown;
    if (usesChargingAttack) {
        const TESObjectWEAP* weapon = arWeapon.GetObject();
        const float chargeTime = weapon->GetBoltChargeTime(arWeapon.GetInstanceData());
        chargeCooldown = fCombatRangedGunChargeCooldownTimeMult.uValue.f * chargeTime;
    } else {
        chargeCooldown = 0.0f;
    }

    const float recoil = CalcRangedGunRecoil(apActor, arWeapon);
    const float recoilCooldown = Interpolate(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
        fCombatRangedGunAutomaticRecoilMid.uValue.f, fCombatRangedGunAutomaticRecoilMax.uValue.f,
        fCombatRangedGunCooldownRecoilTimeMax.uValue.f, fCombatRangedGunCooldownRecoilTimeMid.uValue.f,
        fCombatRangedGunCooldownRecoilTimeMin.uValue.f);
    float totalCooldown = recoilCooldown + (chargeCooldown + cooldown);

    totalCooldown += CalcCrippledCooldown(*apActor);

    const float movementSpeed = apActor->GetMovementSpeed();
    float movementMultiplier = 0.0f;
    if (movementSpeed >= fCombatRangedGunMovementSpeedThreshold.uValue.f) {
        const float minMultiplier = fCombatRangedGunCooldownMovementSpeedMultMin.uValue.f;
        const float maxMultiplier = MapRangeClamped(movementSpeed, fCombatRangedGunMovementSpeedMin.uValue.f,
            fCombatRangedGunMovementSpeedMax.uValue.f, minMultiplier, fCombatRangedGunCooldownMovementSpeedMultMax.uValue.f);
        movementMultiplier = BSRandom::Float(minMultiplier, maxMultiplier);
    }

    const float variance = fCombatRangedGunCooldownTimeVarianceMult.uValue.f;
    return (BSRandom::Float(-variance, variance) + DAT_142c48d60 + movementMultiplier) * totalCooldown;
}
}   // namespace f4m_141240070

// @f4 0x1412402a0
namespace f4m_1412402a0 {
// src: the shared symbol map (settings named by their keys in the game's data)
extern SettingT<GameSettingCollection> fAimModelRecoilMaxDegMultipleCrippledLimbMult;
extern SettingT<GameSettingCollection> fAimModelRecoilMaxDegSingleCrippledLimbMult;

class BGSAimModel {
public:
    uint8_t pad000[0x40];
    float fRecoilMaxDegPerShot;   // +0x40
    uint8_t pad044[4];
    float fRecoilHipMult;         // +0x48
};

class TESRace {
public:
    uint8_t pad000[0x1D8];
    uint32_t uiFlags;   // +0x1D8
};

class Actor {
public:
    bool IsInSittingSleepingState(bool includeTransitions);
    uint32_t GetWeaponState() const { return (uiActorState >> 14) & 0xF; }
    // True in weapon states 6 and 8.
    bool IsSighted() const { return ((GetWeaponState() - 6) & ~2u) == 0; }

    uint8_t pad000[0x134];
    uint32_t uiActorState;   // +0x134
    uint8_t pad138[0x2E0];
    TESRace* pRace;          // +0x418
};

class CombatFormulas {
public:
    static uint32_t GetNumCrippledAttackConditions(const Actor& actor);
};

class TESObjectWEAP {
public:
    struct InstanceData {
        bool IsAutomatic() const { return (uiFlags >> 15) & 1; }
        uint8_t pad000[0x88];
        BGSAimModel* pAimModel;   // +0x88
        uint8_t pad090[0x80];
        uint32_t uiFlags;         // +0x110
    };

    float GetShotsPerSecond(const InstanceData* instance) const;

    uint8_t pad000[0x198];
    InstanceData WeaponData;   // +0x198
};

template <class T>
class BGSObjectInstanceT {
public:
    BGSAimModel* GetAimModel() const { return pInstanceData ? pInstanceData->pAimModel : pObject->WeaponData.pAimModel; }
    bool IsAutomatic() const { return pInstanceData ? pInstanceData->IsAutomatic() : pObject->WeaponData.IsAutomatic(); }
    T* pObject;                            // +0x00
    typename T::InstanceData* pInstanceData;   // +0x08
};

class CombatAIFormulas {
public:
    static float CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon);
};

// src: the shared symbol map (name and signature)
float CombatAIFormulas::CalcRangedGunRecoil(Actor* actor, const BGSObjectInstanceT<TESObjectWEAP>& weapon)
{
    const BGSAimModel* pAimModel = weapon.GetAimModel();
    if (!pAimModel || actor->IsInSittingSleepingState(true))
        return 0.0f;

    float crippledMult;
    if ((uint8_t)(actor->pRace->uiFlags >> 19) & 1) {
        const uint32_t crippled = CombatFormulas::GetNumCrippledAttackConditions(*actor);
        if (crippled > 1)
            crippledMult = fAimModelRecoilMaxDegMultipleCrippledLimbMult.uValue.f;
        else if (crippled != 0)
            crippledMult = fAimModelRecoilMaxDegSingleCrippledLimbMult.uValue.f;
        else
            crippledMult = 1.0f;
    } else {
        crippledMult = 1.0f;
    }
    const float recoil = crippledMult * pAimModel->fRecoilMaxDegPerShot;

    const float stanceMult = actor->IsSighted() ? 1.0f : pAimModel->fRecoilHipMult;

    float rate = 1.0f;
    if (weapon.IsAutomatic())
        rate = weapon.pObject->GetShotsPerSecond(weapon.pInstanceData);

    return stanceMult * recoil * rate;
}
}   // namespace f4m_1412402a0

// @f4 0x141240610
namespace f4m_141240610 {
extern "C" float FUN_14123b870();
extern "C" void FUN_14123ba90(float, float, float, float);

extern float DAT_14371e110;
extern float DAT_14371e128;
extern float DAT_14371e140;

void FUN_141240610()
{
    FUN_14123ba90(FUN_14123b870(), DAT_14371e110, DAT_14371e128, DAT_14371e140);
}
}   // namespace f4m_141240610

// @f4 0x141240640
namespace f4m_141240640 {
class Actor_141240640;

// What the visit callback captures: the actor and the running minimum.
struct MinimumCaptures_141240640
{
    Actor_141240640** actor;
    float* minimum;
};

struct MinimumVisitor_141240640
{
    MinimumCaptures_141240640* captures;
};

extern float DAT_142c48d68;     // FLT_MAX

void FUN_141241030(void* manager, char type, MinimumVisitor_141240640* visitor);

class Actor_141240640
{
public:
    char pad000[0x300];
    void* manager;              // 0x300
};

// The smallest value the visitor finds among the manager's type-0x2B entries (FLT_MAX when none).
float FUN_141240640(Actor_141240640* actor)
{
    float minimum = DAT_142c48d68;
    MinimumCaptures_141240640 captures = { &actor, &minimum };
    void* manager = actor->manager;
    MinimumVisitor_141240640 visitor = { &captures };
    FUN_141241030(manager, 0x2B, &visitor);
    return minimum;
}
}   // namespace f4m_141240640

// @f4 0x1412406a0
namespace f4m_1412406a0 {
class Actor;
class BGSEquipIndex {
public:
  unsigned iIndex;
};
extern const float DAT_142c7f024;
class TESObjectWEAP {
public:
  struct RangedData {
    char projectileData[8];
    float chargeTime;
  };
  struct InstanceData {
    char equipment[0x98];
    RangedData *pRangedData;
    char targeting[0x28];
    float fSpeed;
    char handling[0xc];
    float fAttackDelaySec;
    char firing[0x34];
    unsigned uiFlags;
    char damage[0x1c];
    unsigned short usAmmoCapacity;
    bool HasFlag(unsigned bit) const { return ((uiFlags >> bit) & 1) != 0; }
  };
  char components[0x198];
  InstanceData WeaponData;
  float ChargeTime(const InstanceData *data) const {
    float result = DAT_142c7f024;
    if (data && data->pRangedData)
      return data->pRangedData->chargeTime;
    if (WeaponData.pRangedData)
      return WeaponData.pRangedData->chargeTime;
    return result;
  }
};
template <class T> class BGSObjectInstanceT {
public:
  T *pObject;
  typename T::InstanceData *spInstanceData;
  unsigned short Capacity() const {
    return spInstanceData ? spInstanceData->usAmmoCapacity
                          : pObject->WeaponData.usAmmoCapacity;
  }
  bool HasFlag(unsigned bit) const {
    return spInstanceData ? spInstanceData->HasFlag(bit)
                          : pObject->WeaponData.HasFlag(bit);
  }
};
typedef BGSObjectInstanceT<TESObjectWEAP> Weapon;
extern unsigned FUN_140d8ea40(const Actor *, BGSEquipIndex);
extern float FUN_1412402a0(Actor *, const Weapon &);
extern float FUN_14123bad0(float, float, float, float, float, float, float);
extern float FUN_14123f570(Actor &);
extern float FUN_14123ba30(float, float, float);
extern float FUN_14034d0b0(const TESObjectWEAP *,
                           const TESObjectWEAP::InstanceData *);
extern float FUN_14123ba50(float, float, float, float, float);
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMid;
extern SettingT<GameSettingCollection> fCombatRangedGunAutomaticRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunBurstFireTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMid;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunCooldownTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitRecoilTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMax;
extern SettingT<GameSettingCollection> fCombatRangedGunFireWaitTimeMin;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMax;
extern SettingT<GameSettingCollection> fCombatRangedGunSemiAutoRecoilMin;
extern SettingT<GameSettingCollection> fCombatRangedGunShotTime;
class CombatAIFormulas {
public:
  static float CalcTimeUntilReload(Actor *, const Weapon &, BGSEquipIndex);
};

// src: PC_PDB_2019 0x1412406a0
float CombatAIFormulas::CalcTimeUntilReload(Actor *apActor,
                                            const Weapon &arWeapon,
                                            BGSEquipIndex aEquipIndex) {
  float time = FLT_MAX;
  if (arWeapon.Capacity()) {
    unsigned rounds;
    if (arWeapon.HasFlag(3)) {
      unsigned available = FUN_140d8ea40(apActor, aEquipIndex);
      rounds = available < 1 ? available : 1;
    } else {
      rounds = FUN_140d8ea40(apActor, aEquipIndex);
    }
    float recoil = FUN_1412402a0(apActor, arWeapon);
    if (arWeapon.HasFlag(15)) {
      float burst =
          FUN_14123bad0(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                        fCombatRangedGunAutomaticRecoilMid.uValue.f,
                        fCombatRangedGunAutomaticRecoilMax.uValue.f,
                        fCombatRangedGunBurstFireTimeMax.uValue.f,
                        fCombatRangedGunBurstFireTimeMid.uValue.f,
                        fCombatRangedGunBurstFireTimeMin.uValue.f);
      float offense = FUN_14123f570(*apActor);
      float cooldown =
          FUN_14123ba30(offense, fCombatRangedGunCooldownTimeMax.uValue.f,
                        fCombatRangedGunCooldownTimeMin.uValue.f) *
          0.25f;
      float recoilTime =
          FUN_14123bad0(recoil, fCombatRangedGunAutomaticRecoilMin.uValue.f,
                        fCombatRangedGunAutomaticRecoilMid.uValue.f,
                        fCombatRangedGunAutomaticRecoilMax.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMax.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMid.uValue.f,
                        fCombatRangedGunCooldownRecoilTimeMin.uValue.f);
      const TESObjectWEAP *object = arWeapon.pObject;
      float shots = FUN_14034d0b0(object, arWeapon.spInstanceData);
      float volleys = rounds / (shots * burst);
      float cycle = recoilTime + cooldown + burst;
      time = volleys * cycle;
    } else {
      const TESObjectWEAP *weapon = arWeapon.pObject;
      float chargeTime = weapon->ChargeTime(arWeapon.spInstanceData);
      float chargeSpeed = arWeapon.spInstanceData
                              ? arWeapon.spInstanceData->fSpeed
                              : weapon->WeaponData.fSpeed;
      float attackDelay, speed;
      if (arWeapon.spInstanceData) {
        attackDelay = arWeapon.spInstanceData->fAttackDelaySec;
        speed = arWeapon.spInstanceData->fSpeed;
      } else {
        attackDelay = weapon->WeaponData.fAttackDelaySec;
        speed = weapon->WeaponData.fSpeed;
      }
      chargeTime /= chargeSpeed;
      attackDelay /= speed;
      float shotTime = attackDelay > chargeTime ? attackDelay : chargeTime;
      shotTime = shotTime > fCombatRangedGunShotTime.uValue.f
                     ? shotTime
                     : fCombatRangedGunShotTime.uValue.f;
      float wait = FUN_14123ba30(FUN_14123f570(*apActor),
                                 fCombatRangedGunFireWaitTimeMax.uValue.f,
                                 fCombatRangedGunFireWaitTimeMin.uValue.f);
      float recoilWait =
          FUN_14123ba50(recoil, fCombatRangedGunSemiAutoRecoilMin.uValue.f,
                        fCombatRangedGunSemiAutoRecoilMax.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMin.uValue.f,
                        fCombatRangedGunFireWaitRecoilTimeMax.uValue.f);
      time = (recoilWait + (wait * 0.25f + shotTime)) * rounds;
    }
  }
  return time;
}
}   // namespace f4m_1412406a0

// @f4 0x1412409d0
namespace f4m_1412409d0 {
extern float DAT_14371e3c8;
extern float DAT_14371e3e0;

float LerpByFactor(float, float, float);
float FUN_14123b7b0();

float FUN_1412409d0()
{
    return LerpByFactor(FUN_14123b7b0(), DAT_14371e3c8, DAT_14371e3e0);
}
}   // namespace f4m_1412409d0

// @f4 0x141240a00
namespace f4m_141240a00 {
extern float DAT_14371e500;
extern float DAT_14371e518;

float LerpByFactor(float, float, float);
float FUN_14123b7b0();

float FUN_141240a00()
{
    return LerpByFactor(FUN_14123b7b0(), DAT_14371e500, DAT_14371e518);
}
}   // namespace f4m_141240a00

// @f4 0x141240a40
namespace f4m_141240a40 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141240a40(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_141240a40

// @f4 0x141240a70
namespace f4m_141240a70 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_141240a70(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_141240a70

// @f4 0x141240a90
namespace f4m_141240a90 {
struct Target_141240a90
{
    char pad000[0xc0];
    uint32_t flags;             // 0xc0
    bool IsFlagSet() const { return (flags >> 12) & 1; }
};

struct Source_141240a90
{
    char pad000[0x200];
    void* defaultValue;         // 0x200
};

struct Provider_141240a90
{
    char pad000[0x68];
    void* value;                // 0x68
};

struct Holder_141240a90
{
    void* GetValue() const { Provider_141240a90* p = provider; if (p) return p->value; return source->defaultValue; }
    Source_141240a90* source;       // 0x00
    Provider_141240a90* provider;   // 0x08
};

Target_141240a90* FUN_14034c870(Source_141240a90* source, void* value, Provider_141240a90* provider);

bool FUN_141240a90(Holder_141240a90* self, float amount)
{
    Target_141240a90* target = FUN_14034c870(self->source, self->GetValue(), self->provider);
    if (amount > 0.0f && (!target || !target->IsFlagSet()))
        return true;
    return false;
}
}   // namespace f4m_141240a90

// @f4 0x141240b80
namespace f4m_141240b80 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void FUN_140006840(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool FUN_141240b80(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        FUN_140006840((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141240b80

// @f4 0x141240c00
namespace f4m_141240c00 {
extern unsigned char* DAT_1438ccfd0;
void FUN_140006a20(void* apList, void* apObject, unsigned int auiValue);

bool FUN_141240c00(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		FUN_140006a20(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141240c00

// @f4 0x141240c90
namespace f4m_141240c90 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void FUN_140004050(void* database, void** handle);

bool FUN_141240c90(void*, void** handle)
{
    FUN_140004050(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141240c90

// @f4 0x141240cb0
namespace f4m_141240cb0 {
extern void* DAT_1438ccfd8;
void FUN_140004050(void* owner, void* entry);

bool FUN_141240cb0(void* entry)
{
    FUN_140004050(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_141240cb0

// @f4 0x141240d00
namespace f4m_141240d00 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry141240d00 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager141240d00 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager141240d00* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void FUN_1400041b0(void* list, Entry141240d00* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_141240d00(void* context, Entry141240d00** item)
{
    EntryManager141240d00* manager = DAT_1438ccfd0;
    Entry141240d00* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_1400041b0(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_141240d00

// @f4 0x141240d50
namespace f4m_141240d50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void FUN_1400041b0(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_141240d50(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_1400041b0(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_141240d50

// @f4 0x141240df0
namespace f4m_141240df0 {
struct EntryFilter141240df0 { const uint8_t* acceptedType; void** receiver; };
void FUN_140011500(void* receiver, const void* const* entry);

int FUN_141240df0(const EntryFilter141240df0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        FUN_140011500(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_141240df0

// @f4 0x141240e30
namespace f4m_141240e30 {
void FUN_1400115b0(void* object);

// Releases the object reached through a double indirection and reports success.
uint32_t FUN_141240e30(void*** handle)
{
    FUN_1400115b0(**handle);
    return 1;
}
}   // namespace f4m_141240e30

// @f4 0x141240ed0
namespace f4m_141240ed0 {
struct Form_141240ed0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141240ed0
{
    void* unk00;
};

void FUN_1400115b0(void* collector, Form_141240ed0** form);

struct Functor_141240ed0
{
    const uint8_t* formType;
    Collector_141240ed0** collector;

    uint32_t operator()(Form_141240ed0** form) const
    {
        if ((*form)->formType == *formType)
            FUN_1400115b0((*collector)->unk00, form);
        return 1;
    }
};

uint32_t FUN_141240ed0(Functor_141240ed0* self, Form_141240ed0** form)
{
    return (*self)(form);
}
}   // namespace f4m_141240ed0

// @f4 0x141240f30
namespace f4m_141240f30 {
// src: reasoned name. Per-entry callback: for entries whose form has the wanted form type, computes a value through FUN_1412406a0 and
// keeps the smallest one seen; always continues.

struct TESForm
{
    char unk00[0x1a];
    uint8_t formType;   // 1a
};

struct FormEntry
{
    TESForm* form;          // 00
    char unk08[0x18 - 0x08];
    uint32_t value;         // 18
};

struct Evaluator;
float FUN_1412406a0(Evaluator* evaluator, FormEntry* entry, uint32_t value);

struct MinimumState
{
    Evaluator** evaluator;
    float* minimum;
};

enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};

struct FormTypeMinimumFunctor
{
    const uint8_t* formType;
    MinimumState** state;

    ForEachResult operator()(FormEntry& entry);
};

ForEachResult FormTypeMinimumFunctor::operator()(FormEntry& entry)
{
    if (entry.form->formType == *formType) {
        MinimumState* s = *state;
        float value = FUN_1412406a0(*s->evaluator, &entry, entry.value);
        float current = *s->minimum;
        if (current >= value)
            current = value;
        *s->minimum = current;
    }
    return kContinue;
}
}   // namespace f4m_141240f30
