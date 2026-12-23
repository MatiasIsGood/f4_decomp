// src/f4staging/f4blk_142400000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14240a250
namespace f4m_14240a250 {
extern int DAT_146593ab8;
extern void (*DAT_146593ab0)(long long, unsigned int*);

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
void FUN_14240a250(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593ab0(static_cast<long long>(DAT_146593ab8) + source->offset, &lookup.code);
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
}   // namespace f4m_14240a250

// @f4 0x14240a2c0
namespace f4m_14240a2c0 {
struct Payload_14240a2c0
{
    union {
        uint64_t result;    // 0x00
        bool b;
    };
    uint64_t extra;         // 0x08
};

struct Var_14240a2c0
{
    uint32_t type;      // 0x00
    uint64_t value;     // 0x08
    Payload_14240a2c0 payload;     // 0x10

    bool IsHeap() const { return (type >> 9) & 1; }
    void SetBool(bool b)
    {
        type = (type & ~0x1eu) | 1;
        Payload_14240a2c0 p;
        p.b = b;
        payload = p;
    }
};

struct VM_14240a2c0
{
    char pad00[0xa8];
    bool failed;        // 0xa8
};

struct Context_14240a2c0
{
    VM_14240a2c0* vm;               // 0x00
    Var_14240a2c0* result;          // 0x08
    bool flag;                      // 0x10
    uint64_t value;                 // 0x18
};

struct Target_14240a2c0
{
    char pad00[0x10];
    char* object;                   // 0x10
};

extern char DAT_142ed8680;
extern int DAT_1465938b8;
extern void (*DAT_1465938b0)(void* self, bool* flag, uint64_t value);

void FUN_1420852c0(void* vm, void* type, Var_14240a2c0* out, const Var_14240a2c0* source);
void FUN_1420c6b30(Var_14240a2c0* v);
void FUN_1420c6890(Var_14240a2c0* v);

void FUN_14240a2c0(void* unused, VM_14240a2c0* vm, Target_14240a2c0* target, Var_14240a2c0* result, uint32_t argc, const Var_14240a2c0* argv)
{
    char* object = target->object;
    Context_14240a2c0 ctx;
    ctx.vm = vm;
    ctx.result = result;
    ctx.flag = false;
    ctx.value = 0;
    if (argc > 0)
    {
        Var_14240a2c0 v;
        v.type = 0;
        v.value = 0;
        FUN_1420852c0(vm, &DAT_142ed8680, &v, argv);
        ctx.value = v.payload.result;
        if ((int)(v.type & 0x1f) > 9)
        {
            if (v.IsHeap()) FUN_1420c6b30(&v); else FUN_1420c6890(&v);
        }
    }
    if (!vm->failed)
        DAT_1465938b0(object + DAT_1465938b8, &ctx.flag, ctx.value);
    if (!ctx.vm->failed)
        ctx.result->SetBool(ctx.flag);
}
}   // namespace f4m_14240a2c0

// @f4 0x14240a3b0
namespace f4m_14240a3b0 {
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
extern const ClassInfo DAT_142f15df0;
extern const void* const DAT_142f16e60[];
extern const void* const DAT_142f16ec0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class SystemEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SystemEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f16e60;
    }
    static Pickable<SystemEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class SystemEx;
}}

