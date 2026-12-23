// src/f4staging/f4blk_140510000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140510040
namespace f4m_140510040 {
bool FUN_1404e37d0(void*,void*,void*,void*,void*,void*,void*,void**);
struct Local{void* field00;void* field08;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void* field58;void* field60;void* field68;void FUN_14072a7d0(void*);};struct Object{void FUN_1403f7040(void*);};
bool FUN_140510040(void* info,void* data,Object* self,void* containing,void* script,void* events,float* result,void* offset){void* form=0;if(!FUN_1404e37d0(info,data,offset,self,containing,script,events,&form))return false;Local local;local.FUN_14072a7d0(self);if(self){self->FUN_1403f7040(form);*result=1.0f;}return true;}
}   // namespace f4m_140510040

// @f4 0x1405100e0
namespace f4m_1405100e0 {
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

// The HasMagicEffectKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d19c0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasMagicEffectKeyword" (reference function), opcode 0x12bb; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates HasMagicEffectKeyword on the calling reference with them.
bool Cmd_HasMagicEffectKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                       TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                       ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d19c0(params, first, NULL, result);
}
}   // namespace f4m_1405100e0

// @f4 0x140510180
namespace f4m_140510180 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d1a40(LocalState* state, int mode, int options, uint64_t value);

void FUN_140510180(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d1a40(&state, 0, 0, value);
}
}   // namespace f4m_140510180

// @f4 0x1405101c0
namespace f4m_1405101c0 {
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

// The WornHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1ac0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "WornHasKeyword" (reference function), opcode 0x12aa; this is the command's execute function, named
// the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates WornHasKeyword on the calling reference with them.
bool Cmd_WornHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1ac0(params, first, NULL, result);
}
}   // namespace f4m_1405101c0

// @f4 0x140510260
namespace f4m_140510260 {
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

// The HasRefType condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1b60(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasRefType" (reference function), opcode 0x1231; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (RefType) and evaluates HasRefType on the calling reference with them.
bool Cmd_HasRefType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1b60(params, first, NULL, result);
}
}   // namespace f4m_140510260

// @f4 0x140510300
namespace f4m_140510300 {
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

// The LocationHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1be0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationHasKeyword" (reference function), opcode 0x1232; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates LocationHasKeyword on the calling reference with them.
bool Cmd_LocationHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1be0(params, first, NULL, result);
}
}   // namespace f4m_140510300

// @f4 0x1405103a0
namespace f4m_1405103a0 {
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

// The LocationHasRefType condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1c80(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationHasRefType" (reference function), opcode 0x1233; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (RefType) and evaluates LocationHasRefType on the calling reference with them.
bool Cmd_LocationHasRefType_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                    TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                    ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1c80(params, first, NULL, result);
}
}   // namespace f4m_1405103a0

// @f4 0x140510440
namespace f4m_140510440 {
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

// The IsInSameSpace condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1da0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInSameSpace" (help "Returns if two refs are in the space.", reference function), opcode 0x1324;
// this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR) and evaluates IsInSameSpace on the calling reference with them.
bool Cmd_IsInSameSpace_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1da0(params, first, NULL, result);
}
}   // namespace f4m_140510440

// @f4 0x1405104e0
namespace f4m_1405104e0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d1e20(LocalState* state, int mode, int options, uint64_t value);

void FUN_1405104e0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d1e20(&state, 0, 0, value);
}
}   // namespace f4m_1405104e0

// @f4 0x140510520
namespace f4m_140510520 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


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

// The GetIsEditorLocation condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1eb0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsEditorLocation" (reference function), opcode 0x1235; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates GetIsEditorLocation on the calling reference with them.
bool Cmd_GetIsEditorLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                     TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                     ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1eb0(params, first, NULL, result);
}
}   // namespace f4m_140510520

// @f4 0x1405105c0
namespace f4m_1405105c0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;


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

// The GetInCurrentLocation condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1f30(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInCurrentLocation" (reference function), opcode 0x1167; this is the command's execute function,
// named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location) and evaluates GetInCurrentLocation on the calling reference with them.
bool Cmd_GetInCurrentLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                      TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                      ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1f30(params, first, NULL, result);
}
}   // namespace f4m_1405105c0

