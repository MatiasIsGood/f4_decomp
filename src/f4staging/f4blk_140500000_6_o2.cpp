// src/f4staging/f4blk_140500000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdint.h>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include "Actor.h"

// @f4 0x140506010
namespace f4m_140506010 {
// Always true (a trivial override).
bool FUN_140506010()
{
    return true;
}
}   // namespace f4m_140506010

// @f4 0x140506020
namespace f4m_140506020 {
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

extern PlayerCharacter* DAT_145aa4388;  // the player

// A position in the world.
struct PlaceLocationMarkerPoint {
    float x;  // 00
    float y;  // 04
    float z;  // 08
};

// One of the ten marker kinds the command can place (16 bytes each).
struct PlaceLocationMarkerKind {
    void* unk00;  // 00
    void* unk08;  // 08
};

extern PlaceLocationMarkerKind DAT_14384ea50[];  // the marker kinds, indexed by kind % 10

// Places a location marker at a position with an optional name.
void FUN_1403b8b50(void* markers, const PlaceLocationMarkerPoint* position, const char* name,
                   const PlaceLocationMarkerKind* kind);

// src: STRING "PlaceLocationMarker" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Places a location marker of one of ten kinds at the given position, named by the optional text, in the player's
// marker list (+0xB8) when the player has one.
bool Cmd_PlaceLocationMarker_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char name[512] = "";
    uint32_t kind = 0;
    float x;
    float y;
    float z;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &x, &y, &z,
                       name, &kind)) {
        return false;
    }
    void* markers = *reinterpret_cast<void**>(reinterpret_cast<char*>(DAT_145aa4388) + 0xB8);
    if (markers) {
        PlaceLocationMarkerPoint position;
        position.x = x;
        position.y = y;
        position.z = z;
        if (strlen(name)) {
            FUN_1403b8b50(markers, &position, name, &DAT_14384ea50[kind % 10]);
        } else {
            FUN_1403b8b50(markers, &position, NULL, &DAT_14384ea50[kind % 10]);
        }
    }
    return true;
}
}   // namespace f4m_140506020

// @f4 0x1405061b0
namespace f4m_1405061b0 {
uint64_t FUN_1403b8b80(uint64_t);

extern uint64_t DAT_145aa4388;

uint8_t FUN_1405061b0()
{
    const uint64_t value1 = DAT_145aa4388;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0xb8);
    if (value2 == 0) {
        return 1;
    }
    FUN_1403b8b80(value2);
    return 1;
}
}   // namespace f4m_1405061b0

// @f4 0x140506360
namespace f4m_140506360 {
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

// The Exists condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0450(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "Exists" (reference function), opcode 0x119e; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (ObjectReferenceID) and evaluates Exists on the calling reference with them.
bool Cmd_Exists_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                        TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                        uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0450(params, first, NULL, result);
}
}   // namespace f4m_140506360

// @f4 0x140506400
namespace f4m_140506400 {
struct CallFrame140506400 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140506400* control, const void* input);
uintptr_t FUN_1404d0480(CallFrame140506400* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140506400(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140506400 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0480(&control, 0, 0, extra);
}
}   // namespace f4m_140506400

// @f4 0x140506440
namespace f4m_140506440 {
struct CallFrame140506440 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140506440* control, const void* input);
uintptr_t FUN_1404d04a0(CallFrame140506440* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140506440(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140506440 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d04a0(&control, 0, 0, extra);
}
}   // namespace f4m_140506440

// @f4 0x140506480
namespace f4m_140506480 {
struct CallFrame140506480 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140506480* control, const void* input);
uintptr_t FUN_1404d0500(CallFrame140506480* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140506480(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140506480 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0500(&control, 0, 0, extra);
}
}   // namespace f4m_140506480

// @f4 0x1405064c0
namespace f4m_1405064c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective
class BGSQuestObjective {
public:
    // whether the objective is shown in the Pip-Boy in this state
    static bool IsDisplayedState(uint8_t state) { return state == 1 || state == 3 || state == 5; }
    static bool IsCompletedState(uint8_t state) { return state == 2 || state == 3 || state == 4 || state == 5; }

