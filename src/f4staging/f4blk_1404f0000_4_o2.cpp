// src/f4staging/f4blk_1404f0000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1404f41a0
namespace f4m_1404f41a0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

class TESIdleForm;

// src: string in the executable (console command table: LoopGroup)
bool Cmd_LoopGroup_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESIdleForm* group;
    uint32_t loops = 0;
    uint32_t flags = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &group, &loops, &flags))
        return false;
    return true;
}
}   // namespace f4m_1404f41a0

// @f4 0x1404f4210
namespace f4m_1404f4210 {
// Always true (a trivial override).
bool FUN_1404f4210()
{
    return true;
}
}   // namespace f4m_1404f4210

// @f4 0x1404f4220
namespace f4m_1404f4220 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class Actor;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

void* AllocateDefaultAlignedBytes(size_t size);

class CombatController;

// stand-in: the combat package a forced combat start pushes (0x38 bytes)
class CombatPackage {
public:
    CombatPackage* FUN_1410a3db0(CombatController* controller, Actor* target, uint32_t arg3);  // the constructor

    uint8_t pad00[0x38];
};

// stand-in: CombatController
class CombatController {
public:
    bool FUN_14089df50(Actor* target);  // whether the actor already fights a target
    void FUN_1408a0000(bool arg);
    void FUN_14089ea20(CombatPackage* package);    // starts a combat package
};

class TESPackage;

// stand-in: AIProcess
class AIProcess {
public:
    void FUN_140e2a4f0(bool arg);
    void FUN_140e3b430(Actor* actor, Actor* target, uint32_t arg3);   // sets the combat target
    TESPackage* FUN_140e6fb20();        // the running package
};

// stand-in: the handler returned by Actor::vf3e0
class ActorPackageHandler {
public:
    void FUN_140c63050(TESPackage* package, Actor* actor, uint32_t arg3);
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
    virtual ActorPackageHandler* vf3e0(uint32_t type);  // 3e0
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
    virtual bool vf600(bool arg);       // 600: whether the actor is dead
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140da8e80();
    bool FUN_140dfe140();
    void* FUN_140d7ed10();
    void FUN_140d85010(bool arg1, void* arg2);

    bool IsFlag30() const { return (m_flags2d0 >> 30) & 1; }

    uint8_t pad08[0x2d0 - 0x08];
    uint32_t m_flags2d0;                // 2d0
    uint8_t pad2d4[0x300 - 0x2d4];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x328 - 0x308];
    CombatController* m_combatController;   // 328
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    bool FUN_140e99520();
    void FUN_140e996d0();
};

// stand-in: ProcessLists
class ProcessLists {
public:
    void FUN_140f09940(Actor* actor);
};

extern PlayerCharacter* DAT_145aa4388;              // the player
extern Actor* DAT_1459d6fd0;
extern ProcessLists* DAT_1458cee98;                 // the process lists

