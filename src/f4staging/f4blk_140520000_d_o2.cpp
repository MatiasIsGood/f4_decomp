// src/f4staging/f4blk_140520000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "TESObjectREFR.h"
#include <intrin.h>

// @f4 0x14052d040
namespace f4m_14052d040 {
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

void FUN_1401ee170(uint32_t* scrapped, uint32_t* stored);  // scraps every eligible reference in the loaded area

// src: STRING "ScrapAll" (help "Scraps all eligible references in the loaded area."), opcode 0x2fa; this is the command's execute function.
// Scraps everything eligible nearby and reports how many references were scrapped and stored.
bool FUN_14052d040(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    uint32_t scrapped = 0;
    uint32_t stored = 0;
    FUN_1401ee170(&scrapped, &stored);
    DAT_1458e0ae0->FUN_141262e90("References Scrapped: %u Stored: %u.", scrapped, stored);
    return true;
}
}   // namespace f4m_14052d040

// @f4 0x14052d090
namespace f4m_14052d090 {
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

void FUN_1401ee3e0(uint32_t* draws, uint32_t* triangles);  // counts draws and triangles in the loaded area

// src: STRING "GetBudgetCounts" (help "Gets the counts of draws and triangles in the loaded area for Workshop budget definition."), opcode 0x2fb; this is the command's execute function.
// Reports the draw and triangle counts used to define workshop budgets.
bool FUN_14052d090(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    uint32_t draws = 0;
    uint32_t triangles = 0;
    FUN_1401ee3e0(&draws, &triangles);
    DAT_1458e0ae0->FUN_141262e90("Draws: %u Triangles: %u", draws, triangles);
    return true;
}
}   // namespace f4m_14052d090

// @f4 0x14052d0e0
namespace f4m_14052d0e0 {
uint64_t FUN_1401ee3e0(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1401ee170(uint64_t, uint64_t);
uint64_t FUN_140d5f620(uint64_t, uint32_t, uint32_t, uint32_t, uint32_t);

extern uint64_t DAT_145ac64f0;

uint8_t FUN_14052d0e0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    uint32_t outputValue3;
    uint32_t outputValue4;
    outputValue4 = 0;
    outputValue3 = 0;
    FUN_1401ee3e0(reinterpret_cast<uintptr_t>(&outputValue4), reinterpret_cast<uintptr_t>(&outputValue3), arg3, arg4);
    outputValue2 = 0;
    outputValue1 = 0;
    FUN_1401ee170(reinterpret_cast<uintptr_t>(&outputValue2), reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value7 = outputValue1;
    const uint32_t value8 = outputValue2;
    const uint32_t value9 = outputValue3;
    const uint32_t value10 = outputValue4;
    const uint64_t value11 = DAT_145ac64f0;
    FUN_140d5f620(value11, value10, value9, value8, value7);
    return 1;
}
}   // namespace f4m_14052d0e0

// @f4 0x14052d150
namespace f4m_14052d150 {
// Always true (a trivial override).
bool FUN_14052d150()
{
    return true;
}
}   // namespace f4m_14052d150

// @f4 0x14052d160
namespace f4m_14052d160 {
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

bool FUN_142860580();             // whether multi-threaded accumulation is enabled
void FUN_142860570(bool enable);  // turns it on or off

// src: STRING "ToggleMTA" (short name "tMTA", help "Toggles the multi-thread accumulation on or off"), opcode 0x302; this is the command's execute function.
// Turns multi-threaded accumulation on or off and reports the new state on the console.
bool FUN_14052d160(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    bool enable = !FUN_142860580();
    FUN_142860570(enable);
    DAT_1458e0ae0->FUN_141262e90("Multi-threaded accumulation is %s", enable ? "ON" : "OFF");
    return true;
}
}   // namespace f4m_14052d160

// @f4 0x14052d1b0
namespace f4m_14052d1b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;
class ExtraDataList;

class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void AddChange(uint32_t changeFlags);

