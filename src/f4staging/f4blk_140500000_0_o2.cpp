// src/f4staging/f4blk_140500000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x140500010
namespace f4m_140500010 {
// src: reasoned
struct TargetRef {
    uint64_t unk[14];
};

// src: reasoned
extern uint64_t DAT_1458e0ae0;

// src: reasoned
extern __declspec(thread) uint8_t DAT_146a8c830;

// src: reasoned
extern "C" bool FUN_1404e37d0(const void* paramInfo,
                               const void* scriptData,
                               void* opcodeOffsetPtr,
                               void* thisObj,
                               void* containingObj,
                               void* scriptObj,
                               void* locals,
                               void** refOut);
extern "C" void FUN_14072a7d0(TargetRef* target, void* thisObj);
extern "C" void FUN_1404cdf70(TargetRef* target, void* refObj, uint32_t unusedFlag, float* result);
extern "C" void FUN_141262e90(uint64_t logChannel, const char* fmt, ...);

// src: reasoned
bool FUN_140500010(const void* paramInfo,
                   const void* scriptData,
                   void* thisObj,
                   void* containingObj,
                   void* scriptObj,
                   void* locals,
                   float* result,
                   void* opcodeOffsetPtr) {
    void* refOut = 0;
    if (!FUN_1404e37d0(paramInfo,
                       scriptData,
                       opcodeOffsetPtr,
                       thisObj,
                       containingObj,
                       scriptObj,
                       locals,
                       &refOut)) {
        return false;
    }

    TargetRef target;
    FUN_14072a7d0(&target, thisObj);
    FUN_1404cdf70(&target, refOut, 0, result);

    if (DAT_146a8c830) {
        FUN_141262e90(DAT_1458e0ae0, "Target Height >> %0.2f", *result);
    }
    return true;
}
}   // namespace f4m_140500010

// @f4 0x1405000f0
namespace f4m_1405000f0 {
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

// The GetDefaultOpen condition, evaluated into result.
bool FUN_1404cdb70(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetDefaultOpen" (help "Returns 1 if this object is open by default."), opcode 0x10d7; this is the
// command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetDefaultOpen on the calling reference; when it succeeds and console echo is on, prints the result.
bool Cmd_GetDefaultOpen_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    if (!FUN_1404cdb70(params, NULL, NULL, result)) {
        return false;
    }
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("GetDefaultOpen >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405000f0

// @f4 0x140500180
namespace f4m_140500180 {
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

class ExtraDataList;

extern void* DAT_145a73360;  // the save/load change tracker

// The base form class's virtual functions up to slot 14 (vtable offset 0x70); the earlier slots are not used here.
class TESFormVirtuals14 {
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
    virtual void RemoveChange(uint32_t changeFlags);  // 13
    virtual void AddChange(uint32_t changeFlags);     // 14
};

bool FUN_1403f9170(TESObjectREFR* ref, uint32_t flag);     // whether a reference flag is set
void FUN_1403f91b0(TESObjectREFR* ref, uint32_t flag);     // sets a reference flag
void FUN_1403f9230(TESObjectREFR* ref, uint32_t flag);     // clears a reference flag
void FUN_140095c80(ExtraDataList* extraList);              // updates the extra data after the change
void FUN_140094c70(ExtraDataList* extraList);              // and refreshes it
bool FUN_140cdcf40(void* tracker, TESObjectREFR* ref, uint32_t changeFlags);  // whether the change differs from the saved state
void FUN_140143720(TESObjectREFR* ref, bool open, bool unk);                 // opens or closes the reference

// src: STRING "SetDefaultOpen" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sets whether the calling reference is open by default (reference flag 8), records the change for the save game when
// it changed, and opens or closes the reference to match.
bool Cmd_SetDefaultOpen_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t open = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &open)) {
        return false;
    }
    if (refObject) {
        const bool wasOpen = FUN_1403f9170(refObject, 8);
        if (open) {
            FUN_1403f91b0(refObject, 8);
        } else {
            FUN_1403f9230(refObject, 8);
        }
        const bool isOpen = FUN_1403f9170(refObject, 8);
        FUN_140095c80(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100));
        FUN_140094c70(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100));
        if (wasOpen != isOpen) {
            if (FUN_140cdcf40(DAT_145a73360, refObject, 0x400000)) {
                reinterpret_cast<TESFormVirtuals14*>(refObject)->AddChange(0x400000);
            } else {
                reinterpret_cast<TESFormVirtuals14*>(refObject)->RemoveChange(0x400000);
            }
        }
        FUN_140143720(refObject, isOpen, true);
    }
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("SetDefaultOpen >> %i", open);
    }
    return true;
}
}   // namespace f4m_140500180

