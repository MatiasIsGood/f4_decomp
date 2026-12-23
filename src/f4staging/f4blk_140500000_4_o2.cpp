// src/f4staging/f4blk_140500000_4_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140504100
namespace f4m_140504100 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObject (a base object)
class TESObject {
public:
    virtual ~TESObject();
};

// stand-in: TESValueForm (the gold value component of a base object)
class TESValueForm {
public:
    virtual ~TESValueForm();

    void FUN_140169c70(int32_t value);  // sets the value
};

// stand-in: TESObjectREFR (only the base object and the display name are used here)
class TESObjectREFR {
public:
    const char* FUN_14040bc60();        // the reference's display name

    uint8_t pad00[0xe0];
    TESObject* m_baseObject;            // e0
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetItemValue)
bool Cmd_SetItemValue_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t value = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value))
        return false;
    if (thisObj && thisObj->m_baseObject) {
        TESValueForm* valueForm = dynamic_cast<TESValueForm*>(thisObj->m_baseObject);
        if (valueForm) {
            valueForm->FUN_140169c70(value);
            if (DAT_146a8c830) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("%s has been set to a VALUE of %i", thisObj->FUN_14040bc60(), value);
            }
        }
    }
    return true;
}
}   // namespace f4m_140504100

// @f4 0x1405041f0
namespace f4m_1405041f0 {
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

class TESQuest;
class PlayerCharacter;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern PlayerCharacter* DAT_145aa4388;  // the player

// A heap-allocated text buffer.
struct ShowQuestObjectivesString {
    char* data;      // 00
    uint32_t sizes;  // 08
};

// The full-name component of a form (its virtual GetFullName is slot 8, vtable offset 0x40).
class ShowQuestObjectivesFullName {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual const char* GetFullName();  // 8
};

// A quest objective: its quest at +0x08 and its index at +0x1C.
struct ShowQuestObjectivesObjective {
    void* unk00;       // 00
    TESQuest* quest;   // 08
    char unk10[0x0C];  // 10
    uint16_t index;    // 1C
};

// One of the player's objective entries (16 bytes).
struct ShowQuestObjectivesEntry {
    ShowQuestObjectivesObjective* objective;  // 00
    uint32_t instance;                        // 08
    uint32_t state;                           // 0C
};

// The player's objective array (at +0x7D8 of the player): its data and, at +0x10, its size.
struct ShowQuestObjectivesArray {
    ShowQuestObjectivesEntry* data;  // 00
    uint64_t capacity;               // 08
    uint32_t size;                   // 10
};

// The first entry of the array, or NULL when it is empty.
inline ShowQuestObjectivesEntry* ObjectivesBegin(ShowQuestObjectivesArray* array)
{
    return array->size == 0 ? 0 : array->data;
}

// One past the last entry of the array, or NULL when it is empty.
inline ShowQuestObjectivesEntry* ObjectivesEnd(ShowQuestObjectivesArray* array)
{
    return array->size == 0 ? 0 : array->data + array->size;
}

// The per-quest printer (it carries no state).
struct ShowQuestObjectivesPrinter {
};

void FUN_140513fb0(void* objectives, ShowQuestObjectivesPrinter* printer);                 // prints a quest's objectives
void FUN_1405684f0(ShowQuestObjectivesEntry* entry, ShowQuestObjectivesString* text);       // an entry's display text
void FUN_140044040(ShowQuestObjectivesString* text, const char* source, uint32_t unk);    // sets the text
void FUN_140575430(ShowQuestObjectivesString* text, TESQuest* quest, uint32_t instance);   // fills in alias names

// Frees a text buffer's heap block, if it has one.
inline void ShowQuestObjectivesFree(ShowQuestObjectivesString& text)
{
    char* block = text.data;
    if (block) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(block, false);
        text.data = NULL;
    }
}

// The quest's full-name component (+0x28).
inline ShowQuestObjectivesFullName* QuestObjectivesNameOf(TESQuest* quest)
{
    return reinterpret_cast<ShowQuestObjectivesFullName*>(reinterpret_cast<char*>(quest) + 0x28);
}

