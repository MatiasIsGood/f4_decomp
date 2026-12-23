// src/f4staging/f4blk_141a10000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <string.h>

// @f4 0x141a130a0
namespace f4m_141a130a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
};


void FUN_141a130a0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s12();
    return;
}
}   // namespace f4m_141a130a0

// @f4 0x141a130b0
namespace f4m_141a130b0 {
// Havok Script (hks) debugger: the private hook the interpreter calls when a Lua assertion fails. The hks types are
// not in the shared headers yet; the stand-ins below carry the offsets the code needs.

namespace hkbInternal
{
struct hksInstruction;
struct lua_State;

// Debug information about one active function (filled by hksi_lua_getinfo).
struct lua_Debug
{
    int event;                 // 0x00
    const char* name;          // 0x08
    const char* namewhat;      // 0x10
    const char* what;          // 0x18
    const char* source;        // 0x20
    int currentline;           // 0x28
    int nups;                  // 0x2C
    int nparams;               // 0x30
    int ishksfunc;             // 0x34
    int linedefined;           // 0x38
    int lastlinedefined;       // 0x3C
    char short_src[512];       // 0x40
    int callstack_level;       // 0x240
    int is_tail_call;          // 0x244
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);

namespace hks
{
class Debugger;
class DebugInstance;

// The interpreter's call stack: 24-byte records from m_records up to m_current.
class CallStack
{
public:
    struct ActivationRecord
    {
        void* m_base;
        const hksInstruction* m_returnAddress;
        int m_tailCallDepth;
        int m_numVarargs;
    };

    const hksInstruction* getPC(lua_State* s, int level) const;
    ptrdiff_t getLevel() const { return m_current - m_records; }

    ActivationRecord* m_records;   // 0x00
    ActivationRecord* m_last;      // 0x08
    ActivationRecord* m_current;   // 0x10
};
}

struct lua_State
{
    char m_pad0[0x18];
    hks::CallStack m_callStack;    // 0x18
};

namespace hks
{
class DebugInstance
{
public:
    int m_savedObjects;            // 0x00
    int m_keepAliveObjects;        // 0x04
    lua_State* m_activeState;      // 0x08
    lua_State* m_mainState;        // 0x10
    Debugger* m_owner;             // 0x18
};

class Debugger
{
public:
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);  // 0x38
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual CallBackActions OnLuaAssertionCallback(DebugInstance* instance, const char* source, int line, const char* errorMessage);  // 0x78

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnLuaAssertion(DebugInstance* instance, const char* errorMessage);
};

// Records the entry pc for the duration of a callback if none is recorded yet; Restore() clears it again.
// Q14: the scope is closed by an explicit Restore() call: a destructor would need an exception frame here.
class Debugger_manageEntryPC
{
public:
    Debugger_manageEntryPC(Debugger* debugger, lua_State* s);
    void Restore();
    Debugger* m_debugger;
};

Debugger_manageEntryPC::Debugger_manageEntryPC(Debugger* debugger, lua_State* s)
{
    if (!debugger->m_entryPC)
    {
        m_debugger = debugger;
        const hksInstruction* pc = 0;
        // Q14: the level is kept as a 64-bit value and cut to int where it is used; an int variable
        // puts the call-stack difference in another register.
        ptrdiff_t level = s->m_callStack.getLevel();
        if ((int)level >= 0)
            pc = s->m_callStack.getPC(s, (int)level);
        debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
    }
    else
    {
        m_debugger = 0;
    }
}

void Debugger_manageEntryPC::Restore()
{
    if (m_debugger)
        m_debugger->m_entryPC = 0;
}

// src: PC_PDB_2019 0x141a130b0
void Debugger::OnLuaAssertion(DebugInstance* instance, const char* errorMessage)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnLuaAssertionCallback(instance, record.short_src, record.currentline, errorMessage));
    scope.Restore();
}
}
}
}   // namespace f4m_141a130b0

