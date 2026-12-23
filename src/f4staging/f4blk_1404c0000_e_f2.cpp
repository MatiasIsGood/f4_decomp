// src/f4staging/f4blk_1404c0000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>

// @f4 0x1404ce4e0
namespace f4m_1404ce4e0 {
class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorState (movement and life state flags of an actor)
struct ActorState {
    uint8_t pad00[0x08];
    uint32_t m_flags1;                  // 08
    uint32_t m_flags2;                  // 0c
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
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

// src: string in the executable (console command table: GetUnconscious, condition function)
bool Cmd_GetUnconscious_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor) {
        if ((actor->m_actorState.m_flags1 & 0x1e0000) == 0x60000)
            result = 1.0f;
        if (DAT_146a8c830) {
            if (result != 0.0f) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("%s is unconscious", FUN_14040bc60(actor));
            } else {
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("%s is not unconscious", FUN_14040bc60(actor));
            }
        }
    }
    return true;
}
}   // namespace f4m_1404ce4e0

// @f4 0x1404ce590
namespace f4m_1404ce590 {
// Thread-local flag tested before the result is printed to the console.
extern __declspec(thread) bool DAT_146a8c830;

class TESObjectREFR {
public:
    uint8_t GetFormType() const { return *(reinterpret_cast<const uint8_t*>(this) + 0x1a); }
};

class Actor : public TESObjectREFR {
public:
    uint32_t GetStateFlags() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x130); }
};

class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

const char* FUN_14040bc60(Actor* actor);

struct ConditionValue {
    float value;
};

// Condition function: 1 when the subject actor is restrained.
bool GetRestrained(TESObjectREFR** subject, void* param1, void* param2, ConditionValue* result)  // src: STRING "GetRestrained"
{
    ConditionValue cleared = { 0.0f };
    *result = cleared;
    TESObjectREFR* ref = *subject;
    if (ref) {
        Actor* actor = ref->GetFormType() == 0x41 ? static_cast<Actor*>(ref) : 0;
        if (actor) {
            if ((actor->GetStateFlags() & 0x1e0000) == 0xc0000)
                result->value = 1.0f;
            if (DAT_146a8c830) {
                ConsoleLog* log = DAT_1458e0ae0;
                if (result->value != 0.0f)
                    log->FUN_141262e90("%s is restrained", FUN_14040bc60(actor));
                else
                    log->FUN_141262e90("%s is not restrained", FUN_14040bc60(actor));
            }
        }
    }
    return true;
}
}   // namespace f4m_1404ce590

// @f4 0x1404ce640
namespace f4m_1404ce640 {
class Actor;

// src: PC_PDB_2019 TESObjectREFR, f4decomp_symbols.json
class TESObjectREFR : public TESForm {
public:
    const char* GetBaseFullName() const;
    Actor* AsActor();
};

// src: PC_PDB_2019 Actor, f4decomp_symbols.json
class Actor : public TESObjectREFR {
public:
    bool CalculateOffersServices();
};

inline Actor* TESObjectREFR::AsActor()
{
    return cFormType == 0x41 ? static_cast<Actor*>(this) : nullptr;
}

// src: PC_PDB_2019 ConditionCheckParams
struct ConditionCheckParams {
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
};

// The console's text log.  src: f4decomp_symbols.json (ConsoleLog::PrintLine)
class ConsoleLog {
public:
    static ConsoleLog* GetSingleton();
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

inline ConsoleLog* ConsoleLog::GetSingleton()
{
    return DAT_1458e0ae0;
}

// Whether condition checks print their results to the console (per thread).
extern __declspec(thread) bool DAT_146a8c830;

// A script.  src: PC_PDB_2019 Script
class Script {
public:
    static bool GetOffersServiceConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue);
};

// src: PC_PDB_2019 0x1404ce640
bool Script::GetOffersServiceConditionFunction(ConditionCheckParams& arData, void* apParam1, void* apParam2, float& afReturnValue)
{
    afReturnValue = 0.0f;
    Actor* pActor = arData.pActionRef ? arData.pActionRef->AsActor() : nullptr;
    if (pActor) {
        if (pActor->CalculateOffersServices()) {
            afReturnValue = 1.0f;
        }
        if (DAT_146a8c830) {
            if (afReturnValue != 0.0f) {
                ConsoleLog::GetSingleton()->PrintLine("%s  is offering services", pActor->GetBaseFullName());
            } else {
                ConsoleLog::GetSingleton()->PrintLine("%s is not offering services", pActor->GetBaseFullName());
            }
        }
    }
    return true;
}
}   // namespace f4m_1404ce640

