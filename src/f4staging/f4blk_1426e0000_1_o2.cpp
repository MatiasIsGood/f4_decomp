// src/f4staging/f4blk_1426e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <new>

// @f4 0x1426e1020
namespace f4m_1426e1020 {
extern "C" const char* FUN_1426e1020(const char* str, int32_t* out)
{
    const char* p = str;
    int32_t value = 0;
    int32_t negative = 0;
    if (*p == '-') {
        negative = 1;
        ++p;
    }
    char c = *p;
    while (c >= '0' && c <= '9') {
        value = value * 10 + (c - '0');
        ++p;
        c = *p;
    }
    if (negative) {
        value = -value;
    }
    *out = value;
    return p;
}
}   // namespace f4m_1426e1020

// @f4 0x1426e1070
namespace f4m_1426e1070 {
// The lookup result: a status and the found value at 0x10.
struct Result_1426e1070
{
    int32_t found;  // 0x00
    uint8_t unk04[0xc];
    void*   value;  // 0x10
    uint8_t unk18[0x10];
};

void FUN_1426e0880(void* a, void* b, Result_1426e1070* result, void* c, void* d);
void FUN_1426e0f30(void* value, double* out);

// Looks the key up and returns its value as a double, or 0.
double FUN_1426e1070(void* a, void* b, void* c, void* d)
{
    Result_1426e1070 result;
    FUN_1426e0880(a, b, &result, c, d);
    if (!result.found)
    {
        return 0.0;
    }
    double value;
    FUN_1426e0f30(result.value, &value);
    return value;
}
}   // namespace f4m_1426e1070

// @f4 0x1426e10c0
namespace f4m_1426e10c0 {
// One value read by the staged reader underneath: what kind of token it landed on, how
// many elements it collected (+0x04) and how long its text is (+0x08), the text itself at
// +0x10 and, at +0x18, the reason the read stopped - zero while the value is intact. The
// layout comes from the stores the reader makes through the pointer passed to it; only the
// kind and the text are read back here (Q5).
struct StagedValue
{
    uint32_t kind;   // +0x00
    uint32_t count;  // +0x04
    uint32_t length; // +0x08
    uint32_t gap0c;  // +0x0c
    char* text;      // +0x10
    uint32_t status; // +0x18
    uint32_t gap1c;  // +0x1c
};

// Reads the next value of the stream into `value`, continuing the scan that starts at the
// position held by `reader`.
extern void FUN_1426e0880(void* reader, void* stream, StagedValue* value, void* arg4,
                          void* arg5);

// Value of the next token as a number: a plain integer is read from its text, a
// true/false literal gives one or zero, and a value that carries no number gives zero.
int FUN_1426e10c0(void* reader, void* stream, void* arg4, void* arg5)
{
    StagedValue value;

    FUN_1426e0880(reader, stream, &value, arg4, arg5);

    if (value.kind == 0 || value.kind == 6) {
        return 0;
    }
    if (value.kind == 5) {
        return value.text[0] == 't';
    }

    int result = 0;
    int negative = 0;
    const char* scan = value.text;

    if (*scan == '-') {
        negative = 1;
        ++scan;
    }

    char digit = *scan;
    while (digit >= '0' && digit <= '9') {
        result = result * 10 + (digit - '0');
        digit = *++scan;
    }

    if (negative) {
        result = -result;
    }
    return result;
}
}   // namespace f4m_1426e10c0

// @f4 0x1426e1190
namespace f4m_1426e1190 {
// Result block filled by the lookup helper: success flag, length, data.
struct FUN_1426e1190_Result
{
    int iFound;
    int iUnknown04;
    int iLength;
    int iUnknown0C;
    const char* pData;
};

void FUN_1426e0880(void* a_context, void* a_key, FUN_1426e1190_Result* a_result, void* a_arg4, void* a_arg5);

// Copies the looked-up string into a caller buffer of a_size bytes, always terminated; returns the source length.
int FUN_1426e1190(void* a_context, void* a_key, char* a_buffer, int a_size, void* a_arg4, void* a_arg5)
{
    *a_buffer = 0;
    FUN_1426e1190_Result result;
    FUN_1426e0880(a_context, a_key, &result, a_arg4, a_arg5);
    if (!result.iFound)
        return 0;
    for (int i = 0; i < result.iLength; ++i) {
        if (i >= a_size - 1)
            break;
        *a_buffer++ = result.pData[i];
    }
    *a_buffer = 0;
    return result.iLength;
}
}   // namespace f4m_1426e1190

