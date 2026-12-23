// src/f4staging/f4blk_141a10000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include <atomic>

// @f4 0x141a10000
namespace f4m_141a10000 {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    int luaL_optinteger(hkbInternal::lua_State*, int, int);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f620
    int luaL_checkinteger(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a10000 (function name)
// src: PDB 1.10.155 (parameter names)
int hkbInternal::luaL_optinteger(hkbInternal::lua_State* s, int narg, int d)
{
    int value;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            value = hkbInternal::luaL_checkinteger(s, narg);
            return value;
        }
    }
    return d;
}
}   // namespace f4m_141a10000

// @f4 0x141a10060
namespace f4m_141a10060 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* d, size_t* len);

    // src: PC_PDB_2019 0x141a10060
    const char* luaL_optlstring(lua_State* s, int narg, const char* d, size_t* len)
    {
        return hksi_luaL_optlstring(s, narg, d, len);
    }
}
}   // namespace f4m_141a10060

// @f4 0x141a10070
namespace f4m_141a10070 {
namespace hkbInternal
{
struct lua_State;
int hksi_lua_isnone(lua_State* s, int idx);
int hksi_lua_isnil(lua_State* s, int idx);
const char* hksi_luaL_checklstring(lua_State* s, int narg, unsigned __int64* l);

// src: PC_PDB_2019 0x141a10070
const char* hksi_luaL_optlstring(lua_State* s, int narg, const char* d, unsigned __int64* l)
{
    if (hksi_lua_isnone(s, narg) || hksi_lua_isnil(s, narg))
    {
        if (l && d)
            *l = strlen(d);
        return d;
    }
    return hksi_luaL_checklstring(s, narg, l);
}
}
}   // namespace f4m_141a10070

// @f4 0x141a100f0
namespace f4m_141a100f0 {
namespace hkbInternal {
    struct lua_State;
}

namespace hkbInternal {
    float luaL_optnumber(hkbInternal::lua_State*, int, float);
}

namespace hkbInternal {
    // src: PC_PDB_2019 0x141a51ee0
    int hksi_lua_isnone(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a51e00
    int hksi_lua_isnil(hkbInternal::lua_State*, int);

    // src: PC_PDB_2019 0x141a0f6e0
    float luaL_checknumber(hkbInternal::lua_State*, int);
}

// src: PC_PDB_2019 0x141a100f0 (function name)
// src: PDB 1.10.155 (parameter names)
float hkbInternal::luaL_optnumber(hkbInternal::lua_State* s, int narg, float d)
{
    int value;
    float amount;

    value = hkbInternal::hksi_lua_isnone(s, narg);
    if (value == 0)
    {
        value = hkbInternal::hksi_lua_isnil(s, narg);
        if (value == 0)
        {
            amount = hkbInternal::luaL_checknumber(s, narg);
            return amount;
        }
    }
    return d;
}
}   // namespace f4m_141a100f0

// @f4 0x141a10150
namespace f4m_141a10150 {
void FUN_141a10160();

void FUN_141a10150(void)
{
    FUN_141a10160();
    return;
}
}   // namespace f4m_141a10150

// @f4 0x141a10160
namespace f4m_141a10160 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
};

void FUN_141a429b0(Object*);

void* FUN_141a10160(Object* apArg1)
{
    if (apArg1->m0 != &apArg1->m18)
    {
        FUN_141a429b0(apArg1);
    }
    return &apArg1->m18;
}
}   // namespace f4m_141a10160

// @f4 0x141a10190
namespace f4m_141a10190 {
void FUN_141a101a0();

void FUN_141a10190(void)
{
    FUN_141a101a0();
    return;
}
}   // namespace f4m_141a10190

// @f4 0x141a101a0
namespace f4m_141a101a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
};

void FUN_141a036c0(void*, int);
void FUN_141a429b0(void*);

void FUN_141a101a0(Object* apArg1)
{
    FUN_141a429b0(apArg1);
    FUN_141a036c0(apArg1->m10, apArg1->m8);
}
}   // namespace f4m_141a101a0

// @f4 0x141a101d0
namespace f4m_141a101d0 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_ref(lua_State* s, int t);

    // src: PC_PDB_2019 0x141a101d0
    int luaL_ref(lua_State* s, int t)
    {
        return hksi_luaL_ref(s, t);
    }
}
}   // namespace f4m_141a101d0

