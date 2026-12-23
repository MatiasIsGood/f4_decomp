// src/f4staging/f4blk_140500000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <stdint.h>

// @f4 0x140505050
namespace f4m_140505050 {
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

void FUN_140da4780(Actor* actor, TESFaction* faction);  // removes the actor from the faction

// src: STRING "RemoveFromFaction" (short name "Removefac", reference function), opcode 0x117f; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Applies to the calling reference only when it is an actor.
bool Cmd_RemoveFromFaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* actor = NULL;
    TESFaction* faction = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction)) {
        return false;
    }
    if (refObject && refObject->cFormType == 0x41) {
        actor = static_cast<Actor*>(refObject);
    }
    if (faction && actor) {
        FUN_140da4780(actor, faction);
    }
    return true;
}
}   // namespace f4m_140505050

// @f4 0x1405050e0
namespace f4m_1405050e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: BSTimer (the game clock)
class BSTimer {
public:
    void FUN_141b139a0(float multiplier, bool immediate);  // sets the global time multiplier
};

extern BSTimer DAT_145b5b6c0;           // the game timer
extern float DAT_145b5b6d0;             // the seconds the last frame took
void FUN_141d6ea00(float frameTime, int32_t arg2, bool arg3);  // passes the frame time on to Havok

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: SetGlobalTimeMultiplier)
bool Cmd_SetGlobalTimeMultiplier_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float multiplier = 1.0f;
    float blendTime = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &multiplier,
            &blendTime))
        return false;
    DAT_145b5b6c0.FUN_141b139a0(multiplier, true);
    FUN_141d6ea00(DAT_145b5b6d0, 0, false);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Global Time Multiplier >> '%0.2f'", multiplier);
    return true;
}
}   // namespace f4m_1405050e0

// @f4 0x1405051c0
namespace f4m_1405051c0 {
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

// The GetHitLocation condition, evaluated into result.
bool FUN_1404cfde0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetHitLocation" (help "What BGSBodyPartDefs::LIMB_ENUM was hit. -1 = none, 0 = torso, ..."), opcode
// 0x1186; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetHitLocation on the calling reference and, when console echo is on, prints the result.
bool Cmd_GetHitLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404cfde0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("GetHitLocation >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405051c0

// @f4 0x140505240
namespace f4m_140505240 {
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

// The IsPC1stPerson condition, evaluated into result.
bool FUN_1404cfe50(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPC1stPerson" (short name "pc1st", help "Is the player playing in 1st person mode?"), opcode 0x1187;
// this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPC1stPerson on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsPC1stPerson_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404cfe50(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsPC1stPerson >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_140505240

// @f4 0x1405052c0
namespace f4m_1405052c0 {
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

// The IsCameraUnderWater condition, evaluated into result.
bool FUN_1404cfed0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsCameraUnderWater" (help "Is the camera under the water?"), opcode 0x12ef; this is the command's
// execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsCameraUnderWater on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsCameraUnderWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404cfed0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsCameraUnderWater >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1405052c0

// @f4 0x140505340
namespace f4m_140505340 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast; only the form type is used here)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad08[0x1a - 0x08];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140d8c870(bool enable, bool a2);    // turns the actor's AI processing on or off
    const char* FUN_14040bc60();        // the display name
    bool GetAIProcessing() const { return (m_actorFlags2D0 >> 1) & 1; }

    uint8_t pad20[0x2d0 - 0x20];
    uint32_t m_actorFlags2D0;           // 2d0 (bit 1: AI processing on)
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetActorsAI)
bool Cmd_SetActorsAI_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj->AsActor()) {
        uint32_t enable;
        if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &enable))
            return false;
        Actor* actor = dynamic_cast<Actor*>(thisObj);
        if (actor) {
            if (enable == 0)
                actor->FUN_140d8c870(false, false);
            else
                actor->FUN_140d8c870(true, false);
            if (DAT_146a8c830) {
                ConsoleLog* log = DAT_1458e0ae0;
                log->FUN_141262e90("%s processing is  %s", actor->FUN_14040bc60(), actor->GetAIProcessing() ? "On" : "Off");
            }
        }
    }
    return true;
}
}   // namespace f4m_140505340

