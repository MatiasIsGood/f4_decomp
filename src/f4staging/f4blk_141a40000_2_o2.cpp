// src/f4staging/f4blk_141a40000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <errno.h>
#include <string.h>
#include <intrin.h>

// @f4 0x141a420e0
namespace f4m_141a420e0 {
void FUN_141a03300(void*, int, int);
int FUN_141a0f620(void*, int);

int FUN_141a420e0(void* apArg1)
{
    int result = FUN_141a0f620(apArg1, 1);
    int result2 = FUN_141a0f620(apArg1, 2);
    FUN_141a03300(apArg1, result, result2);
    return 1;
}
}   // namespace f4m_141a420e0

// @f4 0x141a42130
namespace f4m_141a42130 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal {

struct lua_State;
struct HksObject;

struct StackValue
{
    uint32_t type;
    uint8_t unknown004[4];
    float number;
    uint8_t unknown00c[4];
};

struct lua_State
{
    uint8_t unknown000[0x48];
    StackValue* stack;
    StackValue* object;
};

struct HksObject
{
    uint8_t unknown000[1];
};

void hksL_checktable(lua_State* state, int index);

uint64_t hks_obj_objlen(lua_State* state, const HksObject* object);

}

int FUN_141a42130(hkbInternal::lua_State* state)
{
    hkbInternal::hksL_checktable(state, 1);
    uint64_t length = (state->object >= state->stack)
        ? 0
        : hkbInternal::hks_obj_objlen(state, (const hkbInternal::HksObject*)state->object);
    hkbInternal::StackValue* slot = state->stack;
    slot->type = 3;
    slot->number = (float)(int)length;
    state->stack = slot + 1;
    return 1;
}
}   // namespace f4m_141a42130

// @f4 0x141a42190
namespace f4m_141a42190 {
void FUN_141a0b910(__int64, __int64, int, __int64);
void FUN_141a0b9d0(__int64, __int64, int, __int64);
__int64 FUN_141a0ba90(__int64, __int64);
int FUN_141a10000(__int64, int, int);
void FUN_141a109f0(__int64, int);

int FUN_141a42190(__int64 obj)
{
    __int64 value2;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    unsigned int value9;
    __int64 value10;
    __int64 value11;
    __int64 ptr;
    unsigned int value12;
    __int64 value13;
    __int64 value14;
    FUN_141a109f0(obj, 1);
    __int64 value = *(__int64*)((char*)obj + 0x50);
    if ((unsigned __int64)value >= (unsigned __int64)*(__int64*)((char*)obj + 0x48)) {
        value2 = 0;
    } else {
        value2 = FUN_141a0ba90(obj, value);
    }
    unsigned int value3 = FUN_141a10000(obj, 2, (unsigned int)value2);
    unsigned int value4 = value3;
    if ((int)value3 >= 1) {
        if ((int)value3 <= (int)(unsigned int)value2) {
            value5 = *(__int64*)((char*)obj + 0x50);
            value6 = *(__int64*)((char*)obj + 0x48);
            FUN_141a0b910(obj, value5, value3, value6);
            *(__int64*)((char*)obj + 0x48) = value6 + 16;
            if ((int)value4 < (int)(unsigned int)value2) {
                do {
                    value7 = *(__int64*)((char*)obj + 0x48);
                    value8 = *(__int64*)((char*)obj + 0x50);
                    value9 = value4 + 1;
                    FUN_141a0b910(obj, value8, value9, value7);
                    value10 = *(__int64*)((char*)obj + 0x50);
                    value11 = value7 + 16;
                    *(__int64*)((char*)obj + 0x48) = value11;
                    FUN_141a0b9d0(obj, value10, value4, value11 + -16);
                    *(__int64*)((char*)obj + 0x48) += (__int64)-16;
                    value4 = value9;
                } while ((int)value9 < (int)(unsigned int)value2);
            }
            ptr = *(__int64*)((char*)obj + 0x48);
            value12 = (unsigned int)value2;
            value13 = ptr + 16;
            *(int*)ptr = 0;
            value14 = *(__int64*)((char*)obj + 0x50);
            *(__int64*)((char*)obj + 0x48) = value13;
            FUN_141a0b9d0(obj, value14, value12, value13 + -16);
            *(__int64*)((char*)obj + 0x48) += (__int64)-16;
            return 1;
        }
    }
    return 0;
}
}   // namespace f4m_141a42190

