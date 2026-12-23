// src/f4staging/f4blk_140500000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x14050e120
namespace f4m_14050e120 {
class BGSImpactManager;
class ConsoleLog;
class NiPoint3A;
class Script;
class ScriptLocals;
class TESObjectCELL;
class TESObjectREFR;
class bhkWorld;
struct SCRIPT_PARAMETER;

class TESObjectCELL {
public:
  bhkWorld *GetHavokWorld();
};
class BGSImpactManager {
public:
  bool PlayImpactEffect(class TESObjectREFR *apRefObject, char const *apString,
                        char const *apNodeString,
                        class NiPoint3A const &aPickDir, float afPickLength,
                        bool abApplyNodeRotation, bool abUseNodeLocalRotation);
};
class ConsoleLog {
public:
  void PrintLine(const char *, ...);
};
class TESObjectREFR {
public:
  char formAndReferenceData[0xb8];
  TESObjectCELL *parentCell;
};
class __declspec(align(16)) NiPoint3A {
public:
  float x, y, z;
};
extern NiPoint3 DAT_1436f0e20;
extern float DAT_142c4b1dc;
extern const char DAT_142c9b9e0[];
extern BGSImpactManager *DAT_1459da120;
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *params,
                              const char *compiled, unsigned &offset,
                              TESObjectREFR *reference,
                              TESObjectREFR *container, Script *script,
                              ScriptLocals *locals, ...);
  static bool PlayImpactEffectFunction(
      const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
      TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
      ScriptLocals *apScriptLocals, float &arReturnValue, unsigned &arOffset);
};

// src: PC_PDB_2019 0x14050e120
bool Script::PlayImpactEffectFunction(
    const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
    TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
    ScriptLocals *apScriptLocals, float &arReturnValue, unsigned &arOffset) {
  char pstring[260];
  char pnodeString[128] = "";
  NiPoint3 pickDir = {-DAT_1436f0e20.x, -DAT_1436f0e20.y, -DAT_1436f0e20.z};
  float fpickLength = DAT_142c4b1dc;
  unsigned uiapplyNodeRotation = 0, uiuseNodeLocalRotation = 0;
  bool result;
  if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject,
                      apContainer, apScript, apScriptLocals, pstring,
                      pnodeString, &pickDir.x, &pickDir.y, &pickDir.z,
                      &fpickLength, &uiapplyNodeRotation,
                      &uiuseNodeLocalRotation)) {
    if (apRefObject && apRefObject->parentCell &&
        apRefObject->parentCell->GetHavokWorld()) {
      NiPoint3A dir = {pickDir.x, pickDir.y, pickDir.z};
      const bool applyRotation = uiapplyNodeRotation != 0;
      const bool localRotation = uiuseNodeLocalRotation != 0;
      result = DAT_1459da120->PlayImpactEffect(apRefObject, pstring,
                                               pnodeString, dir, fpickLength,
                                               applyRotation, localRotation);
      if (!result && DAT_146a8c830)
        DAT_1458e0ae0->PrintLine("Unable to play the impact effect.");
    } else {
      result = false;
      if (DAT_146a8c830)
        DAT_1458e0ae0->PrintLine(DAT_142c9b9e0);
    }
  } else {
    result = false;
    if (DAT_146a8c830)
      DAT_1458e0ae0->PrintLine("Failed to extract the parameters.");
  }
  return result;
}
}   // namespace f4m_14050e120

