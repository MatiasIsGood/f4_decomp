// src/f4staging/f4blk_141a40000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <string.h>

// @f4 0x141a46100
namespace f4m_141a46100 {
// src: PC_PDB_2019 0x141a46100
namespace hkbInternal {

struct lua_State;
struct hksInstruction { unsigned int code; };

namespace hks {
struct InternString
{
    void* pUnknown00;
    unsigned __int64 m_lengthbits;
    unsigned int m_hash;
    char m_data[4];
};
}

union HksValue
{
    float number;
    hks::InternString* str;
    void* ptr;
};

struct HksObject
{
    unsigned int t;
    HksValue v;
};

namespace hks {
struct ChunkHeader { void* pUnknown00; void* pUnknown08; };
struct HksGlobal;
struct CallStack
{
    void* pUnknown00; void* pUnknown08; void* pUnknown10; void* pUnknown18; void* pUnknown20; void* pUnknown28;
    void growApiStack(lua_State* s, int n);
};
struct ApiStack
{
    HksObject* top;
    HksObject* base;
    HksObject* alloc_top;
    HksObject* bottom;
};
enum Metamethod { TM_POW = 8 };
int stringToNumber(const char* s, unsigned __int64 len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod m, const char* op, const hksInstruction* PC);
struct OpcodePow {};
template <class Op> HksObject operator_outofline(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC);
}

struct lua_State : hks::ChunkHeader
{
    hks::HksGlobal* m_global;
    hks::CallStack m_callStack;
    hks::ApiStack m_apistack;
};

}

// operator symbol string for the power opcode ("^")
extern const char* DAT_14383b6f0;

namespace hkbInternal { namespace hks {

static __forceinline bool toNumber(const HksObject& o, float& out)
{
    unsigned int type = o.t & 0xf;
    if (type == 3) { out = o.v.number; return true; }
    if (type == 4)
    {
        InternString* str = o.v.str;
        float tmp;
        if (stringToNumber(str->m_data, str->m_lengthbits & 0x3fffffffffffffffULL, tmp) == 0)
            return false;
        out = tmp;
        return true;
    }
    return false;
}

template <>
HksObject operator_outofline<OpcodePow>(lua_State* s, HksObject left, HksObject right, const hksInstruction* PC)
{
    float a, b;
    if (toNumber(left, a) && toNumber(right, b))
    {
        HksObject r;
        r.v.number = powf(a, b);
        r.t = 3;
        return r;
    }
    if (s->m_apistack.top + 3 > s->m_apistack.alloc_top)
        s->m_callStack.growApiStack(s, 3);
    callBinaryHandler(s, &left, &right, TM_POW, DAT_14383b6f0, PC);
    HksObject* top = s->m_apistack.top;
    HksObject r = top[-1];
    s->m_apistack.top = top - 1;
    return r;
}

}}
}   // namespace f4m_141a46100

// @f4 0x141a46260
namespace f4m_141a46260 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 4
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* DAT_14383b6d0;