// @f4 0x141a422d0
namespace f4m_141a422d0 {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    uint64_t bits;
    float number;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uint64_t uiUnknown00;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct HksGlobal;

struct CallStack
{
    struct ActivationRecord;
    ActivationRecord* uiUnknown00;
    ActivationRecord* uiUnknown08;
    ActivationRecord* uiUnknown10;
    const hksInstruction* uiUnknown18;
    const hksInstruction* uiUnknown20;
    int uiUnknown28;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hksL_checktable(lua_State* s, int index);
void hks_obj_next(lua_State* s, const HksObject* table, HksObject* key, HksObject* value);
float hks_obj_tonumber(lua_State* s, const HksObject* object);

inline int lua_nextT(lua_State* s, int idx)
{
    const HksObject* table = s->m_apistack.base + (idx - 1);
    HksObject* key = s->m_apistack.top - 1;
    HksObject* value = key + 1;
    hks_obj_next(s, table, key, value);
    s->m_apistack.top = value + 1;
    if ((key->t & 0xf) == 0)
    {
        s->m_apistack.top -= 2;
        return 0;
    }
    return 1;
}

inline void lua_popT(lua_State* s, int n)
{
    s->m_apistack.top -= n;
}

inline float lua_tonumberT(lua_State* s, int idx)
{
    const HksObject* o = s->m_apistack.top + idx;
    if (o < s->m_apistack.base)
        return 0.0f;
    return hks_obj_tonumber(s, o);
}

inline void lua_settopT(lua_State* s, int index)
{
    if (index >= 0)
    {
        HksObject* top = s->m_apistack.top;
        HksObject* end = s->m_apistack.base + index;
        for (; top < end; ++top)
            top->t = 0;
        s->m_apistack.top = end;
    }
    else
        s->m_apistack.top += index + 1;
}

inline void lua_pushnilT(lua_State* s)
{
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

inline void lua_pushnumberT(lua_State* s, float n)
{
    HksObject* top = s->m_apistack.top;
    top->t = 3;
    top->v.number = n;
    s->m_apistack.top = top + 1;
}

namespace hks
{
// src: PC_PDB_2019 0x141a422d0
int table_maxn(lua_State* s)
{
    float maximum = 0.0f;
    hksL_checktable(s, 1);
    lua_settopT(s, 1);
    lua_pushnilT(s);
    while (lua_nextT(s, 1))
    {
        const HksObject* value = s->m_apistack.top - 1;
        lua_popT(s, 1);
        const HksObject* base = s->m_apistack.base;
        const HksObject* key = value - 1;
        if ((key < base ? 0 : (key->t & 0xf)) != 3)
            continue;
        const float index = lua_tonumberT(s, -1);
        if (index > maximum)
            maximum = index;
    }
    lua_settopT(s, 0);
    lua_pushnumberT(s, maximum);
    return 1;
}
}
}
}   // namespace f4m_141a422d0

// @f4 0x141a423f0
namespace f4m_141a423f0 {
extern void FUN_141a0b9d0(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a423f0(int64_t argument1,uint32_t argument2,uint32_t argument3)
{
  FUN_141a0b9d0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(argument2), (uint64_t)(*(int64_t *)(argument1 + 0x48) + -0x10));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  FUN_141a0b9d0((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x50)), (uint64_t)(argument3), (uint64_t)(*(int64_t *)(argument1 + 0x48) + -0x10));
  *(int64_t *)(argument1 + 0x48) = *(int64_t *)(argument1 + 0x48) + -0x10;
  return;
}
}   // namespace f4m_141a423f0

