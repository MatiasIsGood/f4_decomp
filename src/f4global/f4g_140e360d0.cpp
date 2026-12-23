#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include <math.h>
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
template <class T> class NiPointer
{
  public:
    NiPointer() : m_pObject(nullptr)
    {
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *object)
    {
        if (m_pObject != object)
        {
            T *old = m_pObject;
            if (object)
                object->IncRefCount();
            m_pObject = object;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }
    T *m_pObject;
};

struct HandleEntry
{
    unsigned iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

// The mutable handle lookup clears a stale handle as well as the output pointer.
// @f4-second-body 0x14000ab60
bool FUN_14000ab60(ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut)
{
    const unsigned bits = aHandle.iBits;
    if (bits)
    {
        const unsigned index = bits & 0x1fffff;
        const unsigned age = bits & 0x3e00000;
        HandleEntry &entry = DAT_1438cd030[index];
        spSmartPointerOut = static_cast<TESObjectREFR *>(entry.spPointer.m_pObject);
        if (!(entry.iHandleEntryBits & 0x4000000) || (entry.iHandleEntryBits & 0x3e00000) != age ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != index)
        {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

class DoorTeleportData;
class TESWorldSpace;
class BSPathingAvoidNodeArray;
class PlayerCharacter : public Actor
{
  public:
    bool IsSleepingorResting();
    void InterruptSleep();
    unsigned char playerState[0xdfc - 0x490];
    bool bInsideMemoryHUDMode : 1;
    bool bXPSyncedWithHUDNotification : 1;
    bool bTravelUseDoor : 1;
    bool bTransporting : 1;
};

class TESPackage : public TESForm
{
  public:
    virtual bool IsActorAtLocation(Actor *, bool);
    virtual bool IsActorAtSecondLocation(Actor *, bool);
    virtual bool IsActorAtRefTarget(Actor *, int);
    virtual bool IsTargetAtLocation(Actor *, int);
    void SetNeverRun(TESObjectREFR *, bool);
    float GetPackageRadiusActorToRefTarget(Actor *, bool);
    unsigned iPackFlags;
    char cPackType;
    unsigned char packageData[0x58 - 0x25];
    int iDuration;
    unsigned char conditionsAndActions[0xc0 - 0x5c];
    int ePROCEDURE_TYPE;
};

struct ObjectstoAcquire
{
    ObjectRefHandle hRef;
    TESBoundObject *pObject;
    int iamount;
    int iWantValue;
    void *spExtra;
    int eType;
    bool bSteal;
    bool bKill;
};

// The reference dispatches the death query through primary virtual slot 192.
static inline bool IsDead(TESObjectREFR *ref, bool excludeEssential)
{
    struct Methods
    {
        void *preceding[192];
        bool (*IsDead)(TESObjectREFR *, bool);
    };
    return (*reinterpret_cast<Methods **>(ref))->IsDead(ref, excludeEssential);
}

struct ActorStateDispatch
{
    TESObjectREFR reference;
    MagicTarget magicTarget;
    ActorState state;
};

// The state query returns an integer in the secondary actor interface's slot 36.
static inline int GetSitSleepState(ActorState &actorState)
{
    ActorState *state = &actorState;
    struct Methods
    {
        void *preceding[36];
        int (*GetSitSleepState)(ActorState *);
    };
    return (*reinterpret_cast<Methods **>(state))->GetSitSleepState(state);
}
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_14371b438;
static inline bool HasFlag(unsigned flags, unsigned bit)
{
    return (flags >> bit) & 1;
}
static inline Actor *AsActor(TESObjectREFR *ref)
{
    return ref->cFormType == 0x41 ? static_cast<Actor *>(ref) : 0;
}
extern class TESPackage *FUN_140e2a710(AIProcess *self);
extern bool FUN_140daf7c0(Actor const *self);
extern bool FUN_140e6fe70(AIProcess *self, class Actor *apActor);
extern void FUN_140e2a800(AIProcess *self, class Actor *apActor, int ainumb);
extern class DoorTeleportData *FUN_14047fc20(TESObjectREFR const *self);
extern class NiPoint3 const &FUN_14047fc40(TESObjectREFR *self);
extern bool FUN_140daf860(Actor const *self);
extern void FUN_140e72ea0(AIProcess *self, class Actor *apActor);
extern class TESWorldSpace *FUN_14040f290(TESObjectREFR const *self);
extern bool FUN_140dae3f0(Actor *self, class NiPoint3 const &aGoalLocation, class TESObjectCELL *apCell,
                          class TESWorldSpace *apWorldSpace, float afTargetRadius,
                          class BSPathingAvoidNodeArray *apAvoidNodes);
extern int FUN_140d73dd0(Actor const *self);
extern void FUN_140e2b850(AIProcess *self, bool abFlag);
extern bool FUN_14040c750(TESObjectREFR *self, class TESObjectREFR *apActionRef,
                          class TESBoundObject *apObjecttoGet, int aiCount, bool abDefaultProcessingOnly,
                          bool abFromScript, bool abLooping);
extern void *FUN_140e33e70(ObjectstoAcquire *self, unsigned int deleteFlags);
extern void FUN_140e2a310(AIProcess *self);
extern bool FUN_140e3b430(AIProcess *self, class Actor *apActor, class Actor *apTarget, class Actor *apAlly);
static __forceinline float DistanceSquaredToDoor(TESObjectREFR *target, Actor *actor)
{
    const NiPoint3 &door = FUN_14047fc40(target);
    float dx = door.x - actor->data.Location.x;
    float dy = door.y - actor->data.Location.y;
    float dz = door.z - actor->data.Location.z;
    return dx * dx + dy * dy + dz * dz;
}
static __forceinline float DistanceToDoor(TESObjectREFR *target, Actor *actor)
{
    return sqrtf(DistanceSquaredToDoor(target, actor));
}

// AIProcess::ProcessActivateOneHour takes the process in the first argument register.
// The shared class declares only data members, so the receiver is explicit.
// src: PC_PDB_2019 0x140e360d0
bool ProcessActivateOneHour(AIProcess *process, Actor *apActor)
{
    if (process->pHigh)
    {
        TESPackage *pPackage = FUN_140e2a710(process);
        if (pPackage)
        {
            FUN_140daf7c0(apActor);
            NiPointer<TESObjectREFR> sptarget;
            FUN_14000ab60(process->hTarget, sptarget);
            if (!sptarget.m_pObject)
            {
                FUN_140e6fe70(process, apActor);
                FUN_14000ab60(process->hTarget, sptarget);
            }
            if (!sptarget.m_pObject)
            {
                FUN_140e2a800(process, apActor, 1);
            }
            else
            {

                TESObjectREFR *target = sptarget.m_pObject;
                if (IsDead(target, true) && !process->pAcquireObject)
                {
                    pPackage->SetNeverRun(target, true);
                    return false;
                }
                bool deleted = HasFlag(target->iFormFlags, 5);
                if (deleted || HasFlag(target->iFormFlags, 11))
                {
                    if (HasFlag(target->iFormFlags, 5))
                        pPackage->SetNeverRun(target, true);
                    FUN_140e2a800(process, apActor, 1);
                    return false;
                }
                if (pPackage->cPackType == 9 && !pPackage->IsTargetAtLocation(apActor, 300))
                    FUN_140e2a800(process, apActor, -1);
                DoorTeleportData *teleport = FUN_14047fc20(target);
                if (teleport)
                {
                    float d2 = DistanceSquaredToDoor(target, apActor);
                    float t2 = DAT_14371b438 * DAT_14371b438;
                    if (d2 < t2)
                        goto near1; // Continue at the shared activation test.
                    if (d2 > t2)
                        goto far1; // The actor must approach the target first.
                    goto near1;    // Continue at the shared activation test.
                }
                else if (pPackage->IsActorAtRefTarget(apActor, false))
                    goto near1; // Continue at the shared activation test.
            far1: {
                if (FUN_140daf860(apActor))
                    goto done; // Leave the activation scope and release the target.
                if (GetSitSleepState(reinterpret_cast<ActorStateDispatch &>(*apActor).state))
                    FUN_140e72ea0(process, apActor);
                NiPoint3 dest;
                if (!teleport)
                    dest = sptarget.m_pObject->data.Location;
                else
                    dest = FUN_14047fc40(target);
                TESObjectCELL *cell = sptarget.m_pObject->pParentCell;
                float radius = pPackage->GetPackageRadiusActorToRefTarget(apActor, false);
                FUN_140dae3f0(apActor, dest, cell, FUN_14040f290(target), radius, 0);
                if (FUN_140d73dd0(apActor) != 0)
                    return false;
                if (teleport)
                {
                    float d2 = DistanceSquaredToDoor(target, apActor);
                    float t2 = DAT_14371b438 * DAT_14371b438;
                    if (d2 < t2)
                        goto near1; // Continue at the shared activation test.
                    if (d2 > t2)
                        goto done; // Leave the activation scope and release the target.
                    goto near1;    // Continue at the shared activation test.
                }
                else if (!pPackage->IsActorAtRefTarget(apActor, false))
                    goto done; // Leave the activation scope and release the target.
            }
            near1: {
                if (FUN_140daf860(apActor) && HasFlag(pPackage->iPackFlags, 2))
                    goto done; // Leave the activation scope and release the target.
                Actor *targetActor = AsActor(target);
                if (!targetActor)
                {
                    FUN_140e2b850(process, true);
                    if (process->pAcquireObject)
                    {
                        FUN_14040c750(target, apActor, process->pAcquireObject->pObject,
                                      process->pAcquireObject->iamount, false, false, false);
                        --process->iNumberItemsActivate;
                        if (process->pAcquireObject)
                            FUN_140e33e70(process->pAcquireObject, 1);
                        process->pAcquireObject = 0;
                        FUN_140e2a310(process);
                        if (process->iNumberItemsActivate >= 1)
                            goto done; // Leave the activation scope and release the target.
                        if (pPackage->ePROCEDURE_TYPE == 0x18 && pPackage->iDuration == 0)
                            FUN_140e2a800(process, apActor, 2);
                        else
                            FUN_140e2a800(process, apActor, 1);
                        return true;
                    }
                    FUN_14040c750(target, apActor, 0, 1, false, false, false);
                    FUN_140e2a800(process, apActor, 1);
                    return true;
                }
                Actor *attacker = AsActor(sptarget.m_pObject);
                if (target == DAT_145aa4388 && DAT_145aa4388->IsSleepingorResting() &&
                    !DAT_145aa4388->bTransporting)
                {
                    DAT_145aa4388->InterruptSleep();
                    FUN_140e2a800(process, apActor, -2);
                    return false;
                }
                if (process->pAcquireObject)
                {
                    if (IsDead(target, false) || process->pAcquireObject->bSteal)
                    {
                        FUN_14040c750(target, apActor, process->pAcquireObject->pObject,
                                      process->pAcquireObject->iamount, false, false, false);
                        --process->iNumberItemsActivate;
                        if (process->pAcquireObject)
                            FUN_140e33e70(process->pAcquireObject, 1);
                        process->pAcquireObject = 0;
                        FUN_140e2a310(process);
                    }
                    else if (process->pAcquireObject->bKill)

                        FUN_140e3b430(process, apActor, attacker, 0);

                    if (process->iNumberItemsActivate <= 0)
                        FUN_140e2a800(process, apActor, 2);
                }
                else if (target != DAT_145aa4388)
                {
                    FUN_140e2a800(process, apActor, 2);
                    return false;
                }
            }

            done:;
            }
        }
    }
    else if (process->pMiddleHigh)
    {
        TESPackage *pPackage = FUN_140e2a710(process);
        NiPointer<TESObjectREFR> sptarget;
        FUN_14000ab60(process->hTarget, sptarget);
        if (!sptarget.m_pObject)
        {
            FUN_140e6fe70(process, apActor);
            FUN_14000ab60(process->hTarget, sptarget);
        }

        TESObjectREFR *target = sptarget.m_pObject;
        if (target && !HasFlag(target->iFormFlags, 5))
        {
            if (pPackage->cPackType == 9 && !pPackage->IsTargetAtLocation(apActor, 300))
                FUN_140e2a800(process, apActor, -1);
            DoorTeleportData *teleport = FUN_14047fc20(sptarget.m_pObject);
            if (teleport)
            {
                if (DistanceToDoor(sptarget.m_pObject, apActor) > 128.0f)
                    goto far2; // Use the same travel path for both location checks.
            }
            else if (!process->CurrentPackage.pPackage->IsActorAtRefTarget(apActor, false))
                goto far2; // Use the same travel path for both location checks.
            if (sptarget.m_pObject == DAT_145aa4388 && DAT_145aa4388->IsSleepingorResting() &&
                !DAT_145aa4388->bTransporting)
            {
                DAT_145aa4388->InterruptSleep();
                FUN_140e2a800(process, apActor, -2);
                return false;
            }
            {
                Actor *targetActor = AsActor(sptarget.m_pObject);
                if (!targetActor)
                {
                    FUN_140e2b850(process, true);
                    FUN_14040c750(sptarget.m_pObject, apActor, 0, 1, false, false, false);
                }
                else
                {
                    if (sptarget.m_pObject == DAT_145aa4388 && DAT_145aa4388->IsSleepingorResting() &&
                        !DAT_145aa4388->bTransporting)
                    {
                        DAT_145aa4388->InterruptSleep();
                        FUN_140e2a800(process, apActor, -1);
                        return false;
                    }
                    FUN_140e2b850(process, true);
                }
                FUN_140e2a800(process, apActor, 1);
                return true;
            }
        far2: {
            if (GetSitSleepState(reinterpret_cast<ActorStateDispatch &>(*apActor).state))
                FUN_140e72ea0(process, apActor);
            NiPoint3 dest;
            if (FUN_14047fc20(sptarget.m_pObject))
                dest = FUN_14047fc40(sptarget.m_pObject);
            else
                dest = sptarget.m_pObject->data.Location;
        }
        }
        else
        {
            FUN_140e2a800(process, apActor, 1);
        }
    }
    return false;
}