    void FUN_140577840(int32_t state);  // sets the objective state

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* FUN_1405d5fc0(uint32_t index);   // the objective with this index
    bool IsCompleted() const { return (m_flags >> 1) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_flags;                   // f4
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetObjectiveCompleted)
bool Cmd_SetObjectiveCompleted_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    uint32_t index;
    int32_t completed;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest,
            &index, &completed))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->FUN_1405d5fc0(index);
        if (objective && !quest->IsCompleted()) {
            const uint8_t state = objective->m_state;
            if (completed) {
                if (!BGSQuestObjective::IsCompletedState(state))
                    objective->FUN_140577840(BGSQuestObjective::IsDisplayedState(state) ? 3 : 2);
            } else if (BGSQuestObjective::IsCompletedState(state)) {
                objective->FUN_140577840(BGSQuestObjective::IsDisplayedState(state) ? 1 : 0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1405064c0

// @f4 0x1405065b0
namespace f4m_1405065b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsCompleted() const { return m_state >= 2 && m_state <= 5; }
    void FUN_140577840(uint32_t state);    // changes the objective state

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* FUN_1405d5fc0(int32_t index);   // the objective with this index, or null
    bool IsStopping() const { return (m_flagsF4 >> 1) & 1; }

    uint8_t pad00[0xf4];
    uint16_t m_flagsF4;                 // f4
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetObjectiveDisplayed)
bool Cmd_SetObjectiveDisplayed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    int32_t displayed;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index,
            &displayed))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->FUN_1405d5fc0(index);
        if (objective && !quest->IsStopping()) {
            if (displayed) {
                if (!objective->IsDisplayed())
                    objective->FUN_140577840(1);
            } else {
                objective->FUN_140577840(0);
            }
        }
    }
    return true;
}
}   // namespace f4m_1405065b0

// @f4 0x140506680
namespace f4m_140506680 {
enum SCRIPT_PARAM_TYPE {
    SCRIPT_PARAM_INVALID = -1
};

struct SCRIPT_PARAMETER {
    const char* pParamName;
    SCRIPT_PARAM_TYPE eParamType;
    bool bOptional;
};

class TESObjectREFR;
class ScriptLocals;
class TESQuest;
class BGSBaseAlias;
class BGSQuestInstanceText;
class BGSLocation;
class TESGlobal;

enum QUEST_OBJECTIVE_STATE {
    QOS_DORMANT = 0,
    QOS_DISPLAYED = 1,
    QOS_COMPLETED = 2,
    QOS_COMPLETED_DISPLAYED = 3,
    QOS_FAILED = 4,
    QOS_FAILED_DISPLAYED = 5
};

class BGSQuestObjective {
public:
    void SetState(QUEST_OBJECTIVE_STATE aeNewState);
    bool IsDisplayed() const {
        return cState == QOS_DISPLAYED || cState == QOS_COMPLETED_DISPLAYED || cState == QOS_FAILED_DISPLAYED;
    }
    bool IsCompleted() const {
        return cState == QOS_COMPLETED || cState == QOS_COMPLETED_DISPLAYED;
    }
    bool IsFailed() const {
        return cState == QOS_FAILED || cState == QOS_FAILED_DISPLAYED;
    }

    BSFixedString DisplayText;
    TESQuest* pOwnerQuest;
    void* Targets;
    uint32_t uiFlags;
    uint16_t usIndex;
    uint8_t bInitialized;
    uint8_t cState;
};

class BGSStoryManagerTreeForm : public TESForm {
public:
    uint32_t uiLastVisitorID;
};

class TESFullName : public BaseFormComponent {
public:
    BSFixedString fullName;
};

struct QUEST_DATA {
    float fQuestDelayTime;
    uint16_t flags;
    int8_t cPriority;
    uint8_t cType;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

struct QuestMapBlock {
    void* pVtableOrAllocator;
    void* pEntries;
    uint32_t uiCapacity;
    uint32_t uiFreeCount;
    uint32_t uiLastFree;
    uint32_t uiSize;
    void* pSentinel;
    void* pTableTail;
};

class TESQuest : public BGSStoryManagerTreeForm {
public:
    BGSQuestObjective* GetObjective(unsigned int auiIndex);
    bool IsCompleted() const { return ((data.flags >> 1) & 1) != 0; }

    TESFullName fullName;
    BSTArray<BGSQuestInstanceText*> InstanceDataA;
    uint32_t uiCurrentInstanceID;
    BSTArray<void*> FileOffsetA;
    BSTArray<BGSBaseAlias*> pAliasesA;
    QuestMapBlock pAliasedLocMap;
    BSTArray<void*> hAliasedHandlesA;
    uint64_t AliasAccessLock;
    BGSLocation* pNonDormantLocation;
    TESGlobal* pQuestCompleteXPGlobal;
    BSFixedString cSWFFile;
    QUEST_DATA data;
};

class Script : public TESForm {
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, ...);

    static bool SetObjectiveFailedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
        float& afReturnValue, unsigned int& auiOffset);
};