// src: string in the executable (console command table: StartCombat)
bool Cmd_StartCombat_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* target = 0;
    int32_t forced = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target, &forced))
        return false;
    if (thisObj && thisObj != DAT_1459d6fd0) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor && !actor->vf600(false) && target && !target->vf600(false) && actor->m_currentProcess
            && target->m_currentProcess) {
            if (actor->FUN_140da8e80() && target != DAT_145aa4388)
                return true;
            if (target == DAT_145aa4388 && DAT_145aa4388->FUN_140e99520()) {
                DAT_145aa4388->FUN_140e996d0();
                DAT_1458cee98->FUN_140f09940(actor);
            }
            bool updated = false;
            if (!actor->IsFlag30()) {
                updated = true;
                if (actor->m_currentProcess)
                    actor->m_currentProcess->FUN_140e2a4f0(updated);
            }
            if (!actor->FUN_140dfe140() && !updated)
                actor->FUN_140d85010(true, actor->FUN_140d7ed10());
            if (!actor->m_combatController || !actor->m_combatController->FUN_14089df50(target)) {
                if (actor->m_currentProcess) {
                    actor->m_currentProcess->FUN_140e3b430(actor, target, 0);
                    if (actor->m_combatController)
                        actor->m_combatController->FUN_1408a0000(false);
                }
            }
            if (actor->m_combatController) {
                if (forced) {
                    CombatPackage* package = 0;
                    void* memory = AllocateDefaultAlignedBytes(sizeof(CombatPackage));
                    if (memory)
                        package = ((CombatPackage*)memory)->FUN_1410a3db0(actor->m_combatController, target, 1);
                    actor->m_combatController->FUN_14089ea20(package);
                }
                if (actor->m_currentProcess->FUN_140e6fb20()) {
                    ActorPackageHandler* handler = actor->vf3e0(4);
                    if (handler)
                        handler->FUN_140c63050(actor->m_currentProcess->FUN_140e6fb20(), actor, 0);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f4220

// @f4 0x1404f44c0
namespace f4m_1404f44c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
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
    virtual void vf740();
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
    virtual void vf7d8();
    virtual void vf7e0();
    virtual void vf7e8();
    virtual void vf7f0();
    virtual void vf7f8();
    virtual void vf800();               // 800: stops the actor's combat

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: CombatController (what runs an actor's combat)
struct CombatController {
    uint8_t pad00[0x189];
    bool m_stopRequested;               // 189
};

class ExtraDataList;

// stand-in: Actor (virtuals up to 0x800)
class Actor : public TESObjectREFR {
public:
    void FUN_140d87870(bool clearAlarm);    // stops the combat alarm on the actor

    uint8_t pad20[0x100 - 0x20];
    ExtraDataList* m_extraList;         // 100
    uint8_t pad108[0x328 - 0x108];
    CombatController* m_combatController;   // 328
};

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    void FUN_140094a60(Actor* actor);   // clears the combat data of the actor
};

extern Actor* DAT_1459d6fd0;            // the actor a combat is forced on

// src: string in the executable (console command table: StopCombat)
bool Cmd_StopCombat_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            if (actor->m_combatController)
                actor->m_combatController->m_stopRequested = true;
            else if (actor == DAT_1459d6fd0)
                actor->vf800();
            actor->m_extraList->FUN_140094a60(actor);
            actor->FUN_140d87870(false);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_1404f44c0

// @f4 0x1404f4540
namespace f4m_1404f4540 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor (virtuals up to 0x800)
class Actor : public TESObjectREFR {
public:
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
    virtual void vf740();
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
    virtual void vf7d8();
    virtual void vf7e0();
    virtual void vf7e8();
    virtual void vf7f0();
    virtual void vf7f8();
    virtual void vf800();               // 800: stops the actor's combat
    void FUN_140d87870(bool clearAlarm);    // stops the combat alarm on the actor
};

// stand-in: the crime and alarm manager
class CrimeManager {
public:
    void FUN_140f094e0(Actor* actor, bool keepCrimes);  // stops the alarms raised on an actor
};

extern CrimeManager* DAT_1458cee98;     // the crime manager singleton

// src: string in the executable (console command table: StopCombatAlarmOnActor)
bool Cmd_StopCombatAlarmOnActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            DAT_1458cee98->FUN_140f094e0(actor, false);
            actor->vf800();
            actor->FUN_140d87870(false);
            return true;
        }
        return true;
    }
    return true;
}
}   // namespace f4m_1404f4540

// @f4 0x1404f45c0
namespace f4m_1404f45c0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c8170(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f45c0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c8170(&state, 0, 0, value);
}
}   // namespace f4m_1404f45c0

// @f4 0x1404f4600
namespace f4m_1404f4600 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void FUN_140d583f0(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetScale)
bool Cmd_SetScale_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float scale = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scale))
        return false;
    DAT_145ac64f0->FUN_140d583f0(0x113c, thisObj, scale);
    return true;
}
}   // namespace f4m_1404f4600

// @f4 0x1404f4750
namespace f4m_1404f4750 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404c82a0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f4750(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c82a0(found, 0, context);
}
}   // namespace f4m_1404f4750