// @f4 0x141a101e0
namespace f4m_141a101e0 {
// Havok Script (hks) auxiliary library: luaL_ref, as Lua 5.1's lauxlib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
        };
    };

    struct HksGlobal
    {
        uint8_t pad0000[0x1c8];
        HksObject m_registry;   // 0x1c8
    };

    struct HksClosure
    {
        uint8_t pad0000[0x18];
        void* m_env;            // 0x18
        uint8_t pad0020[0x10];
        HksObject m_upvals[1];  // 0x30
    };

    struct lua_State
    {
        uint8_t pad0000[0x10];
        HksGlobal* m_global;    // 0x10
        uint8_t pad0018[0x30];
        HksObject* m_top;       // 0x48
        HksObject* m_base;      // 0x50
        uint8_t pad0058[0x18];
        HksObject m_globals;    // 0x70
        HksObject m_env;        // 0x80
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TLIGHTUSERDATA = 2,
        LUA_TTABLE = 5,
        LUA_REGISTRYINDEX = -10000,
        LUA_ENVIRONINDEX = -10001,
        LUA_GLOBALSINDEX = -10002,
        LUA_REFNIL = -1,
        FREELIST_REF = 2
    };

    HksObject hks_obj_rawget_array(lua_State* L, const HksObject* t, int n);
    int hks_obj_markUsedForReffing(lua_State* L, const HksObject* t);
    size_t hksi_lua_rawlength(lua_State* L, int idx);
    void* hksi_lua_rawget_array_lud(lua_State* L, int idx, int n);
    void hksi_lua_rawset_array_lud(lua_State* L, int idx, int n, void* p);
    void hksi_lua_rawset_array(lua_State* L, int idx, int n);

    __forceinline HksObject* hks_index2adr(lua_State* L, int idx)
    {
        if (idx > LUA_REGISTRYINDEX)
        {
            if (idx > 0)
                return (L->m_base - 1) + idx;
            return L->m_top + idx;
        }
        if (idx == LUA_REGISTRYINDEX)
            return &L->m_global->m_registry;
        if (idx == LUA_GLOBALSINDEX)
            return &L->m_globals;
        if (idx == LUA_ENVIRONINDEX)
        {
            void* env = ((HksClosure*)L->m_base[-1].v)->m_env;
            L->m_env.t = LUA_TTABLE;
            L->m_env.v = env;
            return &L->m_env;
        }
        return &((HksClosure*)L->m_base[-1].v)->m_upvals[LUA_GLOBALSINDEX - 1 - idx];
    }

    __forceinline int hks_obj_type(HksObject o) { return o.t & 0xf; }
    __forceinline uint32_t hks_obj_lightuserdata(HksObject o) { return (uint32_t)(uintptr_t)o.v; }

    __forceinline unsigned hks_refvalue(lua_State* L, const HksObject* table, HksObject freelist)
    {
        if (hks_obj_type(freelist) == LUA_TLIGHTUSERDATA)
            return hks_obj_lightuserdata(freelist);
        return hks_obj_markUsedForReffing(L, table);
    }

    // src: PC_PDB_2019 0x141a101e0
    int hksi_luaL_ref(lua_State* L, int t)
    {
        HksObject* o = L->m_top - 1;
        if (o >= L->m_base && (o->t & 0xf) == LUA_TNIL)
        {
            L->m_top = o;   // remove from stack
            return LUA_REFNIL;   // 'nil' has a unique fixed reference
        }
        const HksObject* table = hks_index2adr(L, t);
        int ref = hks_refvalue(L, table, hks_obj_rawget_array(L, table, FREELIST_REF));
        if (ref == 0)   // no free elements
            ref = (int)hksi_lua_rawlength(L, t);   // create new reference
        else
        {
            if (t > LUA_REGISTRYINDEX && t <= 0)
                t = (int)(L->m_top - L->m_base) + t + 1;
            void* next = hksi_lua_rawget_array_lud(L, t, ref + 1);
            hksi_lua_rawset_array_lud(L, t, FREELIST_REF, next);   // (t)[FREELIST_REF] = t[ref]
        }
        hksi_lua_rawset_array(L, t, ref + 1);
        return ref + 1;
    }
}
}   // namespace f4m_141a101e0

// @f4 0x141a10360
namespace f4m_141a10360 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;
struct luaL_Reg;

void FUN_141a42ce0(lua_State* state, const char* libraryName, const luaL_Reg* library, int nup, int upvalueCount);

void FUN_141a10360(lua_State* state, const char* libraryName, const luaL_Reg* library, int nup)
{
    int upvalueCount = 0;
    FUN_141a42ce0(state, libraryName, library, nup, upvalueCount);
}

}
}   // namespace f4m_141a10360

// @f4 0x141a10380
namespace f4m_141a10380 {
// src: PC_PDB_2019 0x141a10380

void FUN_141a42ce0(void* L, const char* libname, const void* funcs, int unknown4, int unknown5);

void luaL_register(void* L, const char* libname, const void* funcs)
{
    FUN_141a42ce0(L, libname, funcs, 0, 0);
}
}   // namespace f4m_141a10380

