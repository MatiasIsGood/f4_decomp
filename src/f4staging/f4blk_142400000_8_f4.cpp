// src/f4staging/f4blk_142400000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142408080
namespace f4m_142408080 {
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
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142ed5d90;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142ed5d90, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].FUN_142088350(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*DAT_146593760)(Value& result, Instances::fl_display::InteractiveObject* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 9, Value, Instances::fl_display::InteractiveObject*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(thisValue.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593760)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace f4m_142408080

// @f4 0x142408340
namespace f4m_142408340 {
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
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class InteractiveObject;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetUInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// InteractiveObject's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142ed5d90;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A InteractiveObject argument: argv[0] coerced to a InteractiveObject when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::InteractiveObject*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142ed5d90, value, argv[0]);
            a0 = static_cast<Instances::fl_display::InteractiveObject*>(value.GetObject());
        }
    }

    Instances::fl_display::InteractiveObject* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*DAT_146593770)(unsigned long& result, Instances::fl_display::InteractiveObject* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::FocusManager, 10, unsigned long, Instances::fl_display::InteractiveObject*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(thisValue.GetObject());
    UnboxArgV1<unsigned long, Instances::fl_display::InteractiveObject*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593770)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_142408340

// @f4 0x142408430
namespace f4m_142408430 {
struct Counter
{
    uint8_t field_00[0x18];
    int32_t refCount;
};

struct Manager
{
    uint8_t field_00[0x40];
    Counter counter;
};

struct Context
{
    uint8_t field_00[0x208];
    Manager* manager;
};

struct SourceObject
{
    uint8_t field_00[0x10];
    Context* context;
    uint8_t field_18[0x90];
    uint8_t skipNotify;
};

struct Variable
{
    uint32_t type;
    uint64_t field_08;
    uint64_t data;
    uint64_t field_18;

    int Kind() const
    {
        return type & 0x1f;
    }

    bool IsHeap() const
    {
        return ((type >> 9) & 1) != 0;
    }
};

struct BaseA
{
    int32_t field_00;
};

struct BaseB
{
    int32_t field_04;
};

struct Target : BaseA, BaseB
{
    uint8_t field_08[0x10];
};

struct TargetHolder
{
    uint8_t field_00[0x10];
    Target* target;
};

struct CounterRef
{
    Counter* counter;
};

extern char DAT_142f031b0;
extern void (Target::*DAT_146593980)(CounterRef*, uint64_t);

void FUN_1420852c0(SourceObject* object, void* name, Variable* result, void* argument);
void FUN_1420c6b30(Variable* variable);
void FUN_1420c6890(Variable* variable);
void FUN_142081480(void* argument, CounterRef* ref);
void FUN_1421aca00(Counter* counter);

struct Guard
{
    SourceObject* object;
    void* argument;
    CounterRef ref;
    uint64_t result;

    Guard(SourceObject* sourceObject, void* guardArgument)
        : object(sourceObject), argument(guardArgument)
    {
        ref.counter = &object->context->manager->counter;
        ++ref.counter->refCount;
        result = 0;
    }

