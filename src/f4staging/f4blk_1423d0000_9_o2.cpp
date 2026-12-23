// src/f4staging/f4blk_1423d0000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x1423d9040
namespace f4m_1423d9040 {
extern int DAT_146592f58;
extern void (*DAT_146592f50)(long long, unsigned int*);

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
void FUN_1423d9040(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146592f50(static_cast<long long>(DAT_146592f58) + source->offset, &lookup.code);
    if (lookup.context->disabled == 0) {
        Record* target = lookup.record;
        unsigned int code = lookup.code;
        unsigned int flags = target->flags;
        target->flags = (flags & 0xffffffe2) | 2;
        Value16 result;
        result.code = code;
        target->value = result;
    }
}
}   // namespace f4m_1423d9040

// @f4 0x1423d90b0
namespace f4m_1423d90b0 {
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
    // Scaleform::GFx::AS3::Value::Convert2Int32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142087060(long& result) const;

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
class __multiple_inheritance BevelFilter;
}
}

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 {
    UnboxArgV1(VM& vm, R& result, uint32_t argc, Value* argv) : vm(vm), result(result), a0(0)
    {
        if (argc > 0) {
            argv[0].FUN_142087060(a0);
        }
    }

    VM& vm;
    R& result;
    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_filters::BevelFilter::*DAT_146592f60)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BevelFilter, 15, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BevelFilter* object = static_cast<Instances::fl_filters::BevelFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146592f60)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d90b0

