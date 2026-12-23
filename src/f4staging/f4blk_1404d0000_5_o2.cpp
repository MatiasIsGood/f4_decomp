// src/f4staging/f4blk_1404d0000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>
#include "Actor.h"
#include <string.h>

// @f4 0x1404d5120
namespace f4m_1404d5120 {
class Actor;

// stand-in: AIProcess (only the pathing target queries are used here)
class AIProcess {
public:
    const NiPoint3& FUN_140e48df0();    // the pathing target angle offset
};

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor (only the process is used here)
class Actor : public TESObjectREFR {
public:
    int32_t FUN_140db8920();            // the process level (0: high)

    uint8_t pad20[0x300 - 0x20];
    AIProcess* m_currentProcess;        // 300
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
extern float DAT_1436f070c;                         // degrees per radian

// src: string in the executable (console command table: GetPathingTargetAngleOffset, condition function)
bool Cmd_GetPathingTargetAngleOffset_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            AIProcess* process = actor->m_currentProcess;
            if (actor->FUN_140db8920() == 0) {
                const NiPoint3& offset = process->FUN_140e48df0();
                const int32_t axis = (int32_t)(intptr_t)param1;
                float angle;
                switch (axis) {
                case 'X':
                    angle = DAT_1436f070c * offset.x;
                    break;
                case 'Y':
                    angle = DAT_1436f070c * offset.y;
                    break;
                case 'Z':
                    angle = DAT_1436f070c * offset.z;
                    break;
                default:
                    DAT_1458e0ae0->FUN_141262e90("GetPathingTargetAngleOffset: Wrong axis value");
                    angle = 0.0f;
                    break;
                }
                if (angle > 360.0f)
                    angle = fmodf(angle, 360.0f);
                else if (!(angle >= 0.0f))
                    angle = fmodf(angle, 360.0f) + 360.0f;
                result = angle;
                if (DAT_146a8c830)
                    DAT_1458e0ae0->FUN_141262e90("GetPathingTargetAngleOffset: %c >> %0.2f", axis, angle);
            } else {
                DAT_1458e0ae0->FUN_141262e90("GetPathingTargetAngleOffset: actor is not in High Process");
            }
        } else {
            DAT_1458e0ae0->FUN_141262e90("GetPathingTargetAngleOffset: Reference is not an actor");
        }
    } else {
        DAT_1458e0ae0->FUN_141262e90("GetPathingTargetAngleOffset: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404d5120

// @f4 0x1404d5950
namespace f4m_1404d5950 {
// src: the function's own diagnostics name it "GetPlayerAction".
struct BGSProcess;

struct ActorRef {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    char unk018;
    char unk019;
    char formType;   // 0x1a: 0x41 marks an actor reference
    char unk01b;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    uint64_t unk2a8;
    uint64_t unk2b0;
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    BGSProcess* process;   // 0x300
};

struct ActionArgs {
    ActorRef* reference;   // 0x00
};

extern "C" {
extern void* DAT_1458e0ae0;
int  FUN_140e47530(BGSProcess* process);
void FUN_141262e90(void* log, const char* message);
}

bool GetPlayerAction(ActionArgs* args, void* unusedA, void* unusedB, float* out)
{
    ActorRef* ref = args->reference;
    if (ref) {
        ActorRef* actor = ref->formType == 'A' ? ref : nullptr;
        if (actor) {
            BGSProcess* process = actor->process;
            if (process) {
                *out = (float)FUN_140e47530(process);
            } else {
                FUN_141262e90(DAT_1458e0ae0, "GetPlayerAction: actor has no process");
            }
        } else {
            FUN_141262e90(DAT_1458e0ae0, "GetPlayerAction: Reference is not an actor");
        }
    } else {
        FUN_141262e90(DAT_1458e0ae0, "GetPlayerAction: No reference passed in");
    }
    return true;
}
}   // namespace f4m_1404d5950

// @f4 0x1404d59d0
namespace f4m_1404d59d0 {
extern "C" bool FUN_140e13a10(void *form);
extern "C" void FUN_141262e90(void *sink, const char *format, ...);
extern "C" void *DAT_1458e0ae0;
extern "C" __declspec(thread) char DAT_146a8c830;

// Reports whether the caster's held form is dual casting, and writes the magnitude it casts with. The magnitude is
// zero unless the form is the one kind the dual casting check accepts and that check passes.
bool FUN_1404d59d0(void **caster, void *second, void *third, float *magnitude)
{
    *magnitude = 0.0f;

    void *dualForm = 0;

    if (*caster != 0) {
        void *form = *caster;
        dualForm = (*(char *)((char *)form + 0x1a) == 'A') ? form : 0;
    }

    float value;
    if (dualForm != 0 && FUN_140e13a10(dualForm))
        value = 1.0f;
    else
        value = 0.0f;

    *magnitude = value;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "IsDualCasting>> %0.2f", (double)value);

    return true;
}
}   // namespace f4m_1404d59d0

// @f4 0x1404d5a60
namespace f4m_1404d5a60 {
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
    bool WasDualCast() const { return (m_flags >> 30) & 1; }

    uint8_t pad1b[0x43c - 0x1b];
    uint32_t m_flags;                   // 43c
};

// stand-in: what a condition function is evaluated on (the subject reference comes first)
struct ConditionCheckParams {
    TESObjectREFR* m_actionRef;         // 00
};


// src: string in the executable (console command table: EffectWasDualCast, condition function)
bool Cmd_EffectWasDualCast_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    result = actor && actor->WasDualCast() ? 1.0f : 0.0f;
    return true;
}
}   // namespace f4m_1404d5a60

