// src/f4staging/f4blk_1404c0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"
#include <type_traits>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1404ca010
namespace f4m_1404ca010 {
class TESObjectREFR;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: BGSListForm
class BGSListForm : public TESForm {
public:
    int32_t FUN_1404b07c0(TESForm* form);   // the index of a form in the list, -1 if absent
};

// stand-in: Sky
struct Sky {
    uint8_t pad00[0x48];
    TESForm* m_currentWeather;          // 48
};

Sky* FUN_140128cb0();                   // the sky singleton

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCurrentWeather, condition function)
bool Cmd_GetIsCurrentWeather_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* form = (TESForm*)param1;
    result = 0;
    TESForm* current = FUN_140128cb0()->m_currentWeather;
    if (form && current) {
        if (form->m_formType == 0x39) {
            if (form == current)
                result = 1.0f;
        } else if (form->m_formType == 0x5e && ((BGSListForm*)form)->FUN_1404b07c0(current) != -1) {
            result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsCurrentWeather >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ca010

// @f4 0x1404ca190
namespace f4m_1404ca190 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the fields used here)
class Actor : public TESObjectREFR {
public:
    bool GetNoBleedoutRecovery() const { return (m_flags43C >> 5) & 1; }
    const char* FUN_14040bc60();      // the display name

    uint8_t pad20[0x43c - 0x20];
    uint32_t m_flags43C;                // 43c (bit 5: no bleedout recovery)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

inline Actor* AsActor(TESObjectREFR* ref) { return ref ? ref->AsActor() : 0; }

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetNoBleedoutRecovery, condition function)
bool Cmd_GetNoBleedoutRecovery_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    result = actor && actor->GetNoBleedoutRecovery() ? 1.0f : 0.0f;
    if (actor && DAT_146a8c830) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("%s No Bleedout Recovery is %.1f", actor->FUN_14040bc60(), result);
    }
    return true;
}
}   // namespace f4m_1404ca190

// @f4 0x1404ca3f0
namespace f4m_1404ca3f0 {
// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    bool FUN_1401f6290();               // whether the reference can produce resources for a workshop

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: CanProduceForWorkshop, condition function)
bool Cmd_CanProduceForWorkshop_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = params.m_actionRef && params.m_actionRef->FUN_1401f6290() ? 1.0f : 0.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("CanProduceForWorkshop >> %0.f", result);
    return true;
}
}   // namespace f4m_1404ca3f0

// @f4 0x1404ca470
namespace f4m_1404ca470 {
// stand-in: what a condition function is evaluated on
struct ConditionCheckParams;

// stand-in: a workshop object form
class TESBoundObject;

uint32_t FUN_1401ef130(TESBoundObject* object);     // how many of an object the current workshop holds
bool FUN_1401ef270();                   // whether the player is in workshop mode

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetWorkshopObjectCount, condition function)
bool Cmd_GetWorkshopObjectCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1)
        result = (float)FUN_1401ef130((TESBoundObject*)param1);
    if (DAT_146a8c830) {
        if (!FUN_1401ef270())
            DAT_1458e0ae0->FUN_141262e90("GetObjectCount doesn't work outside of Workshop mode.");
        DAT_1458e0ae0->FUN_141262e90("GetObjectCount >> %0.f", result);
    }
    return true;
}
}   // namespace f4m_1404ca470

// @f4 0x1404ca510
namespace f4m_1404ca510 {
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
    virtual void vf800();
    virtual void vf808();
    virtual void vf810();
    virtual void vf818();
    virtual void vf820();
    virtual void vf828();
    virtual bool vf830();               // 830: whether the actor has been attacked

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetAttacked, condition function)
bool Cmd_GetAttacked_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = (float)actor->vf830();
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetAttacked >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ca510

// @f4 0x1404ca5a0
namespace f4m_1404ca5a0 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCreature, condition function)
bool Cmd_GetIsCreature_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsCreature >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ca5a0

