// src/f4staging/f4blk_142210000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>
#include <new>

// @f4 0x142211010
namespace f4m_142211010 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f418;
extern void (*DAT_14657f410)(uint64_t target, void* context, uint32_t flag);

void FUN_142211010(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f410(target + DAT_14657f418, context, flag);
}
}   // namespace f4m_142211010

// @f4 0x1422110e0
namespace f4m_1422110e0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x1422110e0)

struct Heap_1422110e0 {
    virtual void V0() = 0;
    virtual void V1() = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void V4() = 0;
    virtual void V5() = 0;
    virtual void V6() = 0;
    virtual void V7() = 0;
    virtual void V8() = 0;
    virtual void V9() = 0;
    virtual void* Alloc(uint64_t size, uint64_t align) = 0;
};

struct VM_1422110e0 {
    uint64_t f0[6];
    Heap_1422110e0* MHeap;
};

struct Traits_1422110e0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_1422110e0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_1422110e0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_1422110e0 {
    Traits_1422110e0* p;
    Pickable_1422110e0(Traits_1422110e0* q) : p(q) {}
    Pickable_1422110e0(const Pickable_1422110e0& o) : p(o.p) {}
};

extern "C" void* DAT_142ece380;
extern "C" void* DAT_142ed42d0;
extern "C" void* DAT_142ed0840;
extern "C" void* DAT_142ed4330;
extern "C" void* DAT_142ed43f8;
extern "C" void FUN_142166e80(Traits_1422110e0* t, VM_1422110e0* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_1422110e0* t, VM_1422110e0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_1422110e0* t, InstTraits_1422110e0* it);
extern "C" void FUN_14205f840(Ctor_1422110e0* c, Traits_1422110e0* t);

Pickable_1422110e0 FUN_1422110e0(VM_1422110e0& vm) {
    Heap_1422110e0* heap = vm.MHeap;
    Traits_1422110e0* mem = static_cast<Traits_1422110e0*>(heap->Alloc(0xd0, 0));
    Pickable_1422110e0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ece380), mem->vftable = &DAT_142ed42d0, mem) : nullptr);
    InstTraits_1422110e0* mem2 = static_cast<InstTraits_1422110e0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ece380), mem2->vftable = &DAT_142ed0840, mem2) : nullptr);
    Ctor_1422110e0* mem3 = static_cast<Ctor_1422110e0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed4330;
        mem3->name = &DAT_142ed43f8;
    }
    return result;
}
}   // namespace f4m_1422110e0

// @f4 0x142211240
namespace f4m_142211240 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f6c8;
extern void (*DAT_14657f6c0)(uint64_t target, void* context, uint32_t flag);

void FUN_142211240(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f6c0(target + DAT_14657f6c8, context, flag);
}
}   // namespace f4m_142211240

// @f4 0x142211310
namespace f4m_142211310 {
namespace Scaleform
{
template <class T>
class Pickable
{
public:
    explicit Pickable(T* value) : pV(value) {}
    T* operator->() const { return pV; }
    T& operator*() const { return *pV; }

private:
    T* pV;
};

struct AllocInfo
{
    unsigned int StatId;
};

class MemoryHeap
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    __declspec(nothrow) virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;
extern const ClassInfo DAT_142eccee0;

class VM
{
public:
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

private:
    char VMState[0x30];
    MemoryHeap* MHeap;
};

namespace InstanceTraits
{
class Traits;
}

namespace ClassTraits
{
class Traits
{
public:
    __declspec(nothrow) void SetInstanceTraits(Pickable<InstanceTraits::Traits> traits);

protected:
    const void* VirtualTable;
};
}

extern "C" void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" void FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed1c80[];
extern const void* const DAT_142ed1c00[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class MouseEvent : public Traits
{
public:
    MouseEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed1c00;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl
{
class Object : public Traits
{
protected:
    Object(VM& vm, const ClassInfo& info)
    {
        FUN_142166e80(this, vm, info);
    }
};
}

namespace fl_events
{
class MouseEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    MouseEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed1c80;
    }

    char TraitState[0xc8];
};
}
}

namespace Classes
{
namespace fl_events
{
class MouseEvent
{
    friend class ClassTraits::fl_events::MouseEvent;

private:
    __declspec(nothrow) explicit MouseEvent(ClassTraits::Traits& traits);

