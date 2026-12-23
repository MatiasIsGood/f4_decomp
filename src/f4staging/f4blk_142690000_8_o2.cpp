// src/f4staging/f4blk_142690000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <stdarg.h>
#include <xutility>

// @f4 0x142698020
namespace f4m_142698020 {
struct TargetStruct
{
    uint8_t unk00[0x22648];
    void* unk22648;
};

extern "C" void* FUN_14267f480(void* self);

extern "C" void* FUN_142698020(TargetStruct* self)
{
    void* ptr = self->unk22648;

    if (ptr != nullptr)
    {
        return (void*)((uintptr_t)ptr + 0x250);
    }

    return FUN_14267f480(self);
}
}   // namespace f4m_142698020

// @f4 0x142698040
namespace f4m_142698040 {
struct StandInStruct {
    uint8_t pad0[0x215d8];
    void* field215d8;
    uint8_t pad215e0[0x8];
    void* field215e8;
    uint8_t pad215f0[0x8];
    void* field215f8;
};

void* FUN_142698040(StandInStruct* obj)
{
    void* rax = obj->field215d8;
    if (obj->field215e8 != rax) {
        return rax;
    }
    return &obj->field215f8;
}
}   // namespace f4m_142698040

// @f4 0x142698060
namespace f4m_142698060 {
struct StandInStruct {
    uint8_t pad0[0x215f0];
    void* field;
};

void* FUN_142698060(StandInStruct* obj)
{
    return obj->field;
}
}   // namespace f4m_142698060

// @f4 0x142698070
namespace f4m_142698070 {
// Returns its argument unchanged.
void* FUN_142698070(void* object)
{
    return object;
}
}   // namespace f4m_142698070

// @f4 0x142698080
namespace f4m_142698080 {
struct Object {
    uint8_t pad0[0x22648];
    void** ptrArray;
};

void* FUN_142698080(Object* obj)
{
    return obj->ptrArray[1];
}
}   // namespace f4m_142698080

// @f4 0x142698090
namespace f4m_142698090 {
struct Object {
    uint8_t pad0[0x22660];
    void* field;
};

void* FUN_142698090(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_142698090

// @f4 0x1426980a0
namespace f4m_1426980a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x22658];
    unsigned char m22658; // +0x22658
};

void FUN_14264bd50(void*);

void FUN_1426980a0(Object* apArg1)
{
    FUN_14264bd50(&apArg1->m22658);
}
}   // namespace f4m_1426980a0

// @f4 0x1426980b0
namespace f4m_1426980b0 {
struct Buffer_1426980b0 {
    void* begin;  // 00
    void* data;   // 08
    bool flag;    // 10
};
struct Inner_1426980b0 {
    char pad00[0x240];
    Buffer_1426980b0 buffer;  // 240
};
struct Object_1426980b0 {
    char pad00[0x22648];
    Inner_1426980b0* inner;  // 22648
};
void FUN_14260caf0(Buffer_1426980b0* buffer);

// Sets up the inner object's buffer at +0x240 when it has no data yet.
void FUN_1426980b0(Object_1426980b0* object)
{
    Inner_1426980b0* inner = object->inner;
    if (!inner->buffer.data) {
        Buffer_1426980b0* buffer = &inner->buffer;
        buffer->data = 0;
        buffer->flag = false;
        FUN_14260caf0(buffer);
    }
}
}   // namespace f4m_1426980b0

// @f4 0x1426980e0
namespace f4m_1426980e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void FUN_1426980e0(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_1426980e0

// @f4 0x1426980f0
namespace f4m_1426980f0 {
uint64_t FUN_1426979e0(uint64_t, uint64_t, uint64_t, uint64_t, uint32_t);

uint64_t FUN_1426980f0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x22648);
    *reinterpret_cast<uint64_t*>(value1 + 0x20) = arg3;
    FUN_1426979e0(arg2, arg1 + 0x22648, arg3, arg4, 0);
    return arg2;
}
}   // namespace f4m_1426980f0

// @f4 0x142698130
namespace f4m_142698130 {
struct Object
{
    uint8_t pad0[0x22648];
    void** vtable;
};

void FUN_142698130(Object* obj, void* value)
{
    obj->vtable[1] = value;
}
}   // namespace f4m_142698130

// @f4 0x142698290
namespace f4m_142698290 {
void FUN_142698290(void* rcx, void* rdx)
{
    *(void**)((uintptr_t)rcx + 0x22660) = rdx;
}
}   // namespace f4m_142698290

