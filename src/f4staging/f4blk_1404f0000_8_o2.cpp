// src/f4staging/f4blk_1404f0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "BSTSingletonSDM.h"
#include "SCRIPT_PARAMETER.h"
#include "ScriptLocals.h"
#include "TESForm.h"

// @f4 0x1404f8020
namespace f4m_1404f8020 {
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
    bool FUN_1404c92c0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f8020(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c92c0(found, 0, context);
}
}   // namespace f4m_1404f8020

// @f4 0x1404f80c0
namespace f4m_1404f80c0 {
// Request block filled in place by FUN_14072a7d0 (source pointer, then cleared state).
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
    bool FUN_1404c93c0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f80c0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c93c0(found, 0, context);
}
}   // namespace f4m_1404f80c0

// @f4 0x1404f8160
namespace f4m_1404f8160 {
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
    bool FUN_1404c94e0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f8160(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c94e0(found, 0, context);
}
}   // namespace f4m_1404f8160

// @f4 0x1404f8200
namespace f4m_1404f8200 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9600(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8200(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9600(&state, 0, 0, value);
}
}   // namespace f4m_1404f8200

// @f4 0x1404f8240
namespace f4m_1404f8240 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void FUN_14072a720();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404c9600(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetTalkedToPCParam)

// src: string in the executable (console command table: GetTalkedToPCParam)
bool Cmd_GetTalkedToPCParam_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* ref = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &ref))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a720();
    return FUN_1404c9600(params, ref, 0, result);
}
}   // namespace f4m_1404f8240

// @f4 0x1404f82d0
namespace f4m_1404f82d0 {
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
    bool FUN_1404c98e0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f82d0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c98e0(found, 0, context);
}
}   // namespace f4m_1404f82d0

// @f4 0x1404f8370
namespace f4m_1404f8370 {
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
    bool FUN_1404c9970(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f8370(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c9970(found, 0, context);
}
}   // namespace f4m_1404f8370

// @f4 0x1404f8410
namespace f4m_1404f8410 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ca0b0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8410(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ca0b0(&state, 0, 0, value);
}
}   // namespace f4m_1404f8410

// @f4 0x1404f8450
namespace f4m_1404f8450 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ca190(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8450(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ca190(&state, 0, 0, value);
}
}   // namespace f4m_1404f8450

// @f4 0x1404f8490
namespace f4m_1404f8490 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class Actor;

// stand-in: TESObjectREFR
class TESObjectREFR {
public:
    Actor* AsActor() { return m_formType == 0x41 ? (Actor*)this : 0; }

    uint8_t pad00[0x1a];
    uint8_t m_formType;                 // 1a
};

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140dfcab0(bool noRecovery);    // sets whether the actor recovers from bleedout
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetNoBleedoutRecovery)
bool Cmd_SetNoBleedoutRecovery_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    Actor* actor = thisObj ? thisObj->AsActor() : 0;
    int32_t noRecovery = 0;
    if (actor && FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals,
            &noRecovery)) {
        actor->FUN_140dfcab0(noRecovery != 0);
        return true;
    }
    return false;
}
}   // namespace f4m_1404f8490

// @f4 0x1404f8510
namespace f4m_1404f8510 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ca240(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8510(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ca240(&state, 0, 0, value);
}
}   // namespace f4m_1404f8510

// @f4 0x1404f8550
namespace f4m_1404f8550 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ca300(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8550(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ca300(&state, 0, 0, value);
}
}   // namespace f4m_1404f8550

// @f4 0x1404f8590
namespace f4m_1404f8590 {
struct StringData_1404f8590 {
    uint8_t unk00[26];
    uint8_t terminator;
};

void* FUN_140d7ed10(StringData_1404f8590* string);
void FUN_140d85010(StringData_1404f8590* string, uint8_t flag, void* value);

bool FUN_1404f8590(void* arg0, void* arg1, StringData_1404f8590* string)
{
    if (string != 0) {
        StringData_1404f8590* target = (string->terminator == 'A') ? string : 0;
        if (target != 0) {
            void* value = FUN_140d7ed10(target);
            FUN_140d85010(target, 1, value);
        }
    }
    return true;
}
}   // namespace f4m_1404f8590

