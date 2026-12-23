// src/f4staging/f4blk_142200000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>

// @f4 0x14220c250
namespace f4m_14220c250 {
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

struct ThunkInfo_14220c250 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220c250 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220c250 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220c250 DAT_14657f600;

struct UnboxArg_14220c250 {
    VM_14220c250* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220c250(VM_14220c250& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220c250
void FUN_14220c250(
    const void*,
    VM_14220c250& vm,
    const ThunkInfo_14220c250& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220c250 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f600.adj;
        DAT_14657f600.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220c250

// @f4 0x14220c3c0
namespace f4m_14220c3c0 {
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
extern int32_t DAT_14657f1f8;
extern void (*DAT_14657f1f0)(uint64_t target, void* context, uint32_t flag);

void FUN_14220c3c0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f1f0(target + DAT_14657f1f8, context, flag);
}
}   // namespace f4m_14220c3c0

// @f4 0x14220c9b0
namespace f4m_14220c9b0 {
// Scaleform GFx AS3 method thunk: converts the first argument to an unsigned integer and, unless that
// raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
};

class Value
{
public:
    void* GetObject() const { return value; }
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

class GASRefCountBase
{
public:
    void* vtable;
    unsigned RefCount;
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

inline void Coerce(const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(const Value& v, unsigned long& result) { v.Convert2UInt32(result); }

// Converted arguments of a one-argument native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
            Coerce(argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_events { 
class KeyboardEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::KeyboardEvent::*DAT_14657f050)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x14220c9b0
template <>
void ThunkFunc1<Instances::fl_events::KeyboardEvent, 13, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::KeyboardEvent* obj = static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657f050)(args.Result, args.a0);
}
}   // namespace f4m_14220c9b0

// @f4 0x14220ca90
namespace f4m_14220ca90 {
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

struct ThunkInfo_14220ca90 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220ca90 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220ca90 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220ca90 DAT_14657f7c0;

struct UnboxArg_14220ca90 {
    VM_14220ca90* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220ca90(VM_14220ca90& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220ca90
void FUN_14220ca90(
    const void*,
    VM_14220ca90& vm,
    const ThunkInfo_14220ca90& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220ca90 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f7c0.adj;
        DAT_14657f7c0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220ca90

// @f4 0x14220cb20
namespace f4m_14220cb20 {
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

struct ThunkInfo_14220cb20 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_14220cb20 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_14220cb20 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_14220cb20 DAT_14657ebe0;

struct UnboxArg_14220cb20 {
    VM_14220cb20* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_14220cb20(VM_14220cb20& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x14220cb20
void FUN_14220cb20(
    const void*,
    VM_14220cb20& vm,
    const ThunkInfo_14220cb20& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_14220cb20 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ebe0.adj;
        DAT_14657ebe0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_14220cb20

// @f4 0x14220cbb0
namespace f4m_14220cbb0 {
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
    // Slots preceding the allocation overload used by Traits.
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
extern const ClassInfo DAT_142ecee08;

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
extern const void* const DAT_142ed08c0[];
extern const void* const DAT_142ed0840[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class Event : public Traits
{
public:
    Event(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed0840;
    }

private:
    char TraitState[0xe8];
};
}
}

namespace ClassTraits
{
namespace fl_events
{
class Event;
}
}

namespace Classes
{
namespace fl_events
{
class Event
{
    friend class ClassTraits::fl_events::Event;

private:
    __declspec(nothrow) explicit Event(ClassTraits::Traits& traits);

    uint64_t ClassState[0x30];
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
class Event : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    Event(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed08c0;
    }

    char TraitState[0xc8];
};

// src: PC_PDB_2019 0x14220cbb0
Pickable<Traits> Event::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(Event), 0)) Event(vm, DAT_142ecee08));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::Event), 0)) InstanceTraits::fl_events::Event(vm, DAT_142ecee08));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(Classes::fl_events::Event), 0)) Classes::fl_events::Event(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_14220cbb0

// @f4 0x14220cc90
namespace f4m_14220cc90 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x14220cc90)

struct Heap_14220cc90 {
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

struct VM_14220cc90 {
    uint64_t f0[6];
    Heap_14220cc90* MHeap;
};

struct Traits_14220cc90 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_14220cc90 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_14220cc90 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_14220cc90 {
    Traits_14220cc90* p;
    Pickable_14220cc90(Traits_14220cc90* q) : p(q) {}
    Pickable_14220cc90(const Pickable_14220cc90& o) : p(o.p) {}
};

extern "C" void* DAT_142ecf200;
extern "C" void* DAT_142ed2640;
extern "C" void* DAT_142ed25c0;
extern "C" void* DAT_142ed26a0;
extern "C" void* DAT_142ed4758;
extern "C" void FUN_142166e80(Traits_14220cc90* t, VM_14220cc90* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_14220cc90* t, VM_14220cc90* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_14220cc90* t, InstTraits_14220cc90* it);
extern "C" void FUN_14205f840(Ctor_14220cc90* c, Traits_14220cc90* t);

Pickable_14220cc90 FUN_14220cc90(VM_14220cc90& vm) {
    Heap_14220cc90* heap = vm.MHeap;
    Traits_14220cc90* mem = static_cast<Traits_14220cc90*>(heap->Alloc(0xd0, 0));
    Pickable_14220cc90 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ecf200), mem->vftable = &DAT_142ed2640, mem) : nullptr);
    InstTraits_14220cc90* mem2 = static_cast<InstTraits_14220cc90*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ecf200), mem2->vftable = &DAT_142ed25c0, mem2) : nullptr);
    Ctor_14220cc90* mem3 = static_cast<Ctor_14220cc90*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed26a0;
        mem3->name = &DAT_142ed4758;
    }
    return result;
}
}   // namespace f4m_14220cc90