// @f4 0x1405002d0
namespace f4m_1405002d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class ExtraDataList;
class TESForm;

// stand-in: TESObjectREFR (only the extra data is used here)
class TESObjectREFR {
public:
    int32_t FUN_1401439b0();            // the open state (1-2 opening or open, 3-4 closing or closed)
    void FUN_14040c750(TESObjectREFR* actionRef, TESForm* item, int32_t count, bool defaultProcessingOnly,
        bool fromScript, bool looping);  // activates the reference
    bool FUN_1403edd20(const char* eventName);  // sends an animation graph event

    void* m_vtable;                     // 00
    uint8_t pad08[0x100 - 0x08];
    ExtraDataList* m_extraList;         // 100
};

bool RemoveSavedAnimationExtraData(ExtraDataList* list);

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetOpenState)
bool Cmd_SetOpenState_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t open = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &open))
        return false;
    if (thisObj) {
        const char* eventName;
        if (open) {
            if (thisObj->FUN_1401439b0() > 2)
                thisObj->FUN_14040c750(0, 0, 1, false, false, false);
            eventName = "Open";
        } else {
            if (thisObj->FUN_1401439b0() < 3)
                thisObj->FUN_14040c750(0, 0, 1, false, false, false);
            eventName = "Close";
        }
        thisObj->FUN_1403edd20(eventName);
        RemoveSavedAnimationExtraData(thisObj->m_extraList);
    }
    return true;
}
}   // namespace f4m_1405002d0

// @f4 0x1405003d0
namespace f4m_1405003d0 {
// Always true (a trivial override).
bool FUN_1405003d0()
{
    return true;
}
}   // namespace f4m_1405003d0

// @f4 0x1405003e0
namespace f4m_1405003e0 {
struct ScriptParameter;
struct TESForm;
struct TESObjectREFR;
struct PlayerCharacter;
struct Script;
struct ScriptLocals;

extern PlayerCharacter* DAT_145aa4388;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
                  TESObjectREFR* subject, TESObjectREFR* containingReference, Script* script,
                  ScriptLocals* locals, ...);
void FUN_140b42c40(TESObjectREFR* subject, uint32_t mode, TESObjectREFR* firstReference,
                  TESObjectREFR* secondReference, TESForm* appearancePreset);

bool FUN_1405003e0(const ScriptParameter* parameters, const uint8_t* bytecode, TESObjectREFR* subject,
                   TESObjectREFR* containingReference, Script* script, ScriptLocals* locals,
                   float*, uint32_t* offset)
{
    TESObjectREFR* appearanceSubject = nullptr;
    uint32_t mode = 0;
    TESForm* appearancePreset = nullptr;

    if (DAT_145aa4388 && FUN_1404e37d0(parameters, bytecode, offset, subject, containingReference,
                                       script, locals, &appearanceSubject, &mode, &appearancePreset))
    {
        FUN_140b42c40(appearanceSubject, mode, nullptr, nullptr, appearancePreset);
        return true;
    }
    return false;
}
}   // namespace f4m_1405003e0

// @f4 0x140500480
namespace f4m_140500480 {
// Always true (a trivial override).
bool FUN_140500480()
{
    return true;
}
}   // namespace f4m_140500480

// @f4 0x140500490
namespace f4m_140500490 {
struct ParameterInfo;
class Script;
struct ScriptEventList;
class TESBoundObject
{
public:
    virtual ~TESBoundObject();
};
class BGSTalkingActivator : public TESBoundObject {};
struct ObjectReference
{
    uint8_t formHeader[0x1a];
    uint8_t formType;
    uint8_t referenceState[0xc5];
    TESBoundObject* baseObject;
};
struct Actor;

extern ObjectReference* DAT_145aa4388;
bool FUN_1404e37d0(const ParameterInfo*, const void*, uint32_t*, ObjectReference*, ObjectReference*, Script*, ScriptEventList*, uint32_t*);
Actor* FUN_140306380(BGSTalkingActivator* activator);
void FUN_140af9e70(Actor* actor);

bool FUN_140500490(const ParameterInfo* parameters, const void* scriptData,
                   ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptEventList* eventList, double*,
                   uint32_t* opcodeOffset)
{
    uint32_t argument = 0;
    FUN_1404e37d0(parameters, scriptData, opcodeOffset, subject, container, script, eventList, &argument);
    if (subject && subject != DAT_145aa4388)
    {
        Actor* actor = subject->formType == 0x41 ? reinterpret_cast<Actor*>(subject) : 0;
        if (!actor)
        {
            BGSTalkingActivator* activator = dynamic_cast<BGSTalkingActivator*>(subject->baseObject);
            if (activator)
                actor = FUN_140306380(activator);
        }
        if (actor)
            FUN_140af9e70(actor);
    }
    return true;
}
}   // namespace f4m_140500490

