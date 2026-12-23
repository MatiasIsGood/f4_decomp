// src/f4staging/f4blk_141a40000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x141a41160
namespace f4m_141a41160 {
// Normalises a [start, end] index pair against a length (negative indices count from the end), clamping start >= 1 and end < length.
void FUN_141a41160(int* piStart, int* piEnd, int iLength) {
    if (*piStart < 0)
        *piStart += iLength;
    if (*piEnd < 0)
        *piEnd += iLength;
    if (*piStart < 1)
        *piStart = 1;
    if (*piEnd >= iLength)
        *piEnd = iLength - 1;
}
}   // namespace f4m_141a41160

// @f4 0x141a411a0
namespace f4m_141a411a0 {
namespace hkbInternal
{
    enum HksObjectType
    {
        HKS_TNUMBER = 3
    };

    union HksValue
    {
        void* pointer;
        float number;
    };

    struct HksObject
    {
        HksObjectType type;
        HksValue value;
    };

    struct hksInstruction;

    namespace hks
    {
        struct GenericChunkHeader
        {
            size_t m_flags;
        };

        struct ChunkHeader : GenericChunkHeader
        {
            ChunkHeader* m_next;
        };

        struct HksGlobal;

        struct CallStack
        {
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
        };
    }

    struct lua_State : hks::ChunkHeader
    {
        hks::HksGlobal* m_global;
        hks::CallStack m_callStack;
        hks::ApiStack m_apistack;
    };

    const char* luaL_checklstring(lua_State* s, int index, size_t* length);
    int luaL_optinteger(lua_State* s, int index, int fallback);
    void FUN_141a0f830(lua_State* s, int count, const char* message);

    namespace hks
    {
        // adjust_index only reads and writes the two indexes it is given.
        // Q14: noalias lets the caller keep the two locals in memory between the calls, as the original does.
        __declspec(noalias) void FUN_141a41160(int& first, int& last, int limit);

        inline void pushinteger(lua_State* s, int v)
        {
            HksObject* top = s->m_apistack.top;
            top->type = HKS_TNUMBER;
            top->value.number = static_cast<float>(v);
            s->m_apistack.top = top + 1;
        }

        // src: PC_PDB_2019 0x141a411a0
        int string_byte(lua_State* s)
        {
            int j;
            size_t len = 0;
            const char* str = luaL_checklstring(s, 1, &len);
            int i = luaL_optinteger(s, 2, 1);
            j = luaL_optinteger(s, 3, i);
            FUN_141a41160(i, j, static_cast<int>(len) + 1);
            const ptrdiff_t first = i;
            if (j >= static_cast<int>(first))
            {
                const int count = j - static_cast<int>(first) + 1;
                FUN_141a0f830(s, count, nullptr);
                // Q14: the loop is entered only while the start index has not passed the end index.
                if (static_cast<int>(first) <= j)
                {
                    const char* cursor = str + (first - 1);
                    ptrdiff_t remaining = count;
                    do
                    {
                        pushinteger(s, static_cast<unsigned char>(*cursor++));
                    } while (--remaining != 0);
                }
                return count;
            }
            return 0;
        }
    }
}
}   // namespace f4m_141a411a0

// @f4 0x141a41290
namespace f4m_141a41290 {
struct Owner_141a41290
{
    uint8_t unk00[0x48];
    uint8_t* begin;                 
    uint8_t* end;                   
};

struct Local_141a41290
{
    uint8_t data[0x220];
};

void FUN_141a0f540(Owner_141a41290* owner, Local_141a41290* local);
bool FUN_141a0f620(Owner_141a41290* owner, int index);
void FUN_141a0f160(Local_141a41290* local, uint8_t value);
void FUN_141a10190(Local_141a41290* local);

int FUN_141a41290(Owner_141a41290* owner)
{
    int count = (int)((owner->begin - owner->end) >> 4);
    Local_141a41290 local;
    FUN_141a0f540(owner, &local);

    for (int index = 1; index <= count; ++index)
    {
        bool value = FUN_141a0f620(owner, index);
        FUN_141a0f160(&local, value);
    }

    FUN_141a10190(&local);
    return 1;
}
}   // namespace f4m_141a41290

