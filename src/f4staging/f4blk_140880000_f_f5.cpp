// src/f4staging/f4blk_140880000_f_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AITimer.h"
#include "AITimeStamp.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiPointer.h"
#include <math.h>
#include <float.h>

// @f4 0x14088f050
namespace f4m_14088f050 {
// The states a gun can be in.  // src: PC_PDB_2019 GUN_STATE (enumerator names not in the facts)
enum GUN_STATE
{
    GUN_STATE_0 = 0,
    GUN_STATE_1 = 1,
    GUN_STATE_2 = 2,
    GUN_STATE_3 = 3,
    GUN_STATE_4 = 4,
    GUN_STATE_5 = 5,
    GUN_STATE_6 = 6,
    GUN_STATE_7 = 7,
    GUN_STATE_8 = 8
};

// The weapon slot a weapon is equipped in.  // src: PC_PDB_2019 BGSEquipIndex
struct BGSEquipIndex
{
    unsigned int uiIndex;
};

class BGSAimModel;
class CombatProjectileAimController;
class TESObjectWEAP;
class TBO_InstanceData;

// A form together with its instance data.  // src: PC_PDB_2019 BGSObjectInstanceT<TESObjectWEAP>
template <class T>
struct BGSObjectInstanceT
{
    T* pObject;                       // 0x0
    TBO_InstanceData* pInstanceData;  // 0x8
};

// The table of objects that handles point at.  // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// BSUntypedPointerHandle<21,5>::hNull
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

// Turns handles into objects.  // src: PC_PDB_2019 BSPointerHandleManagerInterface<Actor,HandleManager>, 0x140023870
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<T*>(spSmartPointerOut)->m_uiRefCount >> 11) != iIndex)
        {
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return static_cast<T*>(spSmartPointerOut) != nullptr;
}

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// A cached actor pointer together with the handle to resolve when it is null.
struct CombatHandlePtrProxy
{
    Actor* pObject;            // 0x0
    ActorHandle hObject;       // 0x8

    CombatHandlePtrProxy(const NiPointer<Actor>& aspObject, ActorHandle ahObject)
        : pObject(aspObject)
    {
        hObject.iBits = (aspObject ? static_cast<const ActorHandle&>(DAT_1438cce04) : ahObject).iBits;
    }
};

// Holds the resolved reference for the scope of the local.
struct CombatHandlePtr
{
    NiPointer<Actor> spObject;   // 0x0
    Actor* pObject;              // 0x8

    CombatHandlePtr(const CombatHandlePtrProxy& arProxy)
    {
        if (arProxy.hObject.iBits != 0)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
        {
            pObject = arProxy.pObject;
        }
    }
};

// The combat behaviour thread running on this thread; only two links of it are read here, by offset.
class CombatBehaviorThread;
extern "C" __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;


template <class T>
class CombatBehaviorContext
{
};

// src: PC_PDB_2019 CombatBehaviorContextGun (game/ai/combat/combatbehaviorrangedgun.h)
class CombatBehaviorContextGun : public CombatBehaviorContext<CombatBehaviorContextGun>
{
public:
    GUN_STATE GetDesiredGunState() const;

    AITimer TargetUpdateTimer;                                          // 0x00
    AITimer GunStateUpdateTimer;                                        // 0x08
    NiPointer<CombatProjectileAimController> spAimController;           // 0x10
    NiPointer<CombatProjectileAimController> spSuppressionAimController; // 0x18
    CombatProjectileAimController* pCurrentAimController;               // 0x20
    BGSObjectInstanceT<TESObjectWEAP> Weapon;                           // 0x28
    BGSEquipIndex EquipIndex;                                           // 0x38
};

// GetAngleDelta
float FUN_1406c7d90(float afAngle1, float afAngle2);
// Actor::GetLookAtHeading
float FUN_140dafdc0(Actor* apActor);
// Actor::GetAimHeading
float FUN_140db6ec0(Actor* apActor);
// Actor::GetActualAimHeading
float FUN_140db7530(Actor* apActor);
// Actor::GetAimModel
BGSAimModel* FUN_140e01600(Actor* apActor, BGSEquipIndex aEquipIndex);
// CombatUtilities::CalculateDistanceSquared
float FUN_1410b6a90(Actor* apActorA, Actor* apActorB);
// CombatPathUtilities::GetDesiredSpeed
int FUN_1411f8f90(Actor* apActor);

