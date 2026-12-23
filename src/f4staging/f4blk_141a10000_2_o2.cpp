// src/f4staging/f4blk_141a10000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a120a0
namespace f4m_141a120a0 {
namespace hkbInternal
{

struct hksInstruction
{
    unsigned int code;
};

struct lua_State;

namespace hks
{

struct CallStack
{
    char* m_records;
    char pad08[8];
    char* m_current;
    char pad18[8];
    const hkbInternal::hksInstruction* m_hook_return_addr;
    int m_hook_level;

    const hkbInternal::hksInstruction* getPC(hkbInternal::lua_State* s, int level) const;
};

struct DebugHook
{
    char pad00[20];
    bool m_inuse;
};

class DebugInstance
{
public:
    char pad00[32];
    int m_DebuggerLevel;
    int stored_Hook_level;
    bool m_clearHook;
    char pad29[7];
    const hkbInternal::hksInstruction* stored_Hook_return_addr;

    // src: PC_PDB_2019 0x141a120a0
    void SaveStateForDebugging(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* PC);
};

}

struct lua_State
{
    char pad00[24];
    hks::CallStack m_callStack;
    char pad48[128];
    hks::DebugHook m_debugHook;
};

namespace hks
{

// src: PC_PDB_2019 0x141a120a0
void DebugInstance::SaveStateForDebugging(hkbInternal::lua_State* s, const hkbInternal::hksInstruction* PC)
{
    hks::CallStack* callStack = &s->m_callStack;
    if (callStack->m_hook_level != -2)
    {
        stored_Hook_return_addr = callStack->m_hook_return_addr;
        stored_Hook_level = callStack->m_hook_level;
        callStack->m_hook_return_addr = 0;
        callStack->m_hook_level = -2;
    }
    if (!s->m_debugHook.m_inuse)
    {
        m_clearHook = true;
        s->m_debugHook.m_inuse = true;
    }
    if (PC == 0)
    {
        __int64 level = (callStack->m_current - callStack->m_records) / 24;
        if ((int)level > -1)
        {
            PC = callStack->getPC(s, (int)level);
        }
    }
    __int64 level = (callStack->m_current - callStack->m_records) / 24;
    callStack->m_hook_return_addr = PC;
    callStack->m_hook_level = (int)level;
    ++m_DebuggerLevel;
}

}
}
}   // namespace f4m_141a120a0

// @f4 0x141a12170
namespace f4m_141a12170 {
extern void FUN_141a10460(uint64_t, uint64_t, uint64_t);

void FUN_141a12170(uint32_t *argument1,int64_t argument2)
{
  *(uint32_t *)(argument2 + 0x40) = 0xfffffffe;
  *(uint64_t *)(argument2 + 0x38) = 0;
  if (argument1[9] != -2) {
    *(uint64_t *)(argument2 + 0x38) = *(uint64_t *)(argument1 + 0xc);
    *(uint32_t *)(argument2 + 0x40) = argument1[9];
    argument1[9] = 0xfffffffe;
    *(uint64_t *)(argument1 + 0xc) = 0;
  }
  if (*(char *)(argument1 + 10) != '\0') {
    *(uint8_t *)(argument1 + 10) = 0;
    *(uint8_t *)(argument2 + 0xdc) = 0;
  }
  FUN_141a10460((uint64_t)(argument2), (uint64_t)(0xffffd8f0), (uint64_t)(*argument1));
  argument1[8] = argument1[8] + -1;
  *argument1 = 0xfffffffe;
  return;
}
}   // namespace f4m_141a12170

// @f4 0x141a121e0
namespace f4m_141a121e0 {
void FUN_141a121e0(int64_t argument1,int64_t argument2)
{
  int64_t value1;
  uint32_t value2;

  value2 = (uint32_t)((*(int64_t *)(argument2 + 0x28) - *(int64_t *)(argument2 + 0x18)) / 0x18) &
          0x8000003f;
  if ((int)value2 < 0) {
    value2 = (value2 - 1 | 0xffffffc0) + 1;
  }
  *(uint32_t *)(*(int64_t *)(argument1 + 0x18) + 0x20 + (int64_t)(int)value2 * 4) = 0;
  if (((*(int *)(argument1 + 0x20) == 0) &&
      (value1 = *(int64_t *)(argument1 + 0x18), *(int *)(value1 + 0x10) != 0)) &&
     ((*(int64_t *)(value1 + 0x18) == 0 || (argument2 == *(int64_t *)(value1 + 0x18))))) {
    *(int *)(value1 + 0x14) = *(int *)(value1 + 0x14) + 1;
  }
  return;
}
}   // namespace f4m_141a121e0

