// src/f4staging/f4blk_142210000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include <cstdint>

// @f4 0x142212100
namespace f4m_142212100 {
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

struct ThunkInfo_142212100 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142212100 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142212100 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142212100 DAT_14657ee70;

struct UnboxArg_142212100 {
    VM_142212100* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142212100(VM_142212100& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212100
void FUN_142212100(
    const void*,
    VM_142212100& vm,
    const ThunkInfo_142212100& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142212100 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ee70.adj;
        DAT_14657ee70.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142212100

// @f4 0x1422122e0
namespace f4m_1422122e0 {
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
extern int32_t DAT_14657f158;
extern void (*DAT_14657f150)(uint64_t target, void* context, uint32_t flag);

void FUN_1422122e0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f150(target + DAT_14657f158, context, flag);
}
}   // namespace f4m_1422122e0

// @f4 0x142212340
namespace f4m_142212340 {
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

struct ThunkInfo_142212340 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142212340 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142212340 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142212340 DAT_14657f470;

struct UnboxArg_142212340 {
    VM_142212340* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142212340(VM_142212340& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212340
void FUN_142212340(
    const void*,
    VM_142212340& vm,
    const ThunkInfo_142212340& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142212340 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f470.adj;
        DAT_14657f470.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142212340

// @f4 0x1422123d0
namespace f4m_1422123d0 {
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
extern const ClassInfo DAT_142ecdd80;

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
extern "C" InstanceTraits::Traits* FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern const void* const DAT_142ed23d0[];
extern const void* const DAT_142ed2350[];
extern const void* const DAT_142ed2430[];

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class TransformGestureEvent : public Traits
{
public:
    TransformGestureEvent(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed2350;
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
class TransformGestureEvent : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    TransformGestureEvent(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed23d0;
    }

    char TraitState[0xc8];
};
}
}

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits);

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace
{
class TransformGestureEventClass : public Class
{
public:
    __declspec(nothrow) explicit TransformGestureEventClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed2430;
        gesturePan = "gesturePan";
        gestureRotate = "gestureRotate";
        gestureSwipe = "gestureSwipe";
        gestureZoom = "gestureZoom";
    }

private:
    const char* gesturePan;
    const char* gestureRotate;
    const char* gestureSwipe;
    const char* gestureZoom;
};
}

namespace ClassTraits
{
namespace fl_events
{
// src: PC_PDB_2019 0x1422123d0
Pickable<Traits> TransformGestureEvent::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(TransformGestureEvent), 0)) TransformGestureEvent(vm, DAT_142ecdd80));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::TransformGestureEvent), 0))
            InstanceTraits::fl_events::TransformGestureEvent(vm, DAT_142ecdd80));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(TransformGestureEventClass), 0)) TransformGestureEventClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_1422123d0

// @f4 0x142212650
namespace f4m_142212650 {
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

extern void (Instances::fl_events::KeyboardEvent::*DAT_14657efb0)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x142212650
template <>
void ThunkFunc1<Instances::fl_events::KeyboardEvent, 3, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::KeyboardEvent* obj = static_cast<Instances::fl_events::KeyboardEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657efb0)(args.Result, args.a0);
}
}   // namespace f4m_142212650