    void* sourceFiles;          // 08
    uint32_t flags;             // 10
    uint32_t formID;            // 14
    uint16_t inGameFormFlags;   // 18
    uint8_t formType;           // 1A
    uint8_t unk1B[0x100 - 0x1B];
    ExtraDataList* extraList;   // 100
};


// Reads the command's parameters; the trailing arguments receive the parsed values.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t* opcodeOffsetPtr,
                   TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, ...);
// Sets (or replaces) the voice type extra data on a reference's extra list.
void FUN_14009bce0(ExtraDataList* extraList, TESForm* voiceType);

// Console/script command "SetVoiceType" (short name "svt"): gives the actor a new voice type.
bool Cmd_SetVoiceType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
                              TESObjectREFR* containingObj, Script* script, ScriptLocals* locals, float& result,
                              uint32_t& opcodeOffsetPtr)  // src: STRING "SetVoiceType"
{
    bool succeeded = true;
    if (thisObj)
    {
        TESObjectREFR* actor = thisObj->formType == 0x41 ? thisObj : 0;
        if (actor)
        {
            TESForm* voiceType = 0;
            succeeded = FUN_1404e37d0(paramInfo, scriptData, &opcodeOffsetPtr, thisObj, containingObj, script, locals, &voiceType);
            if (succeeded)
            {
                FUN_14009bce0(actor->extraList, voiceType);
                actor->AddChange(0x80000000);
            }
        }
    }
    return succeeded;
}
}   // namespace f4m_14052d1b0

// @f4 0x14052d260
namespace f4m_14052d260 {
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

class Actor;
class PlayerCharacter;

extern PlayerCharacter* DAT_145aa4388;  // the player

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

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

void* FUN_140045ee0(TESObjectREFR* ref, uint8_t type);                 // the reference's extra data of a type (0x21: ownership)
void FUN_140d8a3b0(Actor* actor, bool commandable, bool unk);          // sets whether the actor accepts commands
void FUN_140eb5fc0(PlayerCharacter* player, TESObjectREFR* target);    // commands the player's follower to a target
void FUN_140eb63a0(PlayerCharacter* player, TESObjectREFR* target);    // and to activate it
void FUN_140eb6050(PlayerCharacter* player);                           // issues the command
void FUN_140eb5da0(PlayerCharacter* player, void* unk);                // ends command mode

// src: STRING "CommandedActivate" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Makes the calling actor commandable and orders it to activate the given reference, unless the reference has an
// owner the actor would need; result is 1 when the command was issued.
bool Cmd_CommandedActivate_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    result = 0.0f;
    TESObjectREFR* target = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target)) {
        return false;
    }
    if (refObject && target) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            if (FUN_140045ee0(target, 0x21)) {
                ConsoleLog* console = DAT_1458e0ae0;
                console->FUN_141262e90("Commanded actor %s (%08x) cannot use %s (%08x) because they do not own it. Use ClearOwnership on it first",
                                       reinterpret_cast<TESFormVirtuals58*>(actor)->GetFormEditorID(), FormIDOf(actor),
                                       reinterpret_cast<TESFormVirtuals58*>(target)->GetFormEditorID(), FormIDOf(target));
                return true;
            }
            FUN_140d8a3b0(actor, true, false);
            FUN_140eb5fc0(DAT_145aa4388, target);
            FUN_140eb63a0(DAT_145aa4388, target);
            FUN_140eb6050(DAT_145aa4388);
            FUN_140eb5da0(DAT_145aa4388, NULL);
            result = 1.0f;
        }
    }
    return true;
}
}   // namespace f4m_14052d260

// @f4 0x14052d3f0
namespace f4m_14052d3f0 {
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

class TESForm;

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

// A form's id (+0x14).
inline uint32_t FormIDOf(const void* form)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const char*>(form) + 0x14);
}

