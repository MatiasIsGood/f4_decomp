// src/f4staging/f4blk_142400000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1424070d0
namespace f4m_1424070d0 {
// The same machine code as Scaleform::GFx::AS3::ThunkFunc1<Scaleform::GFx::AS3::Instances::fl_geom::Rectangle,18,bool,Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*>::Func(Scaleform::GFx::AS3::ThunkInfo&,Scaleform::GFx::AS3::VM&,Scaleform::GFx::AS3::Value&,Scaleform::GFx::AS3::Value&,uint,Scaleform::GFx::AS3::Value*) (0x1423bf400); the declarations below are named after that copy's types.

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
namespace fl_geom {
// class key unknown (no RTTI)
class __multiple_inheritance Rectangle;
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
            result.SetBool(r);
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

// Rectangle's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142ed5d90;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Rectangle argument: argv[0] coerced to a Rectangle when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Rectangle*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142ed5d90, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*DAT_146593910)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void FUN_1424070d0(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::FUN_1424070d0(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(thisValue.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593910)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1424070d0

// @f4 0x142407370
namespace f4m_142407370 {
namespace Scaleform
{
    namespace GFx
    {
        class ASStringManager;

        struct ASStringNode
        {
            void AddRef() { ++RefCount; }
            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }
            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned RefCount;
            unsigned HashFlags;
            unsigned Size;
        };

        // stand-in: only the empty (0x40) and null (0x68) string nodes are reached here
        class ASStringManager
        {
        public:
            ASStringNode* GetEmptyStringNode() { return &EmptyStringNode; }
        void* unk00;
        void* unk08;
        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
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
            void AssignNode(ASStringNode* p)
            {
                p->AddRef();
                pNode->Release();
                pNode = p;
            }
            void SetNull() { AssignNode(&GetManager()->NullStringNode); }

            ASStringNode* pNode;
        };

        namespace AS3
        {
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                ~CheckResult() {}
                operator bool() const { return Result; }

                bool Result;
            };

            class Value
            {
            public:
                enum KindType
                {
                    kUndefined = 0,
                    kString = 10,
                    kObject = 12,
                    kClass = 13,
                    kFunction = 14,
                    kThunkFunction = 15
                };

                KindType GetKind() const { return static_cast<KindType>(Flags & 0x1F); }
                bool IsString() const { return GetKind() == kString; }
                bool IsObjectKind() const
                {
                    switch (GetKind())
                    {
                    case kObject:
                    case kClass:
                    case kFunction:
                    case kThunkFunction:
                        return true;
                    default:
                        return false;
                    }
                }
                bool IsNull() const { return (IsObjectKind() || IsString()) && value.VS.p1 == 0; }
                CheckResult Convert2String(ASString& result) const;
                bool Convert2Boolean() const;
                CheckResult Convert2UInt32(unsigned long& result) const;
                void* GetObject() const { return value.VS.p1; }

                Value() : Flags(kUndefined) { Bonus = 0; }
                ~Value()
                {
                    if (IsRefCounted())
                    {
                        if (IsWeakRef())
                            ReleaseWeakRef();
                        else
                            ReleaseInternal();
                    }
                }
                bool IsRefCounted() const { return GetKind() > 9; }
                bool IsWeakRef() const { return (Flags & 0x200) != 0; }

            private:
                void ReleaseWeakRef();
                void ReleaseInternal();

            public:

                unsigned long Flags;
                void* Bonus;
                union
                {
                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                } value;
            };

            enum BuiltinType
            {
                AS3BuiltinTypeCount = 65
            };

            // the AS3 builtin strings, then the string manager they came from
            class StringManager
            {
            public:
                ASString CreateEmptyString() { return ASString(pStringManager->GetEmptyStringNode()); }

                ASString Builtins[AS3BuiltinTypeCount];
                ASStringManager* pStringManager;
            };

            // stand-in: only the string manager (0x10) and the exception flag (0xa8) are reached here
            class VM
            {
            public:
                bool IsException() const { return HandleException; }
                StringManager& GetStringManager() const { return StringManagerRef; }

