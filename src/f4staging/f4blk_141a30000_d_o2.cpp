// src/f4staging/f4blk_141a30000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <time.h>
#include "hkPlanarPrelude.h"
#include <string.h>

// @f4 0x141a3d030
namespace f4m_141a3d030 {
namespace hkbInternal
{
    struct lua_State;
}

int FUN_141a10000(hkbInternal::lua_State* L, int arg, int fallback);

extern "C" __declspec(dllimport) __declspec(noreturn) void exit(int code);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d030
int os_exit(hkbInternal::lua_State* L)
{
    int code = FUN_141a10000(L, 1, 1);
    exit(code);
}

} }
}   // namespace f4m_141a3d030

// @f4 0x141a3d050
namespace f4m_141a3d050 {
struct Object_141a3d050 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
};

struct State_141a3d050 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    Object_141a3d050* begin;
    Object_141a3d050* end;
};

void* FUN_141a0f680(State_141a3d050* state, uint32_t index, uint32_t unused);
int FUN_141a16ee0(void* handle);
void FUN_141a3ad10(State_141a3d050* state, void* handle);

int FUN_141a3d050(State_141a3d050* state)
{
    void* handle = FUN_141a0f680(state, 1, 0);
    if (FUN_141a16ee0(handle)) {
        Object_141a3d050* begin = state->begin;
        Object_141a3d050* end = state->end;
        while (begin < end) {
            begin->unk00 = 0;
            begin += 1;
        }
        end->unk00 = 0;
        state->begin = end + 1;
        FUN_141a3ad10(state, handle);
        return 3;
    }
    Object_141a3d050* begin = state->begin;
    Object_141a3d050* end = state->end;
    while (begin < end) {
        begin->unk00 = 0;
        begin += 1;
    }
    end->unk08 = 1;
    end->unk00 = 1;
    state->begin = end + 1;
    return 1;
}
}   // namespace f4m_141a3d050

// @f4 0x141a3d110
namespace f4m_141a3d110 {
struct LuaState
{
    uint8_t pad0[0x48];
    void* m48;
    void* m50;
};

struct Object3
{
    int m0;
    uint8_t pad4[0x4];
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

void* FUN_141a0f680(void*, int, int) throw();
int FUN_141a16ef0(void*, void*) throw();
void FUN_141a3ad10(LuaState*, char const*) throw();

int FUN_141a3d110(LuaState* s)
{
    char const* from = (char const*)FUN_141a0f680(s, 0 + 1, 0);
    char const* to = (char const*)FUN_141a0f680(s, 0 + 2, 0);
    int result3 = FUN_141a16ef0((void*)from, (void*)to);
    if (result3 != 0)
    {
        void* cur = s->m48;
        void* end = s->m50;
        if ((uint8_t*)cur < (uint8_t*)end)
        {
            do
            {
                *(int*)cur = 0;
                cur = (uint8_t*)cur + 0x10;
            } while ((uint8_t*)cur < (uint8_t*)end);
        }
        *(int*)end = 0;
        s->m48 = (uint8_t*)end + 0x10;
        FUN_141a3ad10(s, from);
        return 3;
    }
    void* cur2 = s->m48;
    void* end2 = s->m50;
    if ((uint8_t*)cur2 < (uint8_t*)end2)
    {
        do
        {
            *(int*)cur2 = 0;
            cur2 = (uint8_t*)cur2 + 0x10;
        } while ((uint8_t*)cur2 < (uint8_t*)end2);
    }
    Object3* value12 = (Object3*)end2;
    Object3* next = (Object3*)((uint8_t*)end2 + 0x10);
    value12->m8 = 1;
    value12->m0 = 1;
    s->m48 = next;
    return 1;
}
}   // namespace f4m_141a3d110

// @f4 0x141a3d1e0
namespace f4m_141a3d1e0 {
// src: PC_PDB_2019 0x141a3d1e0

// The Lua field-setting routine this helper tail-calls; the key is passed as a pointer-sized value.
void FUN_141a53780(void* s, int tableIndex, void* key);

// The script state's stack: a small header, then the write cursor at +0x48.
struct ScriptState
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* m_cursor;  // 48
};

// A stack entry: the type tag at 0, an unknown dword at 4, and the value at 8.
struct StackEntry
{
    int m_type;  // 00
    int m_padding;  // 04
    float m_value;  // 08
    int m_trailingPadding;  // 0c
};

// Sets a named field on a timetable: pushes an integer type tag (3) and the value converted
// from int to float, then delegates to the Lua field setter.
void hks_settimetable(ScriptState* s, void* key, int value)
{
    StackEntry* entry = (StackEntry*)s->m_cursor;
    entry->m_type = 3;
    entry->m_value = (float)value;
    s->m_cursor = entry + 1;
    FUN_141a53780(s, -2, key);
}
}   // namespace f4m_141a3d1e0

