// src/f4staging/f4blk_141a00000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <windows.h>
#include <setjmp.h>
#include <stdint.h>
#include <cstring>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

// @f4 0x141a05080
namespace f4m_141a05080 {
// src: PC_PDB_2019 0x141a05080

extern const char DAT_142c4bb83[];
extern const char DAT_142df8a00[];

namespace hkbInternal {

struct HksObject {
    uint32_t type;
    uint32_t pad;
    void* value;
};
namespace hks {
class GenericChunkHeader;
struct GarbageCollector {
    void writeBarrier(const GenericChunkHeader* chunk, const HksObject* obj);
    int state() const { return *(const int*)((const char*)this + 0x60); }
};
}
using hks::GarbageCollector;
using hks::GenericChunkHeader;

struct HksGlobal {
    char pad0[0x1c8];
    HksObject registry;
};

struct HksUpValue {
    char pad[0x20];
    HksObject* v;
};

struct NameTable {
    char pad0[0x18];
    int count;
    int pad1;
    char** names;
};

struct HksProto {
    char pad0[0x10];
    unsigned short numUpvalues;
    char pad1[0x48 - 0x12];
    NameTable* upvalueNames;
};

struct HksCClosure {
    char pad0[0x18];
    void* env;
    short numUpvalues;
    char pad1[0x30 - 0x22];
    HksObject upvalues[1];
};

struct HksLClosure {
    char pad0[0x10];
    HksProto* proto;
    void* env;
    char pad1[0x38 - 0x20];
    HksUpValue* upvalues[1];
};

struct lua_State {
    char pad0[0x10];
    HksGlobal* m_global;
    char pad1[0x48 - 0x18];
    HksObject* top;
    HksObject* base;
    char pad2[0x70 - 0x58];
    HksObject globals;
    HksObject cEnv;
};

static __forceinline HksObject* index2adr(lua_State* L, int funcindex)
{
    HksObject* obj;
    if (funcindex > -10000) {
        if (funcindex > 0) {
            obj = L->base - 1 + funcindex;
        } else {
            obj = L->top + funcindex;
        }
    } else if (funcindex == -10000) {
        obj = &L->m_global->registry;
    } else if (funcindex == -10002) {
        obj = &L->globals;
    } else if (funcindex == -10001) {
        HksCClosure* func = (HksCClosure*)L->base[-1].value;
        L->cEnv.value = func->env;
        L->cEnv.type = 5;
        obj = &L->cEnv;
    } else {
        int k = -10003 - funcindex;
        obj = ((HksCClosure*)L->base[-1].value)->upvalues + k;
    }
    return obj;
}

const char* hksi_lua_setupvalue(lua_State* s, int funcindex, int n)
{
    HksObject* obj = index2adr(s, funcindex);

    unsigned int type = obj->type & 0xf;
    if (type == 10) {
        HksCClosure* cl = (HksCClosure*)obj->value;
        if (n > 0 && n <= cl->numUpvalues) {
            HksObject* top = s->top - 1;
            cl->upvalues[n - 1] = *top;
            GarbageCollector* gc = (GarbageCollector*)((char*)s->m_global + 0x58);
            if (gc->state() == 1) {
                gc->writeBarrier((const GenericChunkHeader*)cl, top);
            }
            s->top = top;
            return DAT_142c4bb83;
        }
        return 0;
    }
    if (type == 9) {
        HksLClosure* cl = (HksLClosure*)obj->value;
        HksProto* proto = cl->proto;
        if (n > 0 && n <= proto->numUpvalues) {
            HksUpValue* uv = cl->upvalues[n - 1];
            HksObject value = s->top[-1];
            s->top--;
            *uv->v = value;
            GarbageCollector* gc = (GarbageCollector*)((char*)s->m_global + 0x58);
            if (gc->state() == 1) {
                gc->writeBarrier((const GenericChunkHeader*)uv, uv->v);
            }
            NameTable* names = proto->upvalueNames;
            if (names && names->count) {
                return names->names[n - 1] + 0x14;
            }
            return DAT_142df8a00;
        }
    }
    return 0;
}

}
}   // namespace f4m_141a05080

