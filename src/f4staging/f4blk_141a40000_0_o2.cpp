// src/f4staging/f4blk_141a40000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <limits.h>

// @f4 0x141a40010
namespace f4m_141a40010 {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TLIGHTUSERDATA = 2, LUA_TUSERDATA = 7 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

// A C function's closure: its upvalues follow the header.
struct HksCClosure {
    uint8_t header[0x30];
    HksObject m_upvalues[1];
};

// A full userdata: its payload follows the header.
struct HksUserdata {
    uint8_t header[0x20];
};

enum { LUAL_BUFFERSIZE = 0x200 };

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[LUAL_BUFFERSIZE];
};

__declspec(noalias) const char* luaL_checklstring(lua_State* s, int narg, size_t* l);
int luaL_checkinteger(lua_State* s, int narg);
float luaL_checknumber(lua_State* s, int narg);
void luaL_argcheck(lua_State* s, int cond, int narg, const char* extramsg);
int luaL_error(lua_State* s, const char* fmt, ...);
void luaL_buffinit(lua_State* s, luaL_Buffer* b);
void luaL_addchar(luaL_Buffer* buffer, char c);
void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);
void luaL_addsize(luaL_Buffer* buffer, size_t n);
void FUN_141a0f270(luaL_Buffer* buffer, const char* s);   // luaL_addstring
void FUN_141a0f2a0(luaL_Buffer* buffer);                  // luaL_addvalue
char* FUN_141a10150(luaL_Buffer* buffer);                 // luaL_prepbuffer
void FUN_141a10190(luaL_Buffer* buffer);                  // luaL_pushresult
void hksi_lua_pushvalue(lua_State* s, int index);
int hkss_stringPrint(char* destination, size_t destinationSize, const char* format, ...);

extern const char DAT_142c4bc50[];   // "\\"
extern const char DAT_142dfbcc4[];   // the escaped form of an embedded zero
extern const char DAT_142dfbcc8[];   // invalid conversion message