// @f4 0x1404f47f0
namespace f4m_1404f47f0 {
// src: PC_PDB_2019 0x1404f47f0

class ConsoleLog;
class Actor;
class MemoryManager;

extern "C" char        DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;
extern "C" ConsoleLog*  DAT_1458e0ae0;
extern "C" Actor*       DAT_145aa4388;
extern "C" char const*  DAT_14372e7b0;

extern "C" void FUN_141b0f450(char* apHeap, unsigned int* apFence);

class SpellItem;
class Script;
class ScriptLocals;
enum SCRIPT_PARAM_TYPE
{
    SCRIPT_PARAM_TYPE_NONE = 0
};

struct SCRIPT_PARAMETER
{
    char const*        pParamName;
    SCRIPT_PARAM_TYPE  eParamType;
    bool               bOptional;
};

class TESObjectREFR : public TESForm
{
public:
    char const* GetBaseFullName() const;
};

class Actor : public TESObjectREFR
{
public:
    bool AddSpell(SpellItem* apSpell);
};

class ScriptLocals
{
public:
    Script*  m_pMasterScript;
    char     m_cFlags;
    void*    m_pActionList;
    void*    m_pLocalList;
    void*    m_pScriptEffectData;
};

class Script : public TESForm
{
public:
    static bool ParseParameters(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                unsigned int& auiOffset, TESObjectREFR* apRefObject,
                                TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool AddSpellFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                 TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                 Script* apScript, ScriptLocals* apScriptLocals,
                                 float& afReturnValue, unsigned int& auiOffset);
};

// Full-name sub-object embedded in a magic item at +0x68.
class TESFullName
{
public:
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual char const* GetFullName() const;
};

class SpellItem
{
public:
    virtual void f00();
    virtual void f01();
    virtual void f02();
    virtual void f03();
    virtual void f04();
    virtual void f05();
    virtual void f06();
    virtual void f07();
    virtual void f08();
    virtual void f09();
    virtual void f10();
    virtual void f11();
    virtual void f12();
    char pad[0x5c];
    TESFullName fullName;   // +0x68
};

class ConsoleLog
{
public:
    void PrintLine(char const* apFormat, ...);
};

class MemoryManager
{
public:
    void Deallocate(void* apMem, bool abNoLock);
};

class BSString
{
public:
    char*          pString;
    unsigned short sLen;
    unsigned short sMaxLen;

};

namespace SendHUDMessage
{
    void ShowHUDMessage(char const* apText, char const* apUnused, bool abFlag1, bool abFlag2);
}

int FormatBSString(BSString* apString, char const* apFormat, ...);

bool Script::AddSpellFunction(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                              TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                              Script* apScript, ScriptLocals* apScriptLocals,
                              float& afReturnValue, unsigned int& auiOffset)
{
    SpellItem* pSpellItem = 0;
    if (!Script::ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject,
                                 apContainer, apScript, apScriptLocals, &pSpellItem))
        return false;

