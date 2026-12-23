// src/f4staging/f4blk_141a30000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stdio.h>

// @f4 0x141a3b040
namespace f4m_141a3b040 {
extern uint64_t FUN_141a0f8d0(uint64_t, uint64_t, uint64_t);
extern void FUN_141a3af50(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a3b040(int64_t argument1)
{
  uint64_t *value1;

  value1 = (uint64_t *)FUN_141a0f8d0((uint64_t)(argument1), (uint64_t)(1), (uint64_t)("FILE*"));
  FUN_141a3af50((uint64_t)(argument1), (uint64_t)(*value1), (uint64_t)(2), (uint64_t)((*(int64_t *)(argument1 + 0x48) - *(int64_t *)(argument1 + 0x50)) >> 4));
  return;
}
}   // namespace f4m_141a3b040

// @f4 0x141a3b090
namespace f4m_141a3b090 {
struct Container_141a3b090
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
    int64_t end;      
    int64_t begin;    
};

void* FUN_141a3aeb0(Container_141a3b090* self, int mode);
void FUN_141a3af50(Container_141a3b090* self, void* item, int index, int count);

void FUN_141a3b090(Container_141a3b090* self)
{
    void* item = FUN_141a3aeb0(self, 2);
    int count = (int)((self->end - self->begin) >> 4) - 1;
    FUN_141a3af50(self, item, 1, count);
}
}   // namespace f4m_141a3b090

// @f4 0x141a3b0d0
namespace f4m_141a3b0d0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

Object* FUN_141a0f8d0(void*, int, const char*);
void FUN_141a16cd0(void*);

int FUN_141a3b0d0(void* apArg1)
{
    FUN_141a16cd0((FUN_141a0f8d0(apArg1, 1, "FILE*"))->m0);
    return 0;
}
}   // namespace f4m_141a3b0d0

// @f4 0x141a3b100
namespace f4m_141a3b100 {
extern void FUN_141a16cd0(uint64_t);
extern uint64_t FUN_141a3aeb0(uint64_t, uint64_t);

uint64_t FUN_141a3b100(uint64_t argument1)
{
  uint64_t value1;

  value1 = FUN_141a3aeb0((uint64_t)(argument1), (uint64_t)(2));
  FUN_141a16cd0((uint64_t)(value1));
  return 0;
}
}   // namespace f4m_141a3b100

// @f4 0x141a3b130
namespace f4m_141a3b130 {
namespace hkbInternal {

struct HksObject {
    int t;
    int pad;
    int v;
    int pad2;
};

struct lua_State {
    char pad[0x48];
    HksObject* top;
};

struct HksFile;

struct HksFileSlot {
    HksFile* file;
    int kind;
};

void* luaL_checkudata(lua_State* s, int ud, const char* tname);
int luaL_error(lua_State* s, const char* fmt, ...);
int hksf_feof(HksFile* f);
int hksf_fclose(HksFile* f, bool b);
void hksi_lua_pushlstring(lua_State* s, const char* str, unsigned __int64 len);

namespace hks {

extern "C" void FUN_141a3ad10(lua_State* s, int err);

// src: PC_PDB_2019 0x141a3b130
int io_close_file(lua_State* s) {
    HksFileSlot* slot = static_cast<HksFileSlot*>(luaL_checkudata(s, 1, "FILE*"));
    int res = 0;
    HksFile* f = slot->file;
    if (!f) {
        return luaL_error(s, "try to close a closed file");
    }
    switch (slot->kind) {
    case 0:
        res = hksf_fclose(f, true);
        break;
    case 1:
        res = hksf_feof(f);
        break;
    case 2: {
        HksObject* top = s->top;
        top->t = 0;
        s->top = top + 1;
        hksi_lua_pushlstring(s, "Cannot close std file.", 22);
        return 2;
    }
    case 3:
        res = hksf_fclose(f, true);
        break;
    }
    slot->file = 0;
    if (res == -1) {
        HksObject* top = s->top;
        top->t = 0;
        s->top = top + 1;
        FUN_141a3ad10(s, 0);
        return 3;
    }
    HksObject* top = s->top;
    top->v = 1;
    top->t = 1;
    s->top = top + 1;
    return 1;
}

}
}
}   // namespace f4m_141a3b130

// @f4 0x141a3b240
namespace f4m_141a3b240 {
struct HksObject
{
	uint64_t type;   // 00
	uint64_t value;  // 08
};

// src: reasoned - Havok script VM state: makes sure the value stack has room, then continues with the next step.
struct HksState
{
	void FUN_141a3aeb0(int32_t a_slots);
	void FUN_141a3b130();
	void FUN_141a3b240();