// @f4 0x140505460
namespace f4m_140505460 {
class ExtraDataList;
extern bool RemoveOwnershipExtraData(ExtraDataList *data);
// src: reasoned — clears an optional reference's ownership and marks extra data
// changed.
bool ClearOptionalReferenceOwnership(void *context, void *argument,
                                     void *reference) {
  (void)context;
  (void)argument;
  if (reference) {
    ExtraDataList *data = *reinterpret_cast<ExtraDataList **>(
        static_cast<uint8_t *>(reference) + 0x100);
    RemoveOwnershipExtraData(data);
    typedef void (*AddChange)(void *, uint32_t);
    AddChange *methods = *static_cast<AddChange **>(reference);
    methods[13](reference, 0x40);
  }
  return true;
}
}   // namespace f4m_140505460

// @f4 0x1405054a0
namespace f4m_1405054a0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR (only the form type and the position are used here)
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
    uint8_t pad1b[0xd0 - 0x1b];
    NiPoint3 m_position;                // d0
};

// stand-in: AIProcess
class AIProcess {
public:
    void FUN_140e73f40(Actor* actor, const NiPoint3& from, float force);   // knocks the actor away from a point
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    int32_t FUN_140db8920();            // non-zero while the actor can't be knocked over

    uint8_t pad0dc[0x300 - 0xdc];
    AIProcess* m_currentProcess;        // 300
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: PushActorAway)
bool Cmd_PushActorAway_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* ref = 0;
    int32_t force = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &ref, &force))
        return false;
    Actor* actor = ref ? ref->AsActor() : 0;
    if (actor) {
        AIProcess* process = actor->m_currentProcess;
        if (process && !actor->FUN_140db8920())
            process->FUN_140e73f40(actor, thisObj->m_position, (float)force);
    }
    return true;
}
}   // namespace f4m_1405054a0

// @f4 0x140505570
namespace f4m_140505570 {
struct CallFrame140505570 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140505570* control, const void* input);
uintptr_t FUN_1404cff00(CallFrame140505570* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140505570(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140505570 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cff00(&control, 0, 0, extra);
}
}   // namespace f4m_140505570

// @f4 0x1405055b0
namespace f4m_1405055b0 {
struct RequestBlock
{
    void*    source;
    uint64_t state08;
    uint64_t state10;
    uint64_t state18;
    uint64_t state20;
    uint64_t state28;
    uint64_t state30;
    uint64_t state38;
    uint64_t state40;
    uint64_t state48;
    uint64_t state50;
    uint64_t state58;
    uint32_t state60;
    bool     state64;

    RequestBlock* FUN_14072a7d0(void* source);
    bool FUN_1404cffa0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1405055b0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cffa0(found, 0, context);
}
}   // namespace f4m_1405055b0

// @f4 0x140505650
namespace f4m_140505650 {
struct CallFrame140505650 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140505650* control, const void* input);
uintptr_t FUN_1404cfff0(CallFrame140505650* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140505650(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140505650 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cfff0(&control, 0, 0, extra);
}
}   // namespace f4m_140505650

// @f4 0x140505690
namespace f4m_140505690 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class NiAVObject;
class TESImageSpaceModifier;

