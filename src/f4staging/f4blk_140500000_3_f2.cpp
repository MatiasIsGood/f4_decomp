// src/f4staging/f4blk_140500000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140503d00
namespace f4m_140503d00 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void FUN_14072a720();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404cf9c0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIgnoreFriendlyHits)

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIgnoreFriendlyHits)
bool Cmd_GetIgnoreFriendlyHits_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    const bool ok = FUN_1404cf9c0(params, 0, 0, result);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("%s", result != 0.0f ? "Actor ignores friendly hits" : "Actor counts friendly hits");
    return ok;
}
}   // namespace f4m_140503d00

// @f4 0x140503ec0
namespace f4m_140503ec0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

class ActorValueInfo;

// stand-in: ActorValueOwner (the actor value interface of an actor)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float vf008(ActorValueInfo* value);     // 08: the current value
};

// stand-in: the actor value list
class ActorValueList {
public:
    uint8_t pad00[0x108];
    ActorValueInfo* m_chameleon;        // 108
};

ActorValueList* FUN_14006b1f0();        // the actor value list
float FUN_14007b900();                  // a refraction setting
float FUN_14007b910();                  // a refraction setting

// stand-in: AIProcess
class AIProcess {
public:
    void FUN_140e78010(float refraction);   // stores the refraction value
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual void vf460();
    virtual void vf468();
    virtual void vf470();
    virtual void vf478();
    virtual void vf480();
    virtual void vf488();
    virtual void vf490();
    virtual void vf498();
    virtual void vf4a0();
    virtual void vf4a8();
    virtual void vf4b0();
    virtual void vf4b8();
    virtual void vf4c0();
    virtual void vf4c8();
    virtual void vf4d0();
    virtual void vf4d8();
    virtual void vf4e0();
    virtual void vf4e8();
    virtual void vf4f0();
    virtual void vf4f8();
    virtual void vf500();
    virtual void vf508();
    virtual void vf510();
    virtual void vf518();
    virtual void vf520();
    virtual void vf528();
    virtual void vf530();
    virtual void vf538();
    virtual void vf540();
    virtual void vf548();
    virtual void vf550();
    virtual void vf558();
    virtual void vf560();
    virtual void vf568();
    virtual void vf570();
    virtual void vf578();
    virtual void vf580();
    virtual void vf588();
    virtual void vf590();
    virtual void vf598();
    virtual void vf5a0();
    virtual void vf5a8();
    virtual void vf5b0();
    virtual void vf5b8();
    virtual void vf5c0();
    virtual void vf5c8();
    virtual void vf5d0();
    virtual void vf5d8();
    virtual void vf5e0();
    virtual void vf5e8();
    virtual void vf5f0();
    virtual void vf5f8();
    virtual void vf600();
    virtual void vf608();
    virtual void vf610();
    virtual void vf618();
    virtual void vf620();
    virtual void vf628();
    virtual void vf630();
    virtual void vf638();
    virtual void vf640();
    virtual void vf648();
    virtual void vf650();
    virtual void vf658();
    virtual void vf660();
    virtual void vf668();
    virtual void vf670();
    virtual void vf678();
    virtual void vf680();
    virtual void vf688();
    virtual void vf690();
    virtual void vf698();
    virtual void vf6a0();
    virtual void vf6a8();
    virtual void vf6b0();
    virtual void vf6b8();
    virtual void vf6c0();
    virtual void vf6c8();
    virtual void vf6d0();
    virtual void vf6d8();
    virtual void vf6e0();
    virtual void vf6e8();
    virtual void vf6f0();
    virtual void vf6f8();
    virtual void vf700();
    virtual void vf708();
    virtual void vf710();
    virtual void vf718();
    virtual void vf720();
    virtual void vf728();
    virtual void vf730();
    virtual void vf738();
    virtual void vf740(bool enable, float refraction);  // 740: sets the refraction shader
    virtual void vf748();
    virtual void vf750();
    virtual void vf758();
    virtual void vf760();
    virtual void vf768();
    virtual void vf770();
    virtual void vf778();
    virtual void vf780();
    virtual void vf788();
    virtual void vf790();
    virtual void vf798();
    virtual void vf7a0();
    virtual void vf7a8();
    virtual void vf7b0();
    virtual void vf7b8();
    virtual void vf7c0();
    virtual void vf7c8();
    virtual void vf7d0();
    virtual void vf7d8();               // 7d8: clears the refraction shader
    virtual void vf7e0(float alpha);    // 7e0

    const char* FUN_14040bc60();        // the reference's name

    uint8_t pad08[0x58 - 0x08];
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    ActorValueOwner m_actorValueOwner;  // 58
    uint8_t pad60[0x300 - 0x60];
    AIProcess* m_currentProcess;        // 300
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetActorRefraction)
bool Cmd_SetActorRefraction_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float refraction = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &refraction))
        return false;
    if (!thisObj)
        thisObj = DAT_145aa4388;
    const float capped = refraction < 10.0f ? refraction : 10.0f;
    refraction = capped > 0.0f ? capped : 0.0f;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->m_currentProcess) {
        actor->m_currentProcess->FUN_140e78010(refraction);
        ActorValueInfo* value = FUN_14006b1f0()->m_chameleon;
        float chameleon = actor->m_actorValueOwner.vf008(value);
        const float floored = chameleon < 0.0f ? 0.0f : chameleon;
        chameleon = floored > 1.0f ? 1.0f : floored;
        if (chameleon > 0.0f && actor == DAT_145aa4388) {
            actor->vf7e0(1.0f);
            const float high = FUN_14007b900();
            const float low = FUN_14007b910();
            actor->vf740(true, (1.0f - chameleon * 0.01f) * (high - low) + low);
        } else if (refraction > 0.0f) {
            actor->vf740(true, refraction);
        } else {
            actor->vf740(false, 0.0f);
            actor->vf7d8();
        }
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s refraction has been set to %f", thisObj->FUN_14040bc60(), refraction);
        }
    }
    return true;
}
}   // namespace f4m_140503ec0
