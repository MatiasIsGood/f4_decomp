// src/f4staging/f4blk_1404f0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "Actor.h"

// @f4 0x1404ff060
namespace f4m_1404ff060 {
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
void FUN_1404cd960(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_1404ff060(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
{
	Localm88 kLocalm88;
	kLocalm88.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm88);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	FUN_1404cd960(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return 1;
}
}   // namespace f4m_1404ff060

// @f4 0x1404ff100
namespace f4m_1404ff100 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct ObjectReference;

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode,
                  uint32_t* offset, ObjectReference* reference, ObjectReference* owner,
                  Script* script, ScriptLocals* locals, ...);
void FUN_1405a55c0(ObjectReference* reference, bool disabled, bool update);

bool FUN_1404ff100(const ScriptParameter* parameters, const uint8_t* bytecode,
                  ObjectReference* reference, ObjectReference* owner,
                  Script* script, ScriptLocals* locals, double* result, uint32_t* offset)
{
    ObjectReference* target = 0;
    int32_t disabled = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, reference, owner,
                       script, locals, &target, &disabled))
    {
        return false;
    }

    if (target)
    {
        if (disabled)
        {
            FUN_1405a55c0(target, true, true);
        }
        else
        {
            FUN_1405a55c0(target, false, true);
        }
    }
    return true;
}
}   // namespace f4m_1404ff100

// @f4 0x1404ff190
namespace f4m_1404ff190 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;
struct Form;
struct Reference;

struct ConditionContext
{
    Reference* subject;
    void* evaluationState[11];
    uint32_t conditionFlags;
    bool useTarget;
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const uint8_t* bytecode, uint32_t* offset,
    Reference* subject, Reference* parent, Script* script, ScriptLocals* locals, ...);
ConditionContext* FUN_14072a7d0(ConditionContext* context, Reference* subject);
bool FUN_1404cd9e0(ConditionContext* context, Form* faction, void* conditionData, float* result);

bool FUN_1404ff190(const ScriptParameter* parameters, const uint8_t* bytecode, Reference* subject,
    Reference* parent, Script* script, ScriptLocals* locals, float* result, uint32_t* offset)
{
    Form* faction = 0;
    bool extracted = FUN_1404e37d0(parameters, bytecode, offset, subject, parent, script, locals, &faction);
    if (!extracted)
        return extracted;

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    FUN_1404cd9e0(&context, faction, 0, result);
    return true;
}
}   // namespace f4m_1404ff190

// @f4 0x1404ff230
namespace f4m_1404ff230 {
struct Script;
struct ScriptEventList;
struct ScriptParameters;
struct WorldReference;

bool FUN_1404e37d0(const ScriptParameters* parameters, const char* arguments,
                 uint32_t* offset, WorldReference* reference, WorldReference* callingReference,
                 Script* script, ScriptEventList* events, WorldReference** target, uint32_t* enabled);
void FUN_1405a61c0(WorldReference* target, uint32_t flags, bool enabled);

bool FUN_1404ff230(const ScriptParameters* parameters, const char* arguments,
                  WorldReference* reference, WorldReference* callingReference,
                  Script* script, ScriptEventList* events, double*, uint32_t* offset)
{
    WorldReference* target = 0;
    uint32_t enabled = 0;
    if (!FUN_1404e37d0(parameters, arguments, offset, reference, callingReference, script, events, &target, &enabled))
        return false;

    if (target)
    {
        if (enabled)
            FUN_1405a61c0(target, 0x10, true);
        else
            FUN_1405a61c0(target, 0x10, false);
    }
    return true;
}
}   // namespace f4m_1404ff230

// @f4 0x1404ff2c0
namespace f4m_1404ff2c0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cda50(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1404ff2c0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cda50(&state, 0, 0, value);
    return true;
}
}   // namespace f4m_1404ff2c0

