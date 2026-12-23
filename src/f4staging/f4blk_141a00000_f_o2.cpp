// src/f4staging/f4blk_141a00000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdarg.h>

// @f4 0x141a0f000
namespace f4m_141a0f000 {
extern unsigned char DAT_142df48a0[];
void FUN_141a10be0(void*, const char*, void*, int);

int FUN_141a0f000(void* apArg1)
{
    FUN_141a10be0(apArg1, "serialize", DAT_142df48a0, 1);
    return 1;
}
}   // namespace f4m_141a0f000

// @f4 0x141a0f030
namespace f4m_141a0f030 {
extern void FUN_141a344f0(uint64_t);

void FUN_141a0f030(uint64_t argument1,uint64_t argument2,uint64_t argument3)
{
  uint64_t frame58[9];

  frame58[1] = 0;
  frame58[3] = 0;
  frame58[5] = 0;
  frame58[6] = 0;
  frame58[7] = 0;
  frame58[8] = 0;
  frame58[0] = argument1;
  frame58[2] = argument2;
  frame58[4] = argument3;
  FUN_141a344f0((uint64_t)(frame58));
  return;
}
}   // namespace f4m_141a0f030

// @f4 0x141a0f080
namespace f4m_141a0f080 {
namespace hkbInternal {

struct lua_State;

typedef const char* (*lua_Reader)(lua_State* L, void* ud, unsigned __int64* size);
typedef int (*lua_Writer)(lua_State* L, const void* p, unsigned __int64 size, void* ud);

namespace hks {

// Saves or restores a Lua state through a reader or writer callback.  src: PC_PDB_2019
class Serializer {
public:
    Serializer(lua_State* L, lua_Reader reader, void* ud)
        : m_state(L), m_reader(reader), m_writer(0), m_userData(ud), m_buffer(0), m_bufferSize(0), m_position(0),
          m_objects(0), m_numObjects(0)
    {
    }

    void unpersist();

    lua_State* m_state;
    lua_Reader m_reader;
    lua_Writer m_writer;
    void* m_userData;
    const char* m_buffer;
    unsigned __int64 m_bufferSize;
    unsigned __int64 m_position;
    void* m_objects;
    unsigned __int64 m_numObjects;
};

}

// Restores a state saved by hks_persist.  src: PC_PDB_2019 0x141a0f080
void hks_unpersist(lua_State* L, lua_Reader reader, void* ud)
{
    hks::Serializer serialize(L, reader, ud);
    serialize.unpersist();
}

}
}   // namespace f4m_141a0f080

// @f4 0x141a0f0d0
namespace f4m_141a0f0d0 {
namespace hkbInternal
{
    struct lua_State;

    typedef int (*lua_CFunction)(lua_State*);

    struct luaL_Reg
    {
        const char* name;
        lua_CFunction func;
    };

    // lualibs: the standard libraries to open, terminated by a null name
    extern const luaL_Reg DAT_142df48f0[];

    // hks_pushnamedcclosure / lua_call: one-jump API thunks to hksi_hks_pushnamedcclosure / hksi_lua_call (no symbols)
    void FUN_141a03460(lua_State* s, lua_CFunction fn, int n, const char* functionName, int treatClosureAsFunc);
    void FUN_141a03200(lua_State* s, int nargs, int nresults);

    // Opens every standard library: calls each library's opener as a named C function.
    // src: PC_PDB_2019 0x141a0f0d0
    void luaL_openlibs(lua_State* s)
    {
        for (int i = 0; DAT_142df48f0[i].name; ++i)
        {
            FUN_141a03460(s, DAT_142df48f0[i].func, 0, DAT_142df48f0[i].name, 0);
            FUN_141a03200(s, 0, 0);
        }
    }
}
}   // namespace f4m_141a0f0d0

// @f4 0x141a0f160
namespace f4m_141a0f160 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addchar(luaL_Buffer* buffer, char c);

    // src: PC_PDB_2019 0x141a0f160
    void luaL_addchar(luaL_Buffer* buffer, char c)
    {
        hksi_luaL_addchar(buffer, c);
    }
}
}   // namespace f4m_141a0f160

// @f4 0x141a0f170
namespace f4m_141a0f170 {
struct ByteWriter_141a0f170 {
    uint8_t* cursor;
};

void FUN_141a429b0();

void FUN_141a0f170(ByteWriter_141a0f170* writer, uint8_t value)
{
    if ((uint64_t)((uint8_t*)writer - writer->cursor + 0x218) < 1)
        FUN_141a429b0();
    *writer->cursor = value;
    ++writer->cursor;
}
}   // namespace f4m_141a0f170

