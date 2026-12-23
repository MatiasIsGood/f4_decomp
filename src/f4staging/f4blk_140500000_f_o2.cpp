// src/f4staging/f4blk_140500000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14050f000
namespace f4m_14050f000 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8240(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f000(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8240(&state, 0, 0, value);
}
}   // namespace f4m_14050f000

// @f4 0x14050f040
namespace f4m_14050f040 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d82c0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f040(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d82c0(&state, 0, 0, value);
}
}   // namespace f4m_14050f040

// @f4 0x14050f080
namespace f4m_14050f080 {
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct TESQuest;
struct BGSStoryEvent;
struct Actor;
struct BGSPackageDataList;
struct TESForm;

// src: PDB 1.10.155
struct __declspec(align(4)) ConditionCheckParams
{
    TESObjectREFR *pActionRef;
    TESObjectREFR *pTargetRef;
    const TESQuest *pScopeQuest;
    const BGSStoryEvent *pScopeEvent;
    Actor *pScopeActor;
    const BGSPackageDataList *pRunningPackageData;
    void *pObjectTemplateItem;
    const TESForm *pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// src: PDB 1.10.155
struct CurrentState
{
    int eFromSpeed;
    int eFromDirection;
};

// src: PDB 1.10.155
struct DesiredState
{
    int eToSpeed;
    int eToDirection;
};

extern "C" bool __fastcall FUN_1404e37d0(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    unsigned int *auiOffset,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    CurrentState *fromState,
    DesiredState *toState);

extern "C" void __fastcall FUN_14072a7d0(ConditionCheckParams *kdata, TESObjectREFR *apRefObject);

extern "C" bool __fastcall FUN_1404d8420(
    ConditionCheckParams *kdata,
    CurrentState *fromState,
    DesiredState *toState,
    float *afReturnValue);

// Script::GetMovementIdleMatchesFunction  // src: PDB 1.10.155
bool __fastcall FUN_14050f080(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    float *afReturnValue,
    unsigned int *auiOffset)
{
    CurrentState fromState = {};
    DesiredState toState = {};
    ConditionCheckParams kdata;

    if (FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                      apContainer, apScript, apScriptLocals, &fromState, &toState))
    {
        FUN_14072a7d0(&kdata, apRefObject);
        return FUN_1404d8420(&kdata, &fromState, &toState, afReturnValue);
    }
    return false;
}
}   // namespace f4m_14050f080

// @f4 0x14050f130
namespace f4m_14050f130 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8780(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f130(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8780(&state, 0, 0, value);
}
}   // namespace f4m_14050f130

// @f4 0x14050f170
namespace f4m_14050f170 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8800(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f170(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8800(&state, 0, 0, value);
}
}   // namespace f4m_14050f170

// @f4 0x14050f1b0
namespace f4m_14050f1b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8890(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f1b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8890(&state, 0, 0, value);
}
}   // namespace f4m_14050f1b0

// @f4 0x14050f1f0
namespace f4m_14050f1f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8970(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f1f0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8970(&state, 0, 0, value);
}
}   // namespace f4m_14050f1f0

// @f4 0x14050f230
namespace f4m_14050f230 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9f20(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f230(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9f20(&state, 0, 0, value);
}
}   // namespace f4m_14050f230

// @f4 0x14050f270
namespace f4m_14050f270 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8a40(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f270(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8a40(&state, 0, 0, value);
}
}   // namespace f4m_14050f270

// @f4 0x14050f2b0
namespace f4m_14050f2b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8b50(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f2b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8b50(&state, 0, 0, value);
}
}   // namespace f4m_14050f2b0

// @f4 0x14050f2f0
namespace f4m_14050f2f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8c40(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f2f0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8c40(&state, 0, 0, value);
}
}   // namespace f4m_14050f2f0

// @f4 0x14050f330
namespace f4m_14050f330 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8cc0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f330(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8cc0(&state, 0, 0, value);
}
}   // namespace f4m_14050f330

// @f4 0x14050f370
namespace f4m_14050f370 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8db0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f370(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8db0(&state, 0, 0, value);
}
}   // namespace f4m_14050f370

// @f4 0x14050f3b0
namespace f4m_14050f3b0 {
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
bool FUN_1404d8f10(ConditionCheckParams& params, void* param1, void* param2, float& result);  // the condition

// src: string in the executable (console command table: GetSceneActionPercent)
bool Cmd_GetSceneActionPercent_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    BGSScene* scene = 0;
    uint32_t actionIndex = 0;
    if (FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &scene,
            &actionIndex)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(thisObj);
        return FUN_1404d8f10(params, (void*)(uintptr_t)(scene ? scene->m_formID : 0), (void*)(uintptr_t)actionIndex, result);
    }
    return false;
}
}   // namespace f4m_14050f3b0

// @f4 0x14050f470
namespace f4m_14050f470 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9300(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f470(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9300(&state, 0, 0, value);
}
}   // namespace f4m_14050f470

// @f4 0x14050f4b0
namespace f4m_14050f4b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9390(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f4b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9390(&state, 0, 0, value);
}
}   // namespace f4m_14050f4b0