                void* unk00;
                void* unk08;
                StringManager& StringManagerRef;

                void* unk18;
                void* unk20;
                void* unk28;
                void* unk30;
                void* unk38;
                void* unk40;
                void* unk48;
                void* unk50;
                void* unk58;
                void* unk60;
                void* unk68;
                void* unk70;
                void* unk78;
                void* unk80;
                void* unk88;
                void* unk90;
                void* unk98;
                void* unkA0;
                bool HandleException;
            };

            template <typename T>
            struct Clean
            {
                typedef T type;
            };
            template <typename T>
            struct Clean<const T&>
            {
                typedef T type;
            };

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                typename Clean<T0>::type _0;
                typename Clean<T1>::type _1;
            };

            template <typename T0, typename T1, typename T2>
            struct DefArgs3 : public DefArgs2<T0, T1>
            {
                DefArgs3(T0 a0, T1 a1, T2 a2) : DefArgs2<T0, T1>(a0, a1), _2(a2) {}

                typename Clean<T2>::type _2;
            };

            template <typename T0, typename T1, typename T2, typename T3>
            struct DefArgs4 : public DefArgs3<T0, T1, T2>
            {
                DefArgs4(T0 a0, T1 a1, T2 a2, T3 a3) : DefArgs3<T0, T1, T2>(a0, a1, a2), _3(a3) {}

                typename Clean<T3>::type _3;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4>
            struct DefArgs5 : public DefArgs4<T0, T1, T2, T3>
            {
                DefArgs5(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4) : DefArgs4<T0, T1, T2, T3>(a0, a1, a2, a3), _4(a4) {}

                typename Clean<T4>::type _4;
            };

            template <typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct DefArgs6 : public DefArgs5<T0, T1, T2, T3, T4>
            {
                DefArgs6(T0 a0, T1 a1, T2 a2, T3 a3, T4 a4, T5 a5) : DefArgs5<T0, T1, T2, T3, T4>(a0, a1, a2, a3, a4), _5(a5) {}

                typename Clean<T5>::type _5;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

            // stand-in: the type description CoerceInternal checks against
            struct TypeInfo
            {
                unsigned Flags;
            };

            namespace Impl
            {
                void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
            }

            namespace Instances
            {
                namespace fl_display
                {
                    class InteractiveObject;
                    class DisplayObjectContainer;
                }
            }
        }
    }
}

// InteractiveObject's and DisplayObjectContainer's type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed5d90;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed8740;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::InteractiveObject>
            {
                static const TypeInfo& Get() { return DAT_142ed5d90; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_display::DisplayObjectContainer>
            {
                static const TypeInfo& Get() { return DAT_142ed8740; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

            template <typename R>
            struct UnboxArgV0
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r() {}
                ~UnboxArgV0();

                VM& vm;
                Value& Result;
                R r;
            };

            template <>
            struct UnboxArgV0<const Value>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result) {}

                VM& vm;
                Value& Result;
            };

            template <typename R, typename T0>
            struct UnboxArgV1 : public UnboxArgV0<R>
            {
                template <typename DA>
                __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV0<R>(vm, result)
                    , _0(da._0)
                {
                    if (argc > 0)
                        ReadArg(vm, argv[0], _0);
                }
                ~UnboxArgV1();

                typename Clean<T0>::type _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                typename Clean<T1>::type _1;
            };

            // the AS3 argument unboxing (out of line)
            template <typename R, typename T0, typename T1>
            UnboxArgV2<R, T0, T1>::UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da)
                : UnboxArgV1<R, T0>(vm, result, argc, argv, da)
                , _1(da._1)
            {
                if (!vm.IsException() && argc > 1)
                    ReadArg(vm, argv[1], _1);
            }

            template <typename R, typename T0, typename T1, typename T2>
            struct UnboxArgV3 : public UnboxArgV2<R, T0, T1>
            {
                template <typename DA>
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3>
            struct UnboxArgV4 : public UnboxArgV3<R, T0, T1, T2>
            {
                template <typename DA>
                UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV3<R, T0, T1, T2>(vm, result, argc, argv, da)
                    , _3(da._3)
                {
                    if (!vm.IsException() && argc > 3)
                        ReadArg(vm, argv[3], _3);
                }