// @f4 0x141a0f1c0
namespace f4m_141a0f1c0 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len);

    // src: PC_PDB_2019 0x141a0f1c0
    void luaL_addlstring(luaL_Buffer* buffer, const char* s, size_t len)
    {
        hksi_luaL_addlstring(buffer, s, len);
    }
}
}   // namespace f4m_141a0f1c0

// @f4 0x141a0f1d0
namespace f4m_141a0f1d0 {
namespace hkbInternal
{
struct lua_State;

struct luaL_Buffer
{
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

void hksi_luaL_addlstring(luaL_Buffer* buffer, char const* s, unsigned __int64 len);
}

void FUN_141a429b0(hkbInternal::luaL_Buffer* buffer);

// src: PC_PDB_2019 0x141a0f1d0
void hkbInternal::hksi_luaL_addlstring(luaL_Buffer* buffer, char const* s, unsigned __int64 len)
{
    if (len == 0)
        return;

    unsigned __int64 remaining = len;
    char const* src = s;
    luaL_Buffer* state = buffer;

    do
    {
        unsigned __int64 available = (unsigned __int64)state - (unsigned __int64)state->p + 0x218;
        unsigned __int64 chunk = available;
        if (chunk > remaining)
            chunk = remaining;

        if (chunk != 0)
        {
            memcpy(state->p, src, chunk);
            state->p += chunk;
            src += chunk;
            remaining -= chunk;
        }
        else
        {
            FUN_141a429b0(state);
        }
    } while (remaining != 0);
}
}   // namespace f4m_141a0f1d0

// @f4 0x141a0f260
namespace f4m_141a0f260 {
// src: PC_PDB_2019 0x141a0f260  void hkbInternal::luaL_addsize(hkbInternal::luaL_Buffer* buffer, unsigned __int64 n)
struct FUN_141a0f260
{
    uint64_t value;           // 0x00
    void add(uint64_t v);
};

void FUN_141a0f260::add(uint64_t v)
{
    value += v;
}
}   // namespace f4m_141a0f260

// @f4 0x141a0f270
namespace f4m_141a0f270 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addstring(luaL_Buffer* b, const char* s);

    // src: PC_PDB_2019 0x141a0f270
    void luaL_addstring(luaL_Buffer* b, const char* s)
    {
        hksi_luaL_addstring(b, s);
    }
}
}   // namespace f4m_141a0f270

// @f4 0x141a0f280
namespace f4m_141a0f280 {
// src: PC_PDB_2019 0x141a0f280

namespace hkbInternal
{

class lua_State;

struct luaL_Buffer
{
    char* p;           // 0x000
    int lvl;           // 0x008
    lua_State* L;      // 0x010
    char buffer[512];  // 0x018
};

void hksi_luaL_addlstring(luaL_Buffer* b, const char* s, size_t length);

void hksi_luaL_addstring(luaL_Buffer* b, const char* s)
{
    hksi_luaL_addlstring(b, s, strlen(s));
}

}  // namespace hkbInternal
}   // namespace f4m_141a0f280

// @f4 0x141a0f2a0
namespace f4m_141a0f2a0 {
namespace hkbInternal
{
    struct luaL_Buffer;
    void hksi_luaL_addvalue(luaL_Buffer* buffer);

    // src: PC_PDB_2019 0x141a0f2a0
    void luaL_addvalue(luaL_Buffer* buffer)
    {
        hksi_luaL_addvalue(buffer);
    }
}
}   // namespace f4m_141a0f2a0