// @f4 0x141a42450
namespace f4m_141a42450 {
// Havok Script (hks) table library: sort_comp, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            int b;
        };
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNIL = 0,
        LUA_TBOOLEAN = 1
    };

    int hksi_lua_lessthan(lua_State* L, int index1, int index2);
    void hksi_lua_pushvalue(lua_State* L, int idx);
    void lua_call(lua_State* L, int nargs, int nresults);

    // the function argument (stack slot 2)
    __forceinline void hks_pushsortfunction(lua_State* L)
    {
        const HksObject* fn = L->m_base + 1;
        HksObject* top = L->m_top;
        *top = *fn;
        L->m_top = top + 1;
    }

    // move the top value down to slot -3
    __forceinline void hks_insert3(lua_State* L)
    {
        HksObject* __restrict top = L->m_top;
        HksObject c = *(top + (-1));
        top[-1] = top[-2];
        top[-2] = top[-3];
        top[-3] = c;
        L->m_top = top;
    }

    __forceinline int hksi_lua_toboolean(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        int t = o->t & 0xf;
        return !(t == LUA_TNIL || (t == LUA_TBOOLEAN && o->b == 0));
    }
}

// src: PC_PDB_2019 0x141a42450
int FUN_141a42450(hkbInternal::lua_State* L, int a, int b, int noFunction)   // sort_comp
{
    using namespace hkbInternal;
    if (noFunction)   // no function? use the standard comparison
        return hksi_lua_lessthan(L, a, b);
    hksi_lua_pushvalue(L, a);
    if (b < 0)
        --b;
    hksi_lua_pushvalue(L, b);
    hks_pushsortfunction(L);
    hks_insert3(L);
    lua_call(L, 2, 1);
    int res = hksi_lua_toboolean(L, -1);
    L->m_top -= 1;
    return res;
}
}   // namespace f4m_141a42450

// @f4 0x141a42530
namespace f4m_141a42530 {
namespace hkbInternal {
union HksValue {
  void *ptr;
  float number;
};
struct HksObject {
  unsigned t;
  HksValue v;
};
struct lua_State;
extern void hks_obj_rawgeti(lua_State *, const HksObject *, int, HksObject *);
struct lua_State {
  char callState[72];
  struct ApiStack {
    HksObject *top, *base;
  } m_apistack;
  void get(int index) {
    HksObject *top = m_apistack.top;
    hks_obj_rawgeti(this, m_apistack.base, index, top);
    m_apistack.top = top + 1;
  }
  void removeSecond() {
    HksObject *top = m_apistack.top;
    HksObject *src = top - 1;
    HksObject *dst = src - 1;
    for (int i = 0; i < 2; ++i)
      *dst++ = *src++;
    m_apistack.top = top - 1;
  }
};
namespace hks {
extern int FUN_141a42450(lua_State *, int, int, int);
extern void FUN_141a423f0(lua_State *, int, int);
// src: PC_PDB_2019 0x141a42530
void quicksort(lua_State *s, int l, int r, int flag) {
  if (l >= r)
    return;
  s->get(l);
  s->get(r);
  if (FUN_141a42450(s, -1, -2, flag))
    FUN_141a423f0(s, l, r);
  else
    s->m_apistack.top -= 2;
  if (r - l == 1)
    return;
  int mid = (l + r) / 2;
  s->get(l);
  s->get(mid);
  if (FUN_141a42450(s, -2, -1, flag)) {
    s->removeSecond();
    s->get(r);
    if (FUN_141a42450(s, -2, -1, flag))
      s->m_apistack.top -= 2;
    else
      FUN_141a423f0(s, mid, r);
  } else
    FUN_141a423f0(s, l, mid);
  if (r - l == 2)
    return;
  s->get(mid);
  int i = l + 1, j = r - 1;
  while (i <= j) {
    s->get(i);
    while (FUN_141a42450(s, -1, -2, flag)) {
      --s->m_apistack.top;
      s->get(++i);
    }
    s->get(j);
    while (FUN_141a42450(s, -3, -1, flag)) {
      --s->m_apistack.top;
      s->get(--j);
    }
    if (i <= j) {
      if (i != j)
        FUN_141a423f0(s, i, j);
      else
        s->m_apistack.top -= 2;
      ++i;
      --j;
    } else
      s->m_apistack.top -= 2;
  }
  --s->m_apistack.top;
  quicksort(s, l, j, flag);
  quicksort(s, i, r, flag);
}
} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a42530

// @f4 0x141a42890
namespace f4m_141a42890 {
// Havok Script (hks) table library: sort, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        void* v;
    };