namespace hks {

struct rg_state;
struct RegexCapture;

__declspec(noalias) int rg_find(rg_state* state, const char* str, const size_t index, size_t len, size_t* startp, size_t* endp, RegexCapture* c);

// The first upvalue of the running C function as a userdata pointer.
inline void* upvalue_touserdata(lua_State* s)
{
    HksObject* o = &static_cast<HksCClosure*>(s->base[-1].v.p)->m_upvalues[0];
    unsigned int type = o->t & 0xf;
    if (type == LUA_TUSERDATA)
        return static_cast<HksUserdata*>(o->v.p) + 1;
    else if (type == LUA_TLIGHTUSERDATA)
        return o->v.p;
    return 0;
}

int string_format(lua_State* s);

// string.format: copies the format string, expanding each conversion with the matching argument; the
// conversions are recognised by the regex state kept in the function's first upvalue.
// src: PC_PDB_2019 0x141a40010
int string_format(lua_State* s)
{
    int top = static_cast<int>(s->top - s->base);
    size_t flen = 0;
    const char* format = luaL_checklstring(s, 1, &flen);
    int arg = 2;
    size_t i = 0;
    size_t s_index = 0;
    size_t e_index = 0;
    rg_state* rg = static_cast<rg_state*>(upvalue_touserdata(s));
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    int start = 0;
    while (i <= flen) {
        while (format[i] != '%' && i < flen)
            ++i;
        if (start < static_cast<int>(i))
            luaL_addlstring(&b, format + start, i - start);
        if (i == flen)
            break;
        ++i;
        if (format[i] == '%') {
            start = static_cast<int>(i);
            ++i;
            continue;
        }
        if (format[i] == 'q') {
            size_t tlen = 0;
            size_t k = 0;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            const char* str = luaL_checklstring(s, arg, &tlen);
            luaL_addchar(&b, '"');
            for (; k < tlen; ++k) {
                char c = str[k];
                if (c == '\n' || c == '"' || c == '\\') {
                    FUN_141a0f270(&b, DAT_142c4bc50);
                    luaL_addchar(&b, c);
                } else if (c == '\0') {
                    FUN_141a0f270(&b, DAT_142c4bc50);
                    FUN_141a0f270(&b, DAT_142dfbcc4);
                } else {
                    luaL_addchar(&b, c);
                }
            }
            luaL_addchar(&b, '"');
            ++arg;
            ++i;
        } else {
            if (!rg_find(rg, format, i, flen, &s_index, &e_index, 0) || i != s_index)
                return luaL_error(s, "Illegal %%%c at the end of the format", format[i]);
            char conversion = format[e_index - 1];
            size_t len = e_index - s_index + 1;
            len = len < 0x40 ? len : 0x3f;
            luaL_argcheck(s, arg <= top, arg, "more arguments expected in string.format");
            char format_string[0x40];
            memcpy(format_string, format + i - 1, len);
            format_string[len] = '\0';
            switch (conversion) {
            case 's':
                if (len == 2) {
                    luaL_checklstring(s, arg, 0);
                    hksi_lua_pushvalue(s, arg);
                    FUN_141a0f2a0(&b);
                } else {
                    char buffer[0x800];
                    int n = hkss_stringPrint(buffer, sizeof(buffer), format_string, luaL_checklstring(s, arg, 0));
                    luaL_addlstring(&b, buffer, n);
                }
                break;
            case 'c':
            case 'd':
            case 'i':
            case 'o':
            case 'u':
            case 'x':
            case 'X':
                luaL_addsize(&b, hkss_stringPrint(FUN_141a10150(&b), LUAL_BUFFERSIZE, format_string, luaL_checkinteger(s, arg)));
                break;
            case 'e':
            case 'E':
            case 'f':
            case 'g':
            case 'G':
            {
                float n = luaL_checknumber(s, arg);
                char* dest = FUN_141a10150(&b);
                luaL_addsize(&b, hkss_stringPrint(dest, LUAL_BUFFERSIZE, format_string, n));
            }
                break;
            default:
                return luaL_error(s, DAT_142dfbcc8);
            }
            ++arg;
            i = e_index;
        }
        start = static_cast<int>(i);
    }
    FUN_141a10190(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a40010

// @f4 0x141a40460
namespace f4m_141a40460 {
namespace hkbInternal {
struct UserData { char header[32]; };
struct HksClosure;
union HksValue {
    void* ptr;
    UserData* userdata;
    HksClosure* closure;
    float number;
};
struct HksObject {
    unsigned t;
    HksValue v;
    void* asUserData() const {
        unsigned type = t & 15;
        if (type == 7) return v.userdata + 1;
        if (type == 2) return v.ptr;
        return 0;
    }
};
struct HksClosure {
    char header[0x30];
    HksObject upvalues[1];
};
struct lua_State {
    char callState[72];
    struct ApiStack {
        HksObject *top, *base;
    } m_apistack;
    HksClosure* currentClosure() const { return m_apistack.base[-1].v.closure; }
    HksObject& upvalue(int index) const { return currentClosure()->upvalues[index - 1]; }
    void pushNumber(int value) {
        HksObject* dst = m_apistack.top;
        dst->v.number = float(value);
        dst->t = 3;
        m_apistack.top = dst + 1;
    }
};
namespace hks {
struct rg_state { char patternInfo[32]; int captures; };
struct RegexCapture { int start, end; };
}
float hks_obj_tonumber(lua_State*, const HksObject*);
const char* hks_obj_tolstring(lua_State*,HksObject*,size_t*);
void hksi_lua_pushlstring(lua_State*,const char*,size_t);
namespace hks {
int FUN_141a3f8d0(rg_state*,const char*,size_t,size_t,size_t*,size_t*,RegexCapture*);
}
}
using namespace hkbInternal;
extern void FUN_141a0f830(lua_State*,int,const char*);
extern void FUN_141a0bb60(lua_State*,HksClosure*,const HksObject*);
int FUN_141a40460(lua_State* s) {
    HksObject* args = s->currentClosure()->upvalues;
    size_t length = 0;
    hks::rg_state* state = static_cast<hks::rg_state*>(args[0].asUserData());
    const size_t index = static_cast<int>(hks_obj_tonumber(s, &args[1]));
    HksObject& source = s->upvalue(3);
    size_t start = index;
    const char* subject = hks_obj_tolstring(s, &source, &length);
    hks::RegexCapture* captures = state->captures ? static_cast<hks::RegexCapture*>(s->upvalue(4).asUserData()) : 0;
    size_t end = 0;
    if (hks::FUN_141a3f8d0(state,subject,index,length,&start,&end,captures)) {
        int count = 1;
        const size_t first = start;
        size_t last = end;
        if (!captures) {
            hksi_lua_pushlstring(s, subject + first, last - first);
        } else {
            FUN_141a0f830(s,state->captures,0);
            for (int i=0; i<state->captures; ++i) {
                if (captures[i].end == -1)
                    s->pushNumber(captures[i].start + 1);
                else
                    hksi_lua_pushlstring(s,subject + captures[i].start,captures[i].end-captures[i].start);
            }
            count = state->captures;
        }
        if (first == last) ++last;
        s->pushNumber(static_cast<int>(last));
        HksObject* top = s->m_apistack.top - 1;
        s->upvalue(2) = *top;
        FUN_141a0bb60(s,s->currentClosure(),top);
        s->m_apistack.top = top;
        return count;
    }
    HksObject* slot = s->m_apistack.top;
    slot->t = 0;
    s->m_apistack.top = slot + 1;
    return 1;
}
}   // namespace f4m_141a40460

// @f4 0x141a40690
namespace f4m_141a40690 {
// Script VM state and stack slot. Only the members this function touches.
namespace hkbInternal {

struct __declspec(align(8)) StackValue {
  int32_t tt;          // 0x00: value type tag
  int32_t reserved;    // 0x04
  float number;        // 0x08
  int32_t reserved2;   // 0x0c
};

struct lua_State {
  char reserved0[0x48];
  StackValue* top;     // 0x48: first free stack slot
  StackValue* base;    // 0x50: first argument of the running function
};

enum
{
  LUA_TNIL = 0,
  LUA_TNUMBER = 3
};

const char* luaL_checklstring(lua_State* L, int narg, size_t* len);
void* lua_newuserdata(lua_State* L, size_t size);
int FUN_141a40460(lua_State* L);
void hks_pushcclosure(lua_State* L, int (*fn)(lua_State*), int nupvalues, const char* name, int line, int flags);

namespace hks {
struct rg_state {
  char reserved0[0x20];
  int32_t ncaptures;   // 0x20
};

rg_state* parse_pattern(lua_State* L, const char* pattern, size_t pattern_length, int init, char* buffer);

// Builds the iterator closure for string.gmatch: keeps the subject string, the
// compiled pattern and the current position as the closure's upvalues.
int string_gmatch(lua_State* s)  // src: PC_PDB_2019 0x141a40690
{
  StackValue* limit = s->base + 2;
  StackValue* top = s->top;

  while (top < limit) {
    top->tt = LUA_TNIL;
    ++top;
  }
  s->top = limit;

  luaL_checklstring(s, 1, 0);

  size_t pattern_length = 0;
  const char* pattern = luaL_checklstring(s, 2, &pattern_length);

  rg_state* state = parse_pattern(s, pattern, pattern_length, 0, 0);

  StackValue* init = s->top;
  init->number = 0.0f;
  init->tt = LUA_TNUMBER;
  s->top = init + 1;

  StackValue* dst = s->top;
  dst[0] = s->base[0];
  s->top = dst + 1;

  if (state->ncaptures != 0)
    lua_newuserdata(s, (size_t)state->ncaptures * 8);

  hks_pushcclosure(s, FUN_141a40460, state->ncaptures != 0 ? 4 : 3, "gmatch_iterator", 1, 0);

  return 1;
}
}  // namespace hks

}  // namespace hkbInternal
}   // namespace f4m_141a40690

// @f4 0x141a407a0
namespace f4m_141a407a0 {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
  int boolean;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top;
    HksObject *base;
  } m_apistack;
  int toBoolean(int index) const {
    HksObject *value = m_apistack.base + index - 1;
    if (value >= m_apistack.top)
      return 0;
    const unsigned type = value->t & 15;
    if (!type || (type == 1 && !value->v.boolean))
      return 0;
    return 1;
  }
  void pushNumber(int value) {
    HksObject *dst = m_apistack.top;
    dst->v.number = float(value);
    dst->t = 3;
    m_apistack.top = dst + 1;
  }
};
namespace hks {
struct rg_state {
  char patternInfo[32];
  int captures;
};
struct RegexCapture {
  int start, end;
};
} // namespace hks
} // namespace hkbInternal
using namespace hkbInternal;
extern const char *FUN_141a0f680(lua_State *, int, size_t *);
extern int FUN_141a10000(lua_State *, int, int);
extern hks::rg_state *FUN_141a3f1d0(lua_State *, const char *, size_t, int,
                                    char *);
extern int FUN_141a0f9b0(lua_State *, const char *, ...);
extern void *FUN_141a033c0(lua_State *, size_t);
extern int FUN_141a3f8d0(hks::rg_state *, const char *, size_t, size_t,
                         size_t *, size_t *, hks::RegexCapture *);
extern void FUN_141a52750(lua_State *, const char *, size_t);

int FUN_141a407a0(lua_State *s, int find) {
  size_t length = 0, patternLength = 0;
  const char *str = FUN_141a0f680(s, 1, &length);
  const char *pattern = FUN_141a0f680(s, 2, &patternLength);
  int init = FUN_141a10000(s, 3, 1);
  size_t subjectSize = length;
  if (init < 0)
    init = static_cast<int>(subjectSize + init + 1);
  else if (!init)
    init = 1;
  int plain = 0;
  if (find) {
    HksObject *arg = s->m_apistack.base + 3;
    if (arg < s->m_apistack.top && (arg->t & 15) == 1)
      plain = s->toBoolean(4);
    else
      plain = FUN_141a10000(s, 4, 0);
  }
  char buffer[0x828];
  hks::rg_state *state =
      FUN_141a3f1d0(s, pattern, patternLength, plain, buffer);
  if (!state)
    return FUN_141a0f9b0(s, "pattern parsing error");
  hks::RegexCapture *captures =
      state->captures ? static_cast<hks::RegexCapture *>(FUN_141a033c0(
                            s, state->captures * sizeof(hks::RegexCapture)))
                      : 0;
  size_t &start = length;
  size_t &end = patternLength;
  start = init;
  end = 0;
  int index = static_cast<int>(static_cast<unsigned>(init) - 1u);
  if (FUN_141a3f8d0(state, str, index, subjectSize, &start, &end, captures)) {
    const size_t first = start, last = end;
    if (find) {
      s->pushNumber(static_cast<int>(first + 1));
      s->pushNumber(static_cast<int>(last));
    }
    if (captures) {
      for (int i = 0; i < state->captures; ++i) {
        if (captures[i].end != -1)
          FUN_141a52750(s, str + captures[i].start,
                        captures[i].end - captures[i].start);
        else
          s->pushNumber(
              static_cast<int>(static_cast<unsigned>(captures[i].start) + 1u));
      }
      return state->captures + (find ? 2 : 0);
    }
    if (find)
      return 2;
    FUN_141a52750(s, str + first, last - first);
    return 1;
  }
  HksObject *dst = s->m_apistack.top;
  dst->t = 0;
  s->m_apistack.top = dst + 1;
  return 1;
}
}   // namespace f4m_141a407a0

