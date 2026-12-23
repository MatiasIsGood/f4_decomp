// src/f4staging/f4blk_140e40000_6_f4_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x140e46aa0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140e46aa0 {
#define NIPOINT3_SPECIAL_MEMBERS

class TESForm;
class TESAmmo;
class BGSAttackData;
class MiddleLowProcessData;
class HighProcessData;

enum ACTOR_LOS_LOCATION
{
    LOS_LOCATION_EYE = 0,
};

class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    volatile long uiRefCount;
};

template <class T>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* get() const { return pObject; }

    T* pObject;
};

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
public:
    BGSObjectInstanceT(T* apObject, TBO_InstanceData* apInstanceData) : BGSObjectInstance(reinterpret_cast<TESForm*>(apObject), apInstanceData) {}

    T* GetObject() const { return reinterpret_cast<T*>(pObject); }
};

class BGSEquipIndex
{
public:
    BGSEquipIndex() {}

    uint32_t uiIndex;
};

class BGSProjectile
{
public:
    bool GetGravityDisabled() const { return (uiFlags >> 17) & 1; }

    char pad000[0xc0];
    uint32_t uiFlags;   // c0
    float fGravity;     // c4
    float fSpeed;       // c8
};

class TESObjectWEAP
{
public:
    struct InstanceData : public TBO_InstanceData
    {
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;

    bool IsMelee() const { int type = cWeaponType; return type >= -1 && type <= 6; }

    char pad000[0x2cf];
    signed char cWeaponType;   // 2cf
};

class NiAVObject
{
public:
    char pad000[0xa0];
    NiPoint3 kWorldTranslate;   // a0
};

class TESObjectREFR
{
public:
    char pad000[0xd0];
    NiPoint3 kLocation;   // d0
};

class Actor : public TESObjectREFR
{
public:
    BGSEquipIndex GetWeaponEquipIndex(const BGSObjectInstanceT<TESObjectWEAP>& arWeapon) const;
    BGSObjectInstanceT<TESObjectWEAP> GetCurrentWeapon(BGSEquipIndex aEquipIndex) const;
    TESAmmo* GetCurrentAmmo(BGSEquipIndex aEquipIndex) const;
    NiAVObject* GetFireNode(BGSEquipIndex aEquipIndex) const;
    void SetLookAtTarget(const NiPoint3& arPoint, float afTolerance, float afA, float afB);
};

class CombatUtilities
{
public:
    static NiPoint3 GetTargetAttackLocation(TESObjectREFR* apTarget, ACTOR_LOS_LOCATION aeLocation);
    static NiPoint3 GetProjectedPointForTarget(NiPoint3 akReleasePoint, TESObjectREFR* apTarget, float afSpeed, float afGravity, ACTOR_LOS_LOCATION aeLocation, bool abHighArc);
    static bool IsTargetWithinStrikeAngle(Actor* apActor, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afScale, float* apAngle, bool abFlag);
    static bool IsTargetWithinFiringArc(Actor* apActor, const NiPoint3& arReleasePoint, const NiPoint3& arTargetPoint, float afTolerance, float afArc);
};

class MiddleHighProcessData
{
public:
    char pad000[0x49b];
    bool bAimingAtTarget;   // 49b
};

extern float DAT_145c08da0;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern const float DAT_143794c9c;



class AIProcess
{
public:
    bool AimAtTarget(Actor* apActor, TESObjectREFR* apTarget, bool abHighArc, float afAngleTolerance, ACTOR_LOS_LOCATION aeAimLocation);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019
bool AIProcess::AimAtTarget(Actor* apActor, TESObjectREFR* apTarget, bool abHighArc, float afAngleTolerance, ACTOR_LOS_LOCATION aeAimLocation)
{
    if (!pHigh || !apTarget)
        return false;

    NiPoint3 targetPoint;
    targetPoint.x = DAT_145c08da0;
    targetPoint.y = DAT_145c08da4;
    targetPoint.z = DAT_145c08da8;

    BGSEquipIndex weaponEquipIndex = apActor->GetWeaponEquipIndex(BGSObjectInstanceT<TESObjectWEAP>(0, 0));
    BGSObjectInstanceT<TESObjectWEAP> weapon = apActor->GetCurrentWeapon(weaponEquipIndex);
    TESObjectWEAP* pweapon = weapon.GetObject();
    TESAmmo* pammo = apActor->GetCurrentAmmo(weaponEquipIndex);
    BGSProjectile* pprojectile = pweapon ? pweapon->GetProjectile(pammo, static_cast<const TESObjectWEAP::InstanceData*>(weapon.spInstanceData.get())) : 0;

    NiAVObject* pfireNode = apActor->GetFireNode(weaponEquipIndex);
    NiPoint3 releasePoint = pfireNode ? pfireNode->kWorldTranslate : apActor->kLocation;

    if (pprojectile)
    {
        float fspeed = (abHighArc ? 0.67f : 1.0f) * pprojectile->fSpeed;
        targetPoint = CombatUtilities::GetProjectedPointForTarget(NiPoint3(releasePoint.x, releasePoint.y, releasePoint.z), apTarget, fspeed, pprojectile->GetGravityDisabled() ? 1.0f : pprojectile->fGravity, aeAimLocation, abHighArc);
    }
    else
        targetPoint = CombatUtilities::GetTargetAttackLocation(apTarget, aeAimLocation);

    apActor->SetLookAtTarget(targetPoint, afAngleTolerance, 1.0f, 1.0f);
    pMiddleHigh->bAimingAtTarget = true;

    bool bresult;
    if (pweapon && !pweapon->IsMelee())
        bresult = CombatUtilities::IsTargetWithinFiringArc(apActor, releasePoint, targetPoint, afAngleTolerance, DAT_143794c9c);
    else
        bresult = CombatUtilities::IsTargetWithinStrikeAngle(apActor, apTarget, 0, 1.0f, 0, false);
    return bresult;
}
}   // namespace f4m_140e46aa0
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