    struct lua_State
    {
        uint8_t pad0000[0x48];
        HksObject* m_top;    // 0x48
        HksObject* m_base;   // 0x50
    };

    enum
    {
        LUA_TNONE = -1,
        LUA_TNIL = 0,
        LUA_TFUNCTION = 6,
        LUA_TIFUNCTION = 9,
        LUA_TCFUNCTION = 10
    };

    namespace hks
    {
        void quicksort(lua_State* L, int lo, int up, int noFunction);
    }

    void hksL_checktable(lua_State* L, int narg);
    size_t hks_obj_objlen(lua_State* L, const HksObject* o);
    void luaL_argcheck(lua_State* L, int cond, int narg, const char* extramsg);

    // a positive index's slot, or null past the top
    __forceinline const HksObject* hks_argslot(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        return o < L->m_top ? o : 0;
    }

    __forceinline size_t hksi_lua_objlen(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return hks_obj_objlen(L, o);
    }

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline int hksi_lua_isnil(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return 0;
        return (o->t & 0xf) == LUA_TNIL;
    }

    __forceinline int hksi_lua_type(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        if (o >= L->m_top)
            return LUA_TNONE;
        int t = o->t & 0xf;
        if (t == LUA_TIFUNCTION || t == LUA_TCFUNCTION)
            return LUA_TFUNCTION;
        return t;
    }
}

extern const char DAT_142dfbe58[];   // "function expected"

// src: PC_PDB_2019 0x141a42890
int FUN_141a42890(hkbInternal::lua_State* L)   // sort
{
    using namespace hkbInternal;
    hksL_checktable(L, 1);
    size_t n = hksi_lua_objlen(L, 1);
    if (n <= 1)   // only one element?
        return 0;
    hksi_lua_settop(L, 2);   // make sure there is two arguments
    const HksObject* f = L->m_base + 1;
    if (!(f < L->m_top && (f->t & 0xf) == LUA_TNIL))   // is there a 2nd argument?
        luaL_argcheck(L, hksi_lua_type(L, 2) == LUA_TFUNCTION, 2, DAT_142dfbe58);
    hks::quicksort(L, 1, (int)n, hksi_lua_isnil(L, 2));
    return 0;
}
}   // namespace f4m_141a42890

// @f4 0x141a429b0
namespace f4m_141a429b0 {
struct lua_State;
struct HksObject;

extern "C" uint64_t FUN_141a0ba90(lua_State* state, const HksObject* obj);
extern "C" uint64_t FUN_141a52620(lua_State* state, int index);
extern "C" void FUN_141a036c0(lua_State* state, int count);
extern "C" void FUN_141a52750(lua_State* state, const char* str, uint64_t len);

namespace hkbInternal
{
struct HksBuffer
{
    char* m0;
    int m8;
    uint8_t pad0c[4];
    lua_State* m10;
    char m18[1];
};

// src: PC_PDB_2019 0x141a429b0
void hksi_bufferToStack(HksBuffer* buffer)
{
    if (buffer->m8 > 1)
    {
        lua_State* state = buffer->m10;
        int index = 1;
        uint64_t total = 0;
        uint64_t top = (uint64_t)*(uint64_t*)((uint8_t*)state + 0x48) - 0x10;
        if (top < *(uint64_t*)((uint8_t*)state + 0x50))
            total = 0;
        else
            total = FUN_141a0ba90(state, (const HksObject*)top);
        int stackIndex = -2;
        while (true)
        {
            uint64_t partLen = FUN_141a52620(state, stackIndex);
            int remaining = buffer->m8 - index + 1;
            if (remaining >= 10 || total > partLen)
            {
                total += partLen;
                ++index;
                --stackIndex;
                if (index >= buffer->m8)
                    break;
            }
            else
                break;
        }
        FUN_141a036c0(state, index);
        buffer->m8 += 1 - index;
    }
    char* start = buffer->m0;
    uint64_t len = (uint64_t)start - (uint64_t)buffer - 0x18;
    FUN_141a52750(buffer->m10, buffer->m18, len);
    ++buffer->m8;
    buffer->m0 = buffer->m18;
}
}
}   // namespace f4m_141a429b0