// @f4 0x141a103b0
namespace f4m_141a103b0 {
extern void FUN_141a04190(uint64_t, uint64_t);
extern uint64_t FUN_141a540c0(void);

void FUN_141a103b0(uint64_t argument1)
{
  uint32_t value1;

  value1 = (uint32_t)FUN_141a540c0();
  FUN_141a04190((uint64_t)(argument1), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a103b0

// @f4 0x141a103e0
namespace f4m_141a103e0 {
void FUN_141a103f0();

void FUN_141a103e0(void)
{
    FUN_141a103f0();
    return;
}
}   // namespace f4m_141a103e0

// @f4 0x141a103f0
namespace f4m_141a103f0 {
extern uint64_t FUN_141a03dc0(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a0f470(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141a103b0(void);

void FUN_141a103f0(uint64_t argument1,uint32_t argument2,uint64_t argument3)
{
  uint64_t value1;

  value1 = FUN_141a103b0();
  value1 = FUN_141a03dc0((uint64_t)(argument1), (uint64_t)("%s expected, got %s"), (uint64_t)(argument3), (uint64_t)(value1));
  FUN_141a0f470((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(value1));
  return;
}
}   // namespace f4m_141a103f0

// @f4 0x141a10450
namespace f4m_141a10450 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_unref(lua_State* s, int t, int ref);

    // src: PC_PDB_2019 0x141a10450
    void luaL_unref(lua_State* s, int t, int ref)
    {
        hksi_luaL_unref(s, t, ref);
    }
}
}   // namespace f4m_141a10450

// @f4 0x141a10460
namespace f4m_141a10460 {
struct Container_141a10460
{
    uint8_t unk00[0x48];
    uint64_t end;      
    uint64_t begin;    
};

void* FUN_141a52fe0(Container_141a10460* container, int index, int mode);
void FUN_141a53380(Container_141a10460* container, int index, int mode, int64_t value);

void FUN_141a10460(Container_141a10460* container, int index, int count)
{
    if (count < 0)
        return;

    int slot = index;
    if ((uint32_t)(index + 9999) <= 9999)
    {
        slot = index + 1;
        slot += (int)((int64_t)(container->end - container->begin) >> 4);
    }

    void* element = FUN_141a52fe0(container, slot, 2);
    FUN_141a53380(container, slot, count, (int64_t)element);
    FUN_141a53380(container, slot, 2, (int64_t)(count - 1));
}
}   // namespace f4m_141a10460

// @f4 0x141a104f0
namespace f4m_141a104f0 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_where(lua_State* s, int lvl);

    // src: PC_PDB_2019 0x141a104f0
    void luaL_where(lua_State* s, int lvl)
    {
        hksi_luaL_where(s, lvl);
    }
}
}   // namespace f4m_141a104f0

// @f4 0x141a10500
namespace f4m_141a10500 {
namespace hkbInternal {

struct lua_State;

struct lua_Debug {
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int nparams;
    int flags;
    int linedefined;
    int lastlinedefined;
    char short_src[512];
    int i_ci;
    int tailcalls;
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);
const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

// src: PC_PDB_2019 0x141a10500
void hksi_luaL_where(lua_State* s, int lvl)
{
    lua_Debug ar;
    if (hksi_lua_getstack(s, lvl, &ar)) {
        hksi_lua_getinfo(s, "Sl", &ar);
        if (ar.currentline > 0) {
            hksi_lua_pushfstring(s, "%s:%d: ", ar.short_src, ar.currentline);
            return;
        }
    }
    hksi_lua_pushlstring(s, "", 0);
}

}
}   // namespace f4m_141a10500

// @f4 0x141a10580
namespace f4m_141a10580 {
void FUN_141a10590();

void FUN_141a10580(void)
{
    FUN_141a10590();
    return;
}
}   // namespace f4m_141a10580

// @f4 0x141a10590
namespace f4m_141a10590 {
// src: PC_PDB_2019 0x141a10590
namespace hkbInternal {
struct lua_State;

struct HksObject {
  long long type;
  long long value;
};

namespace hks {
struct HksGlobal;
struct CallSite;
struct UpValue;
struct InternString;

struct CallStack {
  void* base;
  void* top;
  void* last;
  void* current;
  void* extra;
  void* reserved;
  void growApiStack(lua_State* state, int count);
};

struct ApiStack {
  HksObject* top;
  HksObject* bottom;
  HksObject* last;
  void* reserved;
};
}  // namespace hks

struct lua_Debug {
  int event;
  const char* name;
  const char* namewhat;
  const char* what;
  const char* source;
  int currentline;
  int nups;
  int nparams;
  int isvararg;
  int linedefined;
  int lastlinedefined;
  char short_src[512];
  int i_ci;
};

struct lua_State {
  char header[16];
  hks::HksGlobal* m_global;
  hks::CallStack m_callStack;
  hks::ApiStack m_apistack;
  hks::UpValue* pending;
  HksObject globals;
  HksObject m_cEnv;
  hks::CallSite* m_callsites;
  int m_numberOfCCalls;
  void* m_context;
  hks::InternString* m_name;
  lua_State* m_next;
  lua_State* m_nextStateStack;
  int m_status;
  int m_error;
};

void hksi_lua_pushlstring(lua_State* state, const char* str, unsigned long long len);
int hksi_lua_getstack(lua_State* state, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* state, const char* what, lua_Debug* ar);
const char* hksi_lua_pushfstring(lua_State* state, const char* fmt, ...);
void hksi_lua_concat(lua_State* state, int count);

void hksi_hks_traceback(lua_State* targetstate, lua_State* tracedstate, int startlvl, int maxlevels) {
  lua_Debug ar;
  int status = tracedstate->m_status;
  int code = status > 0 ? (status > 2 ? (status != 3 ? (status == 4 ? tracedstate->m_error : 0) : -2) : 0) : 0;
  if (startlvl < 0 || (code != -2 && code != 0 && code != -100)) {
    hksi_lua_pushlstring(targetstate, "stack traceback:\n", 0x11);
    return;
  }
  int base = (int)(targetstate->m_apistack.top - targetstate->m_apistack.bottom);
  if (targetstate->m_apistack.top + 4 > targetstate->m_apistack.last)
    targetstate->m_callStack.growApiStack(targetstate, 4);
  hksi_lua_pushlstring(targetstate, "stack traceback:", 16);
  for (int level = startlvl; level < maxlevels; level++) {
    if (!hksi_lua_getstack(tracedstate, level, &ar))
      break;
    if (!hksi_lua_getinfo(tracedstate, "nSl", &ar))
      break;
    hksi_lua_pushfstring(targetstate, "\n\t%s:", ar.short_src);
    if (ar.currentline > 0)
      hksi_lua_pushfstring(targetstate, "%d:", ar.currentline);
    if (ar.name && *ar.name)
      hksi_lua_pushfstring(targetstate, " in function '%s'", ar.name);
    else {
      switch (*ar.what) {
        case 'C':
        case 't':
          hksi_lua_pushlstring(targetstate, " ?", 2);
          break;
        case 'm':
          hksi_lua_pushlstring(targetstate, " in main chunk", 14);
          break;
        default:
          hksi_lua_pushfstring(targetstate, " in function <%s:%d>", ar.short_src, ar.linedefined);
          break;
      }
    }
    hksi_lua_concat(targetstate, (int)(targetstate->m_apistack.top - targetstate->m_apistack.bottom) - base);
  }
}
}  // namespace hkbInternal
}   // namespace f4m_141a10590

// @f4 0x141a10790
namespace f4m_141a10790 {
void FUN_141a107a0();

void FUN_141a10790(void)
{
    FUN_141a107a0();
    return;
}
}   // namespace f4m_141a10790

// @f4 0x141a107a0
namespace f4m_141a107a0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?hksi_hksL_loadbuffer@hkbInternal@@YAHPEAUlua_State@1@AEBUHksCompilerSettings@1@PEBD_K2@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal {
	struct HksCompilerSettings
	{
		enum BytecodeSharingFormat {};
		enum IntLiteralOptions {};
		int m_emitStructCode;
		const char** m_stripNames;
		int m_emitGlobalMemoization;
		int _m_isHksGlobalMemoTestingMode;
		hkbInternal::HksCompilerSettings::BytecodeSharingFormat m_bytecodeSharingFormat;
		hkbInternal::HksCompilerSettings::IntLiteralOptions m_enableIntLiterals;
		void* m_debugMap;
	};
}
namespace hkbInternal {
	int hksi_hks_load(hkbInternal::lua_State * s, hkbInternal::HksCompilerSettings const & options, char const * (__cdecl*)(hkbInternal::lua_State *,void *,unsigned __int64 *), void * readerData, char const * chunkName);
}
// ref: Lua 5.1.5 lauxlib.c luaL_loadbuffer (MIT), the base of Havok Script
namespace hkbInternal {
const char* FUN_141a42c90(lua_State* s, void* ud, unsigned __int64* size);
static void cleanFileName(const char* src, char* dst)
{
    char* start = dst;
    char* slash = dst;
    while (*src != '\0')
    {
        char c = *src++;
        if (c == '\\')
        {
            c = '/';
        }
        if (c == '/' && dst > start && dst[-1] == '/')
        {
            continue;
        }
        if (c == '.' && (dst == start || dst[-1] == '/'))
        {
            char next = *src;
            if (next == '/' || next == '\\' || next == '\0')
            {
                if (next != '\0')
                {
                    ++src;
                }
                continue;
            }
            if (next == '.' && (src[1] == '/' || src[1] == '\\' || src[1] == '\0'))
            {
                if (src[1] != '\0')
                {
                    src += 2;
                }
                else
                {
                    ++src;
                }
                if (slash > start)
                {
                    dst = slash;
                    while (dst > start && dst[-1] != '/')
                    {
                        --dst;
                    }
                    slash = dst;
                }
                continue;
            }
        }
        if (c == '/')
        {
            slash = dst;
        }
        *dst++ = c;
    }
    *dst = '\0';
}
struct LoadBufferData { const char* buff; unsigned __int64 sz; };
int FUN_141a107a0(lua_State* s, const HksCompilerSettings& options, const char* buff, unsigned __int64 sz, const char* name)
{
    LoadBufferData readerData;
    readerData.buff = buff;
    readerData.sz = sz;
    char cleanedFilename[259];
    const char* chunkName = name;
    char* dst = cleanedFilename;
    if (name != buff && strlen(name) < 259)
    {
        if (*name != '=' && *name != '@')
        {
            cleanedFilename[0] = '@';
            dst = cleanedFilename + 1;
        }
        cleanFileName(name, dst);
        chunkName = cleanedFilename;
    }
    return hksi_hks_load(s, options, FUN_141a42c90, &readerData, chunkName);
}
}
}   // namespace f4m_141a107a0

// @f4 0x141a10830
namespace f4m_141a10830 {
extern uint8_t DAT_142dfbef4[];
extern void FUN_141a05f50(uint64_t, uint64_t, uint64_t, uint64_t);
extern void FUN_141a10790(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a10830(uint64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4, uint64_t argument5)
{
  uint8_t buffer118 [272];

  FUN_141a05f50((uint64_t)(buffer118), (uint64_t)(0x104), (uint64_t)(DAT_142dfbef4), (uint64_t)(argument5));
  FUN_141a10790((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4), (uint64_t)(buffer118));
  return;
}
}   // namespace f4m_141a10830

// @f4 0x141a108c0
namespace f4m_141a108c0 {
namespace hkbInternal {
struct lua_State { };
struct HksCompilerSettings { };

extern "C" int FUN_141a107a0(lua_State* s, const HksCompilerSettings& options,
                             const char* str, size_t len, const char* chunkName);

// Reads the string as a byte sequence through a field that starts one byte
// into the wrapper, then loads it with the same name used for the chunk.
// src: PC_PDB_2019 0x141a108c0
int hksi_hksL_loadstring(lua_State* s, const HksCompilerSettings& options,
                         const char* str)
{
    struct Bytes {
        char prefix;
        char data[1];
    };
    const Bytes* bytes = (const Bytes*)(str - 1);
    size_t n = (size_t)-1;
    do { ++n; } while (bytes->data[n] != 0);
    return FUN_141a107a0(s, options, str, n, str);
}
}
}   // namespace f4m_141a108c0

// @f4 0x141a108f0
namespace f4m_141a108f0 {
// Stand-in types: only the members this function touches.
namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    struct HksFile;
    struct HksCompilerSettings;