    ~Guard()
    {
        if (object->skipNotify == 0)
            FUN_142081480(argument, &ref);
        Counter* held = ref.counter;
        if (--held->refCount == 0)
            FUN_1421aca00(held);
    }
};

// Runs a script call and forwards its result through a pointer-to-member callback unless notification is suppressed.
void FUN_142408430(void* unused, SourceObject* object, TargetHolder* holder, void* argument, uint32_t count, void* extra)
{
    Target* target = holder->target;
    Guard guard(object, argument);
    if (count > 0)
    {
        Variable value;
        value.type = 0;
        value.field_08 = 0;
        FUN_1420852c0(object, &DAT_142f031b0, &value, extra);
        guard.result = value.data;
        if (value.Kind() > 9)
        {
            if (value.IsHeap())
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }
    if (object->skipNotify == 0)
        (target->*DAT_146593980)(&guard.ref, guard.result);
}
}   // namespace f4m_142408430

// @f4 0x142408520
namespace f4m_142408520 {
// src: PC_PDB_2019 0x142408520
// Scaleform AS3 thunk for FocusManager method 11 (uint and uint arguments, returns a Boolean): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Classes
{
namespace fl_gfx
{
class __multiple_inheritance FocusManager;
}
}

typedef void (Classes::fl_gfx::FocusManager::*FocusManagerMethod142408520)(bool& result, unsigned long a0, unsigned long a1);
extern FocusManagerMethod142408520 DAT_146593780;   // the thunk's method pointer (code, this adjustment)

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Object;

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2UInt32(unsigned long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value.vu = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU vu;
        void* V2Obj;
    } value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(false) {}
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& d) : d0(d) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2UInt32(a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV1<R, A0>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(avm, aresult, argc, argv, da), a1(da.d1)
    {
        if (!avm.IsException() && argc > 1)
            argv[1].Convert2UInt32(a1);
    }

    A1 a1;
};

struct ThunkInfo;

template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 11, bool, unsigned long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Classes::fl_gfx::FocusManager* self = reinterpret_cast<Classes::fl_gfx::FocusManager*>(obj.GetObject());
    UnboxArgV2<bool, unsigned long, unsigned long> args(
        vm, result, argc, argv,
        DefArgs2<unsigned long, unsigned long>(0, 0));
    if (!vm.IsException())
        (self->*DAT_146593780)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_142408520

// @f4 0x142408770
namespace f4m_142408770 {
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

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetUInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].FUN_142088350(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*DAT_146593790)(unsigned long& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::FocusManager, 12, unsigned long, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(thisValue.GetObject());
    UnboxArgV1<unsigned long, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593790)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_142408770

// @f4 0x142408830
namespace f4m_142408830 {
struct Counter
{
    uint8_t field_00[0x18];
    int32_t refCount;
};

struct Manager
{
    uint8_t field_00[0x40];
    Counter counter;
};

struct Context
{
    uint8_t field_00[0x208];
    Manager* manager;
};

struct SourceObject
{
    uint8_t field_00[0x10];
    Context* context;
    uint8_t field_18[0x90];
    uint8_t skipNotify;
};

struct Variable
{
    uint32_t type;
    uint64_t field_08;
    uint64_t data;
    uint64_t field_18;

    int Kind() const
    {
        return type & 0x1f;
    }

    bool IsHeap() const
    {
        return ((type >> 9) & 1) != 0;
    }
};

struct BaseA
{
    int32_t field_00;
};

struct BaseB
{
    int32_t field_04;
};

struct Target : BaseA, BaseB
{
    uint8_t field_08[0x10];
};

struct TargetHolder
{
    uint8_t field_00[0x10];
    Target* target;
};

struct CounterRef
{
    Counter* counter;
};

extern char DAT_142f031b0;
extern void (Target::*DAT_1465939a0)(CounterRef*, uint64_t);

void FUN_1420852c0(SourceObject* object, void* name, Variable* result, void* argument);
void FUN_1420c6b30(Variable* variable);
void FUN_1420c6890(Variable* variable);
void FUN_142081480(void* argument, CounterRef* ref);
void FUN_1421aca00(Counter* counter);

struct Guard
{
    SourceObject* object;
    void* argument;
    CounterRef ref;
    uint64_t result;

    Guard(SourceObject* sourceObject, void* guardArgument)
        : object(sourceObject), argument(guardArgument)
    {
        ref.counter = &object->context->manager->counter;
        ++ref.counter->refCount;
        result = 0;
    }

    ~Guard()
    {
        if (object->skipNotify == 0)
            FUN_142081480(argument, &ref);
        Counter* held = ref.counter;
        if (--held->refCount == 0)
            FUN_1421aca00(held);
    }
};

// Runs a script call and forwards its result through a pointer-to-member callback unless notification is suppressed.
void FUN_142408830(void* unused, SourceObject* object, TargetHolder* holder, void* argument, uint32_t count, void* extra)
{
    Target* target = holder->target;
    Guard guard(object, argument);
    if (count > 0)
    {
        Variable value;
        value.type = 0;
        value.field_08 = 0;
        FUN_1420852c0(object, &DAT_142f031b0, &value, extra);
        guard.result = value.data;
        if (value.Kind() > 9)
        {
            if (value.IsHeap())
                FUN_1420c6b30(&value);
            else
                FUN_1420c6890(&value);
        }
    }
    if (object->skipNotify == 0)
        (target->*DAT_1465939a0)(&guard.ref, guard.result);
}
}   // namespace f4m_142408830

// @f4 0x142408920
namespace f4m_142408920 {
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

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kInt = 2, kUInt = 3 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}

        int32_t VInt;
        uint32_t VUInt;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetUInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method, read from the script values.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1 : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            argv[0].FUN_142088350(a0);
        }
    }

    A0 a0;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*DAT_1465937a0)(unsigned long& result, unsigned long a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::FocusManager, 13, unsigned long, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(thisValue.GetObject());
    UnboxArgV1<unsigned long, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465937a0)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_142408920