// @f4 0x141a40a10
namespace f4m_141a40a10 {
void FUN_141a407a0(void*, int);

void FUN_141a40a10(void* apArg1)
{
    FUN_141a407a0(apArg1, 1);
}
}   // namespace f4m_141a40a10

// @f4 0x141a40a20
namespace f4m_141a40a20 {
extern "C" int FUN_141a407a0(void* state, int match_case);

// src: PC_PDB_2019 0x141a40a20
int FUN_141a40a20(void* s) {
    return FUN_141a407a0(s, 0);
}
}   // namespace f4m_141a40a20

// @f4 0x141a40a30
namespace f4m_141a40a30 {
struct Local_141a41290;

extern "C" __declspec(dllimport) int isdigit(int c);

struct Object_141a40a30;

struct HksObject_141a40a30
{
    int32_t type;                            
    uint32_t unk04;                          
    float number;                            
    uint32_t unk0c;                          
};

struct StackSlot_141a40a30
{
    uint8_t unk00[0x20];                     
    HksObject_141a40a30 object;              
};

struct LuaState_141a40a30
{
    uint8_t unk00[0x48];                     
    HksObject_141a40a30* stackTop;           
    StackSlot_141a40a30* slot;               
};

struct Argument_141a40a30
{
    int32_t start;                           
    int32_t end;                             
};

struct FormatInfo_141a40a30
{
    uint8_t unk00[0x20];                     
    int32_t count;                           
};

const char* FUN_141a0ad40(LuaState_141a40a30* state, HksObject_141a40a30* object, uint64_t* length);
void FUN_141a0f160(Local_141a41290*,uint8_t);
void FUN_141a0f1c0(Object_141a40a30* buffer, const char* text, uint64_t length);
void FUN_141a0f2a0(Object_141a40a30* buffer);

int FUN_141a40a30(LuaState_141a40a30* state, const char* base, Object_141a40a30* buffer,
                  Argument_141a40a30* args, uint64_t startOffset, uint64_t endOffset,
                  FormatInfo_141a40a30* info)
{
    uint64_t i = 0;
    const char* text;
    uint64_t length;
    uint64_t capturedLength = 0;

    HksObject_141a40a30* object = &state->slot->object;
    if (object < state->stackTop)
    {
        text = FUN_141a0ad40(state, object, &capturedLength);
        length = capturedLength;
        if (length != 0)
        {
            do
            {
                unsigned char c = (unsigned char)text[i];
                if (c == '%')
                {
                    ++i;
                    if (i >= length)
                        return 0;

                    if (isdigit((int)(signed char)text[i]))
                    {
                        int digit = (int)(signed char)text[i] - '0';
                        if (digit == 0 || args == 0)
                        {
                            FUN_141a0f1c0(buffer, startOffset + base, endOffset - startOffset);
                            continue;
                        }

                        if (digit > (&info->count)[0])
                            return 0;

                        int32_t end = (&args[digit - 1].end)[0];
                        if (end == -1)
                        {
                            int32_t first = (&args[digit - 1].start)[0];
                            HksObject_141a40a30* target = state->stackTop;
                            int32_t number = first + 1;
                            target->type = 3;
                            target->number = (float)number;
                            state->stackTop = target + 1;
                            FUN_141a0f2a0(buffer);
                        }
                        else
                        {
                            int32_t first = (&args[digit - 1].start)[0];
                            FUN_141a0f1c0(buffer, first + base, (uint64_t)(int64_t)(end - first));
                        }
                    }
                    else
                    {
                        FUN_141a0f160((Local_141a41290*)buffer, (char)(unsigned char)text[i]);
                    }
                }
                else
                {
                    FUN_141a0f160((Local_141a41290*)buffer, (char)c);
                }
            } while (++i < length);
        }
    }
    return 1;
}
}   // namespace f4m_141a40a30