// @f4 0x141a3d220
namespace f4m_141a3d220 {
namespace hkbInternal {

struct HksObject {
    int m_type;
    int m_pad0;
    int m_value;
    int m_pad1;
};

struct ApiStack {
    HksObject* m_top;
};

struct lua_State {
    char m_pad0[0x48];
    ApiStack m_apistack;
};

const char* __cdecl luaL_optlstring(lua_State* L, int n, const char* def, size_t* len);
int __cdecl luaL_optinteger(lua_State* L, int n, int def);
void __cdecl hksi_lua_pushlstring(lua_State* L, const char* s, size_t len);
void __cdecl hksi_lua_setfield(lua_State* L, int idx, const char* name);

} // namespace hkbInternal

extern "C" {
void FUN_141a03300(hkbInternal::lua_State* L, int narr, int nrec);
void FUN_141a3d1e0(hkbInternal::lua_State* L, const char* name, int value);
}

namespace hkbInternal {
namespace hks {

static inline void pushBoolean(lua_State* L, int value) {
    HksObject* top = L->m_apistack.m_top;
    top->m_value = value;
    top->m_type = 1;
    L->m_apistack.m_top = top + 1;
}

// src: PC_PDB_2019 0x141a3d220
int os_date(lua_State* s) {
    const char* strtime = luaL_optlstring(s, 1, "", NULL);
    __time64_t timer = (__time64_t)luaL_optinteger(s, 2, -1);
    if (timer == (__time64_t)-1)
        timer = _time64(NULL);

    struct tm gtnp;
    if (*strtime == '!') {
        ++strtime;
        _gmtime64_s(&gtnp, &timer);
    } else {
        _localtime64_s(&gtnp, &timer);
    }

    if (*strtime == 0) {
        strtime = "%c";
    } else if (*strtime == '*' && strtime[1] == 't' && strtime[2] == 0) {
        FUN_141a03300(s, 10, 1);
        FUN_141a3d1e0(s, "year", gtnp.tm_year + 1900);
        FUN_141a3d1e0(s, "month", gtnp.tm_mon + 1);
        FUN_141a3d1e0(s, "day", gtnp.tm_mday);
        FUN_141a3d1e0(s, "hour", gtnp.tm_hour);
        FUN_141a3d1e0(s, "min", gtnp.tm_min);
        FUN_141a3d1e0(s, "sec", gtnp.tm_sec);
        FUN_141a3d1e0(s, "wday", gtnp.tm_wday + 1);
        FUN_141a3d1e0(s, "yday", gtnp.tm_yday + 1);
        int isdst = gtnp.tm_isdst;
        if (isdst >= 0) {
            pushBoolean(s, isdst > 0);
            hksi_lua_setfield(s, -2, "isdst");
        }
        return 1;
    }

    char buff[1024];
    if (strftime(buff, sizeof(buff), strtime, &gtnp)) {
        hksi_lua_pushlstring(s, buff, strlen(buff));
    } else {
        HksObject* top = s->m_apistack.m_top;
        top->m_type = 0;
        ++top;
        s->m_apistack.m_top = top;
    }
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3d220

// @f4 0x141a3d430
namespace f4m_141a3d430 {
namespace hkbInternal
{

// src: Reasoned layout from the script object tag and value.
enum HksObjectType : uint32_t
{
    HKS_TNIL = 0,
    HKS_TYPE_MASK = 0xf
};

struct HksObject
{
    HksObjectType type;
    union
    {
        float number;
        void* pointer;
    } value;
};

namespace hks
{

// src: Reasoned layouts for the script state's allocation header and stacks.
struct ChunkHeader
{
    uint32_t flags;
    uint32_t size;
    ChunkHeader* next;
};

struct HksGlobal;
struct hksInstruction;

class CallStack
{
    struct ActivationRecord;

    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentLuaPC;
    const hksInstruction* hookReturnAddress;
    int hookLevel;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* allocTop;
    HksObject* bottom;

    HksObject* adjustTop(ptrdiff_t offset)
    {
        return top += offset;
    }

    void pushAt(HksObject* slot, const HksObject& value)
    {
        *slot++ = value;
        top = slot;
    }
};

}

struct lua_State
{
    hks::ChunkHeader chunkHeader;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

static_assert(sizeof(HksObject) == 0x10, "Script stack entry size");
static_assert(offsetof(lua_State, apiStack) == 0x48, "Script API stack offset");

// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t length);
// src: PC_PDB_2019 0x141a0b680
HksObject hks_obj_getfield(lua_State* s, HksObject table, HksObject key);
// src: PC_PDB_2019 0x141a0ac20
int hks_obj_isnumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0ace0
float hks_obj_tonumber(lua_State* s, const HksObject* object);
// src: PC_PDB_2019 0x141a0f9b0
int luaL_error(lua_State* s, const char* format, ...);

namespace hks
{

// src: Reasoned names for the script API's stack operations.
// Q14: Keep the availability predicate separate from the numeric check.
inline bool hasValueOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    return top >= s->apiStack.base && (top->type & HKS_TYPE_MASK) != HKS_TNIL;
}

inline int isNumberOnTop(lua_State* s)
{
    const HksObject* top = s->apiStack.top - 1;
    if (!hasValueOnTop(s))
        return 0;
    return top >= s->apiStack.base ? hks_obj_isnumber(s, top) : 0;
}

inline float toNumberOnTop(lua_State* s)
{
    HksObject* top = s->apiStack.top - 1;
    if (top < s->apiStack.base)
        return 0.0f;
    return hks_obj_tonumber(s, top);
}

// src: PC_PDB_2019 0x141a3d430
int gettimetablefield(lua_State* s, const char* k, int optional, int defau)
{
    HksObject table = *s->apiStack.base;
    if (k == nullptr)
    {
        HksObject* top = s->apiStack.top;
        (top++)->type = HKS_TNIL;
        s->apiStack.top = top;
    }
    else
    {
        hksi_lua_pushlstring(s, k, strlen(k));
    }

    HksObject key = s->apiStack.top[-1];
    HksObject field = hks_obj_getfield(s, table, key);
    s->apiStack.pushAt(s->apiStack.adjustTop(-1), field);

    if (!optional && !isNumberOnTop(s))
        return luaL_error(s, "%s must be in the table", k);

    if (isNumberOnTop(s))
        defau = static_cast<int>(toNumberOnTop(s));
    --s->apiStack.top;
    return defau;
}

}
}
}   // namespace f4m_141a3d430

// @f4 0x141a3d580
namespace f4m_141a3d580 {
namespace hkbInternal {
struct HksObject {
  int type;
  union {
    void *pointer;
    float number;
    int boolean;
  } value;
  int truth() const {
    unsigned t = type & 15;
    return t && (t != 1 || value.boolean != 0);
  }
};
struct lua_State {
  char stateHeader[0x48];
  HksObject *top;
  HksObject *base;
  int truth(int index) {
    HksObject *p = top + index;
    if (p < base)
      return 0;
    return p->truth();
  }
};
void hksL_checktable(lua_State *, int);
void hksi_lua_pushlstring(lua_State *, const char *, size_t);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
} // namespace hkbInternal
using namespace hkbInternal;
extern int FUN_141a3d430(lua_State *, const char *, int, int);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a3d580
int os_time(lua_State *s) {
  __time64_t result;
  if (static_cast<int>(s->top - s->base) == 0) {
    result = _time64(0);
  } else {
    struct tm time;
    hksL_checktable(s, 1);
    time.tm_year = FUN_141a3d430(s, "year", 0, 0) - 1900;
    time.tm_mon = FUN_141a3d430(s, "month", 0, 0) - 1;
    time.tm_mday = FUN_141a3d430(s, "day", 0, 0);
    time.tm_hour = FUN_141a3d430(s, "hour", 1, 0);
    time.tm_min = FUN_141a3d430(s, "min", 1, 0);
    time.tm_sec = FUN_141a3d430(s, "sec", 1, 0);
    HksObject table = *s->base;
    hksi_lua_pushlstring(s, "isdst", 5);
    HksObject field = hks_obj_getfield(s, table, s->top[-1]);
    HksObject *out = s->top;
    s->top = out - 1;
    out--;
    *out++ = field;
    s->top = out;
    HksObject *slot = s->top - 1;
    if (slot >= s->base && !(slot->type & 15))
      time.tm_isdst = -1;
    else
      time.tm_isdst = s->truth(-1);
    s->top = slot;
    result = _mktime64(&time);
    if (result == -1)
      return luaL_error(s,
                        "error in getting time for year(%d), month(%d), "
                        "day(%d), hours(%d), minute(%d), and second(%d)",
                        time.tm_year, time.tm_mon, time.tm_mday, time.tm_hour,
                        time.tm_min, time.tm_sec);
  }
  HksObject *out = s->top;
  out->type = 3;
  out->value.number = static_cast<float>(static_cast<int>(result));
  s->top = out + 1;
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3d580

// @f4 0x141a3d7a0
namespace f4m_141a3d7a0 {
struct EvalContext_141a3c440;

struct Record_141a3d7a0 {
    uint32_t kind;                  
    uint32_t unk04;                 
    float seconds;                  
    uint32_t unk0c;                 
};

struct Timeline_141a3d7a0 {
    uint8_t unk00[0x48];            
    Record_141a3d7a0* writeCursor;  
    Record_141a3d7a0* usedEnd;      
};

extern double (*DAT_142c17c20)(int64_t time1, int64_t time0);
int FUN_141a0f620(EvalContext_141a3c440*,int);

int FUN_141a3d7a0(Timeline_141a3d7a0* timeline)
{
    int64_t endTime = FUN_141a0f620((EvalContext_141a3c440*)timeline, 1);
    int64_t startTime = FUN_141a0f620((EvalContext_141a3c440*)timeline, 2);

    Record_141a3d7a0* usedEnd = timeline->usedEnd;
    Record_141a3d7a0* cursor = timeline->writeCursor;
    while (cursor < usedEnd)
    {
        cursor->kind = 0;
        ++cursor;
    }
    timeline->writeCursor = usedEnd;

    float seconds = 0.0f;
    seconds = (float)DAT_142c17c20(endTime, startTime);
    Record_141a3d7a0* record = timeline->writeCursor;
    record->kind = 3;
    record->seconds = seconds;
    timeline->writeCursor = record + 1;

    return 1;
}
}   // namespace f4m_141a3d7a0

// @f4 0x141a3d830
namespace f4m_141a3d830 {
// src: PC_PDB_2019 0x141a3d830, hkbScriptInternal.obj
// ref: Lua 5.1.5 loslib.c os_setlocale (MIT), adapted for Havok Script (hkbInternal::hks)

namespace hkbInternal {

union HksValue
{
	void* ptr;
	float number;
	int boolean;
};

struct HksObject
{
	unsigned int t;
	HksValue v;
};

namespace hks {
struct ApiStack
{
	HksObject* top;
	HksObject* base;
	HksObject* __restrict alloc_top;
	HksObject* bottom;
};
}

struct lua_State
{
	char pad[0x48];
	hks::ApiStack m_apistack;
};

int luaL_checkoption(lua_State* s, int narg, char const * def, char const * const * const lst);
void luaL_checkany(lua_State* s, int narg);
int luaL_typerror(lua_State* s, int narg, const char* tname);
const char* hks_obj_tolstring(lua_State* s, HksObject* o, size_t* len);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

__forceinline const char* lua_tolstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		return NULL;
	}
	return hks_obj_tolstring(s, o, NULL);
}

__forceinline const char* luaL_checkstring(lua_State* s, int narg)
{
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top || ((o->t & 0xf) - 3u) > 1u)
	{
		luaL_typerror(s, narg, "string or nil");
		return NULL;
	}
	return lua_tolstring(s, narg);
}

__forceinline const char* luaL_optstring(lua_State* s, int narg, const char* def)
{
	if ((int)(s->m_apistack.top - s->m_apistack.base) == 0)
	{
		HksObject* t = s->m_apistack.top;
		t->t = 0;
		s->m_apistack.top = t + 1;
	}
	luaL_checkany(s, narg);
	HksObject* o = s->m_apistack.base + (narg - 1);
	if (o >= s->m_apistack.top)
	{
		luaL_typerror(s, narg, "string or nil");
		return def;
	}
	if ((o->t & 0xf) == 0)
	{
		return def;
	}
	return luaL_checkstring(s, narg);
}

}

extern "C" __declspec(dllimport) char* setlocale(int category, const char* locale);
extern char const * const DAT_14383b590[];
extern const int DAT_142df42c0[];

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3d830 hkbInternal::hks::os_setlocale
int os_setlocale(lua_State* s)
{
	const char* locale = NULL;
	int op = luaL_checkoption(s, 2, "all", DAT_14383b590);
	locale = luaL_optstring(s, 1, locale);

	HksObject* t = s->m_apistack.top;
	HksObject* newTop = s->m_apistack.base;
	while (t < newTop)
	{
		t->t = 0;
		++t;
	}
	s->m_apistack.top = newTop;

	const char* res = setlocale(DAT_142df42c0[op], locale);
	if (res == NULL)
	{
		HksObject* t2 = s->m_apistack.top;
		t2->t = 0;
		s->m_apistack.top = t2 + 1;
	}
	else
	{
		hksi_lua_pushlstring(s, res, strlen(res));
	}
	return 1;
}

}}
}   // namespace f4m_141a3d830

// @f4 0x141a3d970
namespace f4m_141a3d970 {
// Havok Script (hks) stack layouts as in the submitted siblings 0x141a3db00 / 0x141a3d580.
namespace hkbInternal {
struct HksObject {
    int t;
    union {
        void* pointer;
        double number;
        unsigned __int64 bits;
    } v;
};
struct lua_State {
    char stateHeader[72];
    HksObject *top, *base;
    char stackBounds[24];
    HksObject globals;   // 0x70
};
const char* luaL_checklstring(lua_State*, int, unsigned __int64*);
void hksi_lua_pushlstring(lua_State*, const char*, unsigned __int64);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
}
using namespace hkbInternal;

// No PDB facts for this address: the package field reader of the hks package library (loadlib), written under its
// address name. The game inlines the hks getfield / type / pushstring / pop macros, so they are written out here.
const char* FUN_141a3d970(lua_State* s, const char* fieldname)
{
    HksObject globals = s->globals;
    hksi_lua_pushlstring(s, "package", 7);
    {
        HksObject value = hks_obj_getfield(s, globals, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    if (!(s->top - 1 >= s->base && ((s->top[-1].t & 15) == 5 || (s->top[-1].t & 15) == 12)))
        luaL_error(s, "global 'package' should be a table");
    HksObject package = s->top[-1];
    if (!fieldname) {
        HksObject* out = s->top;
        out->t = 0;
        s->top = out + 1;
    } else
        hksi_lua_pushlstring(s, fieldname, strlen(fieldname));
    {
        HksObject value = hks_obj_getfield(s, package, s->top[-1]);
        HksObject* out = s->top;
        s->top = out - 1;
        out--;
        *out++ = value;
        s->top = out;
    }
    const char* path = luaL_checklstring(s, -1, 0);
    s->top -= 2;
    return path;
}
}   // namespace f4m_141a3d970

// @f4 0x141a3dab0
namespace f4m_141a3dab0 {
extern char DAT_142c4bf28;

void* FUN_141a03340(void* context, void** outValue);
void* FUN_141a16c30(void* owner, void* registry, void* value, void* local);
void FUN_141a16ea0(void* object, bool flag);

int FUN_141a3dab0(void* context, void* owner)
{
    void* local;
    void* value = FUN_141a03340(context, &local);
    void* object = FUN_141a16c30(owner, &DAT_142c4bf28, value, local);
    if (object != 0) {
        FUN_141a16ea0(object, true);
        return 1;
    }
    return 0;
}
}   // namespace f4m_141a3dab0

// @f4 0x141a3db00
namespace f4m_141a3db00 {
namespace hkbInternal {
struct HksObject {
  int t;
  union {
    void *pointer;
    double number;
    unsigned __int64 bits;
  } v;
};
struct lua_State {
  char stateHeader[72];
  HksObject *top, *base;
  char stackBounds[24];
  HksObject globals;
};
const char *luaL_checklstring(lua_State *, int, unsigned __int64 *);
void hksi_lua_pushlstring(lua_State *, const char *, unsigned __int64);
HksObject hks_obj_getfield(lua_State *, HksObject, HksObject);
int luaL_error(lua_State *, const char *, ...);
void luaL_argcheck(lua_State *, int, int, const char *);
inline void getField(lua_State *s, HksObject table, const char *key) {
  if (!key) {
    HksObject *out = s->top;
    out->t = 0;
    s->top = out + 1;
  } else
    hksi_lua_pushlstring(s, key, strlen(key));
  HksObject value = hks_obj_getfield(s, table, s->top[-1]);
  HksObject *out = s->top;
  s->top = out - 1;
  out--;
  *out++ = value;
  s->top = out;
}
inline int type(lua_State *s) {
  return s->top - 1 >= s->base ? (s->top[-1].t & 15) : -1;
}
inline void removeSecond(lua_State *s) {
  HksObject *top = s->top;
  HksObject *item = top - 2;
  for (int i = 0; i < 2; ++i, ++item)
    *item = item[1];
  s->top = top - 1;
}
namespace hks {
// src: PC_PDB_2019 0x141a3db00
int preloader(lua_State *s) {
  const char *name = luaL_checklstring(s, 1, 0);
  getField(s, s->globals, "package");
  int t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "global 'package' should be a table");
  getField(s, s->top[-1], "preload");
  t = type(s);
  if (t != 5 && t != 12)
    luaL_error(s, "'package.preload' must be a table");
  getField(s, s->top[-1], name);
  if (s->top - 1 >= s->base && !(s->top[-1].t & 15)) {
    s->top -= 3;
    return 0;
  }
  removeSecond(s);
  removeSecond(s);
  int callable = false;
  HksObject *function = s->top - 1;
  if (function >= s->base) {
    unsigned kind = function->t & 15u;
    callable = (kind - 9 <= 1);
  }
  luaL_argcheck(s, callable, 1, "preloader expects a function");
  return 1;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3db00

// @f4 0x141a3dd80
namespace f4m_141a3dd80 {
// src: PC_PDB_2019 0x141a3dd80
namespace hkbInternal {
namespace hks {

size_t getNextFile(const char* sPath, char* buff, const char* name, size_t index)
{
    size_t nameLen = strlen(name);
    size_t pathLen = strlen(sPath);
    if (index >= pathLen)
    {
        return (size_t)-1;
    }

    const char* start = sPath + index;
    while (*start == ';' || *start == ' ' || *start == '\t' || *start == '\n' || *start == '\r')
    {
        ++start;
    }

    const char* p = start;
    while (*p != '\0' && *p != '?')
    {
        if (*p == ';')
        {
            size_t len = p - start;
            memcpy(buff, start, len);
            buff[len] = '\0';
            return p - sPath;
        }
        ++p;
    }

    size_t len = p - start;
    memcpy(buff, start, len);
    buff += len;
    memcpy(buff, name, nameLen);
    buff += nameLen;
    *buff = '\0';

    if (*p != '\0')
    {
        ++p;
        start = p;
        while (*p != '\0' && *p != ';')
        {
            ++p;
        }
        size_t tailLen = p - start;
        memcpy(buff, start, tailLen);
        buff[tailLen] = '\0';
    }

    return p - sPath;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3dd80

// @f4 0x141a3deb0
namespace f4m_141a3deb0 {
extern "C" __declspec(dllimport) void* __stdcall LoadLibraryA(const char* lpLibFileName);
extern "C" __declspec(dllimport) void* __stdcall GetProcAddress(void* hModule, const char* lpProcName);

namespace hkbInternal {
struct lua_State;
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int n, const char* name, int a, int b);

namespace hks {
// src: PC_PDB_2019 0x141a3deb0
int load_dll(lua_State* s, const char* filename, const char* func_name);
}
}

int hkbInternal::hks::load_dll(lua_State* s, const char* filename, const char* func_name)
{
    void* dll = LoadLibraryA(filename);
    if (dll)
    {
        void* func = GetProcAddress(dll, func_name);
        if (func)
        {
            hks_pushcclosure(s, (int (*)(lua_State*))func, 0, func_name, 0, 0);
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a3deb0

// @f4 0x141a3df20
namespace f4m_141a3df20 {
// src: PC_PDB_2019 0x141a3df20
// hkbInternal::hks::vm_loader (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): the package loader that looks
// the module name up along package.path and loads the first file found.

namespace hkbInternal
{
    struct HksObject
    {
        unsigned int t;
        void* v;
    };

    // src: PC_PDB_2019 (hks::ApiStack)
    struct ApiStack
    {
        HksObject* top;         // 00
        HksObject* base;        // 08
        HksObject* alloc_top;   // 10
        HksObject* bottom;      // 18
    };

    // src: PC_PDB_2019 (lua_State, reduced)
    struct lua_State
    {
        void* m_header[2];      // 00 (ChunkHeader)
        void* m_global;         // 10
        void* m_callStack[6];   // 18 (hks::CallStack)
        ApiStack m_apistack;    // 48
    };

    const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
    int FUN_141a0fe70(lua_State* s, const char* filename);   // hksi_luaL_loadstring (static in its unit)
    void replace_with_slash(char* str, char from, char to);

namespace hks
{
    extern const char DAT_142dfbb00[];   // "path"

    // Static helpers of this unit (hks::getPathString, hks::fileExist, hks::getNextFile).
    const char* FUN_141a3d970(lua_State* s, const char* fieldName);
    int FUN_141a3dab0(lua_State* s, const char* filename);
    __int64 FUN_141a3dd80(const char* path, char* filename, const char* name, __int64 pos);

    // src: PC_PDB_2019 0x141a3df20
    int vm_loader(lua_State* s)
    {
        char pname[256];
        char filename[256];
        const char* name = luaL_checklstring(s, 1, 0);
        const char* path = FUN_141a3d970(s, DAT_142dfbb00);
        memcpy(pname, name, strlen(name) + 1);
        replace_with_slash(pname, '.', '\\');
        for (__int64 pos = FUN_141a3dd80(path, filename, pname, 0); pos != -1; pos = FUN_141a3dd80(path, filename, pname, pos))
        {
            if (FUN_141a3dab0(s, filename))
            {
                if (FUN_141a0fe70(s, filename))
                {
                    --s->m_apistack.top;
                    return 0;
                }
                return 1;
            }
        }
        return 0;
    }
}
}
}   // namespace f4m_141a3df20