// @f4 0x141a05240
namespace f4m_141a05240 {
struct Context_141a05240 {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    void* unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint32_t unkC0;
    int32_t unkC4;
};

struct Inner_141a05240 {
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
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint64_t unk2B0;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t unk2D0;
    uint64_t unk2D8;
    uint64_t unk2E0;
    uint64_t unk2E8;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4A0;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t unk4B8;
    uint64_t unk4C0;
    uint64_t unk4C8;
    uint64_t unk4D0;
    uint64_t unk4D8;
    uint64_t unk4E0;
    uint64_t unk4E8;
    uint64_t unk4F0;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t unk508;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint64_t unk528;
    uint64_t unk530;
    uint64_t unk538;
    uint64_t unk540;
    uint64_t unk548;
    uint64_t unk550;
    uint64_t unk558;
    uint64_t unk560;
    uint64_t unk568;
    uint64_t unk570;
    uint64_t unk578;
    void (*unk580)(Context_141a05240*);
};

void FUN_141a0a3b0(void* target);
void FUN_141a42fc0(Context_141a05240* context);

void FUN_141a05240(Context_141a05240* context, int code)
{
    void* jmpBuf = context->unk90;
    Inner_141a05240* inner = (Inner_141a05240*)context->unk10;
    FUN_141a0a3b0((char*)inner + 0x58);
    context->unkC4 = -500;
    if (jmpBuf != 0)
    {
        longjmp(*(jmp_buf*)jmpBuf, code);
    }
    Inner_141a05240* inner2 = (Inner_141a05240*)context->unk10;
    void (*callback)(Context_141a05240*) = inner2->unk580;
    if (callback != 0)
        callback(context);
    FUN_141a42fc0(context);
}
}   // namespace f4m_141a05240

// @f4 0x141a052c0
namespace f4m_141a052c0 {
namespace hkbInternal
{
    // Value slot of the Havok Script VM: type tag + payload.
    struct HksObject
    {
        unsigned int t;
        union
        {
            void* ptr;
            float number;
            int boolean;
        } v;
    };

    struct lua_State;

    namespace hks
    {
        enum
        {
            TUSERDATA = 7,
            TCFUNCTION = 10
        };

        class CallStack
        {
        public:
            void* m_records;
            void* m_lastrecord;
            void* m_current;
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

        struct UserData
        {
            static UserData* Create(lua_State* s, size_t size);

            size_t m_hash;
            UserData* m_next;
            void* m_meta;
            size_t m_size;
        };

        struct cclosure
        {
            static cclosure* Create(lua_State* s, int (*function)(lua_State*), int numUpvalues, int isHksFunc, int treatClosureAsFunc);
        };

        struct HksGlobal
        {
            void* unk000;
            void* unk008;
            void* unk010;
            void* unk018;
            void* unk020;
            void* unk028;
            void* unk030;
            void* unk038;
            void* unk040;
            void* unk048;
            void* unk050;
            void* unk058;
            void* unk060;
            void* unk068;
            void* unk070;
            void* unk078;
            void* unk080;
            void* unk088;
            void* unk090;
            void* unk098;
            void* unk0a0;
            void* unk0a8;
            void* unk0b0;
            void* unk0b8;
            void* unk0c0;
            void* unk0c8;
            void* unk0d0;
            void* unk0d8;
            void* unk0e0;
            void* unk0e8;
            void* unk0f0;
            void* unk0f8;
            void* unk100;
            void* unk108;
            void* unk110;
            void* unk118;
            void* unk120;
            void* unk128;
            void* unk130;
            void* unk138;
            void* unk140;
            void* unk148;
            void* unk150;
            void* unk158;
            void* unk160;
            void* unk168;
            void* unk170;
            void* unk178;
            void* unk180;
            void* unk188;
            void* unk190;

            UserData* m_userDataList;
        };
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    inline void hks_pushobject(lua_State* L, const HksObject& o)
    {
        HksObject* top = L->m_apistack.top;
        *top = o;
        L->m_apistack.top = top + 1;
    }

    void hksi_hks_setfname(lua_State* s, const char* name);

    // Pushes a C closure over the top n values (popping them), optionally naming it.
    // src: PC_PDB_2019 0x141a052c0
    void hksi_hks_pushcclosure(lua_State* s, int (*function)(lua_State*), int n, const char* name, int isHksFunc, int treatClosureAsFunc)
    {
        HksObject o;
        o.t = hks::TCFUNCTION;
        o.v.ptr = hks::cclosure::Create(s, function, n, isHksFunc, treatClosureAsFunc);
        s->m_apistack.top -= n;
        hks_pushobject(s, o);
        if (name)
        {
            hksi_hks_setfname(s, name);
        }
    }
}
}   // namespace f4m_141a052c0

// @f4 0x141a05350
namespace f4m_141a05350 {
namespace hkbInternal {

enum HksObjectType
{
    TANY = -2,
    TNONE = -1,
    TNIL = 0,
    TBOOLEAN = 1,
    TLIGHTUSERDATA = 2,
    TNUMBER = 3,
    TSTRING = 4,
    TTABLE = 5,
    TFUNCTION = 6,
    TUSERDATA = 7,
    TTHREAD = 8,
    TIFUNCTION = 9,
    TCFUNCTION = 10,
    TUI64 = 11,
    TSTRUCT = 12
};

struct lua_State;
struct HksObject;

namespace hks {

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

class InternString;
class StructInst;
class UpValue;
struct HashTable;
struct UserData;

class GarbageCollector
{
public:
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
    uint64_t unk58;
    int m_phase;

