// src/f4staging/f4blk_1423b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423be2d0
namespace f4m_1423be2d0 {
struct Object
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Source
{
    uint8_t unknown000[0x10];
    uint8_t* unknown010;
};

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
};

struct Aux
{
    uint64_t unknown000;
    uint64_t unknown008;
};

void FUN_1423c5ce0(Result* result, Object* object, uint64_t value, int32_t count, uint64_t extra, Aux* aux);

extern int32_t DAT_1465929e8;
extern void (*DAT_1465929e0)(uint8_t*, uint64_t, uint64_t, uint64_t);

void FUN_1423be2d0(void* context, Object* object, Source* source, uint64_t value, int32_t count, uint64_t extra)
{
    uint8_t* data = source->unknown010;
    Result result;
    Aux aux = {};
    FUN_1423c5ce0(&result, object, value, count, extra, &aux);
    if (object->unknown0a8 != 0)
        return;
    DAT_1465929e0(data + DAT_1465929e8, result.unknown008, result.unknown010, result.unknown018);
}
}   // namespace f4m_1423be2d0

// @f4 0x1423be400
namespace f4m_1423be400 {
struct NumericCallContext;
struct NumericCallArguments {
    void* values;
    uint32_t count;
    void* receiver;
};
struct NumericCallResult;
// src: modding community; AS3 values use a number or a pair of object references.
union NumericPayload {
    double number;
    struct { void* first; void* second; } objects;
};
struct NumericCallResult {
    uint32_t flags;
    void* typeInfo;
    NumericPayload payload;
};

extern double FUN_1421ae900();
extern void (*DAT_146592c80)(void* receiver, double* value);
extern int32_t DAT_146592c88;

struct NumericInvocation {
    NumericCallContext* context;
    NumericCallResult* output;
    double value;
    NumericInvocation(NumericCallContext* context, NumericCallResult* output)
        : context(context), output(output), value(FUN_1421ae900()) {}
};

// src: reasoned name; invokes a numeric binding and stores its result when the context allows it.
void InvokeBoundNumericValue(void* environment, NumericCallContext* context,
                            const NumericCallArguments* arguments, NumericCallResult* output)
{
    (void)environment;
    void* receiver = arguments->receiver;
    NumericInvocation invocation(context, output);
    DAT_146592c80(static_cast<char*>(receiver) + DAT_146592c88, &invocation.value);
    if (!reinterpret_cast<const uint8_t*>(invocation.context)[0xa8]) {
        NumericCallResult* result = invocation.output;
        NumericPayload payload;
        payload.number = invocation.value;
        result->flags = (result->flags & ~0x1bU) | 4U;
        result->payload = payload;
    }
}
}   // namespace f4m_1423be400

// @f4 0x1423be470
namespace f4m_1423be470 {
extern int DAT_1465929f8;
extern void (*DAT_1465929f0)(void*, void*);

void FUN_1423be470(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465929f0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465929f8, apD);
}
}   // namespace f4m_1423be470

// @f4 0x1423be5f0
namespace f4m_1423be5f0 {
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
extern int DAT_146592c98;
extern void (*DAT_146592c90)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423be5f0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592c90(DAT_146592c98 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423be5f0

// @f4 0x1423be680
namespace f4m_1423be680 {
extern int DAT_1465927f8;
extern void (*DAT_1465927f0)(void*, void*);

void FUN_1423be680(void* apA, void* apB, char* apC, void* apD)
{
	DAT_1465927f0(*reinterpret_cast<char**>(apC + 0x10) + DAT_1465927f8, apD);
}
}   // namespace f4m_1423be680

// @f4 0x1423be6a0
namespace f4m_1423be6a0 {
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

extern LookupFn DAT_146592ca0;
extern int32_t DAT_146592ca8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423be6a0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592ca0(holder->unk10 + DAT_146592ca8, &l.obj);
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
}   // namespace f4m_1423be6a0

// @f4 0x1423be750
namespace f4m_1423be750 {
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

extern NumberSetterMethod DAT_146592800;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423be750(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146592800)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423be750

// @f4 0x1423be930
namespace f4m_1423be930 {
extern int DAT_146592818;
extern void (*DAT_146592810)(void*, void*);

void FUN_1423be930(void* apA, void* apB, char* apC, void* apD)
{
	DAT_146592810(*reinterpret_cast<char**>(apC + 0x10) + DAT_146592818, apD);
}
}   // namespace f4m_1423be930

// @f4 0x1423be950
namespace f4m_1423be950 {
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

extern LookupFn DAT_146592cc0;
extern int32_t DAT_146592cc8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423be950(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146592cc0(holder->unk10 + DAT_146592cc8, &l.obj);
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
}   // namespace f4m_1423be950

// @f4 0x1423beb70
namespace f4m_1423beb70 {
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
extern int DAT_146592828;
extern void (*DAT_146592820)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423beb70(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146592820(DAT_146592828 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423beb70

// @f4 0x1423befe0
namespace f4m_1423befe0 {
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
extern const ClassInfo DAT_142f090f0;
extern const void* const DAT_142f0ba30[];
extern const void* const DAT_142f0b9b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_geom {
class Transform
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Transform(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0ba30;
    }
    static Pickable<Transform> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_geom {
class Transform
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    Transform(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0b9b0;
    }
};
}}

namespace Classes { namespace fl_geom {
class Transform;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f090f0 (TypeInfo "Transform", package "flash.geom"; its factory slot is this function)
Pickable<ClassTraits::fl_geom::Transform> ClassTraits::fl_geom::Transform::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<Transform> ctr(new (mh) Transform(vm, DAT_142f090f0));
    Pickable<InstanceTraits::fl_geom::Transform> itr(new (mh) InstanceTraits::fl_geom::Transform(vm, DAT_142f090f0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423befe0
