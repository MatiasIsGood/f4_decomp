// src/f4staging/f4blk_140500000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x14050b040
namespace f4m_14050b040 {
uint64_t FUN_1404e37d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1405dd0a0(uint64_t, uint32_t);
uint64_t FUN_14037f130(uint64_t, bool);

extern __declspec(thread) uint64_t DAT_146a8c850;

uint8_t FUN_14050b040(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint32_t outputValue1;
    uint32_t outputValue2;
    outputValue1 = 0xffffffffu;
    outputValue2 = 0;
    const uint64_t callResult781 = FUN_1404e37d0(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(&outputValue2));
    if (!(static_cast<uint8_t>(callResult781) == 0)) {
        const uint64_t value1111 = DAT_146a8c850;
        if (!(value1111 == 0)) {
            const uint32_t value1201 = outputValue1;
            const uint64_t callResult1241 = FUN_1405dd0a0(value1111, value1201);
            if (!(callResult1241 == 0)) {
                const uint32_t value1341 = outputValue2;
                FUN_14037f130(callResult1241, value1341 != 0);
            }
        }
        return 1;
    } else {
        return 0;
    }
}
}   // namespace f4m_14050b040

// @f4 0x14050b0f0
namespace f4m_14050b0f0 {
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

// The GetLocationAliasRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d3850(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasRefTypeDeadCount", opcode 0x1258; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, RefType) and evaluates GetLocationAliasRefTypeDeadCount on the calling reference
// with them.
bool Cmd_GetLocationAliasRefTypeDeadCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    TESForm* second = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d3850(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
    }
    return false;
}
}   // namespace f4m_14050b0f0

// @f4 0x14050b1a0
namespace f4m_14050b1a0 {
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

// The GetLocationAliasRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d3910(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasRefTypeDeadCount", opcode 0x1258; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, RefType) and evaluates GetLocationAliasRefTypeDeadCount on the calling reference
// with them.
bool FUN_14050b1a0(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    TESForm* second = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d3910(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
    }
    return false;
}
}   // namespace f4m_14050b1a0

// @f4 0x14050b250
namespace f4m_14050b250 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class QueuedPromoteQuestTask;

struct QUEST_DATA
{
    float fQuestDelayTime;  // 0x0
    unsigned short usFlags; // 0x4, bit 0 = running, bit 7 = stopping
    char cPriority;         // 0x6
    char eType;             // 0x7
};

// Only the members this function reads are named.
class TESQuest
{
public:
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR* apRef);

    bool IsRunning() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    uint8_t unk000[0xf0];
    QUEST_DATA data;                       // 0x0f0
    unsigned int uiEventID;                // 0x0f8
    uint8_t unk0fc[0x2d0 - 0xfc];
    QueuedPromoteQuestTask* spPromoteTask; // 0x2d0, set while the quest waits to be promoted
};

// The quest whose script is running on this thread. The published symbols do not name it.
extern __declspec(thread) TESQuest* DAT_146a8c850;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ForceRefIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console and script function ForceRefIntoAlias: puts the calling reference into an alias of the quest that owns the
// running script. The quest has to be running, not stopping and not waiting for promotion.
// src: PC_PDB_2019 0x14050b250
bool Script::ForceRefIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                       TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                       ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    unsigned int uialiasID = 0xffffffff;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                        &uialiasID))
    {
        bResult = true;
        TESQuest* pQuest = DAT_146a8c850;
        if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->spPromoteTask && apRefObject)
        {
            pQuest->ForceRefIntoAlias(uialiasID, apRefObject);
        }
    }
    return bResult;
}
}   // namespace f4m_14050b250

// @f4 0x14050b310
namespace f4m_14050b310 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;
class QueuedPromoteQuestTask;
class BGSLocation;

struct QUEST_DATA
{
    float fQuestDelayTime;  // 0x0
    unsigned short usFlags; // 0x4, bit 0 = running, bit 7 = stopping
    char cPriority;         // 0x6
    char eType;             // 0x7
};

