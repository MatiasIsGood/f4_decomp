// src/f4staging/f4blk_141a50000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stddef.h>

// @f4 0x141a56000
namespace f4m_141a56000 {
void FUN_141a51c10();

void FUN_141a56000(void)
{
    FUN_141a51c10();
    return;
}
}   // namespace f4m_141a56000

// @f4 0x141a56010
namespace f4m_141a56010 {
void FUN_141a51d10();

void FUN_141a56010(void)
{
    FUN_141a51d10();
    return;
}
}   // namespace f4m_141a56010

// @f4 0x141a56020
namespace f4m_141a56020 {
void FUN_141a51e00();

void FUN_141a56020(void)
{
    FUN_141a51e00();
    return;
}
}   // namespace f4m_141a56020

// @f4 0x141a56030
namespace f4m_141a56030 {
void FUN_141a51ee0();

void FUN_141a56030(void)
{
    FUN_141a51ee0();
    return;
}
}   // namespace f4m_141a56030

// @f4 0x141a56040
namespace f4m_141a56040 {
void FUN_141a51f60();

void FUN_141a56040(void)
{
    FUN_141a51f60();
    return;
}
}   // namespace f4m_141a56040

// @f4 0x141a56050
namespace f4m_141a56050 {
void FUN_141a52020();

void FUN_141a56050(void)
{
    FUN_141a52020();
    return;
}
}   // namespace f4m_141a56050

// @f4 0x141a56060
namespace f4m_141a56060 {
void FUN_141a52120();

void FUN_141a56060(void)
{
    FUN_141a52120();
    return;
}
}   // namespace f4m_141a56060

// @f4 0x141a56070
namespace f4m_141a56070 {
void FUN_141a521e0();

void FUN_141a56070(void)
{
    FUN_141a521e0();
    return;
}
}   // namespace f4m_141a56070

// @f4 0x141a56080
namespace f4m_141a56080 {
void FUN_141a522d0();

void FUN_141a56080(void)
{
    FUN_141a522d0();
    return;
}
}   // namespace f4m_141a56080

// @f4 0x141a56090
namespace f4m_141a56090 {
void FUN_141a52390();

void FUN_141a56090(void)
{
    FUN_141a52390();
    return;
}
}   // namespace f4m_141a56090

// @f4 0x141a560a0
namespace f4m_141a560a0 {
void FUN_141a52530();

void FUN_141a560a0(void)
{
    FUN_141a52530();
    return;
}
}   // namespace f4m_141a560a0

// @f4 0x141a560b0
namespace f4m_141a560b0 {
void FUN_141a52620();

void FUN_141a560b0(void)
{
    FUN_141a52620();
    return;
}
}   // namespace f4m_141a560b0

// @f4 0x141a560c0
namespace f4m_141a560c0 {
namespace hkbInternal {
namespace hks { struct HksObject { uint32_t t; uint32_t pad; void* v; }; }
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
    hks::HksObject* m_top;   // 48
};
void lua_pop(lua_State* s, int n);
}

// src: PC_PDB_2019 0x141a560c0
void hkbInternal::lua_pop(lua_State* s, int n) {
    s->m_top -= n;
}
}   // namespace f4m_141a560c0

// @f4 0x141a560d0
namespace f4m_141a560d0 {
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
    uint8_t pad4[0x4];
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};


void* FUN_141a560d0(Object* apArg1, int apArg2)
{
    Object2* value = apArg1->m48;
    apArg1->m48->m0 = 1;
    value->m8 = (apArg2 != 0);
    apArg1->m48 = (Object2*)&value->m10;
    return &value->m10;
}
}   // namespace f4m_141a560d0