// @f4 0x140510660
namespace f4m_140510660 {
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

// The GetInCurrentLocationFormList condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d1fb0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInCurrentLocationFormList" (reference function), opcode 0x11bc; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Form List) and evaluates GetInCurrentLocationFormList on the calling reference with them.
bool Cmd_GetInCurrentLocationFormList_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d1fb0(params, first, NULL, result);
}
}   // namespace f4m_140510660

// @f4 0x140510700
namespace f4m_140510700 {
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

// The GetInCurrentLocationAlias condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d20a0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetInCurrentLocationAlias" (reference function), opcode 0x1168; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetInCurrentLocationAlias on the calling reference with them.
bool Cmd_GetInCurrentLocationAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d20a0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140510700

// @f4 0x140510790
namespace f4m_140510790 {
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

// The GetIsAliasRef condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2150(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsAliasRef" (reference function), opcode 0x1236; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetIsAliasRef on the calling reference with them.
bool Cmd_GetIsAliasRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                               TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                               ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2150(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140510790

// @f4 0x140510820
namespace f4m_140510820 {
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

// The GetIsEditorLocationAlias condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2210(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetIsEditorLocationAlias" (reference function), opcode 0x1237; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias) and evaluates GetIsEditorLocationAlias on the calling reference with them.
bool Cmd_GetIsEditorLocationAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                          TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                          ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0xFFFFFFFF;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2210(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), NULL, result);
}
}   // namespace f4m_140510820

// @f4 0x1405108b0
namespace f4m_1405108b0 {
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

// The HasSameEditorLocationAsRef condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d22c0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasSameEditorLocationAsRef" (reference function), opcode 0x10b4; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR, optional Keyword) and evaluates HasSameEditorLocationAsRef on the calling
// reference with them.
bool Cmd_HasSameEditorLocationAsRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                            TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                            ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d22c0(params, first, second, result);
}
}   // namespace f4m_1405108b0

// @f4 0x140510950
namespace f4m_140510950 {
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

// The HasSameEditorLocationAsRefAlias condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2330(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "HasSameEditorLocationAsRefAlias" (reference function), opcode 0x10b5; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, optional Keyword) and evaluates HasSameEditorLocationAsRefAlias on the calling
// reference with them.
bool Cmd_HasSameEditorLocationAsRefAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                 TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                 ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2330(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510950

// @f4 0x1405109f0
namespace f4m_1405109f0 {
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

// The IsInSameCurrentLocationAsRef condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d24b0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInSameCurrentLocationAsRef" (reference function), opcode 0x125b; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR, optional Keyword) and evaluates IsInSameCurrentLocationAsRef on the calling
// reference with them.
bool Cmd_IsInSameCurrentLocationAsRef_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                              TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                              ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d24b0(params, first, second, result);
}
}   // namespace f4m_1405109f0

// @f4 0x140510a90
namespace f4m_140510a90 {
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

// The IsInSameCurrentLocationAsRefAlias condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2520(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsInSameCurrentLocationAsRefAlias" (reference function), opcode 0x125c; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, optional Keyword) and evaluates IsInSameCurrentLocationAsRefAlias on the calling
// reference with them.
bool Cmd_IsInSameCurrentLocationAsRefAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                   ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2520(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510a90

// @f4 0x140510b30
namespace f4m_140510b30 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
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

// The LocationAliasIsLocation condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d26a0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationAliasIsLocation", opcode 0x125d; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Location) and evaluates LocationAliasIsLocation on the calling reference with them.
bool Cmd_LocationAliasIsLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    BGSLocation* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d26a0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510b30

// @f4 0x140510bd0
namespace f4m_140510bd0 {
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

// The IsLinkedTo condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2740(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "IsLinkedTo" (reference function), opcode 0x128a; this is the command's execute function, named the
// way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (TESObjectREFR, optional Keyword) and evaluates IsLinkedTo on the calling reference with them.
bool Cmd_IsLinkedTo_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                            TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                            uint32_t& offset)
{
    TESObjectREFR* first = NULL;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2740(params, first, second, result);
}
}   // namespace f4m_140510bd0

// @f4 0x140510c70
namespace f4m_140510c70 {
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

// The GetKeywordDataForCurrentLocation condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d27d0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetKeywordDataForCurrentLocation" (reference function), opcode 0x128b; this is the command's execute
// function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Keyword) and evaluates GetKeywordDataForCurrentLocation on the calling reference with them.
bool Cmd_GetKeywordDataForCurrentLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                                  TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                                  ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    TESForm* first = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d27d0(params, first, NULL, result);
}
}   // namespace f4m_140510c70

// @f4 0x140510d10
namespace f4m_140510d10 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSLocation;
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

// The GetKeywordDataForLocation condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2860(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetKeywordDataForLocation", opcode 0x125e; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (Location, Keyword) and evaluates GetKeywordDataForLocation on the calling reference with them.
bool Cmd_GetKeywordDataForLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* first = NULL;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2860(params, first, second, result);
}
}   // namespace f4m_140510d10