static __forceinline bool toNumber_141a46260(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a46260
hkbInternal::HksObject operator_outofline_141a46260(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber_141a46260(a, fa) && toNumber_141a46260(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = fa - fb;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, DAT_14383b6d0, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace f4m_141a46260

// @f4 0x141a463b0
namespace f4m_141a463b0 {
namespace hkbInternal {

struct hksInstruction;
struct lua_State;

struct HksString {
    uint64_t unk00;
    uint64_t lengthAndFlags;
    uint32_t unk10;
    char data[1];
};

struct HksObject {
    uint32_t t;
    uint32_t unk04;
    union {
        float number;
        HksString* str;
        uint64_t raw;
    } v;
};

namespace hks {

enum Metamethod {
    MM_OP = 11
};

struct CallStack {
    uint8_t unk00[0x30];
    HksObject* top;
    uint64_t unk38;
    HksObject* limit;

    void growApiStack(lua_State* s, int needed);
};

int stringToNumber(const char* str, size_t len, float& out);
void callBinaryHandler(lua_State* s, const HksObject* a, const HksObject* b, Metamethod mm, const char* name, const hksInstruction* pc);

}  // namespace hks

struct lua_State {
    uint8_t unk00[0x18];
    hks::CallStack callStack;
};

}  // namespace hkbInternal

extern "C" extern const char* DAT_14383b6f8;

static __forceinline bool toNumber_141a463b0(const hkbInternal::HksObject& obj, float& out) {
    uint32_t type = obj.t & 0xfU;
    if (type == 3U) {
        out = obj.v.number;
        return true;
    }
    if (type == 4U) {
        float tmp;
        if (hkbInternal::hks::stringToNumber(obj.v.str->data, obj.v.str->lengthAndFlags & 0x3fffffffffffffffULL, tmp)) {
            out = tmp;
            return true;
        }
    }
    return false;
}

// src: PC_PDB_2019 0x141a463b0
hkbInternal::HksObject operator_outofline_141a463b0(
    hkbInternal::lua_State* s,
    hkbInternal::HksObject a,
    hkbInternal::HksObject b,
    const hkbInternal::hksInstruction* pc) {
    float fa;
    float fb;
    if (toNumber_141a463b0(a, fa) && toNumber_141a463b0(b, fb)) {
        hkbInternal::HksObject res;
        res.t = 3U;
        res.v.number = -fa;
        return res;
    }
    if (s->callStack.top + 3 > s->callStack.limit) {
        s->callStack.growApiStack(s, 3);
    }
    hkbInternal::hks::callBinaryHandler(s, &a, &b, hkbInternal::hks::MM_OP, DAT_14383b6f8, pc);
    hkbInternal::HksObject out = s->callStack.top[-1];
    s->callStack.top -= 1;
    return out;
}
}   // namespace f4m_141a463b0

// @f4 0x141a46500
namespace f4m_141a46500 {
namespace hkbInternal {

struct lua_State;

namespace hks {

class BytecodeReader
{
public:
    class Reader
    {
    public:
        enum StreamState { STREAM_OK = 0, STREAM_END = 1 };
    protected:
        void getMore();
        void signalError(const char* msg);
        template <int N>
        int readBytes(char* destination, uint64_t count);

        BytecodeReader* m_owner;        // 0x00
        lua_State* m_state;             // 0x08
        void* m_reader;                 // 0x10
        void* m_readerData;             // 0x18
        uint64_t m_bytesRemaining;      // 0x20
        const char* m_bufferPos;        // 0x28
        StreamState m_streamState;      // 0x30
        int m_endianSwap;               // 0x34
        uint32_t m_sizeTSize;           // 0x38
        char* m_stringbuffer;           // 0x40
        uint64_t m_stringbuffersize;    // 0x48
        uint64_t m_offset;              // 0x50
    };
};

// src: PC_PDB_2019 0x141a46500
template <>
int BytecodeReader::Reader::readBytes<1>(char* destination, uint64_t count)
{
    if (m_bytesRemaining >= count)
    {
        memcpy(destination, m_bufferPos, count);
        m_bytesRemaining -= count;
        m_bufferPos += count;
        m_offset += count;
        return 1;
    }
    while (count)
    {
        uint64_t n = m_bytesRemaining;
        if (n)
        {
            if (n > count)
                n = count;
            memcpy(destination, m_bufferPos, n);
            m_bytesRemaining -= n;
            m_bufferPos += n;
            m_offset += n;
            destination += n;
            count -= n;
            if (!count)
                break;
        }
        getMore();
        if (m_streamState == STREAM_END)
        {
            signalError("unexpected end");
            return 0;
        }
    }
    return 1;
}

}}
}   // namespace f4m_141a46500

// @f4 0x141a465d0
namespace f4m_141a465d0 {
struct Stream_141a465d0
{
    uint64_t unk00;                 
    uint64_t unk08;                 
    uint64_t unk10;                 
    uint64_t unk18;                 
    uint64_t available;             
    uint64_t unk28;                 
    uint32_t unk30;                 
    uint32_t unk34;                 
    uint64_t unk38;                 
    uint64_t unk40;                 
    uint64_t unk48;                 
    uint64_t consumed;              
};

void FUN_141a1b200(Stream_141a465d0* stream);
void FUN_141a1b250(Stream_141a465d0* stream, const char* message);

int FUN_141a465d0(Stream_141a465d0* stream, uint64_t unused, uint64_t count)
{
    uint64_t available = stream->available;
    if (available >= count) {
        stream->unk28 += count;
        stream->available = available - count;
        stream->consumed += count;
        return 1;
    }

    if (count == 0)
        return 1;

    for (;;) {
        uint64_t remaining = stream->available;
        if (remaining != 0) {
            uint64_t chunk = remaining;
            if (chunk > count)
                chunk = count;
            stream->unk28 += chunk;
            stream->consumed += chunk;
            stream->available = remaining - chunk;
            count -= chunk;
            if (count == 0)
                return 1;
        }
        FUN_141a1b200(stream);
        if (stream->unk30 == 1) {
            FUN_141a1b250(stream, "unexpected end");
            return 0;
        }
        if (count == 0)
            return 1;
    }
}
}   // namespace f4m_141a465d0

// @f4 0x141a46680
namespace f4m_141a46680 {
// src: PC_PDB_2019 0x141a46680
namespace hkbInternal {
struct HksObject { unsigned int t; unsigned long long v; };
namespace hks {
struct GarbageCollector { char pad[0x60]; int m_state; };
}
struct HksGlobalX { char pad[0x58]; hks::GarbageCollector gc; };
struct lua_State { char pad[0x10]; HksGlobalX* m_global; };
namespace hks {
struct StructInst { char pad[0x10]; };
void FUN_141a0a4a0(GarbageCollector* gc, StructInst* self, const HksObject* obj);
void FUN_141a46680(StructInst* self, lua_State* s, unsigned int offset, const HksObject* obj)
{
  unsigned char* base = (unsigned char*)self;
  unsigned char* tag = base + (offset & 7);
  tag[0x10 + ((unsigned long long)offset & ~7ull) * 8] = (unsigned char)(obj->t & 0xf);
  *(unsigned long long*)(base + 0x10 + (unsigned long long)offset * 8) = obj->v;
  GarbageCollector* gc = &s->m_global->gc;
  if (gc->m_state == 1)
    FUN_141a0a4a0(gc, self, obj);
}
}
}
}   // namespace f4m_141a46680

// @f4 0x141a46710
namespace f4m_141a46710 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14(void*);
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53(void*);
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92(void*);
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131(void*);
};


void FUN_141a46710(Object* apArg1, void* apArg2)
{
    apArg1->vf53(apArg2);
    apArg1->vf92(apArg2);
    apArg1->vf14(apArg2);
    apArg1->vf131(apArg2);
}
}   // namespace f4m_141a46710

// @f4 0x141a46760
namespace f4m_141a46760 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20(void*);
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59(void*);
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98(void*);
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137(void*);
};