// Combat settings (float values) and constants.
extern float DAT_14371e020;        // heading limit in degrees, gun states 1-3
extern float DAT_14371e038;        // heading limit in degrees, other gun states
extern float DAT_14371e050;        // longest time since the target was last seen
extern float DAT_14371e068;        // distance limit, gun states 6 and 8
extern float DAT_14371e080;        // distance limit, other gun states
extern const float DAT_145a5ca78;  // DEG_1, one degree in radians
extern float DAT_145ac7a08;        // the AI timer's current time

// src: PC_PDB_2019 0x14088f050
GUN_STATE CombatBehaviorContextGun::GetDesiredGunState() const
{
    GUN_STATE eState = GUN_STATE_3;

    const char* pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
        reinterpret_cast<const char*>(DAT_146a8c8f0) + 0x158) + 0x68);
    CombatHandlePtr spattacker(CombatHandlePtrProxy(
        *reinterpret_cast<const NiPointer<Actor>*>(pController + 0x178),     // cached attacker
        *reinterpret_cast<const ActorHandle*>(pController + 0x68)));         // attacker handle

    Actor* pAttacker = spattacker.pObject;
    float fLookAtHeading = FUN_140dafdc0(pAttacker);
    if (fLookAtHeading < FLT_MAX)
    {
        float fAngle;
        if (pAttacker->nGunState - 1 <= 2)
        {
            float fAimAngle = fabsf(FUN_1406c7d90(FUN_140db6ec0(pAttacker), fLookAtHeading));
            float fActualAimAngle = fabsf(FUN_1406c7d90(FUN_140db7530(pAttacker), fLookAtHeading));
            fAngle = fActualAimAngle + (fabsf(fLookAtHeading) - fabsf(fLookAtHeading)) < fAimAngle ? fActualAimAngle : fAimAngle;
        }
        else
        {
            fAngle = fabsf(FUN_1406c7d90(FUN_140db6ec0(pAttacker), fLookAtHeading));
        }

        float fMaxAngle = (pAttacker->nGunState - 1 <= 2 ? DAT_14371e020 : DAT_14371e038) * DAT_145a5ca78;
        if (!(fAngle > fMaxAngle))
        {
            eState = GUN_STATE_5;
            pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
                reinterpret_cast<const char*>(DAT_146a8c8f0) + 0x158) + 0x68);
            const char* pCombatState = *reinterpret_cast<char* const*>(pController + 0x48);
            AITimeStamp kTargetLastSeen = *reinterpret_cast<const AITimeStamp*>(pCombatState + 0x48);
            if (DAT_145ac7a08 - kTargetLastSeen.fTimeStamp < DAT_14371e050)
            {
                const BGSAimModel* pAimModel = FUN_140e01600(pAttacker, EquipIndex);
                if (pAimModel != nullptr
                    && !(1.0f > *reinterpret_cast<const float*>(reinterpret_cast<const char*>(pAimModel) + 0x28)))
                {
                    pController = *reinterpret_cast<char* const*>(*reinterpret_cast<char* const*>(
                        reinterpret_cast<const char*>(DAT_146a8c8f0) + 0x158) + 0x68);
                    CombatHandlePtr sptarget(CombatHandlePtrProxy(
                        *reinterpret_cast<const NiPointer<Actor>*>(pController + 0x180),   // cached target
                        *reinterpret_cast<const ActorHandle*>(pController + 0x6c)));       // target handle

                    const bool bSighted = pAttacker->nGunState == 6 || pAttacker->nGunState == 8;
                    float fDistance = bSighted ? DAT_14371e068 : DAT_14371e080;
                    if (FUN_1410b6a90(pAttacker, sptarget.pObject) > fDistance * fDistance)
                        eState = FUN_1411f8f90(pAttacker) < 4 ? GUN_STATE_6 : GUN_STATE_5;
                }
            }
        }
    }

    return eState;
}
}   // namespace f4m_14088f050