// @f4 0x14050e380
namespace f4m_14050e380 {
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
class TESForm;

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

// Drops one reference on instance data, deleting it with the last one.
inline void ReleaseInstanceData(TBO_InstanceData* instanceData)
{
    if (instanceData && _InterlockedDecrement(&instanceData->refCount) == 0) {
        delete instanceData;
    }
}

TBO_InstanceData* FUN_14008a430(ExtraDataList* extraList);  // the reference's instance data
int16_t FUN_14008b350(ExtraDataList* extraList);            // the reference's item count
// Raises a steal alarm against the thief for an item reference.
void FUN_140d828f0(TESObjectREFR* thief, TESObjectREFR* item, BGSObjectInstance* instance, int32_t count, uint32_t unk1,
                   void* unk2, bool unk3);

// src: STRING "SendStealAlarm" in the console command table (its execute slot points here); named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Raises a steal alarm for the calling item reference against the given actor. It returns whether the argument parsed,
// but goes on either way.
bool Cmd_SendStealAlarm_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    bool parsed = true;
    TESObjectREFR* thief = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &thief)) {
        parsed = false;
    }
    if (refObject && thief) {
        ExtraDataList* extraList = *reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100);
        TESForm* baseObject = *reinterpret_cast<TESForm**>(reinterpret_cast<char*>(refObject) + 0xE0);
        BGSObjectInstance instance;
        instance.FUN_1402f7b50(baseObject, FUN_14008a430(extraList));
        FUN_140d828f0(thief, refObject, &instance,
                      FUN_14008b350(*reinterpret_cast<ExtraDataList**>(reinterpret_cast<char*>(refObject) + 0x100)), 0,
                      NULL, true);
        if (DAT_146a8c830) {
            DAT_1458e0ae0->FUN_141262e90("steal alarm sent ");
        }
        ReleaseInstanceData(instance.instanceData);
    }
    return parsed;
}
}   // namespace f4m_14050e380

// @f4 0x14050e4b0
namespace f4m_14050e4b0 {
struct FUN_14050e4b0_Form {
    char unknown0[0x1a];
    uint8_t formType;
};

struct FUN_14050e4b0_Query {
    char data[0x70];
};

void FUN_14072a7d0(FUN_14050e4b0_Query* query, FUN_14050e4b0_Form* reference);
bool FUN_1404d6920(FUN_14050e4b0_Query* query, int first, int second, float* result);
void FUN_141262e90(void* console, const char* format, ...);

extern void* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

// GetActivationHeight: measures the reference's activation height into the result and echoes it when console echo is on.
bool FUN_14050e4b0(void* machine, uint32_t stackId, FUN_14050e4b0_Form* form, void* unused, void* unused2, void* unused3, float* result)
{
    bool found = false;
    if (form) {
        FUN_14050e4b0_Form* reference = form->formType == 0x41 ? form : 0;
        if (reference) {
            FUN_14050e4b0_Query query;
            FUN_14072a7d0(&query, form);
            found = FUN_1404d6920(&query, 0, 0, result);
            if (DAT_146a8c830) {
                FUN_141262e90(DAT_1458e0ae0, "GetActivationHeight >> %0.2f", (double)*result);
            }
        }
    }
    return found;
}
}   // namespace f4m_14050e4b0

// @f4 0x14050e570
namespace f4m_14050e570 {
// src: PC_PDB_2019 0x14050e570
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class ScriptLocals;

class Script
{
public:
    static bool KnockAreaEffectFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                        TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                        ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset);

    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* parameters, const char* compiledParams, unsigned int& offset,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, ...);
};

// src: PC_PDB_2019 0x140d1ae30
class BGSImpactManager
{
public:
    void KnockAreaEffect(TESObjectREFR* reference, float magnitude, float radius);
};

// src: PC_PDB_2019 0x141262e90
class ConsoleLog
{
public:
    void PrintLine(const char* format, ...);
};

extern BGSImpactManager* DAT_1459da120;  // src: PC_PDB_2019 singleton pointer
extern ConsoleLog* DAT_1458e0ae0;        // src: PC_PDB_2019 singleton pointer

// src: reasoned name from the per-thread console logging condition
extern __declspec(thread) bool DAT_146a8c830;