// @f4 0x1424089e0
namespace f4m_1424089e0 {
namespace Scaleform
{
	namespace GFx
	{
		namespace AS3
		{
			class __multiple_inheritance Instance;
			class Object;
			class ThunkInfo;
			struct TypeInfo;

			class Value
			{
			public:
				Value() : flags(0), bonus(0) {}
				~Value()
				{
					uint32_t f = flags;
					if (static_cast<int32_t>(f & 0x1F) > 9) {
						if (IsWeakFlag(f))
							FUN_1420c6b30();
						else
							FUN_1420c6890();
					}
				}

				static bool IsWeakFlag(uint32_t a_flags) { return ((a_flags >> 9) & 1) != 0; }
				int8_t GetKind() const { return static_cast<int8_t>(flags & 0x1F); }
				bool IsWeakRef() const { return ((flags >> 9) & 1) != 0; }
				void* GetObject() const { return object; }

				void FUN_1420c6b30();  // release a weak reference
				void FUN_1420c6890();  // release a strong reference
				bool FUN_142086f10() const;  // convert to Boolean

				uint32_t flags;   // 00
				uint32_t pad04;   // 04
				void*    bonus;   // 08
				void*    object;  // 10
				uint64_t unk18;   // 18
			};

			class VM
			{
			public:
				void FUN_1420852c0(const TypeInfo& a_type, Value& a_result, const Value& a_value);  // coerce to type

				bool IsException() const { return exceptionPending; }

				uint8_t unk00[0xA8];
				bool    exceptionPending;  // A8
			};
		}
	}
}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142f031b0;
extern void (Instance::*DAT_1465939b0)(Value& a_result, Object* a_arg0, bool a_arg1);  // the bound method

// src: reasoned - native AS3 thunk: coerces (Object, Boolean) arguments and calls the bound method on 'this'.
void FUN_1424089e0(const ThunkInfo& a_info, VM& a_vm, const Value& a_this, Value& a_result, uint32_t a_argc,
                   const Value* a_argv)
{
	Instance* self = static_cast<Instance*>(a_this.GetObject());
	Object* arg0 = 0;
	if (a_argc > 0) {
		Value converted;
		a_vm.FUN_1420852c0(DAT_142f031b0, converted, a_argv[0]);
		arg0 = static_cast<Object*>(converted.GetObject());
	}
	bool arg1 = false;
	if (!a_vm.IsException() && a_argc > 1)
		arg1 = a_argv[1].FUN_142086f10();
	if (a_vm.IsException())
		return;
	(self->*DAT_1465939b0)(a_result, arg0, arg1);
}
}   // namespace f4m_1424089e0

// @f4 0x142408ca0
namespace f4m_142408ca0 {
struct CheckResult_142408ca0 { bool result; };
struct Value_142408ca0;
struct VM_142408ca0;
extern void FUN_1420852c0(VM_142408ca0* vm, const void* ti, Value_142408ca0* dst, const Value_142408ca0* src);
extern uint8_t DAT_142f031b0[];
extern const Value_142408ca0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_142408ca0* v);
extern void FUN_14207dae0(const Value_142408ca0* v);
extern void FUN_1420c6b30(Value_142408ca0* val);
extern void FUN_1420c6890(Value_142408ca0* val);

struct VU_142408ca0 {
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
    __forceinline VU_142408ca0() {}
};