// @f4 0x142212730
namespace f4m_142212730 {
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

struct ThunkInfo_142212730 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142212730 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142212730 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142212730 DAT_14657f720;

struct UnboxArg_142212730 {
    VM_142212730* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142212730(VM_142212730& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212730
void FUN_142212730(
    const void*,
    VM_142212730& vm,
    const ThunkInfo_142212730& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142212730 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f720.adj;
        DAT_14657f720.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142212730

// @f4 0x1422128e0
namespace f4m_1422128e0 {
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

struct ThunkInfo_1422128e0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422128e0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422128e0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422128e0 DAT_14657ee90;

struct UnboxArg_1422128e0 {
    VM_1422128e0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422128e0(VM_1422128e0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422128e0
void FUN_1422128e0(
    const void*,
    VM_1422128e0& vm,
    const ThunkInfo_1422128e0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422128e0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657ee90.adj;
        DAT_14657ee90.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422128e0

// @f4 0x142212a50
namespace f4m_142212a50 {
namespace Scaleform { namespace GFx { namespace AS3 {
class VM {
public:
    bool IsException() const { return HandleException; }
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
    uint64_t unka0;
    bool HandleException;   // a8
};
struct ThunkInfo;
class CheckResult { public: bool Result; };
class Value {
public:
    class CheckResult Convert2Int32(long& result) const;
    void* GetObject() const { return VObj; }
    uint32_t Flags;
    void* Bonus;
    void* VObj;    // 10
    void* VObj2;
};
namespace Instances { namespace fl_events { class MouseEvent; } }
template <class T> struct DefArgs1 { DefArgs1(T v) : d0(v) {} T d0; };
template <class T, class A0> class UnboxArgV1;
template <>
class UnboxArgV1<const Value, long> {
public:
    UnboxArgV1(VM& _vm, Value& _result, unsigned argc, const Value* argv, const DefArgs1<long>& da) : vm(_vm), result(_result), a0(da.d0) {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }
    VM& vm;          // 00
    Value& result;   // 08
    long a0;         // 10
};
template <class T, int N, class R, class A0>
class ThunkFunc1 {
public:
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};
}}}

using namespace Scaleform::GFx::AS3;
extern "C" void (*DAT_14657f170)(void* self, const Value& result, long a0);   // Method (member pointer code)
extern "C" int DAT_14657f178;                                                 // Method (this adjustment)

// src: PC_PDB_2019 0x142212a50
template <>
void ThunkFunc1<Instances::fl_events::MouseEvent, 12, const Value, long>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv) {
    void* self = obj.GetObject();
    UnboxArgV1<const Value, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        DAT_14657f170(static_cast<char*>(self) + DAT_14657f178, args.result, args.a0);
}
}   // namespace f4m_142212a50

// @f4 0x142212d10
namespace f4m_142212d10 {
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
extern int32_t DAT_14657efd8;
extern void (*DAT_14657efd0)(uint64_t target, void* context, uint32_t flag);

void FUN_142212d10(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657efd0(target + DAT_14657efd8, context, flag);
}
}   // namespace f4m_142212d10

// @f4 0x142212de0
namespace f4m_142212de0 {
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

struct ThunkInfo_142212de0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142212de0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142212de0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142212de0 DAT_14657f740;

struct UnboxArg_142212de0 {
    VM_142212de0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142212de0(VM_142212de0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142212de0
void FUN_142212de0(
    const void*,
    VM_142212de0& vm,
    const ThunkInfo_142212de0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142212de0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f740.adj;
        DAT_14657f740.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142212de0

// @f4 0x142212ee0
namespace f4m_142212ee0 {
// src: PC_PDB_2019 0x14220cc90 (twin 0x142212ee0)

struct Heap_142212ee0 {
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

struct VM_142212ee0 {
    uint64_t f0[6];
    Heap_142212ee0* MHeap;
};

struct Traits_142212ee0 {
    void* vftable;
    uint8_t data[200];
};

struct InstTraits_142212ee0 {
    void* vftable;
    uint8_t data[232];
};

struct Ctor_142212ee0 {
    void* vftable;
    uint64_t f0[9];
    void* name;
};

struct Pickable_142212ee0 {
    Traits_142212ee0* p;
    Pickable_142212ee0(Traits_142212ee0* q) : p(q) {}
    Pickable_142212ee0(const Pickable_142212ee0& o) : p(o.p) {}
};

extern "C" void* DAT_142ece890;
extern "C" void* DAT_142ed13a0;
extern "C" void* DAT_142ed1320;
extern "C" void* DAT_142ed1400;
extern "C" void* DAT_142dd13c0;
extern "C" void FUN_142166e80(Traits_142212ee0* t, VM_142212ee0* vm, void* ci);
extern "C" void FUN_142166ee0(InstTraits_142212ee0* t, VM_142212ee0* vm, void* ci);
extern "C" void FUN_1420cfe40(Traits_142212ee0* t, InstTraits_142212ee0* it);
extern "C" void FUN_14205f840(Ctor_142212ee0* c, Traits_142212ee0* t);

Pickable_142212ee0 FUN_142212ee0(VM_142212ee0& vm) {
    Heap_142212ee0* heap = vm.MHeap;
    Traits_142212ee0* mem = static_cast<Traits_142212ee0*>(heap->Alloc(0xd0, 0));
    Pickable_142212ee0 result(mem ? (FUN_142166e80(mem, &vm, &DAT_142ece890), mem->vftable = &DAT_142ed13a0, mem) : nullptr);
    InstTraits_142212ee0* mem2 = static_cast<InstTraits_142212ee0*>(heap->Alloc(0xf0, 0));
    FUN_1420cfe40(result.p, mem2 ? (FUN_142166ee0(mem2, &vm, &DAT_142ece890), mem2->vftable = &DAT_142ed1320, mem2) : nullptr);
    Ctor_142212ee0* mem3 = static_cast<Ctor_142212ee0*>(heap->Alloc(0x58, 0));
    if (mem3) {
        FUN_14205f840(mem3, result.p);
        mem3->vftable = &DAT_142ed1400;
        mem3->name = &DAT_142dd13c0;
    }
    return result;
}
}   // namespace f4m_142212ee0