// src: PC_PDB_2019 0x14050e570
bool Script::KnockAreaEffectFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
                                     TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                                     ScriptLocals* apScriptLocals, float&, unsigned int& arOffset)
{
    float fmagnitude = 0.0f;
    float fradius = 0.0f;
    // Q14: Start from the success status and record each failure before reporting it.
    bool succeeded = true;
    if (ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer, apScript,
                        apScriptLocals, &fmagnitude, &fradius)) {
        if (apRefObject) {
            DAT_1459da120->KnockAreaEffect(apRefObject, fmagnitude, fradius);
        } else {
            succeeded = false;
            if (DAT_146a8c830) {
                DAT_1458e0ae0->PrintLine("Unable to find the reference.");
            }
        }
    } else {
        succeeded = false;
        if (DAT_146a8c830) {
            DAT_1458e0ae0->PrintLine("Failed to extract the parameters.");
        }
    }
    return succeeded;
}
}   // namespace f4m_14050e570

// @f4 0x14050e660
namespace f4m_14050e660 {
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

// The IsFleeing condition: 1.0 when the subject is an actor that is fleeing.
bool FUN_1404d6bf0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsFleeing" (the script command whose execute function this is, opcode 0x1149).
// Console and script form of IsFleeing: evaluates the condition on the calling reference.
bool FUN_14050e660(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    if (refObject) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404d6bf0(params, NULL, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050e660

// @f4 0x14050e760
namespace f4m_14050e760 {
// Forward declarations for types used by this function
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct TESFaction;
struct TESQuest;
struct BGSStoryEvent;
struct Actor;
struct BGSPackageDataList;
struct TESForm;

// ConditionCheckParams from PDB 1.10.155 // src: PDB 1.10.155
struct __declspec(align(4)) ConditionCheckParams
{
    TESObjectREFR *pActionRef;
    TESObjectREFR *pTargetRef;
    const TESQuest *pScopeQuest;
    const BGSStoryEvent *pScopeEvent;
    Actor *pScopeActor;
    const BGSPackageDataList *pRunningPackageData;
    void *pObjectTemplateItem; // BGSMod::Template::Item*
    const TESForm *pExtraForms[5];
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

// Callee declarations
extern "C" char __fastcall FUN_1404e37d0(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    unsigned int *auiOffset,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    TESFaction **pfaction);

extern "C" void __fastcall FUN_14072a7d0(ConditionCheckParams *thisPtr, TESObjectREFR *apRefObject);

extern "C" char __fastcall FUN_1404d6cf0(
    ConditionCheckParams *kdata,
    TESFaction *pfaction,
    void *param3,
    float *afReturnValue);

// Script::GetStolenItemValueCrimeFunction  // src: PDB 1.10.155
char __fastcall FUN_14050e760(
    const SCRIPT_PARAMETER *apParameters,
    const char *apCompiledParams,
    TESObjectREFR *apRefObject,
    TESObjectREFR *apContainer,
    Script *apScript,
    ScriptLocals *apScriptLocals,
    float *afReturnValue,
    unsigned int *auiOffset)
{
    TESFaction *pfaction = nullptr;
    ConditionCheckParams kdata;

    if (!FUN_1404e37d0(
            apParameters,
            apCompiledParams,
            auiOffset,
            apRefObject,
            apContainer,
            apScript,
            apScriptLocals,
            &pfaction))
    {
        FUN_14072a7d0(&kdata, apRefObject);
        return FUN_1404d6cf0(&kdata, pfaction, nullptr, afReturnValue);
    }
    return 0;
}
}   // namespace f4m_14050e760

// @f4 0x14050e800
namespace f4m_14050e800 {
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
unsigned char FUN_1404d6c70(void*, unsigned int, unsigned int, unsigned __int64);

unsigned char FUN_14050e800(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404d6c70(&kLocalm88.k10, 0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 0;
}
}   // namespace f4m_14050e800

// @f4 0x14050e890
namespace f4m_14050e890 {
struct QueryResult {
    uint8_t unk00[0x70];
};

bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** first, void** second);
void FUN_14072a7d0(QueryResult* result, void* c);
bool FUN_1404d72b0(QueryResult* result, void* first, void* second, void* g);

// Runs the query unless the quick check handles it.
bool FUN_14050e890(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h) {
    void* first;
    void* second;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &first, &second)) {
        QueryResult result;
        FUN_14072a7d0(&result, c);
        return FUN_1404d72b0(&result, first, second, g);
    }
    return false;
}
}   // namespace f4m_14050e890

// @f4 0x14050e930
namespace f4m_14050e930 {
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

// The LevelMinusPCLevel condition, evaluated into result.
bool FUN_1404d7390(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LevelMinusPCLevel", opcode 0x1242; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Evaluates LevelMinusPCLevel on the calling reference and, when console echo is on, prints the result; returns the condition's status.
bool Cmd_LevelMinusPCLevel_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    bool evaluated = FUN_1404d7390(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("LevelMinusPCLevel >> %0.2f", result);
    }
    return evaluated;
}
}   // namespace f4m_14050e930

// @f4 0x14050e9c0
namespace f4m_14050e9c0 {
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

// The IsProtected condition, evaluated into result.
bool FUN_1404d7570(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsProtected", opcode 0x11dc; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Evaluates IsProtected on the calling reference and, when console echo is on, prints the result.
bool Cmd_IsProtected_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                             TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                             uint32_t& offset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    FUN_1404d7570(params, NULL, NULL, result);
    if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("IsProtected >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_14050e9c0

// @f4 0x14050ea40
namespace f4m_14050ea40 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7a60(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ea40(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7a60(&state, 0, 0, value);
}
}   // namespace f4m_14050ea40

// @f4 0x14050ea80
namespace f4m_14050ea80 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7b20(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ea80(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7b20(&state, 0, 0, value);
}
}   // namespace f4m_14050ea80

// @f4 0x14050eac0
namespace f4m_14050eac0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7ba0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050eac0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7ba0(&state, 0, 0, value);
}
}   // namespace f4m_14050eac0

// @f4 0x14050eb00
namespace f4m_14050eb00 {
struct Parameter;
struct Script;
struct ScriptLocals;
struct Reference;
struct Form;
struct ConditionContext
{
    Reference* subject;
    Reference* target;
    Reference* actionReference;
    Form* quest;
    Form* package;
    Form* location;
    Form* keyword;
    Form* eventData;
    Form* alias;
    Form* combatTarget;
    Form* linkedReference;
    Form* item;
    uint32_t flags;
    bool swapSubjectAndTarget;
};

bool FUN_1404e37d0(const Parameter* parameters, const void* bytecode, uint32_t* offset,
                   Reference* subject, Reference* target, Script* script, ScriptLocals* locals, ...);
ConditionContext* FUN_14072a7d0(ConditionContext* context, Reference* subject);
bool FUN_1404d7c20(ConditionContext* context, Form* region, Form* unused, float* result);

bool FUN_14050eb00(const Parameter* parameters, const void* bytecode, Reference* subject,
                   Reference* target, Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    Form* region = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, target, script, locals, &region))
        return false;

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    return FUN_1404d7c20(&context, region, 0, result);
}
}   // namespace f4m_14050eb00

// @f4 0x14050eba0
namespace f4m_14050eba0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ActorValueInfo;
class BGSNote;

class PlayerCharacter {
public:
    void FUN_140ea18a0(ActorValueInfo* skill, int32_t points);  // raises one of the player's skills
    void FUN_140eb1dc0(bool aiDriven);                          // hands the player to (or back from) AI control
    void FUN_140eb3920(BGSNote* note);                          // adds a note (holotape) to the player
};

extern PlayerCharacter* DAT_145aa4388;  // the player


// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetPlayerAIDriven", opcode 0x11bb; this is the command's execute function, named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Puts the player under AI control (nonzero) or gives control back (zero).
bool Cmd_SetPlayerAIDriven_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    int32_t driven = 0;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &driven)) {
        return false;
    }
    if (driven == 0) {
        DAT_145aa4388->FUN_140eb1dc0(false);
    } else {
        DAT_145aa4388->FUN_140eb1dc0(true);
    }
    return true;
}
}   // namespace f4m_14050eba0

