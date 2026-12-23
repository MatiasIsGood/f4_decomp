// src/f4staging/f4blk_1404d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404d7030
namespace f4m_1404d7030 {
class Actor;
class TESNPC;

// stand-in: TESForm (virtuals up to the editor ID getter)
class TESForm {
public:
    virtual ~TESForm();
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
    virtual void vf1C8();
    virtual const char* GetFormEditorID();  // 1d0

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: TESFullName (only the name getter is used here)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual const char* GetFullName();  // 40
};

// stand-in: a TESNPC up to its TESFullName component
class TESNPCBase : public TESForm {
public:
    uint8_t pad20[0x120 - 0x20];
};

// stand-in: TESNPC
class TESNPC : public TESNPCBase, public TESFullName {};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140e146b0(TESForm* spell); // whether the actor has the spell
    TESNPC* FUN_140d702a0();            // the actor's base object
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

// src: string in the executable (console command table: HasSpell, condition function)
bool Cmd_HasSpell_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    TESForm* spell = (TESForm*)param1;
    if (!spell || !params.m_actionRef)
        return true;
    Actor* actor = params.m_actionRef->AsActor();
    if (!actor)
        return true;
    result = actor->FUN_140e146b0(spell) ? 1.0f : 0.0f;
    if (DAT_146a8c830) {
        TESNPC* base = actor->FUN_140d702a0();
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("%s HasSpell %s >> %0.2f", base->GetFullName(), spell->GetFormEditorID(), result);
    }
    return true;
}
}   // namespace f4m_1404d7030

// @f4 0x1404d7390
namespace f4m_1404d7390 {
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
    uint16_t FUN_140d79e90();           // the actor's level
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {};

extern PlayerCharacter* DAT_145aa4388;  // the player

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: LevelMinusPCLevel, condition function)
bool Cmd_LevelMinusPCLevel_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    int32_t level = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            level = actor->FUN_140d79e90();
    }
    result = (float)(level - DAT_145aa4388->FUN_140d79e90());
    return true;
}
}   // namespace f4m_1404d7390

// @f4 0x1404d73f0
namespace f4m_1404d73f0 {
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
    bool IsStaggered() const { return (m_flags134 >> 9) & 1; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bit 9: staggered)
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

// src: string in the executable (console command table: IsStaggered, condition function)
bool Cmd_IsStaggered_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->IsStaggered())
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsStaggered >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d73f0

// @f4 0x1404d7470
namespace f4m_1404d7470 {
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
    bool IsRecoiling() const { return (m_flags134 & 0xc0) != 0; }