// @f4 0x141a131b0
namespace f4m_141a131b0 {
struct Output_141a131b0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    union
    {
        uint64_t all;                     
        struct
        {
            uint32_t code;                
            uint32_t high;                
        } parts;
    } state;                              
    void* object;                         
};

struct Source_141a131b0
{
    uint64_t unk00;                       
    void* payload;                        
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint64_t unk28;                       
    uint64_t unk30;                       
    uint32_t status;                      
};

struct LocalState_141a131b0
{
    uint64_t unk00;                       
    uint64_t unk08;                       
    uint64_t unk10;                       
    uint64_t unk18;                       
    uint64_t unk20;                       
    uint32_t value;                       
    uint8_t buffer[0x224];                
};

extern uint8_t DAT_142df6200;

int FUN_141a04d70(void* object, int mode, LocalState_141a131b0* state);
void FUN_141a04b50(void* object, const void* tag, LocalState_141a131b0* state);

void FUN_141a131b0(Output_141a131b0* output, Source_141a131b0* source, uint32_t mode)
{
    void* payload = source->payload;

    switch (mode)
    {
    case 0:
        output->state.parts.code = 0;
        break;
    case 1:
        output->object = 0;
        output->state.parts.high = 0xffffffff;
        output->state.parts.code = 1;
        break;
    case 2:
        output->object = payload;
        output->state.parts.high = 1;
        output->state.parts.code = 2;
        break;
    case 3:
    {
        LocalState_141a131b0 local;
        if (FUN_141a04d70(payload, 0, &local) != 0)
            FUN_141a04b50(payload, &DAT_142df6200, &local);
        uint32_t value = local.value;
        output->object = payload;
        output->state.all = 3;
        source->status = value;
        break;
    }
    }
}
}   // namespace f4m_141a131b0

// @f4 0x141a13270
namespace f4m_141a13270 {
char FUN_141a13270(const char c)
{
    if (c >= 'A' && c <= 'Z')
        return c + 0x20;
    return c;
}
}   // namespace f4m_141a13270

// @f4 0x141a133d0
namespace f4m_141a133d0 {
// src: PC_PDB_2019 0x141a133d0
// void hkbInternal::hks::debug_checkLineAndCountImpl(lua_State*, const HksClosure*, const hksInstruction*)
// (Havok Behavior script VM): before an instruction runs, calls the line hook when the instruction starts a new
// source line (or jumped backwards) and the count hook every baseCount instructions, then remembers the instruction.

namespace hkbInternal
{
    // src: PC_PDB_2019 (hkbInternal::hksInstruction)
    struct hksInstruction
    {
        unsigned int code;   // 00
    };

    namespace hks
    {
        // The line table of a function prototype.  Reasoned name (fields used here only).
        struct MethodDebugInfo
        {
            char unk00[0x08];
            int m_lineCount;     // 08
            int* m_lineInfo;     // 10 source line of each instruction
        };

        // src: PC_PDB_2019 (hkbInternal::hks::Method, reduced)
        struct Method
        {
            char unk00[0x18];
            unsigned int m_numInstructions;      // 18
            hksInstruction* m_instructions;      // 20
            char unk28[0x48 - 0x28];
            MethodDebugInfo* m_debug;            // 48

            int getLine(const hksInstruction* pc) const { return m_debug->m_lineInfo[pc - m_instructions]; }
            __forceinline bool isSameLine(const hksInstruction* a, const hksInstruction* b) const
            {
                const hksInstruction* begin = m_instructions;
                const hksInstruction* end = begin + m_numInstructions;
                if (a && a >= begin && a <= end && b && b >= begin && b <= end)
                    return m_debug->m_lineInfo[a - begin] == m_debug->m_lineInfo[b - begin];
                return false;
            }
        };

        // src: PC_PDB_2019 (hkbInternal::hks::HksClosure, reduced)
        struct HksClosure
        {
            char m_header[0x10];          // 00 ChunkHeader
            Method* m_method;             // 10
        };

        // src: PC_PDB_2019 (hkbInternal::hks::DebugHook, reduced)
        struct DebugHook
        {
            void* m_callback;                        // 00
            int m_mask;                              // 08
            int m_baseCount;                         // 0C
            int m_count;                             // 10
            const hksInstruction* m_lastInstruction; // 18
        };
    }

