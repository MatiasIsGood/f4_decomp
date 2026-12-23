// src/f4staging/f4blk_140500000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140503000
namespace f4m_140503000 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAllReachable", opcode 0x1159; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetAllReachable_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t allReachable = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &allReachable)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140503000

// @f4 0x140503060
namespace f4m_140503060 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

extern bool DAT_145ac66d0;  // whether every location counts as visible on the map

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetAllVisible", opcode 0x115a; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Marks every location visible (nonzero) or not (zero).
bool Cmd_SetAllVisible_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t visible = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &visible)) {
        return false;
    }
    DAT_145ac66d0 = visible != 0;
    return true;
}
}   // namespace f4m_140503060

// @f4 0x1405030d0
namespace f4m_1405030d0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetNoAvoidance", opcode 0x115b; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its Integer argument; this build does nothing further with it.
bool Cmd_SetNoAvoidance_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t noAvoidance = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &noAvoidance)) {
        return false;
    }
    return true;
}
}   // namespace f4m_1405030d0

// @f4 0x140503130
namespace f4m_140503130 {
struct CallFrame140503130 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140503130* control, const void* input);
uintptr_t FUN_1404cf520(CallFrame140503130* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140503130(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140503130 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cf520(&control, 0, 0, extra);
}
}   // namespace f4m_140503130

// @f4 0x140503170
namespace f4m_140503170 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESActorBaseData (only the level fields are used here)
class TESActorBaseData {
public:
    void FUN_140149870(uint16_t level);         // sets the level (or the level multiplier)
    void FUN_140149890(uint16_t level);         // sets the minimum level
    void FUN_1401498b0(uint16_t level);         // sets the maximum level
    void FUN_140149720(uint32_t flag, bool set, bool a3);  // sets or clears an actor base flag
};

// stand-in: TESNPC (only the actor base data is used here)
class TESNPC {
public:
    uint8_t pad00[0x68];
    TESActorBaseData m_actorData;       // 68
};

// stand-in: what the actor keeps at +0xf8 (refreshed after a level change)
class ActorLevelCache {
public:
    void FUN_1401ac290();               // recomputes it
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void vf068(); virtual void vf070(); virtual void vf078(); virtual void vf080();
    virtual void vf088(); virtual void vf090(); virtual void vf098(); virtual void vf0A0();
    virtual void vf0A8(); virtual void vf0B0(); virtual void vf0B8(); virtual void vf0C0();
    virtual void vf0C8(); virtual void vf0D0(); virtual void vf0D8(); virtual void vf0E0();
    virtual void vf0E8(); virtual void vf0F0(); virtual void vf0F8(); virtual void vf100();
    virtual void vf108(); virtual void vf110(); virtual void vf118(); virtual void vf120();
    virtual void vf128(); virtual void vf130(); virtual void vf138(); virtual void vf140();
    virtual void vf148(); virtual void vf150(); virtual void vf158(); virtual void vf160();
    virtual void vf168(); virtual void vf170(); virtual void vf178(); virtual void vf180();
    virtual void vf188(); virtual void vf190(); virtual void vf198(); virtual void vf1A0();
    virtual void vf1A8(); virtual void vf1B0(); virtual void vf1B8(); virtual void vf1C0();
    virtual void vf1C8(); virtual void vf1D0(); virtual void vf1D8(); virtual void vf1E0();
    virtual void vf1E8(); virtual void vf1F0(); virtual void vf1F8(); virtual void vf200();
    virtual void vf208(); virtual void vf210(); virtual void vf218(); virtual void vf220();
    virtual void vf228(); virtual void vf230(); virtual void vf238(); virtual void vf240();
    virtual void vf248(); virtual void vf250(); virtual void vf258(); virtual void vf260();
    virtual void vf268(); virtual void vf270(); virtual void vf278(); virtual void vf280();
    virtual void vf288(); virtual void vf290(); virtual void vf298(); virtual void vf2A0();
    virtual void vf2A8(); virtual void vf2B0(); virtual void vf2B8(); virtual void vf2C0();
    virtual void vf2C8(); virtual void vf2D0(); virtual void vf2D8(); virtual void vf2E0();
    virtual void vf2E8(); virtual void vf2F0(); virtual void vf2F8(); virtual void vf300();
    virtual void vf308(); virtual void vf310(); virtual void vf318(); virtual void vf320();
    virtual void vf328(); virtual void vf330(); virtual void vf338(); virtual void vf340();
    virtual void vf348(); virtual void vf350(); virtual void vf358(); virtual void vf360();
    virtual void vf368(); virtual void vf370(); virtual void vf378(); virtual void vf380();
    virtual void vf388(); virtual void vf390(); virtual void vf398(); virtual void vf3A0();
    virtual void UpdateLevel();         // 3a8