// @f4 0x141a560f0
namespace f4m_141a560f0 {
// Havok Script interpreter types. The shared headers do not declare them.
// src: PC_PDB_2019 0x141a560f0

namespace hkbInternal
{
union HksValue
{
    float m_number; // 0x00
    void* m_pointer;
    unsigned long long m_raw;
};

struct HksObject
{
    unsigned int t; // 0x00
    HksValue v;     // 0x08
};

namespace hks
{
struct ChunkHeader
{
    unsigned int m_type;  // 0x00
    unsigned int m_flags; // 0x04
    void* m_chunk;        // 0x08
};

class HksGlobal;

struct CallStack
{
    char m_data[48]; // 0x00
};

struct ApiStack
{
    HksObject* m_top; // 0x00
};
}

struct lua_State
{
    hks::ChunkHeader m_header;  // 0x00
    hks::HksGlobal* m_global;   // 0x10
    hks::CallStack m_callStack; // 0x18
    hks::ApiStack m_apistack;   // 0x48
};

enum HksObjectType
{
    HKS_OBJECT_TYPE_NUMBER = 3
};

void lua_pushinteger(lua_State* s, int n)
{
    HksObject* top = s->m_apistack.m_top;
    top->t = HKS_OBJECT_TYPE_NUMBER;
    top->v.m_number = (float)n;
    s->m_apistack.m_top = top + 1;
}
}
}   // namespace f4m_141a560f0

// @f4 0x141a56110
namespace f4m_141a56110 {
void FUN_141a56110(int64_t argument1,uint64_t argument2)
{
  uint32_t *value1;

  value1 = *(uint32_t **)(argument1 + 0x48);
  *(uint64_t *)(value1 + 2) = argument2;
  *value1 = 2;
  *(uint32_t **)(argument1 + 0x48) = value1 + 4;
  return;
}
}   // namespace f4m_141a56110

// @f4 0x141a56130
namespace f4m_141a56130 {
void FUN_141a52750();

void FUN_141a56130(void)
{
    FUN_141a52750();
    return;
}
}   // namespace f4m_141a56130

// @f4 0x141a56140
namespace f4m_141a56140 {
namespace hkbInternal {

struct HksObj_141a56140 {
    uint32_t t;
    void* v;
};

struct lua_State_141a56140 {
    uint8_t pad00[0x48];
    HksObj_141a56140* top;
};

extern "C" {
HksObj_141a56140 __fastcall FUN_141a0ac90(lua_State_141a56140* s, const char* str, size_t len, uint32_t hash);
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

// Hashes and interns a length-delimited string and pushes it onto the Lua stack.
// src: PC_PDB_2019 0x141a56140
void lua_pushlstring_forceinlined(lua_State_141a56140* s, const char* str, size_t len) {
    HksObj_141a56140 obj = FUN_141a0ac90(s, str, len, stringHash_inline(str, len));
    HksObj_141a56140* top = s->top;
    *top = obj;
    s->top = top + 1;
}

} // namespace hkbInternal
}   // namespace f4m_141a56140

// @f4 0x141a563e0
namespace f4m_141a563e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct StackValue
    {
        uint32_t type;
        uint8_t unknown004[4];
        float value;
        uint8_t unknown00c[4];
    };

    struct lua_State
    {
        uint8_t unknown000[0x48];
        StackValue* current;
    };
}

void FUN_141a563e0(hkbInternal::lua_State* state, float value)
{
    hkbInternal::StackValue* slot = state->current;
    slot->type = 3;
    slot->value = value;
    state->current = slot + 1;
}
}   // namespace f4m_141a563e0

// @f4 0x141a56400
namespace f4m_141a56400 {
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

    namespace hks
    {
        enum
        {
            TNIL = 0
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
    }

    struct lua_State
    {
        void* m_next;
        void* m_flags;
        void* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    void hksi_lua_pushlstring(lua_State* s, const char* str, size_t l);

    inline void hks_pushnil(lua_State* L)
    {
        HksObject* top = L->m_apistack.top;
        top->t = hks::TNIL;
        L->m_apistack.top = top + 1;
    }

    // Pushes the string (nil for a null pointer).
    // src: PC_PDB_2019 0x141a56400
    void lua_pushstring(lua_State* L, const char* s)
    {
        if (!s)
        {
            hks_pushnil(L);
        }
        else
        {
            hksi_lua_pushlstring(L, s, strlen(s));
        }
    }
}
}   // namespace f4m_141a56400

// @f4 0x141a56430
namespace f4m_141a56430 {
namespace hkbInternal
{
    struct lua_State;