// @f4 0x14050ec20
namespace f4m_14050ec20 {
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

bool FUN_140db5250(Actor* rider, Actor* mount);  // puts the rider on the mount; false when that fails

// The reference as an actor (form type 0x41), or NULL.
inline Actor* AsActor(TESObjectREFR* ref)
{
    return reinterpret_cast<const uint8_t*>(ref)[0x1A] == 0x41 ? reinterpret_cast<Actor*>(ref) : NULL;
}

// Whether an actor can carry a rider: bit 1 of its flags at +0x43C.
inline bool CanBeMounted(const Actor* actor)
{
    return (*reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(actor) + 0x43C) >> 1) & 1;
}

// src: STRING "MountActor" in the console command table (its execute slot points here); named the way the modding
// community names command handlers (Cmd_<command>_Execute).
// Mounts the calling actor on the actor given as the argument, when that actor can be mounted (bit 1 of the flags at
// +0x43C), and reports on the console why it could not.
bool Cmd_MountActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    bool mounted = true;
    TESObjectREFR* target = NULL;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &target);
    if (refObject && target && refObject != target) {
        Actor* rider = AsActor(refObject);
        Actor* mount = AsActor(target);
        if (rider && mount) {
            if (CanBeMounted(mount)) {
                mounted = FUN_140db5250(rider, mount);
            } else if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("The target does not support mounting.");
            }
        } else if (DAT_146a8c830) {
            DAT_1458e0ae0->FUN_141262e90("Two actors are required.");
        }
    } else if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("Two actors are required.");
    }
    if (DAT_146a8c830 && !mounted) {
        DAT_1458e0ae0->FUN_141262e90("The actor mount failed.");
    }
    return mounted;
}
}   // namespace f4m_14050ec20