// @f4 0x1423d9120
namespace f4m_1423d9120 {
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

extern NumberSetterMethod DAT_146592f70;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9120(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592f70)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9120

// @f4 0x1423d9190
namespace f4m_1423d9190 {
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
extern int DAT_146592f88;
extern void (*DAT_146592f80)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423d9190(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592f80(DAT_146592f88 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d9190

// @f4 0x1423d9220
namespace f4m_1423d9220 {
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

extern NumberSetterMethod DAT_1465930b0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9220(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_1465930b0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9220

// @f4 0x1423d9290
namespace f4m_1423d9290 {
extern int DAT_146592f98;
extern void (*DAT_146592f90)(long long, unsigned int*);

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
void FUN_1423d9290(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146592f90(static_cast<long long>(DAT_146592f98) + source->offset, &lookup.code);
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
}   // namespace f4m_1423d9290

// @f4 0x1423d9300
namespace f4m_1423d9300 {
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
extern int DAT_1465930c8;
extern void (*DAT_1465930c0)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423d9300(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_1465930c0(DAT_1465930c8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d9300

// @f4 0x1423d9390
namespace f4m_1423d9390 {
// The outcome of a conversion.
struct CheckResult {
    CheckResult(bool ok) : result(ok) {}

    bool result;
};

class ScriptObject;

// A script value.
struct Value {
    CheckResult FUN_142088350(uint32_t& number) const;

    uint64_t unk00;
    uint64_t unk08;
    ScriptObject* object;
    uint64_t unk18;
};

// The script machine; only its error flag is used here.
struct VM {
    bool IsException() const { return exception; }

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
    bool exception;
};

struct ThunkInfo;

// The two bases of the script class.  Its member function pointers carry an adjustment of `this`, so the class has
// more than one base; what they are is not known.
struct ScriptObjectBase {
    uint64_t unk00;
};
struct ScriptObjectSecondBase {
    uint64_t unk00;
};
class ScriptObject : public ScriptObjectBase, public ScriptObjectSecondBase {};

// The member function this thunk calls.
extern void (ScriptObject::*DAT_146592fa0)(Value& result, uint32_t number);

// The arguments of a one-number call, converted from script values.
struct NumberArgument {
    NumberArgument(VM& machine, Value& callResult, uint32_t argc, const Value* argv)
        : vm(machine), result(callResult), number(0)
    {
        if (argc > 0) {
            argv[0].FUN_142088350(number);
        }
    }

    VM& vm;
    Value& result;
    uint32_t number;
};

// Script thunk: converts the first argument to a number and calls the member function on the object behind `self`,
// unless the conversion raised an error.
void FUN_1423d9390(const ThunkInfo& info, VM& vm, const Value& self, Value& result, uint32_t argc, const Value* argv)
{
    ScriptObject* object = self.object;
    NumberArgument arguments(vm, result, argc, argv);
    if (vm.IsException()) {
        return;
    }
    (object->*DAT_146592fa0)(arguments.result, arguments.number);
}
}   // namespace f4m_1423d9390

// @f4 0x1423d9400
namespace f4m_1423d9400 {
extern int DAT_1465930d8;
extern void (*DAT_1465930d0)(long long, unsigned int*);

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
void FUN_1423d9400(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_1465930d0(static_cast<long long>(DAT_1465930d8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423d9400

// @f4 0x1423d9470
namespace f4m_1423d9470 {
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

extern NumberSetterMethod DAT_146592fb0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9470(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592fb0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9470

// @f4 0x1423d94e0
namespace f4m_1423d94e0 {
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
class __multiple_inheritance DisplacementMapFilter;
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
extern void (Instances::fl_filters::DisplacementMapFilter::*DAT_1465930e0)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DisplacementMapFilter, 3, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DisplacementMapFilter* object = static_cast<Instances::fl_filters::DisplacementMapFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465930e0)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423d94e0

// @f4 0x1423d9550
namespace f4m_1423d9550 {
class __multiple_inheritance Listener;
struct Movie;
struct Event;
struct MovieContext
{
    std::aligned_storage<0xa8, 8>::type movieState;
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    Movie* movie;
    Listener* listener;
};

class ConversionResult
{
    bool succeeded;

public:
    ConversionResult(bool success) : succeeded(success) {}
};

struct ActionValue
{
    ConversionResult FUN_1420872e0(double* number) const;
};

struct CallbackArguments
{
    MovieContext* context;
    Event* event;
    double number;
};

double FUN_1421ae900();
extern void (Listener::*DAT_146592fc0)(Event*, double);

void FUN_1423d9550(void* handler, MovieContext* context, const CallbackTarget* target,
    Event* event, uint32_t argumentCount, const ActionValue* arguments)
{
    Listener* listener = target->listener;
    const double number = FUN_1421ae900();
    CallbackArguments callback = { context, event, number };
    if (argumentCount > 0)
        arguments[0].FUN_1420872e0(&callback.number);

    if (!context->blockCallbacks)
        (listener->*DAT_146592fc0)(callback.event, callback.number);
}
}   // namespace f4m_1423d9550

// @f4 0x1423d95e0
namespace f4m_1423d95e0 {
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
extern const ClassInfo DAT_142f0ca80;
extern const void* const DAT_142f0ea40[];
extern const void* const DAT_142f0e9c0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BlurFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BlurFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0ea40;
    }
    static Pickable<BlurFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BlurFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BlurFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0e9c0;
    }
};
}}

namespace Classes { namespace fl_filters {
class BlurFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0ca80 (TypeInfo "BlurFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BlurFilter> ClassTraits::fl_filters::BlurFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BlurFilter> ctr(new (mh) BlurFilter(vm, DAT_142f0ca80));
    Pickable<InstanceTraits::fl_filters::BlurFilter> itr(new (mh) InstanceTraits::fl_filters::BlurFilter(vm, DAT_142f0ca80));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d95e0

// @f4 0x1423d96c0
namespace f4m_1423d96c0 {
extern int DAT_1465930f8;
extern void (*DAT_1465930f0)(long long, unsigned int*);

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
void FUN_1423d96c0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_1465930f0(static_cast<long long>(DAT_1465930f8) + source->offset, &lookup.code);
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
}   // namespace f4m_1423d96c0

// @f4 0x1423d9730
namespace f4m_1423d9730 {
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
extern const ClassInfo DAT_142f0d140;
extern const void* const DAT_142f0f230[];
extern const void* const DAT_142f0e3b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class GradientBevelFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GradientBevelFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0f230;
    }
    static Pickable<GradientBevelFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class GradientBevelFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GradientBevelFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0e3b0;
    }
};
}}

namespace Classes { namespace fl_filters {
class GradientBevelFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d140 (TypeInfo "GradientBevelFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::GradientBevelFilter> ClassTraits::fl_filters::GradientBevelFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GradientBevelFilter> ctr(new (mh) GradientBevelFilter(vm, DAT_142f0d140));
    Pickable<InstanceTraits::fl_filters::GradientBevelFilter> itr(new (mh) InstanceTraits::fl_filters::GradientBevelFilter(vm, DAT_142f0d140));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d9730

// @f4 0x1423d9810
namespace f4m_1423d9810 {
extern void (*DAT_146592fd0)(void* target, void* slot);
extern int32_t DAT_146592fd8;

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

void FUN_1423d9810(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146592fd0(anchor + DAT_146592fd8, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423d9810

// @f4 0x1423d9880
namespace f4m_1423d9880 {

struct ConvertResult_1423d9880
{
    bool ok;
    ConvertResult_1423d9880() {}
};

struct GFxValue
{
    ConvertResult_1423d9880 FUN_142088350(uint32_t* out) const;
};

struct HandlerBaseA_1423d9880
{
    virtual ~HandlerBaseA_1423d9880();
};

struct HandlerBaseB_1423d9880
{
    virtual ~HandlerBaseB_1423d9880();
};

struct Handler : public HandlerBaseA_1423d9880, public HandlerBaseB_1423d9880
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod DAT_146593100;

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

struct CallArgs_1423d9880
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void FUN_1423d9880(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_1423d9880 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->FUN_142088350(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*DAT_146593100)(call.data, call.value);
    }
}
}   // namespace f4m_1423d9880

// @f4 0x1423d99f0
namespace f4m_1423d99f0 {
extern int DAT_146593118;
extern void (*DAT_146593110)(long long, unsigned int*);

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
void FUN_1423d99f0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593110(static_cast<long long>(DAT_146593118) + source->offset, &lookup.code);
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
}   // namespace f4m_1423d99f0

// @f4 0x1423d9a60
namespace f4m_1423d9a60 {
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
extern const ClassInfo DAT_142f0c5c8;
extern const void* const DAT_142f0f050[];
extern const void* const DAT_142f0efd0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class DropShadowFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DropShadowFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0f050;
    }
    static Pickable<DropShadowFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class DropShadowFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    DropShadowFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0efd0;
    }
};
}}

namespace Classes { namespace fl_filters {
class DropShadowFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0c5c8 (TypeInfo "DropShadowFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::DropShadowFilter> ClassTraits::fl_filters::DropShadowFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<DropShadowFilter> ctr(new (mh) DropShadowFilter(vm, DAT_142f0c5c8));
    Pickable<InstanceTraits::fl_filters::DropShadowFilter> itr(new (mh) InstanceTraits::fl_filters::DropShadowFilter(vm, DAT_142f0c5c8));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423d9a60

// @f4 0x1423d9b40
namespace f4m_1423d9b40 {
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

extern NumberSetterMethod DAT_146593010;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9b40(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593010)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9b40

// @f4 0x1423d9bb0
namespace f4m_1423d9bb0 {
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

extern LookupFn DAT_146592ff0;
extern int32_t DAT_146592ff8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423d9bb0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592ff0(holder->unk10 + DAT_146592ff8, &l.obj);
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
}   // namespace f4m_1423d9bb0

// @f4 0x1423d9c60
namespace f4m_1423d9c60 {

struct ConvertResult_1423d9c60
{
    bool ok;
    ConvertResult_1423d9c60() {}
};

struct GFxValue
{
    ConvertResult_1423d9c60 FUN_142088350(uint32_t* out) const;
};

struct HandlerBaseA_1423d9c60
{
    virtual ~HandlerBaseA_1423d9c60();
};

struct HandlerBaseB_1423d9c60
{
    virtual ~HandlerBaseB_1423d9c60();
};

struct Handler : public HandlerBaseA_1423d9c60, public HandlerBaseB_1423d9c60
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod DAT_146593120;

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

struct CallArgs_1423d9c60
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void FUN_1423d9c60(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_1423d9c60 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->FUN_142088350(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*DAT_146593120)(call.data, call.value);
    }
}
}   // namespace f4m_1423d9c60

// @f4 0x1423d9cd0
namespace f4m_1423d9cd0 {
struct MovieHeap;
struct MovieLoadContext;
struct ObjectDefinition;
struct MovieRoot
{
    const void* dispatch;
};
struct MovieChild
{
    const void* dispatch;
};
struct MovieWrapper;

struct HeapDispatch
{
    void (*heapOperations[10])();
    void* (*allocate)(MovieHeap*, size_t, const void*);
};

struct MovieHeap
{
    const HeapDispatch* dispatch;

    void* Allocate(size_t bytes)
    {
        return dispatch->allocate(this, bytes, nullptr);
    }
};

struct MovieLoadContext
{
    void* loadStates[6];
    MovieHeap* heap;
};

extern const void* const DAT_142f0f290[];
extern const void* const DAT_142f0e3b0[];
extern const ObjectDefinition DAT_142f0d5f0;

void FUN_142166e80(MovieRoot*, MovieLoadContext*, const ObjectDefinition*);
void FUN_142166ee0(MovieChild*, MovieLoadContext*, const ObjectDefinition*);
void FUN_1420cfe40(MovieRoot*, MovieChild*);
void FUN_14205f840(MovieWrapper*, MovieRoot*);

struct MovieInstance
{
    MovieRoot* root;

    MovieInstance* FUN_1423d9cd0(MovieLoadContext* context);
};

MovieInstance* MovieInstance::FUN_1423d9cd0(MovieLoadContext* context)
{
    MovieHeap* heap = context->heap;
    MovieRoot* newRoot = static_cast<MovieRoot*>(heap->Allocate(0xd0));
    if (newRoot)
    {
        FUN_142166e80(newRoot, context, &DAT_142f0d5f0);
        newRoot->dispatch = DAT_142f0f290;
    }
    else
        newRoot = nullptr;
    const HeapDispatch* dispatch = heap->dispatch;
    root = newRoot;
    MovieChild* child = static_cast<MovieChild*>(dispatch->allocate(heap, 0xf0, nullptr));
    if (child)
    {
        FUN_142166ee0(child, context, &DAT_142f0d5f0);
        child->dispatch = DAT_142f0e3b0;
    }
    else
        child = nullptr;
    FUN_1420cfe40(root, child);

    MovieWrapper* wrapper = static_cast<MovieWrapper*>(heap->Allocate(0x50));
    if (wrapper)
        FUN_14205f840(wrapper, root);
    return this;
}
}   // namespace f4m_1423d9cd0

// @f4 0x1423d9db0
namespace f4m_1423d9db0 {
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
extern int DAT_146593028;
extern void (*DAT_146593020)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423d9db0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146593020(DAT_146593028 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423d9db0

// @f4 0x1423d9e40
namespace f4m_1423d9e40 {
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

extern LookupFn DAT_146593130;
extern int32_t DAT_146593138;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423d9e40(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146593130(holder->unk10 + DAT_146593138, &l.obj);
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
}   // namespace f4m_1423d9e40

// @f4 0x1423d9ef0
namespace f4m_1423d9ef0 {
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

extern NumberSetterMethod DAT_146593030;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423d9ef0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593030)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423d9ef0