                typename Clean<T3>::type _3;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4>
            struct UnboxArgV5 : public UnboxArgV4<R, T0, T1, T2, T3>
            {
                template <typename DA>
                UnboxArgV5(VM& vm, Value& result, unsigned argc, const Value* argv, const DA& da)
                    : UnboxArgV4<R, T0, T1, T2, T3>(vm, result, argc, argv, da)
                    , _4(da._4)
                {
                    if (!vm.IsException() && argc > 4)
                        ReadArg(vm, argv[4], _4);
                }

                typename Clean<T4>::type _4;
            };

            template <typename R, typename T0, typename T1, typename T2, typename T3, typename T4, typename T5>
            struct UnboxArgV6 : public UnboxArgV5<R, T0, T1, T2, T3, T4>
            {
                UnboxArgV6(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs6<T0, T1, T2, T3, T4, T5>& da)
                    : UnboxArgV5<R, T0, T1, T2, T3, T4>(vm, result, argc, argv, da)
                    , _5(da._5)
                {
                    if (!vm.IsException() && argc > 5)
                        ReadArg(vm, argv[5], _5);
                }

                typename Clean<T5>::type _5;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_gfx
                {
                    // stand-in for the second base
                    class FocusManagerBase2
                    {
                    public:
                        void* unk00;
                    };

                    class FocusManager : public Class, public FocusManagerBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2, typename A3, typename A4, typename A5>
            struct ThunkFunc6
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2, A3, A4, A5);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// FocusManager class method 4
extern "C" const Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Classes::fl_gfx::FocusManager, 4, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject>, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Instances::fl_display::DisplayObjectContainer*, bool, Scaleform::GFx::AS3::Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod DAT_146593720;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::TMethod& ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::GetMethod()
            {
                return DAT_146593720;
            }

            // src: PC_PDB_2019 0x142407370
            template <>
            void ThunkFunc6<Classes::fl_gfx::FocusManager, 4, SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Classes::fl_gfx::FocusManager* obj = static_cast<Classes::fl_gfx::FocusManager*>(_this.GetObject());
                DefArgs6<const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long> da(vm.GetStringManager().CreateEmptyString(), 0, false, 0, false, 0);
                UnboxArgV6<SPtr<Instances::fl_display::InteractiveObject>, const ASString&, Instances::fl_display::DisplayObjectContainer*, bool, Instances::fl_display::InteractiveObject*, bool, unsigned long> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2, args._3, args._4, args._5);
            }
        }
    }
}
}   // namespace f4m_142407370

// @f4 0x142407540
namespace f4m_142407540 {
struct ASStringNode_142407540;
extern void FUN_1421aca00(ASStringNode_142407540* node);
struct CheckResult_142407540 { bool result; };
struct Value_142407540;
struct VM_142407540;
struct ASString_142407540;
extern const Value_142407540& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_142407540* v);
extern void FUN_14207dae0(const Value_142407540* v);
extern void FUN_1420c6b30(Value_142407540* val);
extern void FUN_1420c6890(Value_142407540* val);
extern void FUN_142081480(Value_142407540* val, const ASString_142407540& s);

struct ASStringManager_142407540;
struct ASStringNode_142407540 {
    uint64_t unk00;
    ASStringManager_142407540* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_142407540 {
    uint8_t unk00[0x40];
    ASStringNode_142407540 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_142407540 nullNode;
};

struct ASString_142407540 {
    ASStringNode_142407540* pNode;

