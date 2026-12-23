// src/f4staging/f4blk_140500000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x140507010
namespace f4m_140507010 {
// Always true (a trivial override).
bool FUN_140507010()
{
    return true;
}
}   // namespace f4m_140507010

// @f4 0x140507020
namespace f4m_140507020 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class TESTopic;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "StartRadioConversation", opcode 0x11d5; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Reads its optional Topic argument; this build does nothing further with it.
bool Cmd_StartRadioConversation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESTopic* topic = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &topic)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140507020

// @f4 0x140507080
namespace f4m_140507080 {
// Always true (a trivial override).
bool FUN_140507080()
{
    return true;
}
}   // namespace f4m_140507080

// @f4 0x140507090
namespace f4m_140507090 {
struct FUN_140507090_State
{
    uint8_t unk00[0x30];
    float   scale; // 0x30
};

extern FUN_140507090_State* DAT_1458d3060;

// Reasoned: a console command that resets the global scale to 1.0.
bool FUN_140507090()
{
    DAT_1458d3060->scale = 1.0f;
    return true;
}
}   // namespace f4m_140507090

// @f4 0x1405070b0
namespace f4m_1405070b0 {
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

// The GetInZone condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404c73b0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInZone" (reference function), opcode 0x11bd; this is the command's execute function, named the way
// the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (EncounterZone) and evaluates GetInZone on the calling reference with them.
bool Cmd_GetInZone_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404c73b0(params, first, NULL, result);
}
}   // namespace f4m_1405070b0

// @f4 0x140507150
namespace f4m_140507150 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;

struct ConditionContext
{
    ObjectReference* subject;
    uintptr_t arguments[11];
    uint32_t argumentCount;
    bool hasResult;
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
                   uint32_t* offset, ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, signed char* axis);
ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404c7480(ConditionContext* context, intptr_t axis, uint32_t flags, float* result);

bool FUN_140507150(const ScriptParameter* parameters, const uint8_t* bytecode,
                   ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    signed char axis;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, container, script, locals, &axis))
        return false;

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    FUN_1404c7480(&context, axis, 0, result);
    return true;
}
}   // namespace f4m_140507150

// @f4 0x1405071e0
namespace f4m_1405071e0 {
struct ScriptParameter_1405071e0;
struct Object_1405071e0;
struct Script_1405071e0;
struct Locals_1405071e0;
struct Temp_1405071e0 {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    unsigned __int64 unk38, unk40, unk48, unk50, unk58, unk60, unk68;
    void FUN_14072a7d0(Object_1405071e0*);
    bool FUN_1404d0650(void*, void*, double&);
};
bool FUN_1404e37d0(const ScriptParameter_1405071e0*, const char*, unsigned int*, Object_1405071e0*, Object_1405071e0*, Script_1405071e0*, Locals_1405071e0*, ...);
bool FUN_1405071e0(const ScriptParameter_1405071e0* parameters, const char* data, Object_1405071e0* object,
                   Object_1405071e0* container, Script_1405071e0* script, Locals_1405071e0* locals,
                   double& result, unsigned int& offset)
{
    void* value = 0;
    if (!FUN_1404e37d0(parameters, data, &offset, object, container, script, locals, &value))
        return false;
    if (object && value) {
        Temp_1405071e0 temp;
        temp.FUN_14072a7d0(object);
        return temp.FUN_1404d0650(value, 0, result);
    }
    return true;
}
}   // namespace f4m_1405071e0

// @f4 0x140507290
namespace f4m_140507290 {
struct ScriptParameter_140507290;
struct Object_140507290;
struct Script_140507290;
struct Locals_140507290;
struct Temp_140507290 {
    unsigned __int64 unk00, unk08, unk10, unk18, unk20, unk28, unk30;
    unsigned __int64 unk38, unk40, unk48, unk50, unk58, unk60, unk68;
    void FUN_14072a7d0(Object_140507290*);
    bool FUN_1404d06f0(void*, void*, double&);
};
bool FUN_1404e37d0(const ScriptParameter_140507290*, const char*, unsigned int*, Object_140507290*, Object_140507290*, Script_140507290*, Locals_140507290*, ...);
bool FUN_140507290(const ScriptParameter_140507290* parameters, const char* data, Object_140507290* object,
                   Object_140507290* container, Script_140507290* script, Locals_140507290* locals,
                   double& result, unsigned int& offset)
{
    void* value = 0;
    if (!FUN_1404e37d0(parameters, data, &offset, object, container, script, locals, &value))
        return false;
    if (object && value) {
        Temp_140507290 temp;
        temp.FUN_14072a7d0(object);
        return temp.FUN_1404d06f0(value, 0, result);
    }
    return true;
}
}   // namespace f4m_140507290