// The quest's current instance (+0x50).
inline uint32_t QuestInstanceOf(TESQuest* quest)
{
    return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(quest) + 0x50);
}

// src: STRING "ShowQuestObjectives" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Prints the given quest's objectives, or else every objective the player has, grouped under a "== name ==" header
// and "( Instance: n )" line per quest instance, each as "index text state".
bool Cmd_ShowQuestObjectives_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    ShowQuestObjectivesPrinter printer;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        FUN_140513fb0(reinterpret_cast<char*>(quest) + 0x118, &printer);
    } else {
        ShowQuestObjectivesArray* objectives =
            reinterpret_cast<ShowQuestObjectivesArray*>(reinterpret_cast<char*>(DAT_145aa4388) + 0x7D8);
        TESQuest* lastQuest = NULL;
        for (ShowQuestObjectivesEntry* it = ObjectivesBegin(objectives), *end = ObjectivesEnd(objectives); it != end; ++it) {
            ShowQuestObjectivesString text;
            text.data = NULL;
            text.sizes = 0;
            FUN_1405684f0(it, &text);
            if (it->objective->quest != lastQuest || (lastQuest && it->instance != QuestInstanceOf(lastQuest))) {
                if (lastQuest) {
                    DAT_1458e0ae0->FUN_141262e90(" ");
                }
                lastQuest = it->objective->quest;
                if (lastQuest) {
                    const char* fullName = QuestObjectivesNameOf(lastQuest)->GetFullName();
                    ShowQuestObjectivesString name;
                    name.data = NULL;
                    name.sizes = 0;
                    FUN_140044040(&name, fullName, 0);
                    FUN_140575430(&name, lastQuest, it->instance);
                    DAT_1458e0ae0->FUN_141262e90("== %s ==", name.data ? name.data : "");
                    DAT_1458e0ae0->FUN_141262e90("( Instance: %u )", it->instance);
                    ShowQuestObjectivesFree(name);
                }
            }
            const char* state;
            switch (it->state) {
            case 2:
            case 3:
                state = "COMPLETED";
                break;
            default:
                state = it->state == 1 || it->state == 5 ? "DISPLAYED" : "DORMANT";
                break;
            }
            DAT_1458e0ae0->FUN_141262e90("%u %s %s", it->objective->index, text.data ? text.data : "", state);
            ShowQuestObjectivesFree(text);
        }
    }
    return true;
}
}   // namespace f4m_1405041f0

// @f4 0x1405044e0
namespace f4m_1405044e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectCELL;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t pad08[0xe0 - 0x08];
    TESObjectCELL* m_parentCell;        // e0
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140d84a60(Actor* trespasser, TESObjectCELL* cell, int32_t arg);  // raises a trespass alarm
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SendTrespassAlarm)
bool Cmd_SendTrespassAlarm_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* alarmed = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &alarmed))
        return false;
    Actor* trespasser = dynamic_cast<Actor*>(thisObj);
    if (alarmed && trespasser)
        alarmed->FUN_140d84a60(trespasser, trespasser->m_parentCell, -1);
    return true;
}
}   // namespace f4m_1405044e0

// @f4 0x140504590
namespace f4m_140504590 {
// src: F03 script extraction reference; original diagnostic string SceneComplex count.
extern bool FUN_1404e37d0(void*,void*,unsigned*,void*,void*,void*,void*,...);
extern __declspec(thread) unsigned char DAT_146a8c830;extern long DAT_145aa4258;extern void* DAT_1458e0ae0;void FUN_141262e90(void*,const char*,...);
bool FUN_140504590(void* params,void* data,void* object,void* containing,void* script,void* events,double* result,unsigned* offset){unsigned value;if(!FUN_1404e37d0(params,data,offset,object,containing,script,events,&value))return false;if(DAT_146a8c830){if(value)_InterlockedIncrement(&DAT_145aa4258);else _InterlockedDecrement(&DAT_145aa4258);FUN_141262e90(DAT_1458e0ae0,"SceneComplex count >> %i",DAT_145aa4258);}return true;}
}   // namespace f4m_140504590