bool FUN_1401f2ce0(TESObjectREFR* ref);                                  // whether the reference is a workshop
void* FUN_1401f5be0(uint32_t formID);                                     // the constructible recipe that makes a form
void FUN_1401f6720(TESObjectREFR* workshop, TESForm* item, uint32_t count);  // adds items to the workshop storage

// src: STRING "StoreInWorkshop" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Stores a number of items (default 1) in the calling workshop, provided the item has a recipe, and reports it.
bool Cmd_StoreInWorkshop_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    result = 0.0f;
    TESForm* item = NULL;
    uint32_t count = 1;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &item, &count)) {
        return false;
    }
    if (refObject && FUN_1401f2ce0(refObject) && item) {
        if (!FUN_1401f5be0(FormIDOf(item))) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("%08x(%s) has no recipe; cannot be stored.", FormIDOf(item),
                                   reinterpret_cast<TESFormVirtuals58*>(item)->GetFormEditorID());
            return false;
        }
        FUN_1401f6720(refObject, item, count);
        const uint32_t workshopID = FormIDOf(refObject);
        ConsoleLog* console = DAT_1458e0ae0;
        console->FUN_141262e90("%08x(%s) x %u stored in Workshop %08x(%s).", FormIDOf(item),
                               reinterpret_cast<TESFormVirtuals58*>(item)->GetFormEditorID(), count, workshopID,
                               reinterpret_cast<TESFormVirtuals58*>(refObject)->GetFormEditorID());
        return true;
    }
    DAT_1458e0ae0->FUN_141262e90("StoreInWorkshop not provided a valid parameters.");
    return false;
}
}   // namespace f4m_14052d3f0

// @f4 0x14052d590
namespace f4m_14052d590 {
// src: reasoned name

void FUN_1402d2e30();

bool FUN_14052d590()
{
    FUN_1402d2e30();
    return 1;
}
}   // namespace f4m_14052d590

// @f4 0x14052d5b0
namespace f4m_14052d5b0 {
// Always true (a trivial override).
bool FUN_14052d5b0()
{
    return true;
}
}   // namespace f4m_14052d5b0

// @f4 0x14052d5c0
namespace f4m_14052d5c0 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ObjectReference;
struct ScriptLog;

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLog* DAT_1458e0ae0;

bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, ...);
void FUN_141262e90(ScriptLog* log, const char* format, ...);

bool FUN_14052d5c0(const ScriptParameters* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* container, Script* script,
    ScriptLocals* locals, float* result, uint32_t* offset)
{
    char filename[260];
    const bool parsed = FUN_1404e37d0(parameters, bytecode, offset, subject, container,
        script, locals, filename);
    if (!parsed)
        return parsed;

    if (filename[0] && filename[0] != '0')
    {
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "SetConsoleOutputFilename >> '%s'", filename);
    }
    else
    {
        if (DAT_146a8c830)
            FUN_141262e90(DAT_1458e0ae0, "SetConsoleOutputFilename >> OUTPUT_DISABLED");
    }
    return true;
}
}   // namespace f4m_14052d5c0

// @f4 0x14052d6a0
namespace f4m_14052d6a0 {
// Always true (a trivial override).
bool FUN_14052d6a0()
{
    return true;
}
}   // namespace f4m_14052d6a0

// @f4 0x14052d6b0
namespace f4m_14052d6b0 {
// Always true (a trivial override).
bool FUN_14052d6b0()
{
    return true;
}
}   // namespace f4m_14052d6b0

// @f4 0x14052d6c0
namespace f4m_14052d6c0 {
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

extern void* DAT_1459da1f0;  // the precomputed line-of-sight debug target (set to the default below when empty)
extern void* DAT_1459da240;  // the default precomputed line-of-sight debug object

// src: STRING "PrecomputedLOSGeneration" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), makes
// sure the debug target is set, and reports "Invalid command".
bool Cmd_PrecomputedLOSGeneration_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    void* target = &DAT_1459da240;
    if (DAT_1459da1f0) {
        target = DAT_1459da1f0;
    }
    DAT_1459da1f0 = target;
    DAT_1458e0ae0->FUN_141262e90("Invalid command");
    return true;
}
}   // namespace f4m_14052d6c0

