// src/f4staging/f4blk_1423a0000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423a3200
namespace f4m_1423a3200 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& FUN_1420ae1d0();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            FUN_14207db50();
        } else {
            FUN_14207dae0();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_14207db50();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void FUN_14207dae0();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    void* GetObject() const { return value.VObj; }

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

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::FUN_1420ae1d0()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*DAT_1465923a0)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 25, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(thisValue.GetObject());
    UnboxArgV1<Value, Value&> args;
    Value& a0 = args.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465923a0)(result, a0);
    }
}

}
}
}
}   // namespace f4m_1423a3200

// @f4 0x1423a3590
namespace f4m_1423a3590 {
// FUN_1423a3590: the script-side entry of a native method that returns an object: calls the method held in
// DAT_146592000 on the target object and, unless the call has raised an exception, stores the object it returned
// in the result. Objects are reference counted (the count is the low 22 bits at +0x20; a release that finds a
// count calls FUN_1420c6790 after lowering it). Written after the Scaleform GFx source (private reference);
// every type is a private stand-in with names of our own.

class __multiple_inheritance ScriptObject;

class CountedObject
{
public:
    void AddReference()
    {
        ++referenceCount;
        referenceCount &= 0x8FBFFFFF;
    }

    void Release()
    {
        if (referenceCount & 0x3FFFFF)
        {
            --referenceCount;
            FUN_1420c6790();
        }
    }

    void FUN_1420c6790();

    uint8_t unknown000[0x20];
    uint32_t referenceCount;
};

struct ObjectPointer
{
    ObjectPointer() : object(0) {}

    ObjectPointer(const ObjectPointer& other) : object(other.object)
    {
        if (object)
            object->AddReference();
    }

    ~ObjectPointer()
    {
        if (object && !(reinterpret_cast<uintptr_t>(object) & 1))
            object->Release();
    }

    CountedObject* object;
};

struct ScriptValue
{
    void SetObject(const ObjectPointer& object)
    {
        ObjectPointer held(object);
        FUN_142081560(held.object);
    }

    void FUN_142081560(CountedObject* object);

    uint8_t unknown000[0x10];
    ScriptObject* object;
};

struct ScriptMachine
{
    uint8_t unknown000[0xa8];
    bool exceptionPending;
};

struct CallInfo;

extern void (ScriptObject::*DAT_146592000)(ObjectPointer& result);

struct ObjectResult
{
    ObjectResult(ScriptMachine& machine, ScriptValue& result) : machine(machine), result(result) {}

    ScriptMachine& machine;
    ScriptValue& result;
    ObjectPointer value;
};

void FUN_1423a3590(const CallInfo& info, ScriptMachine& machine, const ScriptValue& self, ScriptValue& result,
                   uint32_t count, const ScriptValue* arguments)
{
    ObjectResult returned(machine, result);
    (self.object->*DAT_146592000)(returned.value);
    if (!returned.machine.exceptionPending)
        returned.result.SetObject(returned.value);
}
}   // namespace f4m_1423a3590

// @f4 0x1423a3640
namespace f4m_1423a3640 {
// src: PC_PDB_2019 0x1423a3640
// Scaleform AS3 thunk for Font method 3 (one String argument, returns a Boolean):
// the argument defaults to the empty string; a null object argument becomes "null", anything else is converted to
// a string; then, unless the VM is handling an exception, the method is called through the thunk's member-function
// pointer, and the returned value is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
class ASStringManager;

class ASStringNode
{
public:
    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    const char* pData;
    ASStringManager* pManager;
    void* pNextAlloc;
    int RefCount;
    unsigned HashFlags;
    unsigned Size;
};

class ASStringManager
{
public:
    uint8_t unk00[0x40];
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* pnode) : pNode(pnode) { pNode->AddRef(); }
    ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringManager* GetManager() const { return pNode->pManager; }
    void AssignNode(ASStringNode* pnode)
    {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    ASStringNode* pNode;
};

namespace AS3
{
class Object;

class StringManager
{
public:
    ASString CreateEmptyString() const { return ASString(&pStringManager->EmptyStringNode); }

    uint8_t unk00[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return HandleException; }
    StringManager& GetStringManager() const { return *pStringManager; }

