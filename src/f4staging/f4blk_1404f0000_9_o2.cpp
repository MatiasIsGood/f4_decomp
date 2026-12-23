// src/f4staging/f4blk_1404f0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESObjectREFR.h"
#include <stdint.h>

// @f4 0x1404f9050
namespace f4m_1404f9050 {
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
    bool FUN_1404ca7a0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f9050(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404ca7a0(found, 0, context);
}
}   // namespace f4m_1404f9050

// @f4 0x1404f90f0
namespace f4m_1404f90f0 {
struct QueryContext;
struct QueryTarget;
struct QuerySource;
struct QueryResult;
struct QueryFilter;

// Request built from the query source and then executed.
struct QueryRequest
{
    uint64_t header;
    uint64_t source;
    uint64_t arguments[12];
};

bool FUN_1404e37d0(QueryContext* context, QueryTarget* target, void* options, QuerySource* source, void* first,
                   void* second, void* third, QueryResult** result);
void FUN_14072a7d0(QueryRequest* request, QuerySource* source);
bool FUN_1404ca700(QueryRequest* request, QueryResult* result, void* reserved, QueryFilter* filter);

// Resolves the query and, when it succeeds, runs a request for the resolved result.
bool FUN_1404f90f0(QueryContext* context, QueryTarget* target, QuerySource* source, void* first, void* second,
                   void* third, QueryFilter* filter, void* options)
{
    QueryResult* result = 0;
    if (!FUN_1404e37d0(context, target, options, source, first, second, third, &result))
    {
        return false;
    }
    QueryRequest request;
    FUN_14072a7d0(&request, source);
    return FUN_1404ca700(&request, result, 0, filter);
}
}   // namespace f4m_1404f90f0

// @f4 0x1404f9190
namespace f4m_1404f9190 {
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
    bool FUN_1404ca840(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f9190(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404ca840(found, 0, context);
}
}   // namespace f4m_1404f9190

// @f4 0x1404f9230
namespace f4m_1404f9230 {
bool FUN_1404e37d0(void* a, void* b, void* h, void* c, void* d, void* e, void* f, ...);

struct QueryBuilder {
    uint8_t unk00[0x70];
};

void FUN_14072a7d0(QueryBuilder* builder, void* c);
bool FUN_1404ca840(QueryBuilder* builder, void* second, void* first, void* g);

// Runs the lookup and then the query built for c.
bool FUN_1404f9230(void* a, void* b, void* c, void* d, void* e, void* f, void* g, void* h) {
    void* first = 0;
    void* second = 0;
    if (!FUN_1404e37d0(a, b, h, c, d, e, f, &second, &first)) {
        return false;
    }
    QueryBuilder builder;
    FUN_14072a7d0(&builder, c);
    return FUN_1404ca840(&builder, second, first, g);
}
}   // namespace f4m_1404f9230

// @f4 0x1404f92d0
namespace f4m_1404f92d0 {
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
    bool FUN_1404ca8e0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f92d0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404ca8e0(found, 0, context);
}
}   // namespace f4m_1404f92d0

// @f4 0x1404f9370
namespace f4m_1404f9370 {
struct Localm18;

struct Localm18
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

unsigned char FUN_1404e37d0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, void*, void*);
unsigned __int64 FUN_1403b5560(unsigned __int64, unsigned char);

unsigned char FUN_1404f9370(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4, unsigned __int64 auiArg5, void*, unsigned __int64 auiArg7)
{
	Localm18 kLocalm18;
	kLocalm18.u8 = 0;
	kLocalm18.u0 = 0;
	unsigned char r0 = FUN_1404e37d0(auiArg0, auiArg1, auiArg7, auiArg2, auiArg3, auiArg4, auiArg5, &kLocalm18.u8, &kLocalm18);
	if (!(unsigned char)r0)
	{
	return (unsigned char)r0;
	}
	unsigned __int64 v0 = kLocalm18.u8;
	unsigned __int64 v1;
	v1 = r0;
	if (v0)
	{
	unsigned __int64 r1 = FUN_1403b5560(v0, (int)kLocalm18.u0 > 0);
	v1 = r1;
	}
	return 1;
}
}   // namespace f4m_1404f9370

// @f4 0x1404f93f0
namespace f4m_1404f93f0 {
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
    bool FUN_1404ca9b0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f93f0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404ca9b0(found, 0, context);
}
}   // namespace f4m_1404f93f0

// @f4 0x1404f9490
namespace f4m_1404f9490 {
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct TESClass;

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
    unsigned int uiExtraFormCount;
    bool bOutDispFailure;
};

char FUN_1404e37d0(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    unsigned int* auiOffset,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    TESClass** apClass);

void FUN_14072a7d0(ConditionCheckParams* apParams, TESObjectREFR* apRefObject);

char FUN_1404caa60(
    ConditionCheckParams* apParams,
    TESClass* apClass,
    void* apUnused,
    float* afReturnValue);