// @f4 0x140500540
namespace f4m_140500540 {
// Always true (a trivial override).
bool FUN_140500540()
{
    return true;
}
}   // namespace f4m_140500540

// @f4 0x140500550
namespace f4m_140500550 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
// opens a generic Scaleform menu
void FUN_140b33810(const char* movieName, const char* string1, const char* string2, int32_t int1, int32_t int2,
    TESObjectREFR* ref, void* callback, bool a8, bool a9);

// src: string in the executable (console command table: ShowGenericMenu)
bool Cmd_ShowGenericMenu_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    char movieName[260];                // the .swf name without ".swf"
    char string1[260];
    char string2[260];
    int32_t int1;
    int32_t int2;
    string1[0] = 0;
    string2[0] = 0;
    int1 = 0;
    int2 = 0;
    bool parsed = false;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, movieName,
            string1, string2, &int1, &int2)) {
        parsed = true;
        FUN_140b33810(movieName, string1, string2, int1, int2, thisObj, 0, false, false);
    } else if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Failed to extract the parameters.");
    }
    return parsed;
}
}   // namespace f4m_140500550

// @f4 0x140500680
namespace f4m_140500680 {
// Callees bound by address in the shared symbol map.
void* FUN_14072a7d0(void* object, void* value);
bool FUN_1404cdfb0(void* object, int first, int second, int* result);

// Stand-in for the local aggregate built by the first call.  src: layout inferred from the callee's field stores
struct LocalRecord {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

bool FUN_140500680(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int* a7)
{
    LocalRecord record;
    FUN_14072a7d0(&record, a3);
    return FUN_1404cdfb0(&record, 0, 0, a7);
}
}   // namespace f4m_140500680

// @f4 0x1405006c0
namespace f4m_1405006c0 {
struct CallFrame1405006c0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405006c0* control, const void* input);
uintptr_t FUN_1404cdfc0(CallFrame1405006c0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405006c0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405006c0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cdfc0(&control, 0, 0, extra);
}
}   // namespace f4m_1405006c0

// @f4 0x140500700
namespace f4m_140500700 {
struct CallFrame140500700 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140500700* control, const void* input);
uintptr_t FUN_1404c8520(CallFrame140500700* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140500700(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140500700 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404c8520(&control, 0, 0, extra);
}
}   // namespace f4m_140500700

// @f4 0x140500740
namespace f4m_140500740 {
struct CallFrame140500740 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140500740* control, const void* input);
uintptr_t FUN_1404ce320(CallFrame140500740* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140500740(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140500740 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ce320(&control, 0, 0, extra);
}
}   // namespace f4m_140500740

// @f4 0x140500780
namespace f4m_140500780 {
// Always true (a trivial override).
bool FUN_140500780()
{
    return true;
}
}   // namespace f4m_140500780

// @f4 0x140500790
namespace f4m_140500790 {
// Always true (a trivial override).
bool FUN_140500790()
{
    return true;
}
}   // namespace f4m_140500790

// @f4 0x1405007a0
namespace f4m_1405007a0 {
// Always true (a trivial override).
bool FUN_1405007a0()
{
    return true;
}
}   // namespace f4m_1405007a0

// @f4 0x1405007b0
namespace f4m_1405007b0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ScriptLogger;

extern __declspec(thread) bool DAT_146a8c830;
extern ScriptLogger* DAT_1458e0ae0;
bool FUN_1404e37d0(const ScriptParameter* parameters, const char* bytecode,
                   uint32_t* offset, TESObjectREFR* subject, TESObjectREFR* container,
                   Script* script, ScriptLocals* locals, int32_t* ghost);
void FUN_140d74000(Actor* actor, bool ghost);
void FUN_141262e90(ScriptLogger* logger, const char* format, ...);