    enum HksObjectType
    {
        TTHREAD = 8
    };

    struct HksObject
    {
        uint32_t t;
        union
        {
            void*      ptr;
            lua_State* thread;
        } v;
    };

    namespace hks
    {
        struct ChunkHeader
        {
            uint64_t m_next;
            uint64_t m_flags;
        };

        struct CallStack
        {
            uint64_t m_records;
            uint64_t m_lastrecord;
            uint64_t m_current;
            uint64_t m_current_lua_pc;
            uint64_t m_hook_return_addr;
            uint64_t m_hook_level;
        };

        struct ApiStack
        {
            HksObject* top;
            HksObject* base;
            HksObject* alloc_top;
            HksObject* bottom;
        };

        struct HksGlobal
        {
            uint64_t unk000;
            uint64_t unk008;
            uint64_t unk010;
            uint64_t unk018;
            uint64_t unk020;
            uint64_t unk028;
            uint64_t unk030;
            uint64_t unk038;
            uint64_t unk040;
            uint64_t unk048;
            uint64_t unk050;
            uint64_t unk058;
            uint64_t unk060;
            uint64_t unk068;
            uint64_t unk070;
            uint64_t unk078;
            uint64_t unk080;
            uint64_t unk088;
            uint64_t unk090;
            uint64_t unk098;
            uint64_t unk0A0;
            uint64_t unk0A8;
            uint64_t unk0B0;
            uint64_t unk0B8;
            uint64_t unk0C0;
            uint64_t unk0C8;
            uint64_t unk0D0;
            uint64_t unk0D8;
            uint64_t unk0E0;
            uint64_t unk0E8;
            uint64_t unk0F0;
            uint64_t unk0F8;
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
            lua_State* m_root;
        };
    }

    struct lua_State : public hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack  m_callStack;
        hks::ApiStack   m_apistack;
    };

    // Pushes the state itself as a thread value; returns whether it is the main thread.
    // src: PC_PDB_2019 0x141a56430
    int lua_pushthread(lua_State* s)
    {
        HksObject* top = s->m_apistack.top;
        top->v.thread = s;
        top->t = TTHREAD;
        int isMainThread = s->m_global->m_root == s;
        s->m_apistack.top = top + 1;
        return isMainThread;
    }
}
}   // namespace f4m_141a56430

// @f4 0x141a56460
namespace f4m_141a56460 {
void FUN_141a52cf0();

void FUN_141a56460(void)
{
    FUN_141a52cf0();
    return;
}
}   // namespace f4m_141a56460

// @f4 0x141a56470
namespace f4m_141a56470 {
void FUN_141a52da0();

void FUN_141a56470(void)
{
    FUN_141a52da0();
    return;
}
}   // namespace f4m_141a56470

// @f4 0x141a56480
namespace f4m_141a56480 {
void FUN_141a52f40();

void FUN_141a56480(void)
{
    FUN_141a52f40();
    return;
}
}   // namespace f4m_141a56480

// @f4 0x141a56490
namespace f4m_141a56490 {
void FUN_141a530b0();

void FUN_141a56490(void)
{
    FUN_141a530b0();
    return;
}
}   // namespace f4m_141a56490

// @f4 0x141a564a0
namespace f4m_141a564a0 {
void FUN_141a53220();

void FUN_141a564a0(void)
{
    FUN_141a53220();
    return;
}
}   // namespace f4m_141a564a0

// @f4 0x141a564b0
namespace f4m_141a564b0 {
void FUN_141a53430();

void FUN_141a564b0(void)
{
    FUN_141a53430();
    return;
}
}   // namespace f4m_141a564b0