// @f4 0x141a12260
namespace f4m_141a12260 {
namespace hkbInternal {
struct lua_State;
void hksi_lua_createtable(lua_State* L, int narr, int nrec);
int hksi_luaL_ref(lua_State* L, int t);
namespace hks {
class Debugger;
class DebugInstance {
    DebugInstance(Debugger* parent, lua_State* state);
public:
    int m_breakpointsRef;    // 00
    int m_tableRef;          // 04
    void* m_currentFrame;    // 08
    lua_State* m_state;      // 10
    Debugger* m_parent;      // 18
    int m_stepDepth;         // 20
    int m_callbackRef;       // 24
    bool m_paused;           // 28
    void* m_hook;            // 30
    int m_lastLine;          // 38
    int m_lastLinePad;       // 3c
    uint64_t m_unk40, m_unk48;
    int m_unk50;             // 50
};
}}

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a12260
hks::DebugInstance::DebugInstance(Debugger* parent, lua_State* state)
    : m_breakpointsRef(-2), m_currentFrame(0), m_state(state), m_parent(parent), m_stepDepth(0), m_callbackRef(-2), m_paused(false), m_hook(0), m_lastLine(-1), m_unk50(0) {
    hksi_lua_createtable(state, 0, 1);
    m_tableRef = hksi_luaL_ref(state, -10000);
}
}   // namespace f4m_141a12260

// @f4 0x141a122e0
namespace f4m_141a122e0 {
extern void FUN_141a10460(uint64_t, uint64_t, uint64_t);

void FUN_141a122e0(int64_t argument1)
{
  if (*(int64_t *)(argument1 + 0x10) == 0) {
    return;
  }
  FUN_141a10460((uint64_t)(*(int64_t *)(argument1 + 0x10)), (uint64_t)(0xffffd8f0), (uint64_t)(*(uint32_t *)(argument1 + 4)));
  return;
}
}   // namespace f4m_141a122e0

// @f4 0x141a12310
namespace f4m_141a12310 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    int m10; // +0x10
    unsigned int m14; // +0x14
    void* m18; // +0x18
    unsigned char m20; // +0x20
    uint8_t pad21[0xff];
    void* m120; // +0x120
    void* m128; // +0x128
    void* m130; // +0x130
    unsigned char m138; // +0x138
    uint8_t pad139[0x40f];
    void* m548; // +0x548
    void* m550; // +0x550
    void* m558; // +0x558
    int m560; // +0x560
};

void FUN_141a10ff0(void*, void*, void*);
void FUN_142936d38(void*, int, int);

void FUN_141a12310(Object* apArg1, void* apArg2, void* apArg3)
{
    apArg1->m120 = apArg2;
    apArg1->m128 = apArg3;
    apArg1->m14 = 0xffffffff;
    apArg1->m548 = 0;
    apArg1->m18 = 0;
    apArg1->m558 = 0;
    apArg1->m130 = 0;
    apArg1->m10 = 0;
    apArg1->m560 = 0;
    apArg1->m8 = 0;
    apArg1->m550 = 0;
    FUN_141a10ff0(&apArg1->m138, apArg1, apArg3);
    FUN_142936d38(&apArg1->m20, 0, 0x100);
}
}   // namespace f4m_141a12310

// @f4 0x141a12400
namespace f4m_141a12400 {
struct Node_141a12400
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t unk20;                 
    uint64_t unk28;                 
    uint64_t unk30;                 
    uint64_t unk38;                 
    Node_141a12400* next;           
};

struct Owner_141a12400
{
    virtual void unk00();
    virtual void unk08();

    uint64_t unk08_data[0x548 / 8 - 1];
    Node_141a12400* head;           
};

