// src/f4staging/f4blk_140500000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"

// @f4 0x14050d1a0
namespace f4m_14050d1a0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The GetInSharedCrimeFaction condition, evaluated into result with the parsed argument as its first parameter.
bool FUN_1404d6080(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInSharedCrimeFaction" (reference function), opcode 0x128c; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its TESObjectREFR argument and evaluates GetInSharedCrimeFaction on the calling reference with it.
bool Cmd_GetInSharedCrimeFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* other = NULL;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &other);
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d6080(params, other, NULL, result);
}
}   // namespace f4m_14050d1a0

// @f4 0x14050d230
namespace f4m_14050d230 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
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
    uint32_t FUN_140d8bdc0();           // the gold it takes to bribe the actor
};

const char* FUN_1401599b0(TESObjectREFR* ref);     // the name of a reference for console output

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetBribeAmount)
bool Cmd_GetBribeAmount_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor) {
            result = (float)actor->FUN_140d8bdc0();
            if (DAT_146a8c830) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("%s costs %0.2f to bribe", FUN_1401599b0(thisObj), result);
            }
        }
    }
    return true;
}
}   // namespace f4m_14050d230

// @f4 0x14050d2e0
namespace f4m_14050d2e0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d6180(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050d2e0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d6180(&state, 0, 0, value);
}
}   // namespace f4m_14050d2e0

// @f4 0x14050d320
namespace f4m_14050d320 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d6240(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050d320(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d6240(&state, 0, 0, value);
}
}   // namespace f4m_14050d320

// @f4 0x14050d360
namespace f4m_14050d360 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d6300(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050d360(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d6300(&state, 0, 0, value);
}
}   // namespace f4m_14050d360

// @f4 0x14050d3a0
namespace f4m_14050d3a0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d63c0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050d3a0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d63c0(&state, 0, 0, value);
}
}   // namespace f4m_14050d3a0

// @f4 0x14050d3e0
namespace f4m_14050d3e0 {
// FUN_14050d3e0: when the target reference is an actor whose AI process reports ready, resets
// that process, resets the actor and hands it to the manager. Always reports success.

class Actor;

class AIProcess
{
public:
    bool FUN_140e447f0();
    void FUN_140e447d0(int a_unk);
};

class TESObjectREFR
{
public:
    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }

    unsigned char pad00[0x1a];
    unsigned char formType;
};

class Actor : public TESObjectREFR
{
public:
    void FUN_140d7f980(int a_unk1, int a_unk2);

    unsigned char pad01b[0x2e5];
    AIProcess* currentProcess;
};

class ActorManager
{
public:
    void FUN_140f094e0(Actor* a_actor, bool a_flag);
};

extern ActorManager* DAT_1458cee98;

bool FUN_14050d3e0(void* a_param1, void* a_param2, TESObjectREFR* a_ref)
{
    if (a_ref) {
        Actor* actor = a_ref->AsActor();
        if (actor) {
            AIProcess* process = actor->currentProcess;
            if (process && process->FUN_140e447f0()) {
                process->FUN_140e447d0(0);
                actor->FUN_140d7f980(0, 0);
                DAT_1458cee98->FUN_140f094e0(actor, true);
            }
        }
    }
    return true;
}
}   // namespace f4m_14050d3e0

// @f4 0x14050d470
namespace f4m_14050d470 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

class Actor;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}
    bool operator==(const ObjectRefHandle& other) const { return m_handle == other.m_handle; }

    ObjectRefHandle* FUN_14000aac0(TESObjectREFR* ref);   // makes the handle of a reference

    uint32_t m_handle;                  // 00
};