    void FUN_1403fd150();               // refreshes the reference after a base change
    void FUN_1403fe5f0(bool a1, bool a2);   // refreshes the 3D after a base change

    uint8_t pad08[0xf8 - 0x08];
    ActorLevelCache* m_levelCache;      // f8
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor's base NPC
    void FUN_140db67f0();               // refreshes the actor's values after a level change
};

// stand-in: PlayerCharacter
class PlayerCharacter : public Actor {
public:
    void FUN_140ea1d60(uint32_t level); // sets the player's level
};

extern PlayerCharacter* DAT_145aa4388;  // the player
extern Actor* DAT_1459d6fd0;            // the actor the player controls

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetLevel)
bool Cmd_SetLevel_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t level = 0;
    uint32_t levelToPC = 0;
    int32_t minLevel = -1;
    int32_t maxLevel = -1;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        TESNPC* npc = actor->FUN_140d702a0();
        if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &level,
                &levelToPC, &minLevel, &maxLevel))
            return false;
        if (actor == DAT_1459d6fd0) {
            DAT_145aa4388->FUN_140ea1d60(level);
        } else {
            TESActorBaseData* data = &npc->m_actorData;
            data->FUN_140149870((uint16_t)level);
            if (levelToPC)
                data->FUN_140149720(0x80, true, true);
            if (minLevel != -1) {
                data->FUN_140149890((uint16_t)minLevel);
                data->FUN_140149720(0x80, true, true);
            }
            if (maxLevel != -1) {
                data->FUN_1401498b0((uint16_t)maxLevel);
                data->FUN_140149720(0x80, true, true);
            }
            actor->UpdateLevel();
            if (actor->m_levelCache)
                actor->m_levelCache->FUN_1401ac290();
            actor->FUN_1403fd150();
            actor->FUN_1403fe5f0(true, true);
            actor->FUN_140db67f0();
        }
    }
    return true;
}
}   // namespace f4m_140503170

// @f4 0x140503340
namespace f4m_140503340 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: the actor's AI process (only the fall timer is used here)
struct AIProcess {
    uint8_t pad000[0x328];
    float m_fallTimer;                  // 328
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    AIProcess* FUN_140d73a00();         // the actor's current AI process
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: ResetFallDamageTimer)
bool Cmd_ResetFallDamageTimer_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->FUN_140d73a00()) {
        AIProcess* process = actor->FUN_140d73a00();
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90(" Actor's fall timer is %.02f ", process->m_fallTimer);
    }
    return true;
}
}   // namespace f4m_140503340

// @f4 0x1405033e0
namespace f4m_1405033e0 {
struct CallFrame1405033e0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405033e0* control, const void* input);
uintptr_t FUN_1404cfa60(CallFrame1405033e0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405033e0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405033e0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cfa60(&control, 0, 0, extra);
}
}   // namespace f4m_1405033e0

// @f4 0x140503420
namespace f4m_140503420 {
struct CallFrame140503420 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140503420* control, const void* input);
uintptr_t FUN_1404cfac0(CallFrame140503420* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140503420(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140503420 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cfac0(&control, 0, 0, extra);
}
}   // namespace f4m_140503420

// @f4 0x140503460
namespace f4m_140503460 {
struct CallFrame140503460 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140503460* control, const void* input);
uintptr_t FUN_1404cfb20(CallFrame140503460* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140503460(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140503460 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cfb20(&control, 0, 0, extra);
}
}   // namespace f4m_140503460