// @f4 0x1426e1220
namespace f4m_1426e1220 {
// src: reasoned from the embedded LibTomCrypt hash_memory source path.
typedef struct hash_state {
    unsigned char data[0x110];
} hash_state;

typedef struct HashDescriptor {
    unsigned char pad0[0x0c];
    unsigned int hashsize;
    unsigned char pad1[0x48];
    int (*init)(hash_state*);
    int (*process)(hash_state*, const unsigned char*, unsigned long);
    int (*done)(hash_state*, unsigned char*);
    unsigned char pad2[0x10];
} HashDescriptor;

extern "C" HashDescriptor DAT_1466a3c30[];
extern "C" void FUN_1426b57b0(const char*, const char*, int);
extern "C" int FUN_1426cdcf0(int);
extern "C" char DAT_143057778[];
extern "C" char DAT_143057788[];
extern "C" char DAT_143067b90[];
extern "C" char DAT_143079610[];
extern "C" void* const DAT_142c17b00;
extern "C" void* const DAT_142c17af8;

extern "C" int FUN_1426e1220(int hash, const unsigned char* in,
                               unsigned long inlen, unsigned char* out,
                               unsigned long* outlen)
{
    hash_state* md;
    int err;

    if (in == NULL) {
        FUN_1426b57b0(DAT_143057778, DAT_143079610, 0x21);
    }
    if (out == NULL) {
        FUN_1426b57b0(DAT_143057788, DAT_143079610, 0x22);
    }
    if (outlen == NULL) {
        FUN_1426b57b0(DAT_143067b90, DAT_143079610, 0x23);
    }

    if ((err = FUN_1426cdcf0(hash)) != 0) {
        return err;
    }

    if (*outlen < DAT_1466a3c30[hash].hashsize) {
        *outlen = DAT_1466a3c30[hash].hashsize;
        return 6;
    }

    md = (hash_state*)((void* (__cdecl*)(size_t))DAT_142c17b00)(sizeof(hash_state));
    if (md == NULL) {
        return 13;
    }

    if ((err = DAT_1466a3c30[hash].init(md)) != 0) {
        goto LBL_ERR;
    }
    if ((err = DAT_1466a3c30[hash].process(md, in, inlen)) != 0) {
        goto LBL_ERR;
    }
    err = DAT_1466a3c30[hash].done(md, out);
    *outlen = DAT_1466a3c30[hash].hashsize;
LBL_ERR:
    ((void (__cdecl*)(void*))DAT_142c17af8)(md);
    return err;
}
}   // namespace f4m_1426e1220

// @f4 0x1426e1350
namespace f4m_1426e1350 {
// src: LibTomCrypt (src/misc/zeromem.c, named by the assertion strings in the executable): zeroes a buffer one
// byte at a time through a volatile pointer so the clearing is not optimised away; LTC_ARGCHKVD on the buffer.

extern "C" void FUN_1426b57b0(const char* v, const char* s, int d);   // crypt_argchk

extern "C" void zeromem(volatile char* out, size_t outlen)
{
    if (!(out != ((void*)0)))
        FUN_1426b57b0("out != ((void *)0)", "src\\misc\\zeromem.c", 26);
    while (outlen-- > 0)
        *out++ = 0;
}
}   // namespace f4m_1426e1350

