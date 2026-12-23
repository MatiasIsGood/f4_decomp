// src/f4staging/f4blk_140fe0000_0_f5_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <float.h>
#include <intrin.h>
#include "Actor.h"
#include "NiPoint3.h"
#include "NiTransform.h"

// @f4 0x140fe0090
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_140fe0090 {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject;
class TESAmmo;
class TESObjectWEAP;
class BGSProjectile;

template<class T> class NiPointer
{
public:
    T* m_pObject;   // 0x0
};

class NiAVObject
{
public:
    char pad_000[0x70];
    NiTransform m_kWorld;   // 0x70
};

// Instance data shared by object instances; intrusively reference counted (count at 0x08).
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

    long uiRefCount;    // 0x08
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>::Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Release(T* apPtr)
    {
        if (apPtr && _InterlockedDecrement(&apPtr->uiRefCount) == 0)
            delete apPtr;
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T,BSTSmartPointerIntrusiveRefCount>, the destructor)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* pPtr;   // 0x0
};

struct BGSObjectInstance
{
    TESObjectWEAP* pObject;   // 0x0
    BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount> spInstanceData;   // 0x8
};

template<class T> struct BGSObjectInstanceT : BGSObjectInstance
{
};

struct BGSEquipIndex
{
    unsigned int uiIndex;   // 0x0
};

class TESObjectWEAP
{
public:
    // src: PC_PDB_2019 (TESObjectWEAP::InstanceData; only the ammo is used here)
    struct InstanceData : public TBO_InstanceData
    {
        char pad_010[0x58];
        TESAmmo* pAmmo;     // 0x68
    };

    BGSProjectile* GetProjectile(const TESAmmo* apAmmo, const InstanceData* apInstanceData) const;   // 0x14034c870

    char pad_000[0x198];
    InstanceData WeaponData;    // 0x198, so its pAmmo is at 0x200
};

class BGSProjectile
{
public:
    struct ProjectileData
    {
        unsigned int iFlags;    // 0xc0
        float fGravity;         // 0xc4
        float fSpeed;           // 0xc8
    };
    // src: reasoned name (flag 0x20000 of the projectile data: grenade-style arc, computed with gravity 1)
    bool IsGrenadeArc() const { return ((Data.iFlags >> 17) & 1) != 0; }
    // src: reasoned name (the gravity an arc is computed with)
    float GetArcGravity() const { return IsGrenadeArc() ? 1.0f : Data.fGravity; }

    char pad_000[0xc0];
    ProjectileData Data;    // 0xc0
};

extern unsigned int DAT_1458e2998;   // the equip index of the player's current weapon
class PlayerCharacter : public Actor
{
};

extern TESObjectREFR* DAT_1459d6fd0;              // TESObjectREFR::pPlayerRefr
extern NiPointer<PlayerCharacter> DAT_145aa4388;   // pPlayer

NiAVObject* FUN_140e78520(AIProcess* process);   // src: PC_PDB_2019 (AIProcess::GetTorsoNode)
// The constructor and the Actor members below are called by address: the shared Actor.h does not declare them, so
// each takes its object (and its by-value result) as explicit parameters.
void FUN_1402f7b50(BGSObjectInstance* instance, void* object, TBO_InstanceData* instanceData);   // src: PC_PDB_2019 (BGSObjectInstance::BGSObjectInstance)
BGSEquipIndex* FUN_140dffdd0(Actor* actor, BGSEquipIndex* equipIndex, BGSObjectInstance* instance);   // src: PC_PDB_2019 (Actor::GetWeaponEquipIndex)
const NiPoint3* FUN_140dffad0(Actor* actor, NiPoint3* position, unsigned int equipIndex);   // src: PC_PDB_2019 (Actor::GetWeaponPosition)
void FUN_140dffd00(Actor* actor, BGSObjectInstanceT<TESObjectWEAP>* weapon, unsigned int equipIndex);   // src: PC_PDB_2019 (Actor::GetCurrentWeapon)
class CombatUtilities
{
public:
    static float FindAngleOfProjectile(NiPoint3 akToTarget, float afSpeed, float afGravity, bool abArc);   // 0x1410afb10
};