// @f4 0x141a42a90
namespace f4m_141a42a90 {
struct Stream_141a42a90;

int FUN_141a16da0(Stream_141a42a90*);
void FUN_141a16db0(Stream_141a42a90*, int, int);

int FUN_141a42a90(Stream_141a42a90* stream)
{
    int ch = FUN_141a16da0(stream);
    if (ch != 0x23)
    {
        FUN_141a16db0(stream, 0, 0);
        return 0;
    }

    int count = 1;
    do
    {
        if (ch == -1)
            break;
        ++count;
        ch = (int8_t)FUN_141a16da0(stream);
    } while (ch != 0x0a);

    return count;
}
}   // namespace f4m_141a42a90

// @f4 0x141a42af0
namespace f4m_141a42af0 {
namespace hkbInternal {

struct lua_State;

const char* lua_pushfstring(lua_State* L, const char* fmt, ...);

// src: PC_PDB_2019 0x141a42af0
int return_file_error(lua_State* s, const char* filename)
{
    char errormessage[80];
    strerror_s(errormessage, sizeof(errormessage), errno);
    lua_pushfstring(s, "cannot open %s: %s", filename, errormessage);
    return -5;
}

}
}   // namespace f4m_141a42af0

// @f4 0x141a42b50
namespace f4m_141a42b50 {
namespace hkbInternal { void cleanFileName(const char* instr, char* outstr); }

// src: PC_PDB_2019 0x141a42b50
void hkbInternal::cleanFileName(const char* instr, char* outstr)
{
    int count = 0;
    unsigned dots = 0;
    while (*instr)
    {
        if (++count == 0x103)
            break;
        char c = *instr;
        if (c == '.')
        {
            dots++;
        }
        else if (dots == 1 && (c == '/' || c == '\\'))
        {
            dots = 0;
        }
        else
        {
            if (dots)
            {
                for (unsigned i = 0; i < dots; i++)
                    *outstr++ = '.';
                dots = 0;
            }
            *outstr++ = *instr;
        }
        instr++;
    }
    *outstr = 0;
}
}   // namespace f4m_141a42b50

// @f4 0x141a42bf0
namespace f4m_141a42bf0 {
struct HksFile;

int FUN_141a16d80(HksFile* file);
size_t FUN_141a16f70(void* data, size_t elementSize, size_t count, HksFile* file);

struct HksFileReaderData
{
    uint32_t state;
    uint8_t pad04[4];
    HksFile* file;
    uint8_t buffer[0x800];
};

// src: PC_PDB_2019 0x141a42bf0
char* fileReader(HksFile* s, HksFileReaderData* data, size_t* size)
{
    if (data->state != 0)
    {
        uint8_t* text = (uint8_t*)data + 0x10;
        data->state = 0;
        text[0] = 0x0a;
        *(uint8_t*)((uint8_t*)data + 0x11) = 0;
        *size = 1;
        return (char*)text;
    }

    if (FUN_141a16d80(data->file) != 0)
        return 0;

    HksFile* file = data->file;
    uint8_t* buffer = (uint8_t*)data + 0x10;
    size_t result = FUN_141a16f70(buffer, 1, 0x800, file);
    *size = result;
    return result != 0 ? (char*)buffer : 0;
}
}   // namespace f4m_141a42bf0

