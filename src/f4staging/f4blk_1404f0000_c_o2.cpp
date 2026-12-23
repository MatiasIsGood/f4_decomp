// src/f4staging/f4blk_1404f0000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1404fc030
namespace f4m_1404fc030 {
bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, void** out);
bool FUN_1404e09d0(void* a, void* b, uint32_t flags);

bool FUN_1404fc030(void* p1, void* p2, void* p3, void* p4, void* p5, void* p6, float* p7, void* p8)
{
    void* result = 0;
    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &result))
        return false;
    *p7 = 0.0f;
    if (p3 && p6)
    {
        if (FUN_1404e09d0(p6, result, 0x10000000))
            *p7 = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404fc030

// @f4 0x1404fc0e0
namespace f4m_1404fc0e0 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fc0e0(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fc0e0 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fc0e0))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fc0e0, 536870912))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fc0e0

// @f4 0x1404fc190
namespace f4m_1404fc190 {
// Script::OnTriggerLeaveFunction  // src: PDB 1.10.155
// Called with the script's parameters; parses them, then reports 1.0 in the
// return value when the triggering reference carries the action flag.

struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;

// Script::ParseParameters  // src: PDB 1.10.155
bool FUN_1404e37d0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, unsigned int* auiOffset,
                   TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
                   ScriptLocals* apScriptLocals, TESObjectREFR** appTriggerRef);
// ScriptLocals::CheckActionFlag  // src: PDB 1.10.155
bool FUN_1404e09d0(ScriptLocals* apScriptLocals, TESObjectREFR* apTriggerRef, unsigned int auiFlag);

bool FUN_1404fc190(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject,
                   TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals,
                   float* afReturnValue, unsigned int* auiOffset)
{
    TESObjectREFR* pTriggerRef = nullptr;
    bool result = FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                                apScriptLocals, &pTriggerRef);
    if (!result)
        return result;
    *afReturnValue = 0.0f;
    if (apRefObject != nullptr && apScriptLocals != nullptr
        && FUN_1404e09d0(apScriptLocals, pTriggerRef, 0x40000000u))
    {
        *afReturnValue = 1.0f;
    }
    return true;
}
}   // namespace f4m_1404fc190

// @f4 0x1404fc240
namespace f4m_1404fc240 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fc240(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fc240 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fc240))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fc240, 32768))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fc240

// @f4 0x1404fc2f0
namespace f4m_1404fc2f0 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;
struct ReferenceList;

bool FUN_1404e37d0(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ReferenceList* references, ObjectReference** target);
bool FUN_1404e09d0(ReferenceList* references, ObjectReference* target, uint32_t flags);

bool FUN_1404fc2f0(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ReferenceList* references, float* result, uint32_t* cursor)
{
    ObjectReference* target = 0;
    if (!FUN_1404e37d0(parameters, script, cursor, subject, source, state, references, &target))
        return false;

    *result = 0.0f;
    if (subject && references && FUN_1404e09d0(references, target, 2))
        *result = 1.0f;
    return true;
}
}   // namespace f4m_1404fc2f0

// @f4 0x1404fc3a0
namespace f4m_1404fc3a0 {
extern "C" char FUN_1404e37d0(void* p1, void* p2, __int64 p3, __int64 p4, __int64 p5,
    __int64 p6, void* p7, __int64* pScratch);
extern "C" char FUN_1404e09d0(void* p1, __int64 p2, unsigned int p3);

// Evaluate a runtime value and store whether the checked flag is set as 1.0f.
// src: reasoned name
char CheckRuntimeFlagAsFloat_1404fc3a0(void* p1, void* p2, __int64 p3, __int64 p4,
    __int64 p5, void* p6, float* pOut, __int64 p8)
{
    __int64 scratch_1404fc3a0 = 0;

    if (!FUN_1404e37d0(p1, p2, p8, p3, p4, p5, p6, &scratch_1404fc3a0))
    {
        return 0;
    }

    *pOut = 0.0f;
    if (p3 != 0 && p6 != 0)
    {
        if (FUN_1404e09d0(p6, scratch_1404fc3a0, 8))
        {
            *pOut = 1.0f;
        }
    }
    return 1;
}
}   // namespace f4m_1404fc3a0