// @f4 0x1404f85e0
namespace f4m_1404f85e0 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void FUN_14072a720();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404d5bd0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (IsCasting)

// stand-in: the console log
class ConsoleLog {
public:
    void FUN_141262e90(const char* format, ...);    // prints a line to the console
};

extern ConsoleLog* DAT_1458e0ae0;                   // the console log singleton
extern __declspec(thread) bool DAT_146a8c830;       // set while a console command runs on this thread

// src: string in the executable (console command table: IsCasting)
bool Cmd_IsCasting_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    const bool casting = FUN_1404d5bd0(params, locals, 0, result);
    if (DAT_146a8c830)
        DAT_1458e0ae0->FUN_141262e90("Actor %s casting.", casting ? "is" : "is not");
    return casting;
}
}   // namespace f4m_1404f85e0

// @f4 0x1404f8670
namespace f4m_1404f8670 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7200(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8670(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7200(&state, 0, 0, value);
}
}   // namespace f4m_1404f8670

// @f4 0x1404f86b0
namespace f4m_1404f86b0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7f20(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f86b0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7f20(&state, 0, 0, value);
}
}   // namespace f4m_1404f86b0

// @f4 0x1404f86f0
namespace f4m_1404f86f0 {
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
    bool FUN_1404c99e0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f86f0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c99e0(found, 0, context);
}
}   // namespace f4m_1404f86f0

// @f4 0x1404f8790
namespace f4m_1404f8790 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;
class TESQuest;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404c9a60(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetStageDone)

// src: string in the executable (console command table: GetStageDone)
bool Cmd_GetStageDone_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESQuest* quest = 0;
    int32_t stage = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &quest, &stage))
        return false;

    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404c9a60(params, quest, (void*)(intptr_t)stage, result);
}
}   // namespace f4m_1404f8790

// @f4 0x1404f8830
namespace f4m_1404f8830 {
struct Localm10;
struct Type1_0;
struct Localm18;

struct Localm10
{
	Type1_0* p0;
};

struct Type1_0
{
	char pad00[0xf8];
	unsigned int uf8;
};

struct Localm18
{
	unsigned char u0;
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*);
unsigned __int64 FUN_1405d70c0(Type1_0*, void*, unsigned char);

unsigned char FUN_1404f8830(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	Localm10 kLocalm10;
	kLocalm10.p0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm10);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	Type1_0* v0 = (Type1_0*)kLocalm10.p0;
	unsigned __int64 v2;
	v2 = r0;
	if (v0)
	{
	unsigned __int64 v1;
	v1 = r0;
	if (v0->uf8 == 0xffffffff)
	{
	kLocalm18.u0 = 0;
	unsigned __int64 r1 = FUN_1405d70c0(v0, &kLocalm18, 1);
	v1 = r1;
	}
	v2 = v1;
	}
	return 1;
}
}   // namespace f4m_1404f8830

// @f4 0x1404f88c0
namespace f4m_1404f88c0 {
struct ScriptParameter;
struct Script;
struct ScriptLocals;

struct ObjectReference
{
    bool NeedsUpdate() const
    {
        const size_t updateFlagsOffset = 0xf4;
        const uint8_t* record = reinterpret_cast<const uint8_t*>(this);
        return (record[updateFlagsOffset] & 1) != 0;
    }
};

bool FUN_1404e37d0(const ScriptParameter* parameters, const char* bytecode, uint32_t* offset,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, ObjectReference** target);
void FUN_1405d65c0(ObjectReference* target, bool needsUpdate);

bool FUN_1404f88c0(const ScriptParameter* parameters, const char* bytecode,
                   ObjectReference* subject, ObjectReference* container, Script* script,
                   ScriptLocals* locals, double*, uint32_t* offset)
{
    ObjectReference* target = 0;
    if (!FUN_1404e37d0(parameters, bytecode, offset, subject, container, script, locals, &target))
        return false;

    if (target && target->NeedsUpdate())
        FUN_1405d65c0(target, false);
    return true;
}
}   // namespace f4m_1404f88c0