// Only the members this function reads are named.
class TESQuest
{
public:
    void ForceRefIntoAlias(unsigned int auiAliasID, TESObjectREFR* apRef);
    void ForceLocIntoAlias(unsigned int auiAliasID, BGSLocation* apLocation);

    bool IsRunning() const { return (data.usFlags & 1) != 0; }
    bool IsStopping() const { return ((data.usFlags >> 7) & 1) != 0; }

    uint8_t unk000[0xf0];
    QUEST_DATA data;                       // 0x0f0
    unsigned int uiEventID;                // 0x0f8
    uint8_t unk0fc[0x2d0 - 0xfc];
    QueuedPromoteQuestTask* spPromoteTask; // 0x2d0, set while the quest waits to be promoted
};

// The quest whose script is running on this thread. The published symbols do not name it.
extern __declspec(thread) TESQuest* DAT_146a8c850;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int& auiOffset,
                                TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                ScriptLocals* apScriptLocals, ...);
    static bool ForceLocIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                          TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                          ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset);
};

// Console and script function ForceLocIntoAlias: puts a location into an alias of the quest that owns the running
// script. The quest has to be running, not stopping and not waiting for promotion.
// src: PC_PDB_2019 0x14050b310
bool Script::ForceLocIntoAliasFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                       TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                       ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    bool bResult = false;
    BGSLocation* pLocation = 0;
    unsigned int uialiasID = 0xffffffff;
    if (ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals,
                        &pLocation, &uialiasID))
    {
        bResult = true;
        TESQuest* pQuest = DAT_146a8c850;
        if (pQuest && pQuest->IsRunning() && !pQuest->IsStopping() && !pQuest->spPromoteTask && pLocation)
        {
            pQuest->ForceLocIntoAlias(uialiasID, pLocation);
        }
    }
    return bResult;
}
}   // namespace f4m_14050b310

// @f4 0x14050b3e0
namespace f4m_14050b3e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSBaseAlias (only the flags are used here)
struct BGSBaseAlias {
    bool IsOptional() const { return (m_flags >> 1) & 1; }

    uint8_t pad00[0x1c];
    uint32_t m_flags;                   // 1c
};

// stand-in: TESQuest
class TESQuest {
public:
    bool IsRunning() const { return (m_flags & 1) != 0; }
    bool IsStopping() const { return (m_flags >> 7) & 1; }

    BGSBaseAlias* FUN_1405d9980(int32_t aliasID);   // the alias with this ID
    void FUN_1405daf40(BGSBaseAlias* alias);        // clears what the alias holds

    uint8_t pad00[0xf4];
    uint16_t m_flags;                   // f4
    uint8_t pad0f6[0x2d0 - 0xf6];
    void* m_startupEvent;               // 2d0 (set while the quest is still starting up)
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest whose script runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: EmptyRefAlias)
bool Cmd_EmptyRefAlias_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t aliasID = -1;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &aliasID)) {
        TESQuest* quest = DAT_146a8c850;
        if (quest && quest->IsRunning() && !quest->IsStopping() && !quest->m_startupEvent) {
            BGSBaseAlias* alias = quest->FUN_1405d9980(aliasID);
            if (alias->IsOptional())
                quest->FUN_1405daf40(alias);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050b3e0

// @f4 0x14050b4b0
namespace f4m_14050b4b0 {
struct CallFrame14050b4b0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame14050b4b0* control, const void* input);
uintptr_t FUN_1404d39d0(CallFrame14050b4b0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_14050b4b0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame14050b4b0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d39d0(&control, 0, 0, extra);
}
}   // namespace f4m_14050b4b0

// @f4 0x14050b4f0
namespace f4m_14050b4f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d3b50(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b4f0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d3b50(&state, 0, 0, value);
}
}   // namespace f4m_14050b4f0

// @f4 0x14050b530
namespace f4m_14050b530 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d3d20(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b530(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d3d20(&state, 0, 0, value);
}
}   // namespace f4m_14050b530

// @f4 0x14050b570
namespace f4m_14050b570 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d3da0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b570(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d3da0(&state, 0, 0, value);
}
}   // namespace f4m_14050b570

