// src/f4staging/f4blk_142400000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142408180
namespace f4m_142408180 {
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
extern "C" void FUN_14240fcc0(void* cls, void* classTraits);
extern const ClassInfo DAT_142f14cc8;
extern const void* const DAT_142f17710[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class TextFieldEx
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    TextFieldEx(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f17710;
    }
    static Pickable<TextFieldEx> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class TextFieldEx;
}}

namespace Classes { namespace fl_gfx {
class TextFieldEx;
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14cc8 (TypeInfo "TextFieldEx", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::TextFieldEx> ClassTraits::fl_gfx::TextFieldEx::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<TextFieldEx> ctr(new (mh) TextFieldEx(vm, DAT_142f14cc8));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::TextFieldEx> itr(static_cast<InstanceTraits::fl_gfx::TextFieldEx*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f14cc8) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    void* cl = mh->Alloc(0xa8, 0);
    if (cl)
        FUN_14240fcc0(cl, ctr.pV);
    return ctr;
}
}   // namespace f4m_142408180

// @f4 0x142408260
namespace f4m_142408260 {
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

extern "C" int32_t DAT_146593978;
extern "C" DispatchFn DAT_146593970;

extern "C" __declspec(noalias) void FUN_14240dc60(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        FUN_1421aca00(resultNode);
}

void FUN_142408260(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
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
          int64_t offset = DAT_146593978;
          auto t1 = args.arg1;
          DAT_146593970(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);
}
}   // namespace f4m_142408260

// @f4 0x142408620
namespace f4m_142408620 {
// Bound native method: the target object derives from two bases, so the stored member pointer carries a this adjustment.
struct NativeBaseA_142408620
{
    virtual ~NativeBaseA_142408620();
};

struct NativeBaseB_142408620
{
    virtual ~NativeBaseB_142408620();
};

struct NativeTarget_142408620 : NativeBaseA_142408620, NativeBaseB_142408620
{
};

extern void (NativeTarget_142408620::*DAT_146593aa0)(bool& result);

struct CallState_142408620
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

struct CallArgs_142408620
{
    uint64_t unknown00;
    uint64_t unknown08;
    NativeTarget_142408620* target;  // 0x10
};

struct ResultValue_142408620
{
    bool flag;
    uint64_t extra;

    explicit ResultValue_142408620(bool newFlag) : flag(newFlag) {}
};

struct ResultSlot_142408620
{
    uint32_t flags;  // bit 0: holds a value; bits 1-4: value kind
    uint32_t unknown04;
    uint64_t unknown08;
    ResultValue_142408620 value;  // 0x10
};

// The call keeps its inputs and the returned flag together; the method writes the flag through a reference.
struct CallContext
{
    CallState_142408620* state;
    ResultSlot_142408620* out;
    bool result;
};

void FUN_142408620(void* self, CallState_142408620* state, CallArgs_142408620* args, ResultSlot_142408620* out)
{
    CallContext context = { state, out, false };
    (args->target->*DAT_146593aa0)(context.result);
    if (!context.state->failed)
    {
        ResultSlot_142408620* slot = context.out;
        bool flag = context.result;
        slot->flags = (slot->flags & ~0x1Eu) | 1;
        slot->value = ResultValue_142408620(flag);
    }
}
}   // namespace f4m_142408620

// @f4 0x142408690
namespace f4m_142408690 {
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

extern "C" int32_t DAT_146593998;
extern "C" DispatchFn DAT_146593990;

extern "C" __declspec(noalias) void FUN_14240dc60(Args* args, VmContext* vm, void* arg, uint32_t argc, void* argv, DefArgs* defArgs);

static inline void Help_1(Args& args)
{
    CountedNode* resultNode = args.result;
    if (--resultNode->refCount == 0)
        FUN_1421aca00(resultNode);
}

void FUN_142408690(void* formal, VmContext* vm, ObjContext* obj, void* result, uint32_t argc, const void* argv)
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
          int64_t offset = DAT_146593998;
          auto t1 = args.arg1;
          DAT_146593990(base + offset, args.arg0, t1, &args.result);
      }

      Help_1(args);
    }

    if (--str.pNode->refCount == 0)
        FUN_1421aca00(str.pNode);
}
}   // namespace f4m_142408690