// @f4 0x1426e1400
namespace f4m_1426e1400 {
extern "C" const char DAT_14306a278[];
extern int FUN_14269fb10(void* object, const char* name, int** value);
extern void FUN_142694bc0(void* context, const char* format, const char* owner, const char* name);

typedef void (*MemberFn)(int* value, void* arg, void* error, void* context);

bool FUN_1426e1400(void** self, const char* name, MemberFn callback, void* arg)
{
    int* value;
    if (FUN_14269fb10(self[1], name, &value) == 0) {
        if (*value != 6) {
            callback(value, arg, self[2], self[3]);
            return *(uint64_t*)self[2] ? false : true;
        }
    } else {
        FUN_142694bc0(self[3], DAT_14306a278, (const char*)self[0], name);
        *(uint64_t*)self[2] = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426e1400

// @f4 0x1426e14a0
namespace f4m_1426e14a0 {
struct JsonValue
{
    uint32_t type;
};

struct JsonError
{
    uint64_t code;
};

struct ErrorText;

struct JsonFieldReader
{
    const char* objectName;
    const JsonValue* object;
    JsonError* error;
    ErrorText* errorText;
};

typedef void (*ReadJsonValue)(const JsonValue* value, void* destination,
                              JsonError* error, ErrorText* errorText);

int32_t FUN_14269fb10(const JsonValue* object, const char* name, const JsonValue** field);
ErrorText* FUN_142694bc0(ErrorText* output, const char* format, ...);

bool FUN_1426e14a0(JsonFieldReader* reader, const char* name, ReadJsonValue read,
                   void* destination, bool optional, bool skipNull)
{
    const JsonValue* value;
    if (FUN_14269fb10(reader->object, name, &value) == 0)
    {
        if (!skipNull || value->type != 6)
        {
            read(value, destination, reader->error, reader->errorText);
            return reader->error->code == 0;
        }
    }
    else if (!optional)
    {
        FUN_142694bc0(reader->errorText, "%s: \"%s\" not found in JSON", reader->objectName, name);
        reader->error->code = 0x2000000000005ULL;
    }
    return false;
}
}   // namespace f4m_1426e14a0

// @f4 0x1426e1550
namespace f4m_1426e1550 {
struct JsonNode {
    int type;
};

struct Status {
    unsigned long long code;
    bool IsClear() const { return code == 0; }
};

struct ParseCtx {
    const char* name;
    void* root;
    Status* status;
    void* log;
};

typedef void (*ReadFn)(JsonNode* node, void* arg, Status* status, void* log);

int FUN_14269fb10(void* root, const char* key, JsonNode** out);
void FUN_142694bc0(void* log, const char* fmt, const char* name, const char* key);

bool FUN_1426e1550(ParseCtx* self, const char* key, ReadFn read, void* arg)
{
    JsonNode* node;
    if (FUN_14269fb10(self->root, key, &node) == 0) {
        if (node->type == 6) {
            return false;
        }
        read(node, arg, self->status, self->log);
        return self->status->code ? false : true;
    }
    FUN_142694bc0(self->log, "%s: \"%s\" not found in JSON", self->name, key);
    self->status->code = 0x2000000000005ULL;
    return false;
}
}   // namespace f4m_1426e1550

// @f4 0x1426e15f0
namespace f4m_1426e15f0 {
struct Arg;
void FUN_1426e1610(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void FUN_1426e15f0(Arg* a, Arg* b, Arg* c, Arg* d)
{
    FUN_1426e1610(a, b, c, d, false);
}
}   // namespace f4m_1426e15f0

// @f4 0x1426e1880
namespace f4m_1426e1880 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* __restrict m20; // +0x20
    unsigned char m28; // +0x28
    uint8_t pad29[0x3f];
    void* volatile m68; // +0x68
    void* volatile m70; // +0x70
    void* m78; // +0x78
    void* m80; // +0x80
    volatile uint8_t m88; // +0x88
    uint8_t pad89[0x57];
    void* me0; // +0xe0
    volatile unsigned char me8; // +0xe8
    bool pade9[0xff];
    void* volatile m1e8; // +0x1e8
    void* volatile m1f0; // +0x1f0
    void* m1f8; // +0x1f8
    void* volatile m200; // +0x200
    unsigned char m208; // +0x208
    __forceinline Object& operator=(const Object& rhs_) { m8 = rhs_.m8; m10 = rhs_.m10; m18 = (&rhs_.m18)[0]; m20 = rhs_.m20; m28 = rhs_.m28; m68 = rhs_.m68; m70 = rhs_.m70; m78 = rhs_.m78; m80 = rhs_.m80; m88 = rhs_.m88; me0 = rhs_.me0; me8 = rhs_.me8; m1e8 = rhs_.m1e8; m1f0 = rhs_.m1f0; m1f8 = rhs_.m1f8; m200 = rhs_.m200; m208 = rhs_.m208; memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); memcpy(pad89, rhs_.pad89, sizeof(pad89)); memcpy(pade9, (&rhs_.pade9)[0], sizeof(pade9)); return *this; }
    __forceinline Object(const Object& rhs_) : m8(rhs_.m8), m10(rhs_.m10), m18(rhs_.m18), m20(rhs_.m20), m28(rhs_.m28), m70(rhs_.m70), m78(rhs_.m78), m80(rhs_.m80), m88(rhs_.m88), me0(rhs_.me0), me8(rhs_.me8), m1f8(rhs_.m1f8), m208(rhs_.m208) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(pad29, rhs_.pad29, sizeof(pad29)); memcpy(pad89, (&rhs_.pad89)[0], sizeof(pad89)); memcpy(pade9, rhs_.pade9, sizeof(pade9)); }
    Object() {}
};


static __forceinline void Help_1(Object*& apArg1)
{
    apArg1->m10 = apArg1->m8;
    (&apArg1->m70)[0] = 0;
    apArg1->m78 = 0;
    apArg1->m80 = 0;
}

static __forceinline void Help_2(Object* apArg1)
{
    apArg1->m1f8 = 0;
    (&apArg1->m200)[0] = 0;
    apArg1->m208 = 0;
}

static inline void Help_3(Object*& apArg1)
{
    apArg1->m10 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m28)[0] = 0;
    apArg1->m68 = 0;
}