// @f4 0x1405034a0
namespace f4m_1405034a0 {
struct CallFrame1405034a0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405034a0* control, const void* input);
uintptr_t FUN_1404cf6f0(CallFrame1405034a0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405034a0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405034a0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cf6f0(&control, 0, 0, extra);
}
}   // namespace f4m_1405034a0

// @f4 0x1405034e0
namespace f4m_1405034e0 {
struct CallFrame1405034e0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405034e0* control, const void* input);
uintptr_t FUN_1404cf7d0(CallFrame1405034e0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405034e0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405034e0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404cf7d0(&control, 0, 0, extra);
}
}   // namespace f4m_1405034e0

// @f4 0x140503520
namespace f4m_140503520 {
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

// The GetNoRumors condition, evaluated into result.
bool FUN_1404cf830(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetNoRumors", opcode 0x1140; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates GetNoRumors on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_GetNoRumors_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404cf830(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("GetNoRumors >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503520

// @f4 0x1405035b0
namespace f4m_1405035b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class ExtraDataList;

// stand-in: the base object of an actor (only the flags word is used here)
struct TESNPC {
    uint8_t pad00[0x70];
    bool GetNoRumors() const { return (m_actorBaseFlags >> 13) & 1; }

    uint32_t m_actorBaseFlags;          // 70 (bit 13: no rumors)
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual void vf40();
    virtual void vf48();
    virtual void vf50();
    virtual void vf58();
    virtual void vf60();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0x100 - 0x08];
    ExtraDataList* m_extraList;         // 100
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    TESNPC* FUN_140d702a0();            // the actor's base object
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool RemoveNoRumorsExtraData(ExtraDataList* list);
void FUN_14008f740(ExtraDataList* list, bool noRumors);

// src: reasoned name (console command block between Cmd_GetNoRumors_Execute and Cmd_TriggerHitShader_Execute)
bool Cmd_SetNoRumors_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t value = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value))
        return false;

    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        bool noRumors = false;
        if (value)
            noRumors = true;
        if (noRumors == actor->FUN_140d702a0()->GetNoRumors())
            RemoveNoRumorsExtraData(actor->m_extraList);
        else
            FUN_14008f740(actor->m_extraList, noRumors);
        actor->AddChange(0x80000000);
    }
    return true;
}
}   // namespace f4m_1405035b0

// @f4 0x140503690
namespace f4m_140503690 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESImageSpaceModifier : public TESForm {
};

TESForm* FUN_140152c90(uint32_t formID);  // looks a form up by its id

// Applies an image-space modifier with a strength.
void FUN_140396840(TESImageSpaceModifier* modifier, float strength, void* unk);

extern bool DAT_1436e95e9;                    // whether the hit shader is enabled
extern TESImageSpaceModifier* DAT_1459d66f0;  // the hit shader modifier, looked up once

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "TriggerHitShader" (short name "ths"), opcode 0x1144; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Plays the hit shader image-space modifier (form 0x162) at the given strength (default 1).
bool Cmd_TriggerHitShader_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    float strength = 1.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &strength)) {
        return false;
    }
    TESImageSpaceModifier* modifier;
    if (!DAT_1436e95e9) {
        modifier = NULL;
    } else {
        modifier = DAT_1459d66f0;
        if (!modifier) {
            modifier = dynamic_cast<TESImageSpaceModifier*>(FUN_140152c90(0x162));
            DAT_1459d66f0 = modifier;
        }
    }
    FUN_140396840(modifier, strength, NULL);
    return true;
}
}   // namespace f4m_140503690

// @f4 0x140503750
namespace f4m_140503750 {
extern "C" void FUN_1403f2800(void* self);
extern "C" bool FUN_140095c80(void* extraDataList);
extern "C" bool FUN_140095e90(void* extraDataList);

struct Cls_140503750 {
    uint8_t unk00[0x100];
    void* extraDataList;
};

extern "C" bool FUN_140503750(void* a, void* b, Cls_140503750* self)
{
    if (self != nullptr) {
        FUN_1403f2800(self);
        FUN_140095c80(self->extraDataList);
        FUN_140095e90(self->extraDataList);
    }
    return true;
}
}   // namespace f4m_140503750