struct Inner_141a12400
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct Target_141a12400
{
    uint64_t unk00;
    uint64_t unk08;
    Inner_141a12400* unk10;
};

void FUN_141a122e0(Node_141a12400* node);
void FUN_141a12ac0(void*,void*,void*,int);

void FUN_141a12400(Owner_141a12400* owner, Target_141a12400* target)
{
    owner->unk08();

    Node_141a12400** link = &owner->head;
    Node_141a12400* node = *link;
    while (node != 0) {
        if (node == (Node_141a12400*)target) {
            *link = node->next;
            void* inner = target->unk10;
            void* slot = *(void**)((uint8_t*)inner + 0x10);
            *(uint64_t*)((uint8_t*)slot + 0x498) = 0;
            FUN_141a122e0(node);
            FUN_141a12ac0((void*)owner, (void*)node, (void*)0x508, 0);
            return;
        }
        link = &node->next;
        node = node->next;
    }
}
}   // namespace f4m_141a12400

// @f4 0x141a124a0
namespace f4m_141a124a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

struct Object2
{
    uint8_t pad0[0x428];
    int m428; // +0x428
};

void FUN_141a11040(void*, void*);

void FUN_141a124a0(Object* apArg1, Object2* apArg2)
{
    FUN_141a11040(&apArg1->m138, apArg2);
    apArg2->m428 = 2;
}
}   // namespace f4m_141a124a0

// @f4 0x141a12540
namespace f4m_141a12540 {
struct Object;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

void FUN_141a111b0(void*);

void FUN_141a12540(Object* apArg1)
{
    FUN_141a111b0(&apArg1->m138);
}
}   // namespace f4m_141a12540

// @f4 0x141a12560
namespace f4m_141a12560 {
struct Object;

struct Object
{
    uint8_t pad0[0x138];
    unsigned char m138; // +0x138
};

void FUN_141a11130(void*);

void FUN_141a12560(Object* apArg1)
{
    FUN_141a11130(&apArg1->m138);
}
}   // namespace f4m_141a12560

// @f4 0x141a12580
namespace f4m_141a12580 {
int FUN_141a12580(int64_t argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  for (value1 = *(int64_t *)(argument1 + 0x548); value1 != 0; value1 = *(int64_t *)(value1 + 0x40)) {
    value2 = value2 + 1;
  }
  return value2;
}
}   // namespace f4m_141a12580

// @f4 0x141a125b0
namespace f4m_141a125b0 {
namespace hkbInternal {

struct lua_State;

union HksValue {
    int boolean;
    float number;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    unsigned int unk04;
    HksValue v;
};

struct lua_State {
    uint8_t unk00[0x48];
    HksObject* top;
};

void hksi_lua_createtable(lua_State* s, int narr, int nrec);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hksi_lua_setfield(lua_State* s, int index, const char* k);

static __forceinline void hksi_lua_pushnumber_inline(lua_State* s, float n) {
    HksObject* top = s->top;
    top->v.number = n;
    top->t = 3;
    s->top = top + 1;
}

static __forceinline void hksi_lua_pushboolean_inline(lua_State* s, int b) {
    HksObject* top = s->top;
    top->v.boolean = b;
    top->t = 1;
    s->top = top + 1;
}

namespace hks {

struct Debugger {
    static void pushBuildInfo(lua_State* s);
};

// src: PC_PDB_2019 0x141a125b0
void Debugger::pushBuildInfo(lua_State* s) {
    hksi_lua_createtable(s, 0, 0);

    hksi_lua_pushlstring(s, "win64", 5);
    hksi_lua_setfield(s, -2, "Platform");

    hksi_lua_pushnumber_inline(s, 1.0f);
    hksi_lua_setfield(s, -2, "Endianness");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "Hks Number Integral");

    hksi_lua_pushnumber_inline(s, 8.0f);
    hksi_lua_setfield(s, -2, "void*");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "HksNumber");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "HksInteger");

    hksi_lua_pushnumber_inline(s, 16.0f);
    hksi_lua_setfield(s, -2, "HksObject");

    hksi_lua_pushnumber_inline(s, 4.0f);
    hksi_lua_setfield(s, -2, "hksInstruction");