    uint8_t unk00[0x10];
    StringManager* pStringManager;
    uint8_t unk18[0xa8 - 0x18];
    bool HandleException;
};

class CheckResult
{
public:
    CheckResult() {}

    bool Result;
};

class Value
{
public:
    unsigned GetKind() const { return Flags & 0x1f; }
    bool IsNullObject() const
    {
        const unsigned k = GetKind();
        return ((k >= 12 && k <= 15) || k == 10) && pObj == 0;
    }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2String(ASString& result) const;

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~0x1fu) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(1);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    union
    {
        VU value;
        Object* pObj;
    };
};

namespace Instances
{
namespace fl_text
{
class __multiple_inheritance Font;
}
}

typedef void (Instances::fl_text::Font::*FontMethod1423a3640)(bool& result, const ASString& a0);
extern FontMethod1423a3640 DAT_146591c30;   // the thunk's method pointer (code, this adjustment)

template <class T>
struct UnboxClean
{
    typedef T type;
};

template <class T>
struct UnboxClean<const T&>
{
    typedef T type;
};

template <class A0>
struct DefArgs1
{
    DefArgs1(const typename UnboxClean<A0>::type& ad0) : d0(ad0) {}

    typename UnboxClean<A0>::type d0;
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

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
        {
            if (argv[0].IsNullObject())
                a0.AssignNode(&a0.GetManager()->NullStringNode);
            else
                argv[0].Convert2String(a0);
        }
    }

    typename UnboxClean<A0>::type a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::Font, 3, bool, const ASString&>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                       Value& result, unsigned int argc,
                                                                       const Value* argv)
{
    Instances::fl_text::Font* self = reinterpret_cast<Instances::fl_text::Font*>(obj.GetObject());
    DefArgs1<const ASString&> dargs(vm.GetStringManager().CreateEmptyString());
    UnboxArgV1<bool, const ASString&> args(vm, result, argc, argv, dargs);
    if (!vm.IsException())
        (self->*DAT_146591c30)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1423a3640

// @f4 0x1423a38b0
namespace f4m_1423a38b0 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_text::TextFormat,17,Scaleform::GFx::AS3::Value,Scaleform::GFx::AS3::Value&>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423a1f40); the declarations below are named after that copy's types.

namespace Scaleform {
namespace GFx {
namespace AS3 {

// An ActionScript 3 value: a kind, an extra word and the value; kinds above 9 hold a counted object (a strong or a
// weak reference, flag bit 9).  src: modding community (Buffout 4 PDB)
class Value {
public:
    // src: reasoned (kinds 2 and 3 are int and uint; 9 is the last kind without a counted object)
    enum KindType { kUndefined = 0, kInt = 2, kUInt = 3, kThunkClosure = 9 };
    enum { kKindMask = 0x1F, kWeakRef = 0x200 };

    // The value itself.  src: reasoned (copied as 16 bytes)
    union VU {
        void* VObj;
        struct {
            void* p1;
            void* p2;
        } VS;
    };

    Value(const Value& other) : flags(other.flags), bonus(other.bonus), value(other.value)
    {
        if (other.IsRefCounted()) {
            const_cast<Value&>(other).AddRef();
        }
    }

    ~Value()
    {
        if (IsRefCounted()) {
            Release();
        }
    }

    // Scaleform::GFx::AS3::Value::GetUndefined  // src: modding community (Buffout 4 PDB)
    static const Value& FUN_1420ae1d0();

    KindType GetKind() const { return static_cast<KindType>(flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kThunkClosure; }
    bool IsWeakRef() const { return (flags & kWeakRef) != 0; }

    void AddRef()
    {
        if (IsWeakRef()) {
            FUN_14207db50();
        } else {
            FUN_14207dae0();
        }
    }

    void Release()
    {
        if (IsWeakRef()) {
            FUN_1420c6b30();
        } else {
            FUN_1420c6890();
        }
    }

    // Scaleform::GFx::AS3::Value::AddRefWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_14207db50();
    // Scaleform::GFx::AS3::Value::AddRefInternal  // src: modding community (Buffout 4 PDB)
    void FUN_14207dae0();
    // Scaleform::GFx::AS3::Value::ReleaseWeakRef  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6b30();
    // Scaleform::GFx::AS3::Value::ReleaseInternal  // src: modding community (Buffout 4 PDB)
    void FUN_1420c6890();

    void* GetObject() const { return value.VObj; }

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

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextFormat;
}
}

// The script result of a native method.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0;

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};

// The arguments of a one-argument method.  src: modding community (Buffout 4 PDB)
template <class R, class A0>
struct UnboxArgV1;

// A Value argument: argv[0] when there is one, else the default (undefined).  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV1<Value, Value&> {
    UnboxArgV1(Value defaultValue = Value::FUN_1420ae1d0()) : value(defaultValue) {}