// @f4 0x14050f4f0
namespace f4m_14050f4f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9420(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f4f0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9420(&state, 0, 0, value);
}
}   // namespace f4m_14050f4f0

// @f4 0x14050f530
namespace f4m_14050f530 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d94b0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f530(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d94b0(&state, 0, 0, value);
}
}   // namespace f4m_14050f530

// @f4 0x14050f570
namespace f4m_14050f570 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9540(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f570(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9540(&state, 0, 0, value);
}
}   // namespace f4m_14050f570

// @f4 0x14050f5b0
namespace f4m_14050f5b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9630(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f5b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9630(&state, 0, 0, value);
}
}   // namespace f4m_14050f5b0

// @f4 0x14050f5f0
namespace f4m_14050f5f0 {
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
unsigned char FUN_1404d97c0(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_14050f5f0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if ((unsigned char)r0)
	{
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404d97c0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace f4m_14050f5f0

// @f4 0x14050f690
namespace f4m_14050f690 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct WorldReference;
struct NoteRecord;

struct ScriptCallContext
{
    WorldReference* subject;
    uintptr_t argumentStorage[11];
    uint32_t argumentCount;
    bool hasResult;
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const char* bytecode,
                   uint32_t* offset, WorldReference* subject, WorldReference* container,
                   Script* script, ScriptLocals* locals, NoteRecord** note);
void FUN_14072a7d0(ScriptCallContext* context, WorldReference* subject);
bool FUN_1404d9860(ScriptCallContext* context, NoteRecord* note, void* reserved, float* result);

bool FUN_14050f690(const ScriptParameter* parameters, const char* bytecode,
                   WorldReference* subject, WorldReference* container,
                   Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    NoteRecord* note = 0;
    if (FUN_1404e37d0(parameters, bytecode, offset, subject, container, script, locals, &note))
    {
        ScriptCallContext context;
        FUN_14072a7d0(&context, subject);
        return FUN_1404d9860(&context, note, 0, result);
    }
    return true;
}
}   // namespace f4m_14050f690

// @f4 0x14050f730
namespace f4m_14050f730 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9a80(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f730(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9a80(&state, 0, 0, value);
}
}   // namespace f4m_14050f730

// @f4 0x14050f770
namespace f4m_14050f770 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d9b10(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050f770(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d9b10(&state, 0, 0, value);
}
}   // namespace f4m_14050f770

// @f4 0x14050f7b0
namespace f4m_14050f7b0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;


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

// The GetWorkshopResourceDamage condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d9ba0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetWorkshopResourceDamage" (reference function), opcode 0x1295; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor Value) and evaluates GetWorkshopResourceDamage on the calling reference with them.
bool Cmd_GetWorkshopResourceDamage_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ActorValueInfo* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d9ba0(params, first, NULL, result);
}
}   // namespace f4m_14050f7b0

// @f4 0x14050f950
namespace f4m_14050f950 {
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

// The HasKey condition, evaluated into result with the parsed argument as its first parameter.
bool FUN_1404da1a0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasKey" (reference function), opcode 0x11b6; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its TESObjectREFR argument and evaluates HasKey on the calling reference with it.
bool Cmd_HasKey_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                        TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                        uint32_t& offset)
{
    TESObjectREFR* door = NULL;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &door);
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404da1a0(params, door, NULL, result);
}
}   // namespace f4m_14050f950

// @f4 0x14050fba0
namespace f4m_14050fba0 {
struct SCRIPT_PARAMETER; // src: PDB 1.10.155
struct TESObjectREFR; // src: PDB 1.10.155
struct Script; // src: PDB 1.10.155
struct ScriptLocals; // src: PDB 1.10.155

bool __fastcall FUN_1404e37d0(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    unsigned int *auiOffset, TESObjectREFR *apRefObject, TESObjectREFR *apContainer,
    Script *apScript, ScriptLocals *apScriptLocals, float *afValue, int *barc);
float __fastcall FUN_142936e2e(float farg);
float __fastcall FUN_142936e34(float farg);
extern float DAT_1436f0e04;
extern float DAT_1436f0e08;

bool __fastcall FUN_14050fba0(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float *afReturnValue, unsigned int *auiOffset)
{
    int barc = 0;
    float farg = 0.0f;
    if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer,
                       apScript, apScriptLocals, &farg, &barc))
        return false;
    if (barc != 0)
        *afReturnValue = FUN_142936e2e(farg) * DAT_1436f0e04;
    else
        *afReturnValue = FUN_142936e34(DAT_1436f0e08 * farg);
    return true;
}
}   // namespace f4m_14050fba0

// @f4 0x14050fe40
namespace f4m_14050fe40 {
// Always true (a trivial override).
bool FUN_14050fe40()
{
    return true;
}
}   // namespace f4m_14050fe40

// @f4 0x14050fe50
namespace f4m_14050fe50 {
// Always true (a trivial override).
bool FUN_14050fe50()
{
    return true;
}
}   // namespace f4m_14050fe50

// @f4 0x14050ffa0
namespace f4m_14050ffa0 {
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

// The HasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1940(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasKeyword" (reference function), opcode 0x1230; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates HasKeyword on the calling reference with them.
bool Cmd_HasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1940(params, first, NULL, result);
}
}   // namespace f4m_14050ffa0