// @f4 0x141a40b90
namespace f4m_141a40b90 {
namespace hkbInternal {
// A tagged script value: the type tag, then the payload (a number for type 3).
struct HksObject
{
    union { int tt; unsigned long long tagWord; };
    union { float num; unsigned long long valueWord; };
};
struct lua_State
{
    char stateData[0x48];
    HksObject* top;
    HksObject* base;
};
struct luaL_Buffer;
// A pattern capture: its start offset and end offset, or end -1 for a position capture.
struct HksRange
{
    int start;
    int end;
};
extern "C" void FUN_141a52750(  // hksi_lua_pushlstring
    lua_State* s, const char* str, unsigned long long len);
extern "C" HksObject FUN_141a0b520(  // hks_obj_gettable
    lua_State* s, HksObject t, const HksObject* k);
extern "C" void FUN_141a0f2a0(  // luaL_addvalue
    luaL_Buffer* b);
extern "C" void FUN_141a0f1c0(  // luaL_addlstring
    luaL_Buffer* b, const char* str, unsigned long long len);
namespace hks {
// src: PC_PDB_2019 0x141a40b90
// gsub replacement through a table: looks up the capture (or the whole match) and appends the value,
// or the original text when the value is not a string or number.
void addTableRepl(lua_State* s, const char* str, luaL_Buffer* b, const HksRange* c, unsigned long long init, unsigned long long end)
{
    if (!c)
        FUN_141a52750(s, str + init, end - init);
    else if (c->end == -1)
    {
        HksObject* o = s->top;
        int position = c->start + 1;
        o->tt = 3;
        o->num = (float)position;
        s->top = o + 1;
    }
    else
        FUN_141a52750(s, str + c->start, c->end - c->start);
    HksObject* key = s->top - 1;
    HksObject result = FUN_141a0b520(s, s->base[2], key);
    *(s->top - 1) = result;
    HksObject* value = s->top - 1;
    if (value >= s->base && (unsigned)((value->tt & 0xf) - 3) <= 1)
        FUN_141a0f2a0(b);
    else
    {
        s->top--;
        FUN_141a0f1c0(b, str + init, end - init);
    }
}
}}
}   // namespace f4m_141a40b90

