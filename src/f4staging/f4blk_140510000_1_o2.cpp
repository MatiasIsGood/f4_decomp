// src/f4staging/f4blk_140510000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140511050
namespace f4m_140511050 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void FUN_14072a720();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404d2a30(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsFurnitureEntryType)

// src: string in the executable (console command table: IsFurnitureEntryType)
bool Cmd_IsFurnitureEntryType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t type = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &type))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404d2a30(params, (void*)(uintptr_t)type, 0, result);
}
}   // namespace f4m_140511050

// @f4 0x1405110e0
namespace f4m_1405110e0 {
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

// The IsFurnitureExitType condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2ba0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsFurnitureExitType" (reference function), opcode 0x127d; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Furniture Entry Type) and evaluates IsFurnitureExitType on the calling reference with them.
bool Cmd_IsFurnitureExitType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2ba0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_1405110e0

// @f4 0x140511170
namespace f4m_140511170 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d2d10(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511170(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d2d10(&state, 0, 0, value);
}
}   // namespace f4m_140511170

// @f4 0x1405111b0
namespace f4m_1405111b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d2dc0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1405111b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d2dc0(&state, 0, 0, value);
}
}   // namespace f4m_1405111b0

// @f4 0x1405111f0
namespace f4m_1405111f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d2e70(LocalState* state, int mode, int options, uint64_t value);

void FUN_1405111f0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d2e70(&state, 0, 0, value);
}
}   // namespace f4m_1405111f0

// @f4 0x140511230
namespace f4m_140511230 {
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

// The HasAssociationTypeAny condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2f00(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasAssociationTypeAny" (reference function), opcode 0x1269; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (AssociationType) and evaluates HasAssociationTypeAny on the calling reference with them.
bool Cmd_HasAssociationTypeAny_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2f00(params, first, NULL, result);
}
}   // namespace f4m_140511230

// @f4 0x140511420
namespace f4m_140511420 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d2fa0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511420(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d2fa0(&state, 0, 0, value);
}
}   // namespace f4m_140511420

// @f4 0x140511460
namespace f4m_140511460 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d3ea0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511460(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d3ea0(&state, 0, 0, value);
}
}   // namespace f4m_140511460