// @f4 0x1404fc450
namespace f4m_1404fc450 {
uint64_t FUN_1404e09d0(uint64_t, uint32_t, uint32_t);

uint8_t FUN_1404fc450(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7)
{
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg3 == 0)) {
        if (!(arg6 == 0)) {
            const uint64_t callResult1 = FUN_1404e09d0(arg6, 0, 0x80000000u);
            if (!(static_cast<uint8_t>(callResult1) == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404fc450

// @f4 0x1404fc4a0
namespace f4m_1404fc4a0 {
uint64_t FUN_1404e37d0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t FUN_1404e09d0(uint64_t, uint64_t, uint32_t);

uint8_t FUN_1404fc4a0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6, uint64_t arg7, uint64_t arg8)
{
    uint64_t outputValue1;
    outputValue1 = 0;
    FUN_1404e37d0(arg1, arg2, arg8, arg3, arg4, arg5, arg6, reinterpret_cast<uintptr_t>(&outputValue1));
    *reinterpret_cast<uint32_t*>(arg7) = 0;
    if (!(arg3 == 0)) {
        if (!(arg6 == 0)) {
            const uint64_t value4 = outputValue1;
            const uint64_t callResult2 = FUN_1404e09d0(arg6, value4, 0x40000);
            if (!(static_cast<uint8_t>(callResult2) == 0)) {
                *reinterpret_cast<uint32_t*>(arg7) = 0x3f800000;
                return 1;
            }
            return 1;
        }
        return 1;
    }
    return 1;
}
}   // namespace f4m_1404fc4a0

// @f4 0x1404fc550
namespace f4m_1404fc550 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: an input enable layer
struct BSInputEnableLayer {
    uint32_t m_layerID;                 // 00
};

// stand-in: BSInputEnableManager
class BSInputEnableManager {
public:
    void FUN_141b20a70(BSInputEnableLayer** layer, const char* name);   // creates an input layer
    void FUN_141b21ea0(uint32_t layerID, uint32_t userEvents, bool enable, int32_t context);   // enables user events on a layer
    void FUN_141b21fc0(uint32_t layerID, uint32_t otherEvents, bool enable, int32_t context);  // enables other events on a layer
};

extern BSInputEnableManager* DAT_1458d0780;     // the input enable manager singleton
extern BSInputEnableLayer* DAT_1459da0d8;       // the input layer of console and old script commands

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: EnablePlayerControls)
bool Cmd_EnablePlayerControls_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t movement = 1;
    uint32_t activate = 1;
    uint32_t fighting = 1;
    uint32_t camSwitch = 1;
    uint32_t looking = 1;
    uint32_t sneaking = 1;
    uint32_t menu = 1;
    uint32_t journalTabs = 1;
    uint32_t vats = 1;
    uint32_t favorites = 1;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &movement,
            &fighting, &camSwitch, &looking, &sneaking, &menu, &activate, &journalTabs, &vats, &favorites))
        return false;
    uint32_t userEvents = 0;
    uint32_t otherEvents = 0;
    if (movement)
        userEvents |= 0x401;
    if (fighting)
        userEvents |= 0x40;
    if (looking)
        userEvents |= 2;
    if (sneaking)
        userEvents |= 0x80;
    if (menu)
        userEvents |= 0x100;
    if (camSwitch)
        otherEvents |= 8;
    if (journalTabs)
        otherEvents |= 1;
    if (activate)
        otherEvents |= 2;
    if (vats)
        otherEvents |= 0x10;
    if (favorites)
        otherEvents |= 0x20;
    if (!DAT_1459da0d8)
        DAT_1458d0780->FUN_141b20a70(&DAT_1459da0d8, "Console/old script system");
    if (DAT_1459da0d8) {
        if (userEvents)
            DAT_1458d0780->FUN_141b21ea0(DAT_1459da0d8->m_layerID, userEvents, true, 3);
        if (otherEvents)
            DAT_1458d0780->FUN_141b21fc0(DAT_1459da0d8->m_layerID, otherEvents, true, 3);
    }
    return true;
}
}   // namespace f4m_1404fc550