    if (apRefObject && pSpellItem)
    {
        Actor* pActor = dynamic_cast<Actor*>(apRefObject);
        if (pActor)
        {
            if (pActor->AddSpell(pSpellItem))
            {
                afReturnValue = 1.0f;
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("Spell '%s' added to %s",
                                pSpellItem->fullName.GetFullName(),
                                pActor->GetBaseFullName());
                if (pActor == DAT_145aa4388)
                {
                    BSString xstring;
                    xstring.pString = 0;
                    xstring.sLen = 0;
                    xstring.sMaxLen = 0;
                    FormatBSString(&xstring, "%s %s",
                                   pSpellItem->fullName.GetFullName(), DAT_14372e7b0);
                    char* text = xstring.pString;
                    SendHUDMessage::ShowHUDMessage(text ? text : "", 0, true, true);
                    if (text)
                    {
                        if (DAT_1438cce00 != 2)
                            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
                        ((MemoryManager*)DAT_1438cc980)->Deallocate(text, false);
                    }
                }
            }
            else
            {
                ConsoleLog* pLog = DAT_1458e0ae0;
                pLog->PrintLine("Spell '%s' not added to %s",
                                pSpellItem->fullName.GetFullName(),
                                pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f47f0

// @f4 0x1404f49f0
namespace f4m_1404f49f0 {
class NamedObject
{
public:
    virtual ~NamedObject();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual const char* GetName();
};

struct SpellEntry
{
    char field_00[0x68];
    NamedObject nameSource;
};

struct Console;

extern Console* DAT_1458e0ae0;

extern bool FUN_1404e37d0(void* context, void* source, Console* console, TESObjectREFR* target, void* argument4,
                          void* argument5, void* argument6, SpellEntry** spell);
extern bool FUN_140e10a60(Actor* actor, SpellEntry* spell);
extern const char* FUN_14040bc60(Actor* actor);
extern void FUN_141262e90(Console* console, const char* format, const char* spellName, const char* actorName);

bool FUN_1404f49f0(void* context, void* source, TESObjectREFR* target, void* argument4, void* argument5,
                   void* argument6, float* result, Console* console)
{
    SpellEntry* spell = 0;
    if (!FUN_1404e37d0(context, source, console, target, argument4, argument5, argument6, &spell))
        return false;
    if (target && spell) {
        Actor* actor = dynamic_cast<Actor*>(target);
        if (actor) {
            if (FUN_140e10a60(actor, spell)) {
                *result = 1.0f;
                SpellEntry* removedSpell = spell;
                Console* log = DAT_1458e0ae0;
                const char* actorName = FUN_14040bc60(actor);
                FUN_141262e90(log, "Spell '%s' removed from %s", removedSpell->nameSource.GetName(), actorName);
            } else {
                SpellEntry* missingSpell = spell;
                Console* log = DAT_1458e0ae0;
                const char* actorName = FUN_14040bc60(actor);
                FUN_141262e90(log, "Spell '%s' not found in %s", missingSpell->nameSource.GetName(), actorName);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f49f0

// @f4 0x1404f4b20
namespace f4m_1404f4b20 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;
class TESObjectCELL;
class TESObjectREFR;
class MagicCaster;

// stand-in: MagicItem (virtuals up to the spell type getter)
class MagicItem {
public:
    virtual ~MagicItem();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330();
    virtual int32_t GetSpellType();     // 338
};

// stand-in: MagicCaster
class MagicCaster {
public:
    virtual ~MagicCaster();
    virtual void vf008();
    virtual void CastSpellImmediate(MagicItem* spell, bool noHitEffectArt, TESObjectREFR* target, float effectiveness,
        bool hostileEffectivenessOnly, float magnitudeOverride, Actor* blameActor);    // 10

    void FUN_140c63910(bool a1);        // finishes the caster's current cast
};

// stand-in: TESObjectREFR (virtuals up to the magic caster getter)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8(); virtual void vf3C0();
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual MagicCaster* GetMagicCaster(uint32_t source);    // 3e0

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xb8 - 0x1b];
    TESObjectCELL* m_parentCell;        // b8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140e13c90(uint32_t source, MagicItem* spell);  // puts the spell in the actor's hand for the source
};

// stand-in: TES (the loaded world)
class TES {
public:
    bool FUN_1400f73a0(TESObjectCELL* cell, bool a2);       // whether the cell is loaded
};

extern TES* DAT_145aa4288;              // the loaded world singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Cast)
bool Cmd_Cast_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    MagicItem* spell = 0;
    TESObjectREFR* target = 0;
    uint32_t source = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &spell, &target, &source))
        return false;
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && spell && source <= 3) {
            const int32_t type = spell->GetSpellType();
            if (type != 1 && type != 4 && type != 10) {
                actor->FUN_140e13c90(source, spell);
                MagicCaster* caster = actor->GetMagicCaster(source);
                if (caster) {
                    TESObjectCELL* cell = thisObj->m_parentCell;
                    if (cell && DAT_145aa4288->FUN_1400f73a0(cell, true) && DAT_145aa4288->FUN_1400f73a0(cell, false)) {
                        caster->FUN_140c63910(false);
                        caster->CastSpellImmediate(spell, false, target, 1.0f, false, 0.0f, 0);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f4b20

// @f4 0x1404f4cc0
namespace f4m_1404f4cc0 {
struct ScriptParameters;
struct Script;
struct ScriptState;
struct Cell;
struct CellManager;
struct ObjectReference;

struct AnimationChannel;
typedef void (*PlayAnimation)(AnimationChannel*, ObjectReference*, uint32_t,
    ObjectReference*, float, bool, float, void*);

struct ObjectReference
{
    uint32_t State()
    {
        typedef uint32_t (*GetState)(ObjectReference*);
        GetState** table = reinterpret_cast<GetState**>(this);
        return (*table)[0x338 / sizeof(GetState)](this);
    }

    AnimationChannel* Channel(uint32_t category)
    {
        typedef AnimationChannel* (*GetChannel)(ObjectReference*, uint32_t);
        GetChannel** table = reinterpret_cast<GetChannel**>(this);
        return (*table)[0x3e0 / sizeof(GetChannel)](this, category);
    }

    Cell* ParentCell()
    {
        return *reinterpret_cast<Cell**>(reinterpret_cast<uint8_t*>(this) + 0xb8);
    }
};

extern CellManager* DAT_145aa4288;

bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode, uint32_t* offset,
    ObjectReference* subject, ObjectReference* caller, Script* script, ScriptState* state, ...);
void FUN_140c63910(AnimationChannel* channel, bool preserveState);
bool FUN_1400f73a0(CellManager* manager, Cell* cell, bool requireComplete);

bool FUN_1404f4cc0(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* caller, Script* script, ScriptState* state, double* result, uint32_t* offset)
{
    ObjectReference* target = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, caller, script, state, &target))
        return false;

    if (subject && target && target->State() != 4)
    {
        AnimationChannel* channel = subject->Channel(3);
        if (channel)
        {
            FUN_140c63910(channel, false);
            Cell* cell = subject->ParentCell();
            if (cell && FUN_1400f73a0(DAT_145aa4288, cell, true) &&
                FUN_1400f73a0(DAT_145aa4288, cell, false))
            {
                PlayAnimation** operations = reinterpret_cast<PlayAnimation**>(channel);
                (*operations)[2](channel, target, 0, subject, 1.0f, false, 0.0f, 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404f4cc0

// @f4 0x1404f4e00
namespace f4m_1404f4e00 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class MagicItem;
class ActiveEffect;

// stand-in: MagicTarget (the part of an actor that magic effects are applied to)
class MagicTarget {
public:
    bool FUN_140c6b4c0(MagicItem* spell, uint32_t& casterHandle, ActiveEffect* except);   // dispels the spell's effects
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad08[0x110 - 0x08];
    MagicTarget m_magicTarget;          // 110
};

bool FUN_140078a80(MagicItem* spell, Script* script);   // whether the script belongs to the spell's own effects

extern const uint32_t DAT_1438cce04;    // the invalid reference handle

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Dispel)
bool Cmd_Dispel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    MagicItem* spell = 0;
    TESObjectREFR* caster = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &spell, &caster))
        return false;
    if (thisObj && spell) {
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            uint32_t casterHandle = DAT_1438cce04;
            actor->m_magicTarget.FUN_140c6b4c0(spell, casterHandle, 0);
            if (FUN_140078a80(spell, scriptObj))
                return false;
        }
    }
    return true;
}
}   // namespace f4m_1404f4e00

// @f4 0x1404f4ef0
namespace f4m_1404f4ef0 {
uint64_t FUN_142936c62(uint64_t, uint32_t, uint64_t, uint64_t, uint32_t);
uint64_t FUN_140c6b910(uint64_t, uint32_t);

extern unsigned char DAT_1436cc750[];
extern unsigned char DAT_1436cb328[];

uint8_t FUN_1404f4ef0(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    if (arg3 == 0) {
        return 1;
    }
    const uint64_t callResult1 = FUN_142936c62(arg3, 0, reinterpret_cast<uintptr_t>(DAT_1436cb328), reinterpret_cast<uintptr_t>(DAT_1436cc750), 0);
    if (callResult1 == 0) {
        return 1;
    }
    FUN_140c6b910(callResult1 + 0x110, 0);
    return 1;
}
}   // namespace f4m_1404f4ef0

// @f4 0x1404f4f40
namespace f4m_1404f4f40 {
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool FUN_1404e37d0(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void FUN_14072a7d0(WorkBlock* block, void* a3);
bool FUN_1404cdfd0(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool FUN_1404f4f40(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    uint32_t index = 0xffffffffU;
    if (FUN_1404e37d0(context, a2, a8, a3, a4, a5, a6, &index)) {
        WorkBlock block;
        FUN_14072a7d0(&block, a3);
        return FUN_1404cdfd0(&block, index, 0, a7);
    }
    return false;
}
}   // namespace f4m_1404f4f40

// @f4 0x1404f4fe0
namespace f4m_1404f4fe0 {
// A block of working storage that the callees fill in.
struct WorkBlock {
    uint64_t field_00;
    uint64_t field_08;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    uint64_t field_28;
    uint64_t field_30;
    uint64_t field_38;
    uint64_t field_40;
    uint64_t field_48;
    uint64_t field_50;
    uint64_t field_58;
    uint64_t field_60;
    uint64_t field_68;
};

bool FUN_1404e37d0(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, uint32_t* index);
void FUN_14072a7d0(WorkBlock* block, void* a3);
bool FUN_1404ce060(WorkBlock* block, uint64_t index, void* unused, void* a7);

bool FUN_1404f4fe0(void* context, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    uint32_t index = 0xffffffffU;
    if (FUN_1404e37d0(context, a2, a8, a3, a4, a5, a6, &index)) {
        WorkBlock block;
        FUN_14072a7d0(&block, a3);
        return FUN_1404ce060(&block, index, 0, a7);
    }
    return false;
}
}   // namespace f4m_1404f4fe0