    void writeBarrier(const GenericChunkHeader* parent, const HksObject* child);
};

struct HksGlobal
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
    GarbageCollector m_gc;
};

struct Method
{
    void setName(GarbageCollector& gc, const HksObject& name);
};

struct cclosure : ChunkHeader
{
    void* m_function;
    HashTable* m_env;
    int m_numUpvalues;
    int unk24;
    InternString* m_name;
};

struct HksClosure : ChunkHeader
{
    Method* m_method;
};

struct CallStack
{
    void* m_records;
    void* m_lastrecord;
    void* m_current;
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

} // namespace hks

union HksValue
{
    hks::cclosure* cClosure;
    hks::HksClosure* closure;
    hks::UserData* userData;
    hks::HashTable* table;
    hks::StructInst* tstruct;
    hks::InternString* str;
    lua_State* thread;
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

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

// src: PC_PDB_2019 0x141a05350
void hksi_hks_setfname(lua_State* s, const char* name)
{
    if (name == 0)
    {
        HksObject* top = s->m_apistack.top;
        top->t = TNIL;
        s->m_apistack.top = top + 1;
    }
    else
    {
        hksi_lua_pushlstring(s, name, strlen(name));
    }

    // Q14: __restrict on the cached stack-top pointer lets the scheduler interleave
    // the stack reads from top with the stores into local str while keeping fun's
    // type word at [rsp+0x30] when top[-2].t is checked directly (inlined iscfunction).
    HksObject* __restrict top = s->m_apistack.top;
    HksObject str = top[-1];
    HksObject fun = top[-2];

    if (top - 2 >= s->m_apistack.base && ((top[-2].t & 0xf) == TCFUNCTION))
    {
        fun.v.cClosure->m_name = str.v.str;
        hks::GarbageCollector& gc = s->m_global->m_gc;
        if (gc.m_phase == 1)
        {
            gc.writeBarrier(fun.v.cClosure, &str);
        }
    }
    else
    {
        fun.v.closure->m_method->setName(s->m_global->m_gc, str);
    }

    s->m_apistack.top -= 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a05350

// @f4 0x141a05410
namespace f4m_141a05410 {
namespace hkbInternal
{
    struct HksObject
    {
        int t;
        int pad;
        void* v;
    };

    struct ApiStack
    {
        HksObject* top;
        HksObject* base;
    };

    struct lua_State
    {
        char pad[0x48];
        ApiStack m_apistack;
    };

    inline int ApiStackGetTop(lua_State* s)
    {
        return (int)(s->m_apistack.top - s->m_apistack.base);
    }

    inline void ApiStackSetTop(lua_State* s, int idx)
    {
        HksObject* top = s->m_apistack.top;
        if (idx >= 0)
        {
            HksObject* newTop = s->m_apistack.base + idx;
            for (; top < newTop; ++top)
                top->t = 0;
            s->m_apistack.top = newTop;
        }
        else
        {
            s->m_apistack.top = top + (idx + 1);
        }
    }

    // src: PC_PDB_2019 0x141a05410
    int hksi_hks_debugprint(lua_State* s, int num)
    {
        ApiStackSetTop(s, ApiStackGetTop(s) - num);
        return 0;
    }
}
}   // namespace f4m_141a05410

// @f4 0x141a05470
namespace f4m_141a05470 {
namespace hkbInternal {

// src: PC_PDB_2019 (hkbInternal::lua_State), 232 bytes
struct lua_State {
    uint8_t m_data[232];
};

// The debug breakpoint handler is stubbed out.
// src: PC_PDB_2019 0x141a05470
int hksi_hks_debugbreakpoint(lua_State* s, const char* message)
{
    return 0;
}

}
}   // namespace f4m_141a05470

// @f4 0x141a05480
namespace f4m_141a05480 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x58];
    unsigned char m58; // +0x58
};

void FUN_141a0a7a0(void*);

void FUN_141a05480(Object* apArg1)
{
    FUN_141a0a7a0(&apArg1->m10->m58);
}
}   // namespace f4m_141a05480

// @f4 0x141a054a0
namespace f4m_141a054a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x64];
    unsigned char m64; // +0x64
};


void* FUN_141a054a0(Object* apArg1)
{
    return &apArg1->m10->m64;
}
}   // namespace f4m_141a054a0