    namespace hks
    {
        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
        };
    }

    struct lua_State
    {
        char pad0[0x48];
        hks::ApiStack m_apistack;
    };

    typedef void* (*lua_Alloc)(void* ud, void* ptr, unsigned __int64 osize, unsigned __int64 nsize);
    typedef const char* (*lua_Reader)(lua_State* s, void* data, unsigned __int64* size);

    // Reader state handed to the chunk loader.
    struct FileReaderData
    {
        int offset;
        HksFile* file;
        char buffer[0x800];
    };

    HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc allocator, void* allocatorUD);
    int hksf_fclose(HksFile* file, bool freeFile);
    int return_file_error(lua_State* s, const char* filename);
    void cleanFileName(const char* filename, char* cleaned);
    const char* lua_pushfstring(lua_State* s, const char* fmt, ...);
    void lua_remove(lua_State* s, int index);
}

hkbInternal::lua_Alloc FUN_141a03340(hkbInternal::lua_State* s, void** ud);
int FUN_141a42a90(hkbInternal::HksFile* file);
const char* FUN_141a42bf0(hkbInternal::lua_State* s, void* data, unsigned __int64* size);
int FUN_141a034b0(hkbInternal::lua_State* s, const hkbInternal::HksCompilerSettings& options, hkbInternal::lua_Reader reader, void* data, const char* chunkname);
extern const char DAT_142dfbeec[];
extern const char DAT_142dfbef0[];