    __forceinline ASString_142407540(ASStringNode_142407540* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_142407540(ASStringNode_142407540* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_142407540(const ASString_142407540& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_142407540() {
        ASStringNode_142407540* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_142407540* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_142407540* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_142407540 {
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
    __forceinline VU_142407540() {}
};

struct Value_142407540 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142407540 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_142407540(const Value_142407540& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_142407540() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct StringMgrHolder_142407540 {
    uint8_t unk00[0x208];
    ASStringManager_142407540* stringMgr;
};
struct VM_142407540 {
    uint8_t unk00[0x10];
    StringMgrHolder_142407540* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_142407540 {
    Value_142407540 d1;
    __forceinline DefArgs_142407540(const Value_142407540& p1) : d1(p1) {}
};

struct BaseA_142407540 { uint64_t a; };
struct BaseB_142407540 { uint64_t b; };
struct Target_142407540 : BaseA_142407540, BaseB_142407540 {};

typedef void (Target_142407540::*MethodPtr_142407540)(ASString_142407540&, const Value_142407540&);
extern MethodPtr_142407540 DAT_1465936b0;

struct UnboxBase_142407540 {
    VM_142407540* vm; Value_142407540* result; ASString_142407540 r;
    __forceinline UnboxBase_142407540(VM_142407540& v, Value_142407540& res) : vm(&v), result(&res), r(&vm->strHolder->stringMgr->emptyNode, 0) {}
    __forceinline ~UnboxBase_142407540() { if (!vm->handleException) { FUN_142081480(result, r); } }
};
struct UnboxArgV1_142407540 : UnboxBase_142407540 {
    const Value_142407540* a1;

    __forceinline UnboxArgV1_142407540(VM_142407540& v, Value_142407540& res, uint32_t argc, const Value_142407540* argv, const DefArgs_142407540& defs)
        : UnboxBase_142407540(v, res), a1(argc > 0 ? &argv[0] : &defs.d1) {
    }
};

struct ThunkInfo_142407540 {};

struct ThunkFunc1_142407540 {
    static void Func(const ThunkInfo_142407540& ti, VM_142407540& vm, const Value_142407540& _this, Value_142407540& result, uint32_t argc, const Value_142407540* argv);
};

// src: PC_PDB_2019 0x142407540
void ThunkFunc1_142407540::Func(const ThunkInfo_142407540& ti, VM_142407540& vm, const Value_142407540& _this, Value_142407540& result, uint32_t argc, const Value_142407540* argv) {
    Target_142407540* obj = (Target_142407540*)_this.value.vptr.p1;
    DefArgs_142407540 defs = DefArgs_142407540(Value_142407540(FUN_1420ae1d0()));
    UnboxArgV1_142407540 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_1465936b0)(args.r, *args.a1);
    }
}
}   // namespace f4m_142407540

// @f4 0x1424076d0
namespace f4m_1424076d0 {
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

    // Scaleform::GFx::AS3::Value::Convert2Boolean  // src: modding community (Buffout 4 PDB)
    bool FUN_142086f10() const;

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
class __multiple_inheritance InteractiveObjectEx;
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
            a1 = argv[1].FUN_142086f10();
        }
    }

    A1 a1;
};

// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Classes::fl_gfx::InteractiveObjectEx::*DAT_146593920)(Value& result, Instances::fl_display::InteractiveObject* a0, bool a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::InteractiveObjectEx, 2, Value, Instances::fl_display::InteractiveObject*, bool>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::InteractiveObjectEx* object = static_cast<Classes::fl_gfx::InteractiveObjectEx*>(thisValue.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, bool> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593920)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace f4m_1424076d0

// @f4 0x142407810
namespace f4m_142407810 {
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
extern void (Classes::fl_gfx::FocusManager::*DAT_146593730)(Value& result, Instances::fl_display::InteractiveObject* a0, unsigned long a1);

// Calls a native method with two arguments from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0, class A1>
struct ThunkFunc2 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc2<Classes::fl_gfx::FocusManager, 6, Value, Instances::fl_display::InteractiveObject*, unsigned long>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::FocusManager* object = static_cast<Classes::fl_gfx::FocusManager*>(thisValue.GetObject());
    UnboxArgV2<Value, Instances::fl_display::InteractiveObject*, unsigned long> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593730)(args.result, args.a0, args.a1);
    }
}

}
}
}
}   // namespace f4m_142407810

