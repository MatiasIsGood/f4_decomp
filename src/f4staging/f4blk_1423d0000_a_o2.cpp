// src/f4staging/f4blk_1423d0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423da010
namespace f4m_1423da010 {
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
extern int DAT_146593048;
extern void (*DAT_146593040)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423da010(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146593040(DAT_146593048 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da010

// @f4 0x1423da0a0
namespace f4m_1423da0a0 {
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

extern LookupFn DAT_146593150;
extern int32_t DAT_146593158;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423da0a0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146593150(holder->unk10 + DAT_146593158, &l.obj);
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
}   // namespace f4m_1423da0a0

// @f4 0x1423da150
namespace f4m_1423da150 {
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
extern const ClassInfo DAT_142f0daa0;
extern const void* const DAT_142f0f2f0[];
extern const void* const DAT_142f0e3b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class ShaderFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ShaderFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0f2f0;
    }
    static Pickable<ShaderFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class ShaderFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    ShaderFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0e3b0;
    }
};
}}

namespace Classes { namespace fl_filters {
class ShaderFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0daa0 (TypeInfo "ShaderFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::ShaderFilter> ClassTraits::fl_filters::ShaderFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<ShaderFilter> ctr(new (mh) ShaderFilter(vm, DAT_142f0daa0));
    Pickable<InstanceTraits::fl_filters::ShaderFilter> itr(new (mh) InstanceTraits::fl_filters::ShaderFilter(vm, DAT_142f0daa0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423da150

// @f4 0x1423da230
namespace f4m_1423da230 {
extern int DAT_146593058;
extern void (*DAT_146593050)(long long, unsigned int*);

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
void FUN_1423da230(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593050(static_cast<long long>(DAT_146593058) + source->offset, &lookup.code);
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
}   // namespace f4m_1423da230

// @f4 0x1423da350
namespace f4m_1423da350 {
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

extern NumberSetterMethod DAT_1465931e0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423da350(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_1465931e0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423da350

// @f4 0x1423da3c0
namespace f4m_1423da3c0 {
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
class __multiple_inheritance BlurFilter;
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
extern void (Instances::fl_filters::BlurFilter::*DAT_146593060)(Value& result, long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::BlurFilter, 5, Value, long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::BlurFilter* object = static_cast<Instances::fl_filters::BlurFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593060)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423da3c0

// @f4 0x1423da430
namespace f4m_1423da430 {
extern void (*DAT_146593170)(void* target, void* slot);
extern int32_t DAT_146593178;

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

void FUN_1423da430(void* owner, SceneObject* object, AnimationContext* context, void* target) {
    char* anchor = context->anchor;
    Frame frame;
    frame.object = object;
    frame.target = target;
    frame.ref = &frame.object->node->attachment->object;
    ++frame.ref->refCount;
    DAT_146593170(anchor + DAT_146593178, &frame.ref);
    if (!frame.object->visible)
        FUN_142081480(frame.target, &frame.ref);
    frame.ref->Release();
}
}   // namespace f4m_1423da430

// @f4 0x1423da4a0
namespace f4m_1423da4a0 {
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

extern LookupFn DAT_146593070;
extern int32_t DAT_146593078;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423da4a0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146593070(holder->unk10 + DAT_146593078, &l.obj);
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
}   // namespace f4m_1423da4a0

// @f4 0x1423da550
namespace f4m_1423da550 {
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
extern int DAT_1465931f8;
extern void (*DAT_1465931f0)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423da550(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_1465931f0(DAT_1465931f8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da550

// @f4 0x1423da6e0
namespace f4m_1423da6e0 {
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

extern NumberSetterMethod DAT_146593200;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423da6e0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593200)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423da6e0

// @f4 0x1423da750
namespace f4m_1423da750 {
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

extern NumberSetterMethod DAT_146593190;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423da750(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593190)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423da750

// @f4 0x1423da7c0
namespace f4m_1423da7c0 {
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
extern const ClassInfo DAT_142f0d080;
extern const void* const DAT_142f0e430[];
extern const void* const DAT_142f0e3b0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class BitmapFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0e430;
    }
    static Pickable<BitmapFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class BitmapFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    BitmapFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0e3b0;
    }
};
}}

namespace Classes { namespace fl_filters {
class BitmapFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d080 (TypeInfo "BitmapFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::BitmapFilter> ClassTraits::fl_filters::BitmapFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<BitmapFilter> ctr(new (mh) BitmapFilter(vm, DAT_142f0d080));
    Pickable<InstanceTraits::fl_filters::BitmapFilter> itr(new (mh) InstanceTraits::fl_filters::BitmapFilter(vm, DAT_142f0d080));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423da7c0

// @f4 0x1423da8a0
namespace f4m_1423da8a0 {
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
extern int DAT_146593218;
extern void (*DAT_146593210)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423da8a0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146593210(DAT_146593218 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da8a0

// @f4 0x1423da930
namespace f4m_1423da930 {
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
extern int DAT_1465931a8;
extern void (*DAT_1465931a0)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423da930(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_1465931a0(DAT_1465931a8 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423da930

// @f4 0x1423da9c0
namespace f4m_1423da9c0 {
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
extern const ClassInfo DAT_142f0d0e0;
extern const void* const DAT_142f0f1d0[];
extern const void* const DAT_142f0f150[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_filters {
class GlowFilter
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GlowFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f0f1d0;
    }
    static Pickable<GlowFilter> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_filters {
class GlowFilter
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GlowFilter(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f0f150;
    }
};
}}

namespace Classes { namespace fl_filters {
class GlowFilter;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f0d0e0 (TypeInfo "GlowFilter", package "flash.filters"; its factory slot is this function)
Pickable<ClassTraits::fl_filters::GlowFilter> ClassTraits::fl_filters::GlowFilter::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GlowFilter> ctr(new (mh) GlowFilter(vm, DAT_142f0d0e0));
    Pickable<InstanceTraits::fl_filters::GlowFilter> itr(new (mh) InstanceTraits::fl_filters::GlowFilter(vm, DAT_142f0d0e0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_1423da9c0

// @f4 0x1423daaa0
namespace f4m_1423daaa0 {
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

extern NumberSetterMethod DAT_146593220;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423daaa0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593220)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423daaa0

// @f4 0x1423dab10
namespace f4m_1423dab10 {
class __multiple_inheritance Listener;

struct MovieContext
{
    void* movieState[21];
    bool blockCallbacks;
};

struct CallbackTarget
{
    void* handler;
    void* movie;
    Listener* listener;
};

struct ActionValue
{
    uint32_t type;
    void* objectInterface;
    double number;
    double auxiliary;
};

union CallbackResult
{
    ActionValue* value;
    double storage;
};

struct CallbackArguments
{
    MovieContext* context;
    CallbackResult result;
    double number;
};

double FUN_1421ae900();
extern void (Listener::*DAT_1465931b0)(double*);

void FUN_1423dab10(void* handler, MovieContext* context, const CallbackTarget* target,
                  ActionValue* result)
{
    Listener* listener = target->listener;
    CallbackArguments callback;
    callback.context = context;
    callback.result.value = result;
    callback.number = FUN_1421ae900();

    (listener->*DAT_1465931b0)(&callback.number);
    if (!callback.context->blockCallbacks)
    {
        ActionValue* value = callback.result.value;
        const uint32_t type = value->type;
        value->number = callback.number;
        value->type = (type & ~0x1bu) | 4;
        value->auxiliary = callback.result.storage;
    }
}
}   // namespace f4m_1423dab10

// @f4 0x1423dab80
namespace f4m_1423dab80 {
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
extern int DAT_146593238;
extern void (*DAT_146593230)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423dab80(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146593230(DAT_146593238 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423dab80

// @f4 0x1423dac10
namespace f4m_1423dac10 {
// A tagged script value: a five-bit type tag at +0 and the payload at +0x10.
struct ScriptValue {
    uint32_t type;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    double number;
};

// The object a script property belongs to.  While mirrorOnly is set the value
// stays on the mirror side and the property handler is not called.
struct PropertyOwner {
    uint8_t unk00[0xa8];
    uint8_t mirrorOnly;
};

// The mirror object the installed handler forwards the property write to.
struct PropertyMirror {
    void* unk00;
    void* unk08;
    char* target;
};

// The property write handed to the handler.
struct PropertyCall {
    PropertyOwner* owner;
    void* value;
    double number;
};

typedef void (*PropertyHandler)(char* target, void* value, double number);

// Installed by the UI layer: the handler, and the offset of the target inside
// the mirror it is called with.
extern PropertyHandler DAT_1465931c0;
extern int32_t DAT_1465931c8;

double FUN_1421ae900();
ScriptValue* FUN_1420872e0(ScriptValue* value, bool* read, double* out);

// Writes a script value as the Y scale of the property's mirror.
// src: STRING "scaleY"
void SetScaleY(void* self, PropertyOwner* owner, PropertyMirror* mirror, void* value,
               uint32_t readable, ScriptValue* source)
{
    char* target = mirror->target;
    PropertyCall call;
    call.number = FUN_1421ae900();
    call.owner = owner;
    call.value = value;
    if (readable > 0) {
        FUN_1420872e0(source, reinterpret_cast<bool*>(&readable), &call.number);
    }
    if (owner->mirrorOnly == 0) {
        DAT_1465931c0(target + DAT_1465931c8, call.value, call.number);
    }
}
}   // namespace f4m_1423dac10

// @f4 0x1423daca0
namespace f4m_1423daca0 {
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

extern NumberSetterMethod DAT_146593240;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423daca0(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593240)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423daca0

// @f4 0x1423dad10
namespace f4m_1423dad10 {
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

extern LookupFn DAT_1465931d0;
extern int32_t DAT_1465931d8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1423dad10(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_1465931d0(holder->unk10 + DAT_1465931d8, &l.obj);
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
}   // namespace f4m_1423dad10

// @f4 0x1423dadc0
namespace f4m_1423dadc0 {
struct ThunkInfo;
struct Instance;

struct VM {
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};

struct CheckResult {
    bool result;
    CheckResult(bool r) : result(r) {}
};

struct Value {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    Instance* object;

    CheckResult FUN_1420872e0(double& number) const;
};

struct InstanceBase0 {
    void* unk00;
};

struct InstanceBase1 {
    void* unk08;
};

struct Instance : InstanceBase0, InstanceBase1 {
};

double FUN_1421ae900();

extern void (Instance::*DAT_146593250)(Value& result, double a0);

struct DefaultArgs1 {
    double a0;
    DefaultArgs1(double v0) : a0(v0) {}
};

struct UnboxArgs0 {
    VM& vm;
    Value& result;
    UnboxArgs0(VM& v, Value& r) : vm(v), result(r) {}
};

struct UnboxArgs1 : UnboxArgs0 {
    double a0;
    UnboxArgs1(VM& v, Value& r, unsigned argc, const Value* argv, const DefaultArgs1& defaults)
        : UnboxArgs0(v, r), a0(defaults.a0)
    {
        if (argc > 0)
            argv[0].FUN_1420872e0(a0);
    }
};

// Calls the bound one-number method on the instance held by the this value.
void FUN_1423dadc0(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    UnboxArgs1 args(vm, result, argc, argv, DefaultArgs1(FUN_1421ae900()));
    if (!vm.IsException())
        (object->*DAT_146593250)(args.result, args.a0);
}
}   // namespace f4m_1423dadc0

// @f4 0x1423dae50
namespace f4m_1423dae50 {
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

extern NumberSetterMethod DAT_146593350;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_1423dae50(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593350)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_1423dae50

// @f4 0x1423daec0
namespace f4m_1423daec0 {
extern int DAT_146593268;
extern void (*DAT_146593260)(long long, unsigned int*);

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
void FUN_1423daec0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593260(static_cast<long long>(DAT_146593268) + source->offset, &lookup.code);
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
}   // namespace f4m_1423daec0

// @f4 0x1423daf30
namespace f4m_1423daf30 {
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
extern int DAT_146593368;
extern void (*DAT_146593360)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_1423daf30(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146593360(DAT_146593368 + base, request.target, request.amount);
    }
}
}   // namespace f4m_1423daf30

// @f4 0x1423dafc0
namespace f4m_1423dafc0 {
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
class __multiple_inheritance DropShadowFilter;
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
extern void (Instances::fl_filters::DropShadowFilter::*DAT_146593270)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_filters::DropShadowFilter, 9, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_filters::DropShadowFilter* object = static_cast<Instances::fl_filters::DropShadowFilter*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593270)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423dafc0