bool FUN_1405007b0(const ScriptParameter* parameters, const char* bytecode,
                   TESObjectREFR* subject, TESObjectREFR* container, Script* script,
                   ScriptLocals* locals, float*, uint32_t* offset)
{
    int32_t ghost = 0;
    bool parsed = FUN_1404e37d0(parameters, bytecode, offset, subject, container, script, locals, &ghost);
    if (!parsed)
    {
        return parsed;
    }
    Actor* actor = dynamic_cast<Actor*>(subject);
    if (actor)
    {
        FUN_140d74000(actor, ghost > 0);
    }
    if (DAT_146a8c830)
    {
        FUN_141262e90(DAT_1458e0ae0, "SetGhost >> %d", ghost);
    }
    return true;
}
}   // namespace f4m_1405007b0

// @f4 0x140500880
namespace f4m_140500880 {
struct CallFrame140500880 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140500880* control, const void* input);
uintptr_t FUN_1404ce460(CallFrame140500880* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140500880(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140500880 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404ce460(&control, 0, 0, extra);
}
}   // namespace f4m_140500880

// @f4 0x140500bf0
namespace f4m_140500bf0 {
extern "C" void* DAT_1436cc750;
extern "C" void* DAT_1436cb328;
extern "C" void* FUN_142936c62(void* obj, void* type, void* target, void* source, int flags);
extern "C" void FUN_140d8e370(void* self);

extern "C" bool FUN_140500bf0(void* self, void* a2, void* obj)
{
    if (obj != nullptr) {
        void* result = FUN_142936c62(obj, nullptr, &DAT_1436cb328, &DAT_1436cc750, 0);
        if (result != nullptr) {
            FUN_140d8e370(result);
        }
    }
    return true;
}
}   // namespace f4m_140500bf0

// @f4 0x140500c40
namespace f4m_140500c40 {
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
class Actor;
class PlayerCharacter;
class BGSEquipSlot;
class ActorEquipManager;

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

extern PlayerCharacter* DAT_145aa4388;      // the player
extern TESObjectREFR* DAT_1459d6fd0;        // the player's reference as the equip code compares it
extern ActorEquipManager* DAT_1459d75c8;    // the equip manager
extern const char* DAT_14372e570;           // the "unequipped" message word

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The reference class's virtual functions up to slot 114 (vtable offset 0x390); the earlier slots are not used here.
class TESObjectREFRVirtuals114 {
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
    virtual void PrepareItemChange(TESForm* item, void* unk);  // 114
};

// Shared, reference-counted instance data of an object (count at +8); the last release deletes it.
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();

    volatile long refCount;  // 08
};

// An object together with its instance data, holding a reference on the data.
class BGSObjectInstance {
public:
    BGSObjectInstance* FUN_1402f7b50(TESForm* object, TBO_InstanceData* instanceData);  // constructor

    TESForm* object;                  // 00
    TBO_InstanceData* instanceData;   // 08
};

// A heap-allocated text buffer.
struct UnequipItemString {
    char* data;        // 00
    uint32_t sizes;    // 08
};

// Drops one reference on instance data (as an exchange-add), deleting it with the last one.
inline void UnequipItemRelease(TBO_InstanceData* data)
{
    if (data && _InterlockedExchangeAdd(&data->refCount, -1) - 1 == 0) {
        delete data;
    }
}

bool FUN_1403fb100(TESObjectREFR* ref, TESForm* item, uint32_t* count);       // whether the reference holds the item
BGSEquipSlot* FUN_140e11710(Actor* actor, uint32_t slot);                     // the actor's equip slot by index
// Unequips an object instance from an actor.
bool FUN_140e1c0b0(ActorEquipManager* manager, Actor* actor, BGSObjectInstance* instance, uint32_t count,
                   BGSEquipSlot* slot, uint32_t stackID, bool queue, bool preventEquip, bool playSounds, bool applyNow,
                   void* replacedSlot);
const char* FUN_1401599b0(TESForm* item);                                     // the item's display name
void FUN_14006e490(UnequipItemString* text, const char* format, ...);         // formats into the buffer
void FUN_140ae1e90(const char* text, const char* sound, bool unk1, bool unk2);  // shows a HUD message
void FUN_140ea0630(PlayerCharacter* player);                                  // refreshes the player's inventory menus

