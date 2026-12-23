// src/f4staging/f4blk_1423c0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423c2130
namespace f4m_1423c2130 {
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
extern int DAT_1465926f8;
extern void (*DAT_1465926f0)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423c2130(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_1465926f0(DAT_1465926f8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c2130

// @f4 0x1423c21c0
namespace f4m_1423c21c0 {
// FUN_1423c21c0: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_146592ab0 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*DAT_146592ab0)(ScriptValue& result, double first, double second);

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

void FUN_1423c21c0(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_146592ab0)(values.result, values.first, values.second);
}
}   // namespace f4m_1423c21c0

// @f4 0x1423c2290
namespace f4m_1423c2290 {

struct ConvertResult_1423c2290
{
    bool ok;
    ConvertResult_1423c2290() {}
};

struct GFxValue
{
    ConvertResult_1423c2290 FUN_142088350(uint32_t* out) const;
};

struct HandlerBaseA_1423c2290
{
    virtual ~HandlerBaseA_1423c2290();
};

struct HandlerBaseB_1423c2290
{
    virtual ~HandlerBaseB_1423c2290();
};

struct Handler : public HandlerBaseA_1423c2290, public HandlerBaseB_1423c2290
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod DAT_1465926a0;

struct Owner
{
    uint64_t unk00;
    uint64_t unk08;
    Handler* handler;
};

struct Caller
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
    bool disabled;
};

struct CallArgs_1423c2290
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void FUN_1423c2290(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_1423c2290 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->FUN_142088350(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*DAT_1465926a0)(call.data, call.value);
    }
}
}   // namespace f4m_1423c2290

