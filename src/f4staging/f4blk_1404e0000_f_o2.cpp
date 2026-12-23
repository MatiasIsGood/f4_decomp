// src/f4staging/f4blk_1404e0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include <string.h>

// @f4 0x1404ef080
namespace f4m_1404ef080 {
// Same code as 0x1404e5100 (matched). Original name unknown.
extern unsigned char DAT_1436f0bc9;
void FUN_1404ef080(unsigned char value)
{
    DAT_1436f0bc9 = value;
}
}   // namespace f4m_1404ef080

// @f4 0x1404ef3b0
namespace f4m_1404ef3b0 {
struct SCRIPT_PARAMETER;
struct TESObjectREFR;
struct Script;
struct ScriptLocals;
struct BGSMessage;

bool FUN_1404e37d0(const SCRIPT_PARAMETER*, const char*, unsigned int&, TESObjectREFR*, TESObjectREFR*, Script*, ScriptLocals*, ...);
void FUN_141b41d40(void*, const char*);
void FUN_141276af0(void*, const BSFixedString&);
const BSFixedString& FUN_140158810();
void FUN_141276800(void*, void*, const BSFixedString&, float, float, int, const BSFixedString&, int);
void FUN_141b41e60(void*);
extern void* DAT_1459da118;

bool FUN_1404ef3b0(const SCRIPT_PARAMETER* apParameters, const char* apCompiledParams, TESObjectREFR* apRefObject, TESObjectREFR* apContainer, Script* apScript, ScriptLocals* apScriptLocals, float& afReturnValue, unsigned int& auiOffset)
{
    BGSMessage* pmessage;
    char cevent[0x200];
    float finterval;
    float fduration;
    int imaxTimes;
    memset(cevent, 0, 0x200);
    finterval = 0.0f;
    fduration = 0.0f;
    imaxTimes = 0;
    if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript, apScriptLocals, &pmessage, cevent, &finterval, &fduration, &imaxTimes))
        return false;
    if (!pmessage)
        return false;
    BSFixedString strevent;
    FUN_141b41d40(&strevent, cevent);
    void* mgr = DAT_1459da118;
    FUN_141276af0(mgr, strevent);
    mgr = DAT_1459da118;
    const BSFixedString& empty = FUN_140158810();
    FUN_141276800(mgr, pmessage, strevent, finterval, fduration, imaxTimes, empty, 0);
    FUN_141b41e60(&strevent);
    return true;
}
}   // namespace f4m_1404ef3b0

// @f4 0x1404ef510
namespace f4m_1404ef510 {
struct SCRIPT_PARAMETER;

class ScriptLocals;

// stand-in: TESForm (only the flags and form id are used here)
class TESForm {
public:
    bool IsTemporary() const { return (m_formFlags >> 14) & 1; }

    void* m_vtable;                     // 00
    uint8_t pad08[0x10 - 0x08];
    uint32_t m_formFlags;               // 10 (bit 14: temporary)
    uint32_t m_formID;                  // 14
};

class TESObjectREFR : public TESForm {};
class Script : public TESForm {};

extern int8_t DAT_1436f0bc9;                        // button pressed in the last script message box (-1: none)
extern uint32_t DAT_1459d9f40;                      // form id of the script or reference that showed it

// src: string in the executable (console command table: GetButtonPressed)
bool Cmd_GetButtonPressed_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    uint32_t ownerID;
    if (thisObj && !thisObj->IsTemporary())
        ownerID = thisObj->m_formID;
    else if (scriptObj)
        ownerID = scriptObj->m_formID;
    else
        return false;

    if (DAT_1436f0bc9 > -1 && ownerID == DAT_1459d9f40) {
        result = DAT_1436f0bc9;
        DAT_1436f0bc9 = -1;
        DAT_1459d9f40 = 0;
        return true;
    }
    result = -1.0f;
    return true;
}
}   // namespace f4m_1404ef510

// @f4 0x1404ef590
namespace f4m_1404ef590 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404c75b0(LocalState* state, int mode, int options, uint64_t value);

void FUN_1404ef590(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404c75b0(&state, 0, 0, value);
}
}   // namespace f4m_1404ef590

// @f4 0x1404ef5d0
namespace f4m_1404ef5d0 {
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
    bool FUN_1404c7630(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404ef5d0(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c7630(found, 0, context);
}
}   // namespace f4m_1404ef5d0

// @f4 0x1404ef670
namespace f4m_1404ef670 {
struct SCRIPT_PARAMETER;
class Script;
class ScriptLocals;
class TESObjectREFR;

// stand-in: what a condition function is evaluated on
struct ConditionCheckParams {
    void FUN_14072a7d0(TESObjectREFR* subject);     // the constructor: subject reference, no target

    uint8_t data[0x70];
};

bool FUN_1404e37d0(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, uint32_t& opcodeOffset,
    TESObjectREFR* thisObj, TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, ...);
bool FUN_1404c76c0(ConditionCheckParams& params, void* param1, void* param2, float& result);   // the condition

// src: string in the executable (console command table: GetWithinDistance)
bool Cmd_GetWithinDistance_Execute(const SCRIPT_PARAMETER* paramInfo, const char* scriptData, TESObjectREFR* thisObj,
    TESObjectREFR* containingObj, Script* scriptObj, ScriptLocals* locals, float& result, uint32_t& opcodeOffset)
{
    TESObjectREFR* target = 0;
    float distance = 0;
    if (!FUN_1404e37d0(paramInfo, scriptData, opcodeOffset, thisObj, containingObj, scriptObj, locals, &target,
            &distance))
        return false;
    ConditionCheckParams params;
    params.FUN_14072a7d0(thisObj);
    return FUN_1404c76c0(params, target, (void*)(uintptr_t)(uint32_t)distance, result);
}
}   // namespace f4m_1404ef670

// @f4 0x1404ef720
namespace f4m_1404ef720 {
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
    bool FUN_1404c7770(void* found, void* extra, void* context);
};

bool FUN_1404e37d0(void* owner, void* key, void* filter, void* source, void* arg4, void* arg5, void* arg6, void** found);

bool FUN_1404ef720(void* owner, void* key, void* source, void* arg4, void* arg5, void* arg6, void* context, void* filter)
{
    void* found = 0;
    if (!FUN_1404e37d0(owner, key, filter, source, arg4, arg5, arg6, &found))
        return false;
    RequestBlock request;
    request.FUN_14072a7d0(source);
    return request.FUN_1404c7770(found, 0, context);
}
}   // namespace f4m_1404ef720