// @f4 0x141a40cb0
namespace f4m_141a40cb0 {
namespace hkbInternal {
struct lua_State;
struct luaL_Buffer;
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void luaL_addlstring(luaL_Buffer* b, const char* str, size_t len);
}

void FUN_141a03200(hkbInternal::lua_State* s, int nargs, int nresults);
void FUN_141a0f2a0(hkbInternal::luaL_Buffer* b);

namespace hkbInternal {
namespace hks {

struct HksObject {
    uint32_t type;
    uint32_t pad04;
    union {
        float number;
        int32_t boolean;
        void* object;
    } value;
};

struct LuaState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    HksObject* top;
    HksObject* base;
};

struct Capture {
    int32_t startp;
    int32_t endp;
};

struct RegexState {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    int32_t numCaptures;
};

inline HksObject* index2adr(LuaState* s, int idx) {
    if (idx > 0) {
        return s->base + (idx - 1);
    }
    return s->top + idx;
}

inline void pushValue(LuaState* s, int idx) {
    HksObject* src = index2adr(s, idx);
    HksObject* dst = s->top;
    *dst = *src;
    s->top = dst + 1;
}

inline bool toBoolean(LuaState* s, int idx) {
    HksObject* o = index2adr(s, idx);
    return o >= s->base && (o->type & 0xf) != 0 &&
        ((o->type & 0xf) != 1 || o->value.boolean != 0);
}

inline void popTop(LuaState* s, int n) {
    s->top += -n;
}

// src: PC_PDB_2019 0x141a40cb0
void addFunRepl(
    LuaState* s,
    const char* str,
    luaL_Buffer* b,
    const Capture* c,
    size_t init,
    size_t end,
    const RegexState* start)
{
    pushValue(s, 3);

    int32_t numArgs;
    if (c == 0) {
        hksi_lua_pushlstring(reinterpret_cast<lua_State*>(s), str + init, end - init);
        numArgs = 1;
    } else {
        for (int32_t i = 0; i < start->numCaptures; ++i) {
            if (c[i].endp == -1) {
                HksObject* dst = s->top;
                dst->value.number = static_cast<float>(c[i].startp + 1);
                dst->type = 3;
                s->top = dst + 1;
            } else {
                hksi_lua_pushlstring(
                    reinterpret_cast<lua_State*>(s),
                    str + c[i].startp,
                    static_cast<int64_t>(c[i].endp - c[i].startp));
            }
        }
        numArgs = start->numCaptures;
    }

    FUN_141a03200(reinterpret_cast<lua_State*>(s), numArgs, 1);

    if (toBoolean(s, -1)) {
        FUN_141a0f2a0(b);
        return;
    }

    popTop(s, 1);
    luaL_addlstring(b, str + init, end - init);
}

}
}
}   // namespace f4m_141a40cb0