// @f4 0x140510db0
namespace f4m_140510db0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class BGSLocation {
public:
    void FUN_14037fe10(BGSKeyword* keyword, float value);  // sets the location's keyword data
};

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetKeywordDataForLocation", opcode 0x125f; this is the command's execute function, named the way the modding community
// names command handlers (Cmd_<command>_Execute).
// Sets the value stored for the keyword on the location.
bool Cmd_SetKeywordDataForLocation_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                           TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                           ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    BGSLocation* location = NULL;
    BGSKeyword* keyword = NULL;
    float value = 0.0f;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &location, &keyword, &value)) {
        return false;
    }
    if (location && keyword) {
        location->FUN_14037fe10(keyword, value);
    }
    return true;
}
}   // namespace f4m_140510db0

// @f4 0x140510e50
namespace f4m_140510e50 {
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

// The GetKeywordDataForAlias condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d28e0(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "GetKeywordDataForAlias", opcode 0x1260; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Keyword) and evaluates GetKeywordDataForAlias on the calling reference with them.
bool Cmd_GetKeywordDataForAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d28e0(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510e50

// @f4 0x140510ef0
namespace f4m_140510ef0 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;
class BGSKeyword;

class BGSLocation {
public:
    void FUN_14037fe10(BGSKeyword* keyword, float value);  // sets the location's keyword data
};

class TESQuest {
public:
    BGSLocation* FUN_1405dd0a0(uint32_t aliasID);  // the location an alias of the quest holds
};

extern __declspec(thread) TESQuest* DAT_146a8c850;  // the quest whose script is running on this thread

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SetKeywordDataForAlias", opcode 0x1261; this is the command's execute function, named the way the
// modding community names command handlers (Cmd_<command>_Execute).
// Sets keyword data on the location held by an alias of the running quest.
bool Cmd_SetKeywordDataForAlias_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                        TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                        ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t aliasID = 0;
    float value = 0.0f;
    BGSKeyword* keyword = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &aliasID, &keyword, &value)) {
        return false;
    }
    TESQuest* quest = DAT_146a8c850;
    if (quest) {
        BGSLocation* location = quest->FUN_1405dd0a0(aliasID);
        if (location && keyword) {
            location->FUN_14037fe10(keyword, value);
        }
    }
    return true;
}
}   // namespace f4m_140510ef0

// @f4 0x140510fb0
namespace f4m_140510fb0 {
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

// The LocationAliasHasKeyword condition, evaluated into result with the parsed arguments as its parameters.
bool FUN_1404d2980(ConditionCheckParams& params, void* param1, void* param2, float& result);

// src: STRING "LocationAliasHasKeyword", opcode 0x1262; this is the command's execute function, named the way the
// modding community
// names command handlers (Cmd_<command>_Execute).
// Reads its arguments (QuestAlias, Keyword) and evaluates LocationAliasHasKeyword on the calling reference with them.
bool Cmd_LocationAliasHasKeyword_Execute(const SCRIPT_PARAMETER* parameters, const char* compiledParams,
                                         TESObjectREFR* refObject, TESObjectREFR* container, Script* script,
                                         ScriptLocals* scriptLocals, float& result, uint32_t& offset)
{
    uint32_t first = 0;
    TESForm* second = NULL;
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, &first, &second)) {
        return false;
    }
    ConditionCheckParams params;
    params.FUN_14072a7d0(refObject);
    return FUN_1404d2980(params, reinterpret_cast<void*>(static_cast<uintptr_t>(first)), second, result);
}
}   // namespace f4m_140510fb0
