// src/f4staging/f4blk_140d90000_0_f5_mbsintrusiverefcounted.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "AIProcess.h"
#include "ActorValue.h"
#include "Actor.h"
#include "NiPointer.h"

// @f4 0x140d906e0
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
namespace f4m_140d906e0 {
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct BSHandleEntry
{
    unsigned uiEntryData;
    BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle& aHandle, NiPointer<Actor>& spSmartPointerOut)
{
    unsigned uiHandle = aHandle.iBits;
    if (uiHandle)
    {
        unsigned uiIndex = uiHandle & 0x1fffff;
        unsigned uiAge = uiHandle & 0x3e00000;
        BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
        spSmartPointerOut = static_cast<Actor*>(rEntry.pPointer);
        unsigned uiEntryData = rEntry.uiEntryData;
        if (!((uiEntryData >> 26) & 1) || (uiEntryData & 0x3e00000) != uiAge ||
            (spSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
            spSmartPointerOut = 0;
    }
    else
    {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut != 0;
}

class PlayerCharacter : public Actor
{
  public:
    char playerData[0xdfc - sizeof(Actor)];
    unsigned char otherFlags : 7;
    unsigned char bEscaping : 1;
};

class ActorKnowledge : public NiRefObject
{
  public:
    ActorHandle hOwner;
    ActorHandle hTarget;
    int eFactionFightReaction;
    AITimeStamp fShouldAttackTargetTimeStamp;
    char detectionData[0x48 - 0x20];
    int iFlags;
    void SetAttack(bool value)
    {
        if (value)
            iFlags |= 4;
        else
            iFlags &= ~4;
    }
};

struct ActorQueries
{
    void (*referenceMethods[126])();
    bool (*IsChild)(const Actor*);
    void (*actorMethods[127])();
    bool (*IsInCombat)(const Actor*);
};

static inline const ActorQueries& Queries(const Actor* actor)
{
    return **reinterpret_cast<const ActorQueries* const*>(actor);
}

static inline bool GetActorFlag(const Actor* actor, unsigned bit)
{
    return (*reinterpret_cast<const unsigned*>(actor->m_uFlags) >> bit) & 1;
}

static inline bool GetMoreFlag(const Actor* actor, unsigned bit)
{
    return (actor->uiFlags >> bit) & 1;
}

extern const ActorHandle DAT_1438cce04;
// GetCommandingActor writes the returned handle into the caller's second argument.
extern ActorHandle* FUN_140e77d60(const AIProcess* process, ActorHandle* result);
extern bool FUN_140e2cc60(const AIProcess* process);
extern ActorKnowledge* FUN_140e46390(AIProcess* process, Actor* apOwner, Actor* apTarget);

static inline NiPointer<Actor> GetCommandingActor(const Actor* actor)
{
    ActorHandle handle;
    if (actor->pCurrentProcess)
        FUN_140e77d60(actor->pCurrentProcess, &handle);
    else
        handle = DAT_1438cce04;
    NiPointer<Actor> result;
    FUN_140023870(handle, result);
    return result;
}

class TESFaction;
class TBO_InstanceData : public BSIntrusiveRefCounted
{
  public:
    virtual ~TBO_InstanceData();
};
class BGSObjectInstance
{
  public:
    TESForm* pObject;
    TBO_InstanceData* spInstanceData;
    BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
    ~BGSObjectInstance()
    {
        TBO_InstanceData* data = spInstanceData;
        if (data && !data->DecRef())
            delete data;
    }
};

extern bool FUN_140d96510(Actor* self);
extern bool FUN_140dff960(const Actor* self, Actor* apActor);
extern bool FUN_140ca6f90(Actor& arAggressor, const Actor& arTarget, bool& arAttack);
// Both reaction results are compared as signed 32-bit enum values.
extern int FUN_140f5de90(ActorKnowledge* self);
extern int FUN_140da3190(Actor* self, Actor* apActor, bool abIgnoreCrimeFaction);
extern bool FUN_140d97220(Actor* self);
extern TESFaction* FUN_140d7ed10(const Actor* self);
extern bool FUN_1405a60f0(TESFaction* self);
// The assistance result is compared as a 32-bit enum.
extern int FUN_140da37c0(Actor* self);
// The entry point selector is passed as a 32-bit enum.
extern bool FUN_140560d00(int aeEntryPoint, Actor* apActor, ...);
extern NiPointer<PlayerCharacter> pPlayer;
extern float DAT_145ac7a08;

static inline bool InProcess(const Actor* actor, int level)
{
    return (actor->pCurrentProcess ? (int)actor->pCurrentProcess->ucProcessLevel : -1) == level;
}

static inline ActorKnowledge* CreateKnowledge(Actor* owner, Actor* target)
{
    return owner->pCurrentProcess ? FUN_140e46390(owner->pCurrentProcess, owner, target) : 0;
}

// The shared Actor declaration omits this member. The recursive call passes the receiver first.
// src: PC_PDB_2019 0x140d906e0
bool GetShouldAttackActor(Actor* self, Actor* apActor, char acAttacked)
{
    ActorValueInfo* pAggressionInfo = ActorValue::QInstance().pAGGRESSION;
    int aggression = (int)self->GetActorValue(*pAggressionInfo);
    if (aggression == -1 || apActor == self)
        return false;
    Actor* pOwner = (GetActorFlag(self, 26) && !FUN_140d96510(self)) ? (PlayerCharacter*)pPlayer
                    : GetMoreFlag(self, 16)                          ? (Actor*)GetCommandingActor(self)
                                                                     : 0;
    AIProcess* playerProcess = pPlayer->pCurrentProcess;
    bool bEndAlarm = FUN_140e2cc60(playerProcess);
    if (pOwner)
    {
        if (!(apActor == pPlayer && !bEndAlarm &&
              ((GetActorFlag(self, 26) &&
                (GetMoreFlag(self, 11) || (FUN_140d96510(self) && aggression > 0))) ||
               (GetMoreFlag(self, 16) && GetMoreFlag(self, 11)))))
        {
            if (!Queries(apActor).IsInCombat(apActor))
                return false;
            if (Queries(apActor).IsChild(apActor))
                return false;
            if (!FUN_140dff960(apActor, pOwner) && !FUN_140dff960(apActor, self))
                return false;
        }
        return true;
    }
    {
        NiPointer<Actor> spowner = GetCommandingActor(apActor);
        Actor* pTargetOwner = GetActorFlag(apActor, 26) && !FUN_140d96510(apActor) ? (PlayerCharacter*)pPlayer
                                                                                   : (Actor*)spowner;
        if (pTargetOwner)
            return GetShouldAttackActor(self, pTargetOwner, acAttacked);
    }
    bool bAttack = false;
    if (!FUN_140ca6f90(*self, *apActor, bAttack))
    {
        ActorKnowledge* pKnowledge = InProcess(apActor, 0) ? CreateKnowledge(self, apActor) : 0;
        if (acAttacked == -1 && pKnowledge)
        {
            AITimeStamp time = pKnowledge->fShouldAttackTargetTimeStamp;
            if (time.fTimeStamp == DAT_145ac7a08)
                return (((unsigned)pKnowledge->iFlags >> 2) & 1) ? true : false;
        }
        int eReaction;
        if (pKnowledge)
        {
            eReaction = pKnowledge->eFactionFightReaction;
            if (eReaction == 4)
                eReaction = FUN_140f5de90(pKnowledge);
        }
        else
        {
            eReaction = FUN_140da3190(self, apActor, false);
        }
        bool bfight = acAttacked == 1;
        if (acAttacked == -1 && apActor != pPlayer && FUN_140dff960(apActor, self))
        {
            if (!FUN_140d97220(apActor))
                bfight = true;
        }
        if (apActor == pPlayer && !GetMoreFlag(apActor, 15))
        {
            if (GetActorFlag(self, 30))
            {
                if (pPlayer->bEscaping)
                    goto attack; // Escaping uses the shared positive decision.
                TESFaction* pFaction = FUN_140d7ed10(self);
                if (pFaction && FUN_1405a60f0(pFaction))
                    goto attack; // Resisting arrest joins the same positive decision.
            }
            if (!bEndAlarm && GetMoreFlag(self, 11))
            {
                bAttack = true;
                goto entry; // The alarm override skips the fight test.
            }
        }
        if (bfight)
        {
            if (FUN_140da37c0(apActor) == 3)
                goto attack; // The assistance override skips the reaction check.
            if ((unsigned)(eReaction - 2) <= 1)
                goto entry; // Both reactions keep the existing decision.
        attack:
            bAttack = true;
        }
        else
        {
            switch (aggression)
            {
            case 0:
                if (eReaction == 1 && GetMoreFlag(apActor, 15))
                    bAttack = true;
                break;
            case 1:
                if (eReaction == 1)
                    bAttack = true;
                break;
            case 2:
                if (eReaction <= 1)
                    bAttack = true;
                break;
            }
        }
    entry:
        BGSObjectInstance instance(apActor, 0);
        FUN_140560d00(7, self, &instance, &bAttack);
        if (acAttacked == -1 && pKnowledge)
        {
            AITimeStamp time = {DAT_145ac7a08};
            bool attackResult = bAttack;
            pKnowledge->fShouldAttackTargetTimeStamp = time;
            pKnowledge->SetAttack(attackResult);
        }
    }
    return bAttack;
}
}   // namespace f4m_140d906e0
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
