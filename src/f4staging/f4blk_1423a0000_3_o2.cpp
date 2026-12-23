// src/f4staging/f4blk_1423a0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423a3010
namespace f4m_1423a3010 {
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

extern NumberSetterMethod DAT_146591fe0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423a3010(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146591fe0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423a3010

// @f4 0x1423a3080
namespace f4m_1423a3080 {
extern int DAT_146591c18;
extern void (*DAT_146591c10)(void*, void*);

void FUN_1423a3080(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146591c10(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c18, apD);
}
}   // namespace f4m_1423a3080

// @f4 0x1423a30a0
namespace f4m_1423a30a0 {
extern int DAT_146591d58;
extern void (*DAT_146591d50)(long long, unsigned int*);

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
void FUN_1423a30a0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591d50(static_cast<long long>(DAT_146591d58) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a30a0

// @f4 0x1423a3110
namespace f4m_1423a3110 {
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
extern const ClassInfo DAT_142f00df0;
extern const void* const DAT_142f05460[];
extern const void* const DAT_142f054c0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextRenderer
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextRenderer(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f05460;
    }
    static Pickable<TextRenderer> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextRenderer;
}}

namespace Classes { namespace fl_text {
class TextRenderer
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextRenderer(ClassTraits::fl_text::TextRenderer& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f054c0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00df0 (TypeInfo "TextRenderer", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextRenderer> ClassTraits::fl_text::TextRenderer::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextRenderer> ctr(new (mh) TextRenderer(vm, DAT_142f00df0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextRenderer> itr(static_cast<InstanceTraits::fl_text::TextRenderer*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f00df0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextRenderer> cl(new (mh) Classes::fl_text::TextRenderer(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a3110

// @f4 0x1423a3340
namespace f4m_1423a3340 {
// FUN_1423a3340: the script-side entry of a native method that takes one number: reads the first argument as a
// number (FUN_1421ae900's value when there is none), and unless the call has raised an exception calls the method
// held in DAT_146591ff0 on the target object. Written after the Scaleform GFx source (private reference); every
// type is a private stand-in with names of our own.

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
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*DAT_146591ff0)(ScriptValue& result, double argument);

double FUN_1421ae900();

struct NumberArgument
{
    NumberArgument(ScriptMachine& machine, ScriptValue& result, double value)
        : machine(machine), result(result), value(value)
    {
    }

    ScriptMachine& machine;
    ScriptValue& result;
    double value;
};

void FUN_1423a3340(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    NumberArgument argument(machine, result, FUN_1421ae900());
    if (count > 0)
        arguments[0].FUN_1420872e0(argument.value);
    if (!machine.exceptionPending)
        (object->*DAT_146591ff0)(argument.result, argument.value);
}
}   // namespace f4m_1423a3340

// @f4 0x1423a33d0
namespace f4m_1423a33d0 {
extern int DAT_146591c28;
extern void (*DAT_146591c20)(void*, void*);

void FUN_1423a33d0(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146591c20(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c28, apD);
}
}   // namespace f4m_1423a33d0

// @f4 0x1423a33f0
namespace f4m_1423a33f0 {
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
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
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
extern void (Instances::fl_text::TextField::*DAT_146591d60)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 9, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146591d60)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a33f0

// @f4 0x1423a3460
namespace f4m_1423a3460 {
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
extern const ClassInfo DAT_142f00e50;
extern const void* const DAT_142f050d0[];
extern const void* const DAT_142f05130[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_text {
class TextFieldAutoSize
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldAutoSize(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f050d0;
    }
    static Pickable<TextFieldAutoSize> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_text {
class TextFieldAutoSize;
}}

namespace Classes { namespace fl_text {
class TextFieldAutoSize
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* CENTER;
    const char* LEFT;
    const char* NONE;
    const char* RIGHT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldAutoSize(ClassTraits::fl_text::TextFieldAutoSize& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f05130;
        CENTER = "center";
        LEFT = "left";
        NONE = "none";
        RIGHT = "right";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f00e50 (TypeInfo "TextFieldAutoSize", package "flash.text"; its factory slot is this function)
Pickable<ClassTraits::fl_text::TextFieldAutoSize> ClassTraits::fl_text::TextFieldAutoSize::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldAutoSize> ctr(new (mh) TextFieldAutoSize(vm, DAT_142f00e50));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_text::TextFieldAutoSize> itr(static_cast<InstanceTraits::fl_text::TextFieldAutoSize*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f00e50) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_text::TextFieldAutoSize> cl(new (mh) Classes::fl_text::TextFieldAutoSize(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1423a3460

// @f4 0x1423a3570
namespace f4m_1423a3570 {
// Scaleform AS3 thunk for a method that writes its result: calls the bound member-function pointer on the object
// held by the `this` value, passing the result value through.

class Value;

// Two bases, as the script object classes have, so its member-function pointers carry an adjustor.
class FirstBase {
public:
    void* unk00;
};

class SecondBase {
public:
    void* unk00;
};

class Instance : public FirstBase, public SecondBase {
};

// A script value: kind flags, bonus pointer, payload.
class Value {
public:
    uint32_t flags;
    void* bonus;       // 08
    Instance* object;  // 10
};

class ThunkInfo;
class VM;

extern void (Instance::*DAT_1465923b0)(Value& result);

void FUN_1423a3570(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    (self.object->*DAT_1465923b0)(result);
}
}   // namespace f4m_1423a3570

// @f4 0x1423a3790
namespace f4m_1423a3790 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1423a3790
{
    virtual ~NativeBaseA_1423a3790();
};

struct NativeBaseB_1423a3790
{
    virtual ~NativeBaseB_1423a3790();
};

struct NativeTarget_1423a3790 : NativeBaseA_1423a3790, NativeBaseB_1423a3790
{
};

extern void (NativeTarget_1423a3790::*DAT_146591d70)(bool& result);

struct CallState_1423a3790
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

struct CallArgs_1423a3790
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1423a3790* target;  // 0x10
};

struct ResultValue_1423a3790
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1423a3790(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1423a3790
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1423a3790 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1423a3790* state;
    ResultSlot_1423a3790* out;
    bool result;
};

void FUN_1423a3790(void* self, CallState_1423a3790* state, CallArgs_1423a3790* args, ResultSlot_1423a3790* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146591d70)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1423a3790* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1423a3790(flag);
    }
}
}   // namespace f4m_1423a3790

// @f4 0x1423a3800
namespace f4m_1423a3800 {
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

extern LookupFn DAT_146591c70;
extern int32_t DAT_146591c78;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423a3800(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146591c70(holder->unk10 + DAT_146591c78, &l.obj);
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
}   // namespace f4m_1423a3800

// @f4 0x1423a3aa0
namespace f4m_1423a3aa0 {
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
extern int DAT_146591d88;
extern void (*DAT_146591d80)(char* destination, char* text, bool flag);

void FUN_1423a3aa0(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_146591d80(data + DAT_146591d88, text, flag);
}
}   // namespace f4m_1423a3aa0

// @f4 0x1423a3b00
namespace f4m_1423a3b00 {
extern int DAT_146591c88;
extern void (*DAT_146591c80)(void*, void*);

void FUN_1423a3b00(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146591c80(*reinterpret_cast<char**>(apC + 0x10) + DAT_146591c88, apD);
}
}   // namespace f4m_1423a3b00

// @f4 0x1423a3b20
namespace f4m_1423a3b20 {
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

extern LookupFn DAT_1465923d0;
extern int32_t DAT_1465923d8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423a3b20(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_1465923d0(holder->unk10 + DAT_1465923d8, &l.obj);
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
}   // namespace f4m_1423a3b20

// @f4 0x1423a3bd0
namespace f4m_1423a3bd0 {
extern void (*DAT_146592020)(void* target, void* slot);
extern int32_t DAT_146592028;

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

void FUN_1423a3bd0(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146592020(anchor + DAT_146592028, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423a3bd0

// @f4 0x1423a3c40
namespace f4m_1423a3c40 {
extern int DAT_146591d98;
extern void (*DAT_146591d90)(long long, unsigned int*);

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
void FUN_1423a3c40(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146591d90(static_cast<long long>(DAT_146591d98) + source->offset, &lookup.code);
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
}   // namespace f4m_1423a3c40

// @f4 0x1423a3f70
namespace f4m_1423a3f70 {
struct ConvertResult
{
    bool ok;
    ConvertResult() {}
};

struct GFxValue
{
    ConvertResult FUN_142088350(uint32_t* out) const;
};

struct HandlerBaseA
{
    virtual ~HandlerBaseA();
};

struct HandlerBaseB
{
    virtual ~HandlerBaseB();
};

struct Handler : public HandlerBaseA, public HandlerBaseB
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod DAT_146591da0;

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

struct CallArgs
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void FUN_1423a3f70(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->FUN_142088350(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*DAT_146591da0)(call.data, call.value);
    }
}
}   // namespace f4m_1423a3f70
