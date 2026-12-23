// src/f4staging/f4blk_1404f0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "TESObjectREFR.h"

// @f4 0x1404fd000
namespace f4m_1404fd000 {
struct Local_1404fcb30_1404fd000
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

void FUN_14072a7d0(Local_1404fcb30_1404fd000* self, void* source);
bool FUN_1404cc190(Local_1404fcb30_1404fd000* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd000(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd000 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cc190(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd000

// @f4 0x1404fd050
namespace f4m_1404fd050 {
struct Localm88;

struct Member10_Localm88
{
	char data[0x8];
};

struct Localm88
{
	int u0;
	char pad04[0xc];
	Member10_Localm88 k10;
	char pad18[0x68];
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
void FUN_14072a7d0(void*, unsigned __int64);
unsigned char FUN_1404cc2c0(void*, unsigned __int64, unsigned int, unsigned __int64);

unsigned char FUN_1404fd050(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, unsigned __int64 auiArg6, unsigned __int64 auiArg7)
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
	FUN_14072a7d0(&kLocalm88.k10, auiArg2);
	unsigned char r2 = FUN_1404cc2c0(&kLocalm88.k10, kLocalm88.u0, 0, auiArg6);
	return (unsigned char)r2;
	}
	return 1;
}
}   // namespace f4m_1404fd050

// @f4 0x1404fd0f0
namespace f4m_1404fd0f0 {
// Script::GetCurrentAIPackageFunction  // src: PDB 1.10.155

struct TESObjectREFR;
struct Script;
struct ScriptLocals;

struct ConditionCheckParams
{
    TESObjectREFR* pActionRef;
    TESObjectREFR* pTargetRef;
    const void* pScopeQuest;
    const void* pScopeEvent;
    void* pScopeActor;
    const void* pRunningPackageData;
    void* pObjectTemplateItem;
    const void* pExtraForms[5];
    uint32_t uiExtraFormCount;
    bool bOutDispFailure;
};

extern "C" ConditionCheckParams* __fastcall FUN_14072a7d0(ConditionCheckParams* apParams,
    TESObjectREFR* apRefObject);

extern "C" char __fastcall FUN_1404cc390(ConditionCheckParams* apParams, void* apUnk1,
    void* apUnk2, float* afReturnValue);

char __fastcall FUN_1404fd0f0(const void* apParameters, const char* apCompiledParams,
    TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript,
    ScriptLocals* apScriptLocals, float* afReturnValue)
{
    char result;

    if (apRefObject)
    {
        ConditionCheckParams kdata;
        FUN_14072a7d0(&kdata, apRefObject);
        result = FUN_1404cc390(&kdata, nullptr, nullptr, afReturnValue);
    }
    else
    {
        result = 1;
    }
    return result;
}
}   // namespace f4m_1404fd0f0

// @f4 0x1404fd140
namespace f4m_1404fd140 {
struct Local_1404fcb30_1404fd140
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

void FUN_14072a7d0(Local_1404fcb30_1404fd140* self, void* source);
bool FUN_1404cc600(Local_1404fcb30_1404fd140* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd140(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd140 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cc600(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd140

// @f4 0x1404fd190
namespace f4m_1404fd190 {
struct Local_1404fcb30_1404fd190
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

void FUN_14072a7d0(Local_1404fcb30_1404fd190* self, void* source);
bool FUN_1404cc680(Local_1404fcb30_1404fd190* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd190(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd190 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cc680(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd190

// @f4 0x1404fd1e0
namespace f4m_1404fd1e0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
bool FUN_1404cc930(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1404fd1e0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    if (source == nullptr)
        return false;
    LocalState state;
    FUN_14072a7d0(&state, source);
    return FUN_1404cc930(&state, 0, 0, value);
}
}   // namespace f4m_1404fd1e0

// @f4 0x1404fd230
namespace f4m_1404fd230 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d8040(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fd230(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d8040(&state, 0, 0, value);
}
}   // namespace f4m_1404fd230

// @f4 0x1404fd270
namespace f4m_1404fd270 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d80b0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fd270(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d80b0(&state, 0, 0, value);
}
}   // namespace f4m_1404fd270

// @f4 0x1404fd2b0
namespace f4m_1404fd2b0 {
struct ScriptVM;
struct StackFrame;
struct ScriptObject;
struct CallTarget;
struct CallArgs;
struct CallResult;
struct CreatedObject;

bool FUN_1404e37d0(ScriptVM* vm, StackFrame* frame, CallTarget* target, ScriptObject* object, CallArgs* args,
                   CallResult* result, void* callback, CreatedObject** created);
void FUN_1405d69b0(CreatedObject* created, bool release);

// Dispatches the call; on success releases the object it created, if any.
bool FUN_1404fd2b0(ScriptVM* vm, StackFrame* frame, ScriptObject* object, CallArgs* args, CallResult* result, void* callback,
                   uint32_t flags, CallTarget* target)
{
    CreatedObject* created = 0;
    if (!FUN_1404e37d0(vm, frame, target, object, args, result, callback, &created))
        return false;
    if (created)
        FUN_1405d69b0(created, true);
    return true;
}
}   // namespace f4m_1404fd2b0

// @f4 0x1404fd320
namespace f4m_1404fd320 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: REFR_LOCK (the lock data of a door or container)
struct REFR_LOCK {
    void FUN_1400b7e10(bool locked);    // locks or unlocks

    int8_t m_baseLevel;                 // 00
};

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
    virtual void vf140();
    virtual void SetHasChanged(bool changed);

    REFR_LOCK* FUN_14047fee0();         // the reference's lock
    REFR_LOCK* FUN_14047fd20();         // adds a lock to the reference
    bool FUN_1403f9170(int32_t state);  // whether the reference's open state is this one
    void FUN_140143720(int32_t state, bool snap);  // sets the open state
    void FUN_1403edba0();               // updates the lock's 3D state
    TESObjectREFR* FUN_14047fc20();     // the door on the other side
    const char* FUN_14040bc60();        // the reference's display name
    void FUN_1400e0260(TESObjectREFR* from, bool unlocked);    // copies the lock state from the linked door
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: Lock)
bool Cmd_Lock_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (!thisObj)
        return false;
    int32_t level = 0;
    int32_t linkedDoors = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &level,
            &linkedDoors))
        return false;
    if (thisObj->FUN_1403f9170(4))
        thisObj->FUN_140143720(0, true);
    REFR_LOCK* lock = thisObj->FUN_14047fee0();
    if (!lock)
        lock = thisObj->FUN_14047fd20();
    if (lock) {
        if (level)
            lock->m_baseLevel = (int8_t)level;
        lock->FUN_1400b7e10(true);
        thisObj->FUN_1403edba0();
        if (linkedDoors > 0) {
            TESObjectREFR* door = thisObj->FUN_14047fc20();
            if (door)
                door->FUN_1400e0260(thisObj, false);
        }
        thisObj->SetHasChanged(true);
    }
    if (DAT_146a8c830) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("Locked %s with lock level %d", thisObj->FUN_14040bc60(), level);
    }
    return true;
}
}   // namespace f4m_1404fd320

// @f4 0x1404fd480
namespace f4m_1404fd480 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESForm;

// stand-in: REFR_LOCK (the lock data of a door or container)
struct REFR_LOCK {
    void FUN_1400b7e10(bool locked);    // locks or unlocks
};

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
    virtual void vf140();
    virtual void SetHasChanged(bool changed);

    REFR_LOCK* FUN_14047fee0();         // the reference's lock
    void FUN_1403edba0();               // updates the lock's 3D state
    TESObjectREFR* FUN_14047fc20();     // the door on the other side
    const char* FUN_14040bc60();        // the reference's display name
    void FUN_1400e0260(TESObjectREFR* from, bool unlocked);    // copies the lock state from the linked door
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: UnLock)
bool Cmd_UnLock_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (!thisObj)
        return false;
    int32_t linkedDoors = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &linkedDoors))
        return false;
    REFR_LOCK* lock = thisObj->FUN_14047fee0();
    if (lock) {
        lock->FUN_1400b7e10(false);
        thisObj->FUN_1403edba0();
        if (linkedDoors > 0) {
            TESObjectREFR* door = thisObj->FUN_14047fc20();
            if (door)
                door->FUN_1400e0260(thisObj, true);
        }
        thisObj->SetHasChanged(true);
    }
    if (DAT_146a8c830) {
        ConsoleLog* log = DAT_1458e0ae0;
        log->FUN_141262e90("Unlocked %s ", thisObj->FUN_14040bc60());
    }
    return true;
}
}   // namespace f4m_1404fd480

