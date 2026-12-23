// src/f4staging/f4blk_140500000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14050a180
namespace f4m_14050a180 {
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

// A reference-counted animation graph manager (count at +8); the last release deletes it through slot 0, its scalar
// deleting destructor.
class AnimationGraphManagerRef {
public:
    virtual void DeleteThis(uint32_t flags);  // 0

    volatile long refCount;  // 08
};

// The animation graph manager holder part of a reference (+0x48); slot 4 (vtable offset 0x20) hands out the manager.
class AnimationGraphHolderVirtuals4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool GetAnimationGraphManager(AnimationGraphManagerRef** manager);  // 4
};

// Sends an animation event (with an optional argument) through a graph manager.
bool FUN_140f92a20(AnimationGraphManagerRef** manager, const char* eventName, const char* argument, TESObjectREFR* ref);

// src: STRING "RecvAnimEvent" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Sends an animation event to the calling reference (or the player) through its animation graph manager.
bool Cmd_RecvAnimEvent_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    char eventName[512];
    char argument[512] = "";
    const bool parsed = FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals,
                                      eventName, argument);
    if (parsed) {
        AnimationGraphManagerRef* manager = NULL;
        if (!refObject) {
            refObject = reinterpret_cast<TESObjectREFR*>(DAT_145aa4388);
        }
        if (refObject && reinterpret_cast<AnimationGraphHolderVirtuals4*>(reinterpret_cast<char*>(refObject) + 0x48)->GetAnimationGraphManager(&manager)) {
            if (!FUN_140f92a20(&manager, eventName, argument, refObject)) {
                DAT_1458e0ae0->FUN_141262e90("Unable to Call Notify properly for unspecified reason.");
            }
        } else {
            DAT_1458e0ae0->FUN_141262e90("No reference selected or it has no animation graph manager.");
        }
        AnimationGraphManagerRef* held = manager;
        if (held && _InterlockedExchangeAdd(&held->refCount, -1) - 1 == 0) {
            held->DeleteThis(1);
        }
    }
    return parsed;
}
}   // namespace f4m_14050a180

// @f4 0x14050a500
namespace f4m_14050a500 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class BGSKeyword;
class BGSLocation;

// stand-in: the story manager event a script sends through a keyword
struct BGSScriptEvent {
    void FUN_1407e7250(BGSKeyword* keyword, BGSLocation* location, TESObjectREFR* ref1, TESObjectREFR* ref2,
        int32_t value1, int32_t value2);    // constructor

    uint8_t data[0x20];
};

// stand-in: the story event manager
class BGSStoryEventManager {
public:
    void FUN_1407ed840(uint32_t eventID, BGSScriptEvent* event);    // queues the event
};

BGSStoryEventManager* FUN_14038ad70();  // the story event manager singleton
extern uint32_t DAT_14374ab70;          // the event ID of a script event

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: CreateEvent)
bool Cmd_CreateEvent_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSKeyword* keyword = 0;
    BGSLocation* location = 0;
    TESObjectREFR* ref1 = 0;
    TESObjectREFR* ref2 = 0;
    int32_t value1 = 0;
    int32_t value2 = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
            &keyword, &location, &ref1, &ref2, &value1, &value2))
        return false;
    BGSScriptEvent event;
    event.FUN_1407e7250(keyword, location, ref1, ref2, value1, value2);
    FUN_14038ad70()->FUN_1407ed840(DAT_14374ab70, &event);
    return true;
}
}   // namespace f4m_14050a500

// @f4 0x14050a600
namespace f4m_14050a600 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESNPC;
class Actor;

class TESObjectREFR
{
public:
    Actor* AsActor() { return cFormType == 0x41 ? (Actor*)this : 0; }
    char pad00[0x1a];
    unsigned char cFormType;
};

class Actor : public TESObjectREFR
{
public:
    TESNPC* GetNPC() const;
    void ClearCachedFactionFightReaction(Actor* apTarget);
};

class BGSRelationship
{
public:
    enum RELATIONSHIP_LEVEL
    {
        RL_LOVER,
        RL_ALLY,
        RL_CONFIDANT,
        RL_FRIEND,
        RL_ACQUAINTANCE,
        RL_RIVAL,
        RL_FOE,
        RL_ENEMY,
        RL_ARCHNEMESIS,
        RL_COUNT
    };
    static RELATIONSHIP_LEVEL NumericValueToRelationship(int aiValue);
    static RELATIONSHIP_LEVEL GetRelationshipLevel(const TESNPC* apNPC1, const TESNPC* apNPC2);
    static BGSRelationship* SetRelationshipLevel(TESNPC* apNPC1, TESNPC* apNPC2, RELATIONSHIP_LEVEL aeLevel);
};