// @f4 0x141a0f2b0
namespace f4m_141a0f2b0 {
namespace hkbInternal {

struct HksObject {
    uint64_t t;
    uint64_t v;
};

struct ApiStackStub {
    HksObject* top;
    HksObject* base;
    uint8_t unk10[0x10];
};

struct lua_State {
    uint8_t unk00[0x48];
    ApiStackStub m_apistack;     // +0x48
    uint8_t unk68[0xe8 - 0x68];
};

struct luaL_Buffer {
    char* p;
    int lvl;
    lua_State* L;
    char buffer[512];
};

const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
struct HksBuffer;
void hksi_bufferToStack(HksBuffer* B);
void hksi_luaL_addlstring(luaL_Buffer* B, const char* s, size_t l);

__forceinline const char* lua_tolstring(lua_State* L, size_t* len)
{
    HksObject* o = L->m_apistack.top - 1;
    if (o < L->m_apistack.base)
        return 0;
    return hks_obj_tolstring(L, o, len);
}

__forceinline int lua_gettop(lua_State* L)
{
    return (int)(L->m_apistack.top - L->m_apistack.base);
}

__forceinline void lua_insert(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int c = idx > 0 ? lua_gettop(L) - idx + 1 : -idx;
    __int64 count = c;
    HksObject value = top[-1];
    for (__int64 i = 1; i < count; ++i)
        top[-i] = top[-i - 1];
    top[-count] = value;
    L->m_apistack.top = top;
}

__forceinline void lua_remove(lua_State* L, int idx)
{
    HksObject* top = L->m_apistack.top;
    int r = idx;
    if (idx > 0)
        r = idx - (int)(top - L->m_apistack.base) - 1;
    __int64 rel = r;
    if (rel < 0) {
        for (__int64 i = rel; i < 0; ++i)
            top[i] = top[i + 1];
    }
    L->m_apistack.top = top - 1;
}

// src: PC_PDB_2019 0x141a0f2b0
void hksi_luaL_addvalue(luaL_Buffer* buffer)
{
    size_t length;
    const char* s = lua_tolstring(buffer->L, &length);
    size_t room = (size_t)(buffer->buffer + 512 - buffer->p);
    size_t remaining = length;
    size_t n = room > remaining ? remaining : room;
    if (n) {
        memcpy(buffer->p, s, n);
        buffer->p += n;
        s += n;
        remaining -= n;
    }
    if (remaining == 0) {
        buffer->L->m_apistack.top--;
        return;
    }
    int idx = lua_gettop(buffer->L) - buffer->lvl - 1;
    lua_insert(buffer->L, idx);
    hksi_bufferToStack((HksBuffer*)buffer);
    hksi_luaL_addlstring(buffer, s, remaining);
    lua_remove(buffer->L, idx);
}

}
}   // namespace f4m_141a0f2b0

// @f4 0x141a0f440
namespace f4m_141a0f440 {
void FUN_141a0f460(void* self, uint32_t index, void* value);

void FUN_141a0f440(void* self, uint32_t index, uint32_t count, void* value)
{
    if (index == 0)
        FUN_141a0f460(self, count, value);
}
}   // namespace f4m_141a0f440

// @f4 0x141a0f460
namespace f4m_141a0f460 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_argerror(lua_State* s, int narg, const char* extramsg);

    // src: PC_PDB_2019 0x141a0f460
    int luaL_argerror(lua_State* s, int narg, const char* extramsg)
    {
        return hksi_luaL_argerror(s, narg, extramsg);
    }
}
}   // namespace f4m_141a0f460

// @f4 0x141a0f470
namespace f4m_141a0f470 {
namespace hkbInternal {

struct lua_State;

struct lua_Debug
{
    int event;                  // 0x00
    const char* name;           // 0x08
    char pad[0x250 - 0x10];
};

int hksi_lua_getstack(lua_State* s, int level, lua_Debug* ar);
int hksi_lua_getinfo(lua_State* s, const char* what, lua_Debug* ar);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);

// src: PC_PDB_2019 0x141a0f470
int hksi_luaL_argerror(lua_State* s, int narg, const char* extramsg)
{
    lua_Debug ar;
    if (!hksi_lua_getstack(s, 0, &ar))
        return hksi_luaL_error(s, "bad argument #%d (%s)", narg, extramsg);
    hksi_lua_getinfo(s, "n", &ar);
    if (ar.name == 0)
        ar.name = "?";
    else if (strcmp(ar.name, "method") == 0)
        narg--;
    return hksi_luaL_error(s, "bad argument #%d to '%s' (%s)", narg, ar.name, extramsg);
}

}
}   // namespace f4m_141a0f470

// @f4 0x141a0f540
namespace f4m_141a0f540 {
namespace hkbInternal
{
    struct lua_State;
    struct luaL_Buffer;
    void hksi_luaL_buffinit(lua_State* s, luaL_Buffer* b);

    // src: PC_PDB_2019 0x141a0f540
    void luaL_buffinit(lua_State* s, luaL_Buffer* b)
    {
        hksi_luaL_buffinit(s, b);
    }
}
}   // namespace f4m_141a0f540

// @f4 0x141a0f550
namespace f4m_141a0f550 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    void* m10; // +0x10
    unsigned char m18; // +0x18
};


void* FUN_141a0f550(void* apArg1, Object* apArg2)
{
    apArg2->m10 = apArg1;
    apArg2->m8 = 0;
    apArg2->m0 = &apArg2->m18;
    return &apArg2->m18;
}
}   // namespace f4m_141a0f550