// @f4 0x141a054b0
namespace f4m_141a054b0 {
namespace hkbInternal {
namespace hks {
struct HksString { uint8_t hdr[0x14]; char m_data[1]; };
struct StructMeta { uint8_t pad[0x18]; HksString* m_name; };
struct StructInst { uint8_t pad[0x18]; StructMeta* m_meta; };
struct HksObject {
    uint32_t t;
    uint32_t pad;
    StructInst* m_struct;
};
}
struct lua_State {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    hks::HksObject* m_top;    // 48
    hks::HksObject* m_base;   // 50
};
enum { LUA_TSTRUCT = 12 };
int hksi_lua_type(lua_State* s, int index);
int hksi_luaL_error(lua_State* s, const char* fmt, ...);
const char* hksi_hks_structname(lua_State* s, int index);
inline hks::HksObject* index2adr(lua_State* s, int index) {
    return (index > 0) ? s->m_base + index - 1 : s->m_top + index;
}
}

// src: PC_PDB_2019 0x141a054b0
const char* hkbInternal::hksi_hks_structname(lua_State* s, int index) {
    if (hksi_lua_type(s, index) != LUA_TSTRUCT)
        hksi_luaL_error(s, "Object at index %i isn't a structure", index);
    return index2adr(s, index)->m_struct->m_meta->m_name->m_data;
}
}   // namespace f4m_141a054b0

// @f4 0x141a05530
namespace f4m_141a05530 {
// Havok Script's Lua state and the types the index lookup reaches. Only the members this function uses are
// described, at the offsets it reaches them.
namespace hkbInternal
{
	struct HksObject
	{
		int m_type;          // 0x00: the low four bits hold the type, the rest are flags
		void* m_value;       // 0x08
	};

	struct lua_State;

	namespace hks
	{
		class InternString;
		class StructProto;

		struct ChunkHeader
		{
			ChunkHeader* m_next;     // 0x00
			ChunkHeader* m_prev;     // 0x08
		};

		// The api stack grows towards lower addresses: base is its highest slot, top the slot of index 1.
		struct ApiStack
		{
			HksObject* base;         // 0x00
			HksObject* top;          // 0x08
		};

		// A Lua closure as it sits on the stack: its environment and the start of its upvalue block.
		struct HksClosure
		{
			char m_unknown[0x18];    // 0x00: the closure's own state, not read here
			void* m_env;             // 0x18
			char m_unknown2[0x10];   // 0x20
			HksObject m_upvalues[1]; // 0x30
		};

		// The global state a lua_State points at; the registry sits deep inside it.
		struct HksGlobal
		{
			char m_unknown[0x1c8];   // 0x000: the global tables and the string internals
			HksObject m_registry;    // 0x1c8
		};

		class StructProto
		{
		public:
			char m_unknown[0x14];    // 0x00
			unsigned short m_id;     // 0x14
		};

		// The string intern a struct environment is bound to, with its prototype.
		class InternString
		{
		public:
			char m_unknown[0x18];    // 0x00
			const StructProto* m_proto; // 0x18
		};

		namespace StructUtil
		{
			const StructProto* findProto(lua_State* s, InternString* name);
		}
	}

	struct lua_State : public hks::ChunkHeader
	{
		hks::HksGlobal* m_global;    // 0x10
		char m_callStack[0x30];      // 0x18: the call stack, not touched here
		hks::ApiStack m_apistack;    // 0x48
		char m_apiRest[0x10];        // 0x58: the rest of the api stack record
		void* pending;               // 0x68
		HksObject globals;           // 0x70
		HksObject m_cEnv;            // 0x80
	};

	enum HksObjectType
	{
		TV_NIL = 0,
		TV_BOOLEAN,
		TV_NUMBER,
		TV_STRING,
		TV_STRUCT,
		TV_FUNCTION,
		TV_CFUNCTION,
		TV_LIGHTUSERDATA,
		TV_USERDATA,
		TV_VECTOR,
		TV_SLOT,
		TV_TABLE,
		TV_ENV
	};

	enum LuaPseudoIndex
	{
		LUA_REGISTRYINDEX = -10000,
		LUA_ENVIRONINDEX = -10001,
		LUA_GLOBALSINDEX = -10002
	};