void FUN_141a46760(Object* apArg1, void* apArg2)
{
    apArg1->vf59(apArg2);
    apArg1->vf98(apArg2);
    apArg1->vf20(apArg2);
    apArg1->vf137(apArg2);
}
}   // namespace f4m_141a46760

// @f4 0x141a467c0
namespace f4m_141a467c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7(void*);
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46(void*);
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85(void*);
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124(void*);
};


void FUN_141a467c0(Object* apArg1, void* apArg2)
{
    apArg1->vf46(apArg2);
    apArg1->vf85(apArg2);
    apArg1->vf7(apArg2);
    apArg1->vf124(apArg2);
}
}   // namespace f4m_141a467c0

// @f4 0x141a46810
namespace f4m_141a46810 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18(void*);
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57(void*);
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96(void*);
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135(void*);
};


void FUN_141a46810(Object* apArg1, void* apArg2)
{
    apArg1->vf57(apArg2);
    apArg1->vf96(apArg2);
    apArg1->vf18(apArg2);
    apArg1->vf135(apArg2);
}
}   // namespace f4m_141a46810

// @f4 0x141a46870
namespace f4m_141a46870 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45(void*);
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84(void*);
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123(void*);
};


void FUN_141a46870(Object* apArg1, void* apArg2)
{
    apArg1->vf45(apArg2);
    apArg1->vf84(apArg2);
    apArg1->vf6(apArg2);
    apArg1->vf123(apArg2);
}
}   // namespace f4m_141a46870

// @f4 0x141a468c0
namespace f4m_141a468c0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19(void*);
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58(void*);
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97(void*);
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136(void*);
};


void FUN_141a468c0(Object* apArg1, void* apArg2)
{
    apArg1->vf58(apArg2);
    apArg1->vf97(apArg2);
    apArg1->vf19(apArg2);
    apArg1->vf136(apArg2);
}
}   // namespace f4m_141a468c0

// @f4 0x141a46920
namespace f4m_141a46920 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44(void*);
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83(void*);
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122(void*);
};


void FUN_141a46920(Object* apArg1, void* apArg2)
{
    apArg1->vf44(apArg2);
    apArg1->vf83(apArg2);
    apArg1->vf5(apArg2);
    apArg1->vf122(apArg2);
}
}   // namespace f4m_141a46920

// @f4 0x141a46970
namespace f4m_141a46970 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16(void*);
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55(void*);
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94(void*);
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133(void*);
};