// @f4 0x1405114a0
namespace f4m_1405114a0 {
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

// The IsNullPackageData condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d4b60(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsNullPackageData" (reference function), opcode 0x1263; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (PackageData (Possibly Null)) and evaluates IsNullPackageData on the calling reference with them.
bool Cmd_IsNullPackageData_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0xFF;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d4b60(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_1405114a0

// @f4 0x140511530
namespace f4m_140511530 {
struct QueryContext;
struct QuerySource;
struct QuerySubject;
struct QueryArgA;
struct QueryArgB;
struct QueryArgC;
struct QueryTarget;
struct QueryFilter;

// Description built from the subject and passed on with the query's level.
struct SubjectDescription
{
    uint64_t fields[0xe];
};

bool FUN_1404e37d0(QueryContext* context, QuerySource* source, QueryFilter* filter, QuerySubject* subject,
                   QueryArgA* argA, QueryArgB* argB, QueryArgC* argC, uint8_t* level);
void FUN_14072a7d0(SubjectDescription* description, QuerySubject* subject);
bool FUN_1404d4c50(SubjectDescription* description, uint32_t level, int flags, QueryTarget* target);

// Runs the query and, when it succeeds, reports the subject with the level it found.
bool FUN_140511530(QueryContext* context, QuerySource* source, QuerySubject* subject, QueryArgA* argA,
                   QueryArgB* argB, QueryArgC* argC, QueryTarget* target, QueryFilter* filter)
{
    uint8_t level = 0xff;
    if (!FUN_1404e37d0(context, source, filter, subject, argA, argB, argC, &level))
        return false;
    SubjectDescription description;
    FUN_14072a7d0(&description, subject);
    return FUN_1404d4c50(&description, level, 0, target);
}
}   // namespace f4m_140511530

// @f4 0x1405115c0
namespace f4m_1405115c0 {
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

// The GetWithinPackageLocation condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d4d30(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetWithinPackageLocation" (reference function), opcode 0x1145; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (PackageData (Location)) and evaluates GetWithinPackageLocation on the calling reference with
// them.
bool Cmd_GetWithinPackageLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0xFF;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d4d30(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_1405115c0

// @f4 0x140511650
namespace f4m_140511650 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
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

void FUN_1404b0ac0(TESForm* formList, TESForm* form);  // adds a form to a form list (as a script addition)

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

// src: STRING "AddFormToFormList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Adds a form to a form list (form type 0x5E); any other list form is reported on the console by editor ID.
bool Cmd_AddFormToFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* formList = NULL;
    TESForm* form = NULL;
    result = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &formList,
                       &form)) {
        return false;
    }
    if (form && formList) {
        if (reinterpret_cast<const uint8_t*>(formList)[0x1A] == 0x5E) {
            FUN_1404b0ac0(formList, form);
            if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("Form added.");
                return true;
            }
        } else if (DAT_146a8c830) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("Form %s is not a form list.", reinterpret_cast<TESFormVirtuals58*>(formList)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_140511650

// @f4 0x140511770
namespace f4m_140511770 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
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

void FUN_1404b09d0(TESForm* formList);  // drops the script-added entries of a form list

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

// src: STRING "RevertFormList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Removes the entries that scripts added to the given form list. Form type 0x5E is the form list type; any other form
// is reported on the console by editor ID.
bool Cmd_RevertFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    result = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        const uint8_t formType = reinterpret_cast<const uint8_t*>(form)[0x1A];
        if (formType == 0x5E) {
            FUN_1404b09d0(form);
            if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("Formlist script changes removed.");
                return true;
            }
        } else if (DAT_146a8c830) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("Form %s is not a form list.", reinterpret_cast<TESFormVirtuals58*>(form)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_140511770

// @f4 0x140511880
namespace f4m_140511880 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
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

class TESLeveledList;

TESLeveledList* FUN_14015d1b0(TESForm* form);  // the form's leveled list part, or NULL when it has none
void FUN_14015d1e0(TESLeveledList* list);      // drops the script-added entries of a leveled list
// Adds a form to a leveled list at a level with a count.
void FUN_14015d3d0(TESLeveledList* list, TESForm* listForm, uint16_t level, uint16_t count, TESForm* form);

// The leveled list part's virtual functions up to slot 11 (vtable offset 0x58); the earlier slots are not used here.
class TESLeveledListVirtuals11 {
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
    virtual bool CanHoldFormType(uint8_t formType);  // 11
};

// One entry of the form type table: the type's name first.
struct FormTypeInfo {
    const char* name;  // 00
    void* unk08;       // 08
    void* unk10;       // 10
};

extern FormTypeInfo DAT_1436d67d8[];  // the form types, indexed by type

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

// src: STRING "AddFormToLeveledList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Adds a form to a leveled list at the given level with the given count (nonzero), when the list can hold forms of
// that type; problems are reported on the console.
bool Cmd_AddFormToLeveledList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* listForm = NULL;
    TESForm* form = NULL;
    uint32_t level = 0;
    uint32_t count = 0;
    result = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &listForm,
                       &form, &level, &count)) {
        return false;
    }
    if (listForm && form && count) {
        TESLeveledList* list = FUN_14015d1b0(listForm);
        if (list) {
            if (reinterpret_cast<TESLeveledListVirtuals11*>(list)->CanHoldFormType(reinterpret_cast<const uint8_t*>(form)[0x1A])) {
                FUN_14015d3d0(list, listForm, static_cast<uint16_t>(level), static_cast<uint16_t>(count), form);
                if (DAT_146a8c830) {
                    DAT_1458e0ae0->FUN_141262e90("Form added.");
                    return true;
                }
            } else if (DAT_146a8c830) {
                const char* typeName = DAT_1436d67d8[reinterpret_cast<const uint8_t*>(form)[0x1A]].name;
                ConsoleLog* console = DAT_1458e0ae0;
                console->FUN_141262e90("Leveled list %s cannot hold forms of type %s.",
                                       reinterpret_cast<TESFormVirtuals58*>(listForm)->GetFormEditorID(), typeName);
            }
        } else if (DAT_146a8c830) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("Form %s is not a leveled list.", reinterpret_cast<TESFormVirtuals58*>(listForm)->GetFormEditorID());
        }
        return true;
    }
    return true;
}
}   // namespace f4m_140511880