// @f4 0x141a564c0
namespace f4m_141a564c0 {
namespace hkbInternal
{
struct hksInstruction;

union HksValue
{
    void* ptr;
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

class CallStack
{
public:
    struct ActivationRecord;
    ActivationRecord* m_records;
    ActivationRecord* m_lastrecord;
    ActivationRecord* m_current;
    const hksInstruction* m_current_lua_pc;
    const hksInstruction* m_hook_return_addr;
    int m_hook_level;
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

// Inferred helper name. A depth of one denotes the topmost value.
static inline int stackDepthAtIndex(lua_State* s, int index)
{
    if (index > 0)
        index = index - static_cast<int>(s->m_apistack.top - s->m_apistack.base) - 1;
    return -index;
}

// src: PC_PDB_2019 0x141a564c0
void lua_remove(lua_State* s, int index)
{
    HksObject* top = s->m_apistack.top;
    const int depth = stackDepthAtIndex(s, index);
    for (ptrdiff_t i = -depth; i < 0; ++i)
        top[i] = top[i + 1];
    s->m_apistack.top = top - 1;
}
}
}   // namespace f4m_141a564c0

// @f4 0x141a56530
namespace f4m_141a56530 {
void FUN_141a53550();

void FUN_141a56530(void)
{
    FUN_141a53550();
    return;
}
}   // namespace f4m_141a56530

// @f4 0x141a56540
namespace f4m_141a56540 {
void FUN_141a536b0();

void FUN_141a56540(void)
{
    FUN_141a536b0();
    return;
}
}   // namespace f4m_141a56540

// @f4 0x141a56550
namespace f4m_141a56550 {
void FUN_141a53780();

void FUN_141a56550(void)
{
    FUN_141a53780();
    return;
}
}   // namespace f4m_141a56550

// @f4 0x141a56560
namespace f4m_141a56560 {
void FUN_141a53850();

void FUN_141a56560(void)
{
    FUN_141a53850();
    return;
}
}   // namespace f4m_141a56560

// @f4 0x141a56570
namespace f4m_141a56570 {
void FUN_141a53930();

void FUN_141a56570(void)
{
    FUN_141a53930();
    return;
}
}   // namespace f4m_141a56570

// @f4 0x141a56580
namespace f4m_141a56580 {
struct Container_141a56580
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
    uint8_t* cursor;   
    uint8_t* end;      
};

void FUN_141a56580(Container_141a56580* container, int32_t count)
{
    if (count >= 0)
    {
        uint8_t* cursor = container->cursor;
        uint8_t* target = container->end + ((int64_t)count << 4);

        if (cursor < target)
        {
            do
            {
                *(uint32_t*)cursor = 0;
                cursor += 0x10;
            } while (cursor < target);
        }

        container->cursor = target;
    }
    else
    {
        container->cursor += (int64_t)(count + 1) << 4;
    }
}
}   // namespace f4m_141a56580

// @f4 0x141a565c0
namespace f4m_141a565c0 {
void FUN_141a53a50();

void FUN_141a565c0(void)
{
    FUN_141a53a50();
    return;
}
}   // namespace f4m_141a565c0

// @f4 0x141a565d0
namespace f4m_141a565d0 {
void FUN_141a53b20();

void FUN_141a565d0(void)
{
    FUN_141a53b20();
    return;
}
}   // namespace f4m_141a565d0

// @f4 0x141a565e0
namespace f4m_141a565e0 {
void FUN_141a53c20();

void FUN_141a565e0(void)
{
    FUN_141a53c20();
    return;
}
}   // namespace f4m_141a565e0

// @f4 0x141a565f0
namespace f4m_141a565f0 {
void FUN_141a53ce0();

void FUN_141a565f0(void)
{
    FUN_141a53ce0();
    return;
}
}   // namespace f4m_141a565f0

// @f4 0x141a56600
namespace f4m_141a56600 {
void FUN_141a53da0();

void FUN_141a56600(void)
{
    FUN_141a53da0();
    return;
}
}   // namespace f4m_141a56600

// @f4 0x141a56610
namespace f4m_141a56610 {
void FUN_141a53e60();

void FUN_141a56610(void)
{
    FUN_141a53e60();
    return;
}
}   // namespace f4m_141a56610

// @f4 0x141a56620
namespace f4m_141a56620 {
void FUN_141a53f30();

void FUN_141a56620(void)
{
    FUN_141a53f30();
    return;
}
}   // namespace f4m_141a56620

// @f4 0x141a56630
namespace f4m_141a56630 {
void FUN_141a53ff0();

void FUN_141a56630(void)
{
    FUN_141a53ff0();
    return;
}
}   // namespace f4m_141a56630

// @f4 0x141a56640
namespace f4m_141a56640 {
void FUN_141a540c0();

void FUN_141a56640(void)
{
    FUN_141a540c0();
    return;
}
}   // namespace f4m_141a56640

// @f4 0x141a56650
namespace f4m_141a56650 {
struct Container_141a56650
{
    uint8_t unk00[0x48];
    uint8_t* end;                
};

void FUN_141a56650(Container_141a56650* dest, Container_141a56650* src, int count)
{
    if (dest == src)
        return;

    uint8_t* destEnd = dest->end;
    uint8_t* srcEnd = src->end;
    int64_t n = count;
    uint64_t bytes = (uint64_t)n << 4;

    uint8_t* source = destEnd - bytes;
    uint8_t* target = srcEnd;

    for (int64_t i = n; i != 0; --i)
    {
        *(uint64_t*)target = *(uint64_t*)source;
        *(uint64_t*)(target + 8) = *(uint64_t*)(source + 8);
        source += 0x10;
        target += 0x10;
    }

    src->end += bytes;
    dest->end -= bytes;
}
}   // namespace f4m_141a56650

// @f4 0x141a566b0
namespace f4m_141a566b0 {
struct TaggedValue_141a566b0 {
    uint32_t tag;      
    uint32_t unk04;
    uint64_t value;    
};

uint64_t FUN_141a566b0(const TaggedValue_141a566b0* tagged)
{
    uint32_t kind = tagged->tag & 0xf;
    if (kind == 0)
        return 0;
    if (kind == 0xc)
        return tagged->value | 1;
    return tagged->value;
}
}   // namespace f4m_141a566b0

// @f4 0x141a566d0
namespace f4m_141a566d0 {
namespace hkbInternal {

struct cclosure;

namespace hks {

struct ResumeData_CClosure {
    uint64_t pad;           // src: reasoned
    cclosure* closure;
    void* extra;
};

struct VisitData {
    uint64_t zero;          // src: reasoned
    ResumeData_CClosure entry;
};



union ResumeData_Entry {
    ResumeData_CClosure CClosure;
    char size[32];
};

class GarbageCollector {
public:
    void markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount);

private:
    void FUN_141a088d0(cclosure* closure, VisitData* visitData, uint64_t depthCount);   // src: PDB
};

// src: PC_PDB_2019 0x141a566d0
void GarbageCollector::markClosure_resume(ResumeData_Entry* resumeState, uint64_t depthCount)
{
    VisitData visitData;
    visitData.zero = 0;
    visitData.entry = resumeState->CClosure;
    FUN_141a088d0(resumeState->CClosure.closure, &visitData, depthCount);
}

}
}
}   // namespace f4m_141a566d0