// @f4 0x1404ca600
namespace f4m_1404ca600 {
class Actor;
class CombatGroup;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450(); virtual void vf458();
    virtual void vf460(); virtual void vf468(); virtual void vf470(); virtual void vf478();
    virtual void vf480(); virtual void vf488(); virtual void vf490(); virtual void vf498();
    virtual void vf4A0(); virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8();
    virtual void vf4C0(); virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8();
    virtual void vf4E0(); virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8();
    virtual void vf500(); virtual void vf508(); virtual void vf510(); virtual void vf518();
    virtual void vf520(); virtual void vf528(); virtual void vf530(); virtual void vf538();
    virtual void vf540(); virtual void vf548(); virtual void vf550(); virtual void vf558();
    virtual void vf560(); virtual void vf568(); virtual void vf570(); virtual void vf578();
    virtual void vf580(); virtual void vf588(); virtual void vf590(); virtual void vf598();
    virtual void vf5A0(); virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8();
    virtual void vf5C0(); virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8();
    virtual void vf5E0(); virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8();
    virtual void vf600(); virtual void vf608(); virtual void vf610(); virtual void vf618();
    virtual void vf620(); virtual void vf628(); virtual void vf630(); virtual void vf638();
    virtual void vf640(); virtual void vf648(); virtual void vf650(); virtual void vf658();
    virtual void vf660(); virtual void vf668(); virtual void vf670(); virtual void vf678();
    virtual void vf680(); virtual void vf688(); virtual void vf690(); virtual void vf698();
    virtual void vf6A0(); virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8();
    virtual void vf6C0(); virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8();
    virtual void vf6E0(); virtual void vf6E8(); virtual void vf6F0(); virtual void vf6F8();
    virtual void vf700(); virtual void vf708(); virtual void vf710(); virtual void vf718();
    virtual void vf720(); virtual void vf728(); virtual void vf730(); virtual void vf738();
    virtual void vf740(); virtual void vf748(); virtual void vf750(); virtual void vf758();
    virtual void vf760(); virtual void vf768(); virtual void vf770(); virtual void vf778();
    virtual void vf780(); virtual void vf788(); virtual void vf790(); virtual void vf798();
    virtual void vf7A0(); virtual void vf7A8(); virtual void vf7B0(); virtual void vf7B8();
    virtual void vf7C0(); virtual void vf7C8(); virtual void vf7D0(); virtual void vf7D8();
    virtual void vf7E0(); virtual void vf7E8();
    virtual bool FUN_7f0();             // whether this reference is in combat

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d906e0(Actor* target, uint8_t flags);  // whether this actor would start a fight with the target

    uint8_t pad20[0x328 - 0x20];
    CombatGroup* m_combatGroup;         // 328
};

// stand-in: the combat manager
class CombatManager {
public:
    bool FUN_141085320(Actor* attacker, Actor* target);    // whether the attacker should attack the target
};

extern CombatManager* DAT_1459d9dc8;    // the combat manager singleton

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetShouldAttack, condition function)
bool Cmd_GetShouldAttack_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    int shouldAttack = 0;
    Actor* target = param1 ? ((TESObjectREFR*)param1)->AsActor() : 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && target) {
            if (target->FUN_7f0() && target->m_combatGroup) {
                if (DAT_1459d9dc8->FUN_141085320(actor, target))
                    shouldAttack = 100;
            } else if (actor->FUN_140d906e0(target, 0xff)) {
                shouldAttack = 100;
            }
            result = (float)shouldAttack;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetShouldAttack >> %i", shouldAttack);
    return true;
}
}   // namespace f4m_1404ca600

// @f4 0x1404ca700
namespace f4m_1404ca700 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d91080(Actor* other);   // whether the actor is hostile to another
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsHostileToActor, condition function)
bool Cmd_IsHostileToActor_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    Actor* target = param1 ? ((TESObjectREFR*)param1)->AsActor() : 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && target)
            result = (float)actor->FUN_140d91080(target);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsHostileToActor >> %i", (int32_t)result);
    return true;
}
}   // namespace f4m_1404ca700

