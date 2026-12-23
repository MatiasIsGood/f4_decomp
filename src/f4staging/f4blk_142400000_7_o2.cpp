// src/f4staging/f4blk_142400000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142407020
namespace f4m_142407020 {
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

extern LookupFn DAT_1465936a0;
extern int32_t DAT_1465936a8;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_142407020(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_1465936a0(holder->unk10 + DAT_1465936a8, &l.obj);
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
}   // namespace f4m_142407020

// @f4 0x1424071c0
namespace f4m_1424071c0 {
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

extern LookupFn DAT_146593880;
extern int32_t DAT_146593888;

void FUN_142081560(void* target, RefObject* obj);
void FUN_1420c6790(RefObject* obj);

static inline void ReleaseRef(RefObject* obj)
{
    if (obj && !((uintptr_t)obj & 1) && (obj->refCount & 0x3FFFFF)) {
        obj->refCount--;
        FUN_1420c6790(obj);
    }
}

void FUN_1424071c0(void* unused, Context* ctx, Holder* holder, void* target)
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
    DAT_146593880(holder->unk10 + DAT_146593888, &l.obj);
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
}   // namespace f4m_1424071c0

// @f4 0x142407270
namespace f4m_142407270 {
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

extern "C" void FUN_1422180b0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142218120(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f16328;
extern const void* const DAT_142f18370[];
extern const void* const DAT_142f182f0[];
extern const void* const DAT_142f183d0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_1422180b0(this, vm, ci);
        vtable = DAT_142f18370;
    }
    static Pickable<TextEventEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142218120(this, vm, ci);
        vtable = DAT_142f182f0;
    }
};
}}

namespace Classes { namespace fl_gfx {
class TextEventEx
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* LINK_MOUSE_OVER;
    const char* LINK_MOUSE_OUT;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextEventEx(ClassTraits::fl_gfx::TextEventEx& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f183d0;
        LINK_MOUSE_OVER = "linkMouseOver";
        LINK_MOUSE_OUT = "linkMouseOut";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f16328 (TypeInfo "TextEventEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::TextEventEx> ClassTraits::fl_gfx::TextEventEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextEventEx> ctr(new (mh) TextEventEx(vm, DAT_142f16328));
    Pickable<InstanceTraits::fl_gfx::TextEventEx> itr(new (mh) InstanceTraits::fl_gfx::TextEventEx(vm, DAT_142f16328));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::TextEventEx> cl(new (mh) Classes::fl_gfx::TextEventEx(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142407270

// @f4 0x1424077a0
namespace f4m_1424077a0 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_1424077a0
{
    virtual ~NativeBaseA_1424077a0();
};

struct NativeBaseB_1424077a0
{
    virtual ~NativeBaseB_1424077a0();
};

struct NativeTarget_1424077a0 : NativeBaseA_1424077a0, NativeBaseB_1424077a0
{
};

extern void (NativeTarget_1424077a0::*DAT_146593890)(bool& result);

struct CallState_1424077a0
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

struct CallArgs_1424077a0
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_1424077a0* target;  // 0x10
};

struct ResultValue_1424077a0
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_1424077a0(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_1424077a0
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_1424077a0 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_1424077a0* state;
    ResultSlot_1424077a0* out;
    bool result;
};

void FUN_1424077a0(void* self, CallState_1424077a0* state, CallArgs_1424077a0* args, ResultSlot_1424077a0* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593890)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_1424077a0* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_1424077a0(flag);
    }
}
}   // namespace f4m_1424077a0

// @f4 0x142407910
namespace f4m_142407910 {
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

extern "C" int32_t DAT_146593948;
extern "C" DispatchFn DAT_146593940;

extern "C" __declspec(noalias) void FUN_14240dc60(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        FUN_1421aca00(resultNode);
}

void FUN_142407910(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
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
      FUN_14240dc60(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_146593948;
          auto t1 = args.arg1;
          DAT_146593940(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);
}
}   // namespace f4m_142407910

// @f4 0x142407c60
namespace f4m_142407c60 {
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
extern "C" void FUN_14240ec50(void* cls, void* classTraits);
extern const ClassInfo DAT_142f14920;
extern const void* const DAT_142f17cf0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class GamePad
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    GamePad(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f17cf0;
    }
    static Pickable<GamePad> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class GamePad;
}}

namespace Classes { namespace fl_gfx {
class GamePad;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14920 (TypeInfo "GamePad", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::GamePad> ClassTraits::fl_gfx::GamePad::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<GamePad> ctr(new (mh) GamePad(vm, DAT_142f14920));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::GamePad> itr(static_cast<InstanceTraits::fl_gfx::GamePad*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f14920) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0x3f0, 0);
    if (cl)
        FUN_14240ec50(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142407c60

// @f4 0x142407d40
namespace f4m_142407d40 {
// Garbage-collected script object; its reference count and flag bits share the dword at +0x20.
class GCObject
{
public:
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    uint32_t refCount;

    void FUN_1420c6790();

    void AddRef()
    {
        ++refCount;
        refCount &= 0x8fbfffff;
    }

    void Release()
    {
        uint32_t count = refCount;
        if ((count & 0x3fffff) == 0)
            return;
        refCount = count - 1;
        FUN_1420c6790();
    }
};

// Counted pointer whose low bit marks a weak reference.
struct ObjectPtr
{
    GCObject* object;

    void Release()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1))
            object->Release();
    }
};

struct CheckResult
{
    bool result;