// @f4 0x1426982a0
namespace f4m_1426982a0 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void FUN_1425fc200(void*);

void FUN_1426982a0(Object* apArg1)
{
    FUN_1425fc200(&apArg1->m28);
}
}   // namespace f4m_1426982a0

// @f4 0x1426982b0
namespace f4m_1426982b0 {
struct Object_1426982b0
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_1426982b0(const Object_1426982b0* object)
{
    return object->value;
}
}   // namespace f4m_1426982b0

// @f4 0x142698750
namespace f4m_142698750 {
extern "C" {
    extern void* DAT_14306aca8;
    void FUN_14260c2a0(void* p);
    void FUN_14260c030(void* p);
}

struct Member_142698750 {
    ~Member_142698750() {
        FUN_14260c2a0(this);
    }
};

struct Base_142698750 {
    void* vftable;
    ~Base_142698750() {
        FUN_14260c030(this);
    }
};

struct HttpRequest_142698750 : public Base_142698750 {
    char unk08[0x215d0];
    Member_142698750 m_member;
    char unk_215d9[0x106f];
    void* m_cb_ctx;
    void (*m_cb_fn)(void*);

    ~HttpRequest_142698750();
};

// src: PDB 1.10.155
HttpRequest_142698750::~HttpRequest_142698750() {
    vftable = &DAT_14306aca8;
    if (m_cb_fn) {
        m_cb_fn(m_cb_ctx);
    }
    m_cb_ctx = 0;
}
}   // namespace f4m_142698750

// @f4 0x1426987b0
namespace f4m_1426987b0 {
extern "C" {
    void FUN_14260c2a0(void*);
    void FUN_14260c030(void*);
    char DAT_14306aca8[];
}
void FreeDefaultAlignedAllocation(void*);

struct Callback {
    void* object;
    void (*function)(void*);
};

struct Target {
    void* vfptr;
    char pad0[0x215d0];
    char member;
    char pad1[0x22648 - 0x215d9];
    Callback callback;
};

Target* FUN_1426987b0(Target* self, int flag)
{
    try {
        self->vfptr = (void*)DAT_14306aca8;
        void (*fn)(void*) = self->callback.function;
        if (fn)
            fn(self->callback.object);
        self->callback.object = 0;
        FUN_14260c2a0(&self->member);
    } catch (...) {
        FUN_14260c2a0(self);
        throw;
    }
    FUN_14260c030(self);
    if (flag & 1)
        FreeDefaultAlignedAllocation(self);
    return self;
}
}   // namespace f4m_1426987b0

// @f4 0x142698830
namespace f4m_142698830 {
namespace bnet {

struct HttpResponse {
    uint32_t unk00;
    uint32_t statusCode;
};

struct UploadState {
    char pad00[0x10];
    bool started;
    char pad11[7];
    uint64_t uploadId;
    uint64_t result;
};

struct JsonValue;
struct ResultCode;

class UgcChunkedUploadInitiationRequest {
public:
    virtual void callback0();
    virtual void callback1();
    virtual void callback2();
    virtual void callback3();
    virtual void SetResult(ResultCode* result, uint64_t value);
    virtual void callback5();
    virtual void SetError(const char* message);

    ResultCode* FUN_142698830(ResultCode* result, HttpResponse* response, uint64_t extra);