// @f4 0x14052d870
namespace f4m_14052d870 {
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

extern void* DAT_1459da1f0;  // the precomputed line-of-sight debug target

// src: STRING "PrecomputedLOSDebug" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), and
// reports "Invalid command" when the precomputed line-of-sight debug target is set.
bool Cmd_PrecomputedLOSDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    if (DAT_1459da1f0) {
        DAT_1458e0ae0->FUN_141262e90("Invalid command");
    }
    return true;
}
}   // namespace f4m_14052d870

// @f4 0x14052da00
namespace f4m_14052da00 {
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

extern void* DAT_1459da1f8;  // the cover edge debug target (set to the default below when empty)
extern void* DAT_1459da250;  // the default cover edge debug object

// src: STRING "GenerateCoverEdges" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), makes
// sure the debug target is set, and reports "Invalid command".
bool Cmd_GenerateCoverEdges_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    void* target = &DAT_1459da250;
    if (DAT_1459da1f8) {
        target = DAT_1459da1f8;
    }
    DAT_1459da1f8 = target;
    DAT_1458e0ae0->FUN_141262e90("Invalid command");
    return true;
}
}   // namespace f4m_14052da00

// @f4 0x14052dbb0
namespace f4m_14052dbb0 {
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

extern void* DAT_1459da1f8;  // the cover edge debug target

// src: STRING "GenerateCoverDebug" in the console command table (its execute slot points here); named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Parses up to three words and joins the non-empty ones into one space-separated line (not used in this build), and
// reports "Invalid command" when the cover edge debug target is set.
bool Cmd_GenerateCoverDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char words[3][512] = { "", "", "" };
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                       words[0], words[1], words[2])) {
        return false;
    }
    char line[512] = "";
    for (uint32_t i = 0; i < 3; ++i) {
        if (words[i][0]) {
            if (line[0]) {
                strcat_s(line, sizeof(line), " ");
            }
            strcat_s(line, sizeof(line), words[i]);
        }
    }
    if (DAT_1459da1f8) {
        DAT_1458e0ae0->FUN_141262e90("Invalid command");
    }
    return true;
}
}   // namespace f4m_14052dbb0

// @f4 0x14052dd40
namespace f4m_14052dd40 {
// The type byte of a form.  src: reasoned name
struct FormHead
{
    char pad0[0x1A];
    unsigned char m_ucType;  // +0x1A
};

// The engine log.  src: reasoned name
extern "C" void* DAT_1458e0ae0;

// Writes one line to the log.  src: reasoned name
extern "C" void FUN_141262e90(void* aLog, const char* aMessage);

// Parses the parameters of the call.  src: reasoned name
extern "C" bool FUN_1404e37d0(void* aFirst, unsigned int aStackId, void* aThird,
                              void* aActor, void* aArg0, void* aArg1, void* aArg2,
                              int* aOut);

// Returns the address of the actor's movement field.  src: reasoned name
extern "C" void** FUN_140dadbf0(void* aActor);

// Sets the sprinting flag on the movement controller.  src: reasoned name
extern "C" void FUN_140f285a0(void* aMovement, bool aSprinting);

// Sets whether the actor's path is a sprint.
// src: reasoned name
bool FUN_14052dd40(void* aFirst, unsigned int aStackId, FormHead* aResult,
                   void* aArg0, void* aArg1, void* aArg2, void* aArg3,
                   void* aArg4)
{
    int sprinting = 0;
    FormHead* actor = (aResult->m_ucType == 0x41) ? aResult : NULL;
    const char* message;

    if (actor != NULL)
    {
        if (FUN_1404e37d0(aFirst, aStackId, aArg4, aResult, aArg0, aArg1, aArg2, &sprinting))
        {
            if (*FUN_140dadbf0(aResult) != NULL)
            {
                FUN_140f285a0(*FUN_140dadbf0(aResult), sprinting != 0);
                return true;
            }
            message = "SetPathSprinting - Actor has no movement controller";
        }
        else
        {
            message = "SetPathSprinting - Could not parse parameters";
        }
    }
    else
    {
        message = "SetPathSprinting - Must be called on an actor";
    }

    FUN_141262e90(DAT_1458e0ae0, message);
    return true;
}
}   // namespace f4m_14052dd40