// @f4 0x140504640
namespace f4m_140504640 {
// Always true (a trivial override).
bool FUN_140504640()
{
    return true;
}
}   // namespace f4m_140504640

// @f4 0x140504650
namespace f4m_140504650 {
// Always true (a trivial override).
bool FUN_140504650()
{
    return true;
}
}   // namespace f4m_140504650

// @f4 0x140504660
namespace f4m_140504660 {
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

// The IsEssential condition, evaluated into result.
bool FUN_1404cfb80(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsEssential" (reference function), opcode 0x1162; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsEssential on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsEssential_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404cfb80(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsEssential >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140504660

// @f4 0x1405046e0
namespace f4m_1405046e0 {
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

// The IsActor condition, evaluated into result.
bool FUN_1404cfbe0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsActor" (reference function), opcode 0x1161; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsActor on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404cfbe0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsActor >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405046e0

// @f4 0x140504760
namespace f4m_140504760 {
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

// The IsPlayerMovingIntoNewSpace condition, evaluated into result.
bool FUN_1404cfc10(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerMovingIntoNewSpace", opcode 0x1166; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPlayerMovingIntoNewSpace on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsPlayerMovingIntoNewSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404cfc10(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Player is moving to new area >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140504760

// @f4 0x140504800
namespace f4m_140504800 {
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

// The GetTimeDead condition, evaluated into result.
bool FUN_1404cfc40(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetTimeDead", opcode 0x1169; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetTimeDead on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetTimeDead_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404cfc40(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("time dead >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140504800

// @f4 0x140504880
namespace f4m_140504880 {
bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, ...);

struct ConsoleLog;
extern ConsoleLog* DAT_145ac64f0;
void FUN_140d583f0(ConsoleLog* log, uint32_t messageID, void* target, ...);

// Runs the lookup and reports its value for the target.
bool FUN_140504880(void* a, void* b, void* c, void* d, void* e, void* f, void* unused, void* h) {
    float value = 0.0f;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &value)) {
        return false;
    }
    if (!c) {
        return false;
    }
    FUN_140d583f0(DAT_145ac64f0, 0x116c, c, value);
    return true;
}
}   // namespace f4m_140504880

// @f4 0x140504910
namespace f4m_140504910 {
struct CallFrame140504910 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140504910* control, const void* input);
uintptr_t FUN_1404cfcc0(CallFrame140504910* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140504910(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140504910 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cfcc0(&control, 0, 0, extra);
}
}   // namespace f4m_140504910

// @f4 0x140504950
namespace f4m_140504950 {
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

// The IsPlayerActionActive condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404cfd00(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerActionActive", opcode 0x1170; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Integer) and evaluates IsPlayerActionActive on the calling reference with them.
bool Cmd_IsPlayerActionActive_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t first = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404cfd00(params, reinterpret_cast<void*>(static_cast<intptr_t>(first)), NULL, result);
}
}   // namespace f4m_140504950

// @f4 0x1405049e0
namespace f4m_1405049e0 {
uint64_t FUN_1404e37d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_140306340(uint64_t, uint64_t);

uint8_t FUN_1405049e0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    FUN_1404e37d0(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1));
    if (arg3 == 0) {
        return 1;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg3 + 0xe0);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(value3 + 0x1a);
    if (value4 != 0x1c) {
        return 1;
    }
    const uint64_t value5 = outputValue1;
    FUN_140306340(value3, value5);
    return 1;
}
}   // namespace f4m_1405049e0

// @f4 0x140504a50
namespace f4m_140504a50 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;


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

// The IsTalkingActivatorActor condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404cfd80(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsTalkingActivatorActor" (reference function), opcode 0x1172; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates IsTalkingActivatorActor on the calling reference with them.
bool Cmd_IsTalkingActivatorActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404cfd80(params, first, NULL, result);
}
}   // namespace f4m_140504a50