    uint8_t pad20[0x134 - 0x20];
    uint32_t m_flags134;                // 134 (bits 6-7: recoil state)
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

// src: string in the executable (console command table: IsRecoiling, condition function)
bool Cmd_IsRecoiling_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->IsRecoiling())
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("IsRecoiling >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d7470

// @f4 0x1404d74f0
namespace f4m_1404d74f0 {
struct TESForm
{
    void* vtable;
    void* unk08;
    uint32_t unk10;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

struct Actor;
struct ConsoleLog;

struct ConditionValue
{
    float value;
};

bool FUN_140daf800(Actor* actor);
void FUN_141262e90(ConsoleLog* log, const char* format, ...);

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

// Condition "IsPathing": 1.0 when the subject is an actor that is pathing, else 0.0.
// Prints the value when the thread's condition debug output is on.
bool FUN_1404d74f0(TESForm** subject, void* parameter1, void* parameter2, ConditionValue* result)
{
    ConditionValue cleared = {0.0f};
    *result = cleared;
    TESForm* form = *subject;
    if (form)
    {
        Actor* actor = form->formType == 0x41 ? reinterpret_cast<Actor*>(form) : 0;
        if (actor && FUN_140daf800(actor))
            result->value = 1.0f;
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "IsPathing >> %0.2f", result->value);
    return true;
}
}   // namespace f4m_1404d74f0

// @f4 0x1404d7570
namespace f4m_1404d7570 {
class Actor;

// stand-in: TESObjectREFR (only the form fields used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESObjectREFR* m_baseObject;        // e0
};

// stand-in: the actor's AI process (only the flags used here)
struct AIProcess {
    uint8_t pad00[0x3c];
    uint32_t m_flags3C;                 // 3c (bit 8: requesting blocked idles)
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool IsUnderWater() const { return (m_flags43C >> 31) & 1; }
    bool IsProtected() const { return (m_flags43C >> 19) & 1; }

    uint8_t padE8[0x300 - 0xe8];
    AIProcess* m_currentProcess;        // 300
    uint8_t pad308[0x43c - 0x308];
    uint32_t m_flags43C;                // 43c
};

// the reference as an actor, or null
inline Actor* AsActor(TESObjectREFR* ref)
{
    return ref ? ref->AsActor() : 0;
}

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};

// src: string in the executable (console command table: IsProtected, condition function)
bool Cmd_IsProtected_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef->AsActor()) {
        if (params.m_actionRef) {
            Actor* actor = params.m_actionRef->AsActor();
            if (actor && actor->IsProtected())
                result = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_1404d7570

// @f4 0x1404d77b0
namespace f4m_1404d77b0 {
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
    bool FUN_140d72c90(uint32_t flag);  // whether an actor flag is set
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

// src: string in the executable (console command table: GetAllowWorldInteractions, condition function)
bool Cmd_GetAllowWorldInteractions_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 1.0f;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = actor->FUN_140d72c90(9) ? 0.0f : 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("AllowWorldInteractions: >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d77b0

// @f4 0x1404d79d0
namespace f4m_1404d79d0 {
// stand-in: CombatGroup
struct CombatGroup {
    uint8_t pad00[0x30];
    uint32_t m_memberCount;             // 30
};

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
    virtual CombatGroup* vf790();       // 790: the actor's combat group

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

// src: string in the executable (console command table: GetCombatGroupMemberCount, condition function)
bool Cmd_GetCombatGroupMemberCount_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            CombatGroup* group = actor->vf790();
            if (group)
                result = (float)group->m_memberCount;
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetCombatGroupMemberCount >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d79d0

// @f4 0x1404d7a60
namespace f4m_1404d7a60 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d736b0();               // whether the actor is a player teammate
    bool FUN_140d73610();               // whether the actor is a follower of the player
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    int32_t FUN_140eb3c80(Actor* actor);    // the relationship rank of the player with an actor
};

extern PlayerCharacter* DAT_145aa4388;              // the player

int32_t FUN_140588d10(int32_t level);   // the relationship rank value of a level (3: friend)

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

// src: string in the executable (console command table: IsInFriendStatewithPlayer, condition function)
bool Cmd_IsInFriendStatewithPlayer_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && (actor->FUN_140d736b0() || actor->FUN_140d73610()
                || DAT_145aa4388->FUN_140eb3c80(actor) >= FUN_140588d10(3)))
            result = 1.0f;
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Is in Friend state >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d7a60

// @f4 0x1404d7b20
namespace f4m_1404d7b20 {
struct Form_1404d7b20 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

extern "C" {
extern __declspec(thread) uint8_t DAT_146a8c830;
extern void* DAT_1458e0ae0;
bool FUN_140d736b0(Form_1404d7b20* form);
void FUN_141262e90(void* logger, const char* fmt, ...);
}

static inline Form_1404d7b20* AsActor_1404d7b20(Form_1404d7b20* f) {
    return (f->formType == 0x41) ? f : 0;
}

// Evaluates condition IsBribed on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition_1404d7b20(Form_1404d7b20** refPtr, void* a2, void* a3, float* outVal)
{
    *outVal = 0.0f;
    if (*refPtr != NULL) {
        Form_1404d7b20* actor = AsActor_1404d7b20(*refPtr);
        if (actor != NULL && FUN_140d736b0(actor)) {
            *outVal = 1.0f;
        }
    }
    if (DAT_146a8c830 != 0) {
        FUN_141262e90(DAT_1458e0ae0, "IsBribed >> %0.2f", (double)*outVal);
    }
    return true;
}
}   // namespace f4m_1404d7b20

// @f4 0x1404d7ba0
namespace f4m_1404d7ba0 {
struct Form_1404d7ba0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

extern "C" {
extern __declspec(thread) uint8_t DAT_146a8c830;
extern void* DAT_1458e0ae0;
bool FUN_140d73610(Form_1404d7ba0* form);
void FUN_141262e90(void* logger, const char* fmt, ...);
}

static inline Form_1404d7ba0* AsActor_1404d7ba0(Form_1404d7ba0* f) {
    return (f->formType == 0x41) ? f : 0;
}

// Evaluates condition Is_Intimidated on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition_1404d7ba0(Form_1404d7ba0** refPtr, void* a2, void* a3, float* outVal)
{
    *outVal = 0.0f;
    if (*refPtr != NULL) {
        Form_1404d7ba0* actor = AsActor_1404d7ba0(*refPtr);
        if (actor != NULL && FUN_140d73610(actor)) {
            *outVal = 1.0f;
        }
    }
    if (DAT_146a8c830 != 0) {
        FUN_141262e90(DAT_1458e0ae0, "Is Intimidated >> %0.2f", (double)*outVal);
    }
    return true;
}
}   // namespace f4m_1404d7ba0

// @f4 0x1404d7cf0
namespace f4m_1404d7cf0 {
struct Form_1404d7cf0 {
    uint8_t pad00[0x1a];
    uint8_t formType;
};

extern "C" {
extern __declspec(thread) uint8_t DAT_146a8c830;
extern void* DAT_1458e0ae0;
bool FUN_140dff300(Form_1404d7cf0* form);
void FUN_141262e90(void* logger, const char* fmt, ...);
}

static inline Form_1404d7cf0* AsActor_1404d7cf0(Form_1404d7cf0* f) {
    return (f->formType == 0x41) ? f : 0;
}

// Evaluates condition Is_Ignoring_Combat on target actor and writes 0 or 1 float result.
// src: reasoned name
bool EvalCondition_1404d7cf0(Form_1404d7cf0** refPtr, void* a2, void* a3, float* outVal)
{
    *outVal = 0.0f;
    if (*refPtr != NULL) {
        Form_1404d7cf0* actor = AsActor_1404d7cf0(*refPtr);
        if (actor != NULL && FUN_140dff300(actor)) {
            *outVal = 1.0f;
        }
    }
    if (DAT_146a8c830 != 0) {
        FUN_141262e90(DAT_1458e0ae0, "Is Ignoring Combat >> %0.2f", (double)*outVal);
    }
    return true;
}
}   // namespace f4m_1404d7cf0

// @f4 0x1404d7d70
namespace f4m_1404d7d70 {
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
    float FUN_140dac2e0();              // the light level at the actor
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

// src: string in the executable (console command table: GetLightLevel, condition function)
bool Cmd_GetLightLevel_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = actor->FUN_140dac2e0();
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Get Light Level >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d7d70

// @f4 0x1404d7df0
namespace f4m_1404d7df0 {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t id;
    uint16_t recordFlags;
    uint8_t type;
};

struct Actor : Form
{
};

struct ConditionSubject
{
    Form* form;
};

bool FUN_140db6020(Actor* actor);

bool FUN_1404d7df0(const ConditionSubject* subject, const void*, const void*, void* result)
{
    const float zero = 0.0f;
    memcpy(result, &zero, sizeof(zero));
    Form* form = subject->form;
    if (form)
    {
        Actor* actor = form->type == 0x41 ? static_cast<Actor*>(form) : 0;
        if (actor && FUN_140db6020(actor))
        {
            const float one = 1.0f;
            memcpy(result, &one, sizeof(one));
        }
    }
    return true;
}
}   // namespace f4m_1404d7df0

// @f4 0x1404d7e40
namespace f4m_1404d7e40 {
class TESObjectREFR;

extern "C" __declspec(dllimport) uint64_t __stdcall GetTickCount64();

// stand-in: PlayerCharacter (only the play time clock is used here)
class PlayerCharacter {
public:
    bool IsPlayTimePaused() const { return (m_playerFlags & 0x20) != 0; }
    void ResetPlayTimeTick()
    {
        if (!IsPlayTimePaused())
            m_lastPlayTimeTick = GetTickCount64();
    }
    void UpdatePlayTime()
    {
        if (!IsPlayTimePaused()) {
            m_playTime += GetTickCount64() - m_lastPlayTimeTick;
            ResetPlayTimeTick();
        }
    }
    uint64_t GetPlayTime()
    {
        UpdatePlayTime();
        return m_playTime;
    }

    uint8_t pad000[0xc08];
    uint64_t m_lastPlayTimeTick;        // c08
    uint64_t m_playTime;                // c10 (milliseconds of real time played)
    uint8_t padc18[0xe02 - 0xc18];
    uint8_t m_playerFlags;              // e02
};

extern PlayerCharacter* DAT_145aa4388;  // the player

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

// src: string in the executable (console command table: GetRealHoursPassed, condition function)
bool Cmd_GetRealHoursPassed_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    result = (float)DAT_145aa4388->GetPlayTime() * 0.001f * (1.0f / 60.0f) * (1.0f / 60.0f);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Get Real Hours Passed >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d7e40

// @f4 0x1404d7f20
namespace f4m_1404d7f20 {
// A form's type byte; +0x1a is the record type.  src: reasoned name (TESForm layout)
struct TESForm {
    uint8_t pad00[0x1a];
    uint8_t formType; // +0x1a
};

// A placed reference and the base form it instances.  src: reasoned name (TESObjectREFR layout)
struct TESObjectREFR {
    uint8_t pad00[0xe0];
    TESForm* baseForm; // +0xe0
};

// The lock state stored on a reference's extra data.  src: reasoned name
struct LockState {
    uint8_t pad00[0x10];
    uint8_t flags; // +0x10, bit 0 set while the door is locked
};

// The scripting log channel.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// Debug output gate, a per-thread flag.  src: reasoned name
extern "C" __declspec(thread) uint8_t DAT_146a8c830;

// "IsUnlockedDoor >> %0.f".  src: STRING
extern "C" char DAT_142c96b68[];

// Returns the lock state attached to a reference, or NULL.  src: reasoned name
extern "C" void* FUN_14047fee0(void* reference);

// Formatted debug output.  src: reasoned name
extern "C" void FUN_141262e90(void* channel, const char* format, ...);

// Reports through a float result whether the reference is a door that is
// currently unlocked.  src: STRING "IsUnlockedDoor >> %0.f"
bool IsUnlockedDoor(void* handle, void* unused1, void* unused2, float* result)
{
    // +0.0f as a bit pattern, so the result is clear even for a non-door.
    *(uint32_t*)result = 0;

    TESObjectREFR* reference = *(TESObjectREFR**)handle;
    if (reference != NULL && reference->baseForm->formType == 0x20) {
        LockState* lock = (LockState*)FUN_14047fee0(reference);
        *result = (lock != NULL && (lock->flags & 1) != 0) ? 0.0f : 1.0f;
    }

    if (DAT_146a8c830 != 0)
        FUN_141262e90(DAT_1458e0ae0, DAT_142c96b68, *result);

    return true;
}
}   // namespace f4m_1404d7f20

// @f4 0x1404d7fc0
namespace f4m_1404d7fc0 {
// src: PC_PDB_2019 TESForm (the virtual functions this function calls)
class TESForm {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual bool Unk180() const;
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual bool Unk3a8() const;

    void* sourceFiles;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t sInGameFormFlags;
    uint8_t cFormType;
};

class TESBoundObject : public TESForm {
};

class MagicItem : public TESBoundObject {
};

// The base object of a reference, at 0xe0.  src: PC_PDB_2019 TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    TESBoundObject* GetObjectReference() const { return pObjectReference; }

    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    TESBoundObject* pObjectReference;
};

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool IsPoisonConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404d7fc0
bool Script::IsPoisonConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    TESBoundObject* pObject = arData.pActionRef ? arData.pActionRef->GetObjectReference() : nullptr;
    if (pObject) {
        MagicItem* pItem = pObject->Unk180() ? static_cast<MagicItem*>(pObject) : nullptr;
        afReturnValue = (pItem && pItem->Unk3a8()) ? 1.0f : 0.0f;
    }
    return true;
}
}   // namespace f4m_1404d7fc0