// @f4 0x1404fc740
namespace f4m_1404fc740 {
struct Console;
struct TESObjectREFR;
struct SettingsManager;

struct SettingHandle {
    int id;
};

extern SettingsManager* DAT_1458d0780;
extern SettingHandle* DAT_1459da0d8;

extern bool FUN_1404e37d0(void* context, void* source, Console* console, TESObjectREFR* target, void* argument4,
                          void* argument5, void* argument6, int* flagA, int* flagB, int* flagC, int* flagD,
                          int* flagE, int* flagF, int* flagG, int* flagH, int* flagI, int* flagJ);
extern void FUN_141b20a70(SettingsManager* manager, SettingHandle** handle, const char* name);
extern void FUN_141b21ea0(SettingsManager* manager, int id, uint32_t flags, int unused, int mode);
extern void FUN_141b21fc0(SettingsManager* manager, int id, uint32_t flags, int unused, int mode);

bool FUN_1404fc740(void* context, void* source, TESObjectREFR* target, void* argument4, void* argument5,
                   void* argument6, float* result, Console* console)
{
    int flagA = 1;
    int flagG = 1;
    int flagB = 1;
    int flagC = 0;
    int flagD = 0;
    int flagE = 0;
    int flagF = 0;
    int flagH = 0;
    int flagI = 1;
    int flagJ = 1;
    if (!FUN_1404e37d0(context, source, console, target, argument4, argument5, argument6, &flagA, &flagB, &flagC,
                       &flagD, &flagE, &flagF, &flagG, &flagH, &flagI, &flagJ))
        return false;
    uint32_t first = 0;
    if (flagA)
        first = 0x401;
    if (flagB)
        first |= 0x40;
    if (flagD)
        first |= 2;
    if (flagE)
        first |= 0x80;
    if (flagF)
        first |= 0x100;
    uint32_t second = 0;
    if (flagC)
        second = 8;
    if (flagH)
        second |= 1;
    if (flagG)
        second |= 2;
    if (flagI)
        second |= 0x10;
    if (flagJ)
        second |= 0x20;
    if (!DAT_1459da0d8)
        FUN_141b20a70(DAT_1458d0780, &DAT_1459da0d8, "Console/old script system");
    if (DAT_1459da0d8) {
        if (first)
            FUN_141b21ea0(DAT_1458d0780, DAT_1459da0d8->id, first, 0, 3);
        if (second)
            FUN_141b21fc0(DAT_1458d0780, DAT_1459da0d8->id, second, 0, 3);
    }
    return true;
}
}   // namespace f4m_1404fc740

// @f4 0x1404fc920
namespace f4m_1404fc920 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a720();               // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404cb5d0(ConditionCheckParams& params, void* controls, void* param2, float& result);  // the condition

// src: string in the executable (console command table: GetPlayerControlsDisabled)
bool Cmd_GetPlayerControlsDisabled_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result,
    uint32_t& opcodeOffset)
{
    uint32_t controls = 0;
    uint32_t movement = 1;
    uint32_t activate = 1;
    uint32_t fighting = 1;
    uint32_t cameraSwitch = 1;
    uint32_t looking = 1;
    uint32_t sneaking = 1;
    uint32_t menu = 1;
    uint32_t journalTabs = 1;
    uint32_t vats = 1;
    uint32_t favorites = 1;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &movement,
            &fighting, &cameraSwitch, &looking, &sneaking, &menu, &activate, &journalTabs, &vats, &favorites))
        return false;

    if (movement)
        controls = 0x401;
    if (fighting)
        controls |= 0x40;
    if (looking)
        controls |= 0x2;
    if (sneaking)
        controls |= 0x80;
    if (menu)
        controls |= 0x100;

    ConditionCheckParams params;
    params.FUN_14072a720();
    FUN_1404cb5d0(params, (void*)(uintptr_t)controls, 0, result);
    return true;
}
}   // namespace f4m_1404fc920

