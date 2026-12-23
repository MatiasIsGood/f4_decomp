// src/f4staging/f4blk_141a30000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141a3a140
namespace f4m_141a3a140 {
namespace hkbInternal {

struct lua_State;
const char* hksi_lua_pushfstring(lua_State* L, const char* fmt, ...);

namespace hks {

struct HksValue { uint64_t a; uint64_t b; };

struct Proto
{
    char pad00[0x30];
    HksValue* constants;        // 0x30
};

}

}

void FUN_141a39f90(hkbInternal::lua_State* s, hkbInternal::hks::HksValue value, uint64_t* sc);

// src: PC_PDB_2019 0x141a3a140
void FUN_141a3a140(hkbInternal::lua_State* s, hkbInternal::hks::Proto* m, uint32_t val, uint64_t* sc)
{
    hkbInternal::hksi_lua_pushfstring(s, ", K(%d)#", val);
    ++*sc;
    FUN_141a39f90(s, m->constants[val], sc);
}
}   // namespace f4m_141a3a140

// @f4 0x141a3a1b0
namespace f4m_141a3a1b0 {
namespace hkbInternal {
struct lua_State;
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
const char* hksi_lua_pushfstring(lua_State* s, const char* fmt, ...);

namespace hks {
struct HkValue { uint64_t lo; uint64_t hi; };
struct HkStack { uint8_t pad[0x30]; HkValue* values; };
}
}

extern char DAT_142ca0300[];
extern char DAT_142dfb674[];
extern char DAT_142dfb67c[];

void FUN_141a39f90(hkbInternal::lua_State* s, hkbInternal::hks::HkValue value, size_t* sc);

namespace hkbInternal { namespace hks {

// src: PC_PDB_2019 0x141a3a1b0
void inspectPrintRK(lua_State* s, HkStack* m, uint32_t val, size_t* sc)
{
    hksi_lua_pushlstring(s, DAT_142ca0300, 2);
    ++*sc;

    if (val >= 0x100)
    {
        hksi_lua_pushfstring(s, DAT_142dfb674, (uint8_t)val);
        ++*sc;

        FUN_141a39f90(s, m->values[(uint8_t)val], sc);
    }
    else
    {
        hksi_lua_pushfstring(s, DAT_142dfb67c, val);
        ++*sc;
    }
}

}}
}   // namespace f4m_141a3a1b0

// @f4 0x141a3a940
namespace f4m_141a3a940 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10;
};

struct Object2
{
    uint8_t pad0[0x558];
    int m558;
    uint8_t pad55c[0xc];
    int m568;
    uint8_t pad56c[0x4];
    int m570;
};

extern unsigned char DAT_14383b700[];
extern unsigned char DAT_14383b7f0[];
extern unsigned char DAT_142dfb6f0[];
int FUN_141a0f740(void*, int, int, void*);
int FUN_141a0f9b0(void*, const char*, ...);

int FUN_141a3a940(Object* apArg1)
{
    int result = FUN_141a0f740(apArg1, 1, 0, DAT_14383b700);
    int result2 = FUN_141a0f740(apArg1, 2, 0, DAT_14383b7f0);
    if (((unsigned int)(result - 2)) > 2)
    {
        switch (result)
        {
        case 0:
            apArg1->m10->m558 = result2;
            break;
        case 1:
            apArg1->m10->m568 = result2;
            break;
        case 2:
            apArg1->m10->m570 = 1;
            break;
        case 3:
            apArg1->m10->m570 = 2;
            break;
        case 4:
            apArg1->m10->m570 = result - 4;
            break;
        default:
            return 0;
        }
        return 0;
    }
    return FUN_141a0f9b0(apArg1, (const char*)DAT_142dfb6f0);
}
}   // namespace f4m_141a3a940

// @f4 0x141a3aa40
namespace f4m_141a3aa40 {
// Havok Script (hks) gc library: setgcweights, reads a { name = weight } table into HksGcWeights.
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

