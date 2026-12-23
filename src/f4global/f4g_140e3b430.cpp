#define BSFIXEDSTRING_SPECIAL_MEMBERS
#include "AIProcess.h"
#include "Actor.h"
#include "BSFixedString.h"
#include "Setting.h"

enum ACTOR_ASSISTANCE : int;
enum FIGHT_REACTION : int;
enum SEX : int;
class Crime;
class TESActorBase;
// The primary virtual call at slot 254 tests combat state.
struct ActorVTable
{
    void* precedingActorMethods[254];
    bool (*IsInCombat)(const Actor*);
};
static inline bool TestFlag(unsigned flags, unsigned bit)
{
    return ((flags >> bit) & 1) != 0;
}
class PlayerCharacter : public Actor
{
  public:
    char playerState[0xcf8 - sizeof(Actor)];
    Crime* pResistArrestCrime;
    char arrestState[0xdfc - 0xd00];
    unsigned char : 7;
    unsigned char bEscaping : 1;
};
class TESAIForm
{
  public:
    bool HasAnAggroRadius() const;
};
class TESActorBase
{
  public:
    char baseComponents[0xf8];
    TESAIForm ai;
};
struct PACKAGE_DATA
{
    unsigned iPackFlags;
    char cPackType;
};
class TESPackage
{
  public:
    char formState[0x20];
    PACKAGE_DATA PackData;
};
struct HighProcessData
{
    char processState[0x47c];
    float fReEquipArmorTimer;
    char equipmentState[0x57a - 0x480];
    bool bUnequippedArmorToSwim;
};
// Actor and process calls pass the receiver first. Both shared classes omit these methods.
extern class TESPackage* FUN_140e72bb0(AIProcess* self);                // AIProcess::GetRunOncePackage
extern ACTOR_ASSISTANCE FUN_140da37c0(Actor* self);                     // Actor::GetActorAssistance
extern FIGHT_REACTION FUN_140da2fb0(Actor* self, class Actor* apActor); // Actor::GetFactionFightReaction
extern bool FUN_140d828a0(Actor* self);                                 // Actor::IsAlarmed
extern bool FUN_140d84fe0(Actor* self);                                 // Actor::IsPlayerResistingArrest
extern void FUN_140d949c0(Actor* self, class Crime* apCrime, int aiProcedureIndex, bool abSendAlarm,
                          class Actor* apActor); // Actor::InitiateAlarm
extern bool FUN_140e80120(AIProcess* self, class Actor* apActor, class Actor* apTarget,
                          class Actor* apAlly); // AIProcess::EnterCombat_MiddleHigh
extern void FUN_140e700a0(AIProcess* self, class Actor* apActor,
                          bool abInterateIndex);                    // AIProcess::ProcessRemoveWorn
extern bool FUN_140dff960(Actor const* self, class Actor* apActor); // Actor::IsInCombatWithActor
extern class TESActorBase* FUN_140d702a0(Actor const* self);        // Actor::GetActorBase
extern void FUN_140d87870(Actor* self, bool abFlag);                // Actor::SetAngryAtPlayer
extern bool FUN_140e358c0(AIProcess* self, class Actor& arActor, bool abInstant,
                          bool abKillFlavor); // AIProcess::StopCurrentIdle
extern SEX FUN_140d74610(Actor const* self);  // Actor::GetSex
extern int FUN_1400431d0(char* apDest, unsigned __int64 auiSize, char const* apFormat, ...); // BSsprintf
extern bool FUN_140e78cc0(AIProcess* self, class Actor& arActor,
                          class BSFixedString const& arExpression); // AIProcess::TransitionToExpression
extern bool FUN_140e2f1a0(AIProcess* self, Actor* apActor, Actor* apTarget, Actor* apAlly); // EnterCombat_Low
extern PlayerCharacter* DAT_145aa4388;
extern Actor* DAT_1459d6fd0;
extern const char* DAT_1437152b8;
extern SettingT<GameSettingCollection> fReEquipArmorTime;
// The shared class omits this method. The first argument supplies both process levels.
// src: PC_PDB_2019 0x140e3b430
bool EnterCombat(AIProcess* self, Actor* apActor, Actor* apTarget, Actor* apAlly)
{
    bool entered = false;
    if (self->pHigh)
    {
        TESPackage* package = FUN_140e72bb0(self);
        ACTOR_ASSISTANCE assistance = FUN_140da37c0(apActor);
        FIGHT_REACTION reaction = FUN_140da2fb0(apActor, apTarget);
        bool inCombat = (*reinterpret_cast<ActorVTable**>(apActor))->IsInCombat(apActor);
        if (!(apTarget && TestFlag(apTarget->uiFlags, 15)) && apTarget == DAT_145aa4388 &&
            TestFlag(*reinterpret_cast<const unsigned*>(apActor->m_uFlags), 30) && FUN_140d828a0(apActor) &&
            !(DAT_145aa4388 == apTarget && (FUN_140d84fe0(apActor) || DAT_145aa4388->bEscaping)) &&
            !(assistance >= 1 && reaction == 1))
        {
            if (!FUN_140d828a0(apActor) && DAT_145aa4388->pResistArrestCrime)
                FUN_140d949c0(apActor, DAT_145aa4388->pResistArrestCrime, 0, true, 0);
        }
        else
        {
            entered = package && package->PackData.cPackType == 16
                          ? false
                          : FUN_140e80120(self, apActor, apTarget, apAlly);
            if (self->pHigh->bUnequippedArmorToSwim)
            {
                FUN_140e700a0(self, apActor, false);
                self->pHigh->bUnequippedArmorToSwim = false;
                self->pHigh->fReEquipArmorTimer = fReEquipArmorTime.uValue.f;
            }
            if (entered)
            {
                bool againstPlayer = false;
                if (apTarget)
                    againstPlayer = apTarget == DAT_1459d6fd0;
                else if (apAlly)
                    againstPlayer = FUN_140dff960(apAlly, DAT_145aa4388);
                if (againstPlayer && FUN_140d702a0(apActor)->ai.HasAnAggroRadius())
                    FUN_140d87870(apActor, true);
                if (!inCombat)
                    FUN_140e358c0(self, *apActor, false, true);
                BSFixedString sCombatAnger("CombatAnger");
                bool changed = false;
                if (FUN_140d74610(apActor) == 1)
                {
                    char buffer[256];
                    FUN_1400431d0(buffer, sizeof(buffer), "%s%s", DAT_1437152b8, sCombatAnger.QString());
                    changed = FUN_140e78cc0(self, *apActor, BSFixedString(buffer));
                }
                if (!changed)
                    FUN_140e78cc0(self, *apActor, sCombatAnger);
            }
        }
    }
    else if (self->pMiddleHigh)
        entered = FUN_140e80120(self, apActor, apTarget, apAlly);
    else
        entered = FUN_140e2f1a0(self, apActor, apTarget, apAlly);
    return entered;
}