// @f4 0x141a0f570
namespace f4m_141a0f570 {
namespace hkbInternal {

struct HksObject {
    uint32_t m_type;
    uint32_t m_pad;
    uint64_t m_value;
};

namespace hks {

struct ApiStack {
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

} // namespace hks

struct lua_State {
    uint8_t m_pad00[72];
    hks::ApiStack m_apistack;
    uint8_t m_pad68[232 - 104];
};

int luaL_getmetafield(lua_State* s, int obj, const char* e);
void hksi_lua_pushvalue(lua_State* s, int index);

} // namespace hkbInternal

extern "C" void FUN_141a03200(hkbInternal::lua_State* s, int nargs, int nresults);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a0f570
int luaL_callmeta(lua_State* s, int obj, const char* e) {
    if (obj <= 0) {
        obj += static_cast<int>(s->m_apistack.top - s->m_apistack.base) + 1;
    }
    if (luaL_getmetafield(s, obj, e)) {
        hksi_lua_pushvalue(s, obj);
        FUN_141a03200(s, 1, 1);
        return 1;
    }
    return 0;
}

} // namespace hkbInternal
}   // namespace f4m_141a0f570

// @f4 0x141a0f5e0
namespace f4m_141a0f5e0 {
void FUN_141a0f460(void*, int, const char*);
int FUN_141a540c0(void*, int);

void FUN_141a0f5e0(void* apArg1, int apArg2)
{
    if (FUN_141a540c0(apArg1, apArg2) == -1)
    {
        FUN_141a0f460(apArg1, apArg2, "value expected");
    }
}
}   // namespace f4m_141a0f5e0

// @f4 0x141a0f620
namespace f4m_141a0f620 {
void FUN_141a103e0(void*, int, const char*);
int FUN_141a51f60(void*, int);
int FUN_141a53b20(void*, int);

int FUN_141a0f620(void* apArg1, int apArg2)
{
    int result = FUN_141a53b20(apArg1, apArg2);
    if (result == 0)
    {
        int result2 = FUN_141a51f60(apArg1, apArg2);
        if (result2 == 0)
        {
            FUN_141a103e0(apArg1, apArg2, "integer");
        }
    }
    return result;
}
}   // namespace f4m_141a0f620

// @f4 0x141a0f680
namespace f4m_141a0f680 {
namespace hkbInternal
{
    struct lua_State;
    const char* hksi_luaL_checklstring(lua_State* s, int narg, size_t* len);

    // src: PC_PDB_2019 0x141a0f680
    const char* luaL_checklstring(lua_State* s, int narg, size_t* len)
    {
        return hksi_luaL_checklstring(s, narg, len);
    }
}
}   // namespace f4m_141a0f680

// @f4 0x141a0f690
namespace f4m_141a0f690 {
extern void FUN_141a103f0(uint64_t, uint64_t, uint64_t);
extern uint64_t FUN_141a53c20(void);

int64_t FUN_141a0f690(uint64_t argument1,uint32_t argument2)
{
  int64_t value1;

  value1 = FUN_141a53c20();
  if (value1 == 0) {
    FUN_141a103f0((uint64_t)(argument1), (uint64_t)(argument2), (uint64_t)("string"));
  }
  return value1;
}
}   // namespace f4m_141a0f690

// @f4 0x141a0f740
namespace f4m_141a0f740 {
namespace hkbInternal {

struct lua_State;

int hkss_stringPrint(char* buf, size_t size, const char* fmt, ...);
int luaL_argerror(lua_State* s, int narg, const char* extramsg);
const char* luaL_optlstring(lua_State* s, int narg, const char* def, size_t* len);
int luaL_typerror(lua_State* s, int narg, const char* tname);

}

namespace hkbInternal {
// src: PC_PDB_2019 0x141a0f740
int luaL_checkoption(lua_State* s, int narg, const char* def, const char* const* const lst)
{
    int i = 0;
    const char* name = luaL_optlstring(s, narg, 0, 0);
    if (!name) {
        if (!def)
            return luaL_typerror(s, narg, "string");
        name = def;
    }
    while (lst[i]) {
        if (strcmp(lst[i], name) == 0)
            break;
        ++i;
    }
    if (!lst[i]) {
        char buffer[64];
        hkss_stringPrint(buffer, 64, "invalid option '%s'", name);
        luaL_argerror(s, narg, buffer);
        return 0;
    }
    return i;
}
}
}   // namespace f4m_141a0f740