// src: PC_PDB_2019 0x140506680
bool Script::SetObjectiveFailedFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
    float& afReturnValue, unsigned int& auiOffset)
{
    TESQuest* pquest;
    unsigned int iindex;
    int ival;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &iindex, &ival)) {
        return false;
    }

    if (pquest) {
        BGSQuestObjective* pObjective = pquest->GetObjective(iindex);
        if (pObjective && !pquest->IsCompleted()) {
            if (ival) {
                if (!pObjective->IsCompleted() && !pObjective->IsFailed()) {
                    pObjective->SetState(pObjective->IsDisplayed() ? QOS_FAILED_DISPLAYED : QOS_FAILED);
                }
            } else {
                pObjective->SetState(QOS_DORMANT);
            }
        }
    }
    return true;
}
}   // namespace f4m_140506680

// @f4 0x140506750
namespace f4m_140506750 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsFailed() const { return m_state == 4 || m_state == 5; }

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* FUN_1405d5fc0(int32_t index);   // the objective with this index, or null
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetObjectiveFailed)
bool Cmd_GetObjectiveFailed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->FUN_1405d5fc0(index);
        if (objective) {
            result = objective->IsFailed() ? 1.0f : 0.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetObjectiveFailed >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_140506750

// @f4 0x140506820
namespace f4m_140506820 {
struct Quest;
struct Script;
struct ScriptReference;
struct ScriptEventList;
struct ScriptParameters;
struct ScriptLog;

struct Objective
{
    const char* text;
    Quest* quest;
    void* targets;
    uint32_t index;
    uint16_t flags;
    uint8_t targetCount;
    uint8_t state;
};

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLog* DAT_1458e0ae0;

bool FUN_1404e37d0(const ScriptParameters*, const char*, uint32_t*, ScriptReference*, ScriptReference*, Script*, ScriptEventList*, Quest**, uint32_t*);
Objective* FUN_1405d5fc0(Quest*, uint32_t);
void FUN_141262e90(ScriptLog*, const char*, ...);

bool FUN_140506820(const ScriptParameters* parameters, const char* arguments,
                  ScriptReference* reference, ScriptReference* callingReference,
                  Script* script, ScriptEventList* events, float* result, uint32_t* offset)
{
    uint32_t objectiveIndex;
    Quest* quest;
    if (!FUN_1404e37d0(parameters, arguments, offset, reference, callingReference, script, events, &quest, &objectiveIndex))
        return false;

    if (quest)
    {
        Objective* objective = FUN_1405d5fc0(quest, objectiveIndex);
        if (objective)
        {
            const float completed = objective->state >= 2 && objective->state <= 3 ? 1.0f : 0.0f;
            *result = completed;
            if (DAT_146a8c830)
                FUN_141262e90(DAT_1458e0ae0, "GetObjectiveCompleted >> %0.2f", completed);
        }
    }
    return true;
}
}   // namespace f4m_140506820

// @f4 0x1405068f0
namespace f4m_1405068f0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BGSQuestObjective (only the state is used here)
struct BGSQuestObjective {
    bool IsDisplayed() const { return m_state == 1 || m_state == 3 || m_state == 5; }
    bool IsFailed() const { return m_state == 4 || m_state == 5; }

    uint8_t pad00[0x1f];
    uint8_t m_state;                    // 1f
};

// stand-in: TESQuest
class TESQuest {
public:
    BGSQuestObjective* FUN_1405d5fc0(int32_t index);   // the objective with this index, or null
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetObjectiveDisplayed)
bool Cmd_GetObjectiveDisplayed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest;
    int32_t index;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &index))
        return false;
    if (quest) {
        BGSQuestObjective* objective = quest->FUN_1405d5fc0(index);
        if (objective) {
            result = objective->IsDisplayed() ? 1.0f : 0.0f;
            if (DAT_146a8c830)
                DAT_1458e0ae0->FUN_141262e90("GetObjectiveDisplayed >> %0.2f", result);
        }
    }
    return true;
}
}   // namespace f4m_1405068f0

// @f4 0x1405069d0
namespace f4m_1405069d0 {
struct CallFrame1405069d0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405069d0* control, const void* input);
uintptr_t FUN_1404d0560(CallFrame1405069d0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405069d0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405069d0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0560(&control, 0, 0, extra);
}
}   // namespace f4m_1405069d0

// @f4 0x140506a10
namespace f4m_140506a10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESQuest {
public:
    void FUN_1405d6110();  // completes all of its objectives
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "CompleteAllObjectives" (help "Complete all of a quest's objectives"), opcode 0x11ac; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Reads its quest argument and, when one is given, completes all of its objectives.
bool Cmd_CompleteAllObjectives_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESQuest* quest = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &quest)) {
        return false;
    }
    if (quest) {
        quest->FUN_1405d6110();
    }
    return true;
}
}   // namespace f4m_140506a10