// @f4 0x141a56710
namespace f4m_141a56710 {
namespace hkbInternal {

struct HksClosure;

namespace hks {

struct ResumeData_Closure {
    uint64_t pad;           // src: reasoned
    HksClosure* closure;
    void* extra;
};

struct VisitData {
    uint64_t zero;          // src: reasoned
    ResumeData_Closure entry;
};



union ResumeData_Entry {
    ResumeData_Closure Closure;
    char size[32];
};

class GarbageCollector {
public:
    void FUN_141a56710(ResumeData_Entry* resumeState, uint64_t depthCount);

private:
    void FUN_141a08fb0(HksClosure* closure, VisitData* visitData, uint64_t depthCount);   // src: PDB
};

// src: PC_PDB_2019 0x141a566d0
void GarbageCollector::FUN_141a56710(ResumeData_Entry* resumeState, uint64_t depthCount)
{
    VisitData visitData;
    visitData.zero = 0;
    visitData.entry = resumeState->Closure;
    FUN_141a08fb0(resumeState->Closure.closure, &visitData, depthCount);
}

}
}
}   // namespace f4m_141a56710

// @f4 0x141a56750
namespace f4m_141a56750 {
namespace hkbInternal
{
struct lua_State;

namespace hks
{
struct VisitData_Header;
struct UpValue;

struct StateResumeData
{
    int type;
    lua_State* state;
    int phase;
    UpValue* nextUpvalue;
};

union ResumeData_Entry
{
    StateResumeData state;
};

struct VisitData_State
{
    VisitData_Header* parent;
    StateResumeData resume;
};

class GarbageCollector
{
    void markState_resume(ResumeData_Entry* entry, size_t depth);
    void markState_common(lua_State* state, VisitData_State* visit, size_t depth);
};

void GarbageCollector::markState_resume(ResumeData_Entry* entry, size_t depth)
{
    VisitData_State visit = {nullptr, entry->state};
    markState_common(entry->state.state, &visit, depth);
}
}
}
}   // namespace f4m_141a56750