// @f4 0x141a0f830
namespace f4m_141a0f830 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checkstack(lua_State* s, int sz, const char* msg);

    // src: PC_PDB_2019 0x141a0f830
    void luaL_checkstack(lua_State* s, int sz, const char* msg)
    {
        hksi_luaL_checkstack(s, sz, msg);
    }
}
}   // namespace f4m_141a0f830

// @f4 0x141a0f840
namespace f4m_141a0f840 {
namespace hkbInternal {

struct lua_State;

struct HksObject {
    char m_data[16];
};

namespace hks {

struct ApiStack {
    HksObject* m_top;    // +0x00 of ApiStack (lua_State +0x48)
    void*      m_pad;    // +0x08
    HksObject* m_last;   // +0x10 of ApiStack (lua_State +0x58)
};

struct CallStack {
    char m_data[48];     // lua_State +0x18 .. +0x48
    void growApiStack(lua_State* s, int n);
};

} // namespace hks

struct lua_State {
    char                 m_chunk[0x18];   // +0x00 ChunkHeader and m_global
    hks::CallStack       m_callStack;      // +0x18
    hks::ApiStack        m_apistack;       // +0x48
    char                 m_rest[232 - 0x68];
};

void hksi_luaL_checkstack(lua_State* s, int sz, char const* msg);

} // namespace hkbInternal

// src: PC_PDB_2019 0x141a0f840
void hkbInternal::hksi_luaL_checkstack(hkbInternal::lua_State* s, int sz, char const* msg)
{
    if (sz > 0 && s->m_apistack.m_top + sz > s->m_apistack.m_last)
        s->m_callStack.growApiStack(s, sz);
}
}   // namespace f4m_141a0f840

// @f4 0x141a0f870
namespace f4m_141a0f870 {
namespace hkbInternal
{
    struct lua_State;
    void hksi_luaL_checktype(lua_State* s, int narg, int t);

    // src: PC_PDB_2019 0x141a0f870
    void luaL_checktype(lua_State* s, int narg, int t)
    {
        hksi_luaL_checktype(s, narg, t);
    }
}
}   // namespace f4m_141a0f870

// @f4 0x141a0f880
namespace f4m_141a0f880 {
uint32_t FUN_141a540c0(void* self);
void* FUN_141a04190(void* self, uint32_t index);
void FUN_141a103f0(void* self, uint32_t index, void* value);

void FUN_141a0f880(void* self, uint32_t arg2, uint32_t arg3)
{
    if (FUN_141a540c0(self) != arg3)
    {
        void* value = FUN_141a04190(self, arg3);
        FUN_141a103f0(self, arg2, value);
    }
}
}   // namespace f4m_141a0f880

// @f4 0x141a0f8d0
namespace f4m_141a0f8d0 {
// Havok Script (hks) auxiliary library: luaL_checkudata, as Lua 5.1's lauxlib.c, with the hks stack inlines.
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
        HksObject* m_top;     // 0x48
        HksObject* m_base;    // 0x50
    };

    int hksi_lua_isuserdata(lua_State* L, int idx);
    int hksi_lua_getmetatable(lua_State* L, int idx);
    void* hksi_lua_touserdata(lua_State* L, int idx);
    void luaL_getmetatable(lua_State* L, const char* tname);
    int luaL_typerror(lua_State* L, int narg, const char* tname);
    int hks_obj_rawequal(lua_State* L, const HksObject* t1, const HksObject* t2);

    inline const HksObject* hks_stackslot(lua_State* L, int idx, int& invalid)
    {
        const HksObject* o = L->m_top + idx;
        if (o >= L->m_base)
        {
            invalid = 0;
            return o;
        }
        invalid = 1;
        return 0;
    }

    inline int hksi_lua_rawequal(lua_State* L, int idx1, int idx2)
    {
        int bad1, bad2;
        const HksObject* o1 = hks_stackslot(L, idx1, bad1);
        const HksObject* o2 = hks_stackslot(L, idx2, bad2);
        int result = 0;
        if (!bad1 && !bad2)
            result = hks_obj_rawequal(L, o1, o2);
        return result;
    }

    inline void hksi_lua_pop(lua_State* L, int n)
    {
        L->m_top -= n;
    }

    // src: PC_PDB_2019 0x141a0f8d0
    void* luaL_checkudata(lua_State* L, int ud, const char* tname)
    {
        if (hksi_lua_isuserdata(L, ud))
        {
            if (hksi_lua_getmetatable(L, ud))   // does it have a metatable?
            {
                luaL_getmetatable(L, tname);   // get correct metatable
                HksObject* top = L->m_top;
                int equal = hksi_lua_rawequal(L, -1, -2);
                L->m_top = top - 2;   // remove both metatables
                if (equal)   // does it have the correct mt?
                    return hksi_lua_touserdata(L, ud);
            }
        }
        luaL_typerror(L, ud, tname);   // else error
        return 0;   // to avoid warnings
    }
}
}   // namespace f4m_141a0f8d0