// @f4 0x1404ff300
namespace f4m_1404ff300 {
// Runs the check FUN_1404e37d0 and, when it succeeds and a target is given, tells the target whether the check
// reported a non-zero result.

struct CheckTarget
{
	void FUN_140154110(bool a_flag);
};

bool FUN_1404e37d0(void* a_first, void* a_second, void* a_eighth, CheckTarget* a_target, void* a_fourth,
                   void* a_fifth, void* a_sixth, int32_t* a_result);

bool FUN_1404ff300(void* a_first, void* a_second, CheckTarget* a_target, void* a_fourth, void* a_fifth, void* a_sixth,
                   void* a_seventh, void* a_eighth)
{
	int32_t result = 0;
	if (!FUN_1404e37d0(a_first, a_second, a_eighth, a_target, a_fourth, a_fifth, a_sixth, &result))
		return false;
	if (a_target) {
		if (result)
			a_target->FUN_140154110(true);
		else
			a_target->FUN_140154110(false);
	}
	return true;
}
}   // namespace f4m_1404ff300

// @f4 0x1404ff390
namespace f4m_1404ff390 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    TESObjectREFR* FUN_1403f9360();     // the reference's action reference

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

void FUN_1404e4400(uint32_t& formID, float& result);   // stores a form ID as a script reference result

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetActionRef)
bool Cmd_GetActionRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (thisObj && thisObj->FUN_1403f9360()) {
        formID = thisObj->FUN_1403f9360()->m_formID;
        FUN_1404e4400(formID, result);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetActionRef >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff390

// @f4 0x1404ff430
namespace f4m_1404ff430 {
struct ScriptParameters;
struct ScriptBytecode;
struct ScriptContext;
struct ScriptExecutionState;
struct ScriptLog;

struct FormHeader
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t loadFlags;
    uint8_t type;
};

struct ObjectReference
{
    FormHeader form;

    const FormHeader* BaseForm() const
    {
        return *reinterpret_cast<const FormHeader* const*>(
            reinterpret_cast<const unsigned char*>(this) + 0xe0);
    }
};

extern __declspec(thread) uint8_t DAT_146a8c830;
extern ScriptLog* DAT_1458e0ae0;

bool FUN_1403f4da0(const ObjectReference* reference);
bool FUN_14014f1f0(uint8_t formType);
void FUN_1404e4400(const uint32_t* formId, uint32_t* result);
void FUN_141262e90(ScriptLog* log, const char* format, ...);

bool FUN_1404ff430(const ScriptParameters* parameters, ScriptBytecode* bytecode,
                   const ObjectReference* self, const ObjectReference* containingReference,
                   ScriptContext* context, ScriptExecutionState* state, uint32_t* result,
                   uint32_t* instructionOffset)
{
    *result = 0;
    uint32_t formId = 0;
    if (self && (FUN_1403f4da0(self) || !FUN_14014f1f0(self->BaseForm()->type)))
    {
        formId = self->form.formId;
        FUN_1404e4400(&formId, result);
    }

    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetSelf >> (%08x)", formId);
    return true;
}
}   // namespace f4m_1404ff430

// @f4 0x1404ff4d0
namespace f4m_1404ff4d0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