// @f4 0x1423c2440
namespace f4m_1423c2440 {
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

extern NumberSetterMethod DAT_146592700;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c2440(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592700)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c2440

// @f4 0x1423c2560
namespace f4m_1423c2560 {
// A memory allocator exposing Allocate in virtual slot 0x50.  src: reasoned name (vtable slot).
struct Allocator {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void* Allocate(uint32_t size, uint32_t flags) = 0;
};

// The object that owns the allocator.  src: reasoned name (allocator at +0x30).
struct Creator {
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28;
    Allocator* allocator;       // +0x30
};

// The pair of created objects returned by the factory.  src: reasoned name.
struct Result {
    void* first;                // +0x00
};

extern "C" char DAT_142f0a730;
extern "C" char DAT_142f0b1b0;
extern "C" char DAT_142f0b130;
extern "C" void FUN_142166e80(void* object, void* creator, void* info);
extern "C" void FUN_142166ee0(void* object, void* creator, void* info);
extern "C" void FUN_1420cfe40(void* first, void* second);
extern "C" void FUN_14205f840(void* object, void* first);

// Creates the two paired objects, links them, and registers a third helper.  src: reasoned name (call site).
Result* FUN_1423c2560(Result* __restrict result, Creator* __restrict creator)
{
    void* first;
    Allocator* allocator = creator->allocator;
    first = allocator->Allocate(0xd0, 0);
    if (first)
    {
        FUN_142166e80(first, creator, &DAT_142f0a730);
        *(void**)first = &DAT_142f0b1b0;
    }
    else
    {
        first = nullptr;
    }

    result->first = first;

    void* second;
    second = allocator->Allocate(0xf0, 0);
    if (second)
    {
        FUN_142166ee0(second, creator, &DAT_142f0a730);
        *(void**)second = &DAT_142f0b130;
    }
    else
    {
        second = nullptr;
    }

    FUN_1420cfe40(result->first, second);

    void* helper = allocator->Allocate(0x50, 0);
    if (helper)
        FUN_14205f840(helper, result->first);

    return result;
}
}   // namespace f4m_1423c2560

// @f4 0x1423c2640
namespace f4m_1423c2640 {
extern int DAT_146592938;
extern void (*DAT_146592930)(void*, void*);

void FUN_1423c2640(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592930(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592938, apD);
}
}   // namespace f4m_1423c2640

// @f4 0x1423c2660
namespace f4m_1423c2660 {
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

extern NumberSetterMethod DAT_146592b30;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c2660(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592b30)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c2660

// @f4 0x1423c26d0
namespace f4m_1423c26d0 {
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
extern int DAT_146592718;
extern void (*DAT_146592710)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423c26d0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592710(DAT_146592718 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c26d0

// @f4 0x1423c2760
namespace f4m_1423c2760 {
extern void (*DAT_1465926c0)(void* target, void* slot);
extern int32_t DAT_1465926c8;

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

void FUN_1423c2760(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_1465926c0(anchor + DAT_1465926c8, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423c2760

// @f4 0x1423c2910
namespace f4m_1423c2910 {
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

extern NumberSetterMethod DAT_146592720;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592720)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c2910

// @f4 0x1423c2980
namespace f4m_1423c2980 {
struct Counted {
    char pad00[0x20];
    uint32_t refBits;
};

struct Target {
    char pad00[0xa8];
    bool locked;
};

struct Region {
    char pad00[0x10];
    char* base;
};

struct Holder {
    char pad00[0x40];
    char slots[1];
};

struct Result {
    Target* target;
    void* link;
    Counted* object;
    uint64_t extra0;
    uint64_t extra1;
};

struct Frame {
    double now;
    Result result;
    double stamp;
};

struct Pair {
    uint64_t first;
    uint64_t second;
};

typedef void (*ApplyFn)(char* where, Counted** object, uint64_t extra0, uint64_t extra1, double stamp);

extern int32_t DAT_146592948;
extern ApplyFn DAT_146592940;

double FUN_1421ae900();
void FUN_1423c6060(Result* out, Target* target, void* arg, uint32_t mode, Holder* holder, Pair* pair);
void FUN_1420872e0(char* slots, Target** target, double* stamp);
void FUN_142081560(void* link, Counted* object);
void FUN_1420c6790(Counted* object);

inline bool IsPointerTagged(const void* p) { return ((uintptr_t)p & 1) != 0; }

inline void ReleaseRef(Counted* object)
{
    if (object && !IsPointerTagged(object) && (object->refBits & 0x3fffff) != 0) {
        object->refBits = object->refBits - 1;
        FUN_1420c6790(object);
    }
}

void FUN_1423c2980(void* context, Target* target, Region* region, void* arg, uint32_t mode, Holder* holder)
{
    char* base = region->base;
    Pair pair = { 0, 0 };
    Frame frame;
    frame.now = FUN_1421ae900();
    double stamp = frame.now;
    Result& result = frame.result;
    FUN_1423c6060(&result, target, arg, mode, holder, &pair);
    frame.stamp = stamp;
    if (!target->locked) {
        if (mode > 2) {
            Target* scratch;
            FUN_1420872e0(holder->slots, &scratch, &frame.stamp);
            stamp = frame.stamp;
        }
        if (!target->locked)
            DAT_146592940(base + DAT_146592948, &result.object, result.extra0, result.extra1, stamp);
    }
    if (!result.target->locked) {
        Counted* object = result.object;
        void* link = result.link;
        if (object) {
            object->refBits = object->refBits + 1;
            object->refBits &= 0x8fbfffff;
        }
        FUN_142081560(link, object);
        if (object && !IsPointerTagged(object) && (object->refBits & 0x3fffff) != 0) {
            object->refBits = object->refBits - 1;
            FUN_1420c6790(object);
        }
    }
    ReleaseRef(result.object);
}
}   // namespace f4m_1423c2980

// @f4 0x1423c2af0
namespace f4m_1423c2af0 {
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

extern LookupFn DAT_146592b50;
extern int32_t DAT_146592b58;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c2af0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592b50(holder->unk10 + DAT_146592b58, &l.obj);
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
}   // namespace f4m_1423c2af0

// @f4 0x1423c2ba0
namespace f4m_1423c2ba0 {
struct CallbackObject;
struct ScriptValue;
struct NativeCallback;

struct MovieContext
{
    uint8_t movieState[0xa8];
    bool suppressCallback;
};

struct CallbackTarget
{
    void* dispatch;
    void* movie;
    char* object;
};

struct CallbackInvocation
{
    MovieContext* movie;
    CallbackObject* callback;
    double number;
};

double FUN_1421ae900();
bool* FUN_1420872e0(const ScriptValue* value, bool* converted, double* number);
extern int32_t DAT_146592738;
extern void (*DAT_146592730)(void* receiver, CallbackObject* callback, double number);

void FUN_1423c2ba0(NativeCallback*, MovieContext* movie, const CallbackTarget* target,
                   CallbackObject* callback, uint32_t argumentCount, const ScriptValue* arguments)
{
    char* receiver = target->object;
    double defaultNumber = FUN_1421ae900();
    CallbackInvocation invocation = {movie, callback, defaultNumber};
    if (argumentCount > 0)
    {
        bool converted;
        FUN_1420872e0(arguments, &converted, &invocation.number);
    }
    if (!movie->suppressCallback)
        DAT_146592730(receiver + DAT_146592738, invocation.callback, invocation.number);
}
}   // namespace f4m_1423c2ba0

// @f4 0x1423c2e30
namespace f4m_1423c2e30 {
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

extern NumberSetterMethod DAT_146592740;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c2e30(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592740)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c2e30

// @f4 0x1423c2ea0
namespace f4m_1423c2ea0 {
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

extern NumberSetterMethod DAT_146592be0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c2ea0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592be0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c2ea0

// @f4 0x1423c2f10
namespace f4m_1423c2f10 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423c2f10
{
    virtual ~NativeBaseA_1423c2f10();
};

struct NativeBaseB_1423c2f10
{
    virtual ~NativeBaseB_1423c2f10();
};

struct NativeTarget_1423c2f10 : NativeBaseA_1423c2f10, NativeBaseB_1423c2f10
{
};

extern void (NativeTarget_1423c2f10::*DAT_146592960)(bool& result);

struct CallState_1423c2f10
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

struct CallArgs_1423c2f10
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423c2f10* target;  // 0x10
};

struct ResultValue_1423c2f10
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423c2f10(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423c2f10
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423c2f10 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423c2f10* state;
    ResultSlot_1423c2f10* out;
    bool result;
};

void FUN_1423c2f10(void* self, CallState_1423c2f10* state, CallArgs_1423c2f10* args, ResultSlot_1423c2f10* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146592960)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423c2f10* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423c2f10(flag);
    }
}
}   // namespace f4m_1423c2f10

// @f4 0x1423c2f80
namespace f4m_1423c2f80 {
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
extern int DAT_146592b78;
extern void (*DAT_146592b70)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423c2f80(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592b70(DAT_146592b78 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c2f80
