// src/f4staging/f4blk_1423c0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423c1200
namespace f4m_1423c1200 {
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

extern LookupFn DAT_146592e50;
extern int32_t DAT_146592e58;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c1200(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592e50(holder->unk10 + DAT_146592e58, &l.obj);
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
}   // namespace f4m_1423c1200

// @f4 0x1423c1370
namespace f4m_1423c1370 {
extern int DAT_146592a58;
extern void (*DAT_146592a50)(void*, void*);

void FUN_1423c1370(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592a50(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592a58, apD);
}
}   // namespace f4m_1423c1370

// @f4 0x1423c1640
namespace f4m_1423c1640 {
extern int DAT_146592a68;
extern void (*DAT_146592a60)(void*, void*);

void FUN_1423c1640(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592a60(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592a68, apD);
}
}   // namespace f4m_1423c1640

// @f4 0x1423c17c0
namespace f4m_1423c17c0 {
struct Obj_1423c17c0 {
    char pad[0xa8];
    uint8_t disabled;
};

struct Rec_1423c17c0 {
    char pad[0x10];
    int64_t index;
};

struct Args_1423c17c0 {
    Obj_1423c17c0* self;
    void* key;
    double value;
};

extern double FUN_1421ae900(void* a);
extern void FUN_1420872e0(void* ctx, uint32_t* count, double* value);
extern void (*DAT_146592a70)(int64_t index, void* key, double value);
extern int DAT_146592a78;

void FUN_1423c17c0(void* a, Obj_1423c17c0* self, Rec_1423c17c0* rec, void* key, uint32_t count, void* ctx) {
    int64_t index = rec->index;
    Args_1423c17c0 args;
    args.value = FUN_1421ae900(a);
    args.self = self;
    args.key = key;
    if (count > 0) {
        FUN_1420872e0(ctx, &count, &args.value);
    }
    if (!self->disabled) {
        DAT_146592a70(DAT_146592a78 + index, args.key, args.value);
    }
}
}   // namespace f4m_1423c17c0

// @f4 0x1423c1850
namespace f4m_1423c1850 {
struct AS3Value_1423c1850 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_1423c1850 {
    bool ok;
};

extern "C" {
double FUN_1421ae900();
CheckResult_1423c1850* FUN_1420872e0(const AS3Value_1423c1850* self, CheckResult_1423c1850* out, double& v);
}

struct ThunkInfo_1423c1850 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423c1850 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1423c1850 {
    void (*fn)(void*, AS3Value_1423c1850&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_1423c1850 DAT_1465928e0;

struct UnboxArgV0_1423c1850 {
    VM_1423c1850* vm;
    AS3Value_1423c1850* result;

    UnboxArgV0_1423c1850(VM_1423c1850& v, AS3Value_1423c1850& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1423c1850 : public UnboxArgV0_1423c1850 {
    double v1;

    UnboxArgV1_1423c1850(VM_1423c1850& vm, AS3Value_1423c1850& r, uint32_t argc, const AS3Value_1423c1850* argv, double def)
        : UnboxArgV0_1423c1850(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_1423c1850 cr;
            FUN_1420872e0(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_1423c1850 : public UnboxArgV1_1423c1850 {
    double v2;

    UnboxArgV2_1423c1850(VM_1423c1850& vm, AS3Value_1423c1850& r, uint32_t argc, const AS3Value_1423c1850* argv, double def1, double def2)
        : UnboxArgV1_1423c1850(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_1423c1850 cr;
            FUN_1420872e0(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_1423c1850 : public UnboxArgV2_1423c1850 {
    double v3;

    UnboxArgV3_1423c1850(VM_1423c1850& vm, AS3Value_1423c1850& r, uint32_t argc, const AS3Value_1423c1850* argv, double def1, double def2, double def3)
        : UnboxArgV2_1423c1850(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_1423c1850 cr;
            FUN_1420872e0(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423c1850
void FUN_1423c1850(
    const void*,
    VM_1423c1850& vm,
    const ThunkInfo_1423c1850& ti,
    AS3Value_1423c1850& result,
    uint32_t argc,
    const AS3Value_1423c1850* argv
) {
    void* obj = ti.obj;
    double d3 = FUN_1421ae900();
    double d2 = FUN_1421ae900();
    double d1 = FUN_1421ae900();
    UnboxArgV3_1423c1850 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465928e0.adj;
        DAT_1465928e0.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_1423c1850

// @f4 0x1423c1980
namespace f4m_1423c1980 {
// FUN_1423c1980: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_146592a80 on the target object. Written after the Scaleform GFx source
// (private reference); every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

struct ConversionResult
{
    ConversionResult() {}
    bool succeeded;
};

struct ScriptValue
{
    ConversionResult FUN_1420872e0(double& number) const;

    uint8_t unknown000[0x10];
    ScriptObject* object;
    uint8_t unknown018[0x8];
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*DAT_146592a80)(ScriptValue& result, double first, double second);

double FUN_1421ae900();

// Reads the first argument as a number, keeping the fallback when there is none.
struct OneNumberArgument
{
    OneNumberArgument(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                      double fallback)
        : machine(machine), result(result), first(fallback)
    {
        if (count > 0)
            arguments[0].FUN_1420872e0(first);
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double first;
};

// Adds the second argument, read only while no exception is pending.
struct TwoNumberArguments : OneNumberArgument
{
    TwoNumberArguments(ScriptMachine& machine, ScriptValue& result, uint32_t count, const ScriptValue* arguments,
                       double firstFallback, double secondFallback)
        : OneNumberArgument(machine, result, count, arguments, firstFallback), second(secondFallback)
    {
        if (!machine.exceptionPending && count > 1)
            arguments[1].FUN_1420872e0(second);
    }

    double second;
};

void FUN_1423c1980(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_146592a80)(values.result, values.first, values.second);
}
}   // namespace f4m_1423c1980

// @f4 0x1423c1a50
namespace f4m_1423c1a50 {
struct AS3Value_1423c1a50 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;
};

struct CheckResult_1423c1a50 {
    bool ok;
};

extern "C" {
double FUN_1421ae900();
CheckResult_1423c1a50* FUN_1420872e0(const AS3Value_1423c1a50* self, CheckResult_1423c1a50* out, double& v);
}

struct ThunkInfo_1423c1a50 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1423c1a50 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1423c1a50 {
    void (*fn)(void*, AS3Value_1423c1a50&, double, double, double);
    int32_t adj;
};

extern "C" MemberFnPtr_1423c1a50 DAT_1465928f0;

struct UnboxArgV0_1423c1a50 {
    VM_1423c1a50* vm;
    AS3Value_1423c1a50* result;

    UnboxArgV0_1423c1a50(VM_1423c1a50& v, AS3Value_1423c1a50& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_1423c1a50 : public UnboxArgV0_1423c1a50 {
    double v1;

    UnboxArgV1_1423c1a50(VM_1423c1a50& vm, AS3Value_1423c1a50& r, uint32_t argc, const AS3Value_1423c1a50* argv, double def)
        : UnboxArgV0_1423c1a50(vm, r), v1(def) {
        if (argc > 0) {
            CheckResult_1423c1a50 cr;
            FUN_1420872e0(&argv[0], &cr, v1);
        }
    }
};

struct UnboxArgV2_1423c1a50 : public UnboxArgV1_1423c1a50 {
    double v2;

    UnboxArgV2_1423c1a50(VM_1423c1a50& vm, AS3Value_1423c1a50& r, uint32_t argc, const AS3Value_1423c1a50* argv, double def1, double def2)
        : UnboxArgV1_1423c1a50(vm, r, argc, argv, def1), v2(def2) {
        if (!vm.ExceptionThrown && argc > 1) {
            CheckResult_1423c1a50 cr;
            FUN_1420872e0(&argv[1], &cr, v2);
        }
    }
};

struct UnboxArgV3_1423c1a50 : public UnboxArgV2_1423c1a50 {
    double v3;

    UnboxArgV3_1423c1a50(VM_1423c1a50& vm, AS3Value_1423c1a50& r, uint32_t argc, const AS3Value_1423c1a50* argv, double def1, double def2, double def3)
        : UnboxArgV2_1423c1a50(vm, r, argc, argv, def1, def2), v3(def3) {
        if (!vm.ExceptionThrown && argc > 2) {
            CheckResult_1423c1a50 cr;
            FUN_1420872e0(&argv[2], &cr, v3);
        }
    }
};

// src: PC_PDB_2019 0x1423c1a50
void FUN_1423c1a50(
    const void*,
    VM_1423c1a50& vm,
    const ThunkInfo_1423c1a50& ti,
    AS3Value_1423c1a50& result,
    uint32_t argc,
    const AS3Value_1423c1a50* argv
) {
    void* obj = ti.obj;
    double d3 = FUN_1421ae900();
    double d2 = FUN_1421ae900();
    double d1 = FUN_1421ae900();
    UnboxArgV3_1423c1a50 args(vm, result, argc, argv, d1, d2, d3);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_1465928f0.adj;
        DAT_1465928f0.fn(self, *args.result, args.v1, args.v2, args.v3);
    }
}
}   // namespace f4m_1423c1a50

// @f4 0x1423c1b80
namespace f4m_1423c1b80 {
extern void (*DAT_146592a90)(void* target, void* slot);
extern int32_t DAT_146592a98;

void FUN_142081480(void* target, void* slot);
void FUN_1421aca00(void* object);

struct RefObject {
    uint8_t pad0[0x18];
    int32_t refCount;

    void Release() {
        if (--refCount == 0)
            FUN_1421aca00(this);
    }
};

struct Attachment {
    uint8_t pad0[0x40];
    RefObject object;
};

struct Node {
    uint8_t pad0[0x208];
    Attachment* attachment;
};

struct SceneObject {
    uint8_t pad0[0x10];
    Node* node;
    uint8_t pad1[0x90];
    bool visible;
};

struct AnimationContext {
    uint8_t pad0[0x10];
    char* anchor;
};

struct Frame {
    SceneObject* object;
    void* target;
    RefObject* ref;
};

void FUN_1423c1b80(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146592a90(anchor + DAT_146592a98, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423c1b80

// @f4 0x1423c1bf0
namespace f4m_1423c1bf0 {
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

extern NumberSetterMethod DAT_1465926d0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c1bf0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_1465926d0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c1bf0

// @f4 0x1423c1c60
namespace f4m_1423c1c60 {
extern int DAT_146592698;
extern void (*DAT_146592690)(long long, unsigned int*);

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
void FUN_1423c1c60(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146592690(static_cast<long long>(DAT_146592698) + source->offset, &lookup.code);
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
}   // namespace f4m_1423c1c60

// @f4 0x1423c1cd0
namespace f4m_1423c1cd0 {
struct PoolVTable {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* (__fastcall* allocate)(void* self, uint32_t byteCount, uint32_t flags);
};

struct Pool {
    PoolVTable* vtable;
};

struct Context {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    Pool* pool;
};

struct Handle {
    void* first;
};

extern "C" {
extern char DAT_142f09090[];
extern char DAT_142f0b8a0[];
extern char DAT_142f0b820[];
void FUN_142166e80(void* object, Context* context, const void* tag);
void FUN_142166ee0(void* object, Context* context, const void* tag);
void FUN_1420cfe40(void* first, void* second);
void FUN_14205f840(void* object, void* first);
}

Handle* FUN_1423c1cd0(Handle* out, Context* context) {
    void* first;
    void* second;
    Pool* pool = context->pool;
    if (void* p = pool->vtable->allocate(pool, 0xd0, 0)) {
        FUN_142166e80(p, context, &DAT_142f09090);
        *(void**)p = &DAT_142f0b8a0;
        first = p;
    } else {
        first = nullptr;
    }
    PoolVTable* vtable = pool->vtable;
    out->first = first;
    if (void* q = vtable->allocate(pool, 0xf0, 0)) {
        FUN_142166ee0(q, context, &DAT_142f09090);
        *(void**)q = &DAT_142f0b820;
        second = q;
    } else {
        second = nullptr;
    }
    FUN_1420cfe40(out->first, second);
    if (void* r = pool->vtable->allocate(pool, 0x50, 0)) {
        FUN_14205f840(r, out->first);
    }
    return out;
}
}   // namespace f4m_1423c1cd0

// @f4 0x1423c1db0
namespace f4m_1423c1db0 {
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

extern LookupFn DAT_146592900;
extern int32_t DAT_146592908;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c1db0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592900(holder->unk10 + DAT_146592908, &l.obj);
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
}   // namespace f4m_1423c1db0

// @f4 0x1423c1fa0
namespace f4m_1423c1fa0 {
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

extern NumberSetterMethod DAT_1465926e0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c1fa0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_1465926e0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c1fa0