// @f4 0x1404f8940
namespace f4m_1404f8940 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class TESObjectREFR;
class BSFixedString;

// echo script results to the console (per thread)
extern __declspec(thread) bool DAT_146a8c830;

class ConsoleLog
{
public:
    void PrintLine(const char* apFormat, ...);
};

extern ConsoleLog* DAT_1458e0ae0;

// "SetStage ignored - please start the game or go into a cell first"
extern const char DAT_142c9ab10[];

// set once a game is running (a save loaded or a cell entered)
extern bool DAT_145aa425c;

class TESQuest
{
public:
    char pad00[0xf4];
    uint8_t ucFlags;      // +0xf4, bit 0: start game enabled
    char padf5[3];
    int32_t iInstanceID;  // +0xf8
};

namespace REFREventCallbacks
{
    class IEventCallback
    {
    public:
        virtual ~IEventCallback();
        volatile long lRefCount;
    };
}

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer()
    {
        T* p = pObject;
        if (p && _InterlockedDecrement((long*)&p->lRefCount) == 0)
            delete p;
    }
    T* pObject;
};

// the std::_Func_base of a BSTThreadScrapFunction<void(BSFixedString&)>
class __declspec(novtable) ScrapFunctionImplBase
{
public:
    virtual ScrapFunctionImplBase* _Copy(void* apWhere);
    virtual ScrapFunctionImplBase* _Move(void* apWhere);
    virtual void _Do_call(BSFixedString& arString);
    virtual const void* _Target_type() const;
    virtual void _Delete_this(bool abDeallocate);
};

// vftable of the _Func_impl holding SetStageFunction's lambda
extern const void* const DAT_142c9bd88[];

template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&)
    {
    }
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t auiCount);
};

// SetStageFunction's lambda (captures nothing)
struct SetStageLambda
{
};

class __declspec(novtable) Lambdafad6a62dFuncImpl : public ScrapFunctionImplBase
{
public:
    Lambdafad6a62dFuncImpl(const SetStageLambda&) { *(const void**)this = DAT_142c9bd88; }
    Lambdafad6a62dFuncImpl(const SetStageLambda&, const BSTThreadScrapSTLAllocator<void>&) { *(const void**)this = DAT_142c9bd88; }
};

template <class F>
class BSTThreadScrapFunction;

template <>
class BSTThreadScrapFunction<void(BSFixedString&)>
{
public:
    template <class _Fx>
    explicit BSTThreadScrapFunction(_Fx _Func)
    {
        _Reset_alloc(_Func, BSTThreadScrapSTLAllocator<void>());
    }
    ~BSTThreadScrapFunction()
    {
        if (_Impl)
            _Impl->_Delete_this(!_Local());
    }
    template <class _Fty, class _Alloc>
    void _Reset_alloc(const _Fty& _Val, _Alloc _Ax)
    {
        _Do_alloc(_Val, _Ax);
    }
    template <class _Fty, class _Alloc>
    void _Do_alloc(const _Fty& _Val, _Alloc _Ax)
    {
        void* _Vptr = 0;
        Lambdafad6a62dFuncImpl* _Ptr = 0;
        if (sizeof(Lambdafad6a62dFuncImpl) <= sizeof(_Space))
        {
            _Vptr = &_Space;
            _Ptr = ::new (_Vptr) Lambdafad6a62dFuncImpl(_Val);
        }
        else
        {
            BSTThreadScrapSTLAllocator<Lambdafad6a62dFuncImpl> _Al = _Ax;
            _Vptr = _Al.allocate(1);
            _Ptr = ::new (_Vptr) Lambdafad6a62dFuncImpl(_Val, _Al);
        }
        _Impl = _Ptr;
    }
    bool _Local() const { return (const void*)_Impl == (const void*)&_Space; }