// relationship level -> rank number
extern const uint32_t DAT_143714428[];

extern uint32_t DAT_14374ab18;

class BGSRelationshipChangeRankEvent
{
public:
    BGSRelationshipChangeRankEvent(TESObjectREFR* apRef1, TESObjectREFR* apRef2, uint32_t auiOldRank, uint32_t auiNewRank);
    static uint32_t GetEventType() { return DAT_14374ab18; }

    TESObjectREFR* pRef1;
    TESObjectREFR* pRef2;
    uint32_t uiOldRank;
    uint32_t uiNewRank;
};

class BGSStoryEventManager
{
public:
    template <class T>
    uint32_t AddEvent(const T& arEvent) { return AddEvent(T::GetEventType(), &arEvent); }
protected:
    uint32_t AddEvent(uint32_t auiType, const void* apEvent);
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetRelationshipRankFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset);
};

// src: PC_PDB_2019 0x14050a600
bool Script::SetRelationshipRankFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset)
{
    bool bResult = true;
    Actor* pactor = apRefObject ? apRefObject->AsActor() : 0;
    if (pactor)
    {
        Actor* pTarget = 0;
        int ilevel = 0;
        TESNPC* pNPC = pactor->GetNPC();
        ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pTarget, &ilevel);
        if (pTarget)
        {
        TESNPC* pTargetNPC = pTarget->GetNPC();
        BGSRelationship::RELATIONSHIP_LEVEL eNew = BGSRelationship::NumericValueToRelationship(ilevel);
        if (eNew < BGSRelationship::RL_COUNT)
        {
            BGSRelationship::RELATIONSHIP_LEVEL eOld = BGSRelationship::GetRelationshipLevel(pNPC, pTargetNPC);
            BGSRelationship::SetRelationshipLevel(pNPC, pTargetNPC, eNew);
            pactor->ClearCachedFactionFightReaction(pTarget);
            if (eNew != eOld)
            {
                BGSRelationshipChangeRankEvent changerelationshipEvent(pactor, pTarget, DAT_143714428[eOld], DAT_143714428[eNew]);
                BSTSingletonImplicit<BGSStoryEventManager>::QInstance().AddEvent(changerelationshipEvent);
            }
        }
        }
        else
            bResult = false;
    }
    return bResult;
}
}   // namespace f4m_14050a600

// @f4 0x14050a780
namespace f4m_14050a780 {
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

// The GetRelationshipRank condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d3130(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetRelationshipRank" (reference function), opcode 0x1193; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates GetRelationshipRank on the calling reference with them.
bool Cmd_GetRelationshipRank_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d3130(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050a780

// @f4 0x14050a820
namespace f4m_14050a820 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESQuest
class TESQuest {
public:
    bool IsRunning() const { return (m_flags & 1) != 0; }
    bool IsStopping() const { return ((m_flags >> 7) & 1) != 0; }

    uint8_t pad000[0xf4];
    uint16_t m_flags;                   // 0f4
    uint8_t pad0f6[0x2d0 - 0xf6];
    void* m_pendingStart;               // 2d0
};

// stand-in: BGSScene
class BGSScene {
public:
    void FUN_14058ef40();               // resets the scene
    void FUN_14058da70(bool start);     // starts or stops the scene

    uint8_t pad00[0xa8];
    TESQuest* m_parentQuest;            // a8
    uint8_t padb0[0xd0 - 0xb0];
    uint32_t m_startPhase;              // d0
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: StartScene)
bool Cmd_StartScene_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t phase = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene, &phase)) {
        if (scene) {
            TESQuest* quest = scene->m_parentQuest;
            if (quest && quest->IsRunning() && !quest->IsStopping() && !quest->m_pendingStart) {
                scene->FUN_14058ef40();
                scene->FUN_14058da70(true);
                scene->m_startPhase = phase;
            }
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050a820

// @f4 0x14050a8e0
namespace f4m_14050a8e0 {
struct ScriptParameter;
struct Script;
struct ScriptEventList;
struct ScriptReference;

struct ScriptCondition
{
    void* vtable;
    void* next;
    uint64_t comparisonValue;
    uint64_t functionArguments;
    uint32_t functionIndex;
    uint32_t runOnType;
    uint32_t flags;
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* cursor, ScriptReference* callingReference, ScriptReference* targetReference,
    Script* script, ScriptEventList* events, ScriptCondition** condition);

bool FUN_14050a8e0(const ScriptParameter* parameters, const uint8_t* bytecode,
    ScriptReference* callingReference, ScriptReference* targetReference, Script* script,
    ScriptEventList* events, void* commandResult, uint32_t* cursor)
{
    ScriptCondition* condition = 0;
    if (FUN_1404e37d0(parameters, bytecode, cursor, callingReference, targetReference,
            script, events, &condition))
    {
        if (condition)
            condition->flags |= 0x100000;
        return true;
    }
    return false;
}
}   // namespace f4m_14050a8e0

// @f4 0x14050a950
namespace f4m_14050a950 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESForm
class TESForm {
public:
    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

// stand-in: BGSScene
class BGSScene : public TESForm {
};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404d3210(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: IsScenePlaying)
bool Cmd_IsScenePlaying_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(thisObj);
        const uint32_t sceneID = scene ? scene->m_formID : 0;
        return FUN_1404d3210(params, (void*)(uintptr_t)sceneID, 0, result);
    }
    return false;
}
}   // namespace f4m_14050a950