	// src: PC_PDB_2019 0x141a05530
	int hksi_hks_structid(lua_State* s, int index)
	{
		HksObject* o;

		if (index > LUA_REGISTRYINDEX)
		{
			if (index > 0)
			{
				HksObject* candidate = s->m_apistack.top + index - 1;
				if (candidate < s->m_apistack.base)
					o = candidate;
				else
					return 0;
			}
			else if (index < 0)
			{
				HksObject* candidate = s->m_apistack.base + index;
				if (candidate >= s->m_apistack.top)
					o = candidate;
				else
					return 0;
			}
			else
			{
				return 0;
			}
		}
		else if (index == LUA_REGISTRYINDEX)
		{
			o = &s->m_global->m_registry;
		}
		else if (index == LUA_GLOBALSINDEX)
		{
			o = &s->globals;
		}
		else if (index == LUA_ENVIRONINDEX)
		{
			hks::HksClosure* cl = (hks::HksClosure*)(s->m_apistack.top - 1)->m_value;
			s->m_cEnv.m_value = cl->m_env;
			o = &s->m_cEnv;
			s->m_cEnv.m_type = TV_FUNCTION;
		}
		else
		{
			hks::HksClosure* cl = (hks::HksClosure*)(s->m_apistack.top - 1)->m_value;
			o = &cl->m_upvalues[LUA_GLOBALSINDEX - index - 1];
		}

		int type = o->m_type & 0xF;

		if (type == TV_STRUCT)
		{
			const hks::StructProto* proto = hks::StructUtil::findProto(s, (hks::InternString*)o->m_value);
			if (proto == 0)
				return 0;
			return proto->m_id;
		}

		if (type == TV_ENV)
		{
			const hks::InternString* env = (const hks::InternString*)o->m_value;
			return env->m_proto->m_id;
		}

		return 0;
	}
}
}   // namespace f4m_141a05530

// @f4 0x141a05630
namespace f4m_141a05630 {
namespace hkbInternal {

struct HksGlobal_141a05630 {
    uint8_t pad00[0x1a8];
    uint8_t stringTable[1];
};

struct lua_State_141a05630 {
    uint8_t pad00[0x10];
    HksGlobal_141a05630* m_global;
};

extern "C" {
extern const char FUN_142dfcb60[];
extern const char FUN_142dfcb80[];
void* __fastcall FUN_141a0df20(lua_State_141a05630* s, int id);
void __fastcall FUN_141a52750(lua_State_141a05630* s, const char* msg, uint32_t len);
void* __fastcall FUN_141a06740(void* st, lua_State_141a05630* s, const char* str, size_t len, uint32_t hash);
void* __fastcall FUN_141a0dea0(lua_State_141a05630* s, void* istr);
void __fastcall FUN_141a03dc0(lua_State_141a05630* s, const char* fmt, const char* name);
void __fastcall FUN_141a038d0(lua_State_141a05630* s);
void* __fastcall FUN_141a05a60(lua_State_141a05630* s, void* proto);
}

static __forceinline uint32_t rot32(uint32_t x, uint32_t k) {
    return (x << k) | (x >> (32 - k));
}

static __forceinline uint32_t stringHash_inline(const char* str, size_t len) {
    uint32_t a, b, c;
    a = b = c = 0x6b6f7265u + static_cast<uint32_t>(len);
    size_t n = (len < 31) ? len : 31;

    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }
    if (n > 12) {
        a += reinterpret_cast<const uint32_t*>(str)[0];
        b += reinterpret_cast<const uint32_t*>(str)[1];
        c += reinterpret_cast<const uint32_t*>(str)[2];
        a -= c; a ^= rot32(c, 4);  c += b;
        b -= a; b ^= rot32(a, 6);  a += c;
        c -= b; c ^= rot32(b, 8);  b += a;
        a -= c; a ^= rot32(c, 16); c += b;
        b -= a; b ^= rot32(a, 19); a += c;
        c -= b; c ^= rot32(b, 4);  b += a;
        n -= 12;
        str += 12;
    }

    const uint8_t* k8 = reinterpret_cast<const uint8_t*>(str);
    const uint32_t* k = reinterpret_cast<const uint32_t*>(str);
    switch (n) {
        case 12: c += k[2]; b += k[1]; a += k[0]; break;
        case 11: c += static_cast<uint32_t>(k8[10]) << 8;
        case 10: c += static_cast<uint32_t>(k8[9]) << 16;
        case 9:  c += static_cast<uint32_t>(k8[8]) << 24;
        case 8:  b += k[1]; a += k[0]; break;
        case 7:  b += static_cast<uint32_t>(k8[6]) << 8;
        case 6:  b += static_cast<uint32_t>(k8[5]) << 16;
        case 5:  b += static_cast<uint32_t>(k8[4]) << 24;
        case 4:  a += k[0]; break;
        case 3:  a += static_cast<uint32_t>(k8[2]) << 8;
        case 2:  a += static_cast<uint32_t>(k8[1]) << 16;
        case 1:  a += static_cast<uint32_t>(k8[0]) << 24; break;
        case 0:  return c;
    }

