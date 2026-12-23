// src/f4staging/f4blk_141a20000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "Setting.h"
#include <new>
#include <type_traits>

// @f4 0x141a2e200
namespace f4m_141a2e200 {
namespace hkbInternal {
struct lua_State;
struct hksInstruction;
namespace hks {
struct cclosure;
struct HksClosure;
struct UserData;
struct HashTable;
struct StructInst;
struct InternString;
} // namespace hks
union HksValue {
    hks::cclosure *cClosure;
    hks::HksClosure *closure;
    hks::UserData *userData;
    hks::HashTable *table;
    hks::StructInst *tstruct;
    hks::InternString *str;
    lua_State *thread;
    void *ptr;
    float number;
    unsigned native;
    int boolean;
};
struct HksObject {
    unsigned t;
    HksValue v;
};
namespace hks {
struct CallStack {
    struct ActivationRecord {
        HksObject *m_base;
        const hksInstruction *m_returnAddress;
        short m_tailCallDepth, m_numVarargs;
        int m_numExpectedReturns;
    };
    ActivationRecord *m_records, *m_lastrecord, *m_current;
    const hksInstruction *m_current_lua_pc, *m_hook_return_addr;
    int m_hook_level;
    void recoverFromError(lua_State *, int, HksObject *);
};
struct ApiStack {
    HksObject *top, *base, *alloc_top, *bottom;
};
} // namespace hks
namespace hks {
struct HksGlobal;
struct UpValue;
struct CallSite;
struct InternString;
struct DebugHook {
    void (*m_callback)();
    int m_mask, m_count, m_counter;
    bool m_inuse;
    const hksInstruction *m_prevPC;
};
} // namespace hks
struct lua_State {
    char gcObject[16];
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    hks::UpValue *pending;
    HksObject globals, m_cEnv;
    hks::CallSite *m_callsites;
    int m_numberOfCCalls;
    void *m_context;
    hks::InternString *m_name;
    lua_State *m_next, *m_nextStateStack;
    int m_status, m_error;
    hks::DebugHook m_debugHook;
};
namespace hks {
typedef void (*ProtectedFunction)(lua_State *, void *, int, const hksInstruction *);
int runProtected(lua_State *, ProtectedFunction, void *, int);
// src: PC_PDB_2019 0x141a2e200
int runProtectedAndFixStack(lua_State *s, ProtectedFunction f, void *arg, int numResults) {
    CallStack &calls = s->m_callStack;
    int base = int(s->m_apistack.base - s->m_apistack.bottom);
    int top = int(s->m_apistack.top - s->m_apistack.bottom);
    int level = int(calls.m_current - calls.m_records);
    int depth = s->m_numberOfCCalls;
    bool inHook = s->m_debugHook.m_inuse;
    int status = runProtected(s, f, arg, numResults);
    if (status == 0) {
        HksObject *dest = s->m_apistack.bottom + top;
        HksObject *source = s->m_apistack.top - numResults;
        for (int i = 0; i < numResults; ++i)
            dest[i] = source[i];
        s->m_apistack.base = s->m_apistack.bottom + base;
        s->m_apistack.top = s->m_apistack.bottom + top + numResults;
        return 0;
    }
    HksObject *saved = s->m_apistack.bottom + top;
    s->m_numberOfCCalls = depth;
    calls.recoverFromError(s, level, saved);
    HksObject *error = s->m_apistack.top - 1;
    s->m_apistack.top = s->m_apistack.bottom + top;
    s->m_apistack.base = s->m_apistack.bottom + base;
    HksObject *slot = s->m_apistack.top;
    *slot = *error;
    s->m_apistack.top = slot + 1;
    if (s->m_debugHook.m_inuse && !inHook) {
        calls.m_hook_return_addr = 0;
        calls.m_hook_level = -2;
        s->m_debugHook.m_inuse = inHook;
    }
    return status;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2e200

// @f4 0x141a2e3a0
namespace f4m_141a2e3a0 {
// src: PC_PDB_2019 (hkbScriptInternal.obj, hkbInternal::hks::vm_call_internal @ 0x141a2e3a0)

namespace hkbInternal {

struct lua_State;
struct hksInstruction {
    unsigned int code;
};

enum HksObjectType {
    TNIL = 0,
    TIFUNCTION = 9,
    TCFUNCTION = 10
};

enum HksBytecodeSharingMode {
    HKS_BYTECODE_SHARING_OFF = 0,
    HKS_BYTECODE_SHARING_ON = 1,
    HKS_BYTECODE_SHARING_SECURE = 2
};

namespace hks {
struct cclosure;
struct HksClosure;
}

union HksValue {
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
};

struct HksObject {
    unsigned int t;
    HksValue v;
};

const char* hksi_lua_typename(lua_State* s, int t);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

namespace hks {

struct cclosure {
    char pad00[0x10];
    int (*m_function)(lua_State*);
};

struct HksClosure {
    char pad00[0x21];
#pragma pack(push, 1)
    struct MethodCache {
        const HksObject* consts;
        const hksInstruction* inst;
        unsigned short m_numRegisters;
        unsigned char m_flags;
        unsigned char num_params;
    };
#pragma pack(pop)
    MethodCache m_cache;
};

struct HksGlobal {
    char pad00[0x1c0];
    HksBytecodeSharingMode m_bytecodeSharingMode;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

class CallStack {
public:
    struct ActivationRecord {
        HksObject* m_base;
        const hksInstruction* m_returnAddress;
        short m_tailCallDepth;
        short m_numVarargs;
        int m_numExpectedReturns;
    };

private:
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    char pad18[0x18];

    void grow(lua_State* s);

    // src: PC_PDB_2019 (0x141a5c470)
    __forceinline ActivationRecord& pushRecord(lua_State* s) {
        ActivationRecord* next = m_current + 1;
        if (next == m_lastrecord) {
            grow(s);
            next = m_current + 1;
        }
        m_current = next;
        return *next;
    }

public:
    void growApiStack(lua_State* s, int n);

    template <bool B>
    HksObject* cFunctionReturn(lua_State* s, int numReturned);

    template <bool B>
    HksObject* functionCall(lua_State* s, int nresults, HksObject* func, HksObject* top, const hksInstruction* pc);

    // src: PC_PDB_2019 (0x141a4ee90)
    __forceinline HksObject* functionReturn(lua_State* s, int numReturned, HksObject* firstResult, bool isLua);

    friend void vm_call_internal(lua_State* s, void* nargs_ptr, int nresults, const hksInstruction* pc);
};

HksObject* non_function_call(lua_State* s, HksObject* func, HksObject* top);

} // namespace hks

struct lua_State {
    char pad00[0x10];
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
    char pad68[0x30];
    int m_numberOfCCalls;
};

namespace hks {

// src: PC_PDB_2019 (0x141a4ee90)
__forceinline HksObject* CallStack::functionReturn(lua_State* s, int numReturned, HksObject* firstResult, bool isLua) {
    ActivationRecord* rec = m_current;
    unsigned int expected = static_cast<unsigned int>(rec->m_numExpectedReturns);
    unsigned int available = static_cast<unsigned int>(s->m_apistack.top - firstResult);
    unsigned int actual = static_cast<unsigned int>(numReturned);
    if (available < actual) {
        actual = available;
    }
    unsigned int toCopy = (actual < expected) ? actual : expected;
    HksObject* dest = s->m_apistack.base - (rec->m_numVarargs + 1);
    for (unsigned int i = 0; i < toCopy; ++i) {
        dest[i] = firstResult[i];
    }
    HksObject* prevBase = rec->m_base;
    HksObject* newTop;
    if (expected != static_cast<unsigned int>(-1)) {
        if (isLua) {
            HksClosure* caller = (prevBase - 1)->v.closure;
            newTop = prevBase + caller->m_cache.m_numRegisters + rec->m_numVarargs;
        } else {
            newTop = dest + expected;
        }
        for (HksObject* cur = dest + toCopy; cur < newTop; ++cur) {
            cur->t = TNIL;
        }
    } else {
        newTop = dest + toCopy;
    }
    s->m_apistack.base = prevBase;
    s->m_apistack.top = newTop;
    m_current = rec - 1;
    return prevBase;
}

// src: PC_PDB_2019 (0x141a4cd70)
__forceinline int callCFunction(lua_State* s, const cclosure* c) {
    int (*fn)(lua_State*) = c->m_function;
    if (++s->m_numberOfCCalls > 128) {
        hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
    }
    int ret = fn(s);
    --s->m_numberOfCCalls;
    return ret;
}

extern int FUN_142c12c10(lua_State* s, const hksInstruction* pc, int callDepth);
extern int FUN_142c0c000(lua_State* s, const hksInstruction* pc, int callDepth);
extern int FUN_142c0f310(lua_State* s, const hksInstruction* pc, int callDepth);

void vm_call_internal(lua_State* s, void* nargs_ptr, int nresults, const hksInstruction* pc) {
    if (nresults > 0 && s->m_apistack.top + nresults > s->m_apistack.alloc_top) {
        s->m_callStack.growApiStack(s, nresults);
    }

    HksObject* top = s->m_apistack.top;
    HksObject* func = top - (reinterpret_cast<ptrdiff_t>(nargs_ptr) + 1);
    int type = func->t & 0xf;
    ptrdiff_t funcOffset = func - s->m_apistack.bottom;

    switch (type) {
    default: {
        s->m_apistack.top = non_function_call(s, func, top);
        func = s->m_apistack.bottom + funcOffset;
        type = static_cast<int>(func->t & 0xf);
        if (type == TIFUNCTION) {
            goto call_lua;
        }
        if (type == TCFUNCTION) {
            goto call_c;
        }
        hksi_luaL_error(s, "Attempt to call a %s value", hksi_lua_typename(s, type));
        break;
    }
    case TCFUNCTION:
    call_c: {
        HksObject* curTop = s->m_apistack.top;
        const cclosure* c = func->v.cClosure;
        CallStack::ActivationRecord& rec = s->m_callStack.pushRecord(s);
        rec.m_base = s->m_apistack.base;
        rec.m_tailCallDepth = 0;
        rec.m_numVarargs = 0;
        rec.m_numExpectedReturns = nresults;
        rec.m_returnAddress = pc;
        s->m_apistack.base = func + 1;
        s->m_apistack.top = curTop;
        if (static_cast<int>(s->m_apistack.alloc_top - curTop) < 20) {
            s->m_callStack.growApiStack(s, 20);
        }
        int numReturned = callCFunction(s, c);
        s->m_callStack.cFunctionReturn<false>(s, numReturned);
        break;
    }
    case TIFUNCTION:
    call_lua: {
        if (++s->m_numberOfCCalls > 128) {
            hksi_luaL_error(s, "C stack overflow: too many (%d) nested C function calls.\n", 128);
        }
        HksClosure* cl = func->v.closure;
        s->m_callStack.functionCall<true>(s, nresults, func, s->m_apistack.top, pc);
        const hksInstruction* inst = cl->m_cache.inst;
        HksBytecodeSharingMode mode = s->m_global->m_bytecodeSharingMode;
        int numReturned = 0;
        if (mode == HKS_BYTECODE_SHARING_OFF) {
            numReturned = FUN_142c12c10(s, inst, 0);
        } else if (mode == HKS_BYTECODE_SHARING_ON) {
            numReturned = FUN_142c0c000(s, inst, 0);
        } else if (mode == HKS_BYTECODE_SHARING_SECURE) {
            numReturned = FUN_142c0f310(s, inst, 0);
        }
        s->m_callStack.functionReturn(s, numReturned, s->m_apistack.top - numReturned, false);
        --s->m_numberOfCCalls;
        break;
    }
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2e3a0

// @f4 0x141a2e6a0
namespace f4m_141a2e6a0 {
// src: reasoned
class CompilerStateInterface {
public:
  virtual void VSlot0();
  virtual void VSlot1();
  virtual void VSlot2();
  virtual void VSlot3();
  virtual void VSlot4();
  virtual void VSlot5();
  virtual void VSlot6();
  virtual void VSlot7();
  virtual void VSlot8();
  virtual void VSlot9();
  virtual void VSlot10();
  virtual void VSlot11();
  virtual void VSlot12();
  virtual void VSlot13();
  virtual void VSlot14();
  virtual void VSlot15();
  virtual void VSlot16();
  virtual void VSlot17();
  virtual void VSlot18();
  virtual void VSlot19();
  virtual void VSlot20();
  virtual void VSlot21();
  virtual void VSlot22();
  virtual void VSlot23();
  virtual void VSlot24();
  virtual void VSlot25();
  virtual void VSlot26();
  virtual void VSlot27();
  virtual void VSlot28();
  virtual void VSlot29();
  virtual void VSlot30();
  virtual void VSlot31();
  virtual void VSlot32();
  virtual void VSlot33();
  virtual void VSlot34();
  virtual void VSlot35();
  virtual void VSlot36();
  virtual void VSlot37();
  virtual void VSlot38();
  virtual void VSlot39();
  virtual void VSlot40();
  virtual void VSlot41();
  virtual void VSlot42();
  virtual void VSlot43();
  virtual void VSlot44();
  virtual void VSlot45();
  virtual void VSlot46();
  virtual void VSlot47();
  virtual void VSlot48();
  virtual void VSlot49();
  virtual void VSlot50();
  virtual void VSlot51();
  virtual void VSlot52();
  virtual void VSlot53();
  virtual void VSlot54();
  virtual void VSlot55();
  virtual void VSlot56();
  virtual void VSlot57();
  virtual void VSlot58();
  virtual void VSlot59();
  virtual void VSlot60();
  virtual void VSlot61();
  virtual void VSlot62();
  virtual void VSlot63();
  virtual void VSlot64();
  virtual void VSlot65();
  virtual void VSlot66();
  virtual void VSlot67();
  virtual void VSlot68();
  virtual void VSlot69();
  virtual void VSlot70();
  virtual void VSlot71();
  virtual void VSlot72();
  virtual void VSlot73();
  virtual void VSlot74();
  virtual void VSlot75();
  virtual void VSlot76();
  virtual void VSlot77();
  virtual void VSlot78();
  virtual void VSlot79();
  virtual void VSlot80();
  virtual void VSlot81();
  virtual void VSlot82();
  virtual void VSlot83();
  virtual void VSlot84();
  virtual void VSlot85();
  virtual void VSlot86();
  virtual void VSlot87();
  virtual void VSlot88();
  virtual void VSlot89();
  virtual void VSlot90();
  virtual void VSlot91();
  virtual void VSlot92();
  virtual void VSlot93();
  virtual void VSlot94();
  virtual void VSlot95();
  virtual void VSlot96();
  virtual void VSlot97();
  virtual void VSlot98();
  virtual void VSlot99();
  virtual void VSlot100();
  virtual void VSlot101();
  virtual void VSlot102();
  virtual void VSlot103();
  virtual void VSlot104();
  virtual void VSlot105();
  virtual void VSlot106();
  virtual void VSlot107();
  virtual void VSlot108();
  virtual void VSlot109();
  virtual void VSlot110();
  virtual void VSlot111();
  virtual void VSlot112();
  virtual void VSlot113();
  virtual void VSlot114();
  virtual void VSlot115();
  virtual void VSlot116();
  virtual void VSlot117();
  virtual void VSlot118();
  virtual void VSlot119();
  virtual void VSlot120();
  virtual void VSlot121();
  virtual void VSlot122();
  virtual void VSlot123();
  virtual void VSlot124();
  virtual void VSlot125();
  virtual void VSlot126();
  virtual void VSlot127();
  virtual void VSlot128();
  virtual void VSlot129();
  virtual void VSlot130();
  virtual void VSlot131();
  virtual void VSlot132();
  virtual void VSlot133();
  virtual void VSlot134();
  virtual void VSlot135();
  virtual void VSlot136();
  virtual void VSlot137();
  virtual void VSlot138();
  virtual void VSlot139();
  virtual void VSlot140();
  virtual void VSlot141();
  virtual void VSlot142();
  virtual void VSlot143();
  virtual void VSlot144();
  virtual void VSlot145();
  virtual void* GetFunction();
};
struct Parser;
struct HksObject { int type; int pad; void* value; };
struct lua_State { char pad0[0x48]; HksObject* top; char pad1[0x28]; void* m_context; };
struct CompilerFuncData { Parser* parser; CompilerStateInterface* iface; };
void FUN_141a1ffa0(Parser* p);
void* FUN_141a2dbc0(lua_State* L, void* fn, void* ctx);
void FUN_141a2e6a0(lua_State* L, CompilerFuncData* d)
{
  FUN_141a1ffa0(d->parser);
  void* fn = d->iface->GetFunction();
  void* closure = FUN_141a2dbc0(L, fn, L->m_context);
  HksObject obj;
  obj.value = closure;
  obj.type = 9;
  HksObject* t = L->top;
  *t = obj;
  L->top = t + 1;
}
}   // namespace f4m_141a2e6a0

// @f4 0x141a2e710
namespace f4m_141a2e710 {
// Minimal stand-ins for the script VM types. Layouts and field names are from the
// Havok script runtime; // src: Havok Content Tools 2012.1.0
namespace hkbInternal {

struct lua_State;

namespace hks {

struct CallStack {
    // src: PC_PDB_2019 0x141a2e710
    char reserved[0x10];
    void growApiStack(lua_State* L, int count);
};

struct Method {
    char reserved[0x10];
    uint16_t numUpvalues;
};

struct HashTable;

struct StackValue {
    uint32_t tag;
    uint32_t padding;
    uint64_t value;
};

struct HksClosure {
    char reserved0[0x10];
    Method* method;
    char reserved1[0x20];
    void* upvalues[1];
};

struct UpvalData {
    StackValue value;
    StackValue* v;
    uint64_t reserved;
};

struct Upval {
    uint64_t flags;
    uint64_t reserved;
    UpvalData data;
};

enum AllocTypes {
    ALLOC_UPVALUE = 0x12
};

struct BytecodeReader {
    int readBytecode(const char* data);
    Method* getReadMethod();
};

void* getMemoryNoSweep(lua_State* L, size_t size, AllocTypes type);
HksClosure* createHksClosure(lua_State* L, Method* method, HashTable* env);

} // namespace hks

struct GlobalState {
    char reserved[0xb8];
    uint32_t gcState;
};

struct lua_State {
    char reserved0[0x10];
    GlobalState* global;
    hks::CallStack callStack;
    char reserved1[0x20];
    hks::StackValue* top;
    char reserved2[8];
    hks::StackValue* stackLast;
    char reserved3[0x18];
    hks::HashTable* env;
};

struct BytecodeLoaderArgs {
    hks::BytecodeReader* reader;
    const char* bytecode;
};

int hksi_lua_error(lua_State* L);

namespace hks {

// src: PC_PDB_2019 0x141a2e710
void BytecodeLoaderFuncInner(lua_State* s, BytecodeLoaderArgs* arg, int /*__formal*/, void* /*o*/)
{
    if (arg->reader->readBytecode(arg->bytecode) == 0)
        hksi_lua_error(s);

    if (s->top + 1 > s->stackLast)
        s->callStack.growApiStack(s, 1);

    hks::StackValue* slot = s->top;
    slot->tag = 0;
    s->top = slot + 1;

    hks::Method* method = arg->reader->getReadMethod();
    hks::HksClosure* closure = createHksClosure(s, method, s->env);

    hks::StackValue result;
    result.tag = 9;
    result.value = reinterpret_cast<uint64_t>(closure);
    *(hks::StackValue*)(s->top - 1) = result;

    int index = 0;
    if (index >= closure->method->numUpvalues)
        return;

    void** upvalues = closure->upvalues;
    do {
        hks::Upval* up = (hks::Upval*)getMemoryNoSweep(s, sizeof(hks::Upval), hks::ALLOC_UPVALUE);
        memset(&up->data, 0, sizeof(up->data));
        if (s->global->gcState == 1)
            up->flags |= 1;
        *upvalues = up;
        up->data.v = &up->data.value;

        method = closure->method;
        uint16_t count = method->numUpvalues;
        ++index;
        ++upvalues;
        if (index >= count)
            break;
    } while (true);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2e710

// @f4 0x141a2e820
namespace f4m_141a2e820 {
extern void FUN_141a1e230(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a2e820(uint64_t argument1,int64_t argument2)
{
  int value1;
  int64_t value2;

  FUN_141a1e230((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument2 + 0x30)), (uint64_t)(*(uint64_t *)(argument2 + 0x20)), (uint64_t)(*(uint32_t *)(argument2 + 0x18)));
  value1 = 0;
  if (0 < *(int *)(argument2 + 0x38)) {
    value2 = 0;
    do {
      FUN_141a2e820(argument1,*(uint64_t *)(*(int64_t *)(argument2 + 0x40) + value2));
      value1 = value1 + 1;
      value2 = value2 + 8;
    } while (value1 < *(int *)(argument2 + 0x38));
  }
  return;
}
}   // namespace f4m_141a2e820

// @f4 0x141a2e8a0
namespace f4m_141a2e8a0 {
extern const char DAT_142df7c20[];
extern const char DAT_142df7c70[];
extern const char DAT_142df7cc0[];

namespace hkbInternal {

struct lua_State;
struct hksInstruction;
struct BytecodeLoaderArgs;
typedef const char* (*LuaReader)(lua_State*, void*, size_t*); // src: reader callback signature

enum HksError {
    HKS_ERRSYNTAX = -4 // src: reasoned from the compile error paths
};

enum HksBytecodeSharingMode { // src: modding community
    HKS_BYTECODE_SHARING_OFF,
    HKS_BYTECODE_SHARING_ON,
    HKS_BYTECODE_SHARING_SECURE
};

struct HksCompilerSettings { // src: PC_PDB_2019 0x141a02dc0
    __declspec(nothrow) size_t getStripSize() const; // Q14: compilation errors are handled by the protected callback.

    std::aligned_storage<0x18, 8>::type options;
    HksBytecodeSharingMode bytecodeSharingMode;
};

int hksi_hks_error(lua_State*, HksError); // src: PC_PDB_2019 0x141a05240
void hksi_lua_pushlstring(lua_State*, const char*, size_t); // src: PC_PDB_2019 0x141a52750

namespace hks {

enum AllocTypes {
    ALLOC_COMPILER = 0x24 // src: reasoned from the compiler object allocation
};

struct Method;
class InternString;
class CompilerToken;

class MemoryManager { // src: PC_PDB_2019 0x141a064d0
public:
    void release(void*, size_t, AllocTypes);

private:
    std::aligned_storage<0x1c0, 8>::type allocatorState;
};

struct HksGlobal { // src: modding community
    MemoryManager memory;
    HksBytecodeSharingMode bytecodeSharingMode;
};

struct HksClosure { // src: modding community
    std::aligned_storage<0x10, 8>::type closureHeader;
    Method* method;
};

struct HksObject { // src: modding community
    int type;
    union {
        HksClosure* closure;
        double number;
    } value;
};

struct ApiStack { // src: modding community
    HksObject* top;
};

} // namespace hks

struct lua_State { // src: PC_PDB_2019 0x141a03210
    std::aligned_storage<0x10, 8>::type chunkHeader;
    hks::HksGlobal* global;
    std::aligned_storage<0x30, 8>::type callStack;
    hks::ApiStack apiStack;
};

namespace hks {

class LookaheadReader { // src: PC_PDB_2019 0x141a1b260
public:
    LookaheadReader(lua_State*, LuaReader, void*);
    int hasNextByte() const;
    char peekNextByte() const;
    static const char* reader(lua_State*, void*, size_t*);

private:
    lua_State* state;
    LuaReader read;
    void* userData;
    size_t consumed;

public:
    const char* buffer;
    size_t bufferSize;
};

class BytecodeReader { // src: PC_PDB_2019 0x141a198d0
public:
    __declspec(nothrow) BytecodeReader(lua_State*, LuaReader, void*, const char*, size_t, const HksCompilerSettings*); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) ~BytecodeReader(); // Q14: compilation errors are handled by the protected callback.

private:
    std::aligned_storage<0x90, 8>::type readerState;
};

class CompilerReader { // src: PC_PDB_2019 0x141a1e770
public:
    __declspec(nothrow) CompilerReader(lua_State*, LuaReader, void*); // Q14: compilation errors are handled by the protected callback.

private:
    lua_State* state;
    LuaReader read;
    void* userData;
    const char* current;
    const char* end;
    size_t lookahead;
};

class CompilerLexer;
class CompilerStateInterface { // src: RTTI
public:
    __declspec(nothrow) virtual ~CompilerStateInterface() {} // Q14: the compiler state uses protected callbacks.
    virtual void signalError(const char*, const CompilerToken&) = 0;
    virtual void signalError(const char*) = 0;
    virtual unsigned getCurrentLine() = 0;
    virtual InternString* getSourceName() = 0;
    virtual unsigned getLastLine() = 0;
    virtual void pushTokenText(const CompilerToken&) = 0;
    virtual CompilerLexer* getLexer() const = 0;
    virtual void setLexer(CompilerLexer*) = 0;
};

class SimpleCompilerState : public CompilerStateInterface { // src: RTTI
public:
    __declspec(nothrow) SimpleCompilerState(lua_State* s) : state(s), lexer(0), sourceName(0) {}

    void signalError(const char*, const CompilerToken&) override;
    void signalError(const char*) override;
    unsigned getCurrentLine() override;
    InternString* getSourceName() override;
    unsigned getLastLine() override;
    void pushTokenText(const CompilerToken&) override;
    CompilerLexer* getLexer() const override;
    void setLexer(CompilerLexer*) override;

private:
    lua_State* state;
    CompilerLexer* lexer;
    InternString* sourceName;
};

class HksCharacterBuffer { // src: PC_PDB_2019 0x141a1e600
public:
    __declspec(nothrow) ~HksCharacterBuffer(); // Q14: the compiler state uses protected callbacks.

private:
    lua_State* state;
    char* buffer;
    size_t length;
    size_t capacity;
};

class CompilerLexer { // src: PC_PDB_2019 0x141a1ebc0
public:
    __declspec(nothrow) CompilerLexer(lua_State*, CompilerReader, const char*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.

private:
    lua_State* state;
    HksCharacterBuffer tokenText;
    std::aligned_storage<0x70, 8>::type lexerState;
};

class CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) virtual ~CompilerParseAcceptor(); // Q14: the compiler state uses protected callbacks.
};

class CodeGenerator : public CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) CodeGenerator(lua_State*, CompilerStateInterface*, const HksCompilerSettings&); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) virtual ~CodeGenerator(); // Q14: the compiler state uses protected callbacks.

private:
    std::aligned_storage<0x9318, 8>::type generatorState;
};

class Preprocessor : public CompilerParseAcceptor { // src: RTTI
public:
    __declspec(nothrow) Preprocessor(lua_State*, CompilerParseAcceptor*, const HksCompilerSettings*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.
    __declspec(nothrow) virtual ~Preprocessor(); // Q14: the compiler state uses protected callbacks.

private:
    std::aligned_storage<0x1a00, 8>::type preprocessorState;
};

class Parser { // src: PC_PDB_2019 0x141a1ff60
public:
    __declspec(nothrow) Parser(lua_State*, CompilerLexer*, CompilerParseAcceptor*, CompilerStateInterface*); // Q14: compilation errors are handled by the protected callback.

private:
    std::aligned_storage<0x38, 8>::type parserState;
};

struct CompilerFuncArg { // src: PC_PDB_2019 0x141a484f0
    const HksCompilerSettings* settings;
    LuaReader reader;
    void* userData;
    const char* sourceName;
};

class CompilerFuncObject { // src: PC_PDB_2019 0x141a484f0
public:
    __forceinline CompilerFuncObject(lua_State* s, LookaheadReader& lookahead, CompilerFuncArg* arg)
        : reader(s, LookaheadReader::reader, &lookahead),
          state(s),
          lexer(s, reader, arg->sourceName, &state),
          generator(s, &state, *arg->settings),
          preprocessor(s, &generator, arg->settings, &state),
          acceptor(arg->settings->getStripSize() ? static_cast<CompilerParseAcceptor*>(&preprocessor) : &generator),
          parser(s, &lexer, acceptor, &state)
    {
    }

    __forceinline ~CompilerFuncObject() {}

    CompilerReader reader;
    SimpleCompilerState state;
    CompilerLexer lexer;
    CodeGenerator generator;
    Preprocessor preprocessor;
    CompilerParseAcceptor* acceptor;
    Parser parser;
};

} // namespace hks

struct BytecodeLoaderArgs { // src: PC_PDB_2019 0x141a2e710
    hks::BytecodeReader* reader;
    const char* sourceName;
};

namespace hks {

struct CompilerPasser { // src: reasoned from the protected compiler callback
    Parser* parser;
    CompilerParseAcceptor* acceptor;
};

union ProtectedCompilerArgs { // src: reasoned from the bytecode and text compilation paths
    BytecodeLoaderArgs bytecode;
    CompilerPasser source;
};

typedef void (*ProtectedFunc)(lua_State*, void*, int, const hksInstruction*);

void* getMemoryNoHeader(lua_State*, size_t, AllocTypes); // src: PC_PDB_2019 0x141a1b3a0
__declspec(nothrow) int runProtectedAndFixStack(lua_State*, ProtectedFunc, void*, int); // Q14: compilation errors are handled by the protected callback. // src: PC_PDB_2019 0x141a2e200
void BytecodeLoaderFuncInner(lua_State*, BytecodeLoaderArgs*, int, void*); // src: PC_PDB_2019 0x141a2e710
void FUN_141a2e6a0(lua_State*, void*, int, const hksInstruction*);
void FUN_141a2e820(lua_State*, Method*);

// src: PC_PDB_2019 0x141a2e8a0
void CompilerFunc(lua_State* s, CompilerFuncArg* arg, int, const hksInstruction*)
{
    ProtectedCompilerArgs passer;
    LookaheadReader lookahead(s, arg->reader, arg->userData);
    if (lookahead.hasNextByte() && lookahead.peekNextByte() == '\x1b') {
        const HksBytecodeSharingMode mode = s->global->bytecodeSharingMode;
        if (mode == HKS_BYTECODE_SHARING_OFF) {
            if (arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_OFF) {
                hksi_lua_pushlstring(s, DAT_142df7c20, 69);
                hksi_hks_error(s, HKS_ERRSYNTAX);
            }
        } else if (mode == HKS_BYTECODE_SHARING_SECURE) {
            if (arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_ON &&
                arg->settings->bytecodeSharingMode != HKS_BYTECODE_SHARING_SECURE) {
                hksi_lua_pushlstring(s, DAT_142df7c70, 73);
                hksi_hks_error(s, HKS_ERRSYNTAX);
            }
        }

        int status;
        {
            BytecodeReader reader(s, arg->reader, arg->userData, lookahead.buffer, lookahead.bufferSize, arg->settings);
            passer.bytecode.sourceName = arg->sourceName;
            passer.bytecode.reader = &reader;
            status = runProtectedAndFixStack(s, reinterpret_cast<ProtectedFunc>(BytecodeLoaderFuncInner), &passer.bytecode, 1);
        }
        if (status) {
            hksi_hks_error(s, static_cast<HksError>(status));
        }
        return;
    }

    if (s->global->bytecodeSharingMode == HKS_BYTECODE_SHARING_SECURE) {
        hksi_lua_pushlstring(s, DAT_142df7cc0, 48);
        hksi_hks_error(s, HKS_ERRSYNTAX);
    }

    void* memory = getMemoryNoHeader(s, sizeof(CompilerFuncObject), ALLOC_COMPILER);
    CompilerFuncObject* object = new (memory) CompilerFuncObject(s, lookahead, arg);
    passer.source.parser = &object->parser;
    passer.source.acceptor = object->acceptor;
    const int status = runProtectedAndFixStack(s, FUN_141a2e6a0, &passer.source, 1);
    object->~CompilerFuncObject();
    s->global->memory.release(memory, sizeof(CompilerFuncObject), ALLOC_COMPILER);

    if (status) {
        hksi_hks_error(s, static_cast<HksError>(status));
    } else if (s->global->bytecodeSharingMode == HKS_BYTECODE_SHARING_OFF) {
        FUN_141a2e820(s, s->apiStack.top[-1].value.closure->method);
    }
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a2e8a0

// @f4 0x141a2ec00
namespace f4m_141a2ec00 {
uint32_t FUN_141a2ec00(uint8_t value)
{
    return ((uint32_t)(int8_t)value >> 7) & 1;
}
}   // namespace f4m_141a2ec00

// @f4 0x141a2ec10
namespace f4m_141a2ec10 {
struct LuaState
{
    uint8_t m_pad240[0x240];  // 0x000
    int     m_pc;             // 0x240
    int     m_field244;       // 0x244
};

void* FUN_141a07be0(void* pCallStack, LuaState* pState, int pc);

void* FUN_141a2ec10(LuaState* pThis, LuaState* pState)
{
    if (pState->m_field244 != 0)
        return 0;
    return FUN_141a07be0((char*)pThis + 0x18, pThis, pState->m_pc);
}
}   // namespace f4m_141a2ec10

// @f4 0x141a2ec40
namespace f4m_141a2ec40 {
struct LuaLocal_141a2ec40 {
    uint64_t ptr;
    int32_t low;
    int32_t high;
};

struct LuaLocalInfo_141a2ec40 {
    uint8_t pad0[0x38];
    int32_t count;
    uint8_t pad3C[0x4];
    LuaLocal_141a2ec40* data;
};

struct LuaScriptContext_141a2ec40 {
    uint8_t pad0[0x20];
    uint8_t* base;
    uint8_t pad28[0x20];
    LuaLocalInfo_141a2ec40* locals;
};

namespace hkbInternal {

// src: PC_PDB_2019 0x141a2ec40
uint64_t getLuaLocal(LuaScriptContext_141a2ec40* m, uint8_t* pc, int n)
{
    if (!pc)
        return 0;
    LuaLocalInfo_141a2ec40* info = m->locals;
    if (!info)
        return 0;
    int64_t count = info->count;
    if (n > (int32_t)count)
        return 0;
    int64_t index = (pc - m->base) >> 2;
    LuaLocal_141a2ec40* locals = info->data;
    int found = 0;
    int64_t i = found;
    if (count > 0) {
        do {
            if (n <= 0)
                break;
            if (locals[i].low <= (int32_t)index && locals[i].high >= (int32_t)index)
                --n;
            if (n == 0)
                return locals[found].ptr + 0x14;
            ++found;
            ++i;
        } while (i < count);
    }
    return 0;
}

}
}   // namespace f4m_141a2ec40

// @f4 0x141a2ecb0
namespace f4m_141a2ecb0 {
// Minimal stand-ins for the script-state types (src: Havok Content Tools 2012.1.0).
struct lua_State;
struct lua_Debug;
struct HksFunction;
struct HksObject;
struct CallStack;

extern "C" {
bool FUN_141a07b80(CallStack* self, lua_State* state, int level);
void* FUN_141a2ec10(lua_State* state, lua_Debug* ar);
HksFunction* FUN_141a07ba0(CallStack* self, lua_State* state, int level);
const char* FUN_141a2ec40(void* locals, void* pc, int n);
HksObject* FUN_141a07a90(CallStack* self, lua_State* state, int level);
HksObject* FUN_141a07ae0(CallStack* self, lua_State* state, int level);
}

struct lua_Debug {
    uint8_t reserved[0x240];
    int level;
    int event;
};

struct CallStack {
    uint8_t* stackBegin;   // +0x00
    uint8_t reserved[8];
    uint8_t* stackEnd;     // +0x10
};

struct lua_State {
    uint8_t reserved[0x18];
    CallStack callStack;   // +0x18
};

struct HksFunction {
    uint8_t reserved[0x10];
    void* locals;          // +0x10
};

struct HksObject {
    uint64_t value;        // +0x00
    uint32_t type;         // +0x08
    uint32_t reserved;
};

namespace hkbInternal {

const char* getlocal(lua_State* s, lua_Debug* ar, int n) {  // src: PC_PDB_2019 0x141a2ecb0
    if (ar->event == 0) {
        const int level = ar->level;
        if (level >= 0) {
            if (level <= static_cast<int>((s->callStack.stackEnd - s->callStack.stackBegin) / 24)) {
                if (n > 0) {
                    if (FUN_141a07b80(&s->callStack, s, level)) {
                        void* pc = FUN_141a2ec10(s, ar);
                        HksFunction* function = FUN_141a07ba0(&s->callStack, s, level);
                        const char* name = FUN_141a2ec40(function->locals, pc, n);
                        if (name)
                            return name;
                    }
                    HksObject* base = FUN_141a07a90(&s->callStack, s, level);
                    HksObject* entry = base + (n - 1);
                    HksObject* top = FUN_141a07ae0(&s->callStack, s, level);
                    if (entry < top)
                        return "(*temporary)";
                }
            }
        }
    }
    return 0;
}

}
}   // namespace f4m_141a2ecb0

// @f4 0x141a2edc0
namespace f4m_141a2edc0 {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct GenericChunkHeader { unsigned long long m_flags; };
struct ChunkHeader : GenericChunkHeader { ChunkHeader *m_next; };
class InternString : public GenericChunkHeader {
public:
    unsigned long long m_lengthbits;
    unsigned m_hash;
    char m_data[30];
};
struct HksGlobal;
}
union HksValue { hks::InternString *str; };
struct HksObject {
    unsigned t;
    HksValue v;
    bool isString() const { return (t & 15) == 4; }
};
struct hksInstruction {
    unsigned code;
    static int getOpcode(unsigned code) { return static_cast<signed char>(code >> 25) & 127; }
    int opcode() const { return getOpcode(code); }
    int regA() const { return static_cast<unsigned char>(code); }
    int regB() const { return static_cast<unsigned char>(code >> 17); }
    int operandC() const { return (code >> 8) & 511; }
    int constantIndex() const { return (code >> 8) & 131071; }
};
namespace hks {
struct Method : ChunkHeader {
    template <typename T> struct Array {
        unsigned size;
        T *data;
    };
    struct LocalInfo;
    struct DebugInfo {
        unsigned line_defined, last_line_defined;
        Array<unsigned> lineInfo;
        Array<InternString *> upvalInfo;
        InternString *source, *name;
        Array<LocalInfo> localInfo;
    };
    unsigned short num_upvals, m_numRegisters;
    unsigned char num_params, m_flags;
    Array<const hksInstruction> instructions;
    Array<HksObject> constants;
    Array<Method *> children;
    DebugInfo *m_debug;
};
struct HksClosure : ChunkHeader {
    Method *m_method;
};
struct CallStack {
    const hksInstruction *getPC(lua_State *, int) const;
    int getTailCallDepth(int) const;
    bool isLua(lua_State *, int) const;
};
}
struct lua_State : hks::ChunkHeader {
    hks::HksGlobal *m_global;
    hks::CallStack m_callStack;
};
struct lua_Debug {
    int event;
    const char *name, *namewhat;
    const char *what, *source;
    int currentline, nups, nparams, ishksfunc, linedefined, lastlinedefined;
    char short_src[512];
    int callstack_level, is_tail_call;
};
}
using namespace hkbInternal;
using hkbInternal::hks::Method;
extern hks::HksClosure *FUN_141a07ba0(hks::CallStack *, lua_State *, int);
extern const char *FUN_141a2ec40(Method *, const hksInstruction *, int);
extern const char DAT_142c4bb83[], DAT_142c9e97c[], DAT_142c9d4cc[];
namespace {
enum Opcode {
    OP_GETFIELD = 0,
    OP_CALL_I = 2,
    OP_CALL_C = 3,
    OP_EQ = 4,
    OP_EQ_BK = 5,
    OP_GETGLOBAL = 6,
    OP_MOVE = 7,
    OP_SELF = 8,
    OP_GETTABLE_S = 10,
    OP_GETTABLE_N = 11,
    OP_GETTABLE = 12,
    OP_SETFIELD = 15,
    OP_SETTABLE_S = 16,
    OP_SETTABLE_S_BK = 17,
    OP_SETTABLE_N = 18,
    OP_SETTABLE_N_BK = 19,
    OP_SETTABLE = 20,
    OP_SETTABLE_BK = 21,
    OP_TAILCALL_I = 22,
    OP_TAILCALL_C = 23,
    OP_TAILCALL_M = 24,
    OP_SETGLOBAL = 27,
    OP_CALL_M = 29,
    OP_CALL = 30,
    OP_TAILCALL = 37,
    OP_GETUPVAL = 38,
    OP_ADD = 40,
    OP_ADD_BK = 41,
    OP_SUB = 42,
    OP_SUB_BK = 43,
    OP_MUL = 44,
    OP_MUL_BK = 45,
    OP_DIV = 46,
    OP_DIV_BK = 47,
    OP_MOD = 48,
    OP_MOD_BK = 49,
    OP_POW = 50,
    OP_POW_BK = 51,
    OP_UNM = 53,
    OP_TAILCALL_I_R1 = 68,
    OP_CALL_I_R1 = 69,
    OP_GETFIELD_R1 = 73,
    OP_SETFIELD_R1 = 74,
    OP_DATA = 76,
    OP_GETFIELD_MM = 88,
    OP_GETGLOBAL_MEM = 91,
};
}

extern const char DAT_142df8a10[]; // "upvalue"
extern const char DAT_142df2644[]; // "__mul"
extern const char DAT_142df2c38[]; // "__pow"
extern const char DAT_142df89f4[]; // "__mod"
extern const char DAT_142df264c[]; // "__div"
extern const char DAT_142df2660[]; // "__newindex"
extern const char DAT_142df89e0[]; // "metamethod"
extern const char DAT_142df8a00[]; // "(*stripped)"
extern const char DAT_142df2658[]; // "__index"
extern const char DAT_142df8a28[]; // "field"
extern const char DAT_142df2634[]; // "__add"
extern const char DAT_142df262c[]; // "__unm"
extern const char DAT_142df89ec[]; // "__eq"
extern const char DAT_142df263c[]; // "__sub"
extern const char DAT_142df8a20[]; // "method"
extern const char DAT_142df8a18[]; // "global"

namespace hkbInternal {
// src: PC_PDB_2019 0x141a2edc0
void getFunctionName(lua_State *s, lua_Debug *db) {
    const int level = db->callstack_level;
    db->name = 0;
    db->namewhat = DAT_142c4bb83;
    if (level < 1 || db->is_tail_call) return;
    const hksInstruction *pc = s->m_callStack.getPC(s, level - 1);
    if (s->m_callStack.getTailCallDepth(level) || !s->m_callStack.isLua(s, level - 1) || !pc)
        return;
    hks::HksClosure *closure = FUN_141a07ba0(&s->m_callStack, s, level - 1);
    unsigned callerCode = pc->code;
    Method *method = closure->m_method;
    HksObject *constants = method->constants.data;
    while (static_cast<unsigned char>(hksInstruction::getOpcode(callerCode)) == OP_DATA && pc > method->instructions.data)
        callerCode = (--pc)->code;
    switch (hksInstruction::getOpcode(callerCode)) {
    case OP_CALL_I: case OP_CALL_C: case OP_CALL_M: case OP_CALL:
    case OP_CALL_I_R1: case OP_TAILCALL_I: case OP_TAILCALL_C:
    case OP_TAILCALL_M: case OP_TAILCALL: case OP_TAILCALL_I_R1: {
        int reg = static_cast<unsigned char>(callerCode);
        for (--pc; pc >= method->instructions.data && pc < method->instructions.data + method->instructions.size;) {
            hksInstruction instruction = *pc--;
            int op = instruction.opcode();
            if (op == OP_DATA || instruction.regA() != reg) continue;
            switch (op) {
            case OP_CALL_I: case OP_CALL_C: case OP_CALL_M: case OP_CALL: case OP_CALL_I_R1:
                return;
            case OP_MOVE:
                reg = instruction.regB();
                if (reg >= method->m_numRegisters) break;
                db->namewhat = DAT_142c9d4cc;
                db->name = method->m_debug && method->m_debug->localInfo.size ?
                    FUN_141a2ec40(method, pc + 2, reg + 1) : DAT_142df8a00;
                return;
            case OP_GETUPVAL: {
                if (method->m_debug) {
                    db->namewhat = DAT_142df8a10;
                    Method::DebugInfo *debug = method->m_debug;
                    int upvalue = instruction.regB();
                    if (upvalue < int(debug->upvalInfo.size))
                        db->name = debug->upvalInfo.data[upvalue]->m_data;
                } else {
                    db->namewhat = DAT_142df8a10;
                    db->name = DAT_142df8a00;
                }
                return;
            }
            case OP_GETGLOBAL: case OP_GETGLOBAL_MEM: {
                HksObject &value = constants[instruction.constantIndex()];
                if (value.isString()) {
                    db->namewhat = DAT_142df8a18;
                    db->name = value.v.str->m_data;
                }
                return;
            }
            case OP_SELF: {
                db->namewhat = DAT_142df8a20;
                int key = instruction.operandC();
                if (key >= 256)
                    db->name = constants[key & 255].v.str->m_data;
                return;
            }
            case OP_GETTABLE: case OP_GETTABLE_S: {
                db->namewhat = DAT_142df8a28;
                int key = instruction.operandC();
                if (key >= 256) {
                    HksObject &value = constants[key & 255];
                    db->name = value.isString() ? value.v.str->m_data : DAT_142c9e97c;
                }
                return;
            }
            case OP_GETFIELD: case OP_GETFIELD_R1: {
                int field = static_cast<unsigned char>(instruction.code >> 8);
                HksObject &value = constants[field];
                db->namewhat = DAT_142df8a28;
                if (value.isString()) db->name = value.v.str->m_data;
                else db->name = DAT_142c9e97c;
                return;
            }
            }
        }
        break;
    }
    case OP_EQ: case OP_EQ_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df89ec;
        break;
    case OP_ADD: case OP_ADD_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2634;
        break;
    case OP_SUB: case OP_SUB_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df263c;
        break;
    case OP_MUL: case OP_MUL_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2644;
        break;
    case OP_DIV: case OP_DIV_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df264c;
        break;
    case OP_MOD: case OP_MOD_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df89f4;
        break;
    case OP_POW: case OP_POW_BK:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2c38;
        break;
    case OP_UNM:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df262c;
        break;
    case OP_GETFIELD: case OP_GETGLOBAL: case OP_SELF: case OP_GETTABLE_S:
    case OP_GETTABLE_N: case OP_GETTABLE: case OP_GETFIELD_R1: case OP_GETFIELD_MM: case OP_GETGLOBAL_MEM:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2658;
        break;
    case OP_SETFIELD: case OP_SETTABLE_S: case OP_SETTABLE_S_BK: case OP_SETTABLE_N:
    case OP_SETTABLE_N_BK: case OP_SETTABLE: case OP_SETTABLE_BK: case OP_SETGLOBAL: case OP_SETFIELD_R1:
        db->namewhat = DAT_142df89e0;
        db->name = DAT_142df2660;
        break;
    }
}
}
}   // namespace f4m_141a2edc0