// @f4 0x1404ce6f0
namespace f4m_1404ce6f0 {
class TESObjectREFR;

extern __declspec(thread) bool DAT_146a8c830;
extern void* DAT_1458e0ae0;

void FUN_141262e90(void* log, const char* format, ...);
class PlayerCharacter;

extern PlayerCharacter* DAT_145aa4388;

bool FUN_140e99520(PlayerCharacter* player);

// Condition: 1 while the player sleeps or waits (time passes fast), else unchanged; reports it when console output is on.
// src: New Vegas twin (Script_IsTimePassingConditionFunction, 0x005a2c70)
bool Script_IsTimePassingConditionFunction(TESObjectREFR* apRefObject, void* apParam1, void* apParam2, float& afReturnValue)
{
    if (FUN_140e99520(DAT_145aa4388)) {
        afReturnValue = 1.0f;
    }
    if (DAT_146a8c830) {
        if (afReturnValue != 0.0f) {
            FUN_141262e90(DAT_1458e0ae0, "Time is passing");
        } else {
            FUN_141262e90(DAT_1458e0ae0, "Time is not passing");
        }
    }
    return true;
}
}   // namespace f4m_1404ce6f0

// @f4 0x1404ce760
namespace f4m_1404ce760 {
class TESForm;
class ExtraDataList;

// stand-in: TESObjectREFR (only the base object, the extra data and the ownership query are used here)
class TESObjectREFR {
public:
    bool FUN_14047f770(TESObjectREFR* actor, bool useFaction, bool requiresOwner);    // whether the actor owns this

    uint8_t pad00[0xe0];
    TESForm* m_baseObject;              // e0
    uint8_t pad0e8[0x100 - 0xe8];
    ExtraDataList* m_extraList;         // 100
};

TESForm* FUN_14008afa0(ExtraDataList* extra);       // the owner stored in the extra data
const char* FUN_1401599b0(TESForm* form);           // the name of a form for console output

extern TESObjectREFR* DAT_145aa4388;    // the player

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

// src: string in the executable (console command table: IsOwner, condition function)
bool Cmd_IsOwner_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESForm* owner = (TESForm*)param1;
    if (!owner)
        owner = DAT_145aa4388->m_baseObject;
    if (params.m_actionRef && owner) {
        if (owner == DAT_145aa4388->m_baseObject)
            result = (float)params.m_actionRef->FUN_14047f770(DAT_145aa4388, true, false);
        else if (FUN_14008afa0(params.m_actionRef->m_extraList) == owner)
            result = 1.0f;
    }
    if (DAT_146a8c830) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is the owner", FUN_1401599b0(owner));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not the owner", FUN_1401599b0(owner));
        }
    }
    return true;
}
}   // namespace f4m_1404ce760

// @f4 0x1404ce840
namespace f4m_1404ce840 {
class TESObjectREFR;
class TESForm;
class TESObjectCELL;

struct ConditionValue
{
    float value;
};

struct ConsoleLog
{
    void FUN_141262e90(const char* format, ...);
};

extern ConsoleLog* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

TESForm* FUN_1403b3220(TESObjectCELL* cell);
const char* FUN_1401599b0(TESForm* form);

bool IsCellOwner(TESObjectREFR** subject, TESObjectCELL* cell, TESForm* owner, ConditionValue* result)  // src: STRING "IsCellOwner"
{
    if (FUN_1403b3220(cell) == owner)
        result->value = 1.0f;
    if (DAT_146a8c830)
    {
        if (result->value != 0.0f)
        {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is the owner", FUN_1401599b0(owner));
        }
        else
        {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not the owner", FUN_1401599b0(owner));
        }
    }
    return true;
}
}   // namespace f4m_1404ce840