// @f4 0x141a41310
namespace f4m_141a41310 {
namespace hkbInternal {

struct lua_State;

struct luaL_Buffer {
    char data[0x218];
};

namespace hks {

extern "C" const char* FUN_141a0f680(lua_State* L, int idx, unsigned __int64* len);
extern "C" unsigned int FUN_141a0f620(lua_State* L, int idx);
extern "C" void FUN_141a0f540(lua_State* L, luaL_Buffer* B);
extern "C" void FUN_141a0f1c0(luaL_Buffer* B, const char* s, unsigned __int64 len);
extern "C" void FUN_141a10190(luaL_Buffer* B);

// src: PC_PDB_2019 0x141a41310
__int64 string_rep(lua_State* s)
{
    luaL_Buffer b;
    unsigned __int64 len = 0;
    const char* str = FUN_141a0f680(s, 1, &len);
    unsigned int repeat = FUN_141a0f620(s, 2);
    FUN_141a0f540(s, &b);
    if ((int)repeat > 0)
    {
        __int64 i = repeat;
        unsigned __int64 n = len;
        do
        {
            FUN_141a0f1c0(&b, str, n);
            --i;
        }
        while (i != 0);
    }
    FUN_141a10190(&b);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a41310

// @f4 0x141a413b0
namespace f4m_141a413b0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace hkbInternal
{
    struct lua_State;
    char const * luaL_checklstring(lua_State *state, int index, uint64_t *length);
}

struct Writer
{
    uint32_t unknown000;
    uint8_t unknown004[4];
    float unknown008;
    uint8_t unknown00c[4];
};

struct Object
{
    uint8_t unknown000[0x48];
    Writer* writer;
};

int FUN_141a413b0(hkbInternal::lua_State* state)
{
    Object* object = (Object*)state;
    uint64_t length = 0;
    hkbInternal::luaL_checklstring(state, 1, &length);
    Writer* writer = object->writer;
    float value = (float)(int32_t)length;
    writer->unknown000 = 3;
    writer->unknown008 = value;
    object->writer = writer + 1;
    return 1;
}
}   // namespace f4m_141a413b0

// @f4 0x141a41410
namespace f4m_141a41410 {
extern const char DAT_142c4bb83[];   // ""

namespace hkbInternal
{
struct HksObject
{
    unsigned int t;
    void* v;
};

struct lua_State
{
    unsigned char m_header[0x48];
    HksObject* top;
    HksObject* base;
};

const char* luaL_checklstring(lua_State* s, int narg, size_t* len);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_optinteger(lua_State* s, int narg, int def);
void hksi_lua_pushlstring(lua_State* s, const char* str, size_t len);

namespace hks
{
// hkbInternal::hks: clamps a 1-based [start, end] substring range to a string of length - 1 characters (0x141a41160)
void FUN_141a41160(int* start, int* end, int length);

inline void settop(lua_State* s, int idx)
{
    HksObject* newTop = s->base + idx;
    for (HksObject* o = s->top; o < newTop; ++o)
        o->t = 0;
    s->top = newTop;
}

// src: PC_PDB_2019 0x141a41410
int string_sub(lua_State* s)
{
    const char* str;
    size_t length;
    // Q14: Reuse the string-length slot for the end index after reading the length.
    union {
        size_t stringLength;
        int end;
    } range;
    // Q14: The original start index occupies the low word of an eight-byte stack slot.
    union { int start; size_t indexStorage; };
    {
        range.stringLength = 0;
        str = luaL_checklstring(s, 1, &range.stringLength);
        start = luaL_checkinteger(s, 2);
        length = range.stringLength;
    }
    range.end = luaL_optinteger(s, 3, static_cast<int>(length));
    settop(s, 1);
    FUN_141a41160(&start, &range.end, static_cast<int>(length) + 1);
    if (range.end >= start)
        hksi_lua_pushlstring(s, str + start - 1, range.end - start + 1);
    else
        hksi_lua_pushlstring(s, DAT_142c4bb83, 0);
    return 1;
}
}
}
}   // namespace f4m_141a41410

// @f4 0x141a414e0
namespace f4m_141a414e0 {
void* FUN_141a0f160(void*, int);
void* FUN_141a0f540(void*, void*);
void* FUN_141a0f680(void*, int, void*);
void* FUN_141a10190(void*);

int FUN_141a414e0(void* apArg1, void* apArg2)
{
    void* tmp;
    unsigned char tmp2[544];
    tmp = 0;
    void* result = FUN_141a0f680(apArg1, 0 + 1, &tmp);
    FUN_141a0f540(apArg1, tmp2);
    __int64 value7 = 0;
    void* value8 = tmp;
    if (tmp != 0)
    {
        void* value3 = tmp;
        __int64 cur = 0;
        do
        {
            int result3 = ((int (*)(int))apArg2)(((signed char*)result)[cur]);
            FUN_141a0f160(tmp2, result3);
            cur = cur + 1;
        } while (((unsigned __int64)(cur)) < (unsigned __int64)value3);
        value7 = cur;
        value8 = value3;
    }
    FUN_141a10190(tmp2);
    return 1;
}
}   // namespace f4m_141a414e0

// @f4 0x141a41580
namespace f4m_141a41580 {
// Same code as 0x140011710 (matched). Original name unknown.
extern void (*DAT_142c17fc0)(void);

void FUN_141a41580(void)
{
    DAT_142c17fc0();
    return;
}
}   // namespace f4m_141a41580

// @f4 0x141a41590
namespace f4m_141a41590 {
void FUN_141a414e0(void*, void (*)());
void FUN_141a41580();

void FUN_141a41590(void* apArg1)
{
    FUN_141a414e0(apArg1, FUN_141a41580);
}
}   // namespace f4m_141a41590

// @f4 0x141a415b0
namespace f4m_141a415b0 {
extern void (*DAT_142c17fd0)(void);

void FUN_141a415b0(void)
{
    DAT_142c17fd0();
    return;
}
}   // namespace f4m_141a415b0

// @f4 0x141a415c0
namespace f4m_141a415c0 {
void FUN_141a414e0(void*, void (*)());
void FUN_141a415b0();

void FUN_141a415c0(void* apArg1)
{
    FUN_141a414e0(apArg1, FUN_141a415b0);
}
}   // namespace f4m_141a415c0

// @f4 0x141a415e0
namespace f4m_141a415e0 {
struct HksLuaState;
struct HksLuaBuffer {
    char data[0x220];
};

extern "C" const char* FUN_141a0f680(HksLuaState* L, int arg, uint64_t* len);
extern "C" void FUN_141a0f540(HksLuaState* L, HksLuaBuffer* B);
extern "C" void FUN_141a0f160(HksLuaBuffer* B, char c);
extern "C" int FUN_141a10190(HksLuaBuffer* B);

namespace hkbInternal {
namespace hks {

// src: PC_PDB_2019 0x141a415e0
int string_reverse(HksLuaState* s)
{
    uint64_t len = 0;
    HksLuaBuffer b;
    const char* str = FUN_141a0f680(s, 1, &len);
    FUN_141a0f540(s, &b);
    const char* p = str + len - 1;
    if (p >= str) {
        do {
            FUN_141a0f160(&b, *p);
            --p;
        } while (p >= str);
    }
    FUN_141a10190(&b);
    return 1;
}

}
}
}   // namespace f4m_141a415e0

// @f4 0x141a41670
namespace f4m_141a41670 {
void FUN_141a0f1c0(void*, void*, void*, void*);

int FUN_141a41670(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    FUN_141a0f1c0(apArg4, apArg2, apArg3, apArg4);
    return 0;
}
}   // namespace f4m_141a41670

// @f4 0x141a41690
namespace f4m_141a41690 {
struct Local_141a41290;
struct Owner_141a41290;
struct Owner_141a41730;

struct Slot_141a41690 {
    uint32_t value;                  
    uint8_t unk04[0x0c];             
};

struct Context_141a41690 {
    uint8_t unk00[0x48];             
    Slot_141a41690* current;         
    Slot_141a41690* last;            
};

struct Local_141a41690 {
    uint8_t data[0x220];             
};

extern char DAT_141a41670[];
extern const char DAT_142dfbda0[];
void FUN_141a0f870(Owner_141a41730*,int,int);
void FUN_141a0f540(Owner_141a41290*,Local_141a41290*);
int FUN_141a03310(Context_141a41690* ctx, const void* callback, Local_141a41690* local);
int FUN_141a0f9b0(Context_141a41690* ctx, const char* message);
void FUN_141a10190(Local_141a41290*);

int FUN_141a41690(Context_141a41690* ctx)
{
    int count = 1;
    FUN_141a0f870((Owner_141a41730*)ctx, count, count + 5);

    Slot_141a41690* last = ctx->last;
    Slot_141a41690* slot = ctx->current;
    Slot_141a41690* end = last + 1;
    while (slot < end) {
        slot->value = 0;
        ++slot;
    }
    ctx->current = end;

    Local_141a41690 local;
    FUN_141a0f540((Owner_141a41290*)ctx, (Local_141a41290*)&local);
    if (FUN_141a03310(ctx, DAT_141a41670, &local))
        return FUN_141a0f9b0(ctx, DAT_142dfbda0);
    FUN_141a10190((Local_141a41290*)&local);
    return 1;
}
}   // namespace f4m_141a41690

// @f4 0x141a41730
namespace f4m_141a41730 {
struct Object_141a41730 {
    uint32_t kind;      
    uint32_t unk04;     
    uint64_t unk08;     
    uint64_t unk10;     
    uint64_t unk18;     
    uint64_t unk20;     
    uint64_t unk28;     
    uint64_t unk30;     
    uint64_t unk38;     
    uint64_t unk40;     
};

struct Owner_141a41730 {
    uint64_t unk00;      
    uint64_t unk08;      
    uint64_t unk10;      
    uint64_t unk18;      
    uint64_t unk20;      
    uint64_t unk28;      
    uint64_t unk30;      
    uint64_t unk38;      
    uint64_t unk40;      
    Object_141a41730* end;       
    Object_141a41730* current;   
};

void FUN_141a0f5e0(Owner_141a41730* owner, int mode);
void FUN_141a10a50(Owner_141a41730* owner, uint32_t flags);
void FUN_141a0f870(Owner_141a41730* owner, int count, int total);

int FUN_141a41730(Owner_141a41730* owner)
{
    int mode = 1;
    FUN_141a0f5e0(owner, mode);

    Object_141a41730* current = owner->current;
    if (current < owner->end)
    {
        uint32_t flags = current->kind & 0xf;
        if (flags == 0xc)
        {
            FUN_141a10a50(owner, flags);
            return 1;
        }
    }

    int count = 1;
    FUN_141a0f870(owner, count, count + 4);
    return 1;
}
}   // namespace f4m_141a41730

// @f4 0x141a41790
namespace f4m_141a41790 {
extern void FUN_141a0f870(uint64_t, uint64_t, uint64_t);

uint64_t FUN_141a41790(int64_t argument1)
{
  FUN_141a0f870((uint64_t)(argument1), (uint64_t)(1), (uint64_t)(0xc));
  *(uint64_t *)(*(int64_t *)(argument1 + 0x50) + 8) =
       *(uint64_t *)
        (*(int64_t *)(*(int64_t *)(*(int64_t *)(argument1 + 0x50) + 8) + 0x18) + 0x18);
  **(uint32_t **)(argument1 + 0x50) = 4;
  return 1;
}
}   // namespace f4m_141a41790

// @f4 0x141a417e0
namespace f4m_141a417e0 {
namespace hkbInternal {

struct lua_State;

namespace hks {
class InternString;
class StructProto;
namespace StructUtil {
const StructProto* findProto(lua_State* s, InternString* name);
}
} // namespace hks

const char* luaL_checklstring(lua_State* s, int narg, unsigned __int64* len);

enum HksObjectType {
    TBOOLEAN = 1
};

union HksValue {
    hks::InternString* str;
    int boolean;
    void* ptr;
};

struct HksObject {
    unsigned int t;
    HksValue v;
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
    void* m_chunkHeaderNext;
    void* m_chunkHeaderSize;
    void* m_global;
    void* m_callStackRecords;
    void* m_callStackLastRecord;
    void* m_callStackCurrent;
    void* m_callStackCurrentLuaPc;
    void* m_callStackHookReturnAddr;
    void* m_callStackHookLevel;
    hks::ApiStack m_apistack;
};

namespace hks {

int struct_isdefined(lua_State* s);

// src: PC_PDB_2019 0x141a417e0
int struct_isdefined(lua_State* s) {
    luaL_checklstring(s, 1, 0);
    HksObject* base = s->m_apistack.base;
    hks::InternString* name = base->v.str;
    bool defined = StructUtil::findProto(s, name) != 0;
    HksObject* top = s->m_apistack.top;
    top->t = TBOOLEAN;
    top->v.boolean = defined ? 1 : 0;
    s->m_apistack.top = top + 1;
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a417e0

// @f4 0x141a41840
namespace f4m_141a41840 {
namespace hkbInternal
{
    namespace hks
    {
        class InternString
        {
        public:
            uint64_t m_lengthbits;
            uint32_t m_hash;
            uint32_t m_refCount;
            uint32_t m_flags;
            char m_data[1];
        };

        struct StructSlot
        {
            InternString* m_name;
            uint16_t m_structId;
            uint8_t m_type;
            uint8_t m_pad0b;
            uint32_t m_inherited;
            uint32_t m_location;
            uint32_t m_pad14;
        };

        class StructProto
        {
        public:
            uint64_t m_numSlots;
            uint32_t m_hasMeta;
            uint32_t m_isProxy;
            uint32_t m_pad10;
            uint16_t m_vmid;
            uint16_t m_pad16;
            InternString* m_name;
            StructSlot m_slots[1];

            const StructSlot& MetaSlot() const { return m_slots[1]; }
        };
    }

    struct HksObject
    {
        int32_t t;
        int32_t pad04;
        union
        {
            void* ptr;
            float number;
            int32_t boolean;
            hks::InternString* str;
        } v;
    };

    struct lua_State
    {
        uint8_t m_header[0x48];
        HksObject* m_top;
        HksObject* m_base;
    };
}

using hkbInternal::lua_State;
using hkbInternal::HksObject;
using hkbInternal::hks::InternString;
using hkbInternal::hks::StructProto;
using hkbInternal::hks::StructSlot;

const char* FUN_141a0f680(lua_State* s, int index, size_t* length);
const StructProto* FUN_141a0dea0(lua_State* s, InternString* name);
const StructProto* FUN_141a0df00(lua_State* s, unsigned int id);
int FUN_141a0f9b0(lua_State* s, const char* format, ...);
void FUN_141a03300(lua_State* s, int narray, int nrec);
void FUN_141a032e0(lua_State* s, int n);
void FUN_141a52750(lua_State* s, const char* str, size_t length);
void FUN_141a53780(lua_State* s, int index, const char* key);
void FUN_141a0b830(lua_State* s, const HksObject* table, const HksObject* key, const HksObject* value);

extern const char* DAT_14383b5e0[];

namespace
{
    inline const char* getstr(const InternString* str)
    {
        return str->m_data;
    }

    inline void pushnil(lua_State* s)
    {
        HksObject* top = s->m_top;
        top->t = 0;
        s->m_top = top + 1;
    }

    inline void pushstring(lua_State* s, const char* str)
    {
        if (str == 0)
            pushnil(s);
        else
            FUN_141a52750(s, str, strlen(str));
    }

    inline void pushboolean(lua_State* s, int value)
    {
        HksObject* top = s->m_top;
        top->v.boolean = value != 0;
        top->t = 1;
        s->m_top = top + 1;
    }

    inline void removeAt(lua_State* s, int index)
    {
        HksObject* top = s->m_top;
        for (int i = index; i < 0; ++i)
            top[i] = top[i + 1];
        s->m_top = top - 1;
    }
}

namespace hkbInternal
{
    namespace hks
    {
        // src: PC_PDB_2019 0x141a41840
        // Builds a table describing a registered structure: name, proxy flag, vm id, meta type and slot types.
        int struct_describe(lua_State* s)
        {
            FUN_141a0f680(s, 1, 0);
            const StructProto* proto = FUN_141a0dea0(s, s->m_base->v.str);
            if (proto == 0)
                return FUN_141a0f9b0(s, "Structure '%s' is not defined.", getstr(s->m_base->v.str));

            FUN_141a03300(s, 0, 0);
            pushstring(s, getstr(proto->m_name));
            FUN_141a53780(s, 2, "__name");
            if (proto->m_isProxy != 0)
            {
                pushboolean(s, 1);
                FUN_141a53780(s, 2, "__proxytable");
            }
            {
                HksObject* top = s->m_top;
                top->v.number = (float)proto->m_vmid;
                top->t = 3;
                s->m_top = top + 1;
            }
            FUN_141a53780(s, 2, "__vmid");
            if (proto->m_hasMeta != 0)
            {
                uint8_t metaType = proto->MetaSlot().m_type;
                if (metaType == 12)
                {
                    FUN_141a52750(s, "structure ", 10);
                    pushstring(s, getstr(FUN_141a0df00(s, proto->MetaSlot().m_structId)->m_name));
                    FUN_141a032e0(s, 2);
                }
                else if (metaType == 5)
                    pushstring(s, "table");
                else
                    pushstring(s, "object");
                FUN_141a53780(s, 2, "__meta");
            }

            for (unsigned int i = 0; i < proto->m_numSlots; ++i)
            {
                const StructSlot& slot = proto->m_slots[i];
                if (slot.m_inherited == 0)
                {
                    pushstring(s, getstr(slot.m_name));
                    uint8_t type = slot.m_type;
                    if (type == 12)
                    {
                        FUN_141a52750(s, "structure ", 10);
                        pushstring(s, getstr(FUN_141a0df00(s, slot.m_structId)->m_name));
                        FUN_141a032e0(s, 2);
                    }
                    else if (type == 0)
                        pushstring(s, "object");
                    else
                        pushstring(s, DAT_14383b5e0[type]);
                    FUN_141a0b830(s, s->m_base + 1, s->m_top - 2, s->m_top - 1);
                    s->m_top -= 2;
                }
            }

            removeAt(s, -(int)(s->m_top - s->m_base));
            return 1;
        }
    }
}
}   // namespace f4m_141a41840

// @f4 0x141a41bd0
namespace f4m_141a41bd0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

namespace hkbInternal {
namespace hks {
struct InternString
{
    uint8_t pad0[0x14];
    char m_data[1];
};
}

struct HksObject
{
    unsigned int t;
    hks::InternString* v; // HksValue
};

namespace hks {
struct ApiStack
{
    HksObject* top;
    HksObject* base;
};
}

struct lua_State
{
    uint8_t pad0[0x48];
    hks::ApiStack m_apistack;
};
}

void* FUN_141a05a60(hkbInternal::lua_State*, void*);
void* FUN_141a0dea0(hkbInternal::lua_State*, hkbInternal::hks::InternString*);
void* FUN_141a0f680(hkbInternal::lua_State*, int, unsigned __int64*);
int FUN_141a0f9b0(hkbInternal::lua_State*, const char*, ...);

namespace hkbInternal {
namespace hks {
// src: PC_PDB_2019 0x141a41bd0
int struct_create(lua_State* s)
{
    FUN_141a0f680(s, 1, 0);
    void* proto = FUN_141a0dea0(s, s->m_apistack.base->v);
    if (proto == 0)
    {
        return FUN_141a0f9b0(s, "Structure '%s' is not defined.", s->m_apistack.base->v->m_data);
    }
    FUN_141a05a60(s, proto);
    return 1;
}
}
}
}   // namespace f4m_141a41bd0

// @f4 0x141a41c40
namespace f4m_141a41c40 {
namespace hkbInternal {

struct HksObject {
    int type;
    char pad[0xc];
};

struct lua_State {
    char pad[0x48];
    HksObject* top;
    HksObject* base;
};

struct luaL_Buffer {
    char storage[0x220];
};

void hksL_checktable(lua_State*, int);
const char* luaL_optlstring(lua_State*, int, const char*, size_t*);
int luaL_optinteger(lua_State*, int, int);
size_t hks_obj_objlen(lua_State*, const HksObject*);
void hks_obj_rawgeti(lua_State*, const HksObject*, int, HksObject*);
void luaL_buffinit(lua_State*, luaL_Buffer*);
void luaL_addlstring(luaL_Buffer*, const char*, size_t);

extern "C" {
void FUN_141a0f2a0(luaL_Buffer*);
void FUN_141a10190(luaL_Buffer*);
}

namespace hks {

// src: PC_PDB_2019 0x141a41c40
int table_concat(lua_State* s)
{
    hksL_checktable(s, 1);
    size_t len = 0;
    const char* sep = luaL_optlstring(s, 2, "", &len);
    int b = luaL_optinteger(s, 3, 1);
    size_t n = 0;
    if (s->base < s->top)
        n = hks_obj_objlen(s, s->base);
    int e = luaL_optinteger(s, 4, (int)n);
    luaL_Buffer buf;
    luaL_buffinit(s, &buf);
    if (b <= e) {
        size_t seplen = len;
        for (; b <= e; ++b) {
            HksObject* top = s->top;
            hks_obj_rawgeti(s, s->base, b, top);
            s->top = top + 1;
            FUN_141a0f2a0(&buf);
            if (b < e)
                luaL_addlstring(&buf, sep, seplen);
        }
    }
    FUN_141a10190(&buf);
    return 1;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a41c40

// @f4 0x141a41d60
namespace f4m_141a41d60 {
// Havok Script (hks) table library: foreach, as Lua 5.1's ltablib.c, with the hks stack inlines.
namespace hkbInternal
{
    struct HksObject
    {
        uint32_t t;
        uint32_t pad;
        union
        {
            void* v;
            float n;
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
        LUA_TNUMBER = 3,
        LUA_TTABLE = 5,
        LUA_TFUNCTION = 6
    };

    void lua_call(lua_State* L, int nargs, int nresults);
    void hks_obj_next(lua_State* L, const HksObject* t, HksObject* key, HksObject* value);

    __forceinline void hksi_lua_settop(lua_State* L, int idx)
    {
        HksObject* newtop = L->m_base + idx;
        for (HksObject* top = L->m_top; top < newtop; ++top)
            top->t = LUA_TNIL;
        L->m_top = newtop;
    }

    __forceinline void hksi_lua_pushnil(lua_State* L)
    {
        HksObject* top = L->m_top;
        top++->t = LUA_TNIL;
        L->m_top = top;
    }

    // the next key/value pair of the table at stack slot 1 after the key on top
    __forceinline int hksi_lua_next1(lua_State* L)
    {
        HksObject* top = L->m_top;
        hks_obj_next(L, L->m_base, top - 1, top);
        L->m_top = top + 1;
        if ((top[-1].t & 0xf) == LUA_TNIL)
        {
            L->m_top -= 2;
            return 0;
        }
        return 1;
    }


    __forceinline void hksi_lua_pushvalue_pos(lua_State* L, int idx)
    {
        const HksObject* o = L->m_base + (idx - 1);
        HksObject* top = L->m_top;
        *top = *o;
        L->m_top = top + 1;
    }

    __forceinline void hksi_lua_pushvalue_neg(lua_State* L, int idx)
    {
        HksObject* top = L->m_top;
        *top = top[idx];
        L->m_top = top + 1;
    }
}

void FUN_141a0f870(hkbInternal::lua_State* L, int narg, int t);   // hkbInternal::luaL_checktype

// src: PC_PDB_2019 0x141a41d60
int FUN_141a41d60(hkbInternal::lua_State* L)   // foreach
{
    using namespace hkbInternal;
    FUN_141a0f870(L, 1, LUA_TTABLE);
    FUN_141a0f870(L, 2, LUA_TFUNCTION);
    hksi_lua_settop(L, 2);
    hksi_lua_pushnil(L);   // first key
    while (hksi_lua_next1(L))
    {
        hksi_lua_pushvalue_pos(L, 2);
        hksi_lua_pushvalue_neg(L, -3);   // key
        hksi_lua_pushvalue_neg(L, -3);   // value
        lua_call(L, 2, 1);
        const HksObject* r = L->m_top - 1;
        if (!(r >= L->m_base && (r->t & 0xf) == LUA_TNIL))
            return 1;
        L->m_top -= 2;   // remove value and result
    }
    return 0;
}
}   // namespace f4m_141a41d60

// @f4 0x141a41e90
namespace f4m_141a41e90 {
namespace hkbInternal {

// A script value: its type tag in the low four bits, then the value.
struct HksObject {
    uint32_t t;
    union {
        float n;
        void* p;
    } v;
};

enum { LUA_TNIL = 0, LUA_TNUMBER = 3, LUA_TTABLE = 5, LUA_TIFUNCTION = 6 };

struct lua_State {
    uint8_t stateData[0x48];
    HksObject* top;
    HksObject* base;
};

void FUN_141a0f870(lua_State* L, int narg, int t);  // luaL_checktype
size_t hks_obj_objlen(lua_State* L, const HksObject* o);
void hks_obj_rawgeti(lua_State* L, const HksObject* t, int n, HksObject* res);
void FUN_141a03200(lua_State* L, int nargs, int nresults);  // lua_call

namespace hks {

// The stack slot of a positive index.
inline HksObject* index2adr(lua_State* L, int idx) { return L->base + (idx - 1); }

// Sets the stack top to a negative index (the index's slot becomes the new top).
inline void settop(lua_State* L, int idx) { L->top += idx + 1; }

inline void pushvalue(lua_State* L, int idx)
{
    HksObject* top = L->top;
    *top = *index2adr(L, idx);
    L->top = top + 1;
}

inline void pushnumber(lua_State* L, float n)
{
    HksObject* top = L->top;
    top->t = LUA_TNUMBER;
    top->v.n = n;
    L->top = top + 1;
}

inline void rawgeti(lua_State* L, int idx, int n)
{
    HksObject* top = L->top;
    hks_obj_rawgeti(L, index2adr(L, idx), n, top);
    L->top = top + 1;
}

int table_foreachi(lua_State* L);

// table.foreachi: calls the function with each index and value of the array part until it returns a non-nil value.
// src: PC_PDB_2019 0x141a41e90
int table_foreachi(lua_State* L)
{
    FUN_141a0f870(L, 1, LUA_TTABLE);
    FUN_141a0f870(L, 2, LUA_TIFUNCTION);
    HksObject* newTop = L->base + 2;
    for (HksObject* o = L->top; o < newTop; ++o)
        o->t = LUA_TNIL;
    L->top = newTop;
    int n = 0;
    if (L->base < newTop)
        n = static_cast<int>(hks_obj_objlen(L, L->base));
    for (int i = 1; i <= n; ++i) {
        pushvalue(L, 2);
        pushnumber(L, static_cast<float>(i));
        rawgeti(L, 1, i);
        FUN_141a03200(L, 2, 1);
        HksObject* result = L->top - 1;
        if (result < L->base || (result->t & 0xf) != LUA_TNIL)
            return 1;
        settop(L, -2);
    }
    return 0;
}

} // namespace hks
} // namespace hkbInternal
}   // namespace f4m_141a41e90

// @f4 0x141a41fb0
namespace f4m_141a41fb0 {
// src: PC_PDB_2019 0x141a41fb0 hkbInternal::hks::table_insert
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
struct lua_State { char pad[0x48]; HksObject* m_top; HksObject* m_base; };
void hksL_checktable(lua_State* s, int narg);
unsigned long long hks_obj_objlen(lua_State* s, const HksObject* o);
void hks_obj_rawgeti(lua_State* s, const HksObject* t, int n, HksObject* out);
void hks_obj_rawseti(lua_State* s, const HksObject* t, int n, const HksObject* v);
int luaL_checkinteger(lua_State* s, int narg);
int luaL_error(lua_State* s, const char* fmt, ...);
namespace hks {
int FUN_141a41fb0(lua_State* s)
{
  int nargs = (int)(s->m_top - s->m_base);
  hksL_checktable(s, 1);
  int n;
  if (s->m_base >= s->m_top)
    n = 0;
  else
    n = (int)hks_obj_objlen(s, s->m_base);
  int pos;
  if (nargs == 2) {
    pos = n + 1;
  } else if (nargs > 2) {
    pos = luaL_checkinteger(s, 2);
    HksObject* newTop = s->m_base + 3;
    for (HksObject* p = s->m_top; p < newTop; p++) p->t = 0;
    s->m_top = newTop;
  } else {
    return luaL_error(s, "inserted value must be specified");
  }
  for (int i = n; i >= pos; i--) {
    HksObject* top = s->m_top;
    hks_obj_rawgeti(s, s->m_base, i, top);
    s->m_top = top + 1;
    hks_obj_rawseti(s, s->m_base, i + 1, s->m_top - 1);
    s->m_top--;
  }
  hks_obj_rawseti(s, s->m_base, pos, s->m_top - 1);
  s->m_top--;
  return 0;
}
}
}
}   // namespace f4m_141a41fb0