// @f4 0x1404ca7a0
namespace f4m_1404ca7a0 {
// src: PDB 1.10.155
struct TESForm
{
    char pad00[0x1a];
    unsigned char cFormType;
};

// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESForm* pActionRef;
};

extern "C" const char DAT_142c93f80[];             // "GetShouldHelp >> %i"
extern "C" void* DAT_1458e0ae0;                    // ConsoleLog instance  // src: PDB 1.10.155
extern __declspec(thread) char DAT_146a8c830;      // console output enabled  // src: PDB 1.10.155

// Actor::GetShouldHelp  // src: PDB 1.10.155
extern "C" bool FUN_140d90cc0(TESForm* apActionRef, TESForm* apActor);

// ConsoleLog::PrintLine  // src: PDB 1.10.155
extern "C" void FUN_141262e90(void* apLog, const char* fmt, ...);

// Script::GetShouldHelpConditionFunction  // src: PDB 1.10.155
// True when the actor on the action reference would help the actor passed as
// the first parameter; the numeric result is written to afReturnValue.
char FUN_1404ca7a0(ConditionCheckParams* arData, TESForm* apParam1, void* apParam2, float* afReturnValue)
{
    TESForm* pActionRef = nullptr;
    *afReturnValue = 0.0f;

    TESForm* pParam1Actor = nullptr;
    if (apParam1 != nullptr && apParam1->cFormType == 65)  // 65 = actor form type
        pParam1Actor = apParam1;

    TESForm* pActionRefForm = arData->pActionRef;
    if (pActionRefForm != nullptr)
    {
        pActionRef = (pActionRefForm->cFormType == 65) ? pActionRefForm : nullptr;
        if (pActionRef != nullptr && pParam1Actor != nullptr)
            *afReturnValue = (float)FUN_140d90cc0(pActionRef, pParam1Actor);
    }

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c93f80, (int)*afReturnValue);

    return 1;
}
}   // namespace f4m_1404ca7a0