    Value& Get(uint32_t argc, Value* argv) { return argc > 0 ? argv[0] : value; }

    Value value;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextFormat::*DAT_1465923c0)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void FUN_1423a38b0(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::FUN_1423a38b0(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(thisValue.GetObject());
    UnboxArgV1<Value, Value&> args;
    Value& a0 = args.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465923c0)(result, a0);
    }
}

}
}
}
}   // namespace f4m_1423a38b0

// @f4 0x1423a39f0
namespace f4m_1423a39f0 {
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

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class __multiple_inheritance TextField;
}
}

namespace Instances {
namespace fl_text {
// class key unknown (no RTTI)
class StyleSheet;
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

// StyleSheet's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142f01060;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A StyleSheet argument: argv[0] coerced to a StyleSheet when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_text::StyleSheet*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142f01060, value, argv[0]);
            a0 = static_cast<Instances::fl_text::StyleSheet*>(value.GetObject());
        }
    }

    Instances::fl_text::StyleSheet* a0;
};

// A method that sets the script result itself.  src: modding community (Buffout 4 PDB)
template <>
struct UnboxArgV0<Value> {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result) {}

    VM& vm;
    Value& result;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_text::TextField::*DAT_146592010)(Value& result, Instances::fl_text::StyleSheet* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextField, 52, Value, Instances::fl_text::StyleSheet*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextField* object = static_cast<Instances::fl_text::TextField*>(thisValue.GetObject());
    UnboxArgV1<Value, Instances::fl_text::StyleSheet*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146592010)(args.result, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423a39f0

// @f4 0x1423a3cb0
namespace f4m_1423a3cb0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;
class ASString;

struct ASStringNode {
    const char* pData;
    ASStringManager* pManager;
    ASStringNode* pLower;
    uint32_t RefCount;
    uint32_t HashFlags;
    size_t Size;

    void ReleaseNode();

    void AddRef() {
        ++RefCount;
    }

    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

struct ASStringManager {
    uint64_t vftable;
    uint64_t pHeap;
    uint64_t StringSet;
    uint64_t pStringNodePages;
    uint64_t pFreeStringNodes;
    uint64_t pFreeTextBuffers;
    uint64_t pTextBufferPages;
    uint64_t pLog;
    ASStringNode EmptyStringNode;
    ASStringNode NullStringNode;

    ASStringNode* GetEmptyStringNode() {
        return &EmptyStringNode;
    }

    ASStringNode* GetNullStringNode() {
        return &NullStringNode;
    }

    ASString CreateEmptyString();
};

class ASString {
public:
    ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }

    ASString(const ASString& s) : pNode(s.pNode) {
        pNode->AddRef();
    }

    ~ASString() {
        pNode->Release();
    }

    void AssignNode(ASStringNode* pnode) {
        pnode->AddRef();
        pNode->Release();
        pNode = pnode;
    }

    void SetNull() {
        AssignNode(pNode->pManager->GetNullStringNode());
    }

    ASStringNode* pNode;
};

inline ASString ASStringManager::CreateEmptyString() {
    return ASString(&EmptyStringNode);
}

namespace AS3 {

struct ThunkInfo {
    void* Method;
    const void** ArgType;
    const char* Name;
    const char* NamespaceName;
    uint64_t Flags;
    const void* DefArgValue;
};

class CheckResult {
public:
    explicit CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
    bool Result;
};

class StringManager {
public:
    void* vftable;
    ASStringNode* Builtins[64];
    ASStringManager* pStringManager;

    ASString CreateEmptyString() {
        ASString result = pStringManager->CreateEmptyString();
        return ASString(result);
    }
};

class Value {
public:
    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4,
        kThunk = 5,
        kMethodInd = 6,
        kVTableInd = 7,
        kInstanceTraits = 8,
        kClassTraits = 9,
        kString = 10,
        kObject = 12,
        kClass = 13,
        kFunction = 14,
        kNamespace = 15
    };

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    void* VObj;
    void* VObj2;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsNull() const {
        KindType k = GetKind();
        return ((k >= kObject && k <= kNamespace) || k == kString) && VObj == 0;
    }

    void* GetObject() const {
        return VObj;
    }

    CheckResult Convert2String(ASString& result) const;
};

class VM {
public:
    void* vftable;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager& StringManagerRef;
    void* GC;
    void* UI;
    int InInitializer;
    void* MHeap;
    void* XMLSupport_;
    uint64_t OpStack0;
    uint64_t OpStack1;
    uint64_t OpStack2;
    uint64_t OpStack3;
    uint64_t RegisterFile0;
    uint64_t RegisterFile1;
    uint64_t RegisterFile2;
    uint64_t RegisterFile3;
    uint64_t RegisterFile4;
    uint64_t ScopeStack0;
    uint64_t ScopeStack1;
    uint64_t ScopeStack2;
    uint64_t ScopeStack3;
    bool HandleException;

    StringManager& GetStringManager() {
        return StringManagerRef;
    }

    bool IsException() const {
        return HandleException;
    }
};

template <class T>
class SPtr {
public:
    SPtr() : pObject(0) {}
    T* pObject;
};

namespace Instances {
namespace fl {
class Object {
public:
    uint64_t unk00;
};
}
namespace fl_text {
class StyleSheetBase {
public:
    uint64_t unk00;
};
class StyleSheet : public fl::Object, public StyleSheetBase {
public:
    uint64_t unk10;
};
}
}

template <class R, class A1>
struct UnboxArgV1 {
    VM& Vm;
    Value& Result;
    R Res;
    ASString Arg1;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const ASString& defArg1)
        : Vm(vm), Result(result), Res(), Arg1(defArg1) {
        if (argc > 0) {
            if (argv[0].IsNull()) {
                Arg1.SetNull();
            } else {
                argv[0].Convert2String(Arg1);
            }
        }
    }

    ~UnboxArgV1();
};

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    typedef void (T::*TMethod)(R&, A1);

    static void Func(
        const ThunkInfo&,
        VM& vm,
        const Value& obj,
        Value& result,
        unsigned int argc,
        const Value* argv);
};

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