    // src: PC_PDB_2019 (hkbInternal::lua_State, reduced)
    struct lua_State
    {
        char unk00[0xc8];
        hks::DebugHook m_debugHook;   // C8
    };

    namespace hks
    {
        enum
        {
            HKS_HOOK_LINE = 2,
            HKS_HOOK_COUNT = 3,
            HKS_MASK_LINE = 1 << HKS_HOOK_LINE,
            HKS_MASK_COUNT = 1 << HKS_HOOK_COUNT,
        };

        void debug_hook_call(lua_State* s, int event, const hksInstruction* pc, int line);

        void debug_checkLineAndCountImpl(lua_State* s, const HksClosure* cl, const hksInstruction* pc)
        {
            const hksInstruction* lastPc = s->m_debugHook.m_lastInstruction;
            if (s->m_debugHook.m_mask & HKS_MASK_LINE)
            {
                const Method* method = cl->m_method;
                if (method->m_debug && method->m_debug->m_lineCount)
                {
                    if (pc < lastPc || !method->isSameLine(lastPc, pc))
                        debug_hook_call(s, HKS_HOOK_LINE, pc, cl->m_method->getLine(pc));
                }
            }
            ++s->m_debugHook.m_count;
            if ((s->m_debugHook.m_mask & HKS_MASK_COUNT) && s->m_debugHook.m_count >= s->m_debugHook.m_baseCount)
            {
                debug_hook_call(s, HKS_HOOK_COUNT, pc, -1);
                s->m_debugHook.m_count = 0;
            }
            s->m_debugHook.m_lastInstruction = pc;
        }
    }
}
}   // namespace f4m_141a133d0

// @f4 0x141a13530
namespace f4m_141a13530 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

uint64_t FUN_141a13530()
{
    LARGE_INTEGER count;
    QueryPerformanceCounter(&count);
    return count.QuadPart;
}
}   // namespace f4m_141a13530

// @f4 0x141a13550
namespace f4m_141a13550 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

double FUN_141a13550(void)
{
    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);
    return (double)freq.QuadPart;
}
}   // namespace f4m_141a13550

// @f4 0x141a138a0
namespace f4m_141a138a0 {
namespace hkbInternal
{
struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_State
{
    void* header[9];
    HksObject* top;
    HksObject* base;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);
void hksi_lua_getfenv(lua_State* s, int index);
void hksi_lua_pushvalue(lua_State* s, int index);
void hksi_hks_pushnamedcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int treatAsCFunc);
void hksi_lua_setfield(lua_State* s, int index, const char* key);
int hksi_lua_setmetatable(lua_State* s, int index);

namespace hks
{
int debuggerIndexMeta(lua_State* s);
int debuggerNewIndexMeta(lua_State* s);
void createEnvironment(lua_State* s, void* stackEntry);
}
}

namespace
{
inline int GetTop(hkbInternal::lua_State* s)
{
    return static_cast<int>(s->top - s->base);
}
}

// src: PC_PDB_2019 0x141a138a0
void hkbInternal::hks::createEnvironment(lua_State* s, void* stackEntry)
{
    int functionIndex = GetTop(s) - 1;
    hksi_lua_createtable(s, 0, 0);
    int newIndexTable = GetTop(s);
    hksi_lua_createtable(s, 0, 0);
    int metaTable = GetTop(s);
    hksi_lua_createtable(s, 0, 0);
    int indexTable = GetTop(s);
    hksi_lua_getfenv(s, functionIndex);

    HksObject* slot = s->top;
    slot->v = stackEntry;
    slot->t = 2;
    s->top = slot + 1;

    hksi_lua_pushvalue(s, functionIndex);
    hksi_hks_pushnamedcclosure(s, debuggerIndexMeta, 3, "debuggerIndexMeta", 0);
    hksi_lua_setfield(s, indexTable, "__index");
    hksi_lua_setmetatable(s, metaTable);

    hksi_lua_createtable(s, 0, 0);
    int environment = GetTop(s);
    hksi_lua_pushvalue(s, metaTable);
    hksi_lua_setfield(s, environment, "__index");
    hksi_lua_pushvalue(s, metaTable);
    hksi_lua_pushvalue(s, newIndexTable);
    hksi_hks_pushnamedcclosure(s, debuggerNewIndexMeta, 2, "debuggerNewIndexMeta", 0);
    hksi_lua_setfield(s, environment, "__newindex");

    HksObject* top = s->top;
    *top = top[-1];
    s->top = top + 1;
    hksi_lua_setmetatable(s, environment);
}
}   // namespace f4m_141a138a0