// @f4 0x1404fca80
namespace f4m_1404fca80 {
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
unsigned char FUN_1404cb940(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_1404fca80(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	if (auiArg2)
	{
	if (kLocalm88.u0)
	{
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404cb940(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	}
	return 1;
}
}   // namespace f4m_1404fca80

// @f4 0x1404fcb30
namespace f4m_1404fcb30 {
struct Local_1404fcb30
{
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    void* field_40;
    void* field_48;
    void* field_50;
    void* field_58;
    void* field_60;
    void* field_68;
};

void FUN_14072a7d0(Local_1404fcb30* self, void* source);
bool FUN_1404cba90(Local_1404fcb30* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fcb30(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cba90(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fcb30

// @f4 0x1404fcb80
namespace f4m_1404fcb80 {
struct ScriptParameter;
struct ObjectReference;
struct Script;
struct ScriptEventList;
struct FormList;
struct ConditionTarget;

struct ConditionContext
{
    ObjectReference* subject;
    uint64_t unidentified08;
    uint64_t unidentified10;
    uint64_t unidentified18;
    uint64_t unidentified20;
    uint64_t unidentified28;
    uint64_t unidentified30;
    uint64_t unidentified38;
    uint64_t unidentified40;
    uint64_t unidentified48;
    uint64_t unidentified50;
    uint64_t unidentified58;
    uint32_t flags;
    bool conditionOnly;
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
    uint32_t* offset, ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, ...);
ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404cbb20(ConditionContext* context, FormList* weapons, ConditionTarget* target, float* result);

bool FUN_1404fcb80(const ScriptParameter* parameters, const uint8_t* bytecode,
    ObjectReference* subject, ObjectReference* owner, Script* script,
    ScriptEventList* events, float* result, uint32_t* offset)
{
    FormList* weapons = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, owner, script, events, &weapons))
    {
        return false;
    }

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    return FUN_1404cbb20(&context, weapons, 0, result);
}
}   // namespace f4m_1404fcb80

// @f4 0x1404fccd0
namespace f4m_1404fccd0 {
// src: RTTI
class TESForm {
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;
};

// src: RTTI
class TESIdleForm : public TESForm {
};

struct IdleManager1404fccd0;

struct Actor1404fccd0 {
    uint8_t unk000[0x1a];
    uint8_t formType;
    uint8_t unk01B[0x2e5];
    IdleManager1404fccd0* idleManager;
};

bool FUN_1404e37d0(void* arg1, void* arg2, void* arg8, Actor1404fccd0* target, void* arg4, void* arg5, void* arg6,
                   char* buffer, void** extra);
TESForm* FUN_140152eb0(const char* name);
bool FUN_140e35510(IdleManager1404fccd0* manager, Actor1404fccd0* actor, uint32_t type, TESIdleForm* idle,
                   bool queue, void* extra);

// Resolves an idle by name for an actor target and plays it; anything else counts as handled.
bool FUN_1404fccd0(void* arg1, void* arg2, Actor1404fccd0* target, void* arg4, void* arg5, void* arg6, void* arg7,
                   void* arg8)
{
    Actor1404fccd0* actor = nullptr;
    if (target && target->formType == 0x41)
        actor = target;
    void* extra = nullptr;
    if (actor && actor->idleManager) {
        char name[0x200];
        if (FUN_1404e37d0(arg1, arg2, arg8, target, arg4, arg5, arg6, name, &extra)) {
            TESIdleForm* idle = dynamic_cast<TESIdleForm*>(FUN_140152eb0(name));
            if (idle) {
                IdleManager1404fccd0* manager = actor->idleManager;
                return FUN_140e35510(manager, actor, 0x35, idle, true, extra);
            }
        }
    }
    return true;
}
}   // namespace f4m_1404fccd0

// @f4 0x1404fcdd0
namespace f4m_1404fcdd0 {
struct Source_1404fcdd0;

struct Request_1404fcdd0
{
    void FUN_14072a7d0(Source_1404fcdd0* source); // constructor
    bool FUN_1404cbbc0(void* unk1, void* unk2, void* result);

    uint64_t unk00[14];
};

// Console function: evaluates the request built from the third argument; succeeds trivially without one.
bool FUN_1404fcdd0(void* a1, void* a2, Source_1404fcdd0* source, void* a4, void* a5, void* a6, void* result)
{
    if (source)
    {
        Request_1404fcdd0 request;
        request.FUN_14072a7d0(source);
        return request.FUN_1404cbbc0(NULL, NULL, result);
    }
    return true;
}
}   // namespace f4m_1404fcdd0

// @f4 0x1404fce20
namespace f4m_1404fce20 {
struct Local_1404fcb30_1404fce20
{
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    void* field_40;
    void* field_48;
    void* field_50;
    void* field_58;
    void* field_60;
    void* field_68;
};

void FUN_14072a7d0(Local_1404fcb30_1404fce20* self, void* source);
bool FUN_1404cbd20(Local_1404fcb30_1404fce20* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fce20(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fce20 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cbd20(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fce20

// @f4 0x1404fce70
namespace f4m_1404fce70 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;

struct ConditionContext
{
    ObjectReference* subject;
    void* parameters[11];
    uint32_t flags;
    bool state;
};

ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404cbe10(ConditionContext* context, ObjectReference* target,
    uint32_t flags, float* result);

bool FUN_1404fce70(const ConditionParameters*, const uint8_t*, ObjectReference* subject,
    ConditionSource*, ConditionState*, ObjectReference**, float* result)
{
    if (subject)
    {
        ConditionContext context;
        FUN_14072a7d0(&context, subject);
        return FUN_1404cbe10(&context, 0, 0, result);
    }

    return true;
}
}   // namespace f4m_1404fce70

// @f4 0x1404fcec0
namespace f4m_1404fcec0 {
struct Local_1404fcb30_1404fcec0
{
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    void* field_40;
    void* field_48;
    void* field_50;
    void* field_58;
    void* field_60;
    void* field_68;
};

void FUN_14072a7d0(Local_1404fcb30_1404fcec0* self, void* source);
bool FUN_1404cbed0(Local_1404fcb30_1404fcec0* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fcec0(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fcec0 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cbed0(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fcec0

// @f4 0x1404fcf10
namespace f4m_1404fcf10 {
struct Local_1404fcb30_1404fcf10
{
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    void* field_40;
    void* field_48;
    void* field_50;
    void* field_58;
    void* field_60;
    void* field_68;
};

void FUN_14072a7d0(Local_1404fcb30_1404fcf10* self, void* source);
bool FUN_1404cbf90(Local_1404fcb30_1404fcf10* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fcf10(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fcf10 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cbf90(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fcf10

// @f4 0x1404fcf60
namespace f4m_1404fcf60 {
struct Local_1404fcb30_1404fcf60
{
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    void* field_40;
    void* field_48;
    void* field_50;
    void* field_58;
    void* field_60;
    void* field_68;
};

void FUN_14072a7d0(Local_1404fcb30_1404fcf60* self, void* source);
bool FUN_1404cc030(Local_1404fcb30_1404fcf60* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fcf60(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fcf60 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cc030(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fcf60

// @f4 0x1404fcfb0
namespace f4m_1404fcfb0 {
struct Local_1404fcb30_1404fcfb0
{
    void* field_00;
    void* field_08;
    void* field_10;
    void* field_18;
    void* field_20;
    void* field_28;
    void* field_30;
    void* field_38;
    void* field_40;
    void* field_48;
    void* field_50;
    void* field_58;
    void* field_60;
    void* field_68;
};

void FUN_14072a7d0(Local_1404fcb30_1404fcfb0* self, void* source);
bool FUN_1404cc0c0(Local_1404fcb30_1404fcfb0* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fcfb0(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fcfb0 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cc0c0(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fcfb0