    namespace hks
    {
        struct HksGcWeights
        {
            int32_t m_weights[12];   // 0x30 bytes

            void initialize();
        };
    }

    enum { LUA_TNIL = 0 };

    void hksL_checktable(lua_State* L, int narg);
    void hks_obj_next(lua_State* L, const HksObject* t, HksObject* key, HksObject* value);
    int hks_obj_isnumber(lua_State* L, const HksObject* o);
    float hks_obj_tonumber(lua_State* L, const HksObject* o);
    int luaL_checkoption(lua_State* L, int narg, const char* def, const char* const lst[]);
    int luaL_error(lua_State* L, const char* fmt, ...);
    void hks_setgcweights(lua_State* L, const hks::HksGcWeights& weights);

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    // the next key/value pair of the table at a negative index, after the key on top
    __forceinline int hksi_lua_next(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        hks_obj_next(L, top + idx, top - 1, top);
        L->m_top = top + 1;
        if ((top[-1].t & 0xf) == LUA_TNIL)
        {
            L->m_top -= 2;
            return 0;
        }
        return 1;
    }

    __forceinline int hksi_lua_isnumber(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        return hks_obj_isnumber(L, o);
    }

    __forceinline float hksi_lua_tonumber(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0.0f;
        return hks_obj_tonumber(L, o);
    }

    __forceinline int hksi_lua_tointeger(lua_State* L, int idx)
    {
        const HksObject* o = L->m_top + idx;
        if (o < L->m_base)
            return 0;
        return (int)hks_obj_tonumber(L, o);
    }
}

extern const char* const DAT_142df46d0[];   // the weight names
extern const int DAT_142df4730[];           // each weight's byte offset in HksGcWeights
extern const char DAT_142dfb750[];          // "Empty table provided to setgcweights"
extern const char DAT_142dfb778[];          // the bad-weight error format

// src: PC_PDB_2019 0x141a3aa40
int FUN_141a3aa40(hkbInternal::lua_State* L)   // setgcweights
{
    using namespace hkbInternal;
    hksL_checktable(L, -1);
    hks::HksGcWeights weights;
    weights.initialize();
    hksi_lua_pushnil(L);   // first key
    if (!hksi_lua_next(L, -2))
        luaL_error(L, DAT_142dfb750);
    do
    {
        int opt = luaL_checkoption(L, -2, 0, DAT_142df46d0);
        if (!hksi_lua_isnumber(L, -1) || !(hksi_lua_tonumber(L, -1) >= 0.0f))
            luaL_error(L, DAT_142dfb778, DAT_142df46d0[opt]);
        *(int*)((char*)&weights + DAT_142df4730[opt]) = hksi_lua_tointeger(L, -1);
        L->m_top -= 1;   // remove value; keep key for next iteration
    } while (hksi_lua_next(L, -2));
    hks_setgcweights(L, weights);
    return 0;
}
}   // namespace f4m_141a3aa40

// @f4 0x141a3abc0
namespace f4m_141a3abc0 {
namespace hkbInternal {
struct HksObject {
    int type;
    union {
        float number;
        void* ptr;
    } value;
};
struct lua_State {
    char reserved[0x48];
    HksObject* top;
};
namespace hks {
struct HksGcWeights {
    int w[12];
};
}
void lua_createtable(lua_State* s, int narr, int nrec);
const hks::HksGcWeights& hks_getgcweights(lua_State* s);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);
void hks_obj_settable(lua_State* s, const HksObject* t, const HksObject* k, const HksObject* v);
}

extern const char* DAT_142df46d0[12];
extern int DAT_142df4730[12];

using namespace hkbInternal;