// @f4 0x140511ab0
namespace f4m_140511ab0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
class TESForm;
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

class TESLeveledList;

TESLeveledList* FUN_14015d1b0(TESForm* form);  // the form's leveled list part, or NULL when it has none
void FUN_14015d1e0(TESLeveledList* list);      // drops the script-added entries of a leveled list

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

// src: STRING "RevertLeveledList" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Removes the entries that scripts added to the given leveled list; any other form is reported on the console by
// editor ID.
bool Cmd_RevertLeveledList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* form = NULL;
    result = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &form)) {
        return false;
    }
    if (form) {
        TESLeveledList* list = FUN_14015d1b0(form);
        if (list) {
            FUN_14015d1e0(list);
            if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("Leveld list script changes removed.");
                return true;
            }
        } else if (DAT_146a8c830) {
            ConsoleLog* console = DAT_1458e0ae0;
            console->FUN_141262e90("Form %s is not a leveled list.", reinterpret_cast<TESFormVirtuals58*>(form)->GetFormEditorID());
        }
    }
    return true;
}
}   // namespace f4m_140511ab0

// @f4 0x140511bc0
namespace f4m_140511bc0 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	unsigned __int64 u0;
	char pad08[0x8];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_14072a7d0(void*, unsigned __int64);
unsigned char FUN_1404d6de0(void*, unsigned int, unsigned int, unsigned __int64);

unsigned char FUN_140511bc0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404d6de0(&kLocalm88.k10, 0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 0;
}
}   // namespace f4m_140511bc0

// @f4 0x140511c50
namespace f4m_140511c50 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d6eb0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511c50(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d6eb0(&state, 0, 0, value);
}
}   // namespace f4m_140511c50

// @f4 0x140511c90
namespace f4m_140511c90 {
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

// The HasSpell condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d7030(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasSpell" (reference function), opcode 0x1108; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Spell Item) and evaluates HasSpell on the calling reference with them.
bool Cmd_HasSpell_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    TESForm* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d7030(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_140511c90

// @f4 0x140511d30
namespace f4m_140511d30 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d73f0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511d30(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d73f0(&state, 0, 0, value);
}
}   // namespace f4m_140511d30

// @f4 0x140511d70
namespace f4m_140511d70 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7470(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511d70(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7470(&state, 0, 0, value);
}
}   // namespace f4m_140511d70

// @f4 0x140511db0
namespace f4m_140511db0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d74f0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511db0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d74f0(&state, 0, 0, value);
}
}   // namespace f4m_140511db0

// @f4 0x140511df0
namespace f4m_140511df0 {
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

// The HasBoundWeaponEquipped condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d75c0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasBoundWeaponEquipped" (reference function), opcode 0x12c2; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Casting Source) and evaluates HasBoundWeaponEquipped on the calling reference with them.
bool Cmd_HasBoundWeaponEquipped_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d75c0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_140511df0

// @f4 0x140511e90
namespace f4m_140511e90 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d76d0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511e90(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d76d0(&state, 0, 0, value);
}
}   // namespace f4m_140511e90

// @f4 0x140511ed0
namespace f4m_140511ed0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d77b0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511ed0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d77b0(&state, 0, 0, value);
}
}   // namespace f4m_140511ed0

// @f4 0x140511f10
namespace f4m_140511f10 {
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

// The GetCombatTargetHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d7850(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetCombatTargetHasKeyword" (short name "gcthk", reference function), opcode 0x12c3; this is the
// command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates GetCombatTargetHasKeyword on the calling reference with them.
bool Cmd_GetCombatTargetHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d7850(params, first, NULL, result);
}
}   // namespace f4m_140511f10

// @f4 0x140511fb0
namespace f4m_140511fb0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d79d0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511fb0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d79d0(&state, 0, 0, value);
}
}   // namespace f4m_140511fb0

// @f4 0x140511ff0
namespace f4m_140511ff0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7cf0(LocalState* state, int mode, int options, uint64_t value);

void FUN_140511ff0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7cf0(&state, 0, 0, value);
}
}   // namespace f4m_140511ff0