// @f4 0x141a13a40
namespace f4m_141a13a40 {
// Havok script runtime: stack object and state.
// Field names and offsets follow the 1.10.155 PDB layout.
struct HksValue
{
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

struct lua_State
{
    char reserved[0x48];
    HksObject* top;
    HksObject* base;
};

struct lua_Debug;

extern const char DAT_142df648c[];  // "KDB"

void  FUN_141a0f840(lua_State* s, int n, const char* message);
void  FUN_141a51520(lua_State* s, int functionIndex);
int   FUN_141a52530(lua_State* s, int tableIndex);
const char* FUN_141a0ad40(lua_State* s, HksObject* object, unsigned __int64* length);
void  FUN_141a53780(lua_State* s, int fieldIndex, const char* name);
int   FUN_141a13c40(lua_State* s, lua_Debug* stackEntry, int mode);
int   FUN_141a13e30(lua_State* s, int functionIndex, int mode);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a13a40
void runSideEffects(lua_State* s, lua_Debug* stackEntry, int functionIndex, int NilTable, int DiffTable)
{
    FUN_141a0f840(s, 5, DAT_142df648c);
    FUN_141a51520(s, functionIndex);

    HksObject* first = s->top;
    __int64 fieldIndex = ((char*)first - (char*)s->base) >> 4;
    first->t = 0;
    s->top = first + 1;

    while (FUN_141a52530(s, DiffTable) != 0)
    {
        if (FUN_141a13c40(s, stackEntry, 0) == 0 && FUN_141a13e30(s, functionIndex, 0) == 0)
        {
            HksObject* key = s->top - 2;
            if (key >= s->base)
            {
                const char* name = FUN_141a0ad40(s, key, nullptr);
                if (name != nullptr && strlen(name) != 0)
                {
                    HksObject* dest = s->top;
                    *dest = *(dest - 1);
                    s->top = dest + 1;
                    FUN_141a53780(s, (int)fieldIndex, name);
                }
            }
        }
        --s->top;
    }

    HksObject* nil = s->top;
    nil->t = 0;
    s->top = nil + 1;

    while (FUN_141a52530(s, NilTable) != 0)
    {
        if (FUN_141a13c40(s, stackEntry, 1) == 0 && FUN_141a13e30(s, functionIndex, 1) == 0)
        {
            HksObject* key = s->top - 2;
            if (key >= s->base)
            {
                const char* name = FUN_141a0ad40(s, key, nullptr);
                if (name != nullptr && strlen(name) != 0)
                {
                    HksObject* nilTop = s->top;
                    nilTop->t = 0;
                    s->top = nilTop + 1;
                    FUN_141a53780(s, (int)fieldIndex, name);
                }
            }
        }
        --s->top;
    }
    --s->top;
}

} }
}   // namespace f4m_141a13a40