// @f4 0x1404ca840
namespace f4m_1404ca840 {
class TESNPC;
class TESClass;
class TESObjectCELL;
class TESObjectREFR;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESNPC* AsNPC() { return m_formType == 0x2d ? (TESNPC*)this : 0; }
    TESClass* AsClass() { return m_formType == 0x0d ? (TESClass*)this : 0; }
    TESObjectCELL* AsCell() { return m_formType == 0x3f ? (TESObjectCELL*)this : 0; }
    TESObjectREFR* AsReference() {
        const int formType = m_formType;
        return formType >= 0x40 && formType <= 0x49 ? (TESObjectREFR*)this : 0;
    }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (only the class is used here)
class TESNPC : public TESForm {
public:
    uint8_t pad20[0x240 - 0x20];
    TESClass* m_class;                  // 240
};

class TESClass : public TESForm {};
class TESObjectCELL : public TESForm {};

// stand-in: TESObjectREFR (only the fields used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xb8 - 0x20];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padC0[0xe0 - 0xc0];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInCell, condition function)
bool Cmd_GetInCell_Eval(ConditionCheckParams& params, TESForm* cellForm, TESForm* refForm, float& result)
{
    result = 0;
    TESObjectCELL* cell = cellForm ? cellForm->AsCell() : 0;
    TESObjectREFR* ref = refForm ? refForm->AsReference() : 0;
    if (!ref)
        ref = params.m_actionRef;
    if (ref && cell && ref->m_parentCell == cell)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetInCell >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ca840

// @f4 0x1404ca8e0
namespace f4m_1404ca8e0 {
// Condition function: 1 when the reference is in the given worldspace, or in one of a form list's worldspaces. The
// reference is the other parameter when that is a reference, else the subject. With console output on, it logs.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
// src: CommonLibF4 TESForms.h (ENUM_FORM_ID; only the values used here)
enum class ENUM_FORM_ID
{
    kREFR = 0x40,
    kACHR,
    kPMIS,
    kPARW,
    kPGRE,
    kPBEA,
    kPFLA,
    kPCON,
    kPBAR,
    kPHZD,
    kWRLD = 0x4A,
    kFLST = 0x5E
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h

    // True for the form types of placed references: REFR, ACHR, the projectiles and hazards.
    bool IsReferenceType() const
    {
        switch (GetFormType())
        {
        case ENUM_FORM_ID::kREFR:
        case ENUM_FORM_ID::kACHR:
        case ENUM_FORM_ID::kPMIS:
        case ENUM_FORM_ID::kPARW:
        case ENUM_FORM_ID::kPGRE:
        case ENUM_FORM_ID::kPBEA:
        case ENUM_FORM_ID::kPFLA:
        case ENUM_FORM_ID::kPCON:
        case ENUM_FORM_ID::kPBAR:
        case ENUM_FORM_ID::kPHZD:
            return true;
        default:
            return false;
        }
    }

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class TESObjectREFR : public TESForm
{
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
TESForm* FUN_14040f290(TESObjectREFR* reference);
int FUN_1404b07c0(TESForm* list, TESForm* form);

bool FUN_1404ca8e0(ConditionCheckParams& data, TESForm* parameter, TESObjectREFR* other, float& result)
{
    result = 0.0f;
    TESObjectREFR* reference = other;
    if (!(other && other->IsReferenceType()))
        reference = data.actionRef;
    if (parameter)
    {
        if (parameter->GetFormType() == ENUM_FORM_ID::kWRLD)
        {
            TESForm* worldspace = FUN_14040f290(reference);
            if (worldspace && worldspace == parameter)
                result = 1.0f;
        }
        else if (parameter->GetFormType() == ENUM_FORM_ID::kFLST)
        {
            TESForm* worldspace = FUN_14040f290(reference);
            if (worldspace && FUN_1404b07c0(parameter, worldspace) != -1)
                result = 1.0f;
        }
    }
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetInWorldspace >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ca8e0

// @f4 0x1404ca9b0
namespace f4m_1404ca9b0 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESObjectREFR* AsReference() {
        const int formType = m_formType;
        return formType >= 0x40 && formType <= 0x49 ? (TESObjectREFR*)this : 0;
    }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a (0x40-0x49: references)
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInSameCell, condition function)
bool Cmd_GetInSameCell_Eval(ConditionCheckParams& params, TESForm* target, void* param2, float& result)
{
    result = 0;
    TESObjectREFR* targetRef = target ? target->AsReference() : 0;
    TESObjectCELL* cell = params.m_actionRef ? params.m_actionRef->pParentCell : 0;
    TESObjectCELL* targetCell = targetRef ? targetRef->pParentCell : 0;
    if (cell && targetCell && cell == targetCell)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetInSameCell >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ca9b0

// @f4 0x1404caa60
namespace f4m_1404caa60 {
class TESNPC;
class TESClass;
class TESObjectCELL;
class TESObjectREFR;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESNPC* AsNPC() { return m_formType == 0x2d ? (TESNPC*)this : 0; }
    TESClass* AsClass() { return m_formType == 0x0d ? (TESClass*)this : 0; }
    TESObjectCELL* AsCell() { return m_formType == 0x3f ? (TESObjectCELL*)this : 0; }
    TESObjectREFR* AsReference() {
        const int formType = m_formType;
        return formType >= 0x40 && formType <= 0x49 ? (TESObjectREFR*)this : 0;
    }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (only the class is used here)
class TESNPC : public TESForm {
public:
    uint8_t pad20[0x240 - 0x20];
    TESClass* m_class;                  // 240
};

class TESClass : public TESForm {};
class TESObjectCELL : public TESForm {};

// stand-in: TESObjectREFR (only the fields used here)
class TESObjectREFR : public TESForm {
public:
    uint8_t pad20[0xb8 - 0x20];
    TESObjectCELL* m_parentCell;        // b8
    uint8_t padC0[0xe0 - 0xc0];
    TESForm* m_baseObject;              // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsClass, condition function)
bool Cmd_GetIsClass_Eval(ConditionCheckParams& params, TESForm* classForm, void* param2, float& result)
{
    result = 0;
    TESNPC* npc = 0;
    if (params.m_actionRef)
        npc = params.m_actionRef->m_baseObject->AsNPC();
    TESClass* cls = classForm ? classForm->AsClass() : 0;
    if (npc && cls && npc->m_class == cls)
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsClass >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404caa60

// @f4 0x1404cab00
namespace f4m_1404cab00 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Race : Form {};

struct RaceComponent
{
    const void* vtable;
    const Race* race;
};

// The actor-base components precede TESNPC's race component.
struct NPC : Form
{
    std::aligned_storage<0x48, 8>::type boundObjectData;
    std::aligned_storage<0x68, 8>::type actorBaseData;
    std::aligned_storage<0x18, 8>::type container;
    std::aligned_storage<0x10, 8>::type spellList;
    std::aligned_storage<0xa8, 8>::type aiForm;
    std::aligned_storage<0x10, 8>::type propertySheet;
    RaceComponent raceComponent;
};

struct EventSinkArray
{
    void* entries;
    uint32_t capacity;
    uint32_t count;
    void* allocator;
};

struct ActorValueEventSource
{
    uint32_t lockOwner;
    uint32_t lockDepth;
    EventSinkArray sinks;
    EventSinkArray pendingAdds;
    EventSinkArray pendingRemovals;
    int8_t notificationDepth;
};

struct __declspec(align(16)) ReferenceVector
{
    float x;
    float y;
    float z;
};

struct ObjectReference : Form
{
    const void* handleVtable;
    uint32_t referenceCount;
    const void* activeGraphSink;
    const void* animationGraphSink;
    const void* inventoryListSink;
    const void* animationGraphHolder;
    const void* keywordInterface;
    const void* actorValueInterface;
    ActorValueEventSource actorValueEvents;
    void* parentCell;
    ReferenceVector rotation;
    ReferenceVector position;
    const Form* baseForm;
};

struct ConditionTrace;
extern ConditionTrace* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
void FUN_141262e90(ConditionTrace* trace, const char* format, ...);

bool FUN_1404cab00(const ObjectReference* const* subject, const Form* argument, const void*, float* result)
{
    const uint32_t zero = 0;
    memcpy(result, &zero, sizeof(*result));
    const Race* race = 0;
    const NPC* npc = 0;
    if (const ObjectReference* reference = *subject)
    {
        const Form* baseForm = reference->baseForm;
        npc = baseForm->type == 0x2d ? static_cast<const NPC*>(baseForm) : 0;
    }
    if (argument)
        race = argument->type == 0x11 ? static_cast<const Race*>(argument) : 0;
    if (npc && race && npc->raceComponent.race == race)
        *result = 1.0f;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetIsRace >> %0.2f", static_cast<double>(*result));
    return true;
}
}   // namespace f4m_1404cab00

// @f4 0x1404caba0
namespace f4m_1404caba0 {
class TESObjectREFR;

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsCreatureType, condition function)
bool Cmd_GetIsCreatureType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsCreatureType >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404caba0

// @f4 0x1404cac00
namespace f4m_1404cac00 {
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESNPC (the actor base)
class TESNPC : public TESForm {
public:
    SEX GetSex();
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0xe0];
    TESForm* m_baseForm;                // e0
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetIsSex, condition function)
bool Cmd_GetIsSex_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        TESNPC* npc = params.m_actionRef->m_baseForm->m_formType == 0x2d ? (TESNPC*)params.m_actionRef->m_baseForm : 0;
        if (npc && npc->GetSex() == (int32_t)(uintptr_t)param1)
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetIsSex >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cac00

// @f4 0x1404cac90
namespace f4m_1404cac90 {
struct RaceForm {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual bool IsPlayable(void* arg);
};

struct Form {
    uint8_t field_00[0x1a];
    uint8_t formType;
};

struct ActorBase : Form {
    uint8_t field_1b[0x1b8 - 0x1b];
    RaceForm* race;
};

struct Reference : Form {
    uint8_t field_1b[0xe0 - 0x1b];
    Form* baseObject;
};

struct DiagnosticOutput;

struct ConditionContext {
    Reference* subject;
};

extern Reference* DAT_1459d9d18;
extern float DAT_1459d9cf4;
extern DiagnosticOutput* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern void FUN_141262e90(DiagnosticOutput*, const char*, ...);

inline ActorBase* GetActorBase(Reference* subject)
{
    if (subject->baseObject->formType != 0x2d)
        return 0;
    return static_cast<ActorBase*>(subject->baseObject);
}

bool FUN_1404cac90(ConditionContext* context, void*, void*, float* result)
{
    if (DAT_1459d9d18 == context->subject) {
        *result = DAT_1459d9cf4;
    } else {
        *result = 0.0f;
        if (context->subject) {
            ActorBase* actorBase = GetActorBase(context->subject);
            if (actorBase) {
                RaceForm* race = actorBase->race;
                if (race && race->IsPlayable(0))
                    *result = 1.0f;
            }
        }
        float value = *result;
        DAT_1459d9d18 = context->subject;
        DAT_1459d9cf4 = value;
    }
    if (DAT_146a8c830) {
        DiagnosticOutput* output = DAT_1458e0ae0;
        FUN_141262e90(output, "GetIsPlayableRace >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_1404cac90

// @f4 0x1404cad70
namespace f4m_1404cad70 {
class Actor;
class TESFaction;

// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESFaction* AsFaction() { return m_formType == 0x0e ? (TESFaction*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

class TESFaction : public TESForm {};

// stand-in: TESObjectREFR (virtuals up to Actor's faction query; only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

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
    virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8(); virtual void vf3E0();
    virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8(); virtual void vf400();
    virtual void vf408(); virtual void vf410(); virtual void vf418(); virtual void vf420();
    virtual void vf428(); virtual void vf430(); virtual void vf438(); virtual void vf440();
    virtual void vf448(); virtual void vf450(); virtual void vf458(); virtual void vf460();
    virtual void vf468(); virtual void vf470(); virtual void vf478(); virtual void vf480();
    virtual void vf488(); virtual void vf490(); virtual void vf498(); virtual void vf4A0();
    virtual void vf4A8(); virtual void vf4B0(); virtual void vf4B8(); virtual void vf4C0();
    virtual void vf4C8(); virtual void vf4D0(); virtual void vf4D8(); virtual void vf4E0();
    virtual void vf4E8(); virtual void vf4F0(); virtual void vf4F8(); virtual void vf500();
    virtual void vf508(); virtual void vf510(); virtual void vf518(); virtual void vf520();
    virtual void vf528(); virtual void vf530(); virtual void vf538(); virtual void vf540();
    virtual void vf548(); virtual void vf550(); virtual void vf558(); virtual void vf560();
    virtual void vf568(); virtual void vf570(); virtual void vf578(); virtual void vf580();
    virtual void vf588(); virtual void vf590(); virtual void vf598(); virtual void vf5A0();
    virtual void vf5A8(); virtual void vf5B0(); virtual void vf5B8(); virtual void vf5C0();
    virtual void vf5C8(); virtual void vf5D0(); virtual void vf5D8(); virtual void vf5E0();
    virtual void vf5E8(); virtual void vf5F0(); virtual void vf5F8(); virtual void vf600();
    virtual void vf608(); virtual void vf610(); virtual void vf618(); virtual void vf620();
    virtual void vf628(); virtual void vf630(); virtual void vf638(); virtual void vf640();
    virtual void vf648(); virtual void vf650(); virtual void vf658(); virtual void vf660();
    virtual void vf668(); virtual void vf670(); virtual void vf678(); virtual void vf680();
    virtual void vf688(); virtual void vf690(); virtual void vf698(); virtual void vf6A0();
    virtual void vf6A8(); virtual void vf6B0(); virtual void vf6B8(); virtual void vf6C0();
    virtual void vf6C8(); virtual void vf6D0(); virtual void vf6D8(); virtual void vf6E0();
    virtual void vf6E8(); virtual void vf6F0(); virtual void vf6F8(); virtual void vf700();
    virtual void vf708(); virtual void vf710(); virtual void vf718(); virtual void vf720();
    virtual void vf728(); virtual void vf730(); virtual void vf738(); virtual void vf740();
    virtual void vf748(); virtual void vf750(); virtual void vf758(); virtual void vf760();
    virtual void vf768(); virtual void vf770(); virtual void vf778(); virtual void vf780();
    virtual void vf788(); virtual void vf790(); virtual void vf798(); virtual void vf7A0();
    virtual void vf7A8(); virtual void vf7B0(); virtual void vf7B8(); virtual void vf7C0();
    virtual void vf7C8(); virtual void vf7D0(); virtual void vf7D8(); virtual void vf7E0();
    virtual void vf7E8(); virtual void vf7F0(); virtual void vf7F8(); virtual void vf800();
    virtual void vf808(); virtual void vf810(); virtual void vf818(); virtual void vf820();
    virtual void vf828(); virtual void vf830(); virtual void vf838(); virtual void vf840();
    virtual void vf848();
    virtual bool IsInFaction(const TESFaction* faction);   // 850

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

class Actor : public TESObjectREFR {};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// the last query, kept because conditions often ask the same thing many times in a row
extern TESFaction* DAT_1459d9ce0;                   // faction
extern TESObjectREFR* DAT_1459d9ce8;                // reference
extern float DAT_1459d9cf0;                         // result

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetInFaction, condition function)
bool Cmd_GetInFaction_Eval(ConditionCheckParams& params, TESForm* form, void* param2, float& result)
{
    result = 0;
    TESFaction* faction = form ? form->AsFaction() : 0;
    if (params.m_actionRef == DAT_1459d9ce8 && faction == DAT_1459d9ce0) {
        result = DAT_1459d9cf0;
    } else {
        if (!params.m_actionRef)
            return true;
        Actor* actor = params.m_actionRef->AsActor();
        if (!actor)
            return true;
        if (actor->IsInFaction(faction))
            result = 1.0f;
        TESObjectREFR* ref = params.m_actionRef;
        float value = result;
        DAT_1459d9ce0 = faction;
        DAT_1459d9ce8 = ref;
        DAT_1459d9cf0 = value;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetInFaction >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404cad70

// @f4 0x1404cae60
namespace f4m_1404cae60 {
extern "C" __declspec(thread) char DAT_146a8c830;

struct NodeW50 {
    char pad00[0x10];   // +0x00
    uint32_t f10;       // +0x10
    char pad14[0xcc];   // +0x14 .. +0xdf
    void* f_e0;         // +0xe0
    char pade8[0x18];   // +0xe8 .. +0xff
    void* f100;         // +0x100
};

class ObjW50 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual bool Check();
};

extern void* DAT_1458e0ae0;
extern void* DAT_1459d9cf8;
extern NodeW50* DAT_1459d9d00;
extern void* FUN_14008f820(void*);
extern void FUN_141262e90(void*, const char*, ...);

class ClsW50 {
public:
    NodeW50* f00;

    bool FUN_1404cae60(ObjW50* p2, int p3, float* out);
};

bool ClsW50::FUN_1404cae60(ObjW50* p2, int p3, float* out)
{
    *out = 0.0f;
    void* sel = 0;
    if (p2 != 0 && p2->Check()) {
        sel = p2;
    }
    if (f00 != 0 && sel != 0) {
        void* x;
        bool bit = (((f00->f10 >> 14) & 1) != 0);
        if (bit || f00 != DAT_1459d9d00) {
            x = FUN_14008f820(f00->f100);
            if (x == 0) {
                x = f00->f_e0;
            }
            NodeW50* n = f00;
            DAT_1459d9cf8 = x;
            DAT_1459d9d00 = n;
        } else {
            x = DAT_1459d9cf8;
        }
        if (x == sel) {
            *out = 1.0f;
        }
    }
    if (DAT_146a8c830 != 0) {
        FUN_141262e90(DAT_1458e0ae0, "GetIsID >> %0.2f", (double)*out);
    }
    return true;
}
}   // namespace f4m_1404cae60

// @f4 0x1404caf60
namespace f4m_1404caf60 {
// Condition function: 1 when the subject's voice type is the parameter, or is in the parameter when that is a form
// list. The last subject and its voice type are cached. With console output on, it logs the result.
// Written after the matched Skyrim SE source of the same condition (skyrim_decomp, CC0).

typedef unsigned char uint8_t;

// Private stand-ins until include/ has the types; layouts after CommonLibF4 and the code.
// src: CommonLibF4 TESForms.h (ENUM_FORM_ID; only the values used here)
enum class ENUM_FORM_ID
{
    kFLST = 0x5E,
    kVTYP = 0x65
};

class TESForm
{
public:
    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(formType); }   // src: CommonLibF4 TESForms.h

    unsigned char unknown000[0x1A];
    uint8_t formType;                    // src: CommonLibF4 TESForms.h
};

class BGSVoiceType;

class TESObjectREFR : public TESForm
{
public:
    BGSVoiceType* FUN_1403ee420();
};

// src: CommonLibF4 Script.h
struct ConditionCheckParams
{
    TESObjectREFR* actionRef;
    unsigned char unknown008[0x60];
};

class ConsoleLog;
extern ConsoleLog* DAT_1458e0ae0;                      // ConsoleLog::singleton (src: CommonLibF4 Console.h, id 689441)

class ConsoleLog
{
public:
    static ConsoleLog* GetSingleton() { return DAT_1458e0ae0; }   // src: CommonLibF4 Console.h
    void FUN_141262e90(const char* format, ...);
};

extern __declspec(thread) bool DAT_146a8c830;          // the thread's console output flag
extern TESObjectREFR* DAT_1459d9d10;                   // the last subject asked about
extern BGSVoiceType* DAT_1459d9d08;                    // and its voice type
int FUN_1404b07c0(TESForm* list, BGSVoiceType* form);

bool FUN_1404caf60(ConditionCheckParams& data, TESForm* parameter, void* otherParameter, float& result)
{
    result = 0.0f;
    if (data.actionRef)
    {
        BGSVoiceType* voice;
        if (data.actionRef == DAT_1459d9d10)
        {
            voice = DAT_1459d9d08;
        }
        else
        {
            voice = data.actionRef->FUN_1403ee420();
            DAT_1459d9d10 = data.actionRef;
            DAT_1459d9d08 = voice;
        }
        if (parameter)
        {
            switch (parameter->GetFormType())
            {
            case ENUM_FORM_ID::kFLST:
                if (FUN_1404b07c0(parameter, voice) >= 0)
                    result = 1.0f;
                break;
            case ENUM_FORM_ID::kVTYP:
                if (reinterpret_cast<TESForm*>(voice) == parameter)
                    result = 1.0f;
                break;
            }
        }
    }
    if (DAT_146a8c830)
        ConsoleLog::GetSingleton()->FUN_141262e90("GetIsVoiceType >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404caf60