// @f4 0x14052de00
namespace f4m_14052de00 {
// src: PC_PDB_2019 0x14052de00

struct SCRIPT_PARAMETER {
    const char* pParamName;
    int eParamType;
    bool bOptional;
};

class Script;
class ScriptLocals;
class ConsoleLog;

class MotionSystem {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual bool unk20();
};

class MovementControllerNPC {
public:
    virtual void DeleteThis(int auiFlags);
    virtual void unk08();
    virtual void unk10();
    virtual MotionSystem* unk18(void* apArg);
    virtual bool unk20();

    long refCount;
};

struct ControllerHolder {
    MovementControllerNPC* m_pObject;
};

class Script {
public:
    static bool ToggleMotionDriven(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                   Script* apScript, ScriptLocals* apScriptLocals,
                                   float& arfReturnValue, unsigned int& aruiOffset);
};

extern ConsoleLog* DAT_1458e0ae0;
extern uint8_t DAT_1465946b8;
extern const char DAT_142c9f140[];
extern const char DAT_142c9f180[];
extern const char DAT_142c9f1c0[];
extern const char DAT_142c9f1e8[];
extern const char DAT_142c9f218[];

extern "C" bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                              unsigned int& aruiOffset, TESObjectREFR* apRefObject,
                              TESObjectREFR* apContainer, Script* apScript,
                              ScriptLocals* apScriptLocals, unsigned int* apuiMotionType);
extern "C" ControllerHolder* FUN_140dadbf0(TESObjectREFR* apRefObject);
extern "C" void FUN_141262e90(ConsoleLog* apConsole, const char* apMessage);

bool Script::ToggleMotionDriven(SCRIPT_PARAMETER const* apParameters, char const* apCompiledParams,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
                                Script* apScript, ScriptLocals* apScriptLocals,
                                float& arfReturnValue, unsigned int& aruiOffset)
{
    unsigned int uiMotionType = 2;
    TESObjectREFR* pActor = (apRefObject->cFormType == 0x41) ? apRefObject : 0;

    if (pActor) {
        if (FUN_1404e37d0(apParameters, apCompiledParams, aruiOffset, apRefObject, apContainer,
                          apScript, apScriptLocals, &uiMotionType)) {
            ControllerHolder* pHolder = FUN_140dadbf0(apRefObject);
            MovementControllerNPC* pController = pHolder->m_pObject;
            if (pHolder->m_pObject)
                _InterlockedIncrement(&pHolder->m_pObject->refCount);

            MotionSystem* pMotion = 0;
            if (pController)
                pMotion = pController->unk18(&DAT_1465946b8);

            if (pMotion && uiMotionType <= 2) {
                if (uiMotionType == 1)
                    pMotion->unk10();
                else if (uiMotionType == 0)
                    pMotion->unk08();
                else if (uiMotionType == 2) {
                    if (pMotion->unk20())
                        pMotion->unk08();
                    else
                        pMotion->unk10();
                }

                if (pMotion->unk20())
                    FUN_141262e90(DAT_1458e0ae0, DAT_142c9f140);
                else
                    FUN_141262e90(DAT_1458e0ae0, DAT_142c9f180);
            } else {
                FUN_141262e90(DAT_1458e0ae0, DAT_142c9f1c0);
            }

            if (pController && _InterlockedDecrement(&pController->refCount) == 0)
                pController->DeleteThis(1);
        } else {
            FUN_141262e90(DAT_1458e0ae0, DAT_142c9f1e8);
        }
    } else {
        FUN_141262e90(DAT_1458e0ae0, DAT_142c9f218);
    }
    return true;
}
}   // namespace f4m_14052de00