    c ^= b; c -= rot32(b, 14);
    a ^= c; a -= rot32(c, 11);
    b ^= a; b -= rot32(a, 25);
    c ^= b; c -= rot32(b, 16);
    a ^= c; a -= rot32(c, 4);
    b ^= a; b -= rot32(a, 14);
    c ^= b; c -= rot32(b, 24);
    return c;
}

// Resolves a Havok script struct prototype by ID or name and creates a new struct instance.
// src: PC_PDB_2019 0x141a05630
void* hksi_hks_newstruct(lua_State_141a05630* s, const char* __restrict name, int id) {
    void* proto;
    if (id > 0) {
        proto = FUN_141a0df20(s, id);
        if (!proto) {
            FUN_141a52750(s, FUN_142dfcb60, 0x1e);
            FUN_141a038d0(s);
        }
    } else {
        size_t len = strlen(name);
        HksGlobal_141a05630* g = s->m_global;
        void* istr = FUN_141a06740(g->stringTable, s, name, len, stringHash_inline(name, len));
        proto = FUN_141a0dea0(s, istr);
        if (!proto) {
            FUN_141a03dc0(s, FUN_142dfcb80, name);
            FUN_141a038d0(s);
        }
    }
    return FUN_141a05a60(s, proto);
}

} // namespace hkbInternal
}   // namespace f4m_141a05630

// @f4 0x141a05920
namespace f4m_141a05920 {
namespace hkbInternal {

struct StructPrototype;
struct HksClosure;

struct HksObject
{
    enum Kind { Table = 5, Struct = 12 };
    Kind kind;
    union
    {
        void* pointer;
        StructPrototype* prototype;
        HksClosure* closure;
    } value;
};

struct InternString
{
    void* next;
    void* allocator;
    unsigned hash;
    char characters[1];
};

struct StructType
{
    void* entries;
    void* parent;
    unsigned memberCount;
    unsigned short id;
    unsigned short flags;
    InternString* name;
};

struct StructPrototype
{
    void* next;
    void* fields;
    void* attributes;
    StructType* type;
};

struct HksClosure
{
    HksObject metadata[3];
};

struct HksGlobal
{
    unsigned char allocatorAndCollector[0x1c8];
    HksObject registry;
};

struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* limit;
    HksObject* allocation;

    HksClosure* CurrentClosure() const { return base[-1].value.closure; }
};

struct lua_State
{
    void* next;
    void* allocator;
    HksGlobal* global;
    unsigned char callStack[0x30];
    ApiStack apiStack;
    void* pending;
    HksObject globals;
    HksObject closureEnvironment;


};

void hksi_luaL_checktype(lua_State* state, int index, int kind);
const char* hksi_lua_pushfstring(lua_State* state, const char* format, ...);
int hksi_luaL_argerror(lua_State* state, int index, const char* message);

// src: PC_PDB_2019 0x141a05920
void hksi_hksL_checkstruct(lua_State* state, int index, const char* prototypeName, int structId)
{
    const ptrdiff_t argument = index;
    hksi_luaL_checktype(state, static_cast<int>(argument), HksObject::Struct);
    const int RegistryIndex = -10000;
    const int EnvironmentIndex = -10001;
    const int GlobalsIndex = -10002;
    const int FirstUpvalueIndex = -10003;

    HksObject* value;
    if (index > RegistryIndex)
    {
        if (index > 0)
            value = state->apiStack.base - 1 + static_cast<ptrdiff_t>(index);
        else
            value = state->apiStack.top + index;
    }
    else if (index == RegistryIndex)
    {
        value = &state->global->registry;
    }
    else if (index == GlobalsIndex)
    {
        value = &state->globals;
    }
    else if (index == EnvironmentIndex)
    {
        void* environment = state->apiStack.CurrentClosure()->metadata[1].value.pointer;
        value = &state->closureEnvironment;
        value->kind = HksObject::Table;
        state->closureEnvironment.value.pointer = environment;
    }
    else
    {
        const int upvalue = FirstUpvalueIndex - index;
        value = state->apiStack.CurrentClosure()->metadata + (static_cast<ptrdiff_t>(upvalue) + 3);
    }

    const StructType& type = *value->value.prototype->type;
    const InternString* actualName;
    if (structId != -1)
    {
        if (type.id == structId)
            return;
        actualName = type.name;
    }
    else
    {
        actualName = type.name;
        if (strcmp(actualName->characters, prototypeName) == 0)
            return;
    }

    const char* message = hksi_lua_pushfstring(state, "instance of '%s' expected, got '%s'", prototypeName,
        actualName->characters);
    hksi_luaL_argerror(state, index, message);
}

}
}   // namespace f4m_141a05920