void FUN_141a46970(Object* apArg1, void* apArg2)
{
    apArg1->vf55(apArg2);
    apArg1->vf94(apArg2);
    apArg1->vf16(apArg2);
    apArg1->vf133(apArg2);
}
}   // namespace f4m_141a46970

// @f4 0x141a469d0
namespace f4m_141a469d0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24(void*);
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63(void*);
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102(void*);
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141(void*);
};


void FUN_141a469d0(Object* apArg1, void* apArg2)
{
    apArg1->vf63(apArg2);
    apArg1->vf102(apArg2);
    apArg1->vf24(apArg2);
    apArg1->vf141(apArg2);
}
}   // namespace f4m_141a469d0

// @f4 0x141a46a30
namespace f4m_141a46a30 {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46a30
        template void Visitor::visit_item<Method::DebugInfo>(Method::DebugInfo* item);
    }
}
}   // namespace f4m_141a46a30

// @f4 0x141a46ae0
namespace f4m_141a46ae0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30(void*);
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68(void*);
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107(void*);
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140();
    virtual void vf141();
    virtual void vf142();
    virtual void vf143();
    virtual void vf144();
    virtual void vf145();
    virtual void vf146(void*);
};


void FUN_141a46ae0(Object* apArg1, void* apArg2)
{
    apArg1->vf68(apArg2);
    apArg1->vf107(apArg2);
    apArg1->vf30(apArg2);
    apArg1->vf146(apArg2);
}
}   // namespace f4m_141a46ae0

// @f4 0x141a46b40
namespace f4m_141a46b40 {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46b40
        template void Visitor::visit_item<HashTable>(HashTable* item);
    }
}
}   // namespace f4m_141a46b40