    CheckResult(bool value) : result(value) {}
};

class InstanceBase
{
public:
    virtual ~InstanceBase();
};

class InstanceTraits
{
public:
    virtual ~InstanceTraits();
};

class Instance : public InstanceBase, public InstanceTraits
{
};

struct Value
{
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    Instance* object;
    void* unk18;

    CheckResult FUN_142088350(uint32_t& out) const;
    void FUN_142081560(GCObject* value);
};

class VM
{
public:
    bool IsException() const { return *(reinterpret_cast<const uint8_t*>(this) + 0xa8) != 0; }
};

struct ThunkInfo;

extern void (Instance::*DAT_146593740)(ObjectPtr& result, uint32_t argument);

struct UnboxArgs
{
    VM& vm;
    Value& result;
    ObjectPtr r;
    uint32_t a0;

    UnboxArgs(VM& v, Value& res, unsigned argc, const Value* argv) : vm(v), result(res)
    {
        r.object = 0;
        a0 = 0;
        if (argc > 0)
            argv[0].FUN_142088350(a0);
    }

    void Finish()
    {
        if (!vm.IsException())
        {
            Value& target = result;
            ObjectPtr value = r;
            if (value.object)
                value.object->AddRef();
            target.FUN_142081560(value.object);
            value.Release();
        }
        r.Release();
    }
};

// Script method thunk: unboxes one unsigned argument, calls the bound method and boxes the object it returns.
void FUN_142407d40(const ThunkInfo& info, VM& vm, const Value& self, Value& result, unsigned argc, const Value* argv)
{
    Instance* object = self.object;
    UnboxArgs args(vm, result, argc, argv);
    if (!vm.IsException())
        (object->*DAT_146593740)(args.r, args.a0);
    args.Finish();
}
}   // namespace f4m_142407d40

// @f4 0x142407e40
namespace f4m_142407e40 {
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

extern "C" int32_t DAT_146593958;
extern "C" DispatchFn DAT_146593950;

extern "C" __declspec(noalias) void FUN_14240dc60(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        FUN_1421aca00(resultNode);
}

void FUN_142407e40(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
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
      FUN_14240dc60(&args, vmCopy, arg, argc, (void*)argv, &defArgs);

      if (vmCopy->flag == 0) {
          int64_t offset = DAT_146593958;
          auto t1 = args.arg1;
          DAT_146593950(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);
}
}   // namespace f4m_142407e40

// @f4 0x142407f20
namespace f4m_142407f20 {
extern int DAT_146593758;
extern void (*DAT_146593750)(long long, unsigned int*);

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
void FUN_142407f20(void* unused, Context* context, Source* source, Record* record)
{
    Lookup lookup;
    lookup.context = context;
    lookup.record = record;
    lookup.code = 0;
    DAT_146593750(static_cast<long long>(DAT_146593758) + source->offset, &lookup.code);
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
}   // namespace f4m_142407f20