// @f4 0x14050b5b0
namespace f4m_14050b5b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d3e20(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b5b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d3e20(&state, 0, 0, value);
}
}   // namespace f4m_14050b5b0

// @f4 0x14050b5f0
namespace f4m_14050b5f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d90c0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b5f0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d90c0(&state, 0, 0, value);
}
}   // namespace f4m_14050b5f0

// @f4 0x14050b630
namespace f4m_14050b630 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9150(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b630(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9150(&state, 0, 0, value);
}
}   // namespace f4m_14050b630

// @f4 0x14050b670
namespace f4m_14050b670 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9220(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b670(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9220(&state, 0, 0, value);
}
}   // namespace f4m_14050b670

// @f4 0x14050b900
namespace f4m_14050b900 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);  // parses the command's parameters

// stand-in: ObjectRefHandle (a handle to a reference)
struct ObjectRefHandle {
    ObjectRefHandle() : m_handle(0) {}
    ObjectRefHandle(const ObjectRefHandle& other) : m_handle(other.m_handle) {}

    uint32_t m_handle;                  // 00
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle FUN_140411410();    // the reference's handle
};

// stand-in: PlayerCharacter
class PlayerCharacter : public TESObjectREFR {
public:
    void FUN_140e9d2c0(const ObjectRefHandle& marker, bool arg2);  // fast travels to a map marker
};

extern PlayerCharacter* DAT_145aa4388;              // the player

// src: string in the executable (console command table: FastTravel)
bool Cmd_FastTravel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* marker = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &marker)) {
        if (marker) {
            PlayerCharacter* player = DAT_145aa4388;
            player->FUN_140e9d2c0(marker->FUN_140411410(), true);
            return true;
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050b900

// @f4 0x14050b9a0
namespace f4m_14050b9a0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d3fd0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b9a0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d3fd0(&state, 0, 0, value);
}
}   // namespace f4m_14050b9a0

// @f4 0x14050b9e0
namespace f4m_14050b9e0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d4080(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050b9e0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d4080(&state, 0, 0, value);
}
}   // namespace f4m_14050b9e0

// @f4 0x14050ba20
namespace f4m_14050ba20 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d41c0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ba20(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d41c0(&state, 0, 0, value);
}
}   // namespace f4m_14050ba20

// @f4 0x14050ba60
namespace f4m_14050ba60 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d4270(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ba60(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d4270(&state, 0, 0, value);
}
}   // namespace f4m_14050ba60

// @f4 0x14050baa0
namespace f4m_14050baa0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d4320(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050baa0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d4320(&state, 0, 0, value);
}
}   // namespace f4m_14050baa0

// @f4 0x14050bae0
namespace f4m_14050bae0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class Actor;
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

// The HasAssociationType condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d43d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasAssociationType" (reference function), opcode 0x1102; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor, AssociationType) and evaluates HasAssociationType on the calling reference with them.
bool Cmd_HasAssociationType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    TESForm* second = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d43d0(params, first, second, result);
    }
    return false;
}
}   // namespace f4m_14050bae0