    union
    {
        void* _Pfnalign;
        char _Alias[24];
    } _Space;
    ScrapFunctionImplBase* _Impl;
};

class GameVM
{
public:
    void SetQuestStage(const TESQuest* apQuest, uint16_t ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& arspCallback, const BSTThreadScrapFunction<void(BSFixedString&)>& arFunctor);
};

extern GameVM* DAT_1458d3308;

class Script
{
public:
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, uint32_t& auiOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool SetStageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) throw();
};

// src: PC_PDB_2019 0x1404f8940
bool Script::SetStageFunction(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, uint32_t& auiOffset) throw()
{
    *(uint32_t*)&afReturnValue = 0;
    TESQuest* pquest = 0;
    int stageIndex = 0;
    if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pquest, &stageIndex))
        return false;
    if (!pquest || (pquest->ucFlags & 1) || pquest->iInstanceID == -1)
    {
        if (!DAT_145aa425c)
        {
            pquest = 0;
            if (DAT_146a8c830)
                DAT_1458e0ae0->PrintLine(DAT_142c9ab10);
        }
        if (pquest)
            DAT_1458d3308->SetQuestStage(pquest, (uint16_t)stageIndex, BSTSmartPointer<REFREventCallbacks::IEventCallback>(), BSTThreadScrapFunction<void(BSFixedString&)>(SetStageLambda()));
    }
    return true;
}
}   // namespace f4m_1404f8940

// @f4 0x1404f8ab0
namespace f4m_1404f8ab0 {
class BGSQuestInstanceText;

// src: RTTI; layout verified from TESGlobal::Load (0x1404df030) and TESGlobal::GetTextForParsedSubTag (0x1404df220).
class TESGlobal : public TESForm
{
public:
    float GetValue() const { return fValue; }

    char* pFormEditorID;          // 0x20 (BSStringT::pData)
    uint16_t sFormEditorIDLen;    // 0x28
    uint16_t sFormEditorIDMaxLen; // 0x2a
    uint32_t pad2C;               // 0x2c
    float fValue;                 // 0x30
};

// src: PC_PDB_2019 0x1405d96c0 (TESQuest::UpdateCurrentInstanceGlobal and TESQuest layout).
class TESQuest : public TESForm
{
public:
    // src: PC_PDB_2019 0x1405d96c0
    bool UpdateCurrentInstanceGlobal(TESGlobal* apGlobal);
    unsigned int GetCurrentInstanceID() const { return uiCurrentInstanceID; }

    unsigned int uiLastVisitorID;                                      // 0x20 (BGSStoryManagerTreeForm)
    unsigned int pad24;                                                // 0x24
    void* pFullNameVftable;                                            // 0x28 (TESFullName / BaseFormComponent)
    BSFixedString cFullName;                                           // 0x30 (TESFullName)
    BSTArray<BGSQuestInstanceText*, BSTArrayHeapAllocator> InstanceDataA; // 0x38
    unsigned int uiCurrentInstanceID;                                  // 0x50
};

// src: PC_PDB_2019 0x141262e90 (ConsoleLog::PrintLine)
class ConsoleLog : public BSTSingletonSDM<ConsoleLog, BSTSingletonSDMOpStaticBuffer>
{
public:
    // src: PC_PDB_2019 0x141262e90
    void PrintLine(const char* apFormat, ...);
    static ConsoleLog* QInstance();
};

extern ConsoleLog* DAT_1458e0ae0;             // src: PC_PDB_2019, ConsoleLog::pinstanceS
extern __declspec(thread) bool DAT_146a8c830; // src: reasoned, per-thread console mode flag

inline ConsoleLog* ConsoleLog::QInstance()
{
    return DAT_1458e0ae0;
}

// src: PC_PDB_2019 0x1404e37d0, 0x1404f8ab0
class Script : public TESForm
{
public:
    // src: PC_PDB_2019 0x1404e37d0
    static bool ParseParameters(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams,
        unsigned int& arOffset, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, ...);
    static bool UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER* apParameters,
        const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
        Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset);
};