namespace Classes { namespace fl_gfx {
class SystemEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t constant_50;
    uint32_t constant_54;
    uint32_t constant_58;
    uint32_t constant_5c;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    SystemEx(ClassTraits::fl_gfx::SystemEx& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f16ec0;
        constant_50 = 1;
        constant_54 = 2;
        constant_58 = 4;
        constant_5c = 8;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15df0 (TypeInfo "SystemEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::SystemEx> ClassTraits::fl_gfx::SystemEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<SystemEx> ctr(new (mh) SystemEx(vm, DAT_142f15df0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::SystemEx> itr(static_cast<InstanceTraits::fl_gfx::SystemEx*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f15df0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::SystemEx> cl(new (mh) Classes::fl_gfx::SystemEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_14240a3b0

// @f4 0x14240a4b0
namespace f4m_14240a4b0 {
struct ConvertResult_14240a4b0
{
    bool ok;
    ConvertResult_14240a4b0() {}
};

struct GFxValue
{
    ConvertResult_14240a4b0 FUN_142088350(uint32_t* out) const;
};

struct HandlerBaseA_14240a4b0
{
    virtual ~HandlerBaseA_14240a4b0();
};

struct HandlerBaseB_14240a4b0
{
    virtual ~HandlerBaseB_14240a4b0();
};

struct Handler : public HandlerBaseA_14240a4b0, public HandlerBaseB_14240a4b0
{
};

typedef void (Handler::*HandlerMethod)(void* data, uint32_t value);

extern HandlerMethod DAT_146593ac0;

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

struct CallArgs_14240a4b0
{
    Caller* caller;
    void* data;
    uint32_t value;
};

void FUN_14240a4b0(void* self, Caller* caller, Owner* owner, void* data, uint32_t argCount, const GFxValue* args)
{
    Handler* handler = owner->handler;
    CallArgs_14240a4b0 call = { caller, data, 0 };
    if (argCount > 0)
    {
        args->FUN_142088350(&call.value);
    }
    if (!caller->disabled)
    {
        (handler->*DAT_146593ac0)(call.data, call.value);
    }
}
}   // namespace f4m_14240a4b0

// @f4 0x14240a520
namespace f4m_14240a520 {
struct CountedNode {
    uint8_t pad18[0x18];
    int32_t refCount;
};

struct Container {
    uint8_t pad00[0x40];
    CountedNode node;
};

struct Holder {
    uint8_t pad00[0x208];
    Container* container;
};

struct VmContext {
    uint8_t pad00[0x10];
    Holder* holder;
    uint8_t pad18[0x90];
    uint8_t flag;
};

struct ObjContext {
    uint8_t pad00[0x10];
    uint8_t* base;
};

extern "C" void FUN_1421aca00(CountedNode* node);

struct ASString {
    CountedNode* pNode;
};

struct Args {
    uint64_t pad00;
    uint64_t arg0;
    uint64_t arg1;
    CountedNode* result;
};

struct DefArgs {
    uint64_t pad00;
    ASString result;
};

typedef void (*DispatchFn)(uint8_t*, uint64_t, uint64_t, CountedNode**);

extern "C" int32_t DAT_1465938c8;
extern "C" DispatchFn DAT_1465938c0;

extern "C" __declspec(noalias) void FUN_14240d460(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        FUN_1421aca00(resultNode);
}

void FUN_14240a520(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
{
    ASString str;
    str.pNode = (CountedNode*)((uint8_t*)vm->holder->container + 0x40);
    void* arg = result;
    uint8_t* base = (&obj->base)[0];
    VmContext* vmCopy = vm;

    DefArgs defArgs;
    defArgs.pad00 = 0;
    defArgs.result = str;

    if (++str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);

    {
      Args args;
      FUN_14240d460(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_1465938c8;
          auto t1 = args.arg1;
          DAT_1465938c0(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);
}
}   // namespace f4m_14240a520

// @f4 0x14240a600
namespace f4m_14240a600 {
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
extern const ClassInfo DAT_142f15c80;
extern const void* const DAT_142f188e0[];
extern const void* const DAT_142f18860[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMECandidateListStyle
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMECandidateListStyle(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f188e0;
    }
    static Pickable<IMECandidateListStyle> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMECandidateListStyle
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMECandidateListStyle(VM& vm, const ClassInfo& ci)
    {
        FUN_142166ee0(this, vm, ci);
        vtable = DAT_142f18860;
    }
};
}}

namespace Classes { namespace fl_gfx {
class IMECandidateListStyle;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f15c80 (TypeInfo "IMECandidateListStyle", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMECandidateListStyle> ClassTraits::fl_gfx::IMECandidateListStyle::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMECandidateListStyle> ctr(new (mh) IMECandidateListStyle(vm, DAT_142f15c80));
    Pickable<InstanceTraits::fl_gfx::IMECandidateListStyle> itr(new (mh) InstanceTraits::fl_gfx::IMECandidateListStyle(vm, DAT_142f15c80));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x50, 0);
    if (cl)
        FUN_14205f840(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_14240a600

// @f4 0x14240a6e0
namespace f4m_14240a6e0 {
extern int DAT_146593ad8;
extern void (*DAT_146593ad0)(long long, unsigned int*);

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
void FUN_14240a6e0(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593ad0(static_cast<long long>(DAT_146593ad8) + source->offset, &lookup.code);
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
}   // namespace f4m_14240a6e0

// @f4 0x14240a750
namespace f4m_14240a750 {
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

extern LookupFn DAT_146593b50;
extern int32_t DAT_146593b58;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_14240a750(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146593b50(holder->unk10 + DAT_146593b58, &l.obj);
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
}   // namespace f4m_14240a750

// @f4 0x14240a8f0
namespace f4m_14240a8f0 {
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

extern "C" void FUN_142216d90(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void* FUN_142216df0(void* traits, VM& vm, const ClassInfo& ci);
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f16040;
extern const void* const DAT_142f18940[];
extern const void* const DAT_142f189a0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class IMEEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d90(this, vm, ci);
        vtable = DAT_142f18940;
    }
    static Pickable<IMEEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class IMEEx;
}}

namespace Classes { namespace fl_gfx {
class IMEEx
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    IMEEx(ClassTraits::fl_gfx::IMEEx& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f189a0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16040 (TypeInfo "IMEEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::IMEEx> ClassTraits::fl_gfx::IMEEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<IMEEx> ctr(new (mh) IMEEx(vm, DAT_142f16040));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::IMEEx> itr(static_cast<InstanceTraits::fl_gfx::IMEEx*>(itrMemory ? FUN_142216df0(itrMemory, vm, DAT_142f16040) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::IMEEx> cl(new (mh) Classes::fl_gfx::IMEEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_14240a8f0

// @f4 0x14240a9e0
namespace f4m_14240a9e0 {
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
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance GamePadAnalogEvent;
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
extern void (Instances::fl_gfx::GamePadAnalogEvent::*DAT_146593ae0)(Value& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_gfx::GamePadAnalogEvent, 3, Value, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_gfx::GamePadAnalogEvent* object = static_cast<Instances::fl_gfx::GamePadAnalogEvent*>(thisValue.GetObject());
    UnboxArgV1<Value, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593ae0)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_14240a9e0

// @f4 0x14240ac10
namespace f4m_14240ac10 {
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
extern int DAT_1465937d8;
extern void (*DAT_1465937d0)(char* destination, char* text, bool flag);

void FUN_14240ac10(void* unused, Source* source, Entry* entry, char* text, unsigned int count, Unknown* arg) {
    char* data = entry->data;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(arg);
    if (!source->locked)
        DAT_1465937d0(data + DAT_1465937d8, text, flag);
}
}   // namespace f4m_14240ac10

// @f4 0x14240ac70
namespace f4m_14240ac70 {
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

extern NumberSetterMethod DAT_146593af0;
double FUN_1421ae900(void* context);

struct ScaleformNumberResult
{
    ScaleformVMState* vm;
    ScaleformValue* result;
    double value;
};

// src: reasoned name (thunk: reads a number argument and passes it to a bound member, then returns it)
void CallNumberMethodThunk_14240ac70(void* context, ScaleformVMState* vm, ScaleformValue* self, ScaleformValue* result)
{
    ScaleformNumberSetter* object = (ScaleformNumberSetter*)self->data.first;
    ScaleformNumberResult out;
    out.vm = vm;
    out.result = result;
    out.value = FUN_1421ae900(context);
    (object->*DAT_146593af0)(&out.value);
    if (!out.vm->exceptionRaised)
        out.result->SetNumber(out.value);
}
}   // namespace f4m_14240ac70

// @f4 0x14240ace0
namespace f4m_14240ace0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_14240ace0
{
    virtual ~NativeBaseA_14240ace0();
};

struct NativeBaseB_14240ace0
{
    virtual ~NativeBaseB_14240ace0();
};

struct NativeTarget_14240ace0 : NativeBaseA_14240ace0, NativeBaseB_14240ace0
{
};

extern void (NativeTarget_14240ace0::*DAT_1465937e0)(bool& result);

struct CallState_14240ace0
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

struct CallArgs_14240ace0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_14240ace0* target;  // 0x10
};

struct ResultValue_14240ace0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_14240ace0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_14240ace0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_14240ace0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_14240ace0* state;
    ResultSlot_14240ace0* out;
    bool result;
};

void FUN_14240ace0(void* self, CallState_14240ace0* state, CallArgs_14240ace0* args, ResultSlot_14240ace0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_1465937e0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_14240ace0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_14240ace0(flag);
    }
}
}   // namespace f4m_14240ace0

// @f4 0x14240afe0
namespace f4m_14240afe0 {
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
extern int DAT_146593b08;
extern void (*DAT_146593b00)(int64_t base, void* target, double amount);

// Builds a request, optionally notifies a context, then dispatches through a global callback.
void FUN_14240afe0(void* first, Object* object, Source* source, void* target, uint32_t count, void* context)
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
        DAT_146593b00(DAT_146593b08 + base, request.target, request.amount);
    }
}
}   // namespace f4m_14240afe0