// @f4 0x141a0f9b0
namespace f4m_141a0f9b0 {
// addr: 0x141a0f9b0
// src: reasoned

void FUN_141a36a70(void* self, const char* fmt, const char* extra, char* buf);
void FUN_141a03320(void* self);

void FUN_141a0f9b0(void* self, const char* fmt, ...)
{
    FUN_141a36a70(self, fmt, 0, (char*)((char**)&fmt + 1));
    FUN_141a03320(self);
}
}   // namespace f4m_141a0f9b0

// @f4 0x141a0f9f0
namespace f4m_141a0f9f0 {
namespace hkbInternal
{
    struct lua_State;
    enum HksError { HKS_ERRRUN = -100 };

    namespace hks
    {
        void hksi_prepareLError(lua_State* s, const char* fmt, const char* file, char* args);
    }

    int hksi_hks_error(lua_State* s, HksError error);

    // src: PC_PDB_2019 0x141a0f9f0
    int hksi_luaL_error(lua_State* s, const char* fmt, ...)
    {
        va_list args;
        va_start(args, fmt);
        hks::hksi_prepareLError(s, fmt, 0, args);
        return hksi_hks_error(s, HKS_ERRRUN);
    }
}
}   // namespace f4m_141a0f9f0

// @f4 0x141a0fa30
namespace f4m_141a0fa30 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_getmetafield(lua_State* s, int obj, const char* e);

    // src: PC_PDB_2019 0x141a0fa30
    int luaL_getmetafield(lua_State* s, int obj, const char* e)
    {
        return hksi_luaL_getmetafield(s, obj, e);
    }
}
}   // namespace f4m_141a0fa30