// stand-in: TESObjectREFR
class TESObjectREFR {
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
    virtual void vf140(); virtual void vf148(); virtual void vf150(); virtual void vf158();
    virtual void vf160(); virtual void vf168(); virtual void vf170(); virtual void vf178();
    virtual void vf180(); virtual void vf188(); virtual void vf190(); virtual void vf198();
    virtual void vf1A0(); virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8();
    virtual void vf1C0(); virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8();
    virtual void vf1E0(); virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8();
    virtual void vf200(); virtual void vf208(); virtual void vf210(); virtual void vf218();
    virtual void vf220(); virtual void vf228(); virtual void vf230(); virtual void vf238();
    virtual void vf240(); virtual void vf248(); virtual void vf250(); virtual void vf258();
    virtual void vf260(); virtual void vf268(); virtual void vf270(); virtual void vf278();
    virtual void vf280(); virtual void vf288(); virtual void vf290(); virtual void vf298();
    virtual void vf2A0(); virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8();
    virtual void vf2C0(); virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8();
    virtual void vf2E0(); virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8();
    virtual void vf300(); virtual void vf308(); virtual void vf310(); virtual void vf318();
    virtual void vf320(); virtual void vf328(); virtual void vf330(); virtual void vf338();
    virtual void vf340(); virtual void vf348(); virtual void vf350(); virtual void vf358();
    virtual void vf360(); virtual void vf368(); virtual void vf370(); virtual void vf378();
    virtual void vf380(); virtual void vf388(); virtual void vf390(); virtual void vf398();
    virtual void vf3A0(); virtual void vf3A8(); virtual void vf3B0(); virtual void vf3B8();
    virtual void vf3C0(); virtual void vf3C8(); virtual void vf3D0(); virtual void vf3D8();
    virtual void vf3E0(); virtual void vf3E8(); virtual void vf3F0(); virtual void vf3F8();
    virtual void vf400(); virtual void vf408(); virtual void vf410(); virtual void vf418();
    virtual void vf420(); virtual void vf428(); virtual void vf430(); virtual void vf438();
    virtual void vf440(); virtual void vf448(); virtual void vf450();
    virtual NiAVObject* vf458(bool firstPerson);    // the 3D of the reference
};

void* FUN_140396840(TESImageSpaceModifier* modifier, float strength, NiAVObject* target);  // applies the modifier

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ApplyImageSpaceModifier)
bool Cmd_ApplyImageSpaceModifier_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float strength = 1.0f;
    TESImageSpaceModifier* modifier = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &modifier,
            &strength))
        return false;
    NiAVObject* target = 0;
    if (thisObj)
        target = thisObj->vf458(false);
    FUN_140396840(modifier, strength, target);
    return true;
}
}   // namespace f4m_140505690

// @f4 0x140505740
namespace f4m_140505740 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESImageSpaceModifier;

void FUN_140396c50(TESImageSpaceModifier* modifier);  // removes the modifier from the active list

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "RemoveImageSpaceModifier" (short name "rimod", help "Removes an imagespace modifier from the active list"), opcode 0x1191; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Removes the given image-space modifier from the active list. The optional time argument (default 1 second)
// is read but not used.
bool Cmd_RemoveImageSpaceModifier_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESImageSpaceModifier* modifier = NULL;
    float seconds = 1.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &modifier, &seconds)) {
        return false;
    }
    FUN_140396c50(modifier);
    return true;
}
}   // namespace f4m_140505740

// @f4 0x1405057c0
namespace f4m_1405057c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESImageSpaceModifier;

void FUN_140396f60(TESImageSpaceModifier* modifier, float seconds);  // adds the modifier as a crossfade

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ApplyImageSpaceModifierCrossFade" (short name "imodcf", help "Adds a crossfade imagespace modifier to
// the active list"), opcode 0x129e; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Adds the given image-space modifier as a crossfade over the given time (default 1 second).
bool Cmd_ApplyImageSpaceModifierCrossFade_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESImageSpaceModifier* modifier = NULL;
    float seconds = 1.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &modifier, &seconds)) {
        return false;
    }
    FUN_140396f60(modifier, seconds);
    return true;
}
}   // namespace f4m_1405057c0

// @f4 0x140505840
namespace f4m_140505840 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void FUN_1403971f0(float seconds);  // fades out the active crossfade image-space modifier

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "RemoveImageSpaceModifierCrossFade" (short name "rimodcf", help "Remove a crossfade imagespace modifier from the active list"), opcode 0x129f; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Removes the active crossfade image-space modifier over the given time (default 1 second).
bool Cmd_RemoveImageSpaceModifierCrossFade_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float seconds = 1.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &seconds)) {
        return false;
    }
    FUN_1403971f0(seconds);
    return true;
}
}   // namespace f4m_140505840

// @f4 0x1405058b0
namespace f4m_1405058b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESImageSpace;