namespace MovementUtils
{
    float ComputeHeadingFromVector(const NiPoint3& arVector);   // 0x1424e9fa0
    float ComputePitchFromVector(const NiPoint3& arVector);     // 0x1424e9fc0
}
void FUN_140d720c0(Actor* actor, float heading);   // src: PC_PDB_2019 (Actor::SetHeading)
void FUN_140d982c0(Actor* actor, float pitch);     // src: PC_PDB_2019 (Actor::SetLooking)

class VATS
{
public:
    static void AimActorAtObject(Actor& arActor, NiPointer<NiAVObject>& aspObject, bool abMelee);
};

// src: PC_PDB_2019 0x140fe0090
void VATS::AimActorAtObject(Actor& arActor, NiPointer<NiAVObject>& aspObject, bool abMelee)
{
    if (aspObject.m_pObject != nullptr)
    {
        float x = arActor.data.Location.x;   // src: PDB 1.10.155
        float y = arActor.data.Location.y;   // src: PDB 1.10.155
        float z;
        if (abMelee)
        {
            AIProcess* pCurrentProcess = arActor.pCurrentProcess;   // src: PDB 1.10.155
            NiAVObject* pTorso = pCurrentProcess != nullptr ? FUN_140e78520(pCurrentProcess) : nullptr;
            if (pTorso != nullptr)
                z = pTorso->m_kWorld.m_Translate.z;
            else
                z = aspObject.m_pObject->m_kWorld.m_Translate.z;   // src: PDB 1.10.155
        }
        else
        {
            BGSObjectInstance instance;
            FUN_1402f7b50(&instance, nullptr, nullptr);
            BGSEquipIndex equipIndex;
            BGSEquipIndex* weaponEquipIndex = FUN_140dffdd0(&arActor, &equipIndex, &instance);
            NiPoint3 result;
            const NiPoint3* weaponPosition = FUN_140dffad0(&arActor, &result, weaponEquipIndex->uiIndex);
            z = weaponPosition->z;
        }
        NiPoint3 aimVec;
        float dz = aspObject.m_pObject->m_kWorld.m_Translate.z - z;
        float dy = aspObject.m_pObject->m_kWorld.m_Translate.y - y;
        float dx = aspObject.m_pObject->m_kWorld.m_Translate.x - x;
        aimVec.x = dx;
        aimVec.y = dy;
        aimVec.z = dz;
        float pitch = FLT_MAX;
        if (&arActor == DAT_1459d6fd0)
        {
            BGSObjectInstanceT<TESObjectWEAP> weap;
            FUN_140dffd00(DAT_145aa4388.m_pObject, &weap, DAT_1458e2998);
            if (weap.pObject != nullptr)
            {
                const TESObjectWEAP::InstanceData* pWeaponData = static_cast<const TESObjectWEAP::InstanceData*>(weap.spInstanceData.pPtr);
                TESAmmo* ammo = pWeaponData != nullptr ? pWeaponData->pAmmo : weap.pObject->WeaponData.pAmmo;
                BGSProjectile* projectile = weap.pObject->GetProjectile(ammo, pWeaponData);
                if (projectile != nullptr)
                {
                    // Q14: the game tests the flag once into a register (and cl,1), re-tests it for the gravity choice
                    // and compares the chosen gravity (comiss reg, 0); the two inline accessors give that form, a
                    // field test plus a raw gravity compare does not.
                    if (projectile->IsGrenadeArc() || projectile->GetArcGravity() > 0.0f)
                    {
                        float gravity = projectile->GetArcGravity();
                        float speed = projectile->Data.fSpeed;
                        pitch = -CombatUtilities::FindAngleOfProjectile(aimVec, speed, gravity, false);
                    }
                }
            }
        }
        float heading = MovementUtils::ComputeHeadingFromVector(aimVec);
        FUN_140d720c0(&arActor, heading);
        float lookingPitch = pitch;
        if (pitch == FLT_MAX)
            lookingPitch = -MovementUtils::ComputePitchFromVector(aimVec);
        FUN_140d982c0(&arActor, lookingPitch);
    }
}
}   // namespace f4m_140fe0090
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