// @f4 0x14050ed70
namespace f4m_14050ed70 {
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

bool FUN_140024370(Actor* actor);  // whether the actor is mounted
bool FUN_140db5740(Actor* actor);  // dismounts the actor

// src: STRING "DismountActor" (reference function), opcode 0x12dd; this is the command's execute function, named the
// way the modding community names command handlers (Cmd_<command>_Execute).
// Dismounts the calling actor; with console echo on, explains why nothing happened or that the dismount failed.
bool Cmd_DismountActor_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                               TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                               uint32_t& offset)
{
    bool succeeded = true;
    FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals);
    if (refObject) {
        Actor* actor = refObject->cFormType == 0x41 ? static_cast<Actor*>(refObject) : NULL;
        if (actor) {
            if (FUN_140024370(actor)) {
                succeeded = FUN_140db5740(actor);
            } else if (DAT_146a8c830) {
                DAT_1458e0ae0->FUN_141262e90("The actor is not mounted.");
            }
        } else if (DAT_146a8c830) {
            DAT_1458e0ae0->FUN_141262e90("The reference must be an actor.");
        }
    } else if (DAT_146a8c830) {
        DAT_1458e0ae0->FUN_141262e90("A reference is required.");
    }
    if (DAT_146a8c830 && !succeeded) {
        DAT_1458e0ae0->FUN_141262e90("The actor dismount failed.");
    }
    return succeeded;
}
}   // namespace f4m_14050ed70

// @f4 0x14050eea0
namespace f4m_14050eea0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ca3f0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050eea0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ca3f0(&state, 0, 0, value);
}
}   // namespace f4m_14050eea0

// @f4 0x14050eee0
namespace f4m_14050eee0 {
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

// The GetWorkshopObjectCount condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404ca470(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetWorkshopObjectCount", opcode 0x12b3; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (ObjectID) and evaluates GetWorkshopObjectCount on the calling reference with them.
bool Cmd_GetWorkshopObjectCount_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(refObject);
        return FUN_1404ca470(params, first, NULL, result);
    }
    return false;
}
}   // namespace f4m_14050eee0

// @f4 0x14050ef80
namespace f4m_14050ef80 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8140(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050ef80(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8140(&state, 0, 0, value);
}
}   // namespace f4m_14050ef80

// @f4 0x14050efc0
namespace f4m_14050efc0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d81c0(LocalState* state, int mode, int options, uint64_t value);

void FUN_14050efc0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d81c0(&state, 0, 0, value);
}
}   // namespace f4m_14050efc0