// stand-in: the movement controller of an actor
struct ActorMover {
    void FUN_140097d80(const ObjectRefHandle& horse);   // sets the horse the actor rides
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad1b[0x100 - 0x1b];
    ActorMover* m_mover;                // 100
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetHorseActor)
bool Cmd_SetHorseActor_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* horse = 0;
    FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &horse);
    if (thisObj) {
        Actor* actor = thisObj->AsActor();
        if (actor && horse) {
            Actor* horseActor = horse->AsActor();
            if (horseActor) {
                ActorMover* mover = actor->m_mover;
                ObjectRefHandle handle;
                mover->FUN_140097d80(*handle.FUN_14000aac0(horse));
                return true;
            }
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050d470

// @f4 0x14050d790
namespace f4m_14050d790 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

class PlayerCharacter;
class BGSReferenceEffect;
class ProcessLists;

extern PlayerCharacter* DAT_145aa4388;  // the player
extern ProcessLists* DAT_1458cee98;     // the process lists, which play effect shaders and art on references

void FUN_140f0e180(ProcessLists* manager, TESObjectREFR* target, void* effectShader);  // stops an effect shader on a reference
void FUN_140f0e060(ProcessLists* manager, TESObjectREFR* target, void* artObject);     // stops an art object on a reference
const char* FUN_14040bc60(TESObjectREFR* ref);                                 // a reference's display name, or NULL

// The base form class's virtual functions up to GetFormEditorID (slot 58, vtable offset 0x1D0); the earlier slots are
// not used here.
class TESFormVirtuals58 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual const char* GetFormEditorID();  // 58
};

// src: STRING "StopReferenceEffect" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stops a reference effect's shader (+0x20) and art object (+0x28) on the calling reference (or the player) and, when
// console echo is on, reports it by the effect's editor ID.
bool Cmd_StopReferenceEffect_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSReferenceEffect* effect = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &effect)) {
        return false;
    }
    if (!refObject) {
        refObject = reinterpret_cast<TESObjectREFR*>(DAT_145aa4388);
    }
    if (effect) {
        void* effectShader = *reinterpret_cast<void**>(reinterpret_cast<char*>(effect) + 0x20);
        void* artObject = *reinterpret_cast<void**>(reinterpret_cast<char*>(effect) + 0x28);
        if (effectShader) {
            FUN_140f0e180(DAT_1458cee98, refObject, effectShader);
        }
        if (artObject) {
            FUN_140f0e060(DAT_1458cee98, refObject, artObject);
        }
        if (DAT_146a8c830) {
            if (FUN_14040bc60(refObject)) {
                ConsoleLog* console = DAT_1458e0ae0;
                console->FUN_141262e90("Visual effect %s has been removed from %s",
                                       reinterpret_cast<TESFormVirtuals58*>(effect)->GetFormEditorID(), FUN_14040bc60(refObject));
            } else {
                ConsoleLog* console = DAT_1458e0ae0;
                console->FUN_141262e90("Visual effect %s has been removed from reference",
                                       reinterpret_cast<TESFormVirtuals58*>(effect)->GetFormEditorID());
            }
        }
    }
    return true;
}
}   // namespace f4m_14050d790

// @f4 0x14050d8e0
namespace f4m_14050d8e0 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSShaderParticleGeometryData : public TESForm {
};

void FUN_140737430(BGSShaderParticleGeometryData* data, float seconds);  // plays the shader particle geometry effect

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "PlayShaderParticleGeometry" (short name "pspg"), opcode 0x129c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Plays the given shader particle geometry over the given time; other form types are ignored.
bool Cmd_PlayShaderParticleGeometry_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 0.0f;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds);
    if (form && form->cFormType == 0x3B) {
        FUN_140737430(static_cast<BGSShaderParticleGeometryData*>(form), seconds);
    }
    return true;
}
}   // namespace f4m_14050d8e0

// @f4 0x14050d960
namespace f4m_14050d960 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSShaderParticleGeometryData : public TESForm {
};

void FUN_140737620(BGSShaderParticleGeometryData* data, float seconds);  // stops the shader particle geometry effect

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StopShaderParticleGeometry" (short name "sspg"), opcode 0x129d; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Stops the given shader particle geometry over the given time; other form types are ignored.
bool Cmd_StopShaderParticleGeometry_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    float seconds = 0.0f;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form, &seconds);
    if (form && form->cFormType == 0x3B) {
        FUN_140737620(static_cast<BGSShaderParticleGeometryData*>(form), seconds);
    }
    return true;
}
}   // namespace f4m_14050d960