// src: PC_PDB_2019 0x1404f8ab0
bool Script::UpdateQuestInstanceGlobalFunction(const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer,
    Script* apScript, ScriptLocals* apScriptLocals, float& arReturnValue, unsigned int& arOffset)
{
    arReturnValue = 0.0f;
    TESQuest* pquest = nullptr;
    TESGlobal* pglobal = nullptr;
    bool bRet = true;
    if (!ParseParameters(apParameters, apCompiledParams, arOffset, apRefObject, apContainer,
            apScript, apScriptLocals, &pquest, &pglobal))
    {
        bRet = false;
    }
    else
    {
        if (pquest && pquest->UpdateCurrentInstanceGlobal(pglobal))
        {
            arReturnValue = 1.0f;
            if (DAT_146a8c830)
            {
                ConsoleLog::QInstance()->PrintLine("%s[%u].%s >> %.02f",
                    pquest->GetFormEditorID(), pquest->GetCurrentInstanceID(),
                    pglobal->GetFormEditorID(), pglobal->GetValue());
            }
        }
        else if (DAT_146a8c830)
        {
            ConsoleLog::QInstance()->PrintLine("UpdateQuestInstanceGlobal >> FAILED");
        }
    }
    return bRet;
}
}   // namespace f4m_1404f8ab0

// @f4 0x1404f8c30
namespace f4m_1404f8c30 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target
    void FUN_14072a720();                           // the constructor: no subject or target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404c9ae0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetFactionRankDifference)

class TESForm;

// src: string in the executable (console command table: GetFactionRankDifference)
bool Cmd_GetFactionRankDifference_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESForm* faction = 0;
    TESObjectREFR* other = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction,
            &other))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404c9ae0(params, faction, other, result);
}
}   // namespace f4m_1404f8c30

// @f4 0x1404f8cd0
namespace f4m_1404f8cd0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9c20(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8cd0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9c20(&state, 0, 0, value);
}
}   // namespace f4m_1404f8cd0

// @f4 0x1404f8d10
namespace f4m_1404f8d10 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9cc0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8d10(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9cc0(&state, 0, 0, value);
}
}   // namespace f4m_1404f8d10

// @f4 0x1404f8d50
namespace f4m_1404f8d50 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9d70(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8d50(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9d70(&state, 0, 0, value);
}
}   // namespace f4m_1404f8d50

// @f4 0x1404f8d90
namespace f4m_1404f8d90 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9e20(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8d90(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9e20(&state, 0, 0, value);
}
}   // namespace f4m_1404f8d90

// @f4 0x1404f8dd0
namespace f4m_1404f8dd0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9ea0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8dd0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9ea0(&state, 0, 0, value);
}
}   // namespace f4m_1404f8dd0

// @f4 0x1404f8e10
namespace f4m_1404f8e10 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9f20(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8e10(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9f20(&state, 0, 0, value);
}
}   // namespace f4m_1404f8e10

// @f4 0x1404f8e50
namespace f4m_1404f8e50 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c9fa0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8e50(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c9fa0(&state, 0, 0, value);
}
}   // namespace f4m_1404f8e50

// @f4 0x1404f8e90
namespace f4m_1404f8e90 {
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
    bool FUN_1404ca010(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f8e90(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404ca010(found, 0, context);
}
}   // namespace f4m_1404f8e90

// @f4 0x1404f8f30
namespace f4m_1404f8f30 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ca510(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8f30(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ca510(&state, 0, 0, value);
}
}   // namespace f4m_1404f8f30

// @f4 0x1404f8f70
namespace f4m_1404f8f70 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404ca5a0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f8f70(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404ca5a0(&state, 0, 0, value);
}
}   // namespace f4m_1404f8f70

// @f4 0x1404f8fb0
namespace f4m_1404f8fb0 {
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
    bool FUN_1404ca600(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f8fb0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404ca600(found, 0, context);
}
}   // namespace f4m_1404f8fb0