typedef void (Scaleform::GFx::AS3::Instances::fl_text::StyleSheet::*StyleSheetMethod)(
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>&,
    const Scaleform::GFx::ASString&);

extern StyleSheetMethod DAT_146591c90;

// src: PC_PDB_2019 0x1423a3cb0
template <>
void Scaleform::GFx::AS3::ThunkFunc1<
    Scaleform::GFx::AS3::Instances::fl_text::StyleSheet,
    2,
    Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl::Object>,
    const Scaleform::GFx::ASString&>::Func(
    const Scaleform::GFx::AS3::ThunkInfo&,
    Scaleform::GFx::AS3::VM& vm,
    const Scaleform::GFx::AS3::Value& obj,
    Scaleform::GFx::AS3::Value& result,
    unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv) {
    Instances::fl_text::StyleSheet* pThis = static_cast<Instances::fl_text::StyleSheet*>(obj.GetObject());
    ASString def = vm.GetStringManager().CreateEmptyString();
    UnboxArgV1<SPtr<Instances::fl::Object>, const ASString&> args(
        vm,
        result,
        argc,
        argv,
        def);
    if (!vm.IsException()) {
        (pThis->*DAT_146591c90)(args.Res, args.Arg1);
    }
}
}   // namespace f4m_1423a3cb0

// @f4 0x1423a3dc0
namespace f4m_1423a3dc0 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142ebd460;
extern void (*DAT_1465923e0)(int64_t key, void* argument, void* value);
extern int DAT_1465923e8;

struct Variant;
void FUN_1420c6890(Variant* variant);
void FUN_1420c6b30(Variant* variant);

// Tagged value with a type code in the low bits of its flags and a release call for heavy types.
struct Variant {
    uint32_t flags;
    void* field_08;
    void* value;