    char field_8[0x22640];
    UploadState* state;
};

} // namespace bnet

extern "C" void FUN_142698140(bnet::UgcChunkedUploadInitiationRequest* request, bnet::HttpResponse* response, bnet::HttpResponse* source, uint64_t context, int flags);
extern "C" int FUN_142682670(bnet::HttpResponse* response);
extern "C" uint64_t FUN_142679c70(uint32_t status, int code);
extern "C" char FUN_142682e30(bnet::HttpResponse* response);
extern "C" bnet::JsonValue* FUN_142682760(bnet::HttpResponse* response);
extern "C" int FUN_14269fb10(bnet::JsonValue* json, const char* name, bnet::JsonValue** out);
extern "C" int FUN_1426a0070(bnet::JsonValue* json, const char* name, uint64_t* out);
extern "C" void FUN_1426979e0(bnet::ResultCode* result, bnet::UploadState** slot);

extern const char DAT_143052be8[];
extern const char DAT_143052c00[];
extern const char DAT_14306aa18[];
extern const char DAT_14306ada8[];

// src: PDB 1.10.155
bnet::ResultCode* bnet::UgcChunkedUploadInitiationRequest::FUN_142698830(ResultCode* result, HttpResponse* response, uint64_t extra)
{
    uint64_t context = extra;
    FUN_142698140(this, response, response, context, 0);
    uint32_t status = response->statusCode;
    uint64_t handle = FUN_142679c70(status, FUN_142682670(response));
    if (FUN_142682e30(response)) {
        SetResult(result, handle);
        return result;
    }
    JsonValue* platform;
    if (FUN_14269fb10(FUN_142682760(response), DAT_143052be8, &platform)) {
        SetError(DAT_143052c00);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    uint64_t outValue;
    if (FUN_1426a0070(platform, DAT_14306aa18, &outValue)) {
        SetError(DAT_14306ada8);
        SetResult(result, 0x2000000000005ULL);
        return result;
    }
    UploadState** slot = &state;
    (*slot)->result = handle;
    UploadState* current = *slot;
    current->started = true;
    current->uploadId = outValue;
    FUN_1426979e0(result, slot);
    return result;
}
}   // namespace f4m_142698830

// @f4 0x142698950
namespace f4m_142698950 {
struct Obj {
    char m_pad_0x0[0x22668];
    void* m_value;
};

void* FUN_142698950(Obj* self) { return self->m_value; }
}   // namespace f4m_142698950

// @f4 0x142698960
namespace f4m_142698960 {
struct Obj {
    char m_pad_0x0[0x22670];
    void* m_value;
};

void* FUN_142698960(Obj* self) { return self->m_value; }
}   // namespace f4m_142698960

// @f4 0x142698970
namespace f4m_142698970 {
void FUN_142698a80(void* apThis, const char* apFormat, va_list aArgs);

void* FUN_142698970(void* apThis, const char* apFormat, ...)
{
	va_list kArgs;
	va_start(kArgs, apFormat);
	FUN_142698a80(apThis, apFormat, kArgs);
	return apThis;
}
}   // namespace f4m_142698970

// @f4 0x1426989a0
namespace f4m_1426989a0 {
uint64_t FUN_14260f7e0(uint64_t, uint64_t);
uint64_t FUN_142577820(uint32_t, uint64_t, uint64_t);

extern uint64_t DAT_1465a22c8;
extern unsigned char DAT_142c67f50[];
extern uint32_t DAT_1438b09d4;
extern uint32_t DAT_1438b09d8;
extern unsigned char DAT_14303b180[];
extern unsigned char DAT_1430383c0[];

struct ObservedLayout1 {
    uint64_t field0;
    uint8_t unknown8[8];
    uint64_t field10;
};

void FUN_1426989a0(const ObservedLayout1* typed1, uint64_t arg2)
{
    if (!(arg2 <= 0xfd0)) {
        const uint64_t value231 = DAT_1465a22c8;
        if (!(value231 == 0)) {
            const uint32_t value391 = DAT_1438b09d4;
            if (!(static_cast<int32_t>(value391) > static_cast<int32_t>(4))) {
                const uint32_t value481 = DAT_1438b09d8;
                if (!(static_cast<int32_t>(value481) < static_cast<int32_t>(0))) {
                    FUN_142577820(4, reinterpret_cast<uintptr_t>(DAT_1430383c0), reinterpret_cast<uintptr_t>(DAT_14303b180));
                }
            }
        }
        const uint64_t value811 = typed1->field10;
        const uint64_t value851 = typed1->field0;
        if (!(static_cast<uint64_t>((static_cast<int64_t>((value811 - value851)) >> 1)) >= arg2)) {
            if (!(arg2 <= 0x7fffffffffffffffULL)) {
                std::_Xlength_error(reinterpret_cast<const char*>(reinterpret_cast<uintptr_t>(DAT_142c67f50)));
            } else {
                FUN_14260f7e0(reinterpret_cast<uintptr_t>(typed1), arg2);
                return;
            }
        } else {
            return;
        }
    } else {
        return;
    }
}
}   // namespace f4m_1426989a0

// @f4 0x142698a40
namespace f4m_142698a40 {
namespace std {
__declspec(dllimport) __declspec(noreturn) void __cdecl _Xlength_error(const char* message);
}
struct Vector_142698a40 {
    uint16_t* first;
    uint16_t* last;
    uint16_t* end;
};
void FUN_14260f7e0(Vector_142698a40* vector, size_t count);

// Reserves room for count 16-bit elements.
void FUN_142698a40(Vector_142698a40* vector, size_t count)
{
    if (static_cast<size_t>(vector->end - vector->first) < count) {
        if (count > 0x7FFFFFFFFFFFFFFF) {
            std::_Xlength_error("vector<T> too long");
        }
        FUN_14260f7e0(vector, count);
    }
}
}   // namespace f4m_142698a40

// @f4 0x142698a80
namespace f4m_142698a80 {
// Formats into a caller buffer of count characters (count 0 only measures).
int FUN_14259bb60(wchar_t* buffer, size_t count, const wchar_t* format, va_list args);

struct WideFixedString
{
    wchar_t* first;
    wchar_t* last;
    wchar_t* end;
    size_t length;
    wchar_t local[0xfd0];

