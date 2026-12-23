// src/f4staging/f4blk_1404d0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404d6180
namespace f4m_1404d6180 {
struct Form
{
    const void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t runtimeFlags;
    uint8_t type;
};

struct Actor : Form {};
struct VATSLogger;

extern VATSLogger* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

bool FUN_140d8bd80(Actor* actor);
const char* FUN_1401599b0(const Actor* actor);
void FUN_141262e90(VATSLogger* logger, const char* format, ...);

bool FUN_1404d6180(Form* const* subject, const void*, const void*, float* result)
{
    const uint32_t zero = 0;
    memcpy(result, &zero, sizeof(zero));

    Form* form = *subject;
    if (form)
    {
        Actor* actor = form->type == 0x41 ? static_cast<Actor*>(form) : nullptr;
        if (actor && FUN_140d8bd80(actor))
        {
            *result = 1.0f;
        }

        if (DAT_146a8c830)
        {
            const char* outcome = *result != 0.0f ? "Success" : "Fail";
            VATSLogger* logger = DAT_1458e0ae0;
            FUN_141262e90(logger, "%s player bribe try: %s", FUN_1401599b0(actor), outcome);
        }
    }
    return true;
}
}   // namespace f4m_1404d6180

// @f4 0x1404d6240
namespace f4m_1404d6240 {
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
    bool FUN_140d8bee0();               // whether the player intimidated the actor
};

const char* FUN_1401599b0(TESForm* form);           // the name of a form for console output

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

// src: string in the executable (console command table: GetIntimidateSuccess, condition function)
bool Cmd_GetIntimidateSuccess_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->FUN_140d8bee0())
            result = 1.0f;
        if (DAT_146a8c830) {
            const char* state = result != 0.0f ? "Success" : "Fail";
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s player intimidate try: %s", FUN_1401599b0((TESForm*)actor), state);
        }
    }
    return true;
}
}   // namespace f4m_1404d6240

// @f4 0x1404d6300
namespace f4m_1404d6300 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: AIProcess
struct AIProcess {
    bool FUN_140e447f0();               // whether the actor is being arrested
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x300 - 0x1b];
    AIProcess* m_currentProcess;        // 300
};

const char* FUN_1401599b0(TESForm* form);           // the name of a form for console output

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

// src: string in the executable (console command table: GetArrestedState, condition function)
bool Cmd_GetArrestedState_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->m_currentProcess && actor->m_currentProcess->FUN_140e447f0())
            result = 1.0f;
        if (DAT_146a8c830) {
            const char* state = result != 0.0f ? "True" : "False";
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s arrested state: %s", FUN_1401599b0((TESForm*)actor), state);
        }
    }
    return true;
}
}   // namespace f4m_1404d6300

// @f4 0x1404d63c0
namespace f4m_1404d63c0 {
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
    bool FUN_140d85080();               // whether the actor is arresting someone
};

const char* FUN_1401599b0(TESForm* form);           // the name of a form for console output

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

// src: string in the executable (console command table: GetArrestingActor, condition function)
bool Cmd_GetArrestingActor_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (params.m_actionRef) {
        Actor* actor = params.m_actionRef->AsActor();
        if (actor && actor->FUN_140d85080())
            result = 1.0f;
        if (DAT_146a8c830) {
            const char* state = result != 0.0f ? "True" : "False";
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s arresting an actor: %s", FUN_1401599b0((TESForm*)actor), state);
        }
    }
    return true;
}
}   // namespace f4m_1404d63c0

// @f4 0x1404d6b80
namespace f4m_1404d6b80 {
// stand-in: TESForm (only the form type is used here)
class TESForm {
public:
    TESForm* AsDamageType() { return m_formType == 0xc ? this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: what a perk entry point condition is evaluated on
struct ConditionCheckParams {
    uint8_t pad00[0x38];
    TESForm* m_damageTypes[5];          // 38
};


// src: string in the executable (console command table: EPIsDamageType, condition function)
bool Cmd_EPIsDamageType_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    if (param1) {
        int32_t searching = 1;
        for (uint32_t i = 0; i < 5 && searching == 1; ++i) {
            TESForm* form = params.m_damageTypes[i];
            if (form) {
                if (form->m_formType == 0xc && param1 == form)
                    result = 1.0f;
                searching = result == 0.0f;
            }
        }
    }
    return true;
}
}   // namespace f4m_1404d6b80