// @f4 0x141a42c90
namespace f4m_141a42c90 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

struct Object_141a42c90;
struct Object2_141a42c90;

struct Object_141a42c90
{
    void* m0; // +0x0
    void* m8; // +0x8
};

struct Object2_141a42c90
{
    void* m0; // +0x0
};


void* FUN_141a42c90(void* apArg1, Object_141a42c90* apArg2, Object2_141a42c90* apArg3)
{
    if (apArg2->m8 == 0)
    {
        return 0;
    }
    apArg3->m0 = apArg2->m8;
    void* value = apArg2->m0;
    apArg2->m8 = 0;
    return value;
}
}   // namespace f4m_141a42c90

// @f4 0x141a42cb0
namespace f4m_141a42cb0 {
int FUN_141a42cb0(int64_t *argument1)
{
  int64_t value1;
  int value2;

  value2 = 0;
  value1 = *argument1;
  while (value1 != 0) {
    argument1 = argument1 + 2;
    value2 = value2 + 1;
    value1 = *argument1;
  }
  return value2;
}
}   // namespace f4m_141a42cb0

// @f4 0x141a42ce0
namespace f4m_141a42ce0 {
namespace hkbInternal {
union HksValue { void *pointer; float number; };
struct HksObject { unsigned t; HksValue v; };
struct lua_State {
    char callState[72];
    struct ApiStack { HksObject *top, *base; } m_apistack;
    void removeSecond() {
        HksObject *top = m_apistack.top;
        for (int i = -2; i < 0; ++i)
            top[i] = top[i + 1];
        m_apistack.top = top - 1;
    }
};
typedef int (*lua_CFunction)(lua_State*);
struct luaL_Reg { const char *name; lua_CFunction func; };
const char* luaL_findtable(lua_State*, int, const char*, int);
void hksi_lua_pushlstring(lua_State*, const char*, size_t);
HksObject hks_obj_getfield(lua_State*, HksObject, HksObject);
int luaL_error(lua_State*, const char*, ...);
void hksi_lua_setfield(lua_State*, int, const char*);
void hksi_lua_insert(lua_State*, int);
void hksi_lua_pushvalue(lua_State*, int);
int hkss_stringPrint(char*, size_t, const char*, ...);
void hks_pushcclosure(lua_State*, lua_CFunction, int, const char*, int, int);
}
using namespace hkbInternal;
extern int FUN_141a42cb0(const luaL_Reg* functions);
void FUN_141a42ce0(lua_State *s, const char *libname, const luaL_Reg *functions, int nup, int isHksFunc) {
    lua_State::ApiStack &stack = s->m_apistack;
    if (libname) {
        luaL_findtable(s, -10000, "_LOADED", 1);
        HksObject table = stack.top[-1];
        hksi_lua_pushlstring(s, libname, strlen(libname));
        HksObject field = hks_obj_getfield(s, table, stack.top[-1]);
        HksObject *out = stack.top;
        stack.top = out - 1;
        out--;
        *out++ = field;
        stack.top = out;
        HksObject *top = stack.top - 1;
        if (top < stack.base || ((top->t & 15) != 5 && (top->t & 15) != 12)) {
            --stack.top;
            if (luaL_findtable(s, -10002, libname, FUN_141a42cb0(functions)))
                luaL_error(s, "name conflict for module '%s'", libname);
            HksObject *dest = stack.top;
            *dest = dest[-1];
            stack.top = dest + 1;
            hksi_lua_setfield(s, -3, libname);
        }
        s->removeSecond();
        hksi_lua_insert(s, -(nup + 1));
    }
    const char *name;
    for (; (name = functions->name) != 0; ++functions) {
        for (int i = 0; i < nup; ++i)
            hksi_lua_pushvalue(s, -nup);
        char fullName[512];
        if (libname) {
            hkss_stringPrint(fullName, sizeof(fullName), "%s.%s", libname, functions->name);
            name = fullName;
        }
        hks_pushcclosure(s, functions->func, nup, name, isHksFunc, 0);
        hksi_lua_setfield(s, -(nup + 2), functions->name);
    }
    stack.top -= nup;
}
}   // namespace f4m_141a42ce0