// @f4 0x14050bb90
namespace f4m_14050bb90 {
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

// The HasFamilyRelationship condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d44d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasFamilyRelationship" (short name "Family", reference function), opcode 0x1103; this is the
// command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates HasFamilyRelationship on the calling reference with them.
bool Cmd_HasFamilyRelationship_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d44d0(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050bb90

// @f4 0x14050bc30
namespace f4m_14050bc30 {
struct ScriptParameter;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct ConditionCheckParams;

typedef std::aligned_storage<0x68, 8>::type ConditionParamStorage;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                  TESObjectREFR* subject, TESObjectREFR* containingReference, Script* script,
                  ScriptLocals* locals, TESObjectREFR** parent);
ConditionCheckParams* FUN_14072a7d0(ConditionCheckParams* context, TESObjectREFR* subject);
bool FUN_1404d45d0(ConditionCheckParams* context, TESObjectREFR* parent, const void* unused, float* result);

bool FUN_14050bc30(const ScriptParameter* parameters, const uint8_t* bytecode, TESObjectREFR* subject,
                   TESObjectREFR* containingReference, Script* script, ScriptLocals* locals,
                   float* result, uint32_t* offset)
{
    TESObjectREFR* parent = nullptr;
    if (FUN_1404e37d0(parameters, bytecode, offset, subject, containingReference, script, locals, &parent))
    {
        ConditionParamStorage storage;
        ConditionCheckParams* context = reinterpret_cast<ConditionCheckParams*>(&storage);
        FUN_14072a7d0(context, subject);
        return FUN_1404d45d0(context, parent, nullptr, result);
    }
    return false;
}
}   // namespace f4m_14050bc30

// @f4 0x14050bcd0
namespace f4m_14050bcd0 {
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

// The IsWardState condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d46f0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsWardState" (reference function), opcode 0x125a; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Ward State) and evaluates IsWardState on the calling reference with them.
bool Cmd_IsWardState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d46f0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050bcd0

// @f4 0x14050bd70
namespace f4m_14050bd70 {
struct ScriptContext;
struct ScriptTarget;
struct ScriptArgument;
struct ConditionContext {
    uint64_t contextWords[14];
};

extern "C" {
    void FUN_1404e37d0(ScriptContext*, ScriptArgument*, ScriptArgument*, ScriptTarget*,
                       ScriptArgument*, ScriptArgument*, ScriptArgument*, void**);
    void FUN_14072a7d0(ConditionContext*, ScriptTarget*);
    bool FUN_1404d47a0(ConditionContext*, void*, bool, ScriptArgument*);
}

bool FUN_14050bd70(ScriptContext* script, ScriptArgument* subject, ScriptTarget* target,
                   ScriptArgument* first, ScriptArgument* second, ScriptArgument* third,
                   ScriptArgument* result, ScriptArgument* options)
{
    if (target) {
        void* decodedArgument = 0;
        FUN_1404e37d0(script, subject, options, target, first, second, third, &decodedArgument);
        ConditionContext context;
        FUN_14072a7d0(&context, target);
        return FUN_1404d47a0(&context, decodedArgument, false, result);
    }
    return true;
}
}   // namespace f4m_14050bd70

// @f4 0x14050be10
namespace f4m_14050be10 {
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
class TESFaction;

extern PlayerCharacter* DAT_145aa4388;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The player's virtual functions up to slot 217 (vtable offset 0x6C8); the earlier slots are not used here.
class PlayerCharacterVirtuals217 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void SetCrimeGold(TESFaction* faction, bool violent, uint32_t amount);  // 214
    virtual void ModCrimeGold(TESFaction* faction, bool violent, int32_t amount);   // 215
    virtual void Unk216();
    virtual uint32_t GetCrimeGold(TESFaction* faction);                             // 217
};

// A form's full-name component; slot 8 (vtable offset 0x40) returns the name.
class TESFullNameVirtuals8 {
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

TESFaction* FUN_140d7ed10(Actor* actor);  // the actor's crime faction

// src: STRING "SetCrimeGold" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sets the player's (non-violent) crime gold with the given faction, or with the calling actor's crime faction, and
// reports the new amount when console echo is on.
bool Cmd_SetCrimeGold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            TESFaction* faction = NULL;
            uint32_t gold = 0;
            if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &gold,
                              &faction)) {
                if (!faction) {
                    faction = FUN_140d7ed10(actor);
                    if (!faction) {
                        return true;
                    }
                }
                reinterpret_cast<PlayerCharacterVirtuals217*>(DAT_145aa4388)->SetCrimeGold(faction, false, gold);
                if (DAT_146a8c830) {
                    TESFullNameVirtuals8* name = reinterpret_cast<TESFullNameVirtuals8*>(reinterpret_cast<char*>(faction) + 0x20);
                    ConsoleLog* console = DAT_1458e0ae0;
                    const uint32_t current = reinterpret_cast<PlayerCharacterVirtuals217*>(DAT_145aa4388)->GetCrimeGold(faction);
                    console->FUN_141262e90("Actor Crime Gold for faction %s has been set to %u ", name->GetFullName(), current);
                    return true;
                }
            }
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050be10

// @f4 0x14050bf60
namespace f4m_14050bf60 {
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
class TESFaction;

extern PlayerCharacter* DAT_145aa4388;  // the player

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The player's virtual functions up to slot 217 (vtable offset 0x6C8); the earlier slots are not used here.
class PlayerCharacterVirtuals217 {
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();
    virtual void Unk004();
    virtual void Unk005();
    virtual void Unk006();
    virtual void Unk007();
    virtual void Unk008();
    virtual void Unk009();
    virtual void Unk010();
    virtual void Unk011();
    virtual void Unk012();
    virtual void Unk013();
    virtual void Unk014();
    virtual void Unk015();
    virtual void Unk016();
    virtual void Unk017();
    virtual void Unk018();
    virtual void Unk019();
    virtual void Unk020();
    virtual void Unk021();
    virtual void Unk022();
    virtual void Unk023();
    virtual void Unk024();
    virtual void Unk025();
    virtual void Unk026();
    virtual void Unk027();
    virtual void Unk028();
    virtual void Unk029();
    virtual void Unk030();
    virtual void Unk031();
    virtual void Unk032();
    virtual void Unk033();
    virtual void Unk034();
    virtual void Unk035();
    virtual void Unk036();
    virtual void Unk037();
    virtual void Unk038();
    virtual void Unk039();
    virtual void Unk040();
    virtual void Unk041();
    virtual void Unk042();
    virtual void Unk043();
    virtual void Unk044();
    virtual void Unk045();
    virtual void Unk046();
    virtual void Unk047();
    virtual void Unk048();
    virtual void Unk049();
    virtual void Unk050();
    virtual void Unk051();
    virtual void Unk052();
    virtual void Unk053();
    virtual void Unk054();
    virtual void Unk055();
    virtual void Unk056();
    virtual void Unk057();
    virtual void Unk058();
    virtual void Unk059();
    virtual void Unk060();
    virtual void Unk061();
    virtual void Unk062();
    virtual void Unk063();
    virtual void Unk064();
    virtual void Unk065();
    virtual void Unk066();
    virtual void Unk067();
    virtual void Unk068();
    virtual void Unk069();
    virtual void Unk070();
    virtual void Unk071();
    virtual void Unk072();
    virtual void Unk073();
    virtual void Unk074();
    virtual void Unk075();
    virtual void Unk076();
    virtual void Unk077();
    virtual void Unk078();
    virtual void Unk079();
    virtual void Unk080();
    virtual void Unk081();
    virtual void Unk082();
    virtual void Unk083();
    virtual void Unk084();
    virtual void Unk085();
    virtual void Unk086();
    virtual void Unk087();
    virtual void Unk088();
    virtual void Unk089();
    virtual void Unk090();
    virtual void Unk091();
    virtual void Unk092();
    virtual void Unk093();
    virtual void Unk094();
    virtual void Unk095();
    virtual void Unk096();
    virtual void Unk097();
    virtual void Unk098();
    virtual void Unk099();
    virtual void Unk100();
    virtual void Unk101();
    virtual void Unk102();
    virtual void Unk103();
    virtual void Unk104();
    virtual void Unk105();
    virtual void Unk106();
    virtual void Unk107();
    virtual void Unk108();
    virtual void Unk109();
    virtual void Unk110();
    virtual void Unk111();
    virtual void Unk112();
    virtual void Unk113();
    virtual void Unk114();
    virtual void Unk115();
    virtual void Unk116();
    virtual void Unk117();
    virtual void Unk118();
    virtual void Unk119();
    virtual void Unk120();
    virtual void Unk121();
    virtual void Unk122();
    virtual void Unk123();
    virtual void Unk124();
    virtual void Unk125();
    virtual void Unk126();
    virtual void Unk127();
    virtual void Unk128();
    virtual void Unk129();
    virtual void Unk130();
    virtual void Unk131();
    virtual void Unk132();
    virtual void Unk133();
    virtual void Unk134();
    virtual void Unk135();
    virtual void Unk136();
    virtual void Unk137();
    virtual void Unk138();
    virtual void Unk139();
    virtual void Unk140();
    virtual void Unk141();
    virtual void Unk142();
    virtual void Unk143();
    virtual void Unk144();
    virtual void Unk145();
    virtual void Unk146();
    virtual void Unk147();
    virtual void Unk148();
    virtual void Unk149();
    virtual void Unk150();
    virtual void Unk151();
    virtual void Unk152();
    virtual void Unk153();
    virtual void Unk154();
    virtual void Unk155();
    virtual void Unk156();
    virtual void Unk157();
    virtual void Unk158();
    virtual void Unk159();
    virtual void Unk160();
    virtual void Unk161();
    virtual void Unk162();
    virtual void Unk163();
    virtual void Unk164();
    virtual void Unk165();
    virtual void Unk166();
    virtual void Unk167();
    virtual void Unk168();
    virtual void Unk169();
    virtual void Unk170();
    virtual void Unk171();
    virtual void Unk172();
    virtual void Unk173();
    virtual void Unk174();
    virtual void Unk175();
    virtual void Unk176();
    virtual void Unk177();
    virtual void Unk178();
    virtual void Unk179();
    virtual void Unk180();
    virtual void Unk181();
    virtual void Unk182();
    virtual void Unk183();
    virtual void Unk184();
    virtual void Unk185();
    virtual void Unk186();
    virtual void Unk187();
    virtual void Unk188();
    virtual void Unk189();
    virtual void Unk190();
    virtual void Unk191();
    virtual void Unk192();
    virtual void Unk193();
    virtual void Unk194();
    virtual void Unk195();
    virtual void Unk196();
    virtual void Unk197();
    virtual void Unk198();
    virtual void Unk199();
    virtual void Unk200();
    virtual void Unk201();
    virtual void Unk202();
    virtual void Unk203();
    virtual void Unk204();
    virtual void Unk205();
    virtual void Unk206();
    virtual void Unk207();
    virtual void Unk208();
    virtual void Unk209();
    virtual void Unk210();
    virtual void Unk211();
    virtual void Unk212();
    virtual void Unk213();
    virtual void SetCrimeGold(TESFaction* faction, bool violent, uint32_t amount);  // 214
    virtual void ModCrimeGold(TESFaction* faction, bool violent, int32_t amount);   // 215
    virtual void Unk216();
    virtual uint32_t GetCrimeGold(TESFaction* faction);                             // 217
};

// A form's full-name component; slot 8 (vtable offset 0x40) returns the name.
class TESFullNameVirtuals8 {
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

TESFaction* FUN_140d7ed10(Actor* actor);  // the actor's crime faction

// src: STRING "ModCrimeGold" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Changes the player's crime gold (violent when the second argument is positive) with the given faction, or with the
// calling actor's crime faction, and reports the new amount when console echo is on.
bool Cmd_ModCrimeGold_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            TESFaction* faction = NULL;
            int32_t amount = 0;
            int32_t violent = 0;
            if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &amount,
                              &violent, &faction)) {
                if (!faction) {
                    faction = FUN_140d7ed10(actor);
                    if (!faction) {
                        return true;
                    }
                }
                bool isViolent = false;
                if (violent > 0) {
                    isViolent = true;
                }
                reinterpret_cast<PlayerCharacterVirtuals217*>(DAT_145aa4388)->ModCrimeGold(faction, isViolent, amount);
                if (DAT_146a8c830) {
                    TESFullNameVirtuals8* name = reinterpret_cast<TESFullNameVirtuals8*>(reinterpret_cast<char*>(faction) + 0x20);
                    ConsoleLog* console = DAT_1458e0ae0;
                    const uint32_t current = reinterpret_cast<PlayerCharacterVirtuals217*>(DAT_145aa4388)->GetCrimeGold(faction);
                    console->FUN_141262e90("Actor Crime Gold for faction %s has been modified to %u ", name->GetFullName(), current);
                    return true;
                }
            }
        }
        return true;
    }
    return true;
}
}   // namespace f4m_14050bf60