// src: PC_PDB_2019 0x141a3abc0
int FUN_141a3abc0(lua_State* s)
{
    hks::HksGcWeights weights;
    lua_createtable(s, 0, 12);
    weights = hks_getgcweights(s);
    for (int i = 0; i < 12; i++) {
        const char* name = DAT_142df46d0[i];
        if (!name) {
            HksObject* nil = s->top;
            nil->type = 0;
            s->top = nil + 1;
        } else {
            hksi_lua_pushlstring(s, name, strlen(name));
        }
        int offset = DAT_142df4730[i];
        HksObject* value = s->top;
        value->type = 3;
        value->value.number = (float)*(const int*)((const char*)&weights + offset);
        HksObject* top = value + 1;
        s->top = top;
        hks_obj_settable(s, top - 3, top - 2, top - 1);
        s->top -= 2;
    }
    return 1;
}
}   // namespace f4m_141a3abc0

// @f4 0x141a3ad10
namespace f4m_141a3ad10 {
extern "C" __declspec(dllimport) int* __cdecl _errno(void);
extern "C" __declspec(dllimport) int __cdecl strerror_s(char*, size_t, int);

extern const char DAT_142c7cb40[];

const char* FUN_141a033e0(void* state, const char* format, ...);
void FUN_141a52750(void* state, const char* value, size_t length);

struct ErrorSlot141a3ad10 {
    uint32_t kind;
    uint32_t pad0c;
    float value;
};

struct LuaState141a3ad10 {
    char pad00[0x48];
    ErrorSlot141a3ad10* next;
};

// src: PC_PDB_2019 0x141a3ad10
void hkbInternal__hks__pushstrerror(LuaState141a3ad10* state, const char* filename)
{
    char message[0x50];
    int err = *_errno();
    strerror_s(message, 0x50, err);

    if (filename)
        FUN_141a033e0(state, DAT_142c7cb40, filename, message);
    else
        FUN_141a52750(state, message, strlen(message));

    ErrorSlot141a3ad10* slot = state->next;
    slot->kind = 3;
    slot->value = static_cast<float>(err);
    state->next = reinterpret_cast<ErrorSlot141a3ad10*>(reinterpret_cast<char*>(slot) + 0x10);
}
}   // namespace f4m_141a3ad10

// @f4 0x141a3adc0
namespace f4m_141a3adc0 {
namespace hkbInternal {
    typedef struct {
        uint64_t a;
        uint64_t b;
    } HksObject;

    typedef struct {
        char pad0[0x48];
        HksObject* top;
        HksObject* base;
    } lua_State;

    void* lua_newuserdata(lua_State* s, size_t size);
    void luaL_getmetatable(lua_State* s, const char* name);
    int hks_obj_setmetatable(lua_State* s, const HksObject* obj, const HksObject* mt);

    namespace hks {
        typedef struct {
            void* f;
            int type;
        } FileHandle;

        // src: PC_PDB_2019 0x141a3adc0
        void createFileHandle(lua_State* s, void* f, int type)
        {
            FileHandle* h = (FileHandle*)lua_newuserdata(s, sizeof(FileHandle));
            h->f = f;
            h->type = type;
            luaL_getmetatable(s, "FILE*");
            HksObject* top = s->top;
            HksObject* obj = top - 2;
            if (obj >= s->base) {
                hks_obj_setmetatable(s, obj, top - 1);
                s->top--;
            }
        }
    }
}
}   // namespace f4m_141a3adc0

// @f4 0x141a3ae30
namespace f4m_141a3ae30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;

    struct HksObject
    {
        uint32_t type;
        uint8_t unknown004[4];
        void* value;
    };

    void hks_obj_rawseti(lua_State* state, HksObject const* table, int index, HksObject const* value);
}

void FUN_141a3adc0(void* object, void* source, uint32_t value);

struct Allocator
{
    uint8_t unknown000[0x18];
    void* value;
};

struct Object
{
    uint8_t unknown000[0x48];
    hkbInternal::HksObject* stackTop;
    Allocator** allocators;
    uint8_t unknown058[0x80 - 0x58];
    hkbInternal::HksObject table;
};