// @f4 0x1404fd580
namespace f4m_1404fd580 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404cc6e0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: GetCrime)
bool Cmd_GetCrime_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESObjectREFR* criminal = 0;
    int32_t crimeType = -1;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &criminal,
            &crimeType))
        return false;

    if (thisObj) {
        ConditionCheckParams params;
        params.FUN_14072a7d0(thisObj);
        return FUN_1404cc6e0(params, criminal, (void*)(intptr_t)crimeType, result);
    }
    return true;
}
}   // namespace f4m_1404fd580

// @f4 0x1404fd660
namespace f4m_1404fd660 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: the process lists (only the crime query is used here)
class ProcessLists {
public:
    // whether the witness knows of a crime of this type by the criminal against the victim
    bool FUN_140f0a9b0(Actor* victim, Actor* criminal, Actor* witness, uint32_t crimeType, void* param5,
        uint32_t param6);
};

extern ProcessLists* DAT_1458cee98;                 // the process lists singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: GetCrimeKnown)
bool Cmd_GetCrimeKnown_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    uint32_t crimeType = 0;
    Actor* criminal = 0;
    Actor* victim = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &crimeType,
            &criminal, &victim))
        return false;

    ProcessLists* processLists = DAT_1458cee98;
    if (processLists->FUN_140f0a9b0(victim, criminal, dynamic_cast<Actor*>(thisObj), crimeType, 0, 0))
        result = 1.0f;
    return true;
}
}   // namespace f4m_1404fd660