    char ClassState[0xd8];
};
}
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x142211310
Pickable<Traits> MouseEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(MouseEvent), 0)) MouseEvent(vm, DAT_142eccee0));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::MouseEvent), 0)) InstanceTraits::fl_events::MouseEvent(vm, DAT_142eccee0));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_events::MouseEvent), 0)) Classes::fl_events::MouseEvent(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142211310

// @f4 0x142211460
namespace f4m_142211460 {
struct MemoryHeap_142211460 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142211460*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142211460 {
    uint8_t unk00[0x30];
    MemoryHeap_142211460* heap;
};

struct ClassTraitsObj_142211460 {
    void* vtbl;
};

struct InstanceTraitsObj_142211460 {
    void* vtbl;
};

struct ClassObj_142211460 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
};

struct PickableClassTraits_142211460 {
    ClassTraitsObj_142211460* pV;
    PickableClassTraits_142211460(ClassTraitsObj_142211460* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ece4e8;
extern uint8_t DAT_142ed4840;
extern uint8_t DAT_142ed48a0;
extern uint8_t DAT_142c9c95c;
extern uint8_t DAT_142d8f0bc;
void FUN_142166e80(ClassTraitsObj_142211460* self, VM_142211460& vm, const void* ci);
InstanceTraitsObj_142211460* FUN_142166ee0(void* mem, VM_142211460& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_142211460* ct, InstanceTraitsObj_142211460* it);
void FUN_14205f840(ClassObj_142211460* self, ClassTraitsObj_142211460& ct);
}

// src: PC_PDB_2019 0x142211460
PickableClassTraits_142211460 MakeClassTraits_142211460(VM_142211460& vm) {
    MemoryHeap_142211460* heap = vm.heap;
    ClassTraitsObj_142211460* ct = (ClassTraitsObj_142211460*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ece4e8);
        ct->vtbl = &DAT_142ed4840;
    } else {
        ct = 0;
    }
    PickableClassTraits_142211460 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142211460* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ece4e8);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_142211460* cls = (ClassObj_142211460*)heap->Alloc(0x70, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142ed48a0;
        cls->f0 = (const char*)&DAT_142c9c95c;
        cls->f1 = "begin";
        cls->f2 = (const char*)&DAT_142d8f0bc;
        cls->f3 = "update";
    }
    return result;
}
}   // namespace f4m_142211460

// @f4 0x142211570
namespace f4m_142211570 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142211570 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142211570 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142211570 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142211570 DAT_14657ee30;

struct UnboxArg_142211570 {
    VM_142211570* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142211570(VM_142211570& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142211570
void FUN_142211570(
    const void*,
    VM_142211570& vm,
    const ThunkInfo_142211570& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142211570 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ee30.adj;
        DAT_14657ee30.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142211570

// @f4 0x142211670
namespace f4m_142211670 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f118;
extern void (*DAT_14657f110)(uint64_t target, void* context, uint32_t flag);

void FUN_142211670(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f110(target + DAT_14657f118, context, flag);
}
}   // namespace f4m_142211670

// @f4 0x1422116d0
namespace f4m_1422116d0 {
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
extern const ClassInfo DAT_142ece830;
extern const void* const DAT_142ed3920[];
extern const void* const DAT_142ed3980[];

namespace Scaleform { namespace GFx { namespace AS3 {
namespace ClassTraits { namespace fl_events {
class EventPhase
{
public:
    const void* const* vtable;
    char body[0xc8];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    EventPhase(VM& vm, const ClassInfo& ci)
    {
        FUN_142166e80(this, vm, ci);
        vtable = DAT_142ed3920;
    }
    static Pickable<EventPhase> MakeClassTraits(VM& vm);
};
}}

namespace InstanceTraits { namespace fl_events {
class EventPhase;
}}

namespace Classes { namespace fl_events {
class EventPhase
{
public:
    const void* const* vtable;
    char pad08[0x48];
    uint32_t AT_TARGET;
    uint32_t BUBBLING_PHASE;
    uint32_t CAPTURING_PHASE;
    char pad5c[0x4];

    static void* operator new(size_t size, MemoryHeap* heap) throw() { return heap->Alloc(size, 0); }
    static void operator delete(void*, MemoryHeap*) throw() {}
    EventPhase(ClassTraits::fl_events::EventPhase& traits)
    {
        FUN_14205f840(this, &traits);
        vtable = DAT_142ed3980;
        AT_TARGET = 2;
        BUBBLING_PHASE = 3;
        CAPTURING_PHASE = 1;
    }
};
}}

}}}

// src: PC_PDB_2019 0x1422116d0
Pickable<ClassTraits::fl_events::EventPhase> ClassTraits::fl_events::EventPhase::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.MHeap;
    Pickable<EventPhase> ctr(new (mh) EventPhase(vm, DAT_142ece830));
    void* itrMemory = mh->Alloc(0xf0, 0);
    Pickable<InstanceTraits::fl_events::EventPhase> itr(static_cast<InstanceTraits::fl_events::EventPhase*>(itrMemory ? FUN_142166ee0(itrMemory, vm, DAT_142ece830) : 0));
    FUN_1420cfe40(ctr.pV, itr.pV);
    Pickable<Classes::fl_events::EventPhase> cl(new (mh) Classes::fl_events::EventPhase(*ctr.pV));
    return ctr;
}
}   // namespace f4m_1422116d0

// @f4 0x1422117d0
namespace f4m_1422117d0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f438;
extern void (*DAT_14657f430)(uint64_t target, void* context, uint32_t flag);

void FUN_1422117d0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f430(target + DAT_14657f438, context, flag);
}
}   // namespace f4m_1422117d0