// @f4 0x140503790
namespace f4m_140503790 {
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

// The IsRidingMount condition, evaluated into result.
bool FUN_1404cf880(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsRidingMount", opcode 0x1147; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsRidingMount on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsRidingMount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404cf880(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Is actor riding mount >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503790

// @f4 0x140503820
namespace f4m_140503820 {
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

// The IsBeingRidden condition, evaluated into result.
bool FUN_1404cf8d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsBeingRidden", opcode 0x12ca; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsBeingRidden on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsBeingRidden_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404cf8d0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Is actor being ridden >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503820

// @f4 0x1405038b0
namespace f4m_1405038b0 {
struct CallFrame1405038b0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405038b0* control, const void* input);
uintptr_t FUN_1404d7e40(CallFrame1405038b0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405038b0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405038b0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d7e40(&control, 0, 0, extra);
}
}   // namespace f4m_1405038b0

// @f4 0x1405038f0
namespace f4m_1405038f0 {
// Always true (a trivial override).
bool FUN_1405038f0()
{
    return true;
}
}   // namespace f4m_1405038f0

// @f4 0x140503900
namespace f4m_140503900 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the task queue the main thread runs
class TaskQueueInterface {
public:
    void FUN_140d583f0(uint32_t type, ...);     // queues a task
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetRigidBodyMass)
bool Cmd_SetRigidBodyMass_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float mass;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &mass))
        return false;
    if (!thisObj)
        return false;
    DAT_145ac64f0->FUN_140d583f0(0x1156, thisObj, mass);
    return true;
}
}   // namespace f4m_140503900

// @f4 0x140503990
namespace f4m_140503990 {
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Copies every item of the source reference into the container reference.
void FUN_1403fcb00(TESObjectREFR* source, TESObjectREFR* destination, bool unk1, bool unk2);

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "DuplicateAllItems" (reference function), opcode 0x114b; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Copies every item of the calling reference into the optional container argument.
bool Cmd_DuplicateAllItems_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* destination = NULL;
    int32_t ownershipAdded = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &destination, &ownershipAdded)) {
        return false;
    }
    if (refObject) {
        FUN_1403fcb00(refObject, destination, true, true);
    }
    return true;
}
}   // namespace f4m_140503990

// @f4 0x140503a20
namespace f4m_140503a20 {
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

// The IsInDangerousWater condition, evaluated into result.
bool FUN_1404cf920(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInDangerousWater", opcode 0x114c; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsInDangerousWater on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_IsInDangerousWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404cf920(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Actor is in lava >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503a20

// @f4 0x140503ab0
namespace f4m_140503ab0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "EssentialDeathReload", opcode 0x114d; this is the command's execute function.
// Reads its save name argument; this build does nothing further with it.
bool FUN_140503ab0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    char saveName[512];
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, saveName)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140503ab0

// @f4 0x140503b10
namespace f4m_140503b10 {
// Always true (a trivial override).
bool FUN_140503b10()
{
    return true;
}
}   // namespace f4m_140503b10

// @f4 0x140503b20
namespace f4m_140503b20 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: PlayerCharacter (only the fields used here)
struct PlayerCharacter {
    uint8_t pad000[0xb6c];
    uint32_t m_sleepSeconds;            // b6c
    uint8_t padb70[0xbac - 0xb70];
    int32_t m_amountSoldStolen;         // bac
    uint8_t padbb0[0xdfc - 0xbb0];
    uint8_t m_flagsDFC;                 // dfc (bit 5: show quest items)
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

extern PlayerCharacter* DAT_145aa4388;              // the player

// src: string in the executable (console command table: SetShowQuestItems)
bool Cmd_SetShowQuestItems_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t show = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &show))
        return false;
    if (show > 0)
        DAT_145aa4388->m_flagsDFC |= 0x20;
    else
        DAT_145aa4388->m_flagsDFC &= ~0x20;
    return true;
}
}   // namespace f4m_140503b20