// @f4 0x1404d5ab0
namespace f4m_1404d5ab0 {
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

class TESFaction;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESFaction* FUN_140d7ed10();        // the actor's crime faction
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

// src: string in the executable (console command table: GetIsCrimeFaction, condition function)
bool Cmd_GetIsCrimeFaction_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor) {
            if (actor->FUN_140d7ed10() == param1)
                result = 1.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetCrimeFaction results is >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1404d5ab0

// @f4 0x1404d5b40
namespace f4m_1404d5b40 {
// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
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

// stand-in: the player character (only the jail sentence is used here)
struct PlayerCharacter {
    uint8_t pad00[0xa30];
    uint32_t m_daysInJail;              // a30
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// src: string in the executable (console command table: GetDaysInJail, condition function)
bool Cmd_GetDaysInJail_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            result = (float)DAT_145aa4388->m_daysInJail;
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("Player will serve %0.2f days in jail", result);
    }
    return true;
}
}   // namespace f4m_1404d5b40

// @f4 0x1404d5bd0
namespace f4m_1404d5bd0 {
struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t revision;
    uint8_t formType;
};

struct Actor : Form {};
struct ConditionReference
{
    Form* form;
};

struct DebugLog;
extern DebugLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

bool FUN_140e13750(const Actor* actor, const void* castingSource);
void FUN_141262e90(DebugLog* log, const char* format, ...);

bool FUN_1404d5bd0(const ConditionReference* reference, const void* conditionArgument1, const void* conditionArgument2, float* result)
{
    const float defaultState = 0.0f;
    memcpy(result, &defaultState, sizeof(defaultState));
    Form* form = reference->form;
    const uint8_t actorFormType = 0x41;
    Actor* actor = form ? (form->formType == actorFormType ? static_cast<Actor*>(form) : 0) : 0;
    const float castingState = actor && FUN_140e13750(actor, 0) ? 1.0f : 0.0f;
    *result = castingState;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "IsCasting>> %0.2f", static_cast<double>(castingState));
    return true;
}
}   // namespace f4m_1404d5bd0

// @f4 0x1404d5c60
namespace f4m_1404d5c60 {
struct Form
{
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t revision;
    uint8_t formType;
};

struct Actor : Form {};
struct ConditionReference
{
    Form* form;
};

struct DebugLog;
extern DebugLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

bool FUN_140d8a610(const Actor* actor);
void FUN_141262e90(DebugLog* log, const char* format, ...);

bool FUN_1404d5c60(const ConditionReference* reference, const void* conditionArgument1,
                    const void* conditionArgument2, float* result)
{
    const float defaultState = 0.0f;
    memcpy(result, &defaultState, sizeof(defaultState));
    Form* form = reference->form;
    const uint8_t actorFormType = 0x41;
    Actor* actor = form ? (form->formType == actorFormType ? static_cast<Actor*>(form) : 0) : 0;
    const float favorState = actor && FUN_140d8a610(actor) ? 1.0f : 0.0f;
    *result = favorState;

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Favor State>> %0.2f", static_cast<double>(favorState));
    return true;
}
}   // namespace f4m_1404d5c60