// @f4 0x1404fd770
namespace f4m_1404fd770 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
bool FUN_1404cc7b0(LocalState* state, int mode, int options, uint64_t value);

bool FUN_1404fd770(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    if (source == nullptr)
        return false;
    LocalState state;
    FUN_14072a7d0(&state, source);
    return FUN_1404cc7b0(&state, 0, 0, value);
}
}   // namespace f4m_1404fd770

// @f4 0x1404fd7c0
namespace f4m_1404fd7c0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cc830(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fd7c0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cc830(&state, 0, 0, value);
}
}   // namespace f4m_1404fd7c0

// @f4 0x1404fd800
namespace f4m_1404fd800 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cc8b0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404fd800(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cc8b0(&state, 0, 0, value);
}
}   // namespace f4m_1404fd800

// @f4 0x1404fd840
namespace f4m_1404fd840 {
struct Local_1404fcb30_1404fd840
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

void FUN_14072a7d0(Local_1404fcb30_1404fd840* self, void* source);
bool FUN_1404cc9c0(Local_1404fcb30_1404fd840* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd840(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd840 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cc9c0(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd840

// @f4 0x1404fd890
namespace f4m_1404fd890 {
struct Local_1404fcb30_1404fd890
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

void FUN_14072a7d0(Local_1404fcb30_1404fd890* self, void* source);
bool FUN_1404ccd70(Local_1404fcb30_1404fd890* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd890(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd890 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404ccd70(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd890

// @f4 0x1404fd8e0
namespace f4m_1404fd8e0 {
struct Local_1404fcb30_1404fd8e0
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

void FUN_14072a7d0(Local_1404fcb30_1404fd8e0* self, void* source);
bool FUN_1404cce40(Local_1404fcb30_1404fd8e0* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd8e0(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd8e0 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cce40(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd8e0

// @f4 0x1404fd930
namespace f4m_1404fd930 {
struct Local_1404fcb30_1404fd930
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

void FUN_14072a7d0(Local_1404fcb30_1404fd930* self, void* source);
bool FUN_1404ccec0(Local_1404fcb30_1404fd930* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd930(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd930 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404ccec0(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd930

// @f4 0x1404fd980
namespace f4m_1404fd980 {
struct Temp_1404fd980 { char data[0x68]; };

void FUN_14072a7d0(Temp_1404fd980* out, void* src);
bool FUN_1404ccf50(Temp_1404fd980* temp, uint32_t a, uint32_t b, void* arg);

bool FUN_1404fd980(void* p1, void* p2, void* source, void* p4, void* p5, void* p6, void* arg)
{
    if (source)
    {
        Temp_1404fd980 temp;
        FUN_14072a7d0(&temp, source);
        return FUN_1404ccf50(&temp, 0, 0, arg);
    }
    return true;
}
}   // namespace f4m_1404fd980

// @f4 0x1404fd9d0
namespace f4m_1404fd9d0 {
struct Local_1404fcb30_1404fd9d0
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

void FUN_14072a7d0(Local_1404fcb30_1404fd9d0* self, void* source);
bool FUN_1404ccfe0(Local_1404fcb30_1404fd9d0* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fd9d0(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fd9d0 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404ccfe0(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fd9d0

// @f4 0x1404fda20
namespace f4m_1404fda20 {
struct Local_1404fcb30_1404fda20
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

void FUN_14072a7d0(Local_1404fcb30_1404fda20* self, void* source);
bool FUN_1404cd070(Local_1404fcb30_1404fda20* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fda20(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fda20 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cd070(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fda20

// @f4 0x1404fdb70
namespace f4m_1404fdb70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;

// stand-in: NiAVObject (only the virtual at 0x20 is used here)
class NiAVObject {
public:
    virtual void vf00();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual NiAVObject* vf20();         // 20
};

bool FUN_1403f6520(NiAVObject* object);             // removes the flames attached to a 3D object

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    virtual void vf000();
    virtual void vf008();
    virtual void vf010();
    virtual void vf018();
    virtual void vf020();
    virtual void vf028();
    virtual void vf030();
    virtual void vf038();
    virtual void vf040();
    virtual void vf048();
    virtual void vf050();
    virtual void vf058();
    virtual void vf060();
    virtual void vf068();
    virtual void vf070();
    virtual void vf078();
    virtual void vf080();
    virtual void vf088();
    virtual void vf090();
    virtual void vf098();
    virtual void vf0a0();
    virtual void vf0a8();
    virtual void vf0b0();
    virtual void vf0b8();
    virtual void vf0c0();
    virtual void vf0c8();
    virtual void vf0d0();
    virtual void vf0d8();
    virtual void vf0e0();
    virtual void vf0e8();
    virtual void vf0f0();
    virtual void vf0f8();
    virtual void vf100();
    virtual void vf108();
    virtual void vf110();
    virtual void vf118();
    virtual void vf120();
    virtual void vf128();
    virtual void vf130();
    virtual void vf138();
    virtual void vf140();
    virtual void vf148();
    virtual void vf150();
    virtual void vf158();
    virtual void vf160();
    virtual void vf168();
    virtual void vf170();
    virtual void vf178();
    virtual void vf180();
    virtual void vf188();
    virtual void vf190();
    virtual void vf198();
    virtual void vf1a0();
    virtual void vf1a8();
    virtual void vf1b0();
    virtual void vf1b8();
    virtual void vf1c0();
    virtual void vf1c8();
    virtual void vf1d0();
    virtual void vf1d8();
    virtual void vf1e0();
    virtual void vf1e8();
    virtual void vf1f0();
    virtual void vf1f8();
    virtual void vf200();
    virtual void vf208();
    virtual void vf210();
    virtual void vf218();
    virtual void vf220();
    virtual void vf228();
    virtual void vf230();
    virtual void vf238();
    virtual void vf240();
    virtual void vf248();
    virtual void vf250();
    virtual void vf258();
    virtual void vf260();
    virtual void vf268();
    virtual void vf270();
    virtual void vf278();
    virtual void vf280();
    virtual void vf288();
    virtual void vf290();
    virtual void vf298();
    virtual void vf2a0();
    virtual void vf2a8();
    virtual void vf2b0();
    virtual void vf2b8();
    virtual void vf2c0();
    virtual void vf2c8();
    virtual void vf2d0();
    virtual void vf2d8();
    virtual void vf2e0();
    virtual void vf2e8();
    virtual void vf2f0();
    virtual void vf2f8();
    virtual void vf300();
    virtual void vf308();
    virtual void vf310();
    virtual void vf318();
    virtual void vf320();
    virtual void vf328();
    virtual void vf330();
    virtual void vf338();
    virtual void vf340();
    virtual void vf348();
    virtual void vf350();
    virtual void vf358();
    virtual void vf360();
    virtual void vf368();
    virtual void vf370();
    virtual void vf378();
    virtual void vf380();
    virtual void vf388();
    virtual void vf390();
    virtual void vf398();
    virtual void vf3a0();
    virtual void vf3a8();
    virtual void vf3b0();
    virtual void vf3b8();
    virtual void vf3c0();
    virtual void vf3c8();
    virtual void vf3d0();
    virtual void vf3d8();
    virtual void vf3e0();
    virtual void vf3e8();
    virtual void vf3f0();
    virtual void vf3f8();
    virtual void vf400();
    virtual void vf408();
    virtual void vf410();
    virtual void vf418();
    virtual void vf420();
    virtual void vf428();
    virtual void vf430();
    virtual void vf438();
    virtual void vf440();
    virtual void vf448();
    virtual void vf450();
    virtual void vf458();
    virtual NiAVObject* vf460();        // 460 the current 3D
};

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: RemoveFlames)
bool Cmd_RemoveFlames_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    if (thisObj && thisObj->vf460()) {
        NiAVObject* root = thisObj->vf460();
        if (root)
            result = (float)FUN_1403f6520(root->vf20());
        if (DAT_146a8c830)
            DAT_1458e0ae0->FUN_141262e90("RemoveFlames >> %0.2f", result);
    }
    return true;
}
}   // namespace f4m_1404fdb70

// @f4 0x1404fdc20
namespace f4m_1404fdc20 {
struct Local_1404fcb30_1404fdc20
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

void FUN_14072a7d0(Local_1404fcb30_1404fdc20* self, void* source);
bool FUN_1404cd130(Local_1404fcb30_1404fdc20* self, void* arg1, void* arg2, void* arg3);

bool FUN_1404fdc20(void* vm, unsigned int stackID, void* object, void* arg4, void* arg5, void* arg6, void* arg7)
{
    if (object)
    {
        Local_1404fcb30_1404fdc20 local;
        FUN_14072a7d0(&local, object);
        return FUN_1404cd130(&local, 0, 0, arg7);
    }
    return true;
}
}   // namespace f4m_1404fdc20

// @f4 0x1404fdc70
namespace f4m_1404fdc70 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: the queue of script commands that run later on the main thread
class TaskQueueInterface {
public:
    void FUN_140d583f0(uint32_t opcode, TESObjectREFR* ref, ...);   // queues a script command for the reference
};

extern TaskQueueInterface* DAT_145ac64f0;   // the task queue singleton

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: MoveToMarker)
bool Cmd_MoveToMarker_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* marker = 0;
    float x = 0;
    float y = 0;
    float z = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &marker,
            &x, &y, &z))
        return false;
    if (marker)
        DAT_145ac64f0->FUN_140d583f0(0x109e, thisObj, marker, x, y, z);
    return true;
}
}   // namespace f4m_1404fdc70