    Variant() : flags(0), field_08(0) {}
    ~Variant()
    {
        uint32_t bits = flags;
        int type = bits & 0x1f;
        if (type > 9) {
            bool external = ((bits >> 9) & 1) != 0;
            if (external) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

void FUN_1420852c0(Subject* subject, void* table, Variant* result, void* argument);

// Optionally fetches a tagged value for the subject, then forwards it through a global callback.
void FUN_1423a3dc0(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142ebd460, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_1465923e0(DAT_1465923e8 + base, argument, value);
    }
}
}   // namespace f4m_1423a3dc0

// @f4 0x1423a3e70
namespace f4m_1423a3e70 {
struct Parent;

struct Counted {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    Counted counted;
};

struct Holder {
    char field_00[0x40];
    Counted counted;
};

struct Source {
    char field_00[0x10];
    struct Inner* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct Inner {
    char field_00[0x208];
    Holder* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Item {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void FUN_1421aca00(Counted* object);
void FUN_142087920(Item* item, unsigned int* count, Counted** target);

extern void (*DAT_146592030)(char* base, void* data, Counted** target);
extern int DAT_146592038;

inline void Release(Counted* object)
{
    if (--object->count == 0)
        FUN_1421aca00(object);
}

struct Ref {
    Counted* object;
    Ref(Counted* value) : object(value)
    {
        if (++object->count == 0)
            FUN_1421aca00(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    Source* source;
    void* data;
    Counted* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void FUN_1423a3e70(void* unused, Source* source, Target* target, void* data, unsigned int count, Item* item)
{
    char* base = target->base;
    Ref guard(&source->inner->holder->counted);
    Frame frame = { source, data, guard.object };
    ++frame.counted->count;
    if (count > 0) {
        unsigned int kind = item->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && item->link == 0) {
            Counted* replacement = &frame.counted->parent->counted;
            ++replacement->count;
            Release(frame.counted);
            frame.counted = replacement;
        } else {
            FUN_142087920(item, &count, &frame.counted);
        }
    }
    if (source->suppress == 0)
        DAT_146592030(base + DAT_146592038, frame.data, &frame.counted);
    Release(frame.counted);
}
}   // namespace f4m_1423a3e70

// @f4 0x1423a3fe0
namespace f4m_1423a3fe0 {
struct Parent;

struct Counted {
    char field_00[8];
    Parent* parent;
    char field_10[8];
    int count;
};

struct Parent {
    char field_00[0x68];
    Counted counted;
};

struct Holder {
    char field_00[0x40];
    Counted counted;
};

struct Source {
    char field_00[0x10];
    struct Inner* inner;
    char field_18[0x90];
    unsigned char suppress;
};

struct Inner {
    char field_00[0x208];
    Holder* holder;
};

struct Target {
    char field_00[0x10];
    char* base;
};

struct Item {
    unsigned int flags;
    char field_04[0xc];
    void* link;
};

void FUN_1421aca00(Counted* object);
void FUN_142087920(Item* item, unsigned int* count, Counted** target);

extern void (*DAT_146591ca0)(char* base, void* data, Counted** target);
extern int DAT_146591ca8;

inline void Release(Counted* object)
{
    if (--object->count == 0)
        FUN_1421aca00(object);
}

struct Ref {
    Counted* object;
    Ref(Counted* value) : object(value)
    {
        if (++object->count == 0)
            FUN_1421aca00(object);
    }
    ~Ref() { Release(object); }
};

struct Frame {
    Source* source;
    void* data;
    Counted* counted;
};

// Runs a handler on a shared counted object, optionally replacing it with its parent's first.
void FUN_1423a3fe0(void* unused, Source* source, Target* target, void* data, unsigned int count, Item* item)
{
    char* base = target->base;
    Ref guard(&source->inner->holder->counted);
    Frame frame = { source, data, guard.object };
    ++frame.counted->count;
    if (count > 0) {
        unsigned int kind = item->flags & 0x1f;
        if ((kind - 0xc <= 3 || kind == 0xa) && item->link == 0) {
            Counted* replacement = &frame.counted->parent->counted;
            ++replacement->count;
            Release(frame.counted);
            frame.counted = replacement;
        } else {
            FUN_142087920(item, &count, &frame.counted);
        }
    }
    if (source->suppress == 0)
        DAT_146591ca0(base + DAT_146591ca8, frame.data, &frame.counted);
    Release(frame.counted);
}
}   // namespace f4m_1423a3fe0