    size_t Capacity() const { return end - first; }
    size_t MaxLength() const { return Capacity() != 0 ? Capacity() - 1 : 0xfcf; }
    wchar_t* Data() { return Capacity() != 0 ? first : local; }

    void FUN_1426989a0(size_t count);
    int FUN_142698a80(const wchar_t* format, va_list args);
};

int WideFixedString::FUN_142698a80(const wchar_t* format, va_list args)
{
    int result = FUN_14259bb60(0, 0, format, args);
    if (result >= 0)
    {
        size_t required = result;
        if (required > MaxLength())
        {
            FUN_1426989a0(required + 1);
        }
        result = FUN_14259bb60(Data(), MaxLength() + 1, format, args);
        if (result >= 0 && static_cast<size_t>(result) <= MaxLength())
        {
            length = result;
        }
        else
        {
            length = MaxLength();
            result = -1;
        }
    }
    return result;
}
}   // namespace f4m_142698a80

// @f4 0x142698b70
namespace f4m_142698b70 {
struct SHA256State {
    unsigned digest[8];
    unsigned __int64 byteCount;
    unsigned char block[64];

    void reset() {
        digest[0] = 0x6a09e667;
        digest[1] = 0xbb67ae85;
        digest[2] = 0x3c6ef372;
        digest[3] = 0xa54ff53a;
        digest[4] = 0x510e527f;
        digest[5] = 0x9b05688c;
        digest[6] = 0x1f83d9ab;
        digest[7] = 0x5be0cd19;
        byteCount = 0;
    }
};

extern void FUN_1426990e0(SHA256State *);

void FUN_142698b70(SHA256State &state, unsigned char *output) {
    unsigned index = static_cast<unsigned>(state.byteCount) & 63;
    unsigned __int64 bitCount = state.byteCount * 8;
    state.block[index++] = 0x80;
    while (index != 56) {
        index &= 63;
        if (!index)
            FUN_1426990e0(&state);
        state.block[index++] = 0;
    }
    for (unsigned i = 0; i < 8; ++i) {
        state.block[index++] = static_cast<unsigned char>(bitCount >> 56);
        bitCount <<= 8;
    }
    FUN_1426990e0(&state);
    for (unsigned i = 0; i < 8; ++i) {
        *output++ = static_cast<unsigned char>(state.digest[i] >> 24);
        *output++ = static_cast<unsigned char>(state.digest[i] >> 16);
        *output++ = static_cast<unsigned char>(state.digest[i] >> 8);
        *output++ = static_cast<unsigned char>(state.digest[i]);
    }
    state.reset();
}
}   // namespace f4m_142698b70

// @f4 0x142698d90
namespace f4m_142698d90 {
// Initialise a SHA-256 context: the eight IV words, then clear the bit counter.
// src: reasoned name (the constants are the FIPS 180-2 SHA-256 initial hash values)

struct Sha256Ctx142698d90 {
    uint32_t state[8];   // 0x00
    uint64_t bitCount;   // 0x20
};

void FUN_142698d90(Sha256Ctx142698d90* self)
{
    self->state[0] = 0x6a09e667;
    self->state[1] = 0xbb67ae85;
    self->state[2] = 0x3c6ef372;
    self->state[3] = 0xa54ff53a;
    self->state[4] = 0x510e527f;
    self->state[5] = 0x9b05688c;
    self->state[6] = 0x1f83d9ab;
    self->state[7] = 0x5be0cd19;
    self->bitCount = 0;
}
}   // namespace f4m_142698d90