// @f4 0x141a13c40
namespace f4m_141a13c40 {
namespace hkbInternal
{
struct lua_Debug;

struct HksObject
{
    unsigned int t;
    void* v;
};

struct HksClosure
{
    void* header[3];
    void* env;
    void* reserved[2];
    HksObject upvalues[1];
};

struct global_State
{
    char reserved[0x1c8];
    HksObject registry;
};

struct lua_State
{
    void* header[2];
    global_State* globalState;
    void* reserved[6];
    HksObject* top;
    HksObject* base;
    void* callInfo[3];
    HksObject globals;
    HksObject env;
};

const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
const char* hksi_lua_getlocal(lua_State* s, lua_Debug* ar, int n);
const char* hksi_lua_setlocal(lua_State* s, lua_Debug* ar, int n);

namespace hks
{
int applyToLocals(lua_State* s, lua_Debug* stackEntry, int setNil);
}
}

using namespace hkbInternal;

namespace
{
const int kRegistryIndex = -10000;
const int kEnvironIndex = -10001;
const int kGlobalsIndex = -10002;

inline int GetTop(lua_State* s)
{
    return static_cast<int>(s->top - s->base);
}

inline void Pop(lua_State* s)
{
    --s->top;
}

inline const char* ToString(lua_State* s, int index)
{
    HksObject* o = s->top + index;
    if (o < s->base)
        return 0;
    return hks_obj_tolstring(s, o, 0);
}
}

// src: PC_PDB_2019 0x141a13c40
int hkbInternal::hks::applyToLocals(lua_State* s, lua_Debug* stackEntry, int setNil)
{
    int top = GetTop(s);
    const char* name = ToString(s, -2);

    int count = 0;
    for (int i = 1; hksi_lua_getlocal(s, stackEntry, i); ++i)
    {
        Pop(s);
        ++count;
    }

    const char* localName = hksi_lua_getlocal(s, stackEntry, count);
    while (count > 0)
    {
        Pop(s);
        if (strcmp(name, localName) == 0)
        {
            if (setNil)
            {
                HksObject* slot = s->top;
                slot->t = 0;
                s->top = slot + 1;
            }
            else
            {
                HksObject* o;
                if (top > kRegistryIndex)
                {
                    if (top > 0)
                        o = s->base + top - 1;
                    else
                        o = s->top + top;
                }
                else if (top == kRegistryIndex)
                    o = &s->globalState->registry;
                else if (top == kGlobalsIndex)
                    o = &s->globals;
                else if (top == kEnvironIndex)
                {
                    HksClosure* function = static_cast<HksClosure*>(s->base[-1].v);
                    void* env = function->env;
                    o = &s->env;
                    o->t = 5;
                    s->env.v = env;
                }
                else
                {
                    HksClosure* function = static_cast<HksClosure*>(s->base[-1].v);
                    o = &function->upvalues[kGlobalsIndex - top - 1];
                }
                HksObject* slot = s->top;
                *slot = *o;
                s->top = slot + 1;
            }
            hksi_lua_setlocal(s, stackEntry, count);
            return 1;
        }
        localName = hksi_lua_getlocal(s, stackEntry, --count);
    }
    return 0;
}
}   // namespace f4m_141a13c40

// @f4 0x141a13e30
namespace f4m_141a13e30 {
// src: PC_PDB_2019 0x141a13e30
// hkbInternal::hks::applyToUpValues (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): finds the upvalue of the function
// at funcIndex named by the string at stack slot -2 and sets it to the value on top of the stack (or to nil).

namespace hkbInternal
{
    struct HksTable;