// @f4 0x142211910
namespace f4m_142211910 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f6e8;
extern void (*DAT_14657f6e0)(uint64_t target, void* context, uint32_t flag);

void FUN_142211910(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f6e0(target + DAT_14657f6e8, context, flag);
}
}   // namespace f4m_142211910

// @f4 0x1422119e0
namespace f4m_1422119e0 {
namespace Scaleform { namespace GFx {

namespace NumberUtil {
    double FUN_1421ae900();
    inline double POSITIVE_INFINITY() { return FUN_1421ae900(); }
}

namespace AS3 {

// The outcome of a conversion; returned through a hidden pointer.
class CheckResult {
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Object {};

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    CheckResult Convert2Number(double& result) const;

    unsigned long Flags;
    void* Bonus;
    union VU {
        Object* VObj;
        void* VPtr;
    } value;
    uint8_t unk18[8];
};

struct ThunkInfo;

class VM {
public:
    virtual ~VM();

    bool IsException() const { return HandleException; }

    bool Initialized;                  // 0x08
    bool InDestructor;                 // 0x09
    bool LoadingAbcFile;               // 0x0a
    uint8_t unk0b[0xa8 - 0x0b];
    bool HandleException;              // 0xa8
};

namespace Instances { namespace fl_events {
class __multiple_inheritance GeolocationEvent;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (GeolocationEvent method 5).
extern void (Instances::fl_events::GeolocationEvent::* const DAT_14657ee50)(const Value& result, double a0);

namespace Scaleform { namespace GFx { namespace AS3 {

// A thunked call with no result value: only the VM and the result slot.
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& _vm, Value& result) : vm(_vm), Result(result) {}

    VM& vm;
    Value& Result;
};

// One unboxed argument, defaulted when the caller passed none.
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, A0 def0) : UnboxArgV0<R>(vm, result), a0(def0)
    {
        if (argc > 0)
            argv[0].Convert2Number(a0);
    }

    A0 a0;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0>
void ThunkFunc1<T, N, R, A0>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    T* _this = (T*)obj.GetObject();
    UnboxArgV1<R, A0> args(vm, result, argc, argv, NumberUtil::POSITIVE_INFINITY());
    if (!vm.IsException())
        (_this->*DAT_14657ee50)(args.Result, args.a0);
}

// src: PC_PDB_2019 0x1422119e0
template struct ThunkFunc1<Instances::fl_events::GeolocationEvent, 5, const Value, double>;

} } }
}   // namespace f4m_1422119e0

// @f4 0x142211bc0
namespace f4m_142211bc0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f138;
extern void (*DAT_14657f130)(uint64_t target, void* context, uint32_t flag);

void FUN_142211bc0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f130(target + DAT_14657f138, context, flag);
}
}   // namespace f4m_142211bc0

// @f4 0x142211c20
namespace f4m_142211c20 {
namespace Scaleform {
namespace GFx {
namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};
class Value {
public:
    CheckResult Convert2Number(double& result) const;
};
}
}
}