void FUN_141a3ae30(Object* object, void* source, uint32_t value, uint32_t extra)
{
    if (source != NULL)
    {
        FUN_141a3adc0(object, source, extra);
    }

    hkbInternal::HksObject* slot = object->stackTop;
    *slot++ = *(slot - 1);
    object->stackTop = slot;

    Allocator* allocator = object->allocators[-1];
    void* tableValue = allocator->value;
    object->table.type = 5;
    object->table.value = tableValue;

    hkbInternal::hks_obj_rawseti(
        (hkbInternal::lua_State*)object,
        &object->table,
        (int)value,
        slot - 1);

    object->stackTop -= 1;
}
}   // namespace f4m_141a3ae30

// @f4 0x141a3aeb0
namespace f4m_141a3aeb0 {
namespace hkbInternal {
struct HksEnvOwner {
    void* link0;
    void* link1;
    void* link2;
    void* env;
};

struct HksLightValue {
    void* file;
};

struct HksUserData {
    void* link0;
    void* link1;
    void* link2;
    void* link3;
    char bytes[8];
};

union HksValue {
    void* raw;
    HksEnvOwner* owner;
    HksLightValue* light;
    HksUserData* userData;
};

struct HksObject {
    unsigned int type;
    HksValue value;
};

struct lua_State {
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    void* reserved4;
    void* reserved5;
    void* reserved6;
    void* reserved7;
    void* reserved8;
    HksObject* top;
    HksObject* base;
    void* reserved10;
    void* reserved11;
    void* reserved12;
    void* reserved13;
    void* reserved14;
    HksObject scratch;
};

void hks_obj_rawgeti(lua_State* s, const HksObject* table, int index, HksObject* out);

namespace hks {
// src: PC_PDB_2019 0x141a3aeb0
void* getDefaultFile(lua_State* s, int index)
{
    HksObject* slot = s->top;
    s->scratch.value.raw = s->base[-1].value.owner->env;
    s->scratch.type = 5;
    hks_obj_rawgeti(s, &s->scratch, index, slot);
    s->top = slot + 1;
    HksObject* result = s->top - 1;
    if (result >= s->base) {
        unsigned int kind = result->type & 0xf;
        void** location;
        if (kind == 7)
            location = reinterpret_cast<void**>(result->value.userData->bytes);
        else if (kind == 2)
            location = &result->value.light->file;
        else
            location = nullptr;
        return *location;
    }
    void** missing = nullptr;
    return *missing;
}
}
}
}   // namespace f4m_141a3aeb0

// @f4 0x141a3af50
namespace f4m_141a3af50 {
// src: PC_PDB_2019 0x141a3af50

namespace hkbInternal
{
struct HksFile;

struct HksObject
{
    int32_t t;
    int32_t pad04;
    int32_t v;
    int32_t pad0c;
};

struct lua_State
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
    HksObject* top;
};

int luaL_error(lua_State* s, const char* fmt, ...);
void hksf_clearerr(HksFile* f);
const char* luaL_checklstring(lua_State* s, int numArg, size_t* l);
}

size_t FUN_141a16f60(const void* ptr, size_t size, size_t count, hkbInternal::HksFile* f);
void FUN_141a3ad10(hkbInternal::lua_State* s, int err);

namespace hkbInternal
{
namespace hks
{
int write_file(lua_State* s, HksFile* f, int index1, int index2)
{
    size_t expected = 0;
    size_t written = 0;
    int result;

    if (f == nullptr)
    {
        result = luaL_error(s, "can't write to a closed file");
    }
    else
    {
        hksf_clearerr(f);

        for (int index = index1; index <= index2; ++index)
        {
            size_t len = 0;
            const char* str = luaL_checklstring(s, index, &len);
            expected += len;
            written += FUN_141a16f60(str, 1, len, f);
        }

        if (expected == written)
        {
            HksObject* slot = s->top;
            slot->v = 1;
            slot->t = 1;
            s->top = slot + 1;
            result = 1;
        }
        else
        {
            HksObject* slot = s->top;
            slot->t = 0;
            s->top = slot + 1;
            FUN_141a3ad10(s, 0);
            result = 3;
        }
    }

    return result;
}
}
}
}   // namespace f4m_141a3af50