    // src: hks (HksObject: type tag, then the value)
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            HksTable* table;
        } v;
    };

    namespace hks
    {
        // src: hks (HksGlobal, reduced)
        struct HksGlobal
        {
            char pad0[0x1c8];
            HksObject m_registry;   // 1c8
        };

        // src: hks (ApiStack)
        struct ApiStack
        {
            HksObject* top;     // 00
            HksObject* base;    // 08
        };

        // src: hks (cclosure, reduced)
        struct cclosure
        {
            char pad0[0x18];
            HksTable* m_env;            // 18
            char pad20[0x10];
            HksObject m_upvalues[1];    // 30
        };
    }

    // src: hks (lua_State, reduced)
    struct lua_State
    {
        char pad0[0x10];
        hks::HksGlobal* m_global;   // 10
        char pad18[0x30];
        hks::ApiStack m_apistack;   // 48
        char pad58[0x18];
        HksObject globals;          // 70
        HksObject m_cEnv;           // 80
    };

    const char* hks_obj_tolstring(lua_State* s, HksObject* obj, unsigned __int64* len);
    const char* hksi_lua_getupvalue(lua_State* s, int funcindex, int n);
    const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n);

    namespace hks
    {
        int applyToUpValues(lua_State* s, int funcIndex, int setNil)
        {
            int valueIndex = (int)(s->m_apistack.top - s->m_apistack.base);
            HksObject* nameObj = s->m_apistack.top - 2;
            const char* name = nameObj < s->m_apistack.base ? 0 : hks_obj_tolstring(s, nameObj, 0);
            int n = 1;
            const char* upName;
            while ((upName = hksi_lua_getupvalue(s, funcIndex, n)) != 0)
            {
                s->m_apistack.top -= 1;
                if (strcmp(name, upName) == 0)
                {
                    if (setNil)
                    {
                        HksObject* top = s->m_apistack.top;
                        top->t = 0;
                        s->m_apistack.top = top + 1;
                    }
                    else
                    {
                        const HksObject* o;
                        if (valueIndex > -10000)
                        {
                            if (valueIndex > 0)
                                o = s->m_apistack.base + valueIndex - 1;
                            else
                                o = s->m_apistack.top + valueIndex;
                        }
                        else if (valueIndex == -10000)
                        {
                            o = &s->m_global->m_registry;
                        }
                        else if (valueIndex == -10002)
                        {
                            o = &s->globals;
                        }
                        else if (valueIndex == -10001)
                        {
                            HksObject* env = &s->m_cEnv;
                            HksTable* pEnv = ((cclosure*)s->m_apistack.base[-1].v.ptr)->m_env;
                            env->t = 5;
                            s->m_cEnv.v.table = pEnv;
                            o = env;
                        }
                        else
                        {
                            cclosure* pFunc = (cclosure*)s->m_apistack.base[-1].v.ptr;
                            o = &pFunc->m_upvalues[-10003 - valueIndex];
                        }
                        HksObject* top = s->m_apistack.top;
                        *top = *o;
                        s->m_apistack.top = top + 1;
                    }
                    hksi_lua_setupvalue(s, funcIndex, n);
                    return 1;
                }
                ++n;
            }
            return 0;
        }
    }
}
}   // namespace f4m_141a13e30

// @f4 0x141a13fe0
namespace f4m_141a13fe0 {
namespace hkbInternal
{
namespace hks
{
struct cclosure; // src: PC_PDB_2019
}

struct HksObject // src: PC_PDB_2019
{
    enum Type
    {
        TypeMask = 0xf,
        Nil = 0,
        Number = 3
    };

    Type type;
    uint32_t typeData;
    union
    {
        float number;
        hks::cclosure* closure;
    } value;
};

namespace hks
{
struct cclosure
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    HksObject assignedValues; // src: reasoned from the table used for ordinary assignments
    HksObject nilKeys;        // src: reasoned from the table used to record nil assignments
};
}

struct lua_State // src: PC_PDB_2019
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    HksObject* top;
    HksObject* base;
};

void hks_obj_settable(lua_State* L, const HksObject* table, const HksObject* key,
                      const HksObject* value); // src: PC_PDB_2019 0x141a0b830

namespace hks
{
// src: PC_PDB_2019 0x141a13fe0
int debuggerNewIndexMeta(lua_State* L)
{
    HksObject* base = L->base;
    HksObject* top = L->top;
    const HksObject* table;
    if (&base[2] < top && (base[2].type & HksObject::TypeMask) == HksObject::Nil)
    {
        ++top;
        top[-1] = base[1];
        L->top = top;
        top = L->top + 1;
        HksObject& value = top[-1];
        value.value.number = 0.0f;
        value.type = HksObject::Number;
        base = L->base;
        L->top = top;
        table = &base[-1].value.closure->nilKeys;
    }
    else
    {
        table = &base[-1].value.closure->assignedValues;
    }

    hks_obj_settable(L, table, top - 2, top - 1);
    L->top -= 2;
    return 0;
}
}
}
}   // namespace f4m_141a13fe0
