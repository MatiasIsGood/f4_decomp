// src/f4staging/f4blk_140500000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x14050f850
namespace f4m_14050f850 {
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

// The IsInWater condition: 1.0 when the subject is in water.
bool FUN_1404da0f0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInWater" (help "Returns if an actor is in water or not."), opcode 0x1321; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints the answer and returns the condition's status.
bool Cmd_IsInWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404da0f0(params, NULL, NULL, result);
    const char* answer = "false";
    if (result != 0.0f) {
        answer = "true";
    }
    DAT_1458e0ae0->FUN_141262e90("IsInWater: %s", answer);
    return evaluated;
}
}   // namespace f4m_14050f850

// @f4 0x14050f8d0
namespace f4m_14050f8d0 {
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

// The IsUnderWater condition: 1.0 when the subject is under water.
bool FUN_1404da150(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsUnderWater" (help "Returns if an actor is under water or not."), opcode 0x1323; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Evaluates the condition on the calling reference, prints the answer and returns the condition's status.
bool Cmd_IsUnderWater_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404da150(params, NULL, NULL, result);
    const char* answer = "false";
    if (result != 0.0f) {
        answer = "true";
    }
    DAT_1458e0ae0->FUN_141262e90("IsUnderWater: %s", answer);
    return evaluated;
}
}   // namespace f4m_14050f8d0

// @f4 0x14050f9e0
namespace f4m_14050f9e0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

class TESObjectREFR;

extern float DAT_1436f0e04;             // degrees per radian
extern float DAT_1436f0e08;             // radians per degree

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Sin)
bool Cmd_Sin_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float value = 0;
    int32_t arcSine = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value,
            &arcSine))
        return false;
    if (arcSine) {
        float clamped = value;
        if (clamped < -1.0f)
            clamped = -1.0f;
        else if (clamped > 1.0f)
            clamped = 1.0f;
        result = asinf(clamped) * DAT_1436f0e04;
        return true;
    }
    result = sinf(value * DAT_1436f0e08);
    return true;
}
}   // namespace f4m_14050f9e0

// @f4 0x14050fac0
namespace f4m_14050fac0 {
bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, float* value, int32_t* isAngle);

extern float DAT_142c4b1f0;
extern float DAT_142c48d60;
extern float DAT_1436f0e04;
extern float DAT_1436f0e08;

// Runs the lookup and converts its result: an angle cosine back to degrees, or degrees to a cosine.
bool FUN_14050fac0(void* a, void* b, void* c, void* d, void* e, void* f, float* result, void* h) {
    float value = 0.0f;
    int32_t isAngle = 0;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &value, &isAngle)) {
        return false;
    }
    if (isAngle) {
        float clamped = value;
        if (clamped < DAT_142c4b1f0) {
            clamped = DAT_142c4b1f0;
        } else if (clamped > DAT_142c48d60) {
            clamped = DAT_142c48d60;
        }
        *result = acosf(clamped) * DAT_1436f0e04;
    } else {
        *result = cosf(DAT_1436f0e08 * value);
    }
    return true;
}
}   // namespace f4m_14050fac0

// @f4 0x14050fc60
namespace f4m_14050fc60 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "Sqrt", opcode 0x121c; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Returns the square root of its float argument as the command result.
bool Cmd_Sqrt_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                      TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                      uint32_t& offset)
{
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &value)) {
        return false;
    }
    result = sqrtf(value);
    return true;
}
}   // namespace f4m_14050fc60

// @f4 0x14050fce0
namespace f4m_14050fce0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: Log)
bool Cmd_Log_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    float value = 0;
    float base = 2.7182817f;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &value, &base))
        return false;

    if (base == 1.0f)
        result = 0;
    else
        result = logf(value) / logf(base);
    return true;
}
}   // namespace f4m_14050fce0

// @f4 0x14050fdc0
namespace f4m_14050fdc0 {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

bool __fastcall FUN_1404e37d0(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, float *afValue);

// Script::AbsFunction  // src: PDB 1.10.155
bool __fastcall FUN_14050fdc0(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    float farg = 0.0f;
    if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &farg))
        return false;
    *afReturnValue = (float)fabs((double)farg);
    return true;
}
}   // namespace f4m_14050fdc0