// @f4 0x141a567a0
namespace f4m_141a567a0 {
namespace hkbInternal
{
    union HksValue
    {
        void* ptr;
        float number;
        int boolean;
    };

    // Value slot of the Havok Script VM: type tag (low 4 bits) + payload.
    struct HksObject
    {
        unsigned int t;
        HksValue v;
    };

    struct lua_State;

    namespace hks
    {
        class StructInst;

        struct ResumeData_StructInst
        {
            size_t m_slot;
            StructInst* m_inst;
            size_t m_depth;
        };

        union ResumeData_Entry
        {
            ResumeData_StructInst StructInst;
            void* m_raw[4];
        };

        struct VisitData_StructInst
        {
            void* m_parent;
            ResumeData_StructInst m_resume;
        };

        class GarbageCollector
        {
        public:
            void markStruct_resume(ResumeData_Entry* resumeState, size_t depthCount);

        private:
            void markStruct_common(StructInst* inst, VisitData_StructInst* visitData, size_t depthCount);
        };

        // Resumes marking a struct instance from its saved traversal state.
        // src: PC_PDB_2019 0x141a567a0
        void GarbageCollector::markStruct_resume(ResumeData_Entry* resumeState, size_t depthCount)
        {
            VisitData_StructInst visit;
            visit.m_parent = 0;
            visit.m_resume = resumeState->StructInst;
            markStruct_common(resumeState->StructInst.m_inst, &visit, depthCount);
        }
    }
}
}   // namespace f4m_141a567a0

// @f4 0x141a567e0
namespace f4m_141a567e0 {
namespace hkbInternal
{
namespace hks
{
    struct HashTable;
    struct ResumeData_Table
    {
        void* continuation;
        HashTable* table;
        unsigned __int64 arrayCursor;
        int weak;
        unsigned int hashCursor;
    };
    union ResumeData_Entry
    {
        ResumeData_Table HashTable;
    };
    struct VisitData_Table
    {
        VisitData_Table* previous;
        ResumeData_Entry resume;
    };
    class GarbageCollector
    {
        void markTable_resume(ResumeData_Entry* resumeState, unsigned __int64 depthCount);
        void markTable_common(HashTable* table, VisitData_Table* visitData, unsigned __int64 depthCount);
        void markWeakTable(HashTable* table, VisitData_Table* visitData, unsigned __int64 depthCount);
    };

    // src: PC_PDB_2019 0x141a567e0
    void GarbageCollector::markTable_resume(ResumeData_Entry* resumeState, unsigned __int64 depthCount)
    {
        VisitData_Table visitData;
        visitData.previous = 0;
        visitData.resume = *resumeState;
        HashTable* table = resumeState->HashTable.table;
        if (resumeState->HashTable.weak)
            markWeakTable(table, &visitData, depthCount - 1);
        else
            markTable_common(table, &visitData, depthCount);
    }
}
}
}   // namespace f4m_141a567e0

// @f4 0x141a56870
namespace f4m_141a56870 {
extern void FUN_141a08590(uint64_t, uint64_t, uint64_t, uint64_t);

void FUN_141a56870(uint64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint64_t frame28[3];

  frame28[1] = *argument2;
  frame28[2] = argument2[1];
  frame28[0] = 0;
  FUN_141a08590((uint64_t)(argument1), (uint64_t)(frame28[2]), (uint64_t)(frame28), (uint64_t)(argument3));
  return;
}
}   // namespace f4m_141a56870