struct Value_142408ca0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142408ca0 value;
    __forceinline Value_142408ca0() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_142408ca0(const Value_142408ca0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_142408ca0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct VM_142408ca0 {
    uint8_t unk00[0xA8];
    bool handleException;
};
struct DefArgs_142408ca0 {
    void* d1;
    Value_142408ca0 d2;
    __forceinline DefArgs_142408ca0(void* p1, const Value_142408ca0& p2) : d1(p1), d2(p2) {}
};

struct BaseA_142408ca0 { uint64_t a; };
struct BaseB_142408ca0 { uint64_t b; };
struct Target_142408ca0 : BaseA_142408ca0, BaseB_142408ca0 {};

typedef void (Target_142408ca0::*MethodPtr_142408ca0)(Value_142408ca0&, void*, const Value_142408ca0&);
extern MethodPtr_142408ca0 DAT_1465939c0;

struct UnboxBase_142408ca0 {
    VM_142408ca0* vm;
    Value_142408ca0* result;
    __forceinline UnboxBase_142408ca0(VM_142408ca0& v, Value_142408ca0& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_142408ca0 : UnboxBase_142408ca0 {
    void* a1;

    __forceinline UnboxArgV1_142408ca0(VM_142408ca0& v, Value_142408ca0& res, uint32_t argc, const Value_142408ca0* argv, const DefArgs_142408ca0& defs)
        : UnboxBase_142408ca0(v, res), a1(defs.d1) {
        if (argc > 0) {
            Value_142408ca0 tmp;
            FUN_1420852c0(&v, DAT_142f031b0, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_142408ca0 : UnboxArgV1_142408ca0 {
    const Value_142408ca0* a2;

    __forceinline UnboxArgV2_142408ca0(VM_142408ca0& v, Value_142408ca0& res, uint32_t argc, const Value_142408ca0* argv, const DefArgs_142408ca0& defs)
        : UnboxArgV1_142408ca0(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};

struct ThunkInfo_142408ca0 {};

struct ThunkFunc2_142408ca0 {
    static void Func(const ThunkInfo_142408ca0& ti, VM_142408ca0& vm, const Value_142408ca0& _this, Value_142408ca0& result, uint32_t argc, const Value_142408ca0* argv);
};

// src: PC_PDB_2019 0x142408ca0
void ThunkFunc2_142408ca0::Func(const ThunkInfo_142408ca0& ti, VM_142408ca0& vm, const Value_142408ca0& _this, Value_142408ca0& result, uint32_t argc, const Value_142408ca0* argv) {
    Target_142408ca0* obj = (Target_142408ca0*)_this.value.vptr.p1;
    DefArgs_142408ca0 defs(0, Value_142408ca0(FUN_1420ae1d0()));
    UnboxArgV2_142408ca0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_1465939c0)(*args.result, args.a1, *args.a2);
    }
}
}   // namespace f4m_142408ca0

// @f4 0x142408f40
namespace f4m_142408f40 {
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
    Value() : flags(0), bonus(0) {}  // src: reasoned (undefined: kind 0)

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    bool IsRefCounted() const { return static_cast<KindType>(flags & kKindMask) > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    // The value's kind: the low five bits of flags.  src: reasoned (int is kind 2)
    enum { kKindMask = 0x1F, kBoolean = 1, kInt = 2, kUInt = 3, kNumber = 4, kWeakRef = 0x200 };
    // src: reasoned (9 is the last kind without a counted object)
    enum KindType { kThunkClosure = 9 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        VU() {}
        VU(int32_t value) : VInt(value) {}
        VU(uint32_t value) : VUInt(value) {}
        VU(bool value) : VBool(value) {}
        VU(double value) : VNumber(value) {}

        int32_t VInt;
        uint32_t VUInt;
        bool VBool;
        double VNumber;
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    void* GetObject() const { return value.VObj; }

    // Scaleform::GFx::AS3::Value::Convert2UInt32  // src: modding community (Buffout 4 PDB)
    CheckResult FUN_142088350(unsigned long& result) const;

    void SetKind(uint32_t kind) { flags = (flags & ~kKindMask) | kind; }

    void SetSInt32(int32_t v)
    {
        SetKind(kInt);
        value = VU(v);
    }

    void SetUInt32(uint32_t v)
    {
        SetKind(kUInt);
        value = VU(v);
    }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
        value = VU(v);
    }

    void SetNumber(double v)
    {
        SetKind(kNumber);
        value = VU(v);
    }

    uint32_t flags;  // src: reasoned (the value is at +0x10)
    void* bonus;
    VU value;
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

namespace Classes {
namespace fl_gfx {
// class key unknown (no RTTI)
class __multiple_inheritance FocusManager;
}
}

namespace Instances {
namespace fl_display {
// class key unknown (no RTTI)
class Sprite;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r() {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetSInt32(r);
        }
    }

    VM& vm;
    Value& result;
    R r;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// The type of an ActionScript 3 class.  src: modding community (Buffout 4 PDB)
class TypeInfo;

// Sprite's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142ed7ff0;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Sprite argument: argv[0] coerced to a Sprite when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_display::Sprite*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142ed7ff0, value, argv[0]);
            a0 = static_cast<Instances::fl_display::Sprite*>(value.GetObject());
        }
    }

    Instances::fl_display::Sprite* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The arguments of a two-argument method: the first as for one argument, then argv[1] converted when there is one
// and no exception is pending.  src: modding community (Buffout 4 PDB)
template <class R, class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<R, A0> {
    UnboxArgV2(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV1<R, A0>(vm, result, argc, argv), a1()
    {
        if (!vm.IsException() && argc > 1) {
            argv[1].FUN_142088350(a1);
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::FocusManager::*DAT_1465937c0)(Value& result, Instances::fl_display::Sprite* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 15, Value, Instances::fl_display::Sprite*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(thisValue.GetObject());
    UnboxArgV2<Value, Instances::fl_display::Sprite*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465937c0)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace f4m_142408f40