namespace hkbInternal
{
    // src: PC_PDB_2019 0x141a108f0
    // Opens a script file, loads it as a chunk named "@<cleaned name>" and closes it again.
    int hksL_loadfile(lua_State* s, const HksCompilerSettings& options, const char* filename)
    {
        void* allocatorUD;
        lua_Alloc allocator = FUN_141a03340(s, &allocatorUD);
        HksFile* file = hksf_fopen(filename, DAT_142dfbeec, allocator, allocatorUD);
        if (!file)
            return return_file_error(s, filename);

        char cleanedFilename[0x110];
        cleanFileName(filename, cleanedFilename);
        const char* chunkname = lua_pushfstring(s, DAT_142dfbef0, cleanedFilename);
        int top = (int)(s->m_apistack.top - s->m_apistack.base);

        FileReaderData fileReaderData;
        fileReaderData.file = file;
        fileReaderData.offset = FUN_141a42a90(file);
        int result = FUN_141a034b0(s, options, FUN_141a42bf0, &fileReaderData, chunkname);
        lua_remove(s, top);
        hksf_fclose(file, true);
        return result;
    }
}
}   // namespace f4m_141a108f0

// @f4 0x141a109f0
namespace f4m_141a109f0 {
void FUN_141a10a00();

void FUN_141a109f0(void)
{
    FUN_141a10a00();
    return;
}
}   // namespace f4m_141a109f0

// @f4 0x141a10a00
namespace f4m_141a10a00 {
void FUN_141a103f0(void*, int, const char*);
int FUN_141a540c0(void*, int);

void FUN_141a10a00(void* apArg1, int apArg2)
{
    if (FUN_141a540c0(apArg1, apArg2) != 5)
    {
        if (FUN_141a540c0(apArg1, apArg2) != 0xc)
        {
            FUN_141a103f0(apArg1, apArg2, "table/struct");
        }
    }
}
}   // namespace f4m_141a10a00

// @f4 0x141a10a50
namespace f4m_141a10a50 {
// Havok Script (hks) auxiliary library: hksL_totable, replaces the table (or struct) on top of the stack
// by a plain-table copy of it, keeping its metatable.
namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    namespace hks
    {
        class CallStack
        {
        public:
            void growApiStack(lua_State* L, int extra);
        };

        struct HashPart
        {
            uint8_t pad0000[0x1c];
            unsigned int m_hashMask;   // 0x1c
            uint8_t pad0020[0x10];
            int m_arraySize;           // 0x30
        };

        struct TableHeader
        {
            uint8_t pad0000[0x18];
            int* m_size;          // 0x18
            void* m_sentinel;     // 0x20
            HashPart* m_extra;    // 0x28
        };
    }

    struct lua_State
    {
        uint8_t pad0000[0x18];
        hks::CallStack m_callStack;   // 0x18
        uint8_t pad0019[0x2f];
        HksObject* m_top;             // 0x48
        HksObject* m_base;            // 0x50
        HksObject* m_stackEnd;        // 0x58
    };

    enum
    {
        LUA_TNIL = 0,
        HKS_TTABLE_OR_STRUCT = 12
    };

    void FUN_141a0f870(lua_State* L, int narg, int t);   // luaL_checktype
    void lua_createtable(lua_State* L, int narr, int nrec);
    int hksi_lua_next(lua_State* L, int idx);
    void hksi_lua_rawset(lua_State* L, int idx);
    int hksi_lua_getmetatable(lua_State* L, int idx);
    int hksi_lua_setmetatable(lua_State* L, int idx);

    __forceinline int hksi_lua_gettop(lua_State* L)
    {
        return (int)(L->m_top - L->m_base);
    }

    __forceinline void hksi_lua_pushvalue(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    __forceinline void hksi_lua_remove(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        if (idx > 0)
            idx = idx - (int)(top - L->m_base) - 1;   // as an index from the top
        ptrdiff_t n = idx;
        if (idx < 0)
        {
            HksObject* p = top + n;
            __movsq((unsigned __int64*)p, (unsigned __int64*)(p + 1), ((size_t)(-n) << 4) >> 3);
        }
        L->m_top = top - 1;
    }

    // src: PC_PDB_2019 0x141a10a50
    void hksL_totable(lua_State* L)
    {
        if (L->m_top + 5 > L->m_stackEnd)
            L->m_callStack.growApiStack(L, 5);
        FUN_141a0f870(L, -1, HKS_TTABLE_OR_STRUCT);
        int t = hksi_lua_gettop(L);
        const hks::TableHeader* h = (const hks::TableHeader*)L->m_top[-1].v;
        int narr = 0;
        int nrec = *h->m_size;
        if (h->m_sentinel != 0)
            --nrec;
        if (const hks::HashPart* extra = h->m_extra)
        {
            nrec += ((extra->m_hashMask + 1) >> 1) - 1;
            narr = extra->m_arraySize;
        }
        lua_createtable(L, narr, nrec);
        int copy = hksi_lua_gettop(L);
        hksi_lua_pushnil(L);
        while (hksi_lua_next(L, t))
        {
            hksi_lua_pushvalue(L, -2);
            hksi_lua_pushvalue(L, -2);
            hksi_lua_rawset(L, copy);
            L->m_top -= 1;
        }
        if (hksi_lua_getmetatable(L, t))
            hksi_lua_setmetatable(L, copy);
        hksi_lua_remove(L, t);
    }
}
}   // namespace f4m_141a10a50