    hksi_lua_pushnumber_inline(s, 8.0f);
    hksi_lua_setfield(s, -2, "HksValue");

    hksi_lua_pushlstring(s, "release", 7);
    hksi_lua_setfield(s, -2, "Build Config");

    hksi_lua_pushlstring(s, "$release", 8);
    hksi_lua_setfield(s, -2, "HKS_VERSION");

    hksi_lua_pushlstring(s, "$build", 6);
    hksi_lua_setfield(s, -2, "HKS_BUILDNO");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SELF");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_UI64API");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHDOUBLES");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_LUAPLUS");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "LUA_COMPAT_VARARG");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_INSTRUCTION_PROFILE");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_INSTRUCTION_DISPATCH_PROFILE");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_GETGLOBAL_MEMOIZATION");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHASSERTS");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_ASSERT_OPCODES");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_WITHAPIASSERTS");

    hksi_lua_pushboolean_inline(s, 1);
    hksi_lua_setfield(s, -2, "HKS_STRUCTURE_EXTENSION_ON");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_DEBUG_HOOKS");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_DEBUGGER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SCRUB_MEMORY");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_SCRIPT_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_RUNTIME_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_PROFILER");

    hksi_lua_pushboolean_inline(s, 0);
    hksi_lua_setfield(s, -2, "HKS_HEAP_ASSERTIONS");
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a125b0

// @f4 0x141a12ac0
namespace f4m_141a12ac0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal { namespace hks {

struct Debugger
{
    uint8_t unknown000[0x120];
    void* (*unknown120)(void*, void*, uint64_t, uint64_t);
    void* unknown128;
    uint64_t unknown130;
};

}}

void* FUN_141a12ac0(hkbInternal::hks::Debugger* object, void* memory, uint64_t second, uint64_t third)
{
    object->unknown130 += third - second;
    return object->unknown120(object->unknown128, memory, second, third);
}
}   // namespace f4m_141a12ac0

// @f4 0x141a12af0
namespace f4m_141a12af0 {
void FUN_141a12560();

void FUN_141a12af0(void)
{
    FUN_141a12560();
    return;
}
}   // namespace f4m_141a12af0

// @f4 0x141a12b00
namespace f4m_141a12b00 {
class IForwarder
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Forward(void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7);
};

void FUN_141a12b00(void* pThis, void* a0, void* a1, void* a2, void* a3, void* a4, void* a5, void* a6, int a7)
{
    ((IForwarder*)pThis)->Forward(a0, a1, a2, a3, a4, a5, a6, a7);
}
}   // namespace f4m_141a12b00

// @f4 0x141a12b10
namespace f4m_141a12b10 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void FUN_141a12b10(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace f4m_141a12b10

// @f4 0x141a12b20
namespace f4m_141a12b20 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual unsigned char vf6();
};


int FUN_141a12b20(Object* apArg1)
{
    return apArg1->vf6();
}
}   // namespace f4m_141a12b20

// @f4 0x141a12b40
namespace f4m_141a12b40 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2();
};


int FUN_141a12b40(Object* apArg1)
{
    return apArg1->vf2();
}
}   // namespace f4m_141a12b40

// @f4 0x141a12c30
namespace f4m_141a12c30 {
// Havok Script (hks) debugger: the private hook the interpreter calls when a state paused. The hks types are not in
// the shared headers yet; the stand-ins below carry the offsets the code needs.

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
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnPaused(DebugInstance* instance);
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

// src: PC_PDB_2019 0x141a12c30
void Debugger::OnPaused(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnPausedCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace f4m_141a12c30

// @f4 0x141a12d20
namespace f4m_141a12d20 {
// Havok Script (hks) debugger: private hook invoked by the interpreter while stepping.
// The hks types are not in the shared headers yet; the stand-ins below carry the offsets the code needs.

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
    virtual void OnBreakpointHit();
    virtual void OnBreakpointAdded();
    virtual void OnBreakpointRemoved();
    virtual void OnDebugInstanceCreated();
    virtual void OnDebugInstanceDestroyed();
    virtual void OnStateChanged();
    virtual CallBackActions OnPausedCallback(DebugInstance* instance, const char* source, int line);    // 0x38
    virtual CallBackActions OnSteppingCallback(DebugInstance* instance, const char* source, int line);  // 0x40
    virtual void OnScriptLoaded();
    virtual void OnScriptUnloaded();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

    const hksInstruction* m_entryPC;   // 0x08

private:
    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnStepping(DebugInstance* instance);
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

// src: PC_PDB_2019 0x141a12d20
void Debugger::OnStepping(DebugInstance* instance)
{
    lua_State* s = instance->m_activeState;
    // Q14: the scope is handed the member expression, not the local.
    Debugger_manageEntryPC scope(this, instance->m_activeState);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnSteppingCallback(instance, record.short_src, record.currentline));
    scope.Restore();
}
}
}
}   // namespace f4m_141a12d20