// src: STRING "%s %s." with the "unequipped" message (this handler's player message); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Unequips an item the calling actor holds (from an equip slot index, 4 by default), optionally preventing it from
// being re-equipped; for the player it shows the "<item> unequipped." message unless told not to.
bool Cmd_UnequipItem_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* item = NULL;
    int32_t prevent = 0;
    uint32_t slotIndex = 4;
    uint32_t silent = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &item,
                       &prevent, &slotIndex, &silent)) {
        return false;
    }
    if (refObject) {
        TESForm* const object = item;
        Actor* actor = AsActor(refObject);
        const bool preventEquip = prevent > 0;
        if (object && actor) {
            uint32_t count = 0;
            if (FUN_1403fb100(refObject, object, &count)) {
                reinterpret_cast<TESObjectREFRVirtuals114*>(refObject)->PrepareItemChange(object, NULL);
                BGSEquipSlot* slot = FUN_140e11710(actor, slotIndex);
                UnequipItemString text;
                BGSObjectInstance instance;
                instance.FUN_1402f7b50(object, NULL);
                FUN_140e1c0b0(DAT_1459d75c8, actor, &instance, 1, slot, 0xFFFFFFFF, true, preventEquip, true, false, NULL);
                UnequipItemRelease(instance.instanceData);
                if (reinterpret_cast<TESObjectREFR*>(actor) == DAT_1459d6fd0 && !silent) {
                    text.data = NULL;
                    text.sizes = 0;
                    FUN_14006e490(&text, "%s %s.", FUN_1401599b0(item), DAT_14372e570);
                    char* message = text.data;
                    FUN_140ae1e90(message ? message : "", NULL, true, true);
                    FUN_140ea0630(DAT_145aa4388);
                    if (message) {
                        if (DAT_1438cce00 != 2) {
                            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                        }
                        DAT_1438cc980.Deallocate(message, false);
                    }
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140500c40

// @f4 0x140500eb0
namespace f4m_140500eb0 {
// src: PDB 1.10.155
// Script::UnEquipItemSlotFunction (TESScriptFunctions.obj)

struct SCRIPT_PARAMETER;
class Script;
struct ScriptLocals;
class TESObjectREFR;

extern "C" bool FUN_1404e37d0(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    unsigned int* auiOffset,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    unsigned int* auiSlot);

bool FUN_140500eb0(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float* afReturnValue,
    unsigned int* auiOffset)
{
    unsigned int islot[4];

    if (!FUN_1404e37d0(
            apParameters,
            apCompiledParams,
            auiOffset,
            apRefObject,
            apContainer,
            apScript,
            apScriptLocals,
            islot))
    {
        return false;
    }

    if (apRefObject != nullptr)
    {
        typedef void (*UnequipArmorFromSlot_t)(TESObjectREFR*, unsigned int, unsigned int);
        void** vtable = *(void***)apRefObject;
        ((UnequipArmorFromSlot_t)vtable[0x74])(apRefObject, islot[0], 0);
    }

    return true;
}
}   // namespace f4m_140500eb0

// @f4 0x140500f30
namespace f4m_140500f30 {
// The interpreter that fills the output slot.  src: reasoned name
extern "C" bool FUN_1404e37d0(void* a1, const void* a2, void* a3, void* a4,
                              unsigned long long a5, unsigned long long a6,
                              unsigned long long a7, void** a8);

// The runtime cast helper.  src: symbol (__RTDynamicCast thunk)
extern "C" void* FUN_142936c62(void* inptr, int vfDelta, void* srcType, void* tgtType, int isReference);

// The casts' type descriptors.  src: RTTI
extern "C" char DAT_1436cc750[];   // ??_R0?AVActor@@@8
extern "C" char DAT_1436cb328[];   // ??_R0?AVTESObjectREFR@@@8
extern "C" char DAT_1436d54e0[];   // ??_R0?AVTESNPC@@@8
extern "C" char DAT_1436cecb8[];   // ??_R0?AVTESBoundObject@@@8

// The object a placed reference points at.  src: reasoned name

void FUN_1405b4f30(void* a1, void* a2);
void FUN_140db67f0(void* a1);

// Evaluates the arguments, then applies the result to the reference's base object.
// src: reasoned name
bool FUN_140500f30(void* a1, const void* a2, TESObjectREFR* a3, unsigned long long a4,
                   unsigned long long a5, unsigned long long a6, unsigned long long a7,
                   void* a8)
{
    void* out = NULL;
    if (!FUN_1404e37d0(a1, a2, a8, a3, a4, a5, a6, &out))
        return false;

    if (a3)
    {
        void* actor = FUN_142936c62(a3, 0, DAT_1436cb328, DAT_1436cc750, 0);
        if (actor)
        {
            if (out)
            {
                void* npc = FUN_142936c62(((TESObjectREFR*)actor)->data.pObjectReference, 0,
                                          DAT_1436cecb8, DAT_1436d54e0, 0);
                if (npc)
                {
                    FUN_1405b4f30(npc, out);
                    FUN_140db67f0(actor);
                }
            }
        }
    }
    return true;
}
}   // namespace f4m_140500f30