// @f4 0x140504af0
namespace f4m_140504af0 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void FUN_140d7eda0(TESFaction* faction);         // sets the actor's crime faction
    void FUN_140d8a3b0(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// The in-game console's message log.
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);  // prints one formatted line to the console
};

extern ConsoleLog* DAT_1458e0ae0;  // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;  // whether this thread echoes command results to the console

// src: public modding-community layout of the full-name form component; slot 8 returns the name.
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual uint32_t GetFullNameLength() const;
    virtual const char* GetFullName() const;  // slot 8
};

// A perk form; its full-name component follows the form header.
struct BGSPerk {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    TESFullName fullName;  // 20
};

void FUN_140da6200(Actor* actor, BGSPerk* perk, uint8_t rank);  // adds the perk to the actor
uint8_t FUN_140da6600(Actor* actor, BGSPerk* perk);             // the actor's rank in the perk
const char* FUN_14040bc60(TESObjectREFR* ref);                   // the reference's display name

// src: STRING "AddPerk" (reference function), opcode 0x1176; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Gives the calling actor the perk; with console echo on, reports the rank it now has.
bool Cmd_AddPerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    Actor* actor = NULL;
    BGSPerk* perk = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &perk)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (perk && actor) {
        FUN_140da6200(actor, perk, 0);
        uint8_t rank = FUN_140da6600(actor, perk);
        if (DAT_146a8c830 && rank) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("Added Perk %s to %s with rank %u", perk->fullName.GetFullName(),
                                   FUN_14040bc60(actor), rank);
        }
    }
    return true;
}
}   // namespace f4m_140504af0

// @f4 0x140504c10
namespace f4m_140504c10 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;
class BGSPerk;

class Actor : public TESObjectREFR {
public:
    void FUN_140d7eda0(TESFaction* faction);         // sets the actor's crime faction
    void FUN_140d8a3b0(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void FUN_140da6310(Actor* actor, BGSPerk* perk);  // removes the perk from the actor

// src: STRING "RemovePerk" (reference function), opcode 0x11a7; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Applies to the calling reference only when it is an actor.
bool Cmd_RemovePerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    Actor* actor = NULL;
    BGSPerk* perk = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &perk)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (perk && actor) {
        FUN_140da6310(actor, perk);
    }
    return true;
}
}   // namespace f4m_140504c10

// @f4 0x140504ca0
namespace f4m_140504ca0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESForm;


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

// The DialogueHasPerk condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0780(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "DialogueHasPerk", opcode 0x11fb; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Perk) and evaluates DialogueHasPerk on the calling reference with them.
bool Cmd_DialogueHasPerk_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0780(params, first, NULL, result);
}
}   // namespace f4m_140504ca0

// @f4 0x140504d40
namespace f4m_140504d40 {
struct Command;
struct Script;
struct ScriptContext;
struct Actor;
struct RelationshipManager;

extern RelationshipManager* DAT_1458cee98;

bool FUN_1404e37d0(const Command* command, const uint8_t* data, uint32_t* cursor,
                   Actor* subject, Actor* target, const Script* script, ScriptContext* context,
                   Actor** first, Actor** second, uint32_t* firstState, uint32_t* secondState);
void FUN_1405a59b0(Actor* actor, Actor* other, uint32_t relationship);
void FUN_140f0f410(RelationshipManager* manager);

bool FUN_140504d40(const Command* command, const uint8_t* data, Actor* subject, Actor* target,
                   const Script* script, ScriptContext* context, uint32_t* result, uint32_t* cursor)
{
    Actor* first = 0;
    Actor* second = 0;
    uint32_t firstState = 0;
    uint32_t secondState = 0;
    if (!FUN_1404e37d0(command, data, cursor, subject, target, script, context,
                       &first, &second, &firstState, &secondState))
        return false;

    *result = 0;
    if (second && first)
    {
        if (!firstState)
            FUN_1405a59b0(first, second, 2);
        else
            FUN_1405a59b0(first, second, 3);
        if (!secondState)
            FUN_1405a59b0(second, first, 2);
        else
            FUN_1405a59b0(second, first, 3);
        FUN_140f0f410(DAT_1458cee98);
    }
    return true;
}
}   // namespace f4m_140504d40

