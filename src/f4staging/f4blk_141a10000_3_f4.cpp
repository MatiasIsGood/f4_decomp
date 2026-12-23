// src/f4staging/f4blk_141a10000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a132f0
namespace f4m_141a132f0 {
namespace hkbInternal {

struct hksInstruction
{
    unsigned int code;
};

struct lua_State;

struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_Debug
{
    int event;                  // 0x00
    const char* name;           // 0x08
    const char* namewhat;       // 0x10
    const char* what;           // 0x18
    const char* source;         // 0x20
    int currentline;            // 0x28
    char pad2c[0x250 - 0x2c];
};

namespace hks {

struct ActivationRecord
{
    char pad[0x18];
};

struct CallStack
{
    void growApiStack(lua_State* s, int n);

    ActivationRecord* m_records;            // 0x00
    ActivationRecord* m_lastrecord;         // 0x08
    ActivationRecord* m_current;            // 0x10
    const hksInstruction* m_current_lua_pc; // 0x18
    const hksInstruction* m_hook_return_addr; // 0x20
    int m_hook_level;                       // 0x28
};

struct ApiStack
{
    HksObject* top;                     // 0x00
    HksObject* base;                    // 0x08
    HksObject* alloc_top;               // 0x10
    HksObject* bottom;                  // 0x18
};

struct DebugHook
{
    void (*m_callback)(lua_State* s, lua_Debug* ar);
    char pad08[0x14 - 8];
    bool m_inuse;                       // 0x14
};

}

struct lua_State
{
    char pad00[0x18];
    hks::CallStack m_callStack;         // 0x18
    hks::ApiStack m_apistack;           // 0x48
    char pad68[0xc8 - 0x68];
    hks::DebugHook m_debugHook;         // 0xc8
};

// scoped save/restore of the API stack top (as an offset from bottom, since the
// stack may be reallocated while the hook runs)
struct StackGuard
{
    hks::ApiStack& stack;
    ptrdiff_t top;
    StackGuard(hks::ApiStack& a) : stack(a), top(a.top - a.bottom) {}
    ~StackGuard() { stack.top = stack.bottom + top; }
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);

namespace hks {

// src: PC_PDB_2019 0x141a132f0
void debug_hook_call(lua_State* s, int event, const hksInstruction* PC, int line);

void debug_hook_call(lua_State* s, int event, const hksInstruction* PC, int line)
{
    lua_Debug record;
    s->m_debugHook.m_inuse = true;
    hksi_lua_getstack(s, 0, &record);
    record.event = event;
    record.currentline = line;
    s->m_callStack.m_hook_return_addr = PC;
    s->m_callStack.m_hook_level = (int)(s->m_callStack.m_current - s->m_callStack.m_records);
    {
        StackGuard guard(s->m_apistack);
        if (s->m_apistack.top + 20 > s->m_apistack.alloc_top)
            s->m_callStack.growApiStack(s, 20);
        s->m_debugHook.m_callback(s, &record);
    }
    s->m_callStack.m_hook_return_addr = 0;
    s->m_callStack.m_hook_level = -2;
    s->m_debugHook.m_inuse = false;
}

}

}
}   // namespace f4m_141a132f0