// @f4 0x140503ba0
namespace f4m_140503ba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESBoundObject : public TESForm {
};

class TESNPC : public TESBoundObject {
};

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
class TESClass;

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// A reference's base object (+0xE0).
inline TESBoundObject* BaseObjectOf(void* ref)
{
    return *reinterpret_cast<TESBoundObject**>(static_cast<char*>(ref) + 0xE0);
}

void FUN_1405b4f30(TESNPC* npc, TESClass* npcClass);    // sets the NPC's class
uint16_t FUN_1401497f0(void* actorData);                 // the level in an NPC's actor data (+0x68)
void FUN_140149870(void* actorData, uint16_t level);     // sets that level
void FUN_140db67f0(Actor* actor);                        // refreshes the actor after its base changed

// src: STRING "DuplicateNPCStats" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Copies the class (+0x240) and level of the given reference's NPC onto the calling actor's NPC.
bool Cmd_DuplicateNPCStats_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* source = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &source)) {
        return false;
    }
    if (refObject) {
        Actor* actor = AsActor(refObject);
        if (actor && source) {
            TESNPC* npc = dynamic_cast<TESNPC*>(BaseObjectOf(actor));
            TESNPC* sourceNPC = dynamic_cast<TESNPC*>(BaseObjectOf(source));
            if (npc && sourceNPC) {
                FUN_1405b4f30(npc, *reinterpret_cast<TESClass**>(reinterpret_cast<char*>(sourceNPC) + 0x240));
                FUN_140149870(reinterpret_cast<char*>(npc) + 0x68, FUN_1401497f0(reinterpret_cast<char*>(sourceNPC) + 0x68));
                FUN_140db67f0(actor);
            }
        }
    }
    return true;
}
}   // namespace f4m_140503ba0

// @f4 0x140503cd0
namespace f4m_140503cd0 {
struct StringData_140503cd0 {
    uint8_t unk00[26];
    uint8_t terminator;
};

void FUN_140d7a370(StringData_140503cd0* string);

bool FUN_140503cd0(void* arg0, void* arg1, StringData_140503cd0* string)
{
    if (string != 0) {
        StringData_140503cd0* target = (string->terminator == 'A') ? string : 0;
        if (target != 0) {
            FUN_140d7a370(target);
        }
    }
    return true;
}
}   // namespace f4m_140503cd0

// @f4 0x140503da0
namespace f4m_140503da0 {
typedef void (*StoredCallback1)(uint64_t, uint64_t);
uint64_t FUN_1404e37d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void FUN_140153f80(uint64_t, uint8_t);

uint8_t
FUN_140503da0(uint64_t argument1,uint64_t argument2,int64_t *argument3,uint64_t argument4,
             uint64_t argument5,uint64_t argument6,uint64_t argument7,uint64_t argument8)

{
  char value1;
  uint32_t value2 [4];
  
  value2[0] = 0xffffffff;
  value1 = (char)(FUN_1404e37d0((uint64_t)(argument1),(uint64_t)(argument2),(uint64_t)(argument8),(uint64_t)(argument3),(uint64_t)(argument4),(uint64_t)(argument5),(uint64_t)(argument6),(uint64_t)(value2)));
  if (value1 == '\0') {
    return 0;
  }
  if (value2[0] != 0xffffffff) {
    FUN_140153f80((uint64_t)(argument3),(uint8_t)(value2[0] != 0));
    (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x68)))((uint64_t)(argument3), (uint64_t)(1));
  }
  return 1;
}
}   // namespace f4m_140503da0

// @f4 0x140503e30
namespace f4m_140503e30 {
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

// The IsPlayersLastRiddenMount condition, evaluated into result.
bool FUN_1404cf9f0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayersLastRiddenMount" (reference function), opcode 0x1153; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsPlayersLastRiddenMount on the calling reference, prints the result when console echo is on, and
// returns its status.
bool Cmd_IsPlayersLastRiddenMount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404cf9f0(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Actor players last ridden horse >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_140503e30