// @f4 0x141a40e00
namespace f4m_141a40e00 {
namespace hkbInternal
{
// src: reasoned names for the script value tag and payload.
struct HksObject
{
    int type;
    union
    {
        void* object;
        float number;
    } value;
};

namespace hks
{
struct HksGlobal;
struct ActivationRecord;
struct hksInstruction;

struct ApiStack // src: PC_PDB_2019
{
    HksObject* stack;
    HksObject* top;
    HksObject* base;
};

struct CallStack // src: PC_PDB_2019
{
    ActivationRecord* records;
    ActivationRecord* lastRecord;
    ActivationRecord* current;
    const hksInstruction* currentInstruction;
};
} // namespace hks

// src: PC_PDB_2019 type name and reasoned stack field names.
struct lua_State
{
    size_t gcFlags;
    void* gcNext;
    unsigned int bytecodeSharingMode;
    unsigned int cClosureCount;
    hks::HksGlobal* global;
    hks::CallStack callStack;
    hks::ApiStack apiStack;
};

// src: Lua auxiliary library buffer layout.
struct luaL_Buffer
{
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* luaL_checklstring(lua_State* s, int arg, size_t* len);
const char* hks_obj_tolstring(lua_State* s, HksObject* object, size_t* len);
int luaL_optinteger(lua_State* s, int arg, int defaultValue);
void luaL_argcheck(lua_State* s, int condition, int arg, const char* message);
int luaL_error(lua_State* s, const char* format, ...);
void* lua_newuserdata(lua_State* s, size_t size);
void luaL_buffinit(lua_State* s, luaL_Buffer* buffer);
void luaL_addlstring(luaL_Buffer* buffer, const char* text, size_t len);

namespace hks
{
// src: PC_PDB_2019 type name and reasoned regex data field names.
struct rg_state
{
    const char* pattern;
    const void* instructions;
    const void* characterClasses;
    const void* captureInfo;
    int captureCount;
};

struct RegexCapture;
struct Capture;
struct RegexState;
struct LuaState;

// src: reasoned names for the match range endpoints.
struct MatchRange
{
    int begin;
    int end;
};

// src: reasoned names for the replacement argument's script type.
enum ReplacementType
{
    NoValue = -1,
    Nil = 0,
    Number = 3,
    String = 4,
    Table = 5,
    Function = 6,
    NativeFunction = 9,
    NativeClosure = 10,
    Structure = 12
};

rg_state* parse_pattern(lua_State* s, const char* pattern, size_t len, int flags, char* buffer);
int rg_find(rg_state* regex, const char* text, size_t init, const size_t len, size_t* begin, size_t* end, RegexCapture* captures);
void addFunRepl(LuaState* s, const char* text, luaL_Buffer* buffer, const Capture* captures, size_t begin, size_t end,
                const RegexState* regex);
} // namespace hks

struct HksRange;
namespace hks
{
void addTableRepl(lua_State* s, const char* text, luaL_Buffer* buffer, const HksRange* captures, size_t begin, size_t end);
} // namespace hks
} // namespace hkbInternal

int FUN_141a40a30(hkbInternal::lua_State* s, const char* text, hkbInternal::luaL_Buffer* buffer,
                 const hkbInternal::hks::RegexCapture* captures, size_t begin, size_t end,
                 const hkbInternal::hks::rg_state* regex);
void FUN_141a10190(hkbInternal::luaL_Buffer* buffer);

namespace hkbInternal
{
namespace hks
{
// src: PC_PDB_2019 0x141a40e00
int string_gsub(lua_State* s)
{
    size_t len = 0;
    size_t pattern_length = 0;
    const char* text = luaL_checklstring(s, 1, &len);
    const char* pattern = luaL_checklstring(s, 2, &pattern_length);

    HksObject* replacement = s->apiStack.base + 2;
    int replacementType;
    if (replacement >= s->apiStack.top)
        replacementType = NoValue;
    else
    {
        int type = replacement->type & 0xf;
        replacementType = static_cast<unsigned int>(type - NativeFunction) > NativeClosure - NativeFunction ? type : Function;
    }

    const int limit = luaL_optinteger(s, 4, INT_MAX);
    int remaining = limit;
    luaL_argcheck(s, (replacementType >= Number && replacementType <= Function) || replacementType == Structure, 3,
                 "table, struct, string, or function expected");

    HksObject* newTop = s->apiStack.base + 3;
    for (HksObject* slot = s->apiStack.top; slot < newTop; ++slot)
        slot->type = Nil;
    s->apiStack.top = newTop;

    char tempBuffer[0x830];
    rg_state* regex = parse_pattern(s, pattern, pattern_length, 0, tempBuffer);
    if (!regex)
        return luaL_error(s, "Pattern parsing error: %s", pattern);

    RegexCapture* captures = regex->captureCount
                                 ? static_cast<RegexCapture*>(lua_newuserdata(s, regex->captureCount * sizeof(MatchRange)))
                                 : 0;
    luaL_Buffer b;
    luaL_buffinit(s, &b);

    size_t init = 0;
    size_t begin = 0;
    size_t& end = pattern_length;
    end = 0;
    size_t copied = 0;
    while (rg_find(regex, text, init, len, &begin, &end, captures) && remaining)
    {
        const size_t start = begin;
        if (copied < start)
            luaL_addlstring(&b, text + copied, start - copied);

        size_t matchEnd;
        switch (replacementType)
        {
        case Number:
            replacement = s->apiStack.base + 2;
            if (replacement < s->apiStack.top)
                hks_obj_tolstring(s, replacement, 0);
            // Fall through.
        case String:
            matchEnd = end;
            if (!FUN_141a40a30(s, text, &b, captures, start, matchEnd, regex))
                return luaL_error(s, "invalid Capture index");
            break;
        case Table:
        case Structure:
            matchEnd = end;
            addTableRepl(s, text, &b, reinterpret_cast<const HksRange*>(captures), start, matchEnd);
            break;
        default:
            matchEnd = end;
            addFunRepl(reinterpret_cast<LuaState*>(s), text, &b, reinterpret_cast<const Capture*>(captures), start, matchEnd,
                       reinterpret_cast<const RegexState*>(regex));
            break;
        }

        --remaining;
        copied = matchEnd;
        if (start == matchEnd)
            end = ++matchEnd;
        init = matchEnd;
    }

    luaL_addlstring(&b, text + copied, len - copied);
    FUN_141a10190(&b);
    HksObject* result = s->apiStack.top;
    result->type = Number;
    result->value.number = static_cast<float>(limit - remaining);
    s->apiStack.top = result + 1;
    return 2;
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a40e00