// @f4 0x141a05a60
namespace f4m_141a05a60 {
extern uint64_t FUN_141a0e270(void);

void FUN_141a05a60(int64_t argument1)
{
  uint32_t *value1;
  uint64_t value2;

  value2 = FUN_141a0e270();
  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = value2;
  *value1 = 0xc;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace f4m_141a05a60

// @f4 0x141a05a90
namespace f4m_141a05a90 {
namespace hkbInternal {
struct lua_State;
namespace hks {
struct HksClosure;
class InternString;
struct HashTable;
enum AllocTypes {
    MethodAllocation = 5,
    InstructionAllocation = 10,
    ChildAllocation = 11,
    DebugAllocation = 37
};
void *getMemoryNoHeader(lua_State *, size_t, AllocTypes);
void *getMemoryNoSweep(lua_State *, size_t, AllocTypes);
class StringTable {
  public:
    InternString *internHashed(lua_State *, const char *, size_t, unsigned);
};
struct GlobalState {
    char allocatorAndCollectors[0x1a8];
    StringTable stringTable;
};
struct GCHeader {
    void *next;
    size_t markAndSize;
};
template <class T> struct Array {
    struct Header { unsigned size, reserved; } header;
    T *data;
};
struct DebugInfo {
    unsigned lineDefined, lastLineDefined;
    Array<unsigned> lineInfo;
    Array<InternString *> upvalInfo;
    InternString *source, *name;
    Array<void *> localInfo;
};
struct Method;
struct HksObject {
    enum Type { Closure = 9 } type;
    HksClosure *closure;
};
struct MethodData {
    struct Signature {
        unsigned short num_upvals, m_numRegisters;
        unsigned char num_params, m_flags;
        unsigned short reserved;
    } signature;
    Array<unsigned> instructions;
    Array<HksObject> constants;
    Array<Method *> children;
    DebugInfo *m_debug;
};
struct Method : GCHeader {
    MethodData body;
    void copyBody(const MethodData &other) {
        body.signature = other.signature;
        body.instructions.header = other.instructions.header;
        body.instructions.data = other.instructions.data;
        body.constants.header = other.constants.header;
        body.constants.data = other.constants.data;
        body.children.header = other.children.header;
        body.children.data = other.children.data;
        body.m_debug = other.m_debug;
    }
};
struct HksClosure : GCHeader {
    Method *m_method;
};
HksClosure *createHksClosure(lua_State *, Method *, HashTable *);
enum Opcode { OpCall = 2, OpReturn = 9, OpClosure = 66 };

inline unsigned mixBlock(unsigned a, unsigned &b, unsigned &c, const unsigned char *p) {
    const unsigned *w = reinterpret_cast<const unsigned *>(p);
    a += w[0];
    b += w[1];
    c += w[2];
    a -= c;
    a ^= _rotl(c, 4);
    c += b;
    b -= a;
    b ^= _rotl(a, 6);
    a += c;
    c -= b;
    c ^= _rotl(b, 8);
    b += a;
    a -= c;
    a ^= _rotl(c, 16);
    c += b;
    b -= a;
    b ^= _rotr(a, 13);
    a += c;
    c -= b;
    c ^= _rotl(b, 4);
    b += a;
    return a;
}

__forceinline unsigned hashString(const char *s, size_t length) {
    const unsigned char *p = reinterpret_cast<const unsigned char *>(s);
    unsigned a, b, c;
    a = b = c = 0x6b6f7265U + static_cast<unsigned>(length);
    size_t remaining = length < 31 ? length : 31;
    if (remaining > 12) {
        a = mixBlock(a, b, c, p);
        remaining -= 12;
        p += 12;
    }
    if (remaining > 12) {
        a = mixBlock(a, b, c, p);
        remaining -= 12;
        p += 12;
    }
    const unsigned *w = reinterpret_cast<const unsigned *>(p);
    switch (remaining) {
    case 12:
        c += w[2];
        // The full tail adds its last word before sharing the eight-byte case.
        goto TailPair;
    case 11:
        c += unsigned(p[10]) << 8;
    case 10:
        c += unsigned(p[9]) << 16;
    case 9:
        c += unsigned(p[8]) << 24;
    case 8:
    TailPair:
        b += w[1];
        a += w[0];
        break;
    case 7:
        b += unsigned(p[6]) << 8;
    case 6:
        b += unsigned(p[5]) << 16;
    case 5:
        b += unsigned(p[4]) << 24;
    case 4:
        a += w[0];
        break;
    case 3:
        a += unsigned(p[2]) << 8;
    case 2:
        a += unsigned(p[1]) << 16;
    case 1:
        a += unsigned(p[0]) << 24;
        break;
    case 0:
        return c;
    }
    c ^= b;
    c -= _rotl(b, 14);
    a ^= c;
    a -= _rotl(c, 11);
    b ^= a;
    b -= _rotr(a, 7);
    c ^= b;
    c -= _rotl(b, 16);
    a ^= c;
    a -= _rotl(c, 4);
    b ^= a;
    b -= _rotl(a, 14);
    c ^= b;
    c -= _rotr(b, 8);
    return c;
}

} // namespace hks
struct lua_State {
    hks::GCHeader header;
    hks::GlobalState *global;
    char callStack[0x30];
    hks::HksObject *top;
    char stackState[0x28];
    hks::HashTable *globals;
};

// src: PC_PDB_2019 0x141a05a90
void hksi_hks_combine(lua_State *state, int count, const char *source) {
    using namespace hks;

    Method scratch;
    memset(&scratch.body, 0, sizeof(scratch.body));
    MethodData &method = scratch.body;
    method.children.header.size = count;
    method.children.data = static_cast<Method **>(
        getMemoryNoHeader(state, method.children.header.size * sizeof(Method *), ChildAllocation));
    method.instructions.header.size = count * 2 + 1;
    method.instructions.data = static_cast<unsigned *>(getMemoryNoHeader(
        state, sizeof(unsigned) * method.instructions.header.size, InstructionAllocation));
    method.signature.m_numRegisters = 2;

    HksObject *inputs = state->top - count;
    for (int i = 0; i < count; ++i) {
        method.children.data[i] = inputs[i].closure->m_method;
        method.instructions.data[2 * i] = (unsigned(OpClosure) << 25) | (unsigned(i) << 8);
        (method.instructions.data + 2 * i)[1] = (unsigned(OpCall) << 25) | (1u << 17) | (1u << 8);
    }
    method.instructions.data[2 * count] = (unsigned(OpReturn) << 25) | (1u << 17);

    HksClosure *closure = createHksClosure(state, &scratch, state->globals);
    HksObject combined;
    combined.type = HksObject::Closure;
    combined.closure = closure;
    HksObject *slot = state->top;
    *slot = combined;
    state->top = slot + 1;

    Method *stored =
        static_cast<Method *>(getMemoryNoSweep(state, sizeof(Method), MethodAllocation));
    stored->copyBody(method);
    closure->m_method = stored;

    if (source) {
        DebugInfo *info =
            static_cast<DebugInfo *>(getMemoryNoHeader(state, sizeof(DebugInfo), DebugAllocation));
        memset(info, 0, sizeof(*info));
        stored->body.m_debug = info;

        size_t length = strlen(source);
        StringTable &strings = state->global->stringTable;
        unsigned hash = hashString(source, length);
        InternString *name = strings.internHashed(state, source, length, hash);
        stored->body.m_debug->source = name;

        // The method name uses just the first nine characters of this label.
        const char *label = "(*combine*)";
        stored->body.m_debug->name =
            state->global->stringTable.internHashed(state, label, 9, hashString(label, 9));
    }
}
} // namespace hkbInternal
}   // namespace f4m_141a05a90

// @f4 0x141a05f20
namespace f4m_141a05f20 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    void FUN_141a05f20(char* destination, uint64_t destinationSize, const char* source);
}

void hkbInternal::FUN_141a05f20(char* destination, uint64_t destinationSize, const char* source)
{
    strncpy_s(destination, destinationSize, source, (size_t)-1);
    destination[destinationSize - 1] = 0;
}
}   // namespace f4m_141a05f20