// @f4 0x140507340
namespace f4m_140507340 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct Actor;

struct ObjectReference
{
    uint8_t formHeader[0x1a];
    uint8_t formType;
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const void* bytecode,
                  uint32_t* opcodeOffset, ObjectReference* subject,
                  ObjectReference* container, Script* script, ScriptLocals* locals, ...);
void FUN_140da7170(Actor* actor, bool enable, bool update, uint32_t flags);

bool FUN_140507340(const ScriptParameter* parameters, const void* bytecode,
                   ObjectReference* subject, ObjectReference* container,
                   Script* script, ScriptLocals* locals, double* result, uint32_t* opcodeOffset)
{
    uint32_t enable = 0;
    const bool parsed = FUN_1404e37d0(parameters, bytecode, opcodeOffset, subject,
                                    container, script, locals, &enable);
    if (!parsed)
        return parsed;

    if (!subject)
        return true;
    Actor* actor = subject->formType == 0x41 ? reinterpret_cast<Actor*>(subject) : 0;
    if (actor)
        FUN_140da7170(actor, enable != 0, true, 0);
    return true;
}
}   // namespace f4m_140507340

// @f4 0x1405073e0
namespace f4m_1405073e0 {
struct CallFrame1405073e0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame1405073e0* control, const void* input);
uintptr_t FUN_1404d0810(CallFrame1405073e0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_1405073e0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame1405073e0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0810(&control, 0, 0, extra);
}
}   // namespace f4m_1405073e0

// @f4 0x140507420
namespace f4m_140507420 {
struct CallFrame140507420 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140507420* control, const void* input);
uintptr_t FUN_1404d0890(CallFrame140507420* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140507420(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140507420 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0890(&control, 0, 0, extra);
}
}   // namespace f4m_140507420

// @f4 0x140507460
namespace f4m_140507460 {
struct Local18;
struct Arg2;

struct Local18
{
	unsigned int u0;
	char pad04[0x4];
};

struct Arg2
{
	char pad00[0x1a];
	unsigned char u1a;
	char pad1b[0x2b5];
	unsigned int u2d0;
};

void FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, Arg2*, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_141264f40(Arg2*, unsigned int, unsigned int);

unsigned char FUN_140507460(unsigned __int64 auiArg0, unsigned __int64 auiArg1, Arg2* apArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Local18 kLocal18;
	kLocal18.u0 = 0;
	FUN_1404e37d0(auiArg0, auiArg1, auiArg7, apArg2, auiArg3, auiArg4, auiArg5, &kLocal18);
	if (apArg2)
	{
	if ((apArg2->u1a == 0x41 ? apArg2 : 0))
	{
	if (((unsigned char)(apArg2->u2d0 >> 0x1a) & 1) || kLocal18.u0)
	{
	FUN_141264f40(apArg2, 3, 0);
	}
	}
	}
	return 1;
}
}   // namespace f4m_140507460

// @f4 0x1405074f0
namespace f4m_1405074f0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

class TESFaction {
public:
    void FUN_1405a55c0(bool playerEnemy, bool markChanged);  // sets or clears the faction's player-enemy flag
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "ClearFactionPlayerEnemyFlag", opcode 0x11c8; this is the command's execute function, named the way
// the modding community names command handlers (Cmd_<command>_Execute).
// Clears the player-enemy flag of the given faction.
bool Cmd_ClearFactionPlayerEnemyFlag_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                             TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                             ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESFaction* faction = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &faction)) {
        return false;
    }
    if (faction) {
        faction->FUN_1405a55c0(false, true);
    }
    return true;
}
}   // namespace f4m_1405074f0

// @f4 0x140507560
namespace f4m_140507560 {
struct StringData_140507560 {
    uint8_t unk00[26];
    uint8_t terminator;
};

void FUN_140da39b0(StringData_140507560* string);

bool FUN_140507560(void* arg0, void* arg1, StringData_140507560* string)
{
    if (string != 0) {
        StringData_140507560* target = (string->terminator == 'A') ? string : 0;
        if (target != 0) {
            FUN_140da39b0(target);
        }
    }
    return true;
}
}   // namespace f4m_140507560

// @f4 0x140507590
namespace f4m_140507590 {
struct CallFrame140507590 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140507590* control, const void* input);
uintptr_t FUN_1404d0900(CallFrame140507590* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140507590(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140507590 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d0900(&control, 0, 0, extra);
}
}   // namespace f4m_140507590

// @f4 0x1405075d0
namespace f4m_1405075d0 {
struct ScriptParameters;
struct Script;
struct ScriptLocals;
struct ConsoleLogger;

struct ReferenceCounter
{
    virtual void Dispose();
    virtual void DeleteThis();
    long countAndFlags;