// @f4 0x14052df90
namespace f4m_14052df90 {
class Unknown14052df90Script;
class Unknown14052df90Locals;

// The reference the command runs on; formType at 0x1a (0x41 for an actor).
class Unknown14052df90Ref {
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t unk1a;
};

// The movement controller; the class is not identified yet.
class Unknown140f28c40 {
public:
    void FUN_140f28c40();
    void FUN_140f28ce0();
    bool FUN_140f28da0();
};

// A pointer to the movement controller; the class is not identified yet.
struct Unknown140dadbf0 {
    Unknown140f28c40* unk00;
};

Unknown140dadbf0* FUN_140dadbf0(Unknown14052df90Ref* actor);

bool FUN_1404e37d0(const void* parameters, const char* data, uint32_t* offset, Unknown14052df90Ref* object,
                   Unknown14052df90Ref* container, Unknown14052df90Script* script, Unknown14052df90Locals* locals, ...);

// The console; the class is not identified yet.
class Unknown141262e90 {
public:
    void FUN_141262e90(const char* format, ...);
};

extern Unknown141262e90* DAT_1458e0ae0;

class Unknown14124d2f0 {
public:
    void FUN_14124d2f0(Unknown14052df90Ref* actor);
};

extern Unknown14124d2f0* DAT_1458ceb28;
extern Unknown14052df90Ref* DAT_145aa4388;

// Console command ToggleControlsDriven: 0 or 1 sets the actor's movement controls-driven or AI-driven, 2 toggles it.
// src: strings
bool FUN_14052df90(const void* parameters, const char* data, Unknown14052df90Ref* object, Unknown14052df90Ref* container,
                   Unknown14052df90Script* script, Unknown14052df90Locals* locals, double* result, uint32_t* offset)
{
    uint32_t mode = 2;
    Unknown14052df90Ref* actor = object->unk1a == 0x41 ? object : nullptr;
    if (actor) {
        if (FUN_1404e37d0(parameters, data, offset, object, container, script, locals, &mode)) {
            if (FUN_140dadbf0(actor)->unk00) {
                if (mode <= 2) {
                    if (mode == 1) {
                        FUN_140dadbf0(actor)->unk00->FUN_140f28ce0();
                        DAT_1458ceb28->FUN_14124d2f0(actor);
                    } else if (mode == 0) {
                        FUN_140dadbf0(actor)->unk00->FUN_140f28c40();
                        DAT_1458ceb28->FUN_14124d2f0(DAT_145aa4388);
                    } else if (mode == 2) {
                        if (FUN_140dadbf0(actor)->unk00->FUN_140f28da0()) {
                            FUN_140dadbf0(actor)->unk00->FUN_140f28c40();
                            DAT_1458ceb28->FUN_14124d2f0(DAT_145aa4388);
                        } else {
                            FUN_140dadbf0(actor)->unk00->FUN_140f28ce0();
                            DAT_1458ceb28->FUN_14124d2f0(actor);
                        }
                    }
                    if (FUN_140dadbf0(actor)->unk00->FUN_140f28da0()) {
                        DAT_1458e0ae0->FUN_141262e90("ToggleControlsDriven - actor movement is now controls-driven");
                    } else {
                        DAT_1458e0ae0->FUN_141262e90("ToggleControlsDriven - actor movement is now AI-driven");
                    }
                } else {
                    DAT_1458e0ae0->FUN_141262e90("ToggleControlsDriven - invalid parameters");
                }
            } else {
                DAT_1458e0ae0->FUN_141262e90("ToggleControlsDriven - Actor has no movement controller");
            }
        } else {
            DAT_1458e0ae0->FUN_141262e90("ToggleControlsDriven - Could not parse parameters");
        }
    } else {
        DAT_1458e0ae0->FUN_141262e90("ToggleControlsDriven - Must be called on an actor");
    }
    return true;
}
}   // namespace f4m_14052df90