// @f4 0x142408ab0
namespace f4m_142408ab0 {
struct CheckResult_142408ab0 { bool ok; };
struct RefCount_142408ab0 { uint8_t pad00[0x20]; uint32_t refCount; };
struct Value_142408ab0 { uint32_t flags; uint32_t pad04; void* bonus; uint64_t val0; uint64_t val1; };
struct VM_142408ab0 { uint8_t pad00[0xa8]; bool exception; };
struct BaseA_142408ab0 { void* a; };
struct BaseB_142408ab0 { void* b; };
struct Obj_142408ab0 : BaseA_142408ab0, BaseB_142408ab0 {};

extern "C" CheckResult_142408ab0* FUN_142088350(const Value_142408ab0* self, CheckResult_142408ab0* outRet, uint32_t* outVal);
extern "C" void FUN_142081560(Value_142408ab0* dst, RefCount_142408ab0* obj);
extern "C" void FUN_1420c6790(RefCount_142408ab0* obj);

struct SPtr_142408ab0 {
    RefCount_142408ab0* pObject;
    SPtr_142408ab0() : pObject(nullptr) {}
    void Release() {
        RefCount_142408ab0* p = pObject;
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

typedef void (Obj_142408ab0::*Method_142408ab0)(SPtr_142408ab0&, uint32_t);
extern "C" Method_142408ab0 DAT_1465937b0;

struct CallState_142408ab0 {
    VM_142408ab0& vm;
    Value_142408ab0& result;
    SPtr_142408ab0 resVal;
    uint32_t a1;
    CallState_142408ab0(VM_142408ab0& v, Value_142408ab0& r) : vm(v), result(r), resVal(), a1(0) {}
};

// Dispatches a 1-argument Scaleform AS3 method returning a smart pointer.
// src: PC_PDB_2019 0x142408ab0
void Func_142408ab0(
    const void* ti,
    VM_142408ab0& vm,
    const Value_142408ab0& selfVal,
    Value_142408ab0& result,
    uint32_t argc,
    const Value_142408ab0* argv)
{
    (void)ti;
    Obj_142408ab0* obj = reinterpret_cast<Obj_142408ab0*>(selfVal.val0);
    CallState_142408ab0 st(vm, result);
    if (argc > 0) {
        CheckResult_142408ab0 cr; FUN_142088350(&argv[0], &cr, &st.a1);
    }
    if (!vm.exception) {
        (obj->*DAT_1465937b0)(st.resVal, st.a1);
    }
    if (!st.vm.exception) {
        Value_142408ab0* r = &st.result;
        RefCount_142408ab0* p = st.resVal.pObject;
        if (p) {
            p->refCount++;
            p->refCount &= 0x8fbfffffu;
        }
        FUN_142081560(r, p);
        if (p && !(reinterpret_cast<uintptr_t>(p) & 1u)) {
            uint32_t rc = p->refCount;
            if (rc & 0x3fffffu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
    st.resVal.Release();
}
}   // namespace f4m_142408ab0

// @f4 0x142408bb0
namespace f4m_142408bb0 {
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

extern "C" void FUN_142216aa0(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_142216d00(void* traits, VM& vm, const ClassInfo& ci) throw();
extern "C" void FUN_1420cfe40(void* classTraits, void* instanceTraits);
extern "C" void FUN_14205f840(void* cls, void* classTraits) throw();
extern const ClassInfo DAT_142f14c68;
extern const void* const DAT_142f17380[];
extern const void* const DAT_142f17300[];
extern const void* const DAT_142f173e0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(VM& vm, const ClassInfo& ci)
    {
        FUN_142216aa0(this, vm, ci);
        vtable = DAT_142f17380;
    }
    static Pickable<MouseCursorEvent> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char body[0xe8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(VM& vm, const ClassInfo& ci)
    {
        FUN_142216d00(this, vm, ci);
        vtable = DAT_142f17300;
    }
};
}}

namespace Classes { namespace fl_gfx {
class MouseCursorEvent
{
public:
    const void* const* vtable;
    char pad08[0x48];
    const char* MOUSE_CURSOR_CHANGE;

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    MouseCursorEvent(ClassTraits::fl_gfx::MouseCursorEvent& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f173e0;
        MOUSE_CURSOR_CHANGE = "mouseCursorChange";
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f14c68 (TypeInfo "MouseCursorEvent", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::MouseCursorEvent> ClassTraits::fl_gfx::MouseCursorEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<MouseCursorEvent> ctr(new (mh) MouseCursorEvent(vm, DAT_142f14c68));
    Pickable<InstanceTraits::fl_gfx::MouseCursorEvent> itr(new (mh) InstanceTraits::fl_gfx::MouseCursorEvent(vm, DAT_142f14c68));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::MouseCursorEvent> cl(new (mh) Classes::fl_gfx::MouseCursorEvent(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142408bb0

// @f4 0x142408e50
namespace f4m_142408e50 {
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
extern const ClassInfo DAT_142f153b0;
extern const void* const DAT_142f16f90[];
extern const void* const DAT_142f16ff0[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_gfx {
class FocusManager
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusManager(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142f16f90;
    }
    static Pickable<FocusManager> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_gfx {
class FocusManager;
}}

namespace Classes { namespace fl_gfx {
class FocusManager
{
public:
    const void* const* vtable;
    char body[0x48];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    FocusManager(ClassTraits::fl_gfx::FocusManager& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142f16ff0;
    }
};
}}

}}}

// src: Scaleform AS3 ClassInfo at 0x142f153b0 (TypeInfo "FocusManager", package "scaleform.gfx"; its factory slot is this function)
Pickable<ClassTraits::fl_gfx::FocusManager> ClassTraits::fl_gfx::FocusManager::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<FocusManager> ctr(new (mh) FocusManager(vm, DAT_142f153b0));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_gfx::FocusManager> itr(static_cast<InstanceTraits::fl_gfx::FocusManager*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142f153b0) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_gfx::FocusManager> cl(new (mh) Classes::fl_gfx::FocusManager(*ctr.pV));
    return ctr;
}
}   // namespace f4m_142408e50