// @f4 0x1424079f0
namespace f4m_1424079f0 {
namespace Scaleform {
namespace GFx {

struct ASStringManager;

struct ASStringNode {
    uint64_t qData0;
    ASStringManager* pManager;
    uint64_t qData2;
    uint32_t RefCount;
    uint32_t Reserved;
    uint64_t qData4;

    void ReleaseNode();
    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* p) : pNode(p) {
        pNode->AddRef();
    }
    ASString(const ASString& other) : pNode(other.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        ASStringNode* n = pNode;
        if (--n->RefCount == 0) {
            n->ReleaseNode();
        }
    }
    void AssignNode(ASStringNode* p) {
        p->AddRef();
        pNode->Release();
        pNode = p;
    }
};

struct ASStringManager {
    uint64_t qFields[8];
    ASStringNode EmptyNode;
    ASStringNode NullNode;
};

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    void* pObj;
    uint64_t qExtra;

    bool Convert2Boolean() const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2String(ASString& result) const;

    bool IsNull() const {
        uint32_t k = Flags & 0x1fu;
        return ((k - 12u) <= 3u || k == 10u) && pObj == 0;
    }
};

class VM {
public:
    uint64_t qHeader[2];
    struct StringMgrHolder {
        uint64_t qFields[65];
        ASStringManager* pStringManager;
    }* pHolder;
    uint64_t qState[18];
    uint8_t bException;

    ASStringManager& GetStringManager() const {
        return *pHolder->pStringManager;
    }
    bool IsException() const { return bException != 0; }
};

namespace Classes {
namespace fl_gfx {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class SystemEx : public BaseA, public BaseB {};
}
}

typedef void (Classes::fl_gfx::SystemEx::*SysExMethod)(Value&, bool, unsigned long, const ASString&);

extern "C" {
    extern SysExMethod DAT_1465936c0;
}

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;

    UnboxResult(VM& v, Value& r) : vm(v), result(r) {}
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    bool a1;

    UnboxArgV1(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxResult<R>(v, r), a1(false) {
        if (argc > 0) {
            a1 = argv[0].Convert2Boolean();
        }
    }
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    unsigned long a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv)
        : UnboxArgV1<R, A1>(v, r, argc, argv), a2(0) {
        if (!v.IsException() && argc > 1) {
            argv[1].Convert2UInt32(a2);
        }
    }
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    ASString a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, const ASString& def3)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv), a3(def3) {
        if (!v.IsException() && argc > 2) {
            if (argv[2].IsNull()) {
                a3.AssignNode(&a3.pNode->pManager->NullNode);
            } else {
                argv[2].Convert2String(a3);
            }
        }
    }
};

struct DefArgs3 {
    ASString a3;
    DefArgs3(ASString s3) : a3(s3) {}
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1424079f0
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    DefArgs3 def(ASString(&vm.GetStringManager().EmptyNode));
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, def.a3);
    if (!vm.IsException()) {
        (pThis->*DAT_1465936c0)(args.result, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<Classes::fl_gfx::SystemEx, 7, const Value, bool, unsigned long, const ASString&>::Func(
    const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1424079f0

// @f4 0x142407b70
namespace f4m_142407b70 {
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
class __multiple_inheritance InteractiveObjectEx;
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
            result.SetBool(r);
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
extern void (Classes::fl_gfx::InteractiveObjectEx::*DAT_146593930)(bool& result, Instances::fl_display::InteractiveObject* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Classes::fl_gfx::InteractiveObjectEx, 3, bool, Instances::fl_display::InteractiveObject*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Classes::fl_gfx::InteractiveObjectEx* object = static_cast<Classes::fl_gfx::InteractiveObjectEx*>(thisValue.GetObject());
    UnboxArgV1<bool, Instances::fl_display::InteractiveObject*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146593930)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_142407b70

// @f4 0x142407f90
namespace f4m_142407f90 {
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
extern void (Target::*DAT_146593960)(CounterRef*, uint64_t);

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
void FUN_142407f90(void* unused, SourceObject* object, TargetHolder* holder, void* argument, uint32_t count, void* extra)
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
        (target->*DAT_146593960)(&guard.ref, guard.result);
}
}   // namespace f4m_142407f90