// @f4 0x141a10be0
namespace f4m_141a10be0 {
void FUN_141a42ce0(void* apState, const char* apLibName, const void* apRegs, int aiFlag, int aiIsHksFunc);

// src: PC_PDB_2019 0x141a10be0
void FUN_141a10be0(void* apState, const char* apLibName, const void* apRegs, int aiIsHksFunc)
{
    FUN_141a42ce0(apState, apLibName, apRegs, 0, aiIsHksFunc);
}
}   // namespace f4m_141a10be0

// @f4 0x141a10c00
namespace f4m_141a10c00 {
extern const char DAT_142c937ec[];
extern const char DAT_142c937f4[];
extern const char DAT_142c9c200[];
extern const unsigned char DAT_142df36e0[3];
extern const char DAT_142dfbfc8[];
extern const char DAT_142dfbfd8[];

namespace hkbInternal
{
    struct HksObject;
    struct lua_State;
    struct lua_Debug;

    namespace hks
    {
        struct HksGlobal;
        struct UpValue;
        struct CallSite;
        struct InternString;

        struct CallStack
        {
            unsigned __int64 unknown_00;
            unsigned __int64 unknown_08;
            unsigned __int64 unknown_10;
            unsigned __int64 unknown_18;
            unsigned __int64 unknown_20;
            unsigned __int64 unknown_28;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct DebugHook
        {
            void (*m_callback)(lua_State*, lua_Debug*);
            int m_mask;
            int m_count;
            int m_counter;
            bool m_inuse;
            const void* m_prevPC;
        };
    }

    union HksValue
    {
        void* ptr;
        float number;
        unsigned int native;
        int boolean;
    };

    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State
    {
        unsigned __int64 unknown_00;
        unsigned __int64 unknown_08;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
        hks::UpValue* pending;
        HksObject globals;
        HksObject m_cEnv;
        hks::CallSite* m_callsites;
        int m_numberOfCCalls;
        int unknown_9c;
        void* m_context;
        hks::InternString* m_name;
        lua_State* m_next;
        lua_State* m_nextStateStack;
        int m_status;
        int m_error;
        hks::DebugHook m_debugHook;
    };

    void hksL_tostring(lua_State* s, int index);
    int hksi_lua_type(lua_State* s, int index);
    HksObject hks_obj_newlstringhashed(lua_State* s, const char* text, unsigned __int64 length, unsigned int hash);
    void hksi_lua_pushlstring(lua_State* s, const char* text, unsigned __int64 length);
    void hksi_lua_pushvalue(lua_State* s, int index);
    int hksi_lua_toboolean(lua_State* s, int index);
    const void* hksi_lua_topointer(lua_State* s, int index);
    const char* hks_obj_tolstring(lua_State* s, HksObject* value, unsigned __int64* length);
    const char* lua_typename(lua_State* s, int type);
    const char* lua_pushfstring(lua_State* s, const char* format, ...);