// @f4 0x141a12e10
namespace f4m_141a12e10 {
namespace hkbInternal {
struct lua_State;
int hksi_lua_toboolean(lua_State* state, int index);

struct hksInstruction {
	unsigned int code;
};

struct HksObject {
	unsigned int t;
	unsigned int reserved;
	unsigned __int64 value;
};

namespace hks {
struct ActivationRecord {
	HksObject* m_base;
	const hksInstruction* m_returnAddress;
	short m_tailCallDepth;
	short m_numVarargs;
	int m_numExpectedReturns;
};

struct CallStack {
	ActivationRecord* m_records;
	ActivationRecord* m_lastrecord;
	ActivationRecord* m_current;
	const hksInstruction* m_current_lua_pc;
	const hksInstruction* m_hook_return_addr;
	int m_hook_level;
	const hksInstruction* getPC(lua_State* state, int index) const;
};

struct ApiStack {
	HksObject* top;
	HksObject* base;
	HksObject* alloc_top;
	HksObject* bottom;
};
}

struct lua_State {
	unsigned char reserved[0x18];
	hks::CallStack m_callStack;
	hks::ApiStack m_apistack;
};

// src: PC_PDB_2019 0x141a526e0
inline void hksi_lua_pop(lua_State* state, int count)
{
	state->m_apistack.top -= count;
}

namespace hks {
class DebugInstance;
class Breakpoint;
class cclosure;

class Debugger {
	public:
	enum CallBackActions { ACTION_CONTINUE = 0 };

	const hksInstruction* m_entryPC;
	virtual void OnRegisterCallBack(DebugInstance* instance) = 0;
	virtual void OnUnRegisterCallBack(DebugInstance* instance) = 0;
	virtual bool OnPollCallback(DebugInstance* instance) = 0;
	virtual void OnTick(DebugInstance* instance) = 0;
	virtual void OnFileLoadCallback(DebugInstance* instance, const char* fileName) = 0;
	virtual void OnLoadNamedStringCallback(DebugInstance* instance, const char* name, unsigned __int64 length,
		const char* source, char* destination, unsigned __int64 destinationLength) = 0;
	virtual bool OnPrintCallBack(DebugInstance* instance, int value) = 0;
	virtual CallBackActions OnPausedCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual CallBackActions OnSteppingCallBack(DebugInstance* instance, const char* fileName, int line) = 0;
	virtual bool OnCFunctionCallBack(DebugInstance* instance, const cclosure* function) = 0;
	virtual CallBackActions OnBreakpointCallBack(DebugInstance* instance, const Breakpoint* breakpoint) = 0;

	private:
	int OnBreakpoint(DebugInstance* instance, Breakpoint* bp);
	void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
};

class DebugInstance {
	public:
	int m_savedObjects;
	int m_keepAliveObjects;
	lua_State* m_activeState;
	int Evaluate(const char* expression, int& numRets, int, int);
};

class Breakpoint {
	public:
	char m_file[512];
	char m_expression[512];
	Breakpoint* m_next;
	Breakpoint* m_nextInChain;
	lua_State* m_coroutine;
	int m_targetHitCount;
	int m_hitCount;
	int m_line;
	int m_refCount;
	int m_bpState;
	int m_hitCountExpression;
	int hitCountMatch();

	bool recordHit()
	{
		++m_hitCount;
		return hitCountMatch() != 0;
	}