void* FUN_1426e1880(Object* apArg1)
{
    void* ret_p2;
    if (apArg1)
    {
        apArg1->m8 = 0;
        apArg1->m18 = 0;
        Help_3(apArg1);
        Help_1(apArg1);
        apArg1->m88 = 0;
        apArg1->m70 = apArg1->m68;
        (&apArg1->me0)[0] = 0;
        apArg1->me8 = 0;
        apArg1->m1e8 = 0;
        (&apArg1->m1f0)[0] = 0;
        Help_2(apArg1);
        apArg1->m1f0 = (&apArg1->m1e8)[0];
        ret_p2 = apArg1; goto exit_p2;
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426e1880

// @f4 0x1426e1920
namespace f4m_1426e1920 {
struct Object;

struct Object
{
    void* volatile m0; // +0x0
    void* volatile m8; // +0x8
    void* volatile m10; // +0x10
    void* volatile m18; // +0x18
    volatile unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    void* volatile m30; // +0x30
    void* volatile m38; // +0x38
    void* volatile m40; // +0x40
    void* volatile m48; // +0x48
    volatile unsigned char m50; // +0x50
    uint8_t pad51[0x17];
    void* volatile m68; // +0x68
    void* volatile m70; // +0x70
    void* volatile m78; // +0x78
    void* volatile m80; // +0x80
    volatile unsigned char m88; // +0x88
};


void* FUN_1426e1920(Object* apArg1)
{
    void* ret_p2;
    if (apArg1 != 0)
    {
        apArg1->m0 = 0;
        apArg1->m8 = 0;
        apArg1->m10 = 0;
        apArg1->m18 = 0;
        (&apArg1->m20)[0] = 0;
        apArg1->m8 = apArg1->m0;
        apArg1->m30 = 0;
        apArg1->m38 = 0;
        apArg1->m40 = 0;
        apArg1->m48 = 0;
        apArg1->m50 = 0;
        apArg1->m38 = apArg1->m30;
        apArg1->m68 = 0;
        (&apArg1->m70)[0] = 0;
        apArg1->m78 = 0;
        apArg1->m80 = 0;
        apArg1->m88 = 0;
        apArg1->m70 = apArg1->m68;
        { ret_p2 = apArg1; goto exit_p2; }
    }
    ret_p2 = 0;
    exit_p2:
    return ret_p2;
}
}   // namespace f4m_1426e1920

// @f4 0x1426e1990
namespace f4m_1426e1990 {
// A 32-bit value.
struct Value_1426e1990
{
	unsigned int m_value;  // 00

	Value_1426e1990(const Value_1426e1990& a_other) : m_value(a_other.m_value) {}
};

// Constructs a copy of the value in place at the given storage (placement new; nothing for null storage).
Value_1426e1990* FUN_1426e1990(void* a_where, const Value_1426e1990& a_value)
{
	return new (a_where) Value_1426e1990(a_value);
}
}   // namespace f4m_1426e1990

// @f4 0x1426e19a0
namespace f4m_1426e19a0 {
void** FUN_1426e19a0(void** target, void* const* source)
{
    void** result = target;
    if (result)
        *result = *source;
    else
        result = 0;
    return result;
}
}   // namespace f4m_1426e19a0

// @f4 0x1426e19c0
namespace f4m_1426e19c0 {
// Returns the object it is handed unchanged.
void* FUN_1426e19c0(void* object)
{
    return object;
}
}   // namespace f4m_1426e19c0

// @f4 0x1426e19d0
namespace f4m_1426e19d0 {
// Returns the object it is handed unchanged.
void* FUN_1426e19d0(void* object)
{
    return object;
}
}   // namespace f4m_1426e19d0

// @f4 0x1426e19e0
namespace f4m_1426e19e0 {
// Returns the object it is handed unchanged.
void* FUN_1426e19e0(void* object)
{
    return object;
}
}   // namespace f4m_1426e19e0

// @f4 0x1426e19f0
namespace f4m_1426e19f0 {
struct FUN_1426e19f0_Optional {
    uint32_t value;
    uint8_t hasValue;
};

// Move-constructs an optional value: copies the flag, takes the value and clears the source.
FUN_1426e19f0_Optional* FUN_1426e19f0(FUN_1426e19f0_Optional* self, FUN_1426e19f0_Optional* other)
{
    self->hasValue = other->hasValue;
    if (other->hasValue) {
        self->value = other->value;
        other->hasValue = 0;
    }
    return self;
}
}   // namespace f4m_1426e19f0

// @f4 0x1426e1a10
namespace f4m_1426e1a10 {
struct Object_1426e1a10
{
    Object_1426e1a10* FUN_1426e1a10();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1426e1a10* Object_1426e1a10::FUN_1426e1a10()
{
    value = 0;
    return this;
}
}   // namespace f4m_1426e1a10

// @f4 0x1426e1a20
namespace f4m_1426e1a20 {
struct FlagValue
{
    uint32_t unknown000;
    uint8_t unknown004;
};

FlagValue* FUN_1426e1a20(FlagValue* object, FlagValue* source)
{
    object->unknown004 = source->unknown004;
    if (source->unknown004)
    {
        object->unknown000 = source->unknown000;
        source->unknown004 = 0;
    }
    return object;
}
}   // namespace f4m_1426e1a20

// @f4 0x1426e1a40
namespace f4m_1426e1a40 {
struct Object_1426e1a40
{
    Object_1426e1a40* FUN_1426e1a40();

    uint8_t unk00[0x4];
    uint8_t value; // 0x04
};

// Constructor: sets the field at 0x4 to 0.
Object_1426e1a40* Object_1426e1a40::FUN_1426e1a40()
{
    value = 0;
    return this;
}
}   // namespace f4m_1426e1a40

// @f4 0x1426e1a50
namespace f4m_1426e1a50 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_1426e1a50(TargetStruct* self, void* arg1, void* arg2, uint64_t arg3, void* arg4)
{
    self->unk00 = reinterpret_cast<uint64_t>(arg1);
    self->unk08 = reinterpret_cast<uint64_t>(arg2);
    self->unk10 = arg3;
    self->unk18 = reinterpret_cast<uint64_t>(arg4);

    return self;
}
}   // namespace f4m_1426e1a50

// @f4 0x1426e1a70
namespace f4m_1426e1a70 {
struct Cursor_1426e1a70
{
    void* volatile head;    // 0x00
    void* volatile tail;    // 0x08
    void* a;                // 0x10
    void* b;                // 0x18
    volatile char flag;              // 0x20

    void Reset()
    {
        head = 0;
        tail = 0;
        a = 0;
        b = 0;
        flag = 0;
        tail = head;
    }
};

struct Big_1426e1a70
{
    char pad00[8];
    Cursor_1426e1a70 first;             // 0x08
    char pad30[0x68 - 0x30];
    Cursor_1426e1a70 second;            // 0x68
    char pad90[0xe0 - 0x90];
    void* extra;                        // 0xe0
    char extraFlag;                     // 0xe8
    char padE9[0x1e8 - 0xe9];
    Cursor_1426e1a70 third;             // 0x1e8
};

Big_1426e1a70* FUN_1426e1a70(Big_1426e1a70* self)
{
    self->first.Reset();
    self->second.Reset();
    self->extra = 0;
    self->extraFlag = 0;
    self->third.Reset();
    return self;
}
}   // namespace f4m_1426e1a70

// @f4 0x1426e1af0
namespace f4m_1426e1af0 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1426e1af0(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426e1af0

// @f4 0x1426e1b00
namespace f4m_1426e1b00 {
struct StandInStruct {
    uint8_t pad0[0x4];
    uint8_t field4;
};

void FUN_1426e1b00(StandInStruct* obj)
{
    if (obj->field4 != 0)
    {
        obj->field4 = 0;
    }
}
}   // namespace f4m_1426e1b00

// @f4 0x1426e1b10
namespace f4m_1426e1b10 {
void* FUN_1426dea10(void* a, void* b, void* c, void* d, bool flag);

// Calls FUN_1426dea10 with a null fourth argument and the flag clear.
void* FUN_1426e1b10(void* a, void* b, void* c)
{
    return FUN_1426dea10(a, b, c, 0, false);
}
}   // namespace f4m_1426e1b10

// @f4 0x1426e1b30
namespace f4m_1426e1b30 {
// JSON-to-struct converter of the bnet layer: reads the "type" member of a
// details block, then fills the matching details record. Names are reasoned
// from the strings the function uses.

namespace bnet
{
    class ElementNode
    {
    public:
        enum Type { kNull = 6 };   // guess: a JSON null value

        int eType;
    };
}

struct ParseContext_1426e1b30
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// Tagged union: one of two details records is built in place in the storage,
// eType says which one (0 or 1).
struct Details_1426e1b30
{
    uint64_t aStorage[0x47];   // raw in-place storage for the active record (0x238 bytes)
    int eType;
};

typedef void (*TypeFn_1426e1b30)();

void FUN_1426e2070();
bool FUN_1426e1610(ParseContext_1426e1b30* apCtx, const char* apName, TypeFn_1426e1b30 apFn, int* apType, bool abQuiet);
int FUN_14269fb10(bnet::ElementNode* apNode, const char* apName, bnet::ElementNode** appResult);
void* FUN_1426e1880(void* apStorage);   // builds record 0 in place
void* FUN_1426e1920(void* apStorage);   // builds record 1 in place
void FUN_1426e1c70(const bnet::ElementNode* apNode, Details_1426e1b30* apDetails, uint64_t* apErrorOut, void* apLog);
void FUN_1426d83e0(const bnet::ElementNode* apNode, Details_1426e1b30* apDetails, uint64_t* apErrorOut, void* apLog);
void FUN_142694bc0(void* apLog, const char* apFormat, const char* apA, const char* apB);

// src: exe string "ConvertDetails" (the name this function gives itself in its error log)
void ConvertDetails(bnet::ElementNode* apNode, Details_1426e1b30* apDetails, uint64_t* apErrorOut, void* apLog)
{
    ParseContext_1426e1b30 kCtx;
    kCtx.pName = "ConvertDetails";
    kCtx.pNode = apNode;
    kCtx.pErrorOut = apErrorOut;
    kCtx.pLog = apLog;

    {
        int eType;
        if (!FUN_1426e1610(&kCtx, "type", FUN_1426e2070, &eType, false))
            return;
        apDetails->eType = eType;
    }

    bool bOk;
    switch (apDetails->eType)
    {
    case 0:
        {
            FUN_1426e1880(apDetails->aStorage);
            bnet::ElementNode* pDetails;
            if (FUN_14269fb10(apNode, "details", &pDetails) == 0)
            {
                if (pDetails->eType == bnet::ElementNode::kNull)
                    return;
                FUN_1426e1c70(pDetails, apDetails, apErrorOut, apLog);
                bOk = *apErrorOut == 0;
            }
            else
            {
                FUN_142694bc0(apLog, "%s: \"%s\" not found in JSON", "ConvertDetails", "details");
                *apErrorOut = 0x2000000000005ull;
                return;
            }
        }
        break;
    case 1:
        {
            FUN_1426e1920(apDetails->aStorage);
            bnet::ElementNode* pDetails;
            if (FUN_14269fb10(apNode, "details", &pDetails) == 0)
            {
                if (pDetails->eType == bnet::ElementNode::kNull)
                    return;
                FUN_1426d83e0(pDetails, apDetails, apErrorOut, apLog);
                bOk = *apErrorOut == 0;
            }
            else
            {
                FUN_142694bc0(apLog, "%s: \"%s\" not found in JSON", "ConvertDetails", "details");
                *apErrorOut = 0x2000000000005ull;
                return;
            }
        }
        break;
    default:
        bOk = true;
        break;
    }
    if (bOk)
        *apErrorOut = 0;
}
}   // namespace f4m_1426e1b30

// @f4 0x1426e1c70
namespace f4m_1426e1c70 {
namespace bnet {
class ElementNode;
class ErrorMessage;
enum BNetError : uint64_t { kSuccess = 0, kMissingField = 0x2000000000005ULL };
struct JsonSubString {
    const char* text;
    size_t length;
    JsonSubString() : text(0), length(0) {}
};
template <size_t N> struct EntitlementString {
    char* first;
    char* last;
    char* limit;
    size_t length;
    char local[N];
};
struct EntitlementsType {
    enum Status { kUnknown };
    uint64_t id;
    EntitlementString<56> name;
    Status status;
    EntitlementString<80> businessId;
    EntitlementString<240> inGameId;
    EntitlementString<40> categoryName;
    bool consumable, stackable;
};
template <class T, int> class Optional;
extern Optional<EntitlementsType::Status, 1> FUN_142612800(const char*);
struct Conversion {
    const char* name;
    const ElementNode* node;
    BNetError* result;
    ErrorMessage* errors;
};
extern bool FUN_1426c8f90(const Conversion*, const char*, Optional<EntitlementsType::Status, 1> (*)(const char*), EntitlementsType::Status&, bool);
extern int FUN_1426a0030(const ElementNode*, const char*, JsonSubString*);
extern void FUN_1426a1120(const JsonSubString*, EntitlementString<56>*);
extern void FUN_1426c9710(const JsonSubString*, EntitlementString<80>*);
extern void FUN_1426c9530(const JsonSubString*, EntitlementString<240>*);
extern void FUN_1426629d0(const JsonSubString*, EntitlementString<40>*);
extern bool FUN_1426de750(const Conversion*, const char*, bool&, bool);
extern bool FUN_1426dea10(const Conversion*, const char*, uint64_t&, unsigned, bool);
extern ErrorMessage* FUN_142694bc0(ErrorMessage*, const char*, ...);

static __forceinline void missing(ErrorMessage& errors, BNetError& result, const char* name, const char* key) {
    FUN_142694bc0(&errors, "%s: \"%s\" not found in JSON", name, key);
    result = kMissingField;
}

// src: string "ConvertEntitlement"
void ConvertEntitlement(const ElementNode* node, EntitlementsType& entitlement, BNetError& result, ErrorMessage& errors) {
    const char* name = "ConvertEntitlement";
    Conversion convertBool;
    Conversion convertId;
    {
        Conversion convertEnum = { name, node, &result, &errors };
        convertBool = convertEnum;
        convertId = convertEnum;
        if (!FUN_1426c8f90(&convertEnum, "status", FUN_142612800, entitlement.status, false))
            return;
    }

    {
        JsonSubString value;
        if (FUN_1426a0030(node, "name", &value) == 0)
            FUN_1426a1120(&value, &entitlement.name);
        else
            return missing(errors, result, name, "name");
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "business_id", &value))
            FUN_1426c9710(&value, &entitlement.businessId);
    }
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "in_game_id", &value))
            FUN_1426c9530(&value, &entitlement.inGameId);
    }
    if (!FUN_1426de750(&convertBool, "stackable", entitlement.stackable, false) ||
        !FUN_1426de750(&convertBool, "consumable", entitlement.consumable, false) ||
        !FUN_1426dea10(&convertId, "id", entitlement.id, 0, false))
        return;
    {
        JsonSubString value;
        if (!FUN_1426a0030(node, "category_name", &value)) {
            FUN_1426629d0(&value, &entitlement.categoryName);
            result = kSuccess;
        } else {
            missing(errors, result, name, "category_name");
        }
    }
}
}
}   // namespace f4m_1426e1c70