// @f4 0x140506a80
namespace f4m_140506a80 {
bool FUN_1404e37d0(
    const void* paramInfo,
    const void* scriptData,
    void* opcodeOffsetPtr,
    void* thisObj,
    void* containingObj,
    void* scriptObj,
    void* locals,
    void** refOut);
void FUN_1405d61a0(void* obj);

// Evaluates script command parameters and releases any resolved reference wrapper.  // src: reasoned
bool FUN_140506a80(
    const void* paramInfo,
    const void* scriptData,
    void* thisObj,
    void* containingObj,
    void* scriptObj,
    void* locals,
    void* /* result */,
    void* opcodeOffsetPtr) {
    void* resolvedRef = nullptr;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffsetPtr, thisObj, containingObj, scriptObj, locals, &resolvedRef)) {
        return false;
    }
    if (resolvedRef) {
        FUN_1405d61a0(resolvedRef);
    }
    return true;
}
}   // namespace f4m_140506a80

// @f4 0x140506af0
namespace f4m_140506af0 {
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

// The GetIsObjectType condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d05b0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsObjectType" (reference function), opcode 0x11b0; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Form Type) and evaluates GetIsObjectType on the calling reference with them.
bool Cmd_GetIsObjectType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint8_t first = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d05b0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140506af0

// @f4 0x140506b80
namespace f4m_140506b80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Starts the screen blood effect: count splatters (capped by the free slots); a value of 0 or less
// uses the configured default.
void FUN_1401e4d30(uint32_t count, float value, void* extra);

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "TriggerScreenBlood" (short name "tsb", help "Trigger screen blood"), opcode 0x1202; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Shows the given number of screen blood splatters with the default settings.
bool Cmd_TriggerScreenBlood_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t count = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &count)) {
        return false;
    }
    FUN_1401e4d30(count, 0.0f, NULL);
    return true;
}
}   // namespace f4m_140506b80

// @f4 0x140506bf0
namespace f4m_140506bf0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// src: reasoned name. The audio system manager; only its multithreading switches are used here.
class BSAudioManager {
public:
    void FUN_141aca350();  // turns audio multithreading on
    void FUN_141aca2e0();  // turns audio multithreading off
};

BSAudioManager* FUN_141ac9a70();  // the audio manager

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAudioMultithreading" (short name "SAM"), opcode 0x11af; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Turns audio multithreading on (nonzero) or off (zero).
bool Cmd_SetAudioMultithreading_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t enable;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &enable)) {
        return false;
    }
    if (enable) {
        FUN_141ac9a70()->FUN_141aca350();
    } else {
        FUN_141ac9a70()->FUN_141aca2e0();
    }
    return true;
}
}   // namespace f4m_140506bf0

// @f4 0x140506c70
namespace f4m_140506c70 {
// Always true (a trivial override).
bool FUN_140506c70()
{
    return true;
}
}   // namespace f4m_140506c70

// @f4 0x140506c80
namespace f4m_140506c80 {
struct ScriptParameter;
struct TESObjectREFR;
struct Script;
struct ScriptEventList;
struct TESForm;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* opcodeOffset, TESObjectREFR* callingReference, TESObjectREFR* containingReference,
    Script* script, ScriptEventList* eventList, ...);

bool FUN_140506c80(const ScriptParameter* parameters, const uint8_t* bytecode,
    TESObjectREFR* callingReference, TESObjectREFR* containingReference, Script* script,
    ScriptEventList* eventList, double* result, uint32_t* opcodeOffset)
{
    TESForm* form = 0;
    return FUN_1404e37d0(parameters, bytecode, opcodeOffset, callingReference,
        containingReference, script, eventList, &form) ? true : false;
}
}   // namespace f4m_140506c80

// @f4 0x140506ce0
namespace f4m_140506ce0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFile;

extern MemoryManager DAT_1438cc980;     // the heap
extern int32_t DAT_1438cce00;           // the heap's init state (2 = ready)
void FUN_141b0f450(MemoryManager* heap, int32_t* state);   // initialises the heap once

// the heap singleton, set up on first use
__forceinline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

// stand-in: BSSimpleList (a singly linked list whose head node is stored inline)
template <class T>
class BSSimpleList {
public:
    struct Node {
        Node(T item) : m_item(item), m_next(0) {}
        void* operator new(size_t, void* where) { return where; }
        void operator delete(void*, void*) {}
        void operator delete(void*) {}

