// src/f4staging/f4blk_1423d0000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423d72a0
namespace f4m_1423d72a0 {
struct Record_1423d72a0
{
    unsigned char unknown[0x58];
    unsigned __int64 value;
};

void FUN_1423d72a0(const Record_1423d72a0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72a0

// @f4 0x1423d72b0
namespace f4m_1423d72b0 {
struct Record_1423d72b0
{
    unsigned char unknown[0x58];
    double value;
};

void FUN_1423d72b0(Record_1423d72b0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72b0

// @f4 0x1423d72c0
namespace f4m_1423d72c0 {
struct Record_1423d72c0
{
    unsigned char unknown[0x40];
    unsigned __int64 value;
};

void FUN_1423d72c0(const Record_1423d72c0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72c0

// @f4 0x1423d72d0
namespace f4m_1423d72d0 {
struct Record_1423d72d0
{
    unsigned char unknown[0x40];
    double value;
};

void FUN_1423d72d0(Record_1423d72d0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72d0

// @f4 0x1423d72e0
namespace f4m_1423d72e0 {
struct Record_1423d72e0
{
    unsigned char unknown[0x48];
    unsigned __int64 value;
};

void FUN_1423d72e0(const Record_1423d72e0* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d72e0

// @f4 0x1423d72f0
namespace f4m_1423d72f0 {
struct Record_1423d72f0
{
    unsigned char unknown[0x48];
    double value;
};

void FUN_1423d72f0(Record_1423d72f0* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d72f0

// @f4 0x1423d7300
namespace f4m_1423d7300 {
struct Record_1423d7300
{
    unsigned char unknown[0x50];
    unsigned __int64 value;
};

void FUN_1423d7300(const Record_1423d7300* self, unsigned __int64* result)
{
    *result = self->value;
}
}   // namespace f4m_1423d7300

// @f4 0x1423d7310
namespace f4m_1423d7310 {
struct Record_1423d7310
{
    unsigned char unknown[0x50];
    double value;
};

void FUN_1423d7310(Record_1423d7310* self, void*, double value)
{
    self->value = value;
}
}   // namespace f4m_1423d7310

// @f4 0x1423d7320
namespace f4m_1423d7320 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146593370;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7320(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593370)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7320

// @f4 0x1423d7390
namespace f4m_1423d7390 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146593280;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7390(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593280)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7390

// @f4 0x1423d7400
namespace f4m_1423d7400 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146593388;
extern void (*DAT_146593380)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423d7400(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146593380(DAT_146593388 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d7400

// @f4 0x1423d7490
namespace f4m_1423d7490 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146593298;
extern void (*DAT_146593290)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423d7490(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146593290(DAT_146593298 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d7490

// @f4 0x1423d7520
namespace f4m_1423d7520 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592e70;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7520(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592e70)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7520

// @f4 0x1423d7590
namespace f4m_1423d7590 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146593390;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7590(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593390)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7590

// @f4 0x1423d7600
namespace f4m_1423d7600 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d7600
{
    virtual ~NativeBaseA_1423d7600();
};

struct NativeBaseB_1423d7600
{
    virtual ~NativeBaseB_1423d7600();
};

struct NativeTarget_1423d7600 : NativeBaseA_1423d7600, NativeBaseB_1423d7600
{
};

extern void (NativeTarget_1423d7600::*DAT_1465932a0)(bool& result);

struct CallState_1423d7600
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d7600
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d7600* target;  // 0x10
};

struct ResultValue_1423d7600
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d7600(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d7600
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d7600 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d7600* state;
    ResultSlot_1423d7600* out;
    bool result;
};

void FUN_1423d7600(void* self, CallState_1423d7600* state, CallArgs_1423d7600* args, ResultSlot_1423d7600* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_1465932a0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d7600* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d7600(flag);
    }
}
}   // namespace f4m_1423d7600

// @f4 0x1423d7670
namespace f4m_1423d7670 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn DAT_146593080;
extern int32_t DAT_146593088;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423d7670(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_146593080(holder->unk10 + DAT_146593088, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d7670

// @f4 0x1423d7720
namespace f4m_1423d7720 {
extern "C" {
    extern void (*DAT_146593000)(void* target, void** out);
    extern int32_t DAT_146593008;
}

void FUN_142081560(void* context, void* object);
void FUN_1420c6790(void* object);

struct RefObject {
    uint8_t pad[0x20];
    uint32_t refCount;
};

struct Holder {
    uint8_t pad[0x10];
    void* base;
};

struct Caller {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Frame {
    Caller* caller;
    void* target;
    RefObject* value;
    void* spare;
};

void FUN_1423d7720(void* context, Caller* caller, Holder* holder, void* target)
{
    Frame frame;
    frame.caller = caller;
    frame.target = target;
    frame.value = 0;
    DAT_146593000((void*)((int64_t)DAT_146593008 + (int64_t)holder->base), (void**)&frame.value);
    if (frame.caller->flag == 0) {
        void* t = frame.target;
        RefObject* extra = frame.value;
        if (extra != 0) {
            ++extra->refCount;
            extra->refCount &= 0x8fbfffffu;
        }
        FUN_142081560(t, extra);
        if (extra != 0 && ((uintptr_t)extra & 1) == 0) {
            uint32_t count = extra->refCount;
            if ((count & 0x3fffff) != 0) {
                --count;
                extra->refCount = count;
                FUN_1420c6790(extra);
            }
        }
    }
    RefObject* v = frame.value;
    if (v != 0 && ((uintptr_t)v & 1) == 0) {
        uint32_t count = v->refCount;
        if ((count & 0x3fffff) != 0) {
            --count;
            v->refCount = count;
            FUN_1420c6790(v);
        }
    }
}
}   // namespace f4m_1423d7720

// @f4 0x1423d77d0
namespace f4m_1423d77d0 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_1465933a8;
extern void (*DAT_1465933a0)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423d77d0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_1465933a0(DAT_1465933a8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d77d0

// @f4 0x1423d7860
namespace f4m_1423d7860 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool FUN_142086f10(Unknown* arg);
extern int DAT_1465932b8;
extern void (*DAT_1465932b0)(char* destination, char* text, bool flag);

void FUN_1423d7860(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465932b0(data + DAT_1465932b8, text, flag);
}
}   // namespace f4m_1423d7860

// @f4 0x1423d7970
namespace f4m_1423d7970 {
struct Object {
    char pad[0xa8];
    uint8_t disabled;
};

struct Source {
    char pad[0x10];
    int64_t base;
};

struct Request {
    Object* object;
    void* target;
    double amount;
};

double FUN_1421ae900(void* first, Object* object, Source* source);
void FUN_1420872e0(void* context, uint32_t* count, double* amount);
extern int DAT_146592e88;
extern void (*DAT_146592e80)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423d7970(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
{
    int64_t base = source->base;
    Request request;

    request.amount = FUN_1421ae900(first, object, source);
    request.object = object;
    request.target = target;
    if (count > 0) {
        FUN_1420872e0(context, &count, &request.amount);
    }
    if (object->disabled == 0) {
        DAT_146592e80(DAT_146592e88 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d7970

// @f4 0x1423d7a00
namespace f4m_1423d7a00 {
extern int DAT_1465933b8;
extern void (*DAT_1465933b0)(long long, unsigned int*);

struct Context {
    unsigned char field_00[0xa8];
    unsigned char disabled;
};

struct Source {
    long long field_00;
    long long field_08;
    long long offset;
};

struct Value16 {
    unsigned int code;
    unsigned int field_04;
    long long field_08;
};

struct Record {
    unsigned int flags;
    unsigned int field_04;
    long long field_08;
    Value16 value;
};

struct Lookup {
    Context* context;
    Record* record;
    unsigned int code;
};

// Looks up a value through the global callback and stores it in the record unless the context is disabled.
void FUN_1423d7a00(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_1465933b0(static_cast<long long>(DAT_1465933b8) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe3) | 3;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d7a00

// @f4 0x1423d7a70
namespace f4m_1423d7a70 {
// Scaleform::GFx::AS3::ThunkFunc0<Scaleform::GFx::AS3::Instances::fl_filters::DropShadowFilter, 14, bool>::Func
// Unboxes no arguments, calls the native accessor at its thunk offset and
// stores the returned bool into the result value. // src: PDB 1.10.155

// src: PDB 1.10.155
union VU1
{
    bool VBool;
    int VInt;
    unsigned int VUInt;
    char* VStr;
    void* VObj;
    double VNumber;
};

// src: PDB 1.10.155
struct VSUnion
{
    VU1 _1;
    void* _2;
};

// src: PDB 1.10.155
union VU
{
    VSUnion VS;
};

// ActionScript value: type flags followed by a 16-byte union. // src: PDB 1.10.155
struct Value
{
    unsigned int Flags;   // +0x00
    unsigned int m_pad04; // +0x04
    void* m_pad08;        // +0x08
    VU value;             // +0x10
};

// src: PDB 1.10.155
struct VM
{
    char pad[0xa8];
    bool HandleException; // +0xa8
};

// Argument collector of the thunk: the VM and result so the callee can be
// checked for a thrown exception, plus the native result storage. // src: PDB 1.10.155
template <class R>
struct UnboxArgV0
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    R r;           // +0x10
};

extern void (*DAT_1465932c0)(char* instance, bool* result);
extern int DAT_1465932c8;

void FUN_1423d7a70(const void* formal, VM* vm, const Value* obj, Value* result)
{
    UnboxArgV0<bool> args;

    args.Vm = vm;
    char* instance = (char*)obj->value.VS._1.VStr + DAT_1465932c8;
    args.Result = result;
    args.r = false;
    DAT_1465932c0(instance, &args.r);
    if (!args.Vm->HandleException)
    {
        bool bValue = args.r;
        VU returned;
        Value* pResult = args.Result;
        pResult->Flags = pResult->Flags & 0xFFFFFFE0 | 1;
        returned.VS._1.VBool = bValue;
        pResult->value = returned;
    }
}
}   // namespace f4m_1423d7a70

// @f4 0x1423d7ae0
namespace f4m_1423d7ae0 {
struct RefObject
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t refCount;  // 20
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    char* unk10;
};

struct Context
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
    bool unkA8;
};

typedef void (*LookupFn)(char* base, RefObject** out);

extern LookupFn DAT_1465930a0;
extern int32_t DAT_1465930a8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423d7ae0(void* unused, Context* ctx, Holder* holder, void* target)
{
    struct Locals
    {
        Context* ctx;
        void* target;
        RefObject* obj;
    } l;
    l.ctx = ctx;
    l.target = target;
    l.obj = nullptr;
    DAT_1465930a0(holder->unk10 + DAT_1465930a8, &l.obj);
    if (!l.ctx->unkA8) {
        void* t = l.target;
        RefObject* arg = l.obj;
        if (arg) {
            arg->refCount++;
            arg->refCount &= 0x8FBFFFFF;
        }
        FUN_142081560(t, arg);
        ReleaseRef(arg);
    }
    ReleaseRef(l.obj);
}
}   // namespace f4m_1423d7ae0

// @f4 0x1423d7b90
namespace f4m_1423d7b90 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592e90;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7b90(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592e90)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7b90

// @f4 0x1423d7c00
namespace f4m_1423d7c00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// The result of a value conversion.  src: modding community (Buffout 4 PDB)
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}  // src: reasoned (returned through a hidden pointer, so it has a constructor)

    bool result;
};

// An ActionScript 3 value.  src: modding community (Buffout 4 PDB)
class Value {
public:
    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void* GetObject() const { return object; }

    uint32_t flags;    // src: reasoned (the object pointer is at +0x10)
    void* bonus;
    void* object;
};

// The ActionScript 3 virtual machine.  src: RTTI
class VM {
public:
    bool IsException() const { return exceptionPending; }

    uint8_t pad000[0xA8];
    bool exceptionPending;  // src: reasoned (tested before the call)
};

// src: modding community (Buffout 4 PDB)
class ThunkInfo;

namespace Instances {
namespace fl_filters {
// class key unknown (no RTTI)
class __multiple_inheritance GlowFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].FUN_142088350(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::GlowFilter::*DAT_1465933c0)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::GlowFilter, 7, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::GlowFilter* object = static_cast<Instances::fl_filters::GlowFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465933c0)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d7c00

// @f4 0x1423d7c70
namespace f4m_1423d7c70 {
struct Entry {
    char pad[0x10];
    char* data;
};

struct Source {
    char pad[0xa8];
    bool locked;
};

struct Unknown;

bool FUN_142086f10(Unknown* arg);
extern int DAT_1465932d8;
extern void (*DAT_1465932d0)(char* destination, char* text, bool flag);

void FUN_1423d7c70(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465932d0(data + DAT_1465932d8, text, flag);
}
}   // namespace f4m_1423d7c70

// @f4 0x1423d7cd0
namespace f4m_1423d7cd0 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits);
extern const ClassInfo DAT_142f0e0a0;
extern const void* const DAT_142f0ebc0[];
extern const void* const DAT_142f0eb40[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ColorMatrixFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorMatrixFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0ebc0;
    }
    static Pickable<ColorMatrixFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ColorMatrixFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorMatrixFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0eb40;
    }
};
}}

namespace Classes { namespace fl_filters {
class ColorMatrixFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0e0a0 (TypeInfo "ColorMatrixFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ColorMatrixFilter> ClassTraits::fl_filters::ColorMatrixFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ColorMatrixFilter> ctr(new (mh) ColorMatrixFilter(vm, DAT_142f0e0a0));
    Pickable<InstanceTraits::fl_filters::ColorMatrixFilter> itr(new (mh) InstanceTraits::fl_filters::ColorMatrixFilter(vm, DAT_142f0e0a0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d7cd0

// @f4 0x1423d7db0
namespace f4m_1423d7db0 {
// Scaleform AS3 value: only the member read by this thunk. // src: PDB 1.10.155
struct As3Value
{
    char pad[0x10];
    char* str;
};

// Scaleform AS3 VM: only the exception flag read by this thunk. // src: PDB 1.10.155
struct As3Vm
{
    char pad[0xa8];
    unsigned char handleException;
};

// Arguments gathered for the AS3 thunk call. // src: PDB 1.10.155
struct UnboxArgs
{
    As3Vm* vm;
    void* self;
    double value;
};

// src: PDB 1.10.155
extern double FUN_1421ae900();

// src: PDB 1.10.155
extern void FUN_1420872e0(const void* argv, unsigned int* pResult, double* pValue);

extern void (*DAT_146592ea0)(char* thisPtr, void* result, double value);
extern unsigned int DAT_146592ea8;

void FUN_1423d7db0(const void* formal, As3Vm* vm, const As3Value* obj, void* result, unsigned int argc, const void* argv)
{
    char* thisPtr = obj->str;
    As3Vm* savedVm = vm;
    void* savedResult = result;
    UnboxArgs args;
    args.value = FUN_1421ae900();
    args.vm = savedVm;
    args.self = savedResult;
    if (argc > 0)
        FUN_1420872e0(argv, &argc, &args.value);
    if (savedVm->handleException == 0)
        DAT_146592ea0(thisPtr + (int)DAT_146592ea8, args.self, args.value);
}
}   // namespace f4m_1423d7db0

// @f4 0x1423d7e40
namespace f4m_1423d7e40 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d7e40
{
    virtual ~NativeBaseA_1423d7e40();
};

struct NativeBaseB_1423d7e40
{
    virtual ~NativeBaseB_1423d7e40();
};

struct NativeTarget_1423d7e40 : NativeBaseA_1423d7e40, NativeBaseB_1423d7e40
{
};

extern void (NativeTarget_1423d7e40::*DAT_1465933d0)(bool& result);

struct CallState_1423d7e40
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d7e40
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d7e40* target;  // 0x10
};

struct ResultValue_1423d7e40
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d7e40(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d7e40
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d7e40 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d7e40* state;
    ResultSlot_1423d7e40* out;
    bool result;
};

void FUN_1423d7e40(void* self, CallState_1423d7e40* state, CallArgs_1423d7e40* args, ResultSlot_1423d7e40* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_1465933d0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d7e40* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d7e40(flag);
    }
}
}   // namespace f4m_1423d7e40

// @f4 0x1423d7eb0
namespace f4m_1423d7eb0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423d7eb0
{
    virtual ~NativeBaseA_1423d7eb0();
};

struct NativeBaseB_1423d7eb0
{
    virtual ~NativeBaseB_1423d7eb0();
};

struct NativeTarget_1423d7eb0 : NativeBaseA_1423d7eb0, NativeBaseB_1423d7eb0
{
};

extern void (NativeTarget_1423d7eb0::*DAT_1465932e0)(bool& result);

struct CallState_1423d7eb0
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
    uint64_t unknown70;
    uint64_t unknown78;
    uint64_t unknown80;
    uint64_t unknown88;
    uint64_t unknown90;
    uint64_t unknown98;
    uint64_t unknownA0;
    bool failed;  // 0xA8
};

struct CallArgs_1423d7eb0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423d7eb0* target;  // 0x10
};

struct ResultValue_1423d7eb0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423d7eb0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423d7eb0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423d7eb0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423d7eb0* state;
    ResultSlot_1423d7eb0* out;
    bool result;
};

void FUN_1423d7eb0(void* self, CallState_1423d7eb0* state, CallArgs_1423d7eb0* args, ResultSlot_1423d7eb0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_1465932e0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423d7eb0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423d7eb0(flag);
    }
}
}   // namespace f4m_1423d7eb0

// @f4 0x1423d7f20
namespace f4m_1423d7f20 {
struct ScaleformVMState
{
    char unk00[0xa8];
    bool exceptionRaised;
};

union ScaleformValueData
{
    double number;
    struct
    {
        void* first;
        void* second;
    };
};

struct ScaleformValue
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    ScaleformValueData data;

    void SetNumber(double value)
    {
        ScaleformValueData temp;
        temp.number = value;
        flags = (flags & ~0x1bu) | 4;
        data = temp;
    }
};

class __multiple_inheritance ScaleformNumberSetter;
typedef void (ScaleformNumberSetter::*NumberSetterMethod)(double* value);

extern NumberSetterMethod DAT_146592eb0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d7f20(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592eb0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d7f20

// @f4 0x1423d7f90
namespace f4m_1423d7f90 {
namespace Scaleform { namespace GFx { namespace AS3 {

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void* Alloc(size_t size, const void* info);
};

struct VM
{
    char pad00[0x30];
    MemoryHeap* MHeap;
};

struct ClassInfo;

template <class T>
struct Pickable
{
    T* pV;
    explicit Pickable(T* p) : pV(p) {}
};

}}}

using namespace Scaleform::GFx::AS3;

extern "C" void FUN_142166e80(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142166ee0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f0c080;
extern const void* const DAT_142f0e6c0[];
extern const void* const DAT_142f0e720[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilterQuality
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterQuality(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0e6c0;
    }
    static Pickable<BitmapFilterQuality> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilterQuality;
}}

namespace Classes { namespace fl_filters {
class BitmapFilterQuality
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t HIGH;
    uint32_t LOW;
    uint32_t MEDIUM;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilterQuality(ClassTraits::fl_filters::BitmapFilterQuality& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f0e720;
        HIGH = 3;
        LOW = 1;
        MEDIUM = 2;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c080 (TypeInfo "BitmapFilterQuality", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilterQuality> ClassTraits::fl_filters::BitmapFilterQuality::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilterQuality> ctr(new (mh) BitmapFilterQuality(vm, DAT_142f0c080));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_filters::BitmapFilterQuality> itr(static_cast<InstanceTraits::fl_filters::BitmapFilterQuality*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f0c080) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_filters::BitmapFilterQuality> cl(new (mh) Classes::fl_filters::BitmapFilterQuality(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423d7f90
