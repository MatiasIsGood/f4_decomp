// src/f4staging/f4blk_142210000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>

// @f4 0x142213140
namespace f4m_142213140 {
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

struct ThunkInfo_142213140 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142213140 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142213140 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142213140 DAT_14657eeb0;

struct UnboxArg_142213140 {
    VM_142213140* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142213140(VM_142213140& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213140
void FUN_142213140(
    const void*,
    VM_142213140& vm,
    const ThunkInfo_142213140& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142213140 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657eeb0.adj;
        DAT_14657eeb0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142213140

// @f4 0x1422132b0
namespace f4m_1422132b0 {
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

struct ThunkInfo_1422132b0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422132b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422132b0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422132b0 DAT_14657f190;

struct UnboxArg_1422132b0 {
    VM_1422132b0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422132b0(VM_1422132b0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422132b0
void FUN_1422132b0(
    const void*,
    VM_1422132b0& vm,
    const ThunkInfo_1422132b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422132b0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f190.adj;
        DAT_14657f190.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422132b0

// @f4 0x142213340
namespace f4m_142213340 {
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
extern int32_t DAT_14657f4b8;
extern void (*DAT_14657f4b0)(uint64_t target, void* context, uint32_t flag);

void FUN_142213340(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657f4b0(target + DAT_14657f4b8, context, flag);
}
}   // namespace f4m_142213340

// @f4 0x1422134f0
namespace f4m_1422134f0 {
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
extern int32_t DAT_14657eff8;
extern void (*DAT_14657eff0)(uint64_t target, void* context, uint32_t flag);

void FUN_1422134f0(void* object, Condition* condition, Holder* holder, void* context, uint32_t count, void* buffer)
{
    uint64_t target = holder->unknown010;
    bool flag = false;
    if (count > 0)
        flag = FUN_142086f10(buffer);
    if (condition->unknown0a8 == 0)
        DAT_14657eff0(target + DAT_14657eff8, context, flag);
}
}   // namespace f4m_1422134f0

// @f4 0x1422135c0
namespace f4m_1422135c0 {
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

struct ThunkInfo_1422135c0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422135c0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422135c0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422135c0 DAT_14657f760;

struct UnboxArg_1422135c0 {
    VM_1422135c0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422135c0(VM_1422135c0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422135c0
void FUN_1422135c0(
    const void*,
    VM_1422135c0& vm,
    const ThunkInfo_1422135c0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422135c0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f760.adj;
        DAT_14657f760.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422135c0

// @f4 0x142213650
namespace f4m_142213650 {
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

struct ThunkInfo_142213650 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142213650 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142213650 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142213650 DAT_14657eb80;

struct UnboxArg_142213650 {
    VM_142213650* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142213650(VM_142213650& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213650
void FUN_142213650(
    const void*,
    VM_142213650& vm,
    const ThunkInfo_142213650& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142213650 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657eb80.adj;
        DAT_14657eb80.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142213650

// @f4 0x142213860
namespace f4m_142213860 {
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
class FocusEvent : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_events::FocusEvent::*DAT_14657ed90)(Value& result, unsigned long a0);

// src: PC_PDB_2019 0x142213860
template <>
void ThunkFunc1<Instances::fl_events::FocusEvent, 3, const Value, unsigned long>::Func(const ThunkInfo& ti, VM& vm,
    const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_events::FocusEvent* obj = static_cast<Instances::fl_events::FocusEvent*>(_this.GetObject());
    UnboxArgV1<unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657ed90)(args.Result, args.a0);
}
}   // namespace f4m_142213860

// @f4 0x1422138d0
namespace f4m_1422138d0 {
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

struct ThunkInfo_1422138d0 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_1422138d0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_1422138d0 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_1422138d0 DAT_14657eed0;

struct UnboxArg_1422138d0 {
    VM_1422138d0* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_1422138d0(VM_1422138d0& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x1422138d0
void FUN_1422138d0(
    const void*,
    VM_1422138d0& vm,
    const ThunkInfo_1422138d0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_1422138d0 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657eed0.adj;
        DAT_14657eed0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_1422138d0

// @f4 0x142213960
namespace f4m_142213960 {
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

struct ThunkInfo_142213960 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142213960 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142213960 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142213960 DAT_14657f2a0;

struct UnboxArg_142213960 {
    VM_142213960* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142213960(VM_142213960& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213960
void FUN_142213960(
    const void*,
    VM_142213960& vm,
    const ThunkInfo_142213960& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142213960 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f2a0.adj;
        DAT_14657f2a0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142213960

// @f4 0x142213a60
namespace f4m_142213a60 {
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
    virtual void Slot00() = 0;
    virtual void Slot08() = 0;
    virtual void Slot10() = 0;
    virtual void Slot18() = 0;
    virtual void Slot20() = 0;
    virtual void Slot28() = 0;
    virtual void Slot30() = 0;
    virtual void Slot38() = 0;
    virtual void Slot40() = 0;
    virtual void Slot48() = 0;
    __declspec(nothrow) virtual void* Alloc(uint64_t size, const AllocInfo* info) = 0;
};

namespace GFx
{
namespace AS3
{
struct ClassInfo;

extern "C"
{
    extern const ClassInfo DAT_142ecdae0;
    extern const void* const DAT_142ed0d80[];
    extern const void* const DAT_142ed0d00[];
    extern const void* const DAT_142ed0de0[];
}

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

extern "C" __declspec(nothrow) void FUN_142166e80(ClassTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" __declspec(nothrow) void FUN_142166ee0(InstanceTraits::Traits* traits, VM& vm, const ClassInfo& info);
extern "C" __declspec(nothrow) void FUN_1420cfe40(ClassTraits::Traits* classTraits, Pickable<InstanceTraits::Traits> instanceTraits);
extern "C" __declspec(nothrow) void FUN_14205f840(void* object, ClassTraits::Traits& traits);

class Class
{
public:
    __declspec(nothrow) explicit Class(ClassTraits::Traits& traits)
    {
        FUN_14205f840(this, traits);
    }

protected:
    const void* VirtualTable;
    char ClassState[0x48];
};

namespace InstanceTraits
{
class Traits
{
protected:
    const void* VirtualTable;
};

namespace fl_events
{
class EventDispatcher : public Traits
{
public:
    EventDispatcher(VM& vm, const ClassInfo& info)
    {
        FUN_142166ee0(this, vm, info);
        VirtualTable = DAT_142ed0d00;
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
class EventDispatcher : public fl::Object
{
public:
    static Pickable<Traits> MakeClassTraits(VM& vm);

private:
    EventDispatcher(VM& vm, const ClassInfo& info) : fl::Object(vm, info)
    {
        VirtualTable = DAT_142ed0d80;
    }

    char TraitState[0xc8];
};
}
}

namespace
{
class EventDispatcherClass : public Class
{
public:
    __declspec(nothrow) explicit EventDispatcherClass(ClassTraits::Traits& traits) : Class(traits)
    {
        VirtualTable = DAT_142ed0de0;
        (&member50)[0] = 0;
        (&member58)[0] = 0;
    }

private:
    void* member50;
    void* member58;
};
}

namespace ClassTraits
{
namespace fl_events
{
Pickable<Traits> EventDispatcher::MakeClassTraits(VM& vm)
{
    MemoryHeap* heap = vm.GetMemoryHeap();
    Pickable<Traits> traits(new (heap->Alloc(sizeof(EventDispatcher), 0)) EventDispatcher(vm, DAT_142ecdae0));
    Pickable<InstanceTraits::Traits> instanceTraits(
        new (heap->Alloc(sizeof(InstanceTraits::fl_events::EventDispatcher), 0))
            InstanceTraits::fl_events::EventDispatcher(vm, DAT_142ecdae0));
    traits->SetInstanceTraits(instanceTraits);
    new (heap->Alloc(sizeof(EventDispatcherClass), 0)) EventDispatcherClass(*traits);
    return traits;
}
}
}
}
}
}
}   // namespace f4m_142213a60

// @f4 0x142213c10
namespace f4m_142213c10 {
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

struct ThunkInfo_142213c10 {
    uint8_t unk00[0x10];
    void* obj;
};
struct VM_142213c10 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};
struct MemberFnPtr_142213c10 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, double);
    int32_t adj;
};
extern "C" double FUN_1421ae900();
extern "C" MemberFnPtr_142213c10 DAT_14657f1b0;

struct UnboxArg_142213c10 {
    VM_142213c10* vm;
    Scaleform::GFx::AS3::Value* result;
    double v;
    UnboxArg_142213c10(VM_142213c10& a_vm, Scaleform::GFx::AS3::Value& a_res, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, double defVal)
        : vm(&a_vm), result(&a_res), v(defVal) {
        if (argc > 0) {
            argv[0].Convert2Number(v);
        }
    }
};

// src: PC_PDB_2019 0x142213c10
void FUN_142213c10(
    const void*,
    VM_142213c10& vm,
    const ThunkInfo_142213c10& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    UnboxArg_142213c10 args(vm, result, argc, argv, FUN_1421ae900());
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f1b0.adj;
        DAT_14657f1b0.fn(self, *args.result, args.v);
    }
}
}   // namespace f4m_142213c10

// @f4 0x142213f80
namespace f4m_142213f80 {
namespace Scaleform { namespace GFx {

namespace AS3 {

class Object {};

class Value {
public:
    Object* GetObject() const { return value.VObj; }

    bool Convert2Boolean() const;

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
class __multiple_inheritance KeyboardEvent;
} }

} } }

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

// The method table entry the thunk calls (KeyboardEvent method 9).
extern void (Instances::fl_events::KeyboardEvent::* const DAT_14657f010)(const Value& result, bool a0);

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
            a0 = argv[0].Convert2Boolean();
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
    UnboxArgV1<R, A0> args(vm, result, argc, argv, false);
    if (!vm.IsException())
        (_this->*DAT_14657f010)(args.Result, args.a0);
}

// src: PC_PDB_2019 0x142213f80
template struct ThunkFunc1<Instances::fl_events::KeyboardEvent, 9, const Value, bool>;

} } }
}   // namespace f4m_142213f80