        T m_item;                       // 00
        Node* m_next;                   // 08
    };

    void PushFront(T item)
    {
        if (m_head.m_item) {
            Node* node = new Node(m_head.m_item);
            node->m_next = m_head.m_next;
            m_head.m_next = node;
        }
        m_head.m_item = item;
    }

    Node m_head;                        // 00
};

// stand-in: TESForm
class TESForm {
public:
    virtual void vf000(); virtual void vf008(); virtual void vf010(); virtual void vf018();
    virtual void vf020(); virtual void vf028(); virtual void vf030(); virtual void vf038();
    virtual void vf040(); virtual void vf048(); virtual void vf050(); virtual void vf058();
    virtual void vf060(); virtual void vf068(); virtual void vf070(); virtual void vf078();
    virtual void vf080(); virtual void vf088(); virtual void vf090(); virtual void vf098();
    virtual void vf0A0(); virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8();
    virtual void vf0C0(); virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8();
    virtual void vf0E0(); virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8();
    virtual void vf100(); virtual void vf108(); virtual void vf110(); virtual void vf118();
    virtual void vf120(); virtual void vf128(); virtual void vf130(); virtual void vf138();
    virtual void SetDelete(bool deleted);

    bool IsDeleted() const { return (m_formFlags >> 5) & 1; }
    TESFile* GetFile(int32_t index);    // the file that defines the form (0 = the first)

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10
};

// stand-in: TESObjectREFR
class TESObjectREFR : public TESForm {
public:
    bool FUN_1403f4da0();               // whether the reference is persistent
};

void SetReferenceWantsDelete(TESObjectREFR* ref, bool wantsDelete);

extern TESObjectREFR* DAT_145aa4388;    // the player
extern BSSimpleList<TESObjectREFR*> DAT_1459d9fb0;  // references created at runtime that wait to be deleted

// src: string in the executable (console command table: MarkForDelete)
bool Cmd_MarkForDelete_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && !thisObj->IsDeleted() && thisObj != DAT_145aa4388) {
        thisObj->SetDelete(true);
        if (!thisObj->GetFile(0) && !thisObj->FUN_1403f4da0()) {
            SetReferenceWantsDelete(thisObj, true);
            if (DAT_1459d9fb0.m_head.m_item) {
                BSSimpleList<TESObjectREFR*>::Node* node = new (GetMemoryManager().Allocate(sizeof(BSSimpleList<TESObjectREFR*>::Node), 0, false)) BSSimpleList<TESObjectREFR*>::Node(DAT_1459d9fb0.m_head.m_item);
                node->m_next = DAT_1459d9fb0.m_head.m_next;
                DAT_1459d9fb0.m_head.m_next = node;
            }
            DAT_1459d9fb0.m_head.m_item = thisObj;
        }
    }
    return true;
}
}   // namespace f4m_140506ce0

// @f4 0x140506dd0
namespace f4m_140506dd0 {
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

void FUN_140cc1b90(bool enable, bool unk);      // turns the Pip-Boy radio on or off
void FUN_140cc19d0(float frequency, bool unk);  // tunes the Pip-Boy radio

// src: STRING "PipboyRadio" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Turns the Pip-Boy radio on ("enable"/"on") or off ("disable"/"off"), or tunes it to the given frequency (a positive
// number, or else an unsigned station number).
bool Cmd_PipboyRadio_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char command[512];
    float unused = -1.0f;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, command, &unused)) {
        if (!_stricmp("enable", command) || !_stricmp("on", command)) {
            FUN_140cc1b90(true, true);
            return true;
        }
        if (!_stricmp("disable", command) || !_stricmp("off", command)) {
            FUN_140cc1b90(false, true);
            return true;
        }
        float frequency = static_cast<float>(atof(command));
        if (!(frequency > 0.0f)) {
            const uint32_t station = atoi(command);
            if (!station) {
                return true;
            }
            frequency = static_cast<float>(station);
        }
        FUN_140cc19d0(frequency, false);
        return true;
    }
    return false;
}
}   // namespace f4m_140506dd0

// @f4 0x140506f10
namespace f4m_140506f10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: TESObjectREFR (only the form type is used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetNPCRadio)
bool Cmd_SetNPCRadio_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* radio = 0;
    uint32_t enable = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable, &radio)) {
        Actor* actor = thisObj ? thisObj->AsActor() : 0;
        if (actor && radio)
            return true;
    }
    return false;
}
}   // namespace f4m_140506f10

// @f4 0x140506fb0
namespace f4m_140506fb0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetBroadcastState", opcode 0x11d4; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetBroadcastState_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t broadcastState = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &broadcastState)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140506fb0
