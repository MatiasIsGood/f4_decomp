// src/f4staging/f4blk_1423c0000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <type_traits>

// @f4 0x1423c0120
namespace f4m_1423c0120 {
// The result of a value conversion (a class with a constructor, so it is returned through a hidden pointer).
class CheckResult {
public:
    CheckResult(bool ok) : result(ok) {}
    bool result;
};

// An ActionScript 3 value: kind flags (low five bits), a bonus word and a two-word payload (0x20 bytes).
struct Value {
    uint32_t flags;
    void* bonus;
    void* object;
    void* unk18;

    CheckResult FUN_1420872e0(double& number) const;
};

// The virtual machine; only its pending-exception flag is used here.
struct VM {
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};

struct ThunkInfo;

struct InstanceBase {
    void* unk00;
};
struct InstanceInterface {
    void* unk00;
};
// The native object the thunk calls into (more than one base, so its member pointers carry a this adjustment).
struct Instance : InstanceBase, InstanceInterface {
};

double FUN_1421ae900();

extern void (Instance::*DAT_146592d60)(Value& result, double a0, double a1);

struct DefaultArgs {
    DefaultArgs(double first, double second) : a0(first), a1(second) {}
    double a0;
    double a1;
};

struct UnboxArgs0 {
    UnboxArgs0(VM& machine, Value& returned) : vm(machine), result(returned) {}
    VM& vm;
    Value& result;
};

struct UnboxArgs1 : UnboxArgs0 {
    UnboxArgs1(VM& machine, Value& returned, unsigned argc, const Value* argv, const DefaultArgs& defaults)
        : UnboxArgs0(machine, returned), a0(defaults.a0)
    {
        if (argc > 0)
            argv[0].FUN_1420872e0(a0);
    }
    double a0;
};

struct UnboxArgs2 : UnboxArgs1 {
    UnboxArgs2(VM& machine, Value& returned, unsigned argc, const Value* argv, const DefaultArgs& defaults)
        : UnboxArgs1(machine, returned, argc, argv, defaults), a1(defaults.a1)
    {
        if (!machine.IsException() && argc > 1)
            argv[1].FUN_1420872e0(a1);
    }
    double a1;
};

// Native method thunk taking two Numbers: unboxes the arguments (NaN when missing) and, unless the VM has a pending
// exception, calls the bound method with the result value and both numbers.
void FUN_1423c0120(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = static_cast<Instance*>(self.object);
    UnboxArgs2 args(vm, result, argc, argv, DefaultArgs(FUN_1421ae900(), FUN_1421ae900()));
    if (!vm.IsException())
        (object->*DAT_146592d60)(args.result, args.a0, args.a1);
}
}   // namespace f4m_1423c0120

// @f4 0x1423c01f0
namespace f4m_1423c01f0 {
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

extern NumberSetterMethod DAT_146592b00;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c01f0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592b00)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c01f0

// @f4 0x1423c0310
namespace f4m_1423c0310 {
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

extern NumberSetterMethod DAT_146592870;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423c0310(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592870)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423c0310

// @f4 0x1423c0380
namespace f4m_1423c0380 {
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

extern LookupFn DAT_146592e10;
extern int32_t DAT_146592e18;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c0380(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592e10(holder->unk10 + DAT_146592e18, &l.obj);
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
}   // namespace f4m_1423c0380

// @f4 0x1423c04e0
namespace f4m_1423c04e0 {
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
extern "C" void FUN_1423c6e50(void* cls, void* classTraits);
extern const ClassInfo DAT_142f08de8;
extern const void* const DAT_142f0af50[];
extern const void* const DAT_142f0aed0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class Vector3D
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Vector3D(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0af50;
    }
    static Pickable<Vector3D> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class Vector3D
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Vector3D(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0aed0;
    }
};
}}