    __forceinline void push_lstring_hashed(lua_State* s, const char* str, unsigned __int64 len, unsigned int hash)
    {
        HksObject val = hks_obj_newlstringhashed(s, str, len, hash);
        HksObject* top = s->m_apistack.top;
        *top = val;
        s->m_apistack.top = top + 1;
    }
}

void hkbInternal::hksL_tostring(hkbInternal::lua_State* s, int index) // src: PC_PDB_2019 0x141a10c00
{
    using namespace hkbInternal;
    int type = hksi_lua_type(s, index);
    switch (type)
    {
    case -1:
        push_lstring_hashed(s, DAT_142c9c200, 4, 0x8D0E7465u);
        return;
    case 0:
    {
        const unsigned char* k = DAT_142df36e0;
        unsigned int len = 3;
        unsigned int a = 0x6B6F7268u;
        unsigned int b = 0x6B6F7268u;
        unsigned int c = 0x6B6F7268u;
        switch (len)
        {
        case 3: a += static_cast<unsigned int>(k[2]) << 8;
        case 2: a += static_cast<unsigned int>(k[1]) << 16;
        case 1: a += static_cast<unsigned int>(k[0]) << 24;
        }
        c ^= b; c -= _rotl(b, 14);
        a ^= c; a -= _rotl(c, 11);
        b ^= a; b -= _rotr(a, 7);
        c ^= b; c -= _rotl(b, 16);
        a ^= c; a -= _rotl(c, 4);
        b ^= a; b -= _rotl(a, 14);
        c ^= b; c -= _rotr(b, 8);
        push_lstring_hashed(s, reinterpret_cast<const char*>(DAT_142df36e0), 3, c);
        return;
    }
    case 1:
    {
        unsigned __int64 length;
        const char* text = hksi_lua_toboolean(s, index) ? DAT_142c937f4 : DAT_142c937ec;
        if (text == nullptr)
        {
            HksObject* top = s->m_apistack.top;
            top->t = 0;
            s->m_apistack.top = top + 1;
            return;
        }
        length = strlen(text);
        hksi_lua_pushlstring(s, text, length);
        return;
    }
    case 3:
        hksi_lua_pushvalue(s, index);
        {
            HksObject* top = s->m_apistack.top - 1;
            if (top >= s->m_apistack.base)
            {
                hks_obj_tolstring(s, top, nullptr);
            }
        }
        return;
    case 4:
        hksi_lua_pushvalue(s, index);
        return;
    case 11:
        lua_pushfstring(s, DAT_142dfbfc8, 0, 0);
        return;
    default:
    {
        const void* value = hksi_lua_topointer(s, index);
        const char* typeName = lua_typename(s, type);
        lua_pushfstring(s, DAT_142dfbfd8, typeName, value);
        std::atomic_signal_fence(std::memory_order_seq_cst);
        return;
    }
    }
}
}   // namespace f4m_141a10c00

// @f4 0x141a10e60
namespace f4m_141a10e60 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?Create@Breakpoint@hks@hkbInternal@@SAPEAV123@PEAVDebugger@23@PEBDH@Z
// unit:   -Zi -W4 -WX- -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -Gd -TP
// source: Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
namespace hkbInternal {
	struct HksCompilerSettings;
}
namespace hkbInternal {
	struct HksObject;
}
namespace hkbInternal {
	union HksValue;
}
namespace hkbInternal { namespace LuaPlus {
	class LuaObject;
}}
namespace hkbInternal { namespace hks {
	struct ApiStack;
}}
namespace hkbInternal { namespace hks {
	class Breakpoint;
}}
namespace hkbInternal { namespace hks {
	class BreakpointList;
}}
namespace hkbInternal { namespace hks {
	struct CallSite;
}}
namespace hkbInternal { namespace hks {
	class CallStack;
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader;
}}
namespace hkbInternal { namespace hks {
	class ChunkList;
}}
namespace hkbInternal { namespace hks {
	struct DebugHook;
}}
namespace hkbInternal { namespace hks {
	class DebugInstance;
}}
namespace hkbInternal { namespace hks {
	class Debugger;
}}
namespace hkbInternal { namespace hks {
	class GarbageCollector;
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader;
}}
namespace hkbInternal { namespace hks {
	struct HashTable;
}}
namespace hkbInternal { namespace hks {
	struct HksClosure;
}}
namespace hkbInternal { namespace hks {
	struct HksGcWeights;
}}
namespace hkbInternal { namespace hks {
	struct HksGlobal;
}}
namespace hkbInternal { namespace hks {
	class InternString;
}}
namespace hkbInternal { namespace hks {
	class MemoryManager;
}}
namespace hkbInternal { namespace hks {
	struct Metatable;
}}
namespace hkbInternal { namespace hks {
	struct Method;
}}
namespace hkbInternal { namespace hks {
	struct ProtoList;
}}
namespace hkbInternal { namespace hks {
	union ResumeData_Entry;
}}
namespace hkbInternal { namespace hks {
	struct RuntimeProfileData;
}}
namespace hkbInternal { namespace hks {
	class StaticStringCache;
}}
namespace hkbInternal { namespace hks {
	class StringPinner;
}}
namespace hkbInternal { namespace hks {
	class StringTable;
}}
namespace hkbInternal { namespace hks {
	class StructInst;
}}
namespace hkbInternal { namespace hks {
	class StructProto;
}}
namespace hkbInternal { namespace hks {
	class UpValue;
}}
namespace hkbInternal { namespace hks {
	struct UserData;
}}
namespace hkbInternal { namespace hks {
	struct WeakStack_Entry;
}}
namespace hkbInternal { namespace hks {
	struct cclosure;
}}
namespace hkbInternal {
	struct hksInstruction;
}
namespace hkbInternal {
	struct lua_State;
}
namespace hkbInternal {
	enum HksBytecodeEndianness {};
}
namespace hkbInternal {
	enum HksBytecodeSharingMode {};
}
namespace hkbInternal {
	enum HksError {};
}
namespace hkbInternal { namespace hks {
	class Breakpoint
	{
	public:
		enum bpStates {};
		enum expressionTypes {};
		static hkbInternal::hks::Breakpoint * Create(hkbInternal::hks::Debugger * parent, char const * file, int line);
		char m_file[512];
		char m_expression[512];
		hkbInternal::hks::Breakpoint* m_next;
		hkbInternal::hks::Breakpoint* m_nextInChain;
		hkbInternal::lua_State* m_coroutine;
		int m_targetHitCount;
		int m_hitCount;
		int m_line;
		int m_refCount;
		hkbInternal::hks::Breakpoint::bpStates m_bpState;
		hkbInternal::hks::Breakpoint::expressionTypes m_hitCountExpression;
	};
}}
namespace hkbInternal {
	union HksValue
	{
		union
		{
			hkbInternal::hks::cclosure* cClosure;
			hkbInternal::hks::HksClosure* closure;
			hkbInternal::hks::UserData* userData;
			hkbInternal::hks::HashTable* table;
			hkbInternal::hks::StructInst* tstruct;
			hkbInternal::hks::InternString* str;
			hkbInternal::lua_State* thread;
			void* ptr;
			float number;
			unsigned int native;
			int boolean;
		};
	};
}
namespace hkbInternal {
	struct HksObject
	{
		unsigned int t;
		hkbInternal::HksValue v;
	};
}
namespace hkbInternal { namespace hks {
	struct ApiStack
	{
		hkbInternal::HksObject* top;
		hkbInternal::HksObject* base;
		hkbInternal::HksObject* alloc_top;
		hkbInternal::HksObject* bottom;
	};
}}
namespace hkbInternal { namespace hks {
	class CallStack
	{
	public:
		struct ActivationRecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_records;
		hkbInternal::hks::CallStack::ActivationRecord* m_lastrecord;
		hkbInternal::hks::CallStack::ActivationRecord* m_current;
		const hkbInternal::hksInstruction* m_current_lua_pc;
		const hkbInternal::hksInstruction* m_hook_return_addr;
		int m_hook_level;
	};
}}
namespace hkbInternal { namespace hks {
	class GenericChunkHeader
	{
	public:
		unsigned __int64 m_flags;
	};
}}
namespace hkbInternal { namespace hks {
	class ChunkHeader : public hkbInternal::hks::GenericChunkHeader
	{
	public:
		hkbInternal::hks::ChunkHeader* m_next;
	};
}}
namespace hkbInternal { namespace hks {
	struct DebugHook
	{
		void* m_callback;
		int m_mask;
		int m_count;
		int m_counter;
		bool m_inuse;
		const hkbInternal::hksInstruction* m_prevPC;
	};
}}
namespace hkbInternal {
	struct lua_State : public hkbInternal::hks::ChunkHeader
	{
		enum Status {};
		hkbInternal::hks::HksGlobal* m_global;
		hkbInternal::hks::CallStack m_callStack;
		hkbInternal::hks::ApiStack m_apistack;
		hkbInternal::hks::UpValue* pending;
		hkbInternal::HksObject globals;
		hkbInternal::HksObject m_cEnv;
		hkbInternal::hks::CallSite* m_callsites;
		int m_numberOfCCalls;
		void* m_context;
		hkbInternal::hks::InternString* m_name;
		hkbInternal::lua_State* m_next;
		hkbInternal::lua_State* m_nextStateStack;
		hkbInternal::lua_State::Status m_status;
		hkbInternal::HksError m_error;
		hkbInternal::hks::DebugHook m_debugHook;
	};
}
namespace hkbInternal { namespace hks {
	class BreakpointList
	{
	public:
		hkbInternal::hks::Breakpoint* m_list[128];
		hkbInternal::hks::Debugger* m_parent;
		hkbInternal::hks::Breakpoint* m_first;
	};
}}
namespace hkbInternal { namespace hks {
	class Debugger
	{
	public:
		enum RunMode {};
		virtual ~Debugger();
		void * Allocate(void * ptr, unsigned __int64 oSize, unsigned __int64 nSize);
		const hkbInternal::hksInstruction* m_entryPC;
		hkbInternal::hks::Debugger::RunMode m_runMode;
		int m_targetCallstackLevel;
		hkbInternal::lua_State* m_targetState;
		int m_stackLevelLineNumTracking[64];
		void* m_allocatorFunction;
		void* m_allocatorUserData;
		unsigned __int64 m_allocated;
		hkbInternal::hks::BreakpointList m_breakpoints;
		hkbInternal::hks::DebugInstance* m_head;
		hkbInternal::lua_State* m_profilerState;
		unsigned __int64 m_lastTime;
		int m_ToggleProfile;
	};
}}
namespace hkbInternal {
	void hkss_stringCopy(char * destination, unsigned __int64 destinationSize, char const * source);
}
namespace hkbInternal { namespace hks {
Breakpoint* Breakpoint::Create(Debugger* parent, const char* file, int line)
{
    Breakpoint* bp = (Breakpoint*)parent->Allocate(0, 0, sizeof(Breakpoint));
    hkss_stringCopy(bp->m_file, 512, file);
    bp->m_expression[0] = 0;
    bp->m_next = 0;
    bp->m_nextInChain = 0;
    bp->m_coroutine = 0;
    bp->m_targetHitCount = 0;
    bp->m_hitCount = 0;
    bp->m_line = line;
    bp->m_refCount = 0;
    bp->m_bpState = (bpStates)0;
    bp->m_hitCountExpression = (expressionTypes)2;
    return bp;
}
}}
}   // namespace f4m_141a10e60