// @f4 0x14050aa00
namespace f4m_14050aa00 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESForm (only the form id is used here)
class TESForm {
public:
    void* m_vtable;                     // 00
    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
};

class BGSScene : public TESForm {};

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404d32e0(ConditionCheckParams& params, void* param1, void* param2, float& result);  // the condition

// src: string in the executable (console command table: IsSceneActionComplete)
bool Cmd_IsSceneActionComplete_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t actionIndex = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene,
            &actionIndex)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(thisObj);
        return FUN_1404d32e0(params, (void*)(uintptr_t)(scene ? scene->m_formID : 0), (void*)(uintptr_t)actionIndex, result);
    }
    return false;
}
}   // namespace f4m_14050aa00

// @f4 0x14050aac0
namespace f4m_14050aac0 {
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

// The GetMovementSpeed condition: the subject's movement speed.
bool FUN_1404d33c0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetMovementSpeed", opcode 0x126f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Checks the (empty) argument list, then evaluates the condition on the calling reference.
bool FUN_14050aac0(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d33c0(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050aac0

// @f4 0x14050ab40
namespace f4m_14050ab40 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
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

// The GetRefTypeDeadCount condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d3480(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetRefTypeDeadCount", opcode 0x124f; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location, RefType) and evaluates GetRefTypeDeadCount on the calling reference with them.
bool Cmd_GetRefTypeDeadCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    TESForm* second = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d3480(params, first, second, result);
    }
    return false;
}
}   // namespace f4m_14050ab40

// @f4 0x14050abf0
namespace f4m_14050abf0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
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

// The GetRefTypeAliveCount condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d3510(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetRefTypeAliveCount", opcode 0x1250; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location, RefType) and evaluates GetRefTypeAliveCount on the calling reference with them.
bool Cmd_GetRefTypeAliveCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    TESForm* second = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d3510(params, first, second, result);
    }
    return false;
}
}   // namespace f4m_14050abf0

// @f4 0x14050aca0
namespace f4m_14050aca0 {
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

// The GetInContainer condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d35a0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInContainer" (reference function), opcode 0x1270; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates GetInContainer on the calling reference with them.
bool Cmd_GetInContainer_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d35a0(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050aca0

// @f4 0x14050ad40
namespace f4m_14050ad40 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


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

// The IsLocationLoaded condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d3650(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLocationLoaded", opcode 0x1271; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates IsLocationLoaded on the calling reference with them.
bool Cmd_IsLocationLoaded_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d3650(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050ad40

// @f4 0x14050ade0
namespace f4m_14050ade0 {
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

// The IsLocationAliasLoaded condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d36c0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLocationAliasLoaded", opcode 0x1272; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates IsLocationAliasLoaded on the calling reference with them.
bool Cmd_IsLocationAliasLoaded_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d36c0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050ade0

// @f4 0x14050ae80
namespace f4m_14050ae80 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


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

// The GetLocationCleared condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d3750(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationCleared", opcode 0x10fa; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates GetLocationCleared on the calling reference with them.
bool Cmd_GetLocationCleared_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d3750(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050ae80

// @f4 0x14050af20
namespace f4m_14050af20 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class BGSLocation {
public:
    void FUN_14037f130(bool cleared);  // marks the location cleared or not
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetLocationCleared", opcode 0x10fb; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Marks the location cleared (nonzero) or not cleared (zero).
bool Cmd_SetLocationCleared_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* location = NULL;
    int32_t cleared = 0;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &location, &cleared)) {
        if (location) {
            location->FUN_14037f130(cleared != 0);
        }
        return true;
    }
    return false;
}
}   // namespace f4m_14050af20

// @f4 0x14050afa0
namespace f4m_14050afa0 {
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

// The GetLocationAliasCleared condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d37c0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetLocationAliasCleared", opcode 0x1256; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetLocationAliasCleared on the calling reference with them.
bool Cmd_GetLocationAliasCleared_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d37c0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
    }
    return false;
}
}   // namespace f4m_14050afa0