	uint8_t unk00[0x48];
	HksObject* top;   // 48
	HksObject* base;  // 50
};

void HksState::FUN_141a3b240()
{
	const int32_t count = static_cast<int32_t>(top - base);
	if (count == 0)
		FUN_141a3aeb0(count + 2);
	FUN_141a3b130();
}
}   // namespace f4m_141a3b240

// @f4 0x141a3b280
namespace f4m_141a3b280 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
};

Object* FUN_141a0f8d0(void*, int, const char*);
void FUN_141a16ea0(void*, int);
void FUN_141a3b130(void*);

int FUN_141a3b280(void* apArg1)
{
    Object* result = FUN_141a0f8d0(apArg1, 1, "FILE*");
    if (result->m0 != 0)
    {
        if (result->m8 == 2)
        {
            FUN_141a16ea0(result->m0, 0);
            return 0;
        }
        FUN_141a3b130(apArg1);
    }
    return 0;
}
}   // namespace f4m_141a3b280

// @f4 0x141a3b2d0
namespace f4m_141a3b2d0 {
namespace hkbInternal
{
union HksValue
{
    void* ptr;
    int b;
    float n;
};

struct HksObject
{
    unsigned t;
    HksValue v;
};

namespace hks
{
struct GenericChunkHeader
{
    uintptr_t flags;
};

struct ChunkHeader : GenericChunkHeader
{
    ChunkHeader* next;
};

struct HksGlobal;

// Call stack: 0x30 bytes, not used here.
struct CallStack
{
    uint64_t uiUnknown00;   // meaning unknown
    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
    uint64_t uiUnknown20;   // meaning unknown
    uint64_t uiUnknown28;   // meaning unknown
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
};

struct HksFile;
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

enum { TNIL = 0 };
enum { LUAL_BUFFERSIZE = 512 };

// Size from the caller's frame; field names guessed (only the first one is used, by luaL_addsize).
struct luaL_Buffer
{
    char* p;
    uint64_t uiUnknown08;   // meaning unknown
    lua_State* L;           // guessed
    char buffer[LUAL_BUFFERSIZE];   // the line buffer handed to the reader
    uint64_t uiUnknown218;  // meaning unknown
};

void luaL_buffinit(lua_State* s, luaL_Buffer* b);                  // src: PC_PDB_2019 0x141a0f540
char* FUN_141a10150(luaL_Buffer* b);   // luaL_prepbuffer; the stock map gives this address the name luaL_pushresult
void luaL_addsize(luaL_Buffer* b, size_t n);                       // src: PC_PDB_2019 0x141a0f260
void FUN_141a10190(luaL_Buffer* b);   // luaL_pushresult (unnamed in the map)
size_t hks_obj_objlen(lua_State* s, const HksObject* o);           // src: PC_PDB_2019 0x141a0ba90

// src: PC_PDB_2019 0x141a56580 (body equal to the game out-of-line copy)
inline void lua_settop(lua_State* s, int idx)
{
    if (idx >= 0)
    {
        HksObject* newTop = s->m_apistack.base + idx;
        for (HksObject* o = s->m_apistack.top; o < newTop; o += 1)
            o->t = TNIL;
        s->m_apistack.top = newTop;
    }
    else
    {
        s->m_apistack.top += idx + 1;
    }
}

namespace hks
{
char* FUN_141a16de0(char* buffer, int size, HksFile* f);   // reads one line from the file (fgets)

// src: PC_PDB_2019 0x141a3b2d0
int io_readline(lua_State* s, HksFile* f)
{
    luaL_Buffer b;
    luaL_buffinit(s, &b);
    char* p = FUN_141a10150(&b);
    while (FUN_141a16de0(p, LUAL_BUFFERSIZE, f) != 0)
    {
        size_t l = strlen(p);
        if (l >= 1 && p[l - 1] == '\n')
        {
            luaL_addsize(&b, l - 1);
            FUN_141a10190(&b);
            return 0;
        }
        luaL_addsize(&b, l);
        p = FUN_141a10150(&b);
    }
    FUN_141a10190(&b);
    const HksObject* top = s->m_apistack.top - 1;
    if (top >= s->m_apistack.base && hks_obj_objlen(s, top) != 0)
        return 0;
    lua_settop(s, -2);
    HksObject* slot = (&s->m_apistack.top)[0];
    slot->t = TNIL;
    (&s->m_apistack.top)[0] = 1 + slot;
    return 1;
}
}
}
}   // namespace f4m_141a3b2d0

// @f4 0x141a3b3f0
namespace f4m_141a3b3f0 {
// src: PC_PDB_2019 0x141a3b3f0
namespace hkbInternal {
struct lua_State;
struct HksFile;
struct luaL_Buffer { char* cursor; int level; lua_State* state; char buffer[512]; };
void luaL_buffinit(lua_State*, luaL_Buffer*);
char* FUN_141a10150(luaL_Buffer*);
size_t hksf_fread(void*, size_t, size_t, HksFile*);
void luaL_addsize(luaL_Buffer*,size_t);
void FUN_141a10190(luaL_Buffer*);
namespace hks {
void io_readnchar(lua_State* state,HksFile* file,size_t remaining) {
    size_t chunk = 512;
    size_t read;
    luaL_Buffer buffer;
    luaL_buffinit(state,&buffer);
    do {
        char* out = FUN_141a10150(&buffer);
        chunk = chunk < remaining ? chunk : remaining;
        read = hksf_fread(out,1,chunk,file);
        luaL_addsize(&buffer,read);
        remaining -= read;
    } while (remaining && read == chunk);
    FUN_141a10190(&buffer);
}
}
}
}   // namespace f4m_141a3b3f0

// @f4 0x141a3b490
namespace f4m_141a3b490 {
struct Object;
struct Object2;

struct Object
{
    char pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    float m8; // +0x8
    uint8_t padc[4u];
    unsigned char m10; // +0x10
};

void FUN_141a16d90(void*) throw();
int FUN_141a16df0(void*, void*) throw();
void FUN_141a3b490(Object* apArg1, void* apArg2)
{
    float tmp;
    FUN_141a16d90(apArg2);
    if (1 == FUN_141a16df0(apArg2, &tmp))
    {
        Object2* __restrict value = apArg1->m48;
        value->m8 = tmp;
        apArg1->m48->m0 = 3;
        apArg1->m48 = (Object2*)&value->m10;
        return;
    }
    Object2* __restrict value2 = apArg1->m48;
    apArg1->m48->m0 = 0;
    apArg1->m48 = (Object2*)&value2->m10;
    FUN_141a16d90(apArg2);
}
}   // namespace f4m_141a3b490

// @f4 0x141a3b510
namespace f4m_141a3b510 {
namespace hkbInternal {

struct HksFile;

struct HksObject {
    uint32_t t;
    uint32_t extra;
    uint64_t v;
};

struct ApiStack {
    HksObject* top;
    HksObject* base;
};

struct lua_State {
    uint64_t aHeader[9];
    ApiStack m_apistack;
};

void* luaL_checkudata(lua_State* s, int ud, const char* tname);
int luaL_error(lua_State* s, const char* fmt, ...);
const char* luaL_optlstring(lua_State* s, int numArg, const char* def, size_t* l);
int hksi_lua_isnumber(lua_State* s, int idx);
int hksi_lua_tointeger(lua_State* s, int idx);
int hksf_ftell(HksFile* f);
int hksf_ungetc(int c, HksFile* f);
int hksf_fgetc(HksFile* f);
size_t hks_obj_objlen(lua_State* s, const HksObject* obj);

int FUN_141a16e10(HksFile* f);

static inline int hksi_lua_gettop(lua_State* s) {
    return static_cast<int>(s->m_apistack.top - s->m_apistack.base);
}

static inline void hksi_lua_remove(lua_State* s, int index) {
    HksObject* top = s->m_apistack.top;
    int i = index - 1 - static_cast<int>(top - s->m_apistack.base);
    for (; i < 0; ++i) {
        top[i] = top[i + 1];
    }
    s->m_apistack.top = top - 1;
}

static inline void hksi_lua_pop(lua_State* s, int n) {
    HksObject*& top = s->m_apistack.top;
    top -= n;
}

static inline void hksi_lua_pushnil(lua_State* s) {
    HksObject* top = s->m_apistack.top;
    top->t = 0;
    s->m_apistack.top = top + 1;
}

namespace hks {

void io_readnchar(lua_State* s, HksFile* f, size_t n);
void FUN_141a3b2d0(lua_State* s, HksFile* f);
void FUN_141a3b490(lua_State* s, HksFile* f);

// src: PC_PDB_2019 0x141a3b510
int io_read_file(lua_State* s) {
    HksFile* f = *static_cast<HksFile**>(luaL_checkudata(s, 1, "FILE*"));
    if (!f) {
        return luaL_error(s, "can't read a closed file");
    }

    hksi_lua_remove(s, 1);

    int nargs = hksi_lua_gettop(s);
    if (nargs > 0) {
        for (int i = 1; i <= nargs; ++i) {
            if (hksi_lua_isnumber(s, i)) {
                size_t n = static_cast<size_t>(static_cast<intptr_t>(hksi_lua_tointeger(s, i)));
                hksf_ungetc(hksf_ftell(f), f);
                io_readnchar(s, f, n);
                if (hksf_fgetc(f) != 0) {
                    const HksObject* topObj = s->m_apistack.top - 1;
                    if (topObj < s->m_apistack.base || hks_obj_objlen(s, topObj) == 0) {
                        hksi_lua_pop(s, 1);
                        hksi_lua_pushnil(s);
                    }
                }
            } else {
                const char* p = luaL_optlstring(s, i, "*l", 0);
                if (p[0] != '*') {
                    return luaL_error(s, "wrong argument (\"*l\", \"*a\", \"*n\", number");
                }
                if (p[1] == 'l') {
                    FUN_141a3b2d0(s, f);
                } else if (p[1] == 'a') {
                    io_readnchar(s, f, static_cast<size_t>(-1));
                    if (FUN_141a16e10(f) != 0) {
                        hksi_lua_pop(s, 1);
                        hksi_lua_pushnil(s);
                    }
                } else if (p[1] == 'n') {
                    FUN_141a3b490(s, f);
                }
            }
        }
        for (int i = 1; i <= nargs; ++i) {
            hksi_lua_remove(s, 1);
        }
    } else {
        FUN_141a3b2d0(s, f);
    }

    return hksi_lua_gettop(s);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3b510

// @f4 0x141a3b760
namespace f4m_141a3b760 {
struct lua_State;

extern "C" int FUN_141a0f9b0(lua_State* s, const char* message, ...);
extern "C" void* FUN_141a3aeb0(lua_State* s, int index);
extern "C" int FUN_141a3b510(lua_State* s);

extern const char DAT_142dfb860[];

namespace hkbInternal
{
namespace hks
{

struct LuaStackValue
{
    uint32_t type;
    uint8_t pad04[4];
    uint64_t value;
};

struct IoState
{
    uint8_t pad00[0x48];
    LuaStackValue* top;
    LuaStackValue* bottom;
};

// src: PC_PDB_2019 0x141a3b760
int io_read(lua_State* s)
{
    IoState* state = (IoState*)s;
    LuaStackValue* top = state->top;
    LuaStackValue* bottom = state->bottom;
    int count = (int)((top - bottom));
    if (count > 0 && bottom < top)
    {
        int type = (int)(bottom->type & 0xf);
        if (type == 7 || type == 2)
            return FUN_141a0f9b0(s, DAT_142dfb860);
    }

    FUN_141a3aeb0(s, 1);

    LuaStackValue* currentTop = state->top;
    uint64_t* dst = (uint64_t*)currentTop - 2;
    uint64_t saved0 = dst[0];
    uint64_t saved1 = dst[1];
    int64_t remaining = (int64_t)(int)((currentTop - state->bottom));
    if (remaining > 1)
    {
        uint64_t i = (uint64_t)remaining - 1;
        do
        {
            dst[0] = dst[-2];
            dst[1] = dst[-1];
            dst -= 2;
            --i;
        } while (i != 0);
    }

    ((uint64_t*)currentTop)[-(remaining * 2)] = saved0;
    ((uint64_t*)currentTop)[-(remaining * 2) + 1] = saved1;
    state->top = currentTop;
    return FUN_141a3b510(s);
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a3b760

// @f4 0x141a3b840
namespace f4m_141a3b840 {
// src: PC_PDB_2019 0x141a3b840

namespace hkbInternal {

struct lua_State;

struct HksObject {
    int type;
    int reserved0;
    union {
        float number;
        void* pointer;
    } value;
};

struct HksFile;

struct FileUserData {
    char reserved[0x20];
    HksFile* file;
};

namespace hks {

class ChunkHeader {
public:
    char reserved[0x30];
    HksObject handle;
    HksObject control;
};

}  // namespace hks

struct lua_State {
    char reserved[0x48];
    HksObject* top;
    hks::ChunkHeader** argumentTop;
};

float hks_obj_tonumber(lua_State* L, const HksObject* o);
void hks_obj_gc_write_barrier(lua_State* L, hks::ChunkHeader* chunk, const HksObject* o);
int luaL_error(lua_State* L, const char* fmt, ...);
int hksf_fclose(HksFile* file, bool closeFile);

namespace hks {

int FUN_141a3b2d0(lua_State* L, HksFile* file);

inline void lua_pushnumber(lua_State* L, float v)
{
    HksObject* top = L->top;
    top->value.number = v;
    top->type = 3;
    L->top = top + 1;
}

// src: PC_PDB_2019 0x141a3b840
int io_lines_iterator(lua_State* s)
{
    hks::ChunkHeader* chunk = s->argumentTop[-1];
    HksFile** fileSlot;
    const int kind = chunk->handle.type & 0xF;
    if (kind == 7) {
        fileSlot = &((FileUserData*)chunk->handle.value.pointer)->file;
    } else if (kind == 2) {
        fileSlot = (HksFile**)chunk->handle.value.pointer;
    } else {
        fileSlot = 0;
    }
    float index = hks_obj_tonumber(s, &chunk->control);
    HksFile* f = *fileSlot;
    int n = (int)index;
    if (n == -1) {
        return luaL_error(s, "already at the end of the iterator");
    }
    if (!f) {
        return luaL_error(s, "file already closed");
    }
    if (!FUN_141a3b2d0(s, f)) {
        return 1;
    }
    if (n != 0) {
        hksf_fclose(f, true);
        *fileSlot = 0;
    }
    lua_pushnumber(s, -1.0f);
    HksObject* result = s->top - 1;
    s->argumentTop[-1]->control = *result;
    hks_obj_gc_write_barrier(s, s->argumentTop[-1], result);
    s->top = result;
    return 1;
}

}  // namespace hks
}  // namespace hkbInternal
}   // namespace f4m_141a3b840

// @f4 0x141a3b950
namespace f4m_141a3b950 {
struct TValue
{
    int32_t tt;
    int32_t pad;
    union
    {
        double d;
        float f;
    } value;
};

struct lua_State
{
    uint8_t pad0[0x48];
    TValue* top;
    TValue* base;
};

void FUN_141a035c0(lua_State*, int (*)(lua_State*), int, const char*, int, int);
int FUN_141a3b840(lua_State*);

int FUN_141a3b950(lua_State* L)
{
    TValue* base = L->base;
    TValue* top = L->top;
    *top = *base;
    L->top = top + 1;
    TValue* end = L->base + 1;
    TValue* o = top + 1;
    while (o < end)
    {
        o->tt = 0;
        o = o + 1;
    }
    end->value.f = 0.0f;
    end->tt = 3;
    L->top = end + 1;
    FUN_141a035c0(L, FUN_141a3b840, 2, "io_lines_iterator", 1, 0);
    return 1;
}
}   // namespace f4m_141a3b950

// @f4 0x141a3b9e0
namespace f4m_141a3b9e0 {
namespace hkbInternal {

struct HksFile;

struct HksObject {
    uint32_t t;
    uint32_t pad;
    union {
        float number;
        uint32_t u32;
        void* ptr;
    } v;
};

struct lua_State {
    uint8_t pad0[0x48];
    HksObject* top;
    HksObject* base;
};

typedef void* (*lua_Alloc)(void*, void*, size_t, size_t);

const char* luaL_checklstring(lua_State* s, int numArg, size_t* l);
HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc alloc, void* ud);
const char* hks_obj_tolstring(lua_State* s, HksObject* obj, size_t* l);
void hks_pushcclosure(lua_State* s, int (*fn)(lua_State*), int n, const char* name, int unk1, int unk2);

namespace hks {
void createFileHandle(lua_State* s, void* file, int unk);
int io_lines_iterator(lua_State* s);
int io_lines(lua_State* s);
}

}

extern "C" {
extern const char DAT_142c4bf28[];
extern const char DAT_142dfb8d0[];
hkbInternal::lua_Alloc FUN_141a03340(hkbInternal::lua_State* s, void** ud);
int FUN_141a0f9b0(hkbInternal::lua_State* s, const char* fmt);
void FUN_141a3ad10(hkbInternal::lua_State* s, const char* filename);
void FUN_141a3aeb0(hkbInternal::lua_State* s, int idx);
}

// src: PC_PDB_2019 0x141a3b9e0
int hkbInternal::hks::io_lines(lua_State* s) {
    if ((int)(s->top - s->base) > 0) {
        const char* filename;
        HksFile* f;
        {
            void* allocatorUD;
            lua_Alloc alloc = FUN_141a03340(s, &allocatorUD);
            filename = luaL_checklstring(s, 1, 0);
            f = hksf_fopen(filename, DAT_142c4bf28, alloc, allocatorUD);
        }
        if (!f) {
            FUN_141a3ad10(s, filename);
            HksObject* obj = s->top - 2;
            const char* msg = (obj < s->base) ? 0 : hks_obj_tolstring(s, obj, 0);
            return FUN_141a0f9b0(s, msg);
        }
        HksObject* p = s->top;
        HksObject* base = s->base;
        while (p < base) {
            p->t = 0;
            ++p;
        }
        s->top = base;
        createFileHandle(s, f, 0);
        HksObject* top = s->top;
        top->v.number = 1.0f;
        top->t = 3;
        s->top = top + 1;
    } else {
        FUN_141a3aeb0(s, 1);
        HksObject* top = s->top;
        top->v.u32 = 0;
        top->t = 3;
        s->top = top + 1;
    }
    hks_pushcclosure(s, io_lines_iterator, 2, DAT_142dfb8d0, 1, 0);
    return 1;
}
}   // namespace f4m_141a3b9e0

// @f4 0x141a3bb50
namespace f4m_141a3bb50 {
namespace hkbInternal
{
struct lua_State;
struct HksFile;

union HksValue
{
    void* ptr;
};

struct HksObject
{
    int t;
    HksValue v;
};

namespace hks
{

class GenericChunkHeader
{
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
    ChunkHeader* m_next;
};

struct HksGlobal;

class CallStack
{
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const void* m_current_lua_pc;
    const void* m_hook_return_addr;
    int m_hook_level;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};

void* getDefaultFile(lua_State* s, int index);
}

struct lua_State : public hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

static_assert(sizeof(HksObject) == 16, "HksObject size");
static_assert(offsetof(lua_State, m_apistack) == 0x48, "API stack");
static_assert(offsetof(hks::ApiStack, base) == 8, "API stack base");

typedef void* (*lua_Alloc)(void* ud, void* ptr, size_t osize, size_t nsize);

lua_Alloc lua_getallocf(lua_State* s, void** allocatorUD);
const char* hks_obj_tolstring(lua_State* L, HksObject* obj, size_t* len);
HksFile* hksf_fopen(const char* filename, const char* mode, lua_Alloc alloc, void* ud);
void* luaL_checkudata(lua_State* L, int narg, const char* tname);
int luaL_error(lua_State* L, const char* fmt, ...);

// src: PC_PDB_2019 hks::pushstrerror
void FUN_141a3ad10(lua_State* L, const char* filename);

// src: PC_PDB_2019 hks::setDefaultFile
void FUN_141a3ae30(lua_State* L, HksFile* file, int index, bool isStandardFile);

namespace hks
{
// Only nonnegative stack sizes are needed here.
inline void lua_settop(lua_State* s, int count)
{
    HksObject* value = s->m_apistack.top;
    HksObject* newTop = s->m_apistack.base + count;
    for (; value < newTop; ++value)
        value->t = 0;
    s->m_apistack.top = newTop;
}

// src: PC_PDB_2019 0x141a3bb50
int io_input_or_output(lua_State* s, int index, const char* mode)
{
    ApiStack& stack = s->m_apistack;
    HksObject* base = stack.base;

    // Q14: Keep the count, type check and filename lookup as separate
    // read-only views of the stack bound, all before the allocator call.
    int argumentCount;
    {
        HksObject* const* __restrict limit = &s->m_apistack.top;
        argumentCount = static_cast<int>(*limit - base);
    }
    if (argumentCount == 0)
    {
        getDefaultFile(s, index);
        return 1;
    }

    enum { NUMBER = 3, STRING = 4 };
    HksObject* __restrict typeLimit;
    {
        const ApiStack* __restrict api = &stack;
        typeLimit = api->top;
    }
    if (base < typeLimit &&
        ((base->t & 15) == STRING || (base->t & 15) == NUMBER))
    {
        HksObject* filenameLimit;
        {
            HksObject* const* __restrict limit = &stack.top;
            filenameLimit = *limit;
        }
        void* allocatorUD;
        lua_Alloc allocator = lua_getallocf(s, &allocatorUD);
        const char* filename = base >= filenameLimit
            ? 0 : hks_obj_tolstring(s, base, 0);
        HksFile* file = hksf_fopen(filename, mode, allocator, allocatorUD);
        if (file == 0)
        {
            FUN_141a3ad10(s, filename);
            HksObject* errorObject = s->m_apistack.top - 2;
            const char* error = errorObject >= s->m_apistack.base
                ? hks_obj_tolstring(s, errorObject, 0) : 0;
            return luaL_error(s, error);
        }

        lua_settop(s, 0);
        FUN_141a3ae30(s, file, index, 0);
        return 1;
    }

    if (luaL_checkudata(s, 1, "FILE*"))
    {
        FUN_141a3ae30(s, 0, index, 0);
        lua_settop(s, 1);
        return 1;
    }

    lua_settop(s, 0);
    return luaL_error(s, "wrong # 1 argument (file handle or filename");
}
}
}

static_assert(offsetof(hkbInternal::HksObject, t) == 0, "tag");
static_assert(offsetof(hkbInternal::HksObject, v) == 8, "payload");
static_assert(offsetof(hkbInternal::hks::ApiStack, top) == 0, "stack top");
static_assert(sizeof(hkbInternal::hks::ApiStack) == 0x20, "stack bounds");
}   // namespace f4m_141a3bb50

// @f4 0x141a3bd00
namespace f4m_141a3bd00 {
void FUN_141a3bb50(void*, int, const char*);

void FUN_141a3bd00(void* apArg1)
{
    FUN_141a3bb50(apArg1, 1, "r");
}
}   // namespace f4m_141a3bd00

// @f4 0x141a3bd20
namespace f4m_141a3bd20 {
void FUN_141a3bb50(void*, int, const char*);

void FUN_141a3bd20(void* apArg1)
{
    FUN_141a3bb50(apArg1, 2, "w");
}
}   // namespace f4m_141a3bd20

// @f4 0x141a3bd40
namespace f4m_141a3bd40 {
namespace hkbInternal
{
// src: PDB 1.10.155 (object types and layout)
enum HksObjectType
{
    TNIL = 0,
    TLIGHTUSERDATA = 2,
    TUSERDATA = 7
};

namespace hks
{
struct HksGlobal;
struct HashTable;
struct Metatable;

class GenericChunkHeader
{
public:
    uint64_t m_flags;
};

class ChunkHeader : public GenericChunkHeader
{
public:
    ChunkHeader* m_next;
};

struct UserData : ChunkHeader
{
    HashTable* m_env;
    Metatable* m_meta;
    FILE* m_data; // src: reasoned from the file handle in userdata
};
}

union HksValue
{
    void* ptr;
    hks::UserData* userData;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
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
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    // src: reasoned from the observed stack offset, intervening members unresolved
    uint64_t unknownStateSlotA;
    uint64_t unknownStateSlotB;
    uint64_t unknownStateSlotC;
    uint64_t unknownStateSlotD;
    uint64_t unknownStateSlotE;
    uint64_t unknownStateSlotF;
    hks::ApiStack m_apistack;
};

// src: PC_PDB_2019 0x141a0f5e0
void luaL_checkany(lua_State* s, int index);
// src: PC_PDB_2019 0x141a0fb10
void luaL_getmetatable(lua_State* s, const char* name);
// src: PC_PDB_2019 0x141a0b410
int hks_obj_getmetatable(lua_State* s, const HksObject* object, HksObject* result);
// src: PC_PDB_2019 0x141a0b2a0
int hks_obj_rawequal(lua_State* s, const HksObject* left, const HksObject* right);
// src: PC_PDB_2019 0x141a52750
void hksi_lua_pushlstring(lua_State* s, const char* text, size_t length);

// src: PC_PDB_2019 0x141a511f0
inline void* hks_obj_touserdata(const HksObject* object)
{
    unsigned int type = object->t & 0xf;
    if (type == TUSERDATA)
        return &object->v.userData->m_data;
    if (type == TLIGHTUSERDATA)
        return object->v.ptr;
    return 0;
}

// src: PC_PDB_2019 0x141a53ff0
inline void* hksi_lua_touserdata(lua_State* s, int index)
{
    const HksObject* object = s->m_apistack.base + (index - 1);
    if (object >= s->m_apistack.top)
        return 0;
    return hks_obj_touserdata(object);
}

namespace hks
{
// src: PC_PDB_2019 0x141a3bd40
int io_type(lua_State* s)
{
    luaL_checkany(s, 1);
    FILE** file = static_cast<FILE**>(hksi_lua_touserdata(s, 1));

    luaL_getmetatable(s, "FILE*");
    if (file)
    {
        const HksObject* object = s->m_apistack.base;
        HksObject* top = s->m_apistack.top;
        if (object < top && hks_obj_getmetatable(s, object, top))
        {
            HksObject* base = s->m_apistack.base;
            s->m_apistack.top = ++top;

            const HksObject* objectMetatable = top - 1;
            int missingObjectMetatable;
            if (objectMetatable >= base)
                missingObjectMetatable = 0;
            else
            {
                missingObjectMetatable = 1;
                objectMetatable = 0;
            }

            const HksObject* fileMetatable = top - 2;
            int missingFileMetatable;
            if (fileMetatable >= base)
                missingFileMetatable = 0;
            else
            {
                missingFileMetatable = 1;
                fileMetatable = 0;
            }

            if (!missingObjectMetatable && !missingFileMetatable &&
                hks_obj_rawequal(s, objectMetatable, fileMetatable))
            {
                for (; top < base; ++top)
                    top->t = TNIL;
                s->m_apistack.top = base;

                if (*file == 0)
                    hksi_lua_pushlstring(s, "closed file", sizeof("closed file") - 1);
                else
                    hksi_lua_pushlstring(s, "file", sizeof("file") - 1);
                return 1;
            }
        }
    }

    HksObject* top = s->m_apistack.top;
    HksObject* base = s->m_apistack.base;
    for (; top < base; ++top)
        top->t = TNIL;
    base->t = TNIL;
    s->m_apistack.top = base + 1;
    return 1;
}
}
}
}   // namespace f4m_141a3bd40

// @f4 0x141a3beb0
namespace f4m_141a3beb0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48; // +0x48
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    unsigned char m10; // +0x10
};

void* FUN_141a03340(void*, void*);
void* FUN_141a16e60(void*, void*);
void FUN_141a3ad10(void*, int);
void FUN_141a3adc0(void*, void*, int);

int FUN_141a3beb0(Object* apArg1)
{
    void* tmp;
    void* result = FUN_141a03340(apArg1, &tmp);
    void* result2 = FUN_141a16e60(result, tmp);
    if (result2 == 0)
    {
        Object2* value3 = apArg1->m48;
        apArg1->m48->m0 = 0;
        apArg1->m48 = (Object2*)&value3->m10;
        FUN_141a3ad10(apArg1, 0);
        return 3;
    }
    FUN_141a3adc0(apArg1, result2, 3);
    return 1;
}
}   // namespace f4m_141a3beb0

// @f4 0x141a3bf20
namespace f4m_141a3bf20 {
struct Object2
{
    int m0;
    uint8_t pad4[0xc];
    unsigned char m10;
};

struct Object
{
    uint8_t pad0[0x48];
    Object2* m48;
};

void* FUN_141a03340(void*, void*);
void* FUN_141a0f680(void*, int, int);
void* FUN_141a10060(void*, int, const char*, int);
void* FUN_141a16c30(void*, void*, void*, void*);
void FUN_141a3ad10(void*, void*);
void FUN_141a3adc0(void*, void*, int);

int FUN_141a3bf20(Object* apArg1)
{
    void* tmp;
    void* result = FUN_141a0f680(apArg1, 1, 0);
    void* result2 = FUN_141a10060(apArg1, 2, "r", 0);
    void* result3 = FUN_141a03340(apArg1, &tmp);
    void* result4 = FUN_141a16c30(result, result2, result3, tmp);
    if (result4 == 0)
    {
        Object2* value5 = apArg1->m48;
        value5->m0 = 0;
        apArg1->m48 = (Object2*)&value5->m10;
        FUN_141a3ad10(apArg1, result);
        return 3;
    }
    FUN_141a3adc0(apArg1, result4, 0);
    return 1;
}
}   // namespace f4m_141a3bf20

// @f4 0x141a3bfe0
namespace f4m_141a3bfe0 {
namespace hkbInternal {
struct lua_State {
    char pad00[0x48];
    char* stackTop;
    char* stackEnd;
};
struct HksFile {};

void* luaL_checkudata(lua_State* L, int idx, const char* name);
typedef const char* const* ConstStringArray;
int FUN_141a0f740(lua_State* L, int idx, const char* def, ConstStringArray opts);
int luaL_optinteger(lua_State* L, int idx, int def);
int luaL_error(lua_State* L, const char* fmt, ...);
void hksf_clearerr(HksFile* f);
int hksf_fseek(HksFile* f, long offset, int whence);
}

void FUN_141a3ad10(hkbInternal::lua_State* L, bool value);
int FUN_141a16dc0(hkbInternal::HksFile* f);

extern const char DAT_14383b808[];
extern const char DAT_142df5cd0[];
extern const int DAT_142df4670[];

// src: PC_PDB_2019 0x141a3bfe0
int FUN_141a3bfe0(hkbInternal::lua_State* L)
{
    hkbInternal::HksFile** ud = (hkbInternal::HksFile**)hkbInternal::luaL_checkudata(L, 1, "FILE*");
    hkbInternal::HksFile* file = ud[0];
    int opt = FUN_141a0f740(L, 2, DAT_142df5cd0, (const char* const*)DAT_14383b808);
    int offset = hkbInternal::luaL_optinteger(L, 3, 0);

    if (!file) {
        return hkbInternal::luaL_error(L, "try to seek a closed file");
    }

    hkbInternal::hksf_clearerr(file);
    int whence = DAT_142df4670[opt];
    int result = hkbInternal::hksf_fseek(file, offset, whence);

    char* p = L->stackTop;
    char* end = L->stackEnd;
    if (p < end) {
        do {
            *(int*)p = 0;
            p += 0x10;
        } while (p < end);
    }
    L->stackTop = end;

    if (result) {
        *(int*)end = 0;
        L->stackTop = end + 0x10;
        FUN_141a3ad10(L, false);
        return 3;
    }

    int pos = FUN_141a16dc0(file);
    char* slot = L->stackTop;
    *(int*)slot = 3;
    slot += 0x10;
    *(float*)(slot - 8) = (float)pos;
    L->stackTop = slot;
    return 1;
}
}   // namespace f4m_141a3bfe0