// Script::GetIsClass  // src: PDB 1.10.155
char FUN_1404f9490(
    const SCRIPT_PARAMETER* apParameters,
    const char* apCompiledParams,
    TESObjectREFR* apRefObject,
    TESObjectREFR* apContainer,
    Script* apScript,
    ScriptLocals* apScriptLocals,
    float* afReturnValue,
    unsigned int* auiOffset)
{
    TESClass* pClass = nullptr;
    ConditionCheckParams checkParams;

    char result = FUN_1404e37d0(
        apParameters, apCompiledParams, auiOffset,
        apRefObject, apContainer, apScript, apScriptLocals, &pClass);
    if (result == 0)
        return result;

    FUN_14072a7d0(&checkParams, apRefObject);
    return FUN_1404caa60(&checkParams, pClass, nullptr, afReturnValue);
}
}   // namespace f4m_1404f9490

// @f4 0x1404f9530
namespace f4m_1404f9530 {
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
    bool FUN_1404cab00(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f9530(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cab00(found, 0, context);
}
}   // namespace f4m_1404f9530

// @f4 0x1404f95d0
namespace f4m_1404f95d0 {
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
bool FUN_1404caba0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsCreatureType)

// src: string in the executable (console command table: GetIsCreatureType)
bool Cmd_GetIsCreatureType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t type = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &type))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404caba0(params, (void*)(intptr_t)type, 0, result);
}
}   // namespace f4m_1404f95d0

// @f4 0x1404f9660
namespace f4m_1404f9660 {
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
bool FUN_1404cac00(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsSex)

// src: string in the executable (console command table: GetIsSex)
bool Cmd_GetIsSex_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    int32_t sex;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &sex))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404cac00(params, (void*)(intptr_t)sex, 0, result);
}
}   // namespace f4m_1404f9660

// @f4 0x1404f96f0
namespace f4m_1404f96f0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cac90(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f96f0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cac90(&state, 0, 0, value);
}
}   // namespace f4m_1404f96f0

// @f4 0x1404f9730
namespace f4m_1404f9730 {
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
    bool FUN_1404cad70(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f9730(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cad70(found, 0, context);
}
}   // namespace f4m_1404f9730

// @f4 0x1404f97d0
namespace f4m_1404f97d0 {
struct ConditionParameters;
struct ObjectReference;
struct ConditionSource;
struct ConditionState;

struct ConditionContext
{
    ObjectReference* subject;
    void* parameters[11];
    uint32_t flags;
    bool swapSubjectAndTarget;
};

ConditionContext* FUN_14072a7d0(ConditionContext* context, ObjectReference* subject);
bool FUN_1404e37d0(const ConditionParameters* parameters, const uint8_t* script,
    uint32_t* cursor, ObjectReference* subject, ConditionSource* source,
    ConditionState* state, ObjectReference** references, ObjectReference** target);
bool FUN_1404cae60(ConditionContext* context, ObjectReference* target,
    uint32_t flags, float* result);

bool FUN_1404f97d0(const ConditionParameters* parameters, const uint8_t* script,
    ObjectReference* subject, ConditionSource* source, ConditionState* state,
    ObjectReference** references, float* result, uint32_t* cursor)
{
    ObjectReference* target = 0;
    const bool extracted = FUN_1404e37d0(parameters, script, cursor, subject, source, state, references, &target);
    if (!extracted)
        return extracted;

    ConditionContext context;
    FUN_14072a7d0(&context, subject);
    return FUN_1404cae60(&context, target, 0, result);
}
}   // namespace f4m_1404f97d0

// @f4 0x1404f9870
namespace f4m_1404f9870 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404cb040(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404f9870(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404cb040(&state, 0, 0, value);
}
}   // namespace f4m_1404f9870

// @f4 0x1404f98b0
namespace f4m_1404f98b0 {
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
    bool FUN_1404cb0c0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f98b0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cb0c0(found, 0, context);
}
}   // namespace f4m_1404f98b0

// @f4 0x1404f9950
namespace f4m_1404f9950 {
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
bool FUN_1404cb190(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition (GetIsUsedItemType)

// src: string in the executable (console command table: GetIsUsedItemType)
bool Cmd_GetIsUsedItemType_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint8_t type;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &type))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404cb190(params, (void*)(uintptr_t)type, 0, result);
}
}   // namespace f4m_1404f9950

// @f4 0x1404f99e0
namespace f4m_1404f99e0 {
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
    bool FUN_1404cd7c0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f99e0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cd7c0(found, 0, context);
}
}   // namespace f4m_1404f99e0

// @f4 0x1404f9a80
namespace f4m_1404f9a80 {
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
    bool FUN_1404cb230(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f9a80(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cb230(found, 0, context);
}
}   // namespace f4m_1404f9a80

// @f4 0x1404f9b20
namespace f4m_1404f9b20 {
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
    bool FUN_1404cb2c0(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f9b20(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cb2c0(found, 0, context);
}
}   // namespace f4m_1404f9b20

// @f4 0x1404f9bc0
namespace f4m_1404f9bc0 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFaction;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140da3ac0(TESFaction* faction, int8_t rank);              // sets the rank, joining if needed
};

extern Actor* DAT_145aa4388;                        // the player

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: SetFactionRank)
bool Cmd_SetFactionRank_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t rank = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &rank))
        return false;

    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && faction)
        actor->FUN_140da3ac0(faction, (int8_t)rank);
    return true;
}
}   // namespace f4m_1404f9bc0