// @f4 0x14050da80
namespace f4m_14050da80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The GetCombatState condition, evaluated into result.
bool FUN_1404d6530(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetCombatState" (reference function), opcode 0x1143; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetCombatState on the calling reference, prints the result when console echo is on, and returns its status.
bool Cmd_GetCombatState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d6530(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("The actor's combat state: %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050da80

// @f4 0x14050db10
namespace f4m_14050db10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The IsAttacking condition, evaluated into result.
bool FUN_1404d6580(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsAttacking", opcode 0x12a0; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d6580(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050db10

// @f4 0x14050dba0
namespace f4m_14050dba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The IsPowerAttacking condition, evaluated into result.
bool FUN_1404d65e0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPowerAttacking", opcode 0x12a1; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPowerAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsPowerAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d65e0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsPowerAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050dba0

// @f4 0x14050dc30
namespace f4m_14050dc30 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The IsMeleeAttacking condition, evaluated into result.
bool FUN_1404d6640(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsMeleeAttacking", opcode 0x131b; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsMeleeAttacking on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsMeleeAttacking_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d6640(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsMeleeAttacking >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050dc30

// @f4 0x14050dcc0
namespace f4m_14050dcc0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// What a condition function is evaluated against; the constructor fills in the subject and clears the rest.
struct ConditionCheckParams {
    TESObjectREFR* subject;  // 00
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    uint32_t unk60;
    bool unk64;

    ConditionCheckParams* FUN_14072a7d0(TESObjectREFR* subjectRef);  // ConditionCheckParams constructor
};

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes condition results to the console

// The IsLastHostileActor condition, evaluated into result.
bool FUN_1404d66a0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLastHostileActor", opcode 0x12a2; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsLastHostileActor on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsLastHostileActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d66a0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsLastHostileActor >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050dcc0

// @f4 0x14050dd50
namespace f4m_14050dd50 {
class TESObjectREFR;
class Actor;

// src: PDB 1.10.155
struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const void* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const void* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;

    explicit ConditionCheckParams(TESObjectREFR* apSubject);
};

// src: PDB 1.10.155
class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
        uint32_t& arOpcodeOffset, TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj,
        Script* apScriptObj, ScriptLocals* apLocals, ...);
    static bool ShouldAttackKillConditionFunction(ConditionCheckParams& arParams, void* apTarget,
        void* apUnk, float& arResult);
    static bool ShouldAttackKillFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
        TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj,
        ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset);
};

// ConsoleLog singleton.
extern ConsoleLog* DAT_1458e0ae0;

// Per-thread switch that mirrors condition results to the console.
extern __declspec(thread) char DAT_146a8c830;

// src: PC_PDB_2019 0x14050dd50
bool Script::ShouldAttackKillFunction(const SCRIPT_PARAMETER* apParamInfo, const char* apScriptData,
    TESObjectREFR* apThisObj, TESObjectREFR* apContainingObj, Script* apScriptObj,
    ScriptLocals* apLocals, float& arResult, uint32_t& arOpcodeOffset)
{
    Actor* ptarget = nullptr;
    bool result = ParseParameters(apParamInfo, apScriptData, arOpcodeOffset, apThisObj,
        apContainingObj, apScriptObj, apLocals, &ptarget);
    if (!result)
        return result;

    ConditionCheckParams kdata(apThisObj);
    result = ShouldAttackKillConditionFunction(kdata, ptarget, nullptr, arResult);
    if (DAT_146a8c830 != 0)
    {
        DAT_1458e0ae0->PrintLine("ShouldAttackKill >> %0.2f", (double)arResult);
        return result;
    }
    return result;
}
}   // namespace f4m_14050dd50