class TESObjectCELL {
public:
    void FUN_1403b32d0(int32_t unk1, bool unk2);    // resets the interior cell
    void FUN_1403b5270(TESImageSpace* imageSpace);  // sets the cell's image space
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetCellImageSpace", opcode 0x1195; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Gives the cell the given image space.
bool Cmd_SetCellImageSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESImageSpace* imageSpace = NULL;
    TESObjectCELL* cell = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &cell, &imageSpace)) {
        return false;
    }
    if (cell) {
        cell->FUN_1403b5270(imageSpace);
    }
    return true;
}
}   // namespace f4m_1405058b0

// @f4 0x140505930
namespace f4m_140505930 {
struct Localm18;

struct Localm18
{
	unsigned __int64 u0;
};

extern unsigned __int64 DAT_1467220e8;
unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_1427daa80(unsigned __int64, unsigned __int64);

unsigned char FUN_140505930(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm18);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	unsigned __int64 v0 = kLocalm18.u0;
	unsigned __int64 v1 = DAT_1467220e8;
	if (v0)
	{
	FUN_1427daa80(v1, v0 + 0x20);
	return 1;
	}
	FUN_1427daa80(v1, v0);
	return 1;
}
}   // namespace f4m_140505930

// @f4 0x1405059c0
namespace f4m_1405059c0 {
// Always true (a trivial override).
bool FUN_1405059c0()
{
    return true;
}
}   // namespace f4m_1405059c0

// @f4 0x1405059d0
namespace f4m_1405059d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowLockpickMenu" (short name "slpm"), opcode 0x11d2; this is the command's execute function.
// Reads its optional lock level argument (default 3); this build does not open the menu.
bool FUN_1405059d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    int32_t lockLevel = 3;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &lockLevel);
    return true;
}
}   // namespace f4m_1405059d0

// @f4 0x140505a30
namespace f4m_140505a30 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ShowLockpickMenuDebug" (short name "slpmd"), opcode 0x1213; this is the command's execute function,
// named the way the modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional lock level argument (default 3); this build does not open the menu.
bool Cmd_ShowLockpickMenuDebug_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t lockLevel = 3;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &lockLevel);
    return true;
}
}   // namespace f4m_140505a30

// @f4 0x140505a90
namespace f4m_140505a90 {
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

// The IsKiller condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0090(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsKiller" (reference function), opcode 0x1198; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates IsKiller on the calling reference with them.
bool Cmd_IsKiller_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    Actor* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0090(params, first, NULL, result);
}
}   // namespace f4m_140505a90

// @f4 0x140505b30
namespace f4m_140505b30 {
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

// The IsKillerObject condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0150(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsKillerObject" (reference function), opcode 0x1199; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Form List) and evaluates IsKillerObject on the calling reference with them.
bool Cmd_IsKillerObject_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0150(params, first, NULL, result);
}
}   // namespace f4m_140505b30

// @f4 0x140505bd0
namespace f4m_140505bd0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESFaction;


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

// The GetFactionCombatReaction condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d0220(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetFactionCombatReaction", opcode 0x119a; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Faction, Faction) and evaluates GetFactionCombatReaction on the calling reference with them.
bool Cmd_GetFactionCombatReaction_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* first = NULL;
    TESFaction* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d0220(params, first, second, result);
}
}   // namespace f4m_140505bd0

// @f4 0x140505c70
namespace f4m_140505c70 {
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

// The IsMoving condition, evaluated into result.
bool FUN_1404d0260(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsMoving" (help "Is the actor moving?"), opcode 0x1019; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsMoving on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsMoving_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                          TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                          uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404d0260(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsMoving >> %0.0f", result);
    }
    return true;
}
}   // namespace f4m_140505c70

// @f4 0x140505cf0
namespace f4m_140505cf0 {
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

// The IsTurning condition, evaluated into result.
bool FUN_1404d03d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsTurning" (help "Is the actor turning?"), opcode 0x101a; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsTurning on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsTurning_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404d03d0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsTurning >> %0.0f", result);
    }
    return true;
}
}   // namespace f4m_140505cf0