// @f4 0x141a46bf0
namespace f4m_141a46bf0 {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(lua_State*);
            virtual void target(UpValue*);
            virtual void target(StructProto*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(HksClosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(InternString*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(HksGlobal*);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(Method::LocalInfo&);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(Method::DebugInfo*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(lua_State*);
            virtual void pre(UpValue*);
            virtual void pre(StructProto*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(HksClosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(InternString*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(HksGlobal*);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(lua_State*);
            virtual void post(UpValue*);
            virtual void post(StructProto*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(HksClosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(InternString*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(HksGlobal*);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(Method::LocalInfo&);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(Method::DebugInfo*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46bf0
        template void Visitor::visit_item<HksClosure>(HksClosure* item);
    }
}
}   // namespace f4m_141a46bf0

// @f4 0x141a46ca0
namespace f4m_141a46ca0 {
namespace hkbInternal
{
    struct lua_State;
    struct HksObject;
    struct hksInstruction;

    namespace LuaPlus
    {
        class LuaObject;
    }

    namespace hks
    {
        struct ProtoList;
        class StructProto;
        class StructInst;
        class InternString;
        class UpValue;
        class StringTable;
        class MemoryManager;
        struct ApiStack;
        struct HksGlobal;
        struct HashTable;
        struct UserData;
        struct cclosure;
        struct WeakStack_Entry;
        struct ResumeData_Closure;
        struct ResumeData_CClosure;
        struct ResumeData_State;
        struct ResumeData_Table;
        struct ResumeData_Userdata;
        union ResumeData_Entry;

        struct Method
        {
            struct LocalInfo;
            struct DebugInfo;
            template <class T> struct Array;
        };

        struct HksClosure
        {
            struct MethodCache;
        };

        class CallStack
        {
        public:
            struct ActivationRecord;
        };

        class GarbageCollector
        {
        public:
            struct GreyStack;
            struct WeakStack;
            struct ResumeStack;
        };

        // Walks the script heap once; objects already seen are kept in a binary tree keyed by address.
        class Visitor
        {
        public:
            struct Node
            {
                const void* key;   // 00
                Node* left;        // 08
                Node* right;       // 10

                // src: PC_PDB_2019 0x141a4d000
                bool contains(const void* p)
                {
                    if (p < key && left)
                        return left->contains(p);
                    if (p > key && right)
                        return right->contains(p);
                    return p == key;
                }
            };

            virtual void reset();
            virtual ~Visitor();

        protected:
            virtual void visit_children(lua_State*);
            virtual void visit_children(UpValue*);
            virtual void visit_children(InternString*);
            virtual void visit_children(HashTable*);
            virtual void visit_children(UserData*);
            virtual void visit_children(cclosure*);
            virtual void visit_children(HksClosure*);
            virtual void visit_children(Method*);
            virtual void visit_children(WeakStack_Entry*);
            virtual void visit_children(GarbageCollector::WeakStack&);
            virtual void visit_children(GarbageCollector::GreyStack&);
            virtual void visit_children(StructInst*);
            virtual void visit_children(HksGlobal*);
            virtual void visit_children(LuaPlus::LuaObject*);
            virtual void visit_children(MemoryManager&);
            virtual void visit_children(GarbageCollector&);
            virtual void visit_children(ApiStack&);
            virtual void visit_children(HksObject&);
            virtual void visit_children(StringTable&);
            virtual void visit_children(Method::Array<HksObject>&);
            virtual void visit_children(Method::Array<const hksInstruction>&);
            virtual void visit_children(HksClosure::MethodCache&);
            virtual void visit_children(Method::Array<Method*>&);
            virtual void visit_children(CallStack&);
            virtual void visit_children(CallStack::ActivationRecord&);
            virtual void visit_children(GarbageCollector::ResumeStack&);
            virtual void visit_children(ResumeData_Entry&);
            virtual void visit_children(ResumeData_State&);
            virtual void visit_children(ResumeData_CClosure&);
            virtual void visit_children(ResumeData_Closure&);
            virtual void visit_children(ResumeData_Userdata&);
            virtual void visit_children(ResumeData_Table&);
            virtual void visit_children(Method::DebugInfo*);
            virtual void visit_children(Method::Array<unsigned int>&);
            virtual void visit_children(Method::Array<InternString*>&);
            virtual void visit_children(Method::Array<Method::LocalInfo>&);
            virtual void visit_children(Method::LocalInfo&);
            virtual void visit_children(StructProto*&);
            virtual void visit_children(ProtoList&);
            virtual void target(LuaPlus::LuaObject*);
            virtual void target(StructProto*);
            virtual void target(InternString*);
            virtual void target(HashTable*);
            virtual void target(StructInst*);
            virtual void target(UserData*);
            virtual void target(cclosure*);
            virtual void target(Method*);
            virtual void target(WeakStack_Entry*);
            virtual void target(lua_State*);
            virtual void target(GarbageCollector::WeakStack&);
            virtual void target(Method::LocalInfo&);
            virtual void target(HksGlobal*);
            virtual void target(UpValue*);
            virtual void target(Method::DebugInfo*);
            virtual void target(GarbageCollector&);
            virtual void target(ApiStack&);
            virtual void target(HksObject&);
            virtual void target(StringTable&);
            virtual void target(HksClosure::MethodCache&);
            virtual void target(Method::Array<Method*>&);
            virtual void target(CallStack::ActivationRecord&);
            virtual void target(Method::Array<HksObject>&);
            virtual void target(MemoryManager&);
            virtual void target(GarbageCollector::GreyStack&);
            virtual void target(CallStack&);
            virtual void target(ResumeData_Entry&);
            virtual void target(ResumeData_State&);
            virtual void target(GarbageCollector::ResumeStack&);
            virtual void target(ResumeData_Table&);
            virtual void target(ResumeData_CClosure&);
            virtual void target(ResumeData_Userdata&);
            virtual void target(HksClosure*);
            virtual void target(Method::Array<unsigned int>&);
            virtual void target(Method::Array<InternString*>&);
            virtual void target(Method::Array<Method::LocalInfo>&);
            virtual void target(ProtoList&);
            virtual void target(Method::Array<const hksInstruction>&);
            virtual void target(ResumeData_Closure&);
            virtual void pre(LuaPlus::LuaObject*);
            virtual void pre(StructProto*);
            virtual void pre(InternString*);
            virtual void pre(HashTable*);
            virtual void pre(StructInst*);
            virtual void pre(UserData*);
            virtual void pre(cclosure*);
            virtual void pre(Method*);
            virtual void pre(WeakStack_Entry*);
            virtual void pre(lua_State*);
            virtual void pre(GarbageCollector::WeakStack&);
            virtual void pre(Method::LocalInfo&);
            virtual void pre(HksGlobal*);
            virtual void pre(UpValue*);
            virtual void pre(Method::DebugInfo*);
            virtual void pre(GarbageCollector&);
            virtual void pre(ApiStack&);
            virtual void pre(HksObject&);
            virtual void pre(StringTable&);
            virtual void pre(HksClosure::MethodCache&);
            virtual void pre(Method::Array<Method*>&);
            virtual void pre(CallStack::ActivationRecord&);
            virtual void pre(Method::Array<HksObject>&);
            virtual void pre(MemoryManager&);
            virtual void pre(GarbageCollector::GreyStack&);
            virtual void pre(CallStack&);
            virtual void pre(ResumeData_Entry&);
            virtual void pre(ResumeData_State&);
            virtual void pre(GarbageCollector::ResumeStack&);
            virtual void pre(ResumeData_Table&);
            virtual void pre(ResumeData_CClosure&);
            virtual void pre(ResumeData_Userdata&);
            virtual void pre(HksClosure*);
            virtual void pre(Method::Array<unsigned int>&);
            virtual void pre(Method::Array<InternString*>&);
            virtual void pre(Method::Array<Method::LocalInfo>&);
            virtual void pre(ProtoList&);
            virtual void pre(Method::Array<const hksInstruction>&);
            virtual void pre(ResumeData_Closure&);
            virtual void post(LuaPlus::LuaObject*);
            virtual void post(StructProto*);
            virtual void post(InternString*);
            virtual void post(HashTable*);
            virtual void post(StructInst*);
            virtual void post(UserData*);
            virtual void post(cclosure*);
            virtual void post(Method*);
            virtual void post(WeakStack_Entry*);
            virtual void post(lua_State*);
            virtual void post(GarbageCollector::WeakStack&);
            virtual void post(Method::LocalInfo&);
            virtual void post(HksGlobal*);
            virtual void post(UpValue*);
            virtual void post(Method::DebugInfo*);
            virtual void post(GarbageCollector&);
            virtual void post(ApiStack&);
            virtual void post(HksObject&);
            virtual void post(StringTable&);
            virtual void post(HksClosure::MethodCache&);
            virtual void post(Method::Array<Method*>&);
            virtual void post(CallStack::ActivationRecord&);
            virtual void post(Method::Array<HksObject>&);
            virtual void post(MemoryManager&);
            virtual void post(GarbageCollector::GreyStack&);
            virtual void post(CallStack&);
            virtual void post(ResumeData_Entry&);
            virtual void post(ResumeData_State&);
            virtual void post(GarbageCollector::ResumeStack&);
            virtual void post(ResumeData_Table&);
            virtual void post(ResumeData_CClosure&);
            virtual void post(ResumeData_Userdata&);
            virtual void post(HksClosure*);
            virtual void post(Method::Array<unsigned int>&);
            virtual void post(Method::Array<InternString*>&);
            virtual void post(Method::Array<Method::LocalInfo>&);
            virtual void post(ProtoList&);
            virtual void post(Method::Array<const hksInstruction>&);
            virtual void post(ResumeData_Closure&);

            template <class T> void visit_item(T* item);

            // src: PC_PDB_2019 0x141a4ca10
            void addToVisitedList(const void* p);

            Node* visited;   // 08
        };

        template <class T> void Visitor::visit_item(T* item)
        {
            target(item);
            if (item && (visited == 0 || !visited->contains(item)))
            {
                addToVisitedList(item);
                pre(item);
                visit_children(item);
                post(item);
            }
        }

        // src: PC_PDB_2019 0x141a46ca0
        template void Visitor::visit_item<HksGlobal>(HksGlobal* item);
    }
}
}   // namespace f4m_141a46ca0

// @f4 0x141a46d50
namespace f4m_141a46d50 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23(void*);
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62(void*);
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101(void*);
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138();
    virtual void vf139();
    virtual void vf140(void*);
};


void FUN_141a46d50(Object* apArg1, void* apArg2)
{
    apArg1->vf62(apArg2);
    apArg1->vf101(apArg2);
    apArg1->vf23(apArg2);
    apArg1->vf140(apArg2);
}
}   // namespace f4m_141a46d50

// @f4 0x141a46db0
namespace f4m_141a46db0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43(void*);
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82(void*);
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121(void*);
};


void FUN_141a46db0(Object* apArg1, void* apArg2)
{
    apArg1->vf43(apArg2);
    apArg1->vf82(apArg2);
    apArg1->vf4(apArg2);
    apArg1->vf121(apArg2);
}
}   // namespace f4m_141a46db0

// @f4 0x141a46e00
namespace f4m_141a46e00 {
// src: PC_PDB_2019 0x141a46e00
// hkbInternal::hks::Visitor::visit_item<Method> (Havok/Behavior/ScriptRelease/hkbScriptInternal.cpp): announces the
// compiled Lua function, and the first time it is seen records it and walks it (the slot names are reasoned).

namespace hkbInternal {

struct lua_State;

namespace hks {

    struct Method;

    // src: PC_PDB_2019 (hkbInternal::hks::Visitor)
    class Visitor
    {
    public:
        // src: PC_PDB_2019 (Visitor::Node, a binary search tree of visited objects)
        struct Node
        {
            bool contains(const void* p)
            {
                if (p < key && left)
                    return left->contains(p);
                if (p > key && right)
                    return right->contains(p);
                return p == key;
            }

            const void* key;    // 00
            Node* left;         // 08
            Node* right;        // 10
        };

        virtual ~Visitor();
        virtual void Unk001();
        virtual void Unk002();
        virtual void Unk003();
        virtual void Unk004();
        virtual void Unk005();
        virtual void Unk006();
        virtual void Unk007();
        virtual void Unk008();
        virtual void Unk009();
        virtual void Unk010();
        virtual void Unk011();
        virtual void Unk012();
        virtual void Unk013();
        virtual void Unk014();
        virtual void Unk015();
        virtual void Unk016();
        virtual void Unk017();
        virtual void Unk018();
        virtual void Unk019();
        virtual void Unk020();
        virtual void Unk021();
        virtual void Unk022();
        virtual void Unk023();
        virtual void Unk024();
        virtual void Unk025();
        virtual void Unk026();
        virtual void Unk027();
        virtual void Unk028();
        virtual void Unk029();
        virtual void Unk030();
        virtual void Unk031();
        virtual void Unk032();
        virtual void visit(Method* obj);    // slot 33
        virtual void Unk034();
        virtual void Unk035();
        virtual void Unk036();
        virtual void Unk037();
        virtual void Unk038();
        virtual void Unk039();
        virtual void Unk040();
        virtual void Unk041();
        virtual void Unk042();
        virtual void Unk043();
        virtual void Unk044();
        virtual void Unk045();
        virtual void Unk046();
        virtual void Unk047();
        virtual void Unk048();
        virtual void Unk049();
        virtual void Unk050();
        virtual void Unk051();
        virtual void Unk052();
        virtual void Unk053();
        virtual void Unk054();
        virtual void Unk055();
        virtual void Unk056();
        virtual void Unk057();
        virtual void Unk058();
        virtual void Unk059();
        virtual void Unk060();
        virtual void Unk061();
        virtual void Unk062();
        virtual void Unk063();
        virtual void Unk064();
        virtual void Unk065();
        virtual void Unk066();
        virtual void Unk067();
        virtual void Unk068();
        virtual void Unk069();
        virtual void Unk070();
        virtual void enter(Method* obj);    // slot 71
        virtual void Unk072();
        virtual void Unk073();
        virtual void Unk074();
        virtual void Unk075();
        virtual void Unk076();
        virtual void Unk077();
        virtual void Unk078();
        virtual void Unk079();
        virtual void Unk080();
        virtual void Unk081();
        virtual void Unk082();
        virtual void Unk083();
        virtual void Unk084();
        virtual void Unk085();
        virtual void Unk086();
        virtual void Unk087();
        virtual void Unk088();
        virtual void Unk089();
        virtual void Unk090();
        virtual void Unk091();
        virtual void Unk092();
        virtual void Unk093();
        virtual void Unk094();
        virtual void Unk095();
        virtual void Unk096();
        virtual void Unk097();
        virtual void Unk098();
        virtual void Unk099();
        virtual void Unk100();
        virtual void Unk101();
        virtual void Unk102();
        virtual void Unk103();
        virtual void Unk104();
        virtual void Unk105();
        virtual void Unk106();
        virtual void Unk107();
        virtual void Unk108();
        virtual void Unk109();
        virtual void visitChildren(Method* obj);    // slot 110
        virtual void Unk111();
        virtual void Unk112();
        virtual void Unk113();
        virtual void Unk114();
        virtual void Unk115();
        virtual void Unk116();
        virtual void Unk117();
        virtual void Unk118();
        virtual void Unk119();
        virtual void Unk120();
        virtual void Unk121();
        virtual void Unk122();
        virtual void Unk123();
        virtual void Unk124();
        virtual void Unk125();
        virtual void Unk126();
        virtual void Unk127();
        virtual void Unk128();
        virtual void Unk129();
        virtual void Unk130();
        virtual void Unk131();
        virtual void Unk132();
        virtual void Unk133();
        virtual void Unk134();
        virtual void Unk135();
        virtual void Unk136();
        virtual void Unk137();
        virtual void Unk138();
        virtual void Unk139();
        virtual void Unk140();
        virtual void Unk141();
        virtual void Unk142();
        virtual void Unk143();
        virtual void Unk144();
        virtual void Unk145();
        virtual void Unk146();
        virtual void Unk147();
        virtual void Unk148();
        virtual void leave(Method* obj);    // slot 149

    protected:
        bool isVisited(const void* obj) { return visited && visited->contains(obj); }
        void addToVisitedList(const void* obj);

        template <class T>
        void visit_item(T* obj);

        Node* visited;          // 08
        lua_State* m_state;     // 10
    };

    template <class T>
    void Visitor::visit_item(T* obj)
    {
        enter(obj);
        if (obj && !isVisited(obj)) {
            addToVisitedList(obj);
            visitChildren(obj);
            visit(obj);
            leave(obj);
        }
    }

    template void Visitor::visit_item<Method>(Method* obj);

}
}
}   // namespace f4m_141a46e00

// @f4 0x141a46eb0
namespace f4m_141a46eb0 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21(void*);
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60(void*);
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99(void*);
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127();
    virtual void vf128();
    virtual void vf129();
    virtual void vf130();
    virtual void vf131();
    virtual void vf132();
    virtual void vf133();
    virtual void vf134();
    virtual void vf135();
    virtual void vf136();
    virtual void vf137();
    virtual void vf138(void*);
};


void FUN_141a46eb0(Object* apArg1, void* apArg2)
{
    apArg1->vf60(apArg2);
    apArg1->vf99(apArg2);
    apArg1->vf21(apArg2);
    apArg1->vf138(apArg2);
}
}   // namespace f4m_141a46eb0

// @f4 0x141a46f10
namespace f4m_141a46f10 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2(void*);
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41(void*);
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80(void*);
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88();
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119(void*);
};


void FUN_141a46f10(Object* apArg1, void* apArg2)
{
    apArg1->vf41(apArg2);
    apArg1->vf80(apArg2);
    apArg1->vf2(apArg2);
    apArg1->vf119(apArg2);
}
}   // namespace f4m_141a46f10

// @f4 0x141a46f60
namespace f4m_141a46f60 {
struct Object;

struct Object
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10(void*);
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49(void*);
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void vf73();
    virtual void vf74();
    virtual void vf75();
    virtual void vf76();
    virtual void vf77();
    virtual void vf78();
    virtual void vf79();
    virtual void vf80();
    virtual void vf81();
    virtual void vf82();
    virtual void vf83();
    virtual void vf84();
    virtual void vf85();
    virtual void vf86();
    virtual void vf87();
    virtual void vf88(void*);
    virtual void vf89();
    virtual void vf90();
    virtual void vf91();
    virtual void vf92();
    virtual void vf93();
    virtual void vf94();
    virtual void vf95();
    virtual void vf96();
    virtual void vf97();
    virtual void vf98();
    virtual void vf99();
    virtual void vf100();
    virtual void vf101();
    virtual void vf102();
    virtual void vf103();
    virtual void vf104();
    virtual void vf105();
    virtual void vf106();
    virtual void vf107();
    virtual void vf108();
    virtual void vf109();
    virtual void vf110();
    virtual void vf111();
    virtual void vf112();
    virtual void vf113();
    virtual void vf114();
    virtual void vf115();
    virtual void vf116();
    virtual void vf117();
    virtual void vf118();
    virtual void vf119();
    virtual void vf120();
    virtual void vf121();
    virtual void vf122();
    virtual void vf123();
    virtual void vf124();
    virtual void vf125();
    virtual void vf126();
    virtual void vf127(void*);
};


void FUN_141a46f60(Object* apArg1, void* apArg2)
{
    apArg1->vf49(apArg2);
    apArg1->vf88(apArg2);
    apArg1->vf10(apArg2);
    apArg1->vf127(apArg2);
}
}   // namespace f4m_141a46f60

// @f4 0x141a46fb0
namespace f4m_141a46fb0 {
typedef void (*Callback0V)(void);
typedef void (*Callback2V)(uint64_t, uint64_t);

void FUN_141a46fb0(int64_t *argument1,uint64_t argument2)
{
  ((Callback0V)(*(uint64_t *)(*argument1 + 400)))();
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x2c8)))((uint64_t)(argument1), (uint64_t)(argument2));
  ((Callback2V)(*(uint64_t *)(*argument1 + 0x58)))((uint64_t)(argument1), (uint64_t)(argument2));
                     ((Callback2V)(*(uint64_t *)(*argument1 + 0x400)))((uint64_t)(argument1), (uint64_t)(argument2));
  return;
}
}   // namespace f4m_141a46fb0
