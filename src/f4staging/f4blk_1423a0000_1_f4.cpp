// src/f4staging/f4blk_1423a0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423a1f40
namespace f4m_1423a1f40 {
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
extern void (Instances::fl_text::TextFormat::*DAT_146592320)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(thisValue.GetObject());
    UnboxArgV1<Value, Value&> args;
    Value& a0 = args.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146592320)(result, a0);
    }
}

}
}
}
}   // namespace f4m_1423a1f40