// @f4 0x140505d70
namespace f4m_140505d70 {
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
class TESForm;

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// The actor class's virtual functions up to slot 256 (vtable offset 0x800); the earlier slots are not used here.
class ActorVirtuals256 {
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
    virtual void Unk214();
    virtual void Unk215();
    virtual void Unk216();
    virtual void Unk217();
    virtual void Unk218();
    virtual void Unk219();
    virtual void Unk220();
    virtual void Unk221();
    virtual void Unk222();
    virtual void Unk223();
    virtual void Unk224();
    virtual void Unk225();
    virtual void Unk226();
    virtual void Unk227();
    virtual void Unk228();
    virtual void Unk229();
    virtual void Unk230();
    virtual void Unk231();
    virtual void Unk232();
    virtual void Unk233();
    virtual void Unk234();
    virtual void Unk235();
    virtual void Unk236();
    virtual void Unk237();
    virtual void Unk238();
    virtual void Unk239();
    virtual void Unk240();
    virtual void Unk241();
    virtual void Unk242();
    virtual void Unk243();
    virtual void Unk244();
    virtual void Unk245();
    virtual void Unk246();
    virtual void Unk247();
    virtual void Unk248();
    virtual void Unk249();
    virtual void Unk250();
    virtual void Unk251();
    virtual void Unk252();
    virtual void Unk253();
    virtual void Unk254();
    virtual void Unk255();
    virtual void Unk256();  // called before the actor uses a weapon
};

// Makes an actor use a weapon on a target.
void FUN_140d80050(Actor* actor, TESForm* weapon, TESObjectREFR* target, TESForm* ammo, int32_t count, void* unk,
                   bool flag1, bool flag2, bool flag3, bool flag4);

// src: STRING "UseWeapon" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Makes the calling actor use a weapon on a target with the parsed options.
bool Cmd_UseWeapon_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t flag1 = 1;
    TESForm* weapon = NULL;
    TESObjectREFR* target = NULL;
    TESForm* ammo = NULL;
    int32_t count = 0;
    int32_t flag2 = 1;
    int32_t flag3 = 0;
    int32_t flag4 = 0;
    void* unk = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &weapon,
                       &target, &ammo, &count, &flag1, &flag2, &flag3, &flag4, &unk)) {
        return false;
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor) {
            reinterpret_cast<ActorVirtuals256*>(actor)->Unk256();
            FUN_140d80050(actor, weapon, target, ammo, count, unk, flag1 != 0, flag2 != 0, flag3 != 0, flag4 != 0);
        }
    }
    return true;
}
}   // namespace f4m_140505d70

// @f4 0x140505ec0
namespace f4m_140505ec0 {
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

// The IsOverEncumbered condition, evaluated into result.
bool FUN_1404d8ea0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsOverEncumbered" (help "Is the actor overencumbered?"), opcode 0x1301; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsOverEncumbered on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsOverEncumbered_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404d8ea0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsOverEncumbered >> %0.0f", result);
    }
    return true;
}
}   // namespace f4m_140505ec0

// @f4 0x140505f40
namespace f4m_140505f40 {
// The 8-byte handle filled by the first call.  src: reasoned name
struct Handle {
    void* pointer;   // +0x00
};

// The larger result block.  src: reasoned name
struct ResultBlock {
    char bytes[0x70];
};

bool FUN_1404e37d0(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, Handle* handle);
void FUN_14072a7d0(ResultBlock* result, void* source);
bool FUN_1404d9720(ResultBlock* result, void* pointer, uint32_t flags, void* extra);

// Runs the authenticated request and hands the result to the sink.  src: reasoned name
bool FUN_140505f40(void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, void* a7, void* a8)
{
    Handle handle;
    handle.pointer = NULL;

    if (FUN_1404e37d0(a1, a2, a8, a3, a4, a5, a6, &handle)) {
        ResultBlock result;
        FUN_14072a7d0(&result, a3);
        return FUN_1404d9720(&result, handle.pointer, 0, a7);
    }

    return true;
}
}   // namespace f4m_140505f40

// @f4 0x140505fe0
namespace f4m_140505fe0 {
class Arg2;

class Arg2
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual unsigned __int64 V125();
};

void FUN_140c6cc90(unsigned __int64);

unsigned char FUN_140505fe0(void*, void*, Arg2* apArg2)
{
	unsigned __int64 r0 = apArg2->V125();
	unsigned __int64 v0 = r0;
	if (v0)
	{
	FUN_140c6cc90(v0);
	}
	return 1;
}
}   // namespace f4m_140505fe0