void FUN_1404e4400(uint32_t& formID, float& result);   // stores a form ID as a script reference result

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetContainer)
bool Cmd_GetContainer_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (thisObj && containingObj) {
        formID = containingObj->iFormID;
        FUN_1404e4400(formID, result);
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetContainer >>(%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff4d0

// @f4 0x1404ff550
namespace f4m_1404ff550 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ActorHandle
struct ActorHandle {
    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t pad08[0x14 - 0x08];
    uint32_t m_formID;                  // 14
    uint8_t pad18[0x20 - 0x18];
    BSHandleRefObject m_handleRefObject;    // 20
};

class Actor;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    uint8_t pad30[0x380 - 0x30];
    ActorHandle m_combatTarget;         // 380
};

bool FUN_140023870(const ActorHandle& handle, Actor*& actor);    // looks up an actor by handle (adds a reference)

// looks up the actor a handle stands for; the caller releases it
inline Actor* LookupActor(const ActorHandle& handle)
{
    Actor* actor = 0;
    FUN_140023870(handle, actor);
    return actor;
}

void FUN_1404e4400(const uint32_t& formID, float& result);  // stores a form ID as a script result

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetCombatTarget)
bool Cmd_GetCombatTarget_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    uint32_t formID = 0;
    if (actor) {
        ActorHandle handle = actor->m_combatTarget;
        Actor* target = LookupActor(handle);
        if (target) {
            formID = target->m_formID;
            FUN_1404e4400(formID, result);
            target->m_handleRefObject.DecRefHandle();
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetCombatTarget >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff550

// @f4 0x1404ff640
namespace f4m_1404ff640 {
extern __declspec(thread) bool DAT_146a8c830;

struct Log1404ff640;
extern Log1404ff640* DAT_1458e0ae0;

// src: RTTI
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();

    uint8_t unk08[0xc];
    uint32_t formID;
    uint8_t unk18[0x8];
    struct HandleRef {
        virtual ~HandleRef();
        virtual void DeleteThis();

        volatile long refCount;
    } handleRef;
};

void* FUN_140d7f750(Actor* actor, uint32_t* handle);
void FUN_14000ac90(void* handle, TESObjectREFR** reference);
void FUN_1404e4400(const uint32_t* source, uint32_t* destination);
void FUN_141262e90(Log1404ff640* log, const char* format, ...);

// Papyrus GetPackageTarget: the form id of the actor's current package target, 0 if none.
bool FUN_1404ff640(void* vm, void* stackId, TESObjectREFR* self, void* arg4, void* arg5, void* arg6, uint32_t* result)
{
    *result = 0;
    Actor* actor = dynamic_cast<Actor*>(self);
    uint32_t formID = 0;
    if (actor) {
        uint32_t handle;
        void* targetHandle = FUN_140d7f750(actor, &handle);
        TESObjectREFR* lookup = nullptr;
        FUN_14000ac90(targetHandle, &lookup);
        TESObjectREFR* target = lookup;
        if (target) {
            formID = target->formID;
            FUN_1404e4400(&formID, result);
            TESObjectREFR::HandleRef* handleRef = &target->handleRef;
            if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
                handleRef->DeleteThis();
        }
    }
    if (DAT_146a8c830)
        FUN_141262e90(DAT_1458e0ae0, "GetPackageTarget >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff640

// @f4 0x1404ff730
namespace f4m_1404ff730 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: ObjectRefHandle (returned by value)
struct ObjectRefHandle {
    ObjectRefHandle(const ObjectRefHandle& other);

    uint32_t m_handle;                  // 00
};

// stand-in: BSHandleRefObject (the refcount of a reference)
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();          // 08

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long m_refCount;           // 08
};

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    ObjectRefHandle FUN_140481b10();    // the handle of the enable state parent

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
    uint8_t pad18[0x20 - 0x18];
    BSHandleRefObject m_handleRefObject;    // 20
};

bool FUN_14000ac90(const ObjectRefHandle& handle, TESObjectREFR*& ref);  // looks up a reference by handle (adds a reference)

// looks up the reference a handle stands for; the caller releases it
inline TESObjectREFR* LookupReference(const ObjectRefHandle& handle)
{
    TESObjectREFR* ref = 0;
    FUN_14000ac90(handle, ref);
    return ref;
}

void FUN_1404e4400(const uint32_t& formID, float& result);  // stores a form ID as a script result

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetParentRef)
bool Cmd_GetParentRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t formID = 0;
    if (thisObj && thisObj->FUN_140481b10().m_handle != 0) {
        TESObjectREFR* parent = LookupReference(thisObj->FUN_140481b10());
        if (parent) {
            formID = parent->m_formID;
            FUN_1404e4400(formID, result);
            parent->m_handleRefObject.DecRefHandle();
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetParentRef >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff730

// @f4 0x1404ff810
namespace f4m_1404ff810 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class BGSKeyword;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404d68a0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: HasLinkedRef)
bool Cmd_HasLinkedRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    BGSKeyword* keyword = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &keyword))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404d68a0(params, keyword, 0, result);
}
}   // namespace f4m_1404ff810

// @f4 0x1404ff8c0
namespace f4m_1404ff8c0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class BGSKeyword;

// stand-in: TESObjectREFR (only the form ID and the linked reference are used here)
class TESObjectREFR {
public:
    TESObjectREFR* GetLinkedRef(BGSKeyword* keyword);

    uint8_t pad00[0x14];
    uint32_t m_formID;                  // 14
};

void FUN_1404e4400(uint32_t& formID, float& result);   // stores a form ID as a script reference result

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetLinkedRef)
bool Cmd_GetLinkedRef_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    BGSKeyword* keyword = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &keyword))
        return false;
    uint32_t formID = 0;
    if (thisObj) {
        TESObjectREFR* linked = thisObj->GetLinkedRef(keyword);
        if (linked) {
            formID = linked->m_formID;
            FUN_1404e4400(formID, result);
        }
    }
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetLinkedRef >> (%08x)", formID);
    return true;
}
}   // namespace f4m_1404ff8c0