// @f4 0x141a05f50
namespace f4m_141a05f50 {
// addr: 0x141a05f50
// src: reasoned name

int FUN_141a05f50(char* buffer, size_t fallback, const char* format, ...)
{
    va_list args;
    __va_start(&args, format);
    int result = _vsnprintf_s(buffer, fallback, (size_t)-1, format, args);
    if (result < 0)
        return (int)fallback;
    return result;
}
}   // namespace f4m_141a05f50

// @f4 0x141a05f90
namespace f4m_141a05f90 {
extern "C" int (__cdecl* DAT_142c17c98)(char*, size_t, size_t, const char*, va_list);

namespace hkbInternal {

// src: PC_PDB_2019 0x141a05f90
int hkss_stringPrintVector(char* __restrict destination, unsigned __int64 destinationSize, const char* format, va_list args)
{
    int written = DAT_142c17c98(destination, destinationSize, static_cast<size_t>(-1), format, args);
    if (written == -1) written = static_cast<int>(destinationSize) - 1;
    destination[destinationSize - 1] = 0;
    return written;
}

} // namespace hkbInternal
}   // namespace f4m_141a05f90

// @f4 0x141a05fd0
namespace f4m_141a05fd0 {
void FUN_141a05fd0(uint64_t *argument1,uint64_t argument2,uint64_t argument3)
{
  memset((void *)(argument1), (int)(0), (size_t)(0x58));
  *argument1 = argument2;
  argument1[1] = argument3;
  argument1[3] = 0x5a8;
  argument1[4] = 0x5a8;
  return;
}
}   // namespace f4m_141a05fd0