// @f4 0x1426e1e80
namespace f4m_1426e1e80 {
// JSON-to-struct converter of the bnet layer: fills an entitlement item record
// from its JSON node. Names are reasoned from the strings the function uses.

namespace bnet
{
    class ElementNode;
}

// What the field readers need to report errors: the converter name, the JSON
// node, the error code to set and the log.
struct ParseContext_1426e1e80
{
    const char*         pName;
    bnet::ElementNode*  pNode;
    uint64_t*           pErrorOut;
    void*               pLog;
};

// A string value inside the JSON text (not terminated).
struct StringView_1426e1e80
{
    const char* pText;
    uint64_t    uiLength;
};

struct OptionalUInt64_1426e1e80
{
    uint64_t uiValue;
    bool     bHasValue;

    void Set(uint64_t auiValue)
    {
        uiValue = auiValue;
        if (!bHasValue)
            bHasValue = true;
    }
};

// bnet fixed string with 16 bytes of inline storage.
struct FixedString16_1426e1e80
{
    char*       pFirst;
    char*       pLast;
    char*       pEnd;
    uint64_t    uiSize;
    char        aStorage[16];   // inline buffer used for short strings
};

// Tagged union (same layout as the one ConvertDetails fills): one of two
// details records is built in place in the storage, eType says which one.
struct ItemDetails_1426e1e80
{
    uint64_t aStorage[0x47];   // raw in-place storage for the active record (0x238 bytes)
    int eType;
};

struct Item_1426e1e80
{
    uint64_t                    uiFulfillmentId;    // 0x000
    FixedString16_1426e1e80     kDeliverableId;     // 0x008
    ItemDetails_1426e1e80       kDetails;           // 0x038
    int32_t                     iQuantity;          // 0x278
    uint32_t                    uiUnknown27C;       // 0x27C: meaning unknown
    bool                        bRepeatable;        // 0x280
    OptionalUInt64_1426e1e80    kDisplayPriority;   // 0x288
};

bool FUN_1426dea10(ParseContext_1426e1e80* apCtx, const char* apName, uint64_t* apValue, bool abOptional, bool abNullable);
bool FUN_1426de910(ParseContext_1426e1e80* apCtx, const char* apName, int32_t* apValue, bool abOptional);
bool FUN_1426de890(ParseContext_1426e1e80* apCtx, const char* apName, int32_t* apValue, bool abOptional);
int FUN_1426a0030(bnet::ElementNode* apNode, const char* apName, StringView_1426e1e80* apValue);
void FUN_1426d7da0(const StringView_1426e1e80* apValue, FixedString16_1426e1e80* apString);   // unescapes the JSON string
void FUN_1426e1b30(bnet::ElementNode* apNode, ItemDetails_1426e1e80* apDetails, uint64_t* apErrorOut, void* apLog);
void FUN_142694bc0(void* apLog, const char* apFormat, const char* apA, const char* apB);

// src: exe string "ConvertItem" (the name this function gives itself in its error log)
void ConvertItem(bnet::ElementNode* apNode, Item_1426e1e80* apItem, uint64_t* apErrorOut, void* apLog)
{
    // One reader context per value type read (bool, int, uint64).
    ParseContext_1426e1e80 kBoolCtx = { "ConvertItem", apNode, apErrorOut, apLog };
    ParseContext_1426e1e80 kIntCtx = { "ConvertItem", apNode, apErrorOut, apLog };
    ParseContext_1426e1e80 kCtx = { "ConvertItem", apNode, apErrorOut, apLog };

    if (!FUN_1426dea10(&kCtx, "fulfillment_id", &apItem->uiFulfillmentId, false, false))
        return;

    StringView_1426e1e80 kDeliverableId = { 0, 0 };
    if (FUN_1426a0030(apNode, "deliverable_id", &kDeliverableId) == 0)
    {
        FUN_1426d7da0(&kDeliverableId, &apItem->kDeliverableId);

        FUN_1426e1b30(apNode, &apItem->kDetails, apErrorOut, apLog);
        if (*apErrorOut != 0)
            return;

        int32_t iRepeatable;
        if (!FUN_1426de910(&kBoolCtx, "repeatable", &iRepeatable, false))
            return;
        apItem->bRepeatable = iRepeatable != 0;

        if (!FUN_1426de890(&kIntCtx, "quantity", &apItem->iQuantity, false))
            return;

        uint64_t uiDisplayPriority;
        if (FUN_1426dea10(&kCtx, "display_priority", &uiDisplayPriority, true, true))
            apItem->kDisplayPriority.Set(uiDisplayPriority);

        *apErrorOut = 0;
        return;
    }

    FUN_142694bc0(apLog, "%s: \"%s\" not found in JSON", "ConvertItem", "deliverable_id");
    *apErrorOut = 0x2000000000005ull;
}
}   // namespace f4m_1426e1e80