// @f4 0x1404ff9b0
namespace f4m_1404ff9b0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetForceRun() const { return (m_boolFlags >> 29) & 1; }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetForceRun)
bool Cmd_GetForceRun_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->GetForceRun())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetForceRun >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ff9b0

// @f4 0x1404ffa50
namespace f4m_1404ffa50 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetForceRun(bool forceRun)
    {
        if (forceRun)
            m_boolFlags |= 0x20000000;
        else
            m_boolFlags &= ~0x20000000;
    }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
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

// src: string in the executable (console command table: SetForceRun)
bool Cmd_SetForceRun_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        result = 1.0f;
        uint32_t forceRun = 0;
        if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &forceRun))
            return false;
        actor->SetForceRun(forceRun != 0);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("SetForceRun >> %i", forceRun);
    }
    return true;
}
}   // namespace f4m_1404ffa50

// @f4 0x1404ffb70
namespace f4m_1404ffb70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    bool GetForceSneak() const { return (m_boolFlags >> 30) & 1; }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: GetForceSneak)
bool Cmd_GetForceSneak_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && actor->GetForceSneak())
        result = 1.0f;
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("GetForceSneak >> %0.2f", result);
    return true;
}
}   // namespace f4m_1404ffb70

// @f4 0x1404ffc10
namespace f4m_1404ffc10 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: TESObjectREFR (polymorphic, RTTI name used by dynamic_cast)
class TESObjectREFR {
public:
    virtual ~TESObjectREFR();
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void SetForceSneak(bool forceSneak)
    {
        if (forceSneak)
            m_boolFlags |= 0x40000000;
        else
            m_boolFlags &= ~0x40000000;
    }

    uint8_t pad08[0x130 - 0x08];
    uint32_t m_boolFlags;               // 130 (bit 29: force run, bit 30: force sneak)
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

// src: string in the executable (console command table: SetForceSneak)
bool Cmd_SetForceSneak_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor) {
        result = 1.0f;
        uint32_t forceSneak = 0;
        if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &forceSneak))
            return false;
        actor->SetForceSneak(forceSneak != 0);
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("SetForceSneak >> %i", forceSneak);
    }
    return true;
}
}   // namespace f4m_1404ffc10

// @f4 0x1404ffd30
namespace f4m_1404ffd30 {
// The global settings object.  src: reasoned name
extern "C" void* DAT_145aa4388;

// Reads the object's current index.  src: reasoned name
extern "C" unsigned short FUN_140d79e90(void* aObject);

// Applies the new index to the object.  src: reasoned name
extern "C" void FUN_140ea1b30(void* aObject, unsigned short aIndex);

// Advances the object's index.
// src: reasoned name
bool FUN_1404ffd30()
{
    void* obj = DAT_145aa4388;
    if (obj != NULL)
    {
        unsigned short index = FUN_140d79e90(obj);
        FUN_140ea1b30(obj, index + 1);
    }

    return true;
}
}   // namespace f4m_1404ffd30

// @f4 0x1404ffd70
namespace f4m_1404ffd70 {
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
    bool FUN_1404cdac0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404ffd70(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cdac0(found, 0, context);
}
}   // namespace f4m_1404ffd70

// @f4 0x1404ffe10
namespace f4m_1404ffe10 {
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
    bool FUN_1404cdbc0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404ffe10(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cdbc0(found, 0, context);
}
}   // namespace f4m_1404ffe10

// @f4 0x1404ffeb0
namespace f4m_1404ffeb0 {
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
    bool FUN_1404cdc70(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404ffeb0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cdc70(found, 0, context);
}
}   // namespace f4m_1404ffeb0

// @f4 0x1404fff50
namespace f4m_1404fff50 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cdd00(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fff50(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cdd00(&state, 0, 0, value);
}
}   // namespace f4m_1404fff50

// @f4 0x1404fff90
namespace f4m_1404fff90 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cdd70(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fff90(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cdd70(&state, 0, 0, value);
}
}   // namespace f4m_1404fff90

// @f4 0x1404fffd0
namespace f4m_1404fffd0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cddf0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fffd0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cddf0(&state, 0, 0, value);
}
}   // namespace f4m_1404fffd0