struct ThunkInfo_142211c20 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142211c20 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142211c20 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142211c20 DAT_14657f450;

struct UnboxArg_142211c20 {
    VM_142211c20* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142211c20(VM_142211c20& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142211c20
void FUN_142211c20(
    const void*,
    VM_142211c20& vm,
    const ThunkInfo_142211c20& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142211c20 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f450.adj;
        DAT_14657f450.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142211c20

// @f4 0x142211d20
namespace f4m_142211d20 {
struct MemoryHeap_142211d20 {
    void (**vtbl)(void);
    __forceinline void* Alloc(size_t sz, const void* info) {
        return ((void* (*)(MemoryHeap_142211d20*, size_t, const void*))vtbl[10])(this, sz, info);
    }
};

struct VM_142211d20 {
    uint8_t unk00[0x30];
    MemoryHeap_142211d20* heap;
};

struct ClassTraitsObj_142211d20 {
    void* vtbl;
};

struct InstanceTraitsObj_142211d20 {
    void* vtbl;
};

struct ClassObj_142211d20 {
    void* vtbl;
    uint8_t unk8[0x48];
    const char* f0;
    const char* f1;
    const char* f2;
    const char* f3;
    const char* f4;
};

struct PickableClassTraits_142211d20 {
    ClassTraitsObj_142211d20* pV;
    PickableClassTraits_142211d20(ClassTraitsObj_142211d20* p) : pV(p) {}
};

extern "C" {
extern uint8_t DAT_142ecec98;
extern uint8_t DAT_142ed4e90;
extern uint8_t DAT_142ed4ef0;
void FUN_142166e80(ClassTraitsObj_142211d20* self, VM_142211d20& vm, const void* ci);
InstanceTraitsObj_142211d20* FUN_142166ee0(void* mem, VM_142211d20& vm, const void* ci);
void FUN_1420cfe40(ClassTraitsObj_142211d20* ct, InstanceTraitsObj_142211d20* it);
void FUN_14205f840(ClassObj_142211d20* self, ClassTraitsObj_142211d20& ct);
}

// src: PC_PDB_2019 0x142211d20
PickableClassTraits_142211d20 MakeClassTraits_142211d20(VM_142211d20& vm) {
    MemoryHeap_142211d20* heap = vm.heap;
    ClassTraitsObj_142211d20* ct = (ClassTraitsObj_142211d20*)heap->Alloc(0xd0, 0);
    if (ct) {
        FUN_142166e80(ct, vm, &DAT_142ecec98);
        ct->vtbl = &DAT_142ed4e90;
    } else {
        ct = 0;
    }
    PickableClassTraits_142211d20 result(ct);
    void* itMem = heap->Alloc(0xf0, 0);
    InstanceTraitsObj_142211d20* it = 0;
    if (itMem) {
        it = FUN_142166ee0(itMem, vm, &DAT_142ecec98);
    }
    FUN_1420cfe40(result.pV, it);
    ClassObj_142211d20* cls = (ClassObj_142211d20*)heap->Alloc(0x78, 0);
    if (cls) {
        FUN_14205f840(cls, *result.pV);
        cls->vtbl = &DAT_142ed4ef0;
        cls->f0 = "default";
        cls->f1 = "rotatedLeft";
        cls->f2 = "rotatedRight";
        cls->f3 = "unknown";
        cls->f4 = "upsideDown";
    }
    return result;
}
}   // namespace f4m_142211d20

// @f4 0x142211e40
namespace f4m_142211e40 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657ef98;
extern void (*DAT_14657ef90)(uint64_t target, void* context, uint32_t flag);

void FUN_142211e40(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657ef90(target + DAT_14657ef98, context, flag);
}
}   // namespace f4m_142211e40

// @f4 0x142211fc0
namespace f4m_142211fc0 {
struct Condition
{
    uint8_t unknown000[0xa8];
    uint8_t unknown0a8;
};

struct Holder
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern bool FUN_142086f10(void* buffer);
extern int32_t DAT_14657f708;
extern void (*DAT_14657f700)(uint64_t target, void* context, uint32_t flag);

void FUN_142211fc0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f700(target + DAT_14657f708, context, flag);
}
}   // namespace f4m_142211fc0