// @f4 0x1404d5cf0
namespace f4m_1404d5cf0 {
// stand-in: what the equipped-item visitor closure captures (the result to set)
struct TwoHandedCheck {
    float* m_result;                    // 00
};

// stand-in: the functor handed to the equipped-item visitor
struct TwoHandedCheckFunctor {
    TwoHandedCheck* m_check;            // 00
};

// stand-in: AIProcess (the actor's current process)
class AIProcess {
public:
    void FUN_1404dc570(uint8_t type, TwoHandedCheckFunctor& functor);  // visits the equipped items of a type
};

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
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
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

// src: string in the executable (console command table: HasTwoHandedWeaponEquipped, condition function)
bool Cmd_HasTwoHandedWeaponEquipped_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess) {
            TwoHandedCheck check;
            check.m_result = &result;
            TwoHandedCheckFunctor functor;
            functor.m_check = &check;
            actor->m_currentProcess->FUN_1404dc570(0x2b, functor);
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Has Two-Handed Weapon Equipped >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404d5cf0

// @f4 0x1404d5ea0
namespace f4m_1404d5ea0 {
class TESFaction;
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
    TESFaction* FUN_140d7ed10();        // the crime faction of the actor
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    uint32_t FUN_140eb44f0(TESFaction* faction);    // the infamy crime gold the player has with a faction
};

extern PlayerCharacter* DAT_145aa4388;              // the player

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

// src: string in the executable (console command table: GetInfamy, condition function)
bool Cmd_GetInfamy_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESFaction* faction = (TESFaction*)param1;
    result = 0;
    if (!faction && params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor)
            faction = actor->FUN_140d7ed10();
    }
    if (faction)
        result = (float)DAT_145aa4388->FUN_140eb44f0(faction);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Total  Infamy Crime Gold of %.02f to the player", result);
    return true;
}
}   // namespace f4m_1404d5ea0

// @f4 0x1404d5f40
namespace f4m_1404d5f40 {
// The common head of every form.  src: modding community
struct TESForm {
    void* vtable;
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
};

// The subject of a condition check.
struct ConditionSubject {
    TESForm* subject;
};

extern void* DAT_145aa4388;
extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
TESForm* FUN_140d7ed10(TESForm* reference);
uint32_t FUN_140eb45e0(void* manager, TESForm* form);
void FUN_141262e90(void* console, const char* format, ...);

// Reports the violent crime gold of a faction (or of the subject's faction) and echoes it to the console when enabled.
bool FUN_1404d5f40(ConditionSubject* params, TESForm* faction, void* unused, float* result) {
    *result = 0.0f;
    if (!faction) {
        TESForm* subject = params->subject;
        if (subject) {
            TESForm* reference = subject->formType == 0x41 ? subject : nullptr;
            if (reference) {
                faction = FUN_140d7ed10(reference);
            }
        }
    }
    if (faction) {
        *result = static_cast<float>(FUN_140eb45e0(DAT_145aa4388, faction));
    }
    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "Total Violent Infamy Crime Gold of %.02f to the player", *result);
    }
    return true;
}
}   // namespace f4m_1404d5f40

// @f4 0x1404d5fe0
namespace f4m_1404d5fe0 {
struct Object_1404d5fe0
{
    char pad00[0x1a];
    uint8_t type;               // 0x1a
};

struct Subject_1404d5fe0
{
    Object_1404d5fe0* object;
};

struct Target_1404d5fe0;

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;
extern void* DAT_145aa4388;

Target_1404d5fe0* FUN_140d7ed10(Object_1404d5fe0* object, Subject_1404d5fe0* subject);
uint32_t FUN_140eb46c0(void* manager, Target_1404d5fe0* target);
void FUN_141262e90(void* log, const char* format, ...);

// Condition function (src: STRING "Total Non Violent Infamy Crime Gold of %.02f to the player").
bool FUN_1404d5fe0(Subject_1404d5fe0* subject, Target_1404d5fe0* target, void* parameter2, float* result)
{
    *result = 0.0f;
    if (!target)
    {
        Object_1404d5fe0* object = subject->object;
        Object_1404d5fe0* candidate = 0;
        if (object)
            candidate = object->type == 0x41 ? object : 0;
        if (candidate)
            target = FUN_140d7ed10(candidate, subject);
    }
    if (target)
        *result = (float)FUN_140eb46c0(DAT_145aa4388, target);
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "Total Non Violent Infamy Crime Gold of %.02f to the player", *result);
    return true;
}
}   // namespace f4m_1404d5fe0