	const char* expression() const
	{
		const char* condition = m_expression;
		if (!m_expression[0])
			condition = nullptr;
		return condition;
	}
};

// src: PC_PDB_2019 0x141a487c0
class Debugger_manageEntryPC {
	Debugger* debugger;

public:
	Debugger_manageEntryPC(Debugger* owner, lua_State* activeState)
	{
		if (!owner->m_entryPC) {
			debugger = owner;
			const hksInstruction* pc = nullptr;
			CallStack* callStack = &activeState->m_callStack;
			const int level = static_cast<int>(callStack->m_current - callStack->m_records);
			if (level >= 0)
				pc = callStack->getPC(activeState, level);
			owner->m_entryPC = pc == nullptr ? reinterpret_cast<const hksInstruction*>(-1LL) : pc;
		} else {
			debugger = nullptr;
		}
	}

	// Q14: Explicit cleanup keeps the default /EHsc build free of an unwind frame.
	void restore()
	{
		if (debugger)
			debugger->m_entryPC = nullptr;
	}
};

// src: PC_PDB_2019 0x141a12e10
int Debugger::OnBreakpoint(DebugInstance* instance, Breakpoint* bp)
{
	Debugger_manageEntryPC entryPC(this, instance->m_activeState);
	lua_State* coroutine = bp->m_coroutine;
	int result = 0;
	if (coroutine == nullptr || coroutine == instance->m_activeState) {
		bool shouldHit = !bp->expression();
		if (!shouldHit) {
			int status;
			int numRets;
			// Q14: Limit the output reference's lifetime to Evaluate.
			{
				int count;
				status = instance->Evaluate(bp->expression(), count, 0, 0);
				numRets = count;
			}
			if (status == 0 && numRets >= 1)
				shouldHit = hksi_lua_toboolean(instance->m_activeState, -numRets) != 0;
			hksi_lua_pop(instance->m_activeState, numRets);
		}
		if (shouldHit && bp->recordHit()) {
			CallBackActions action = OnBreakpointCallBack(instance, bp);
			HandleCallBackAction(instance, action);
			result = 1;
		}
	}
	entryPC.restore();
	return result;
}
}
}
}   // namespace f4m_141a12e10

// @f4 0x141a12f90
namespace f4m_141a12f90 {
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
    int getLevel() const { return (int)(m_current - m_records); }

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
    enum RunMode { RUN_MODE_RUN };
    enum CallBackActions { CALLBACK_CONTINUE };

    virtual ~Debugger();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual CallBackActions OnException(DebugInstance* instance, const char* source, int line, int errorCode, const char* errorMessage);  // 0x58

private:
    // Records the entry pc for the duration of a callback if none is recorded yet.
    class EntryPCScope
    {
    public:
        EntryPCScope(Debugger* debugger, lua_State* s)
        {
            if (!debugger->m_entryPC)
            {
                m_debugger = debugger;
                const hksInstruction* pc = 0;
                int level = s->m_callStack.getLevel();
                if (level >= 0)
                    pc = s->m_callStack.getPC(s, level);
                debugger->m_entryPC = pc == 0 ? (const hksInstruction*)-1 : pc;
            }
            else
            {
                m_debugger = 0;
            }
        }
        void Restore()
        {
            if (m_debugger)
                m_debugger->m_entryPC = 0;
        }
        Debugger* m_debugger;
    };

    void HandleCallBackAction(DebugInstance* instance, CallBackActions action);
    void OnLuaException(DebugInstance* instance, int errorCode, const char* errorMessage);

    const hksInstruction* m_entryPC;   // 0x08
};

// src: PC_PDB_2019 0x141a12f90
void Debugger::OnLuaException(DebugInstance* instance, int errorCode, const char* errorMessage)
{
    lua_State* s = instance->m_activeState;
    EntryPCScope scope(this, s);
    lua_Debug record;
    hksi_lua_getstack(s, 0, &record);
    hksi_lua_getinfo(s, "nSlu", &record);
    HandleCallBackAction(instance, OnException(instance, record.short_src, record.currentline, errorCode, errorMessage));
    scope.Restore();
}
}
}
}   // namespace f4m_141a12f90