    void Release()
    {
        if ((_InterlockedDecrement(&countAndFlags) & 0x3ff) == 0)
            DeleteThis();
    }
};

struct ObjectReference
{
    void* operations;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t formType;
    uint8_t formState;
    uint32_t changeFlags;
    ReferenceCounter lifetime;
};

struct ReferenceHandle
{
    uint32_t value;
};

struct PlayerCharacter
{
    ReferenceHandle GrabbedReference() const
    {
        return *reinterpret_cast<const ReferenceHandle*>(reinterpret_cast<const uint8_t*>(this) + 0xb5c);
    }
};

extern PlayerCharacter* DAT_145aa4388;
extern ConsoleLogger* DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

bool FUN_14000ac90(const ReferenceHandle* handle, ObjectReference** reference);
void FUN_1404e4400(const uint32_t* formId, uint32_t* result);
void FUN_141262e90(ConsoleLogger* logger, const char* format, ...);

bool FUN_1405075d0(const ScriptParameters* parameters, const uint8_t* bytecode, ObjectReference* subject,
    ObjectReference* container, Script* script, ScriptLocals* locals, uint32_t* result)
{
    *result = 0;
    uint32_t formId = 0;
    ReferenceHandle handle = DAT_145aa4388->GrabbedReference();
    ObjectReference* grabbed = 0;
    FUN_14000ac90(&handle, &grabbed);
    ObjectReference* reference = grabbed;
    if (reference)
    {
        formId = reference->formId;
        FUN_1404e4400(&formId, result);
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetPlayerGrabbedRef >> (%08x)", formId);
    if (reference)
        reference->lifetime.Release();
    return true;
}
}   // namespace f4m_1405075d0

// @f4 0x1405076a0
namespace f4m_1405076a0 {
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

// The IsPlayerGrabbedRef condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404c7320(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsPlayerGrabbedRef", opcode 0x11cf; this is the command's execute function, named the way the modding
// community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates IsPlayerGrabbedRef on the calling reference with them.
bool Cmd_IsPlayerGrabbedRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404c7320(params, first, NULL, result);
}
}   // namespace f4m_1405076a0

// @f4 0x140507a60
namespace f4m_140507a60 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

void FUN_141b26070(uint32_t motor, float strength, float seconds);  // runs one controller rumble motor

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetRumble" (help "Creates rumble in the controller (left motor) (right motor) (duration)"), opcode
// 0x11f9; this is the command's execute function, named the way the modding community names command handlers
// (Cmd_<command>_Execute).
// Runs the left (0) and right (1) rumble motors at the given strengths for the given time.
bool Cmd_SetRumble_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                           TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                           uint32_t& offset)
{
    float left = 0.0f;
    float right = 0.0f;
    float seconds = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &left, &right, &seconds)) {
        return false;
    }
    FUN_141b26070(0, left, seconds);
    FUN_141b26070(1, right, seconds);
    return true;
}
}   // namespace f4m_140507a60

// @f4 0x140507c40
namespace f4m_140507c40 {
struct CallFrame140507c40 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140507c40* control, const void* input);
uintptr_t FUN_1404c72a0(CallFrame140507c40* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140507c40(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140507c40 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404c72a0(&control, 0, 0, extra);
}
}   // namespace f4m_140507c40

// @f4 0x140507c80
namespace f4m_140507c80 {
extern "C" {
    void FUN_14013d230(void* param1);
}

bool FUN_140507c80(void* param1, void* param2, void* param3) {
    FUN_14013d230(param3);
    return true;
}
}   // namespace f4m_140507c80

// @f4 0x140507ca0
namespace f4m_140507ca0 {
struct CallFrame140507ca0 { uintptr_t storage[14]; };
void FUN_14072a7d0(CallFrame140507ca0* control, const void* input);
uintptr_t FUN_1404d09a0(CallFrame140507ca0* control, uint32_t flags, uint32_t mode, void* extra);

uintptr_t FUN_140507ca0(void*, void*, const void* input, void*, void*, void*, void* extra)
{
    CallFrame140507ca0 control;
    FUN_14072a7d0(&control, input);
    return FUN_1404d09a0(&control, 0, 0, extra);
}
}   // namespace f4m_140507ca0

// @f4 0x140507ce0
namespace f4m_140507ce0 {
extern "C" bool FUN_1404e37d0(void*, void*, void*, void*, void*, void*, void*, int*);
extern "C" void FUN_14072a7d0(void*, void*);
extern "C" bool FUN_1404c7290(void*, int64_t, int, void*);

// src: reasoned name
bool FUN_140507ce0(void* a, void* b, void* c, void* d,
                   void* e, void* f, void* g, void* h)
{
    int32_t count = 1;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &count))
        return false;

    char obj[0x68];
    FUN_14072a7d0(obj, c);
    return FUN_1404c7290(obj, count, 0, g);
}
}   // namespace f4m_140507ce0