// @f4 0x141a42f50
namespace f4m_141a42f50 {
// Same code as 0x141b15ec0 (matched). Original name unknown.

void FUN_141a42f50(void* context, const char* format, ...)
{
}
}   // namespace f4m_141a42f50

// @f4 0x141a42f70
namespace f4m_141a42f70 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void FUN_141a075f0(void*, void*, void*);
void FUN_141a07640(void*, void*, void*);

void FUN_141a42f70(void* apArg1, Object* apArg2)
{
    FUN_141a07640(&apArg2->m18, apArg1, apArg2);
    FUN_141a075f0(&apArg2->m18, apArg1, apArg2);
}
}   // namespace f4m_141a42f70

// @f4 0x141a42fc0
namespace f4m_141a42fc0 {
namespace hkbInternal
{
struct lua_State;

struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_Debug
{
    int event;
    const char* name;
    const char* namewhat;
    const char* what;
    const char* source;
    int currentline;
    int nups;
    int linedefined;
    int lastlinedefined;
    void* reserved;
    char short_src[512];
    void* reserved2[2];
};

typedef void (*PrintFunction)(lua_State* s, const char* format, ...);

struct global_State
{
    char reserved0[0x200];
    lua_State* mainThread;
    char reserved1[0x390];
    PrintFunction debugPrint;
};

struct lua_State
{
    void* header[2];
    global_State* globalState;
    void* reserved[6];
    HksObject* top;
    HksObject* base;
};

const char* hks_obj_tolstring(lua_State* s, HksObject* o, unsigned __int64* len);
const char* hks_getname(lua_State* s);
const char* lua_getlocal(lua_State* s, lua_Debug* ar, int n);
void hksL_tostring(lua_State* s, int index);

int hksDefaultPanic(lua_State* s);
}

using namespace hkbInternal;

int FUN_141a03570(lua_State* s, int level, lua_Debug* ar);
int FUN_141a03550(lua_State* s, const char* what, lua_Debug* ar);

extern const char DAT_142c9e97c[];
extern const char DAT_142dfc890[];
extern const char DAT_142dfc8c8[];
extern const char DAT_142dfc8e8[];
extern const char DAT_142dfc908[];
extern const char DAT_142dfc928[];

namespace
{
inline const char* ToString(lua_State* s, int index)
{
    HksObject* o = s->top + index;
    if (o < s->base)
        return 0;
    return hks_obj_tolstring(s, o, 0);
}
}

// src: PC_PDB_2019 0x141a42fc0
int hkbInternal::hksDefaultPanic(lua_State* s)
{
    const char* message = ToString(s, -1);
    PrintFunction print = s->globalState->debugPrint;
    lua_State* mainThread = s->globalState->mainThread;
    print(s, DAT_142dfc890, hks_getname(mainThread), hks_getname(mainThread));
    print(s, DAT_142dfc8c8, message);
    print(s, DAT_142dfc8e8);

    lua_Debug record;
    for (int level = 1; FUN_141a03570(s, level, &record); ++level)
    {
        if (!record.name)
            record.name = "?";
        FUN_141a03550(s, "Snlu", &record);
        print(s, DAT_142dfc908, record.name, record.short_src, record.currentline);

        int index = 1;
        const char* localName = lua_getlocal(s, &record, index);
        while (localName)
        {
            hksL_tostring(s, -1);
            print(s, DAT_142dfc928, index, localName, ToString(s, -1));
            --s->top;
            ++index;
            localName = lua_getlocal(s, &record, index);
        }
    }

    __debugbreak();
    return 0;
}
}   // namespace f4m_141a42fc0