// @f4 0x1404ce8d0
namespace f4m_1404ce8d0 {
class TESForm;
class Actor;

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    TESForm* FUN_14008b090();               // the owner of the reference
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

extern Actor* DAT_145aa4388;                        // the player

const char* FUN_1401599b0(Actor* actor);            // the name of an actor for console output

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

// src: string in the executable (console command table: IsActorRefOwner, condition function)
bool Cmd_IsActorRefOwner_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    Actor* actor = (Actor*)param1;
    if (!actor)
        actor = DAT_145aa4388;
    if (ref && actor && ref->m_extraList->FUN_14008b090() == (TESForm*)actor)
        result = 1.0f;
    if (DAT_146a8c830) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is the owner", FUN_1401599b0(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not the owner", FUN_1401599b0(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ce8d0

// @f4 0x1404ce980
namespace f4m_1404ce980 {
class TESForm;
class Actor;

// stand-in: ExtraDataList (the extra data of a reference)
class ExtraDataList {
public:
    bool FUN_14008b0d0();                  // whether the reference has an owner
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    uint8_t pad00[0x100];
    ExtraDataList* m_extraList;         // 100
};

extern Actor* DAT_145aa4388;                        // the player

const char* FUN_1401599b0(Actor* actor);            // the name of an actor for console output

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

// src: string in the executable (console command table: HasActorRefOwner, condition function)
bool Cmd_HasActorRefOwner_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    TESObjectREFR* ref = params.m_actionRef;
    Actor* actor = (Actor*)param1;
    if (!actor)
        actor = DAT_145aa4388;
    if (ref && actor && ref->m_extraList->FUN_14008b0d0())
        result = 1.0f;
    if (DAT_146a8c830) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is the owner", FUN_1401599b0(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not the owner", FUN_1401599b0(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ce980

// @f4 0x1404ceec0
namespace f4m_1404ceec0 {
class Actor;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ActorState (movement and life state flags of an actor)
struct ActorState {
    bool FUN_140e23070(uint32_t flag);  // whether a flag of the movement state is set

    uint8_t pad00[0x0c];
    uint32_t m_flags2;                  // 0c
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool FUN_1409cc980();               // whether the actor may sneak while running
    bool FUN_140024370();               // whether the actor is on a mount

    uint8_t pad1b[0x128 - 0x1b];
    ActorState m_actorState;            // 128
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

// src: string in the executable (console command table: IsSneaking, condition function)
bool Cmd_IsSneaking_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = params.m_actionRef ? params.m_actionRef->AsActor() : 0;
    if (actor && (actor->m_actorState.m_flags2 & 0x3800) == 0x800
            && (!actor->m_actorState.FUN_140e23070(0x400) || actor->FUN_1409cc980()) && !actor->FUN_140024370())
        result = 1.0f;
    if (DAT_146a8c830) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is sneaking", FUN_1401599b0((TESForm*)actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not sneaking", FUN_1401599b0((TESForm*)actor));
        }
    }
    return true;
}
}   // namespace f4m_1404ceec0

// @f4 0x1404cefa0
namespace f4m_1404cefa0 {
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
    bool FUN_140d72290();               // whether the actor is running
};

const char* FUN_1401599b0(Actor* actor);            // the name of an actor for console output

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

// src: string in the executable (console command table: IsRunning, condition function)
bool Cmd_IsRunning_Eval(ConditionCheckParams& params, void* param1, void* param2, float& result)
{
    result = 0;
    Actor* actor = 0;
    if (params.m_actionRef)
        actor = params.m_actionRef->AsActor();
    if (actor && actor->FUN_140d72290())
        result = 1.0f;
    if (DAT_146a8c830) {
        if (result != 0.0f) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is running", FUN_1401599b0(actor));
        } else {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%s is not running", FUN_1401599b0(actor));
        }
    }
    return true;
}
}   // namespace f4m_1404cefa0