// @f4 0x141a10ef0
namespace f4m_141a10ef0 {
void FUN_141a12ac0(void*, void*, int, int);

void FUN_141a10ef0(void* apArg1, void* apArg2)
{
    FUN_141a12ac0(apArg2, apArg1, 0x430, 0);
}
}   // namespace f4m_141a10ef0

// @f4 0x141a10f80
namespace f4m_141a10f80 {
extern uint64_t FUN_141a10f10(uint64_t, uint64_t);

uint64_t FUN_141a10f80(int64_t argument1,int64_t argument2)
{
  int value1;
  int64_t value2;
  char value3;
  int *value4;
  uint32_t value5;

  value2 = *(int64_t *)(argument2 + 0x48);
  value1 = *(int *)(argument1 + 0x420);
  if (value2 != 0) {
    value3 = (char)FUN_141a10f10((uint64_t)(argument1), (uint64_t)(*(int64_t *)(value2 + 0x28) + 0x14));
    if (value3 != '\0') {
      value5 = 0;
      if (*(uint32_t *)(value2 + 8) != 0) {
        value4 = *(int **)(value2 + 0x10);
        do {
          if (*value4 == value1) {
            return 1;
          }
          value5 = value5 + 1;
          value4 = value4 + 1;
        } while (value5 < *(uint32_t *)(value2 + 8));
      }
    }
  }
  return 0;
}
}   // namespace f4m_141a10f80

// @f4 0x141a10ff0
namespace f4m_141a10ff0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace hkbInternal {
namespace hks {

class Debugger;
class Breakpoint;

class BreakpointList
{
public:
    Breakpoint* m_list[128];
    Debugger* m_parent;
    Breakpoint* m_first;

    void FUN_141a10ff0(Debugger* parent);
};

}
}

void hkbInternal::hks::BreakpointList::FUN_141a10ff0(Debugger* parent)
{
    for (uint32_t index = 0; index < 128; ++index)
        m_list[index] = nullptr;
    m_parent = parent;
    m_first = nullptr;
}
}   // namespace f4m_141a10ff0
