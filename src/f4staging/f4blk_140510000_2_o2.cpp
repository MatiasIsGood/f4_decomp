// src/f4staging/f4blk_140510000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140512030
namespace f4m_140512030 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404d7d70(LocalState* state, int mode, int options, uint64_t value);

void FUN_140512030(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404d7d70(&state, 0, 0, value);
}
}   // namespace f4m_140512030

// @f4 0x140512070
namespace f4m_140512070 {
class TESObjectREFR;
class Script;
class ScriptLocals;
struct SCRIPT_PARAMETER;

// Reads a command's compiled arguments into the variables passed after scriptLocals.
bool FUN_1404e37d0(const SCRIPT_PARAMETER* parameters, const char* compiledParams, uint32_t& offset,
                   TESObjectREFR* refObject, TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals,
                   ...);

// src: STRING "SavePCFace" (short name "spf"), opcode 0x12c8; this is the command's execute function.
// Reads its file name argument; this build does nothing further with it.
bool FUN_140512070(const SCRIPT_PARAMETER* parameters, const char* compiledParams, TESObjectREFR* refObject,
                   TESObjectREFR* container, Script* script, ScriptLocals* scriptLocals, float& result,
                   uint32_t& offset)
{
    char fileName[512];
    if (!FUN_1404e37d0(parameters, compiledParams, offset, refObject, container, script, scriptLocals, fileName)) {
        return false;
    }
    return true;
}
}   // namespace f4m_140512070

// @f4 0x1405120d0
namespace f4m_1405120d0 {
struct LocalState
{
    uint8_t unknown000[0x70];
};

void FUN_14072a7d0(LocalState* state, void* source);
void FUN_1404da460(LocalState* state, int mode, int options, uint64_t value);

void FUN_1405120d0(void* owner, void* parent, void* source, void* context, void* category, void* settings, uint64_t value)
{
    LocalState state;
    FUN_14072a7d0(&state, source);
    FUN_1404da460(&state, 0, 0, value);
}
}   // namespace f4m_1405120d0

// @f4 0x140512150
namespace f4m_140512150 {
struct Target;
void FUN_140011500(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140512150(Target** slot)
{
    FUN_140011500(*slot);
    return 1;
}
}   // namespace f4m_140512150

// @f4 0x140512180
namespace f4m_140512180 {
struct Target;
void FUN_1400115b0(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int FUN_140512180(Target** slot)
{
    FUN_1400115b0(*slot);
    return 1;
}
}   // namespace f4m_140512180

// @f4 0x140512f10
namespace f4m_140512f10 {
bool FUN_140ca6d90(void*, void*);

int FUN_140512f10(void** apArg1, void** apArg2)
{
    bool equal = FUN_140ca6d90(*(void**)*apArg1, *apArg2);
    return !equal;
}
}   // namespace f4m_140512f10

// @f4 0x140512fc0
namespace f4m_140512fc0 {
extern "C" void* FUN_141d7f7c0(void* self, void* out);
extern "C" bool FUN_141d80870(void* self);
extern "C" void FUN_141d804e0(void* self, float value);

extern "C" void FUN_140512fc0(void* self, void* arg)
{
    if (self == nullptr) {
        return;
    }
    void* out;
    void* result = FUN_141d7f7c0(self, &out);
    if (*static_cast<int*>(result) != 0x7fffffff) {
        if (!FUN_141d80870(self)) {
            float value = *reinterpret_cast<float*>(static_cast<uint8_t*>(arg) + 0x10);
            FUN_141d804e0(self, value);
        }
    }
}
}   // namespace f4m_140512fc0