// @f4 0x141a0fa40
namespace f4m_141a0fa40 {
// src: PC_PDB_2019 0x141a0fa40
namespace hkbInternal {

struct HksObject {
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct lua_State {
    char unknown00[0x48];
    HksObject* m_top;   // 0x48
    HksObject* m_base;  // 0x50
};

int hksi_lua_getmetatable(lua_State* s, int obj);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* result);

int hksi_luaL_getmetafield(lua_State* s, int obj, const char* e)
{
    if (!hksi_lua_getmetatable(s, obj))
        return 0;
    if (e == 0) {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    } else {
        hksi_lua_pushlstring(s, e, strlen(e));
    }
    hks_obj_rawget(s, s->m_top - 2, s->m_top - 1, s->m_top - 1);
    const HksObject* field = s->m_top - 1;
    if (field >= s->m_base && (field->t & 0xf) == 0) {
        s->m_top -= 2;
        return 0;
    }
    HksObject* top = s->m_top;
    for (int i = -2; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_top = top - 1;
    return 1;
}

}
}   // namespace f4m_141a0fa40

// @f4 0x141a0fb10
namespace f4m_141a0fb10 {
namespace hkbInternal {

struct HksObject
{
    uint32_t t;
    uint32_t pad;
    void* value;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloced;
    HksObject* bottom;
};

namespace hks {

struct HksGlobal
{
    char pad[0x1c8];
    HksObject m_registry;       // 0x1c8
};

}

struct lua_State
{
    char header[0x10];
    hks::HksGlobal* m_global;   // 0x10
    char callStack[0x30];
    ApiStack m_apistack;        // 0x48
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
HksObject hks_obj_getfield(lua_State* s, HksObject obj, HksObject key);

// src: PC_PDB_2019 0x141a0fb10
void luaL_getmetatable(lua_State* s, const char* tname)
{
    HksObject registry = s->m_global->m_registry;
    if (!tname)
    {
        HksObject* top = s->m_apistack.top;
        top->t = 0;
        s->m_apistack.top = top + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, tname, strlen(tname));
    }
    HksObject* top = s->m_apistack.top;
    HksObject result = hks_obj_getfield(s, registry, top[-1]);
    top = s->m_apistack.top;
    top[-1] = result;
    s->m_apistack.top = top;
}

}
}   // namespace f4m_141a0fb10

// @f4 0x141a0fbb0
namespace f4m_141a0fbb0 {
namespace hkbInternal {

struct HksObject {
	uint32_t t;
	uint64_t v;
};

struct ApiStack {
	HksObject* top;
	HksObject* base;
};

struct lua_State {
	uint8_t pad_00[0x48];
	ApiStack m_apistack;
};

void hksi_lua_pushvalue(lua_State* s, int idx);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_rawget(lua_State* s, const HksObject* table, const HksObject* key, HksObject* dest);
void lua_createtable(lua_State* s, int narr, int nrec);
void hks_obj_settable(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* val);

// src: PDB 1.10.155
const char* luaL_findtable(lua_State* s, int idx, const char* fname, int szhint)
{
	hksi_lua_pushvalue(s, idx);
	const char* e;
	do
	{
		e = strchr(fname, '.');
		if (e == 0)
		{
			e = fname + strlen(fname);
		}
		hksi_lua_pushlstring(s, fname, e - fname);
		hks_obj_rawget(s, s->m_apistack.top - 2, s->m_apistack.top - 1, s->m_apistack.top - 1);
		if (s->m_apistack.top - 1 >= s->m_apistack.base && ((s->m_apistack.top - 1)->t & 0xf) == 0)
		{
			s->m_apistack.top -= 1;
			lua_createtable(s, 0, *e == '.' ? 1 : szhint);
			hksi_lua_pushlstring(s, fname, e - fname);
			HksObject* t0 = s->m_apistack.top;
			*t0++ = t0[-2];
			s->m_apistack.top = t0;
			hks_obj_settable(s, t0 - 4, t0 - 2, t0 - 1);
			s->m_apistack.top -= 2;
		}
		else if (s->m_apistack.top - 1 < s->m_apistack.base || (((s->m_apistack.top - 1)->t & 0xf) != 5 && ((s->m_apistack.top - 1)->t & 0xf) != 0xc))
		{
			s->m_apistack.top -= 2;
			return fname;
		}
		HksObject* __restrict tp = s->m_apistack.top;
		fname = e + 1;
		tp[-2] = tp[-1];
		tp[-1] = tp[0];
		s->m_apistack.top -= 1;
	}
	while (*e == '.');
	return 0;
}

}
}   // namespace f4m_141a0fbb0

// @f4 0x141a0fd30
namespace f4m_141a0fd30 {
extern char* (*DAT_142c17b20)(const char* text, const char* needle);

struct StringStore_141a0fd30
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
    uint64_t unk28; 
    uint64_t unk30; 
    uint64_t unk38; 
    uint64_t unk40; 
    uint64_t unk48; 
    uint64_t unk50; 
};

struct StringBuilder_141a0fd30
{
    char data[0x200]; 
    uint64_t unk200;  
    uint64_t unk208;  
    uint64_t unk210;  
    uint64_t unk218;  
};

void FUN_141a0f540(StringStore_141a0fd30* store, StringBuilder_141a0fd30* builder);
void FUN_141a0f1c0(StringBuilder_141a0fd30* builder, const char* text, size_t length);
void FUN_141a0f270(StringBuilder_141a0fd30* builder, const char* text);
void FUN_141a10190(StringBuilder_141a0fd30* builder);
void* FUN_141a0ad40(StringStore_141a0fd30* store, uint64_t size, uint32_t flags);

void* FUN_141a0fd30(StringStore_141a0fd30* store, const char* text, const char* needle, const char* replacement)
{
    size_t needleLength = strlen(needle);
    const char* found = DAT_142c17b20(text, needle);

    StringBuilder_141a0fd30 builder;
    FUN_141a0f540(store, &builder);

    const char* current = text;
    while (found != 0 && needleLength != 0)
    {
        FUN_141a0f1c0(&builder, current, found - current);
        FUN_141a0f270(&builder, replacement);
        current = found + needleLength;
        found = DAT_142c17b20(current, needle);
    }
    FUN_141a0f270(&builder, current);
    FUN_141a10190(&builder);

    uint64_t size = store->unk48 - 0x10;
    if (size < store->unk50)
        return 0;
    return FUN_141a0ad40(store, size, 0);
}
}   // namespace f4m_141a0fd30

// @f4 0x141a0fe30
namespace f4m_141a0fe30 {
namespace hkbInternal
{
    struct lua_State;
    int hksi_luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name);

    // src: PC_PDB_2019 0x141a0fe30
    int luaL_loadbuffer(lua_State* s, const char* buff, size_t sz, const char* name)
    {
        return hksi_luaL_loadbuffer(s, buff, sz, name);
    }
}
}   // namespace f4m_141a0fe30

