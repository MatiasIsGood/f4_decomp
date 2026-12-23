// src/f4staging/f4blk_1404c0000_a_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404ca0b0
namespace f4m_1404ca0b0 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type, the base object and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* FUN_14040bc60();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xe0 - 0x1b];
    TESForm* m_baseObject;              // e0
};

// stand-in: AIProcess
class AIProcess {
public:
    bool FUN_140e79550();               // whether the actor is in its bleedout animation
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t GetLifeState() const { return (m_actorFlags >> 17) & 0xf; }

    uint8_t pad0e8[0x130 - 0xe8];
    uint32_t m_actorFlags;              // 130
    uint8_t pad134[0x300 - 0x134];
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

// src: string in the executable (console command table: IsBleedingOut, condition function)
bool Cmd_IsBleedingOut_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        const int32_t lifeState = actor->GetLifeState();
        if (lifeState == 7 || lifeState == 8
                || (actor->m_currentProcess && actor->m_currentProcess->FUN_140e79550()))
            result = 1.0f;
    }
    if (DAT_146a8c830 && actor) {
        const char* negation = result == 1.0f ? "" : " NOT";
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("%s is%s bleeding out.", actor->FUN_14040bc60(), negation);
    }
    return true;
}
}   // namespace f4m_1404ca0b0

// @f4 0x1404ca240
namespace f4m_1404ca240 {
class Actor;
class TESForm;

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
    bool FUN_140d71c70();               // whether the actor may fly
};

const char* FUN_14040bc60(TESObjectREFR* ref);      // the display name of a reference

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

// src: string in the executable (console command table: IsAllowedToFly, condition function)
bool Cmd_IsAllowedToFly_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    result = (actor && actor->FUN_140d71c70()) ? 1.0f : 0.0f;
    if (DAT_146a8c830 && actor) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is allowed to fly.", FUN_14040bc60(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not allowed to fly.", FUN_14040bc60(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ca240

// @f4 0x1404ca300
namespace f4m_1404ca300 {
class Actor;

// stand-in: TESObjectREFR (only the form type and the display name are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }
    const char* FUN_14040bc60();        // the reference's display name

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_140d71d10();               // whether the actor can fly where it is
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

// src: string in the executable (console command table: CanFlyHere, condition function)
bool Cmd_CanFlyHere_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor)
        result = actor->FUN_140d71d10() ? 1.0f : 0.0f;
    if (DAT_146a8c830) {
        if (actor) {
            ConsoleLog* log = DAT_1458e0ae0;
            if (result != 0.0f)
                log->FUN_141262e90("%s can fly here.", params.m_actionRef->FUN_14040bc60());
            else
                log->FUN_141262e90("%s cannot fly here.", params.m_actionRef->FUN_14040bc60());
        } else {
            DAT_1458e0ae0->FUN_141262e90("The reference does not exist or is not an actor.");
        }
    }
    return true;
}
}   // namespace f4m_1404ca300