namespace Classes { namespace fl_geom {
class Vector3D;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f08de8 (TypeInfo "Vector3D", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::Vector3D> ClassTraits::fl_geom::Vector3D::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Vector3D> ctr(new (mh) Vector3D(vm, DAT_142f08de8));
    Pickable<InstanceTraits::fl_geom::Vector3D> itr(new (mh) InstanceTraits::fl_geom::Vector3D(vm, DAT_142f08de8));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x68, 0);
    if (cl)
        FUN_1423c6e50(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423c04e0

// @f4 0x1423c05c0
namespace f4m_1423c05c0 {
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
extern int DAT_146592b18;
extern void (*DAT_146592b10)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423c05c0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592b10(DAT_146592b18 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423c05c0

// @f4 0x1423c0650
namespace f4m_1423c0650 {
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

extern LookupFn DAT_146592880;
extern int32_t DAT_146592888;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c0650(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592880(holder->unk10 + DAT_146592888, &l.obj);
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
}   // namespace f4m_1423c0650

// @f4 0x1423c07b0
namespace f4m_1423c07b0 {
extern double FUN_1421ae900();
struct CheckResult_1423c07b0 { bool result; };
struct Value_1423c07b0;
extern CheckResult_1423c07b0* FUN_1420872e0(const Value_1423c07b0* val, CheckResult_1423c07b0* cr, double& out);

struct VU_1423c07b0 {
    union {
        bool vbool;
        int32_t vint;
        uint32_t vuint;
        double vnumber;
        struct {
            void* p1;
            void* p2;
        } vptr;
    };
    
};

struct Value_1423c07b0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423c07b0 value;

};

struct VM_1423c07b0 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423c07b0 { uint64_t a; };
struct BaseB_1423c07b0 { uint64_t b; };
struct Target_1423c07b0 : BaseA_1423c07b0, BaseB_1423c07b0 {};

typedef void (Target_1423c07b0::*MethodPtr_1423c07b0)(Value_1423c07b0&, double, double, double, double, double);
extern MethodPtr_1423c07b0 DAT_146592a20;

struct UnboxBase_1423c07b0 {
    VM_1423c07b0* vm;
    Value_1423c07b0* result;

    __forceinline UnboxBase_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res)
        : vm(&v), result(&res) {}
};
struct UnboxArgV1_1423c07b0 : UnboxBase_1423c07b0 {
    double a1;

    __forceinline UnboxArgV1_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1)
        : UnboxBase_1423c07b0(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1423c07b0 cr; FUN_1420872e0(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_1423c07b0 : UnboxArgV1_1423c07b0 {
    double a2;

    __forceinline UnboxArgV2_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2)
        : UnboxArgV1_1423c07b0(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1423c07b0 cr; FUN_1420872e0(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_1423c07b0 : UnboxArgV2_1423c07b0 {
    double a3;

    __forceinline UnboxArgV3_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2, double d3)
        : UnboxArgV2_1423c07b0(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            CheckResult_1423c07b0 cr; FUN_1420872e0(&argv[2], &cr, a3);
        }
    }
};
struct UnboxArgV4_1423c07b0 : UnboxArgV3_1423c07b0 {
    double a4;

    __forceinline UnboxArgV4_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2, double d3, double d4)
        : UnboxArgV3_1423c07b0(v, res, argc, argv, d1, d2, d3), a4(d4) {
        if (!v.handleException && argc > 3) {
            CheckResult_1423c07b0 cr; FUN_1420872e0(&argv[3], &cr, a4);
        }
    }
};
struct UnboxArgV5_1423c07b0 : UnboxArgV4_1423c07b0 {
    double a5;

    __forceinline UnboxArgV5_1423c07b0(VM_1423c07b0& v, Value_1423c07b0& res, uint32_t argc, const Value_1423c07b0* argv, double d1, double d2, double d3, double d4, double d5)
        : UnboxArgV4_1423c07b0(v, res, argc, argv, d1, d2, d3, d4), a5(d5) {
        if (!v.handleException && argc > 4) {
            CheckResult_1423c07b0 cr; FUN_1420872e0(&argv[4], &cr, a5);
        }
    }
};

struct ThunkInfo_1423c07b0 {};

struct ThunkFunc5_1423c07b0 {
    static void Func(const ThunkInfo_1423c07b0& ti, VM_1423c07b0& vm, const Value_1423c07b0& _this, Value_1423c07b0& result, uint32_t argc, const Value_1423c07b0* argv);
};

// src: PC_PDB_2019 0x1423c07b0
void ThunkFunc5_1423c07b0::Func(const ThunkInfo_1423c07b0& ti, VM_1423c07b0& vm, const Value_1423c07b0& _this, Value_1423c07b0& result, uint32_t argc, const Value_1423c07b0* argv) {
    Target_1423c07b0* obj = (Target_1423c07b0*)_this.value.vptr.p1;
    UnboxArgV5_1423c07b0 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900(), 0.0, 0.0, 0.0);
    if (!vm.handleException) {
        (obj->*DAT_146592a20)(*args.result, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
}
}   // namespace f4m_1423c07b0

// @f4 0x1423c0940
namespace f4m_1423c0940 {
extern int DAT_146592d88;
extern void (*DAT_146592d80)(void*, void*);

void FUN_1423c0940(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592d80(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592d88, apD);
}
}   // namespace f4m_1423c0940

// @f4 0x1423c0960
namespace f4m_1423c0960 {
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

extern LookupFn DAT_146592b20;
extern int32_t DAT_146592b28;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c0960(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592b20(holder->unk10 + DAT_146592b28, &l.obj);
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
}   // namespace f4m_1423c0960

// @f4 0x1423c0ac0
namespace f4m_1423c0ac0 {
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

extern LookupFn DAT_146592e30;
extern int32_t DAT_146592e38;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c0ac0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592e30(holder->unk10 + DAT_146592e38, &l.obj);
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
}   // namespace f4m_1423c0ac0

// @f4 0x1423c0b70
namespace f4m_1423c0b70 {
extern void (*DAT_146592d90)(void* target, void* slot);
extern int32_t DAT_146592d98;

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

void FUN_1423c0b70(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146592d90(anchor + DAT_146592d98, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423c0b70

// @f4 0x1423c0be0
namespace f4m_1423c0be0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: reasoned from the callback signature.
struct ThunkInfo;
class __multiple_inheritance Instance;

// src: reasoned from the conversion's status return.
struct CheckResult {
    bool succeeded;
};

// src: reasoned from the argument stride and receiver payload.
struct Value {
    std::aligned_storage<16, 8>::type metadata;
    Instance* object;
    uintptr_t auxiliaryPayload;

    CheckResult FUN_1420872e0(double& number) const;
};

// src: reasoned from the exception check during argument conversion.
struct VM {
    std::aligned_storage<0xa8, 8>::type runtimeState;
    bool handlingException;
};

}
}
}

using namespace Scaleform::GFx::AS3;

extern double FUN_1421ae900();
extern void (Instance::*DAT_146592a30)(Value&, double, double, double, double, double);

// src: reasoned from converting up to five numeric arguments and invoking the bound method.
void InvokeFiveNumberThunk(const ThunkInfo&, VM& vm, const Value& receiver, Value& result,
                          unsigned count, const Value* values)
{
    Instance* instance = receiver.object;
    double secondDefault = FUN_1421ae900();
    // src: reasoned from the result buffer and converted positional arguments.
    struct Arguments {
        VM* vm;
        Value* result;
        double first;
        double second;
        double third;
        double fourth;
        double fifth;
    };
    double firstDefault = FUN_1421ae900();
    Arguments args;
    args.result = &result;
    unsigned supplied = count;
    args.vm = &vm;
    args.first = firstDefault;
    if (supplied > 0)
        values[0].FUN_1420872e0(args.first);
    args.second = secondDefault;
    if (!vm.handlingException && supplied > 1)
        values[1].FUN_1420872e0(args.second);
    args.third = 0.0;
    if (!vm.handlingException && supplied > 2)
        values[2].FUN_1420872e0(args.third);
    args.fourth = 0.0;
    if (!vm.handlingException && supplied > 3)
        values[3].FUN_1420872e0(args.fourth);
    args.fifth = 0.0;
    if (!vm.handlingException) {
        if (supplied > 4)
            values[4].FUN_1420872e0(args.fifth);
        if (!vm.handlingException)
            (instance->*DAT_146592a30)(*args.result, args.first, args.second, args.third,
                                     args.fourth, args.fifth);
    }
}
}   // namespace f4m_1423c0be0

// @f4 0x1423c0d70
namespace f4m_1423c0d70 {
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

extern LookupFn DAT_1465928a0;
extern int32_t DAT_1465928a8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423c0d70(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_1465928a0(holder->unk10 + DAT_1465928a8, &l.obj);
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
}   // namespace f4m_1423c0d70