// @f4 0x141a0fe40
namespace f4m_141a0fe40 {
extern void FUN_141a107a0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a0fe40(int64_t argument1,uint64_t argument2,uint64_t argument3,uint64_t argument4)
{
  FUN_141a107a0((uint64_t)(argument1), (uint64_t)(*(int64_t *)(argument1 + 0x10) + 0x558), (uint64_t)(argument2), (uint64_t)(argument3), (uint64_t)(argument4));
  return;
}
}   // namespace f4m_141a0fe40

// @f4 0x141a0fe70
namespace f4m_141a0fe70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void FUN_141a108f0(Object*, void*, void*);

void FUN_141a0fe70(Object* apArg1, void* apArg2)
{
    FUN_141a108f0(apArg1, &apArg1->m10->m558, apArg2);
}
}   // namespace f4m_141a0fe70

// @f4 0x141a0fe90
namespace f4m_141a0fe90 {
void FUN_141a0fea0();

void FUN_141a0fe90(void)
{
    FUN_141a0fea0();
    return;
}
}   // namespace f4m_141a0fe90

// @f4 0x141a0fea0
namespace f4m_141a0fea0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x558];
    unsigned char m558; // +0x558
};

void FUN_141a108c0(Object*, void*, void*);

void FUN_141a0fea0(Object* apArg1, void* apArg2)
{
    FUN_141a108c0(apArg1, &apArg1->m10->m558, apArg2);
}
}   // namespace f4m_141a0fea0

// @f4 0x141a0fec0
namespace f4m_141a0fec0 {
namespace hkbInternal
{
struct lua_State;


struct HksObject
{
    unsigned int typeTag;   
    union
    {
        void* ptr;
        float number;
        bool boolean;
    } v;              
};

namespace hks
{

struct ApiStack
{
    HksObject* top;         
    HksObject* base;        
    HksObject* alloc_top;   
    HksObject* bottom;      
};


struct HksGlobal
{
    char unk000[0x1c8];
    HksObject m_registry;   
};
}


struct lua_State
{
    char unk00[0x10];            
    hks::HksGlobal* m_global;    
    char unk18[0x30];            
    hks::ApiStack m_apistack;    
    char unk68[0xe8 - 0x68];
};

void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);
void hksi_lua_setfield(lua_State* s, int index, const char* k);
HksObject hks_obj_getfield(lua_State* s, HksObject t, HksObject k);
void lua_createtable(lua_State* s, int narr, int nrec);

int luaL_newmetatable(lua_State* s, const char* tname);
}


int hkbInternal::luaL_newmetatable(lua_State* s, const char* tname)
{
    
    HksObject registry = s->m_global->m_registry;
    if (!tname)
    {
        hks::ApiStack& a = s->m_apistack;
        HksObject* slot = a.top;
        slot->typeTag = 0;
        a.top = slot + 1;
    }
    else
        hksi_lua_pushlstring(s, tname, strlen(tname));
    HksObject result = hks_obj_getfield(s, registry, s->m_apistack.top[-1]);
    HksObject* top = s->m_apistack.top;
    s->m_apistack.top = top - 1;
    top--;
    *top++ = result;
    s->m_apistack.top = top;

    
    HksObject* value = s->m_apistack.top - 1;
    if (value < s->m_apistack.base || (value->typeTag & 0xf) != 0)
        return 0;
    s->m_apistack.top = value;

    lua_createtable(s, 0, 0);
    HksObject* newTop = s->m_apistack.top;
    newTop[0] = newTop[-1];
    s->m_apistack.top = newTop + 1;
    hksi_lua_setfield(s, -10000, tname);
    return 1;
}
}   // namespace f4m_141a0fec0

// @f4 0x141a0ffd0
namespace f4m_141a0ffd0 {
// src: PC_PDB_2019 0x141a0ffd0
// hkbInternal::luaL_newstate

namespace hkbInternal {

class lua_State;

class HksStateSettings
{
public:
    unsigned char m_state[0x88];
};

extern "C" void FUN_141a02df0(HksStateSettings* self);
extern "C" lua_State* FUN_141a034c0(const HksStateSettings& settings);

lua_State* luaL_newstate();

lua_State* luaL_newstate()
{
    HksStateSettings settings;
    FUN_141a02df0(&settings);
    return FUN_141a034c0(settings);
}

} // namespace hkbInternal
}   // namespace f4m_141a0ffd0