// @f4 0x140504e30
namespace f4m_140504e30 {
struct ScriptParameters;
struct ScriptContext;
struct ScriptState;
struct ScriptLocals;
struct ObjectReference;
struct ProcessList;

extern ProcessList* DAT_1458cee98;

bool FUN_1404e37d0(const ScriptParameters* parameters, const uint8_t* bytecode,
                   uint32_t* cursor, ObjectReference* caller, ObjectReference* target,
                   ScriptContext* context, ScriptLocals* locals,
                   ObjectReference** first, ObjectReference** second,
                   uint32_t* firstMode, uint32_t* secondMode);
void FUN_1405a59b0(ObjectReference* object, ObjectReference* other, uint32_t useDefault);
void FUN_140f0f410(ProcessList* processes);

bool FUN_140504e30(const ScriptParameters* parameters, const uint8_t* bytecode,
                   ObjectReference* caller, ObjectReference* target,
                   ScriptContext* context, ScriptLocals* locals,
                   uint32_t* result, uint32_t* cursor)
{
    ObjectReference* first = 0;
    ObjectReference* second = 0;
    uint32_t firstMode = 0;
    uint32_t secondMode = 0;
    if (!FUN_1404e37d0(parameters, bytecode, cursor, caller, target, context, locals,
                      &first, &second, &firstMode, &secondMode))
    {
        return false;
    }

    *result = 0;
    if (second && first)
    {
        if (firstMode == 0)
            FUN_1405a59b0(first, second, 1u);
        else
            FUN_1405a59b0(first, second, 0u);

        if (secondMode == 0)
            FUN_1405a59b0(second, first, 1u);
        else
            FUN_1405a59b0(second, first, 0u);
        FUN_140f0f410(DAT_1458cee98);
    }
    return true;
}
}   // namespace f4m_140504e30

// @f4 0x140504f20
namespace f4m_140504f20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;
class BGSNote;

class PlayerCharacter {
public:
    void FUN_140ea18a0(ActorValueInfo* skill, int32_t points);  // raises one of the player's skills
    void FUN_140eb3920(BGSNote* note);                          // adds a note (holotape) to the player
};

extern PlayerCharacter* DAT_145aa4388;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "AddNote" (short name "AN"), opcode 0x117b; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Gives the player the given note.
bool Cmd_AddNote_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                         TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                         uint32_t& offset)
{
    BGSNote* note = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &note)) {
        return false;
    }
    if (note) {
        DAT_145aa4388->FUN_140eb3920(note);
    }
    return true;
}
}   // namespace f4m_140504f20

// @f4 0x140504fa0
namespace f4m_140504fa0 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction;

class Actor : public TESObjectREFR {
public:
    void FUN_140d7eda0(TESFaction* faction);         // sets the actor's crime faction
    void FUN_140d8a3b0(bool commandable, bool unk);  // sets whether the actor accepts commands
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

void FUN_140da4600(Actor* actor, TESFaction* faction, int32_t rank);  // adds the actor to the faction at a rank

// src: STRING "AddToFaction" (short name "Addfac", reference function), opcode 0x117e; this is the command's execute
// function, named the way the modding community names command handlers (Cmd_<command>_Execute).
// Adds the calling actor to the faction at the given rank; other references are ignored.
bool Cmd_AddToFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    TESFaction* faction = NULL;
    int32_t rank = -1;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction, &rank)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (faction && actor) {
        FUN_140da4600(actor, faction, rank);
    }
    return true;
}
}   // namespace f4m_140504fa0
