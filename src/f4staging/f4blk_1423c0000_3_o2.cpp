// src/f4staging/f4blk_1423c0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423c3010
namespace f4m_1423c3010 {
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
extern int DAT_146592758;
extern void (*DAT_146592750)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423c3010(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592750(DAT_146592758 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c3010

// @f4 0x1423c30a0
namespace f4m_1423c30a0 {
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
extern int DAT_146592bf8;
extern void (*DAT_146592bf0)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423c30a0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592bf0(DAT_146592bf8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c30a0

// @f4 0x1423c3130
namespace f4m_1423c3130 {
// src: PC_PDB_2019 0x1423c3130

struct Value
{
    enum Kind
    {
        LastPrimitive = 9,
        KindMask = 31
    };

    union VU
    {
        struct
        {
            void* VStr;   // +0x10
            void* VObj;   // +0x18
        } VS;
        double VNumber;
    };

    unsigned int Flags;   // +0x00
    int pad_04;           // +0x04
    void* Bonus;          // +0x08
    VU value;             // +0x10
};

struct VM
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
    uint64_t unknowna0;
    bool HandleException;   // +0xa8
};

// Default argument block handed to the unbox constructor.
struct DefArgs3
{
    void* Default0;   // +0x00
    void* Default1;   // +0x08
    void* Default2;   // +0x10
};

// Unboxed arguments handed to the script method.
struct __declspec(align(16)) UnboxArgV2
{
    VM* Vm;        // +0x00
    Value* Result; // +0x08
    void* Arg0;    // +0x10
    void* Arg1;    // +0x18
    uint64_t unknown20;
    uint64_t unknown28;
};

extern const unsigned char DAT_142f08db8[];   // Vector3D type info
extern void (*DAT_146592970)(void* self, Value* result, void* arg0, void* arg1, void* arg2);
extern int DAT_146592978;                     // this-adjust delta for the method

void FUN_1423c5bc0(UnboxArgV2* self, VM* vm, Value* result, unsigned int argc, const Value* argv,
                   const DefArgs3* defaults);
void FUN_1420852c0(VM* vm, const void* type, Value* out, const Value* in);
void FUN_1420c6890(Value* value);
void FUN_1420c6b30(Value* value);

// Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_geom::Matrix3D,16,
//     Scaleform::GFx::AS3::Value const, Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*,
//     Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*,
//     Scaleform::GFx::AS3::Instances::fl_geom::Vector3D*>::Func
void FUN_1423c3130(const void* formal, VM* vm, const Value* obj, Value* result, unsigned int argc,
                   const Value* argv)
{
    void* instance = obj->value.VS.VStr;
    void* extra = 0;

    UnboxArgV2 args;
    {
        DefArgs3 defaults = { 0, 0, 0 };
        FUN_1423c5bc0(&args, vm, result, argc, argv, &defaults);
    }

    if (!vm->HandleException && argc > 2)
    {
        Value value;
        Value* coerced = &value;
        coerced->Flags = 0;
        coerced->Bonus = 0;
        FUN_1420852c0(vm, DAT_142f08db8, coerced, argv + 2);
        extra = coerced->value.VS.VStr;
        int flags = coerced->Flags;
        if ((flags & 0x1f) > 9)
        {
            if ((unsigned char)(coerced->Flags >> 9) & 1)
                FUN_1420c6b30(coerced);
            else
                FUN_1420c6890(coerced);
        }
    }

    if (!vm->HandleException)
        DAT_146592970((char*)instance + DAT_146592978, args.Result, args.Arg0, args.Arg1, extra);
}
}   // namespace f4m_1423c3130

// @f4 0x1423c3230
namespace f4m_1423c3230 {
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

extern NumberSetterMethod DAT_146592760;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c3230(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592760)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c3230

// @f4 0x1423c32a0
namespace f4m_1423c32a0 {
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

extern LookupFn DAT_146592c00;
extern int32_t DAT_146592c08;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c32a0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592c00(holder->unk10 + DAT_146592c08, &l.obj);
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
}   // namespace f4m_1423c32a0

// @f4 0x1423c3350
namespace f4m_1423c3350 {
// FUN_1423c3350: the script-side entry of a native method that takes two numbers: reads the first two arguments as
// numbers (FUN_1421ae900's value for each that is missing), stopping once the call has raised an exception, and
// unless it has, calls the method held in DAT_146592b80 on the target object. Written after the Scaleform GFx source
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

extern void (ScriptObject::*DAT_146592b80)(ScriptValue& result, double first, double second);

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

void FUN_1423c3350(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ScriptObject* object = self.object;
    TwoNumberArguments values(machine, result, count, arguments, FUN_1421ae900(), FUN_1421ae900());
    if (!machine.exceptionPending)
        (object->*DAT_146592b80)(values.result, values.first, values.second);
}
}   // namespace f4m_1423c3350

// @f4 0x1423c36c0
namespace f4m_1423c36c0 {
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
extern const ClassInfo DAT_142f0a0a0;
extern const void* const DAT_142f0ad40[];
extern const void* const DAT_142f0acc0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class ColorTransform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorTransform(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0ad40;
    }
    static Pickable<ColorTransform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class ColorTransform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ColorTransform(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0acc0;
    }
};
}}

namespace Classes { namespace fl_geom {
class ColorTransform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0a0a0 (TypeInfo "ColorTransform", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::ColorTransform> ClassTraits::fl_geom::ColorTransform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ColorTransform> ctr(new (mh) ColorTransform(vm, DAT_142f0a0a0));
    Pickable<InstanceTraits::fl_geom::ColorTransform> itr(new (mh) InstanceTraits::fl_geom::ColorTransform(vm, DAT_142f0a0a0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423c36c0

// @f4 0x1423c38e0
namespace f4m_1423c38e0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c38e0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c38e0

// @f4 0x1423c3900
namespace f4m_1423c3900 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c3900(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c3900

// @f4 0x1423c3920
namespace f4m_1423c3920 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c3920(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c3920

// @f4 0x1423c3940
namespace f4m_1423c3940 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c3940(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c3940

// @f4 0x1423c3960
namespace f4m_1423c3960 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c3960(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c3960

// @f4 0x1423c3980
namespace f4m_1423c3980 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c3980(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c3980

// @f4 0x1423c39a0
namespace f4m_1423c39a0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c39a0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c39a0

// @f4 0x1423c39c0
namespace f4m_1423c39c0 {
void FUN_1420be0d0(void* apThis);

void* FUN_1423c39c0(void* apThis)
{
	FUN_1420be0d0(apThis);
	return apThis;
}
}   // namespace f4m_1423c39c0

// @f4 0x1423c3a20
namespace f4m_1423c3a20 {
void FUN_1420dc340(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 FUN_1423c3a20(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1420dc340(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3a20

// @f4 0x1423c3a50
namespace f4m_1423c3a50 {
void FUN_1420dc340(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 FUN_1423c3a50(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1420dc340(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3a50

// @f4 0x1423c3a80
namespace f4m_1423c3a80 {
void FUN_1420dc340(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 FUN_1423c3a80(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1420dc340(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3a80

// @f4 0x1423c3ab0
namespace f4m_1423c3ab0 {
void FUN_1420dc340(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned int, unsigned __int64);

unsigned __int64 FUN_1423c3ab0(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned int auiArg4, unsigned __int64 auiArg5)
{
	FUN_1420dc340(auiArg0, auiArg1, auiArg2, auiArg3, (unsigned int)auiArg4, auiArg5);
	return auiArg1;
}
}   // namespace f4m_1423c3ab0

// @f4 0x1423c3b40
namespace f4m_1423c3b40 {
struct ScriptContext;
struct PropertyName;
struct ScriptValue;

extern const PropertyName DAT_142f0a700;
void FUN_1420852c0(ScriptContext* context, const PropertyName* name,
                  ScriptValue* result, const ScriptValue* argument) throw();
void FUN_1420c6890(ScriptValue* value) throw();
void FUN_1420c6b30(ScriptValue* value) throw();

struct ScriptValue
{
    int32_t flags;
    void* reference;
    uint64_t payload;
    uint64_t extendedPayload;

    ScriptValue() : flags(0), reference(0) {}

    ~ScriptValue() throw()
    {
        int32_t type = flags;
        if ((type & 0x1f) > 9)
        {
            if ((static_cast<uint8_t>(static_cast<uint32_t>(type) >> 9) & 1) ? true : false)
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }
};

void FUN_1423c3b40(ScriptContext* context, uint64_t& payload, const ScriptValue* argument)
{
    ScriptValue value;
    FUN_1420852c0(context, &DAT_142f0a700, &value, argument);
    payload = value.payload;
}
}   // namespace f4m_1423c3b40

// @f4 0x1423c3ba0
namespace f4m_1423c3ba0 {
extern const unsigned char DAT_142f08d58[];

// src: PDB 1.10.155 - Scaleform::GFx::AS3::Value
struct AS3Value
{
    int Flags;         // 0x0
    int pad_04;        // 0x4
    void* pWeakProxy;  // 0x8
    union
    {
        struct
        {
            void* VStr;  // 0x10
            void* VObj;  // 0x18
        } VS;
        double VNumber;  // 0x10
    } value;
};

extern "C" void FUN_1420852c0(void* vm, const unsigned char* typeInfo, AS3Value* to,
                              const AS3Value* from);
extern "C" void FUN_1420c6890(AS3Value* value);
extern "C" void FUN_1420c6b30(AS3Value* value);

// Scaleform::GFx::AS3::Convert<Scaleform::GFx::AS3::Instances::fl_geom::PerspectiveProjection *,Scaleform::GFx::AS3::Value>
// src: PDB 1.10.155
void FUN_1423c3ba0(void* vm, void** to, const AS3Value* from)
{
    AS3Value v;
    v.Flags = 0;
    v.pWeakProxy = nullptr;
    FUN_1420852c0(vm, DAT_142f08d58, &v, from);
    int flags = v.Flags;
    *to = v.value.VS.VStr;
    if ((flags & 0x1f) > 9)
    {
        if (((unsigned char)((unsigned int)flags >> 9)) & 1)
            FUN_1420c6b30(&v);
        else
            FUN_1420c6890(&v);
    }
}
}   // namespace f4m_1423c3ba0

// @f4 0x1423c3c00
namespace f4m_1423c3c00 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// Reference-counted garbage-collected base, 328th generation.
// src: PDB 1.10.155
class RefCountBaseGC
{
public:
    void* __vftable;
    void* _pRCC;
    const RefCountBaseGC* pNext;
    const RefCountBaseGC* pPrev;
    unsigned int RefCount;
};

// src: PDB 1.10.155
template <class T>
class SPtr
{
public:
    T* pObject;
};

class Value;

namespace Instances {
namespace fl_geom {

// src: PDB 1.10.155
class ColorTransform : public RefCountBaseGC
{
};

} // namespace fl_geom
} // namespace Instances

// Value::AssignUnsafe  // src: PDB 1.10.155
void FUN_142081560(Value* to, RefCountBaseGC* pobject);

// RefCountBaseGC<328>::ReleaseInternal  // src: PDB 1.10.155
void FUN_1420c6790(RefCountBaseGC* self);

// ConvertUnsafe<Value, SPtr<ColorTransform>>  // src: PDB 1.10.155
void FUN_1423c3c00(Value* to, const SPtr<Instances::fl_geom::ColorTransform>* from)
{
    Instances::fl_geom::ColorTransform* pObject = from->pObject;

    if (pObject != nullptr)
        pObject->RefCount = (pObject->RefCount + 1) & 0x8FBFFFFF;

    FUN_142081560(to, pObject);

    if (pObject != nullptr && ((uintptr_t)pObject & 1) == 0)
    {
        unsigned int refCount = pObject->RefCount;
        if ((refCount & 0x3FFFFF) != 0)
        {
            pObject->RefCount = refCount - 1;
            FUN_1420c6790(pObject);
        }
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423c3c00

// @f4 0x1423c3c50
namespace f4m_1423c3c50 {
struct GCObject1423c3c50;
extern void FUN_1420c6790(GCObject1423c3c50* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423c3c50 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        FUN_1420c6790(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423c3c50 {
    GCObject1423c3c50* object;

    GCPtr1423c3c50(const GCPtr1423c3c50& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423c3c50()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423c3c50;
extern void FUN_142081560(GCHolder1423c3c50* holder, GCObject1423c3c50* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423c3c50_Set(GCHolder1423c3c50* holder, const GCPtr1423c3c50& value)
{
    GCPtr1423c3c50 held(value);
    FUN_142081560(holder, held.object);
}
}   // namespace f4m_1423c3c50

// @f4 0x1423c3ca0
namespace f4m_1423c3ca0 {
struct GCObject1423c3ca0;
extern void FUN_1420c6790(GCObject1423c3ca0* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423c3ca0 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        FUN_1420c6790(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423c3ca0 {
    GCObject1423c3ca0* object;

    GCPtr1423c3ca0(const GCPtr1423c3ca0& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423c3ca0()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423c3ca0;
extern void FUN_142081560(GCHolder1423c3ca0* holder, GCObject1423c3ca0* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423c3ca0_Set(GCHolder1423c3ca0* holder, const GCPtr1423c3ca0& value)
{
    GCPtr1423c3ca0 held(value);
    FUN_142081560(holder, held.object);
}
}   // namespace f4m_1423c3ca0

// @f4 0x1423c3cf0
namespace f4m_1423c3cf0 {
struct GCObject1423c3cf0;
extern void FUN_1420c6790(GCObject1423c3cf0* object) throw();

// A garbage-collected object: the low 22 bits of refCount count references, the high bits are collector flags.
struct GCObject1423c3cf0 {
    char header[0x20];
    uint32_t refCount;

    void AddRef() { refCount = (refCount + 1) & 0x8fbfffff; }
    void Release()
    {
        if ((refCount & 0x3fffff) == 0) {
            return;
        }
        --refCount;
        FUN_1420c6790(this);
    }
};

// Strong pointer; a set low bit marks a pointer that holds no reference.
struct GCPtr1423c3cf0 {
    GCObject1423c3cf0* object;

    GCPtr1423c3cf0(const GCPtr1423c3cf0& other) : object(other.object)
    {
        if (object) {
            object->AddRef();
        }
    }
    ~GCPtr1423c3cf0()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1)) {
            object->Release();
        }
    }
};

struct GCHolder1423c3cf0;
extern void FUN_142081560(GCHolder1423c3cf0* holder, GCObject1423c3cf0* object) throw();

// src: reasoned name (holds a reference to the object across the call)
void GCHolder1423c3cf0_Set(GCHolder1423c3cf0* holder, const GCPtr1423c3cf0& value)
{
    GCPtr1423c3cf0 held(value);
    FUN_142081560(holder, held.object);
}
}   // namespace f4m_1423c3cf0

// @f4 0x1423c3e80
namespace f4m_1423c3e80 {
uint64_t FUN_1421abe60(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142ebe640[];

uint64_t FUN_1423c3e80(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2 + 0x208);
    const uint64_t callResult1 = FUN_1421abe60(value1, reinterpret_cast<uintptr_t>(DAT_142ebe640), static_cast<uint32_t>(static_cast<uint64_t>(0) + 0xb), 0);
    *reinterpret_cast<uint64_t*>(arg1) = callResult1;
    *reinterpret_cast<uint32_t*>(callResult1 + 0x18) = (*reinterpret_cast<const uint32_t*>(callResult1 + 0x18) + 1);
    return arg1;
}
}   // namespace f4m_1423c3e80

// @f4 0x1423c3f90
namespace f4m_1423c3f90 {
// Reference-counted modifier produced by the factory; +0x18 is its count.
struct Modifier {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t refCount;       // +0x18
};

// Component whose factory at +0x208 creates named modifiers.  src: reasoned name.
struct CameraComponent {
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038, unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0A0, unk0A8, unk0B0, unk0B8, unk0C0, unk0C8, unk0D0, unk0D8, unk0E0, unk0E8, unk0F0, unk0F8, unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1A0, unk1A8, unk1B0, unk1B8, unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8, unk200;
    void* modifierFactory;  // +0x208
};

// Holder that keeps the produced modifier at +0x00.  src: reasoned name ("eulerAngles" member).
struct EulerAngleModifierHolder {
    Modifier* modifier;     // +0x00
};

// Looks up a named modifier through the component's factory.
extern "C" Modifier* FUN_1421abe60(void* factory, const char* name, int nameLength, int flags);

EulerAngleModifierHolder* CreateEulerAngleModifier(EulerAngleModifierHolder* self, CameraComponent* component)
{
    void* factory = component->modifierFactory;
    Modifier* modifier = FUN_1421abe60(factory, "eulerAngles", 11, 0);
    self->modifier = modifier;
    ++modifier->refCount;
    return self;
}
}   // namespace f4m_1423c3f90