// @f4 0x1404f9c80
namespace f4m_1404f9c80 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESFaction;

// stand-in: Actor
class Actor : public TESObjectREFR {
public:
    void FUN_140da3d60(TESFaction* faction, int8_t change, bool isPlayer);  // changes the rank by an amount
};

extern Actor* DAT_145aa4388;                        // the player

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);

// src: string in the executable (console command table: ModFactionRank)
bool Cmd_ModFactionRank_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESFaction* faction = 0;
    int32_t rank = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &rank))
        return false;

    result = 0;
    Actor* actor = dynamic_cast<Actor*>(thisObj);
    if (actor && faction)
        actor->FUN_140da3d60(faction, (int8_t)rank, actor == DAT_145aa4388);
    return true;
}
}   // namespace f4m_1404f9c80

// @f4 0x1404f9d50
namespace f4m_1404f9d50 {
struct SCRIPT_PARAMETER;
class TESObjectREFR;
class Script;
class ScriptLocals;

// stand-in: TESForm (polymorphic; only the vtable is used here)
class TESForm {
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// stand-in: TESFullName (only the name getter is used here)
class TESFullName {
public:
    virtual ~TESFullName();
    virtual void vf08();
    virtual void vf10();
    virtual void vf18();
    virtual void vf20();
    virtual void vf28();
    virtual void vf30();
    virtual void vf38();
    virtual const char* GetFullName();  // 40
};

// stand-in: TESFaction (its TESFullName follows TESForm)
class TESFaction : public TESForm, public TESFullName {
public:
    int32_t FUN_1405a5970(TESFaction* other);   // the reaction of this faction to another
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

// src: string in the executable (console command table: GetFactionReaction)
bool Cmd_GetFactionReaction_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    result = 0;
    TESFaction* faction = 0;
    TESFaction* other = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &faction, &other))
        return false;
    if (faction && other) {
        const float reaction = (float)faction->FUN_1405a5970(other);
        result = reaction;
        if (DAT_146a8c830) {
            ConsoleLog* log = DAT_1458e0ae0;
            log->FUN_141262e90("%.20s reaction to %.20s is %.1f", faction->GetFullName(), other->GetFullName(), reaction);
        }
    }
    return true;
}
}   // namespace f4m_1404f9d50

// @f4 0x1404f9e90
namespace f4m_1404f9e90 {
// FUN_1404f9e90: asks FUN_1404e37d0 (with seven of the eight arguments) for two objects and a 32-bit value; when it
// answers false, so does this function. Otherwise the result is set to 0 and, when both objects came back,
// FUN_1405a5940 gets them with the value; the answer is then true. The objects are private stand-ins in own words.

class FirstObject;
class SecondObject;

bool FUN_1404e37d0(void* first, void* second, void* eighth, void* third, void* fourth, void* fifth, void* sixth,
                   FirstObject** firstObject, SecondObject** secondObject, uint32_t* value);
void FUN_1405a5940(FirstObject* firstObject, SecondObject* secondObject, uint32_t value);

bool FUN_1404f9e90(void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, float& result,
                   void* eighth)
{
    FirstObject* firstObject = 0;
    SecondObject* secondObject = 0;
    uint32_t value = 0;
    if (!FUN_1404e37d0(first, second, eighth, third, fourth, fifth, sixth, &firstObject, &secondObject, &value))
        return false;
    result = 0.0f;
    if (secondObject && firstObject)
        FUN_1405a5940(firstObject, secondObject, value);
    return true;
}
}   // namespace f4m_1404f9e90

// @f4 0x1404f9f30
namespace f4m_1404f9f30 {
struct ScriptCommand;
struct ScriptContext;
struct ScriptObject;
struct ScriptState;
struct ScriptLocals;
struct ScriptArguments;
struct ScriptRunner;
struct Target;
struct Source;

bool FUN_1404e37d0(ScriptCommand* command, ScriptContext* context, ScriptRunner* runner,
                   ScriptObject* object, ScriptState* state, ScriptLocals* locals,
                   ScriptArguments* arguments, Target** target, Source** source, uint32_t* count);
void FUN_1405a5980(Target* target, Source* source, uint32_t count);

bool FUN_1404f9f30(ScriptCommand* command, ScriptContext* context, ScriptObject* object,
                   ScriptState* state, ScriptLocals* locals, ScriptArguments* arguments,
                   uint32_t* result, ScriptRunner* runner)
{
    Target* target = 0;
    Source* source = 0;
    uint32_t count = 0;
    const bool extracted = FUN_1404e37d0(command, context, runner, object, state,
                                         locals, arguments, &target, &source, &count);
    if (!extracted)
        return extracted;

    *result = 0;
    if (source && target)
        FUN_1405a5980(target, source, count);
    return true;
}
}   // namespace f4m_1404f9f30

// @f4 0x1404f9fd0
namespace f4m_1404f9fd0 {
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
    bool FUN_1404cb360(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404f9fd0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404cb360(found, 0, context);
}
}   // namespace f4m_1404f9fd0