// @f4 0x140507d70
namespace f4m_140507d70 {
struct CheckedObject
{
	void FUN_1405d76e0();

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
	uint64_t unk68;
	uint64_t unk70;
	uint64_t unk78;
	uint64_t unk80;
	uint64_t unk88;
	uint64_t unk90;
	uint64_t unk98;
	uint64_t unkA0;
	uint64_t unkA8;
	uint64_t unkB0;
	uint64_t unkB8;
	uint64_t unkC0;
	uint64_t unkC8;
	uint64_t unkD0;
	uint64_t unkD8;
	uint64_t unkE0;
	uint64_t unkE8;
	uint32_t unkF0;
	uint16_t flags;
};

struct StateManager
{
	void FUN_1407f9480(CheckedObject* a_object);
	void FUN_1407f9570(CheckedObject* a_object);
};

extern StateManager* DAT_1458d0778;

bool FUN_1404e37d0(void* a_paramInfo, void* a_scriptData, void* a_opcodeOffset, void* a_thisObj,
                   void* a_containingObj, void* a_scriptObj, void* a_locals, CheckedObject** a_object);

// Parses an object parameter, refreshes it, and notifies the state manager when its current and wanted flags differ.
// src: reasoned
bool ExecuteSyncObjectStateCommand(void* a_paramInfo, void* a_scriptData, void* a_thisObj, void* a_containingObj,
                                   void* a_scriptObj, void* a_locals, void* a_result, void* a_opcodeOffset)
{
	CheckedObject* object = 0;
	if (!FUN_1404e37d0(a_paramInfo, a_scriptData, a_opcodeOffset, a_thisObj, a_containingObj, a_scriptObj, a_locals,
	                   &object))
		return false;
	if (object) {
		object->FUN_1405d76e0();
		bool wanted = (object->flags & 0x10) != 0;
		bool current = (object->flags & 1) != 0;
		if (current != wanted) {
			if (wanted)
				DAT_1458d0778->FUN_1407f9480(object);
			else
				DAT_1458d0778->FUN_1407f9570(object);
		}
	}
	return true;
}
}   // namespace f4m_140507d70

// @f4 0x140507e20
namespace f4m_140507e20 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: TESQuest (virtuals up to AddChange)
class TESQuest {
public:
    virtual ~TESQuest();
    virtual void vf008(); virtual void vf010(); virtual void vf018(); virtual void vf020();
    virtual void vf028(); virtual void vf030(); virtual void vf038(); virtual void vf040();
    virtual void vf048(); virtual void vf050(); virtual void vf058(); virtual void vf060();
    virtual void AddChange(uint32_t changeFlags);   // 68

    uint8_t pad08[0xf0 - 0x08];
    float m_questDelay;                 // f0
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetQuestDelay)
bool Cmd_SetQuestDelay_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest = 0;
    float delay = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &delay))
        return false;
    if (quest) {
        quest->m_questDelay = delay;
        quest->AddChange(4);
    }
    return true;
}
}   // namespace f4m_140507e20

// @f4 0x140507ec0
namespace f4m_140507ec0 {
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

// The GetThreatRatio condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404c7160(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetThreatRatio" (reference function), opcode 0x11dd; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Actor) and evaluates GetThreatRatio on the calling reference with them.
bool Cmd_GetThreatRatio_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    Actor* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404c7160(params, first, NULL, result);
}
}   // namespace f4m_140507ec0

// @f4 0x140507f60
namespace f4m_140507f60 {
struct Localm18;

struct Localm18
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

extern unsigned __int64 DAT_145ac64f0;
unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, void*);
void FUN_140d583f0(unsigned __int64, unsigned int, unsigned __int64, unsigned __int64, unsigned int);

unsigned char FUN_140507f60(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u8 = 0;
	kLocalm18.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm18.u8, &kLocalm18);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	FUN_140d583f0(DAT_145ac64f0, 0x11de, auiArg2, kLocalm18.u8, kLocalm18.u0);
	return 1;
}
}   // namespace f4m_140507f60

// @f4 0x140507ff0
namespace f4m_140507ff0 {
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

// The GetIsUsedItemEquipType condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404c7090(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsUsedItemEquipType" (reference function), opcode 0x11df; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (EquipType) and evaluates GetIsUsedItemEquipType on the calling reference with them.
bool Cmd_GetIsUsedItemEquipType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404c7090(params, first, NULL, result);
}
}   // namespace f4m_140507ff0
