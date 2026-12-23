// src/f4staging/f4blk_142230000_a_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223a2c0
namespace f4m_14223a2c0 {
// Scaleform GFx AS3 method thunk: coerces the first argument to an object of the parameter's class and,
// unless that raised an exception, calls the native method, which writes the result value itself.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;
struct TypeInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kNamespace = 9,
        kKindMask = 0x1f
    };

    enum
    {
        kWeakRef = 0x200
    };

    Value() : Flags(kUndefined), Bonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            ReleaseInternal();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > kNamespace; }
    bool IsWeakRef() const { return (Flags & kWeakRef) != 0; }
    void* GetObject() const { return value; }

    void ReleaseInternal()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void FUN_1420c6890();

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;

private:
    void ReleaseWeakRef();
};

namespace Impl {
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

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

// Converted arguments of a one-argument native method that writes its result value directly.
template <class T, const TypeInfo& TI>
struct UnboxArgV1Object
{
    UnboxArgV1Object(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(0)
    {
        if (argc > 0)
        {
            Value v;
            Impl::CoerceInternal(vm, TI, v, argv[0]);
            a0 = static_cast<T*>(v.GetObject());
        }
    }

    VM& _vm;
    Value& Result;
    T* a0;
};

// The native-method thunk for method N of T, returning R and taking A0.
template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_geom { 
class Rectangle : public AS3::Object
{
};
}}

namespace Instances { namespace fl_display { 
class DisplayObject : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern const TypeInfo DAT_142f09060;
extern void (Instances::fl_display::DisplayObject::*DAT_14657fd60)(Value& result, Instances::fl_geom::Rectangle* a0);

// src: PC_PDB_2019 0x14223a2c0
template <>
void ThunkFunc1<Instances::fl_display::DisplayObject, 32, const Value, Instances::fl_geom::Rectangle*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV1Object<Instances::fl_geom::Rectangle, DAT_142f09060> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_14657fd60)(args.Result, args.a0);
}
}   // namespace f4m_14223a2c0

// @f4 0x14223a370
namespace f4m_14223a370 {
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
                    kInt = 2,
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
                CheckResult Convert2Int32(long& result) const;
                void SetKind(KindType k) { Flags = (Flags & ~0x1F) | k; }
                void SetSInt32Unsafe(long v)
                {
                    SetKind(kInt);
                    value = VU(v);
                }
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
                union VU
                {
                    VU() {}
                    VU(long v) : VInt(v) {}

                    struct
                    {
                        void* p1;
                        void* p2;
                    } VS;
                    long VInt;
                };

                VU value;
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
                    class BitmapData;
                }

                namespace fl_geom
                {
                    class Rectangle;
                    class Point;
                }
            }
        }
    }
}

// the argument classes' type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ed9c30;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09060;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142f09120;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_display::BitmapData>
            {
                static const TypeInfo& Get() { return DAT_142ed9c30; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_geom::Rectangle>
            {
                static const TypeInfo& Get() { return DAT_142f09060; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_geom::Point>
            {
                static const TypeInfo& Get() { return DAT_142f09120; }
            };

            __forceinline void ReadArg(VM& vm, const Value& v, bool& to)
            {
                to = v.Convert2Boolean();
            }

            __forceinline void ReadArg(VM& vm, const Value& v, unsigned long& to)
            {
                v.Convert2UInt32(to);
            }

            __forceinline void ReadArg(VM& vm, const Value& v, long& to)
            {
                v.Convert2Int32(to);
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
            struct UnboxArgV0<long>
            {
                UnboxArgV0(VM& vm, Value& result) : vm(vm), Result(result), r(0) {}
                ~UnboxArgV0()
                {
                    if (!vm.IsException())
                        Result.SetSInt32Unsafe(r);
                }

                VM& vm;
                Value& Result;
                long r;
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

            namespace Instances
            {
                namespace fl_display
                {
                    // stand-in for the second base (the bitmap drawable interface)
                    class BitmapDataBase2
                    {
                    public:
                        void* unk00;
                    };

                    class BitmapData : public Class, public BitmapDataBase2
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

// BitmapData's method 27
extern "C" const Scaleform::GFx::AS3::ThunkFunc6<Scaleform::GFx::AS3::Instances::fl_display::BitmapData, 27, long, Scaleform::GFx::AS3::Instances::fl_display::BitmapData*, Scaleform::GFx::AS3::Instances::fl_geom::Rectangle*, Scaleform::GFx::AS3::Instances::fl_geom::Point*, long, long, unsigned long>::TMethod DAT_14657fae0;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc6<Instances::fl_display::BitmapData, 27, long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, long, long, unsigned long>::TMethod& ThunkFunc6<Instances::fl_display::BitmapData, 27, long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, long, long, unsigned long>::GetMethod()
            {
                return DAT_14657fae0;
            }

            // src: PC_PDB_2019 0x14223a370
            template <>
            void ThunkFunc6<Instances::fl_display::BitmapData, 27, long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, long, long, unsigned long>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Instances::fl_display::BitmapData* obj = static_cast<Instances::fl_display::BitmapData*>(_this.GetObject());
                DefArgs6<Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, long, long, unsigned long> da(0, 0, 0, 0, 0, 0);
                UnboxArgV6<long, Instances::fl_display::BitmapData*, Instances::fl_geom::Rectangle*, Instances::fl_geom::Point*, long, long, unsigned long> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1, args._2, args._3, args._4, args._5);
            }
        }
    }
}
}   // namespace f4m_14223a370

// @f4 0x14223a530
namespace f4m_14223a530 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Graphics : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Shape : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Shape::*DAT_146580660)(SPtr<Instances::fl_display::Graphics>& result);

// src: PC_PDB_2019 0x14223a530
template <>
void ThunkFunc0<Instances::fl_display::Shape, 0, SPtr<Instances::fl_display::Graphics> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Shape* obj = static_cast<Instances::fl_display::Shape*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::Graphics> args(vm, result);
    (obj->*DAT_146580660)(args.r);
}
}   // namespace f4m_14223a530

// @f4 0x14223a9d0
namespace f4m_14223a9d0 {
// src: PC_PDB_2019 0x14223a9d0

extern "C" {
    void FUN_14207dae0(void const*);
    void FUN_14207db50(void const*);
    void FUN_1420c6890(void*);
    void FUN_1420c6b30(void*);

    extern void (*DAT_1465805b0)(void*, void*, const void*, const void*);
    extern int DAT_1465805b8;
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;
class VM;

class Value {
public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    void AddRef() const {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_14207db50(this);
            else
                FUN_14207dae0(this);
        }
    }

    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }

    Value(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value() {
        Release();
    }

    void* GetObject() const {
        return (void*)value.v[0];
    }

    static const Value& GetNull();
    static const Value& GetUndefined();
};

class VM {
public:
    void* vtbl;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    char pad_0B[5];
    StringManager& StringManagerRef;
    char pad_18[0x90];
    bool HandleException;

    bool IsException() const {
        return HandleException;
    }

    StringManager& GetStringManager() {
        return StringManagerRef;
    }
};

template <typename T>
struct Clean {
    typedef T type;
};

template <typename T>
struct Clean<const T&> {
    typedef T type;
};

namespace Impl {
    template <class C, int M, int N, typename T>
    inline typename Clean<T>::type GetMethodDefArg(StringManager& sm);
}

template <typename A0>
struct DefArgs1 {
    inline DefArgs1(A0 a0) : _0(a0) {}
    typename Clean<A0>::type _0;
};

template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0> {
    inline DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) {}
    typename Clean<A1>::type _1;
};

template <typename R>
class UnboxArgV0 {
public:
    inline UnboxArgV0(VM& vm, Value& result) : Vm(vm), r(result) {}
    VM& Vm;
    Value& r;
};

template <typename R, typename A0>
class UnboxArgV1 : public UnboxArgV0<R> {
public:
    inline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(vm, result), a0(argc > 0 ? argv[0] : da._0) {}
    const Value& a0;
};

template <typename R, typename A0, typename A1>
class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    inline UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, da), a1(argc > 1 ? argv[1] : da._1) {}
    const Value& a1;
};

struct ThunkInfo;

namespace Instances {
    namespace fl_display {
        class MovieClip;
    }
}

namespace Impl {
    template <>
    inline Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 0, const Value&>(StringManager&) {
        return Value::GetUndefined();
    }

    template <>
    inline Value GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value&>(StringManager&) {
        return Value::GetNull();
    }
}

template <typename T, int N, typename R, typename A0, typename A1>
struct ThunkFunc2 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::MovieClip, 13, const Value, const Value&, const Value&>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* _this = obj.GetObject();
    StringManager& sm = vm.GetStringManager();
    DefArgs2<const Value&, const Value&> def_ags(
        Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 13, 0, const Value&>(sm),
        Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 13, 1, const Value&>(sm)
    );
    UnboxArgV2<const Value, const Value&, const Value&> args(vm, result, argc, argv, def_ags);

    if (vm.IsException())
        return;

    char* target = (char*)_this + (intptr_t)(int)DAT_1465805b8;
    DAT_1465805b0(target, &args.r, &args.a0, &args.a1);
}

}
}
}
}   // namespace f4m_14223a9d0

// @f4 0x14223abe0
namespace f4m_14223abe0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a number through its out-parameter
// and, unless the call raised an exception, stores the number in the result value.

// Scaleform::GFx::NumberUtil::NaN.
double FUN_1421ae900();

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

class Value
{
public:
    enum KindType
    {
        kUndefined,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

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

    unsigned Flags;
    void* Bonus;
    VU value;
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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0Number
{
    UnboxArgV0Number(VM& vm, Value& result) : _vm(vm), Result(result), r(FUN_1421ae900()) {}
    ~UnboxArgV0Number()
    {
        if (!_vm.IsException())
            Result.SetNumber(r);
    }

    VM& _vm;
    Value& Result;
    double r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class DisplayObject : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::DisplayObject::*DAT_14657fd70)(double& result);

// src: PC_PDB_2019 0x14223abe0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 33, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fd70)(args.r);
}
}   // namespace f4m_14223abe0

// @f4 0x14223ad80
namespace f4m_14223ad80 {
// Scaleform GFx AS3 method thunk: calls a native method that returns an object through its out-parameter
// and, unless the call raised an exception, stores the object in the result value.

namespace Scaleform { namespace GFx { namespace AS3 {

struct ThunkInfo;

class VM
{
public:
    bool IsException() const { return exceptionRaised; }

    unsigned char unk000[0xa8];
    bool exceptionRaised;
};

// Garbage-collected reference count: the low bits count references, the high bits are collector flags.
template <int Stat>
class RefCountBaseGC
{
public:
    enum
    {
        Mask_RefCount = 0x3fffff,
        Mask_ClearOnAddRef = 0x70400000
    };

    void AddRef() const
    {
        ++RefCount;
        RefCount &= ~Mask_ClearOnAddRef;
    }

    void Release() const
    {
        if ((reinterpret_cast<size_t>(this) & 1) != 0)
            return;
        if ((RefCount & Mask_RefCount) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }

    void* vtable;
    void* pRCC;
    void* pNext;
    void* pPrev;
    mutable unsigned RefCount;

private:
    void ReleaseInternal() const;
};

class GASRefCountBase : public RefCountBaseGC<328>
{
};

class Traceable
{
public:
    void* traits;
};

class Object : public GASRefCountBase, public Traceable
{
};

namespace Instances { namespace fl {
class Object : public AS3::Object
{
};
}}

// Strong reference to a collected object.
template <class T>
class SPtr
{
public:
    SPtr() : pObject(0) {}
    SPtr(const SPtr& other) : pObject(other.pObject)
    {
        if (pObject)
            pObject->AddRef();
    }
    ~SPtr()
    {
        if (pObject)
            pObject->Release();
    }

    T* GetPtr() const { return pObject; }

    T* pObject;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void FUN_142081560(Instances::fl::Object* v);

    unsigned Flags;
    void* Bonus;
    void* value;
    void* value2;
};

template <class T>
inline void ReturnValue(Value& result, const SPtr<T>& v)
{
    result.FUN_142081560(SPtr<T>(v).GetPtr());
}

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class T>
struct UnboxArgV0Object
{
    UnboxArgV0Object(VM& vm, Value& result) : _vm(vm), Result(result) {}
    ~UnboxArgV0Object()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    SPtr<T> r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_text { 
class TextSnapshot : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Stage : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580a80)(SPtr<Instances::fl_text::TextSnapshot>& result);

// src: PC_PDB_2019 0x14223ad80
template <>
void ThunkFunc0<Instances::fl_display::Stage, 35, SPtr<Instances::fl_text::TextSnapshot> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_text::TextSnapshot> args(vm, result);
    (obj->*DAT_146580a80)(args.r);
}
}   // namespace f4m_14223ad80

// @f4 0x14223ae50
namespace f4m_14223ae50 {
// src: PC_PDB_2019 0x14223ae50

extern "C" {
    void FUN_14207dae0(void const*);
    void FUN_14207db50(void const*);
    void FUN_1420c6890(void*);
    void FUN_1420c6b30(void*);

    extern void (*DAT_1465805c0)(void*, void*, const void*, const void*);
    extern int DAT_1465805c8;
}

namespace Scaleform {
namespace GFx {
namespace AS3 {

class StringManager;
class VM;

class Value {
public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint32_t pad04;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    void AddRef() const {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_14207db50(this);
            else
                FUN_14207dae0(this);
        }
    }

    void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }

    Value(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    ~Value() {
        Release();
    }

    void* GetObject() const {
        return (void*)value.v[0];
    }

    static const Value& GetNull();
    static const Value& GetUndefined();
};

class VM {
public:
    void* vtbl;
    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    char pad_0B[5];
    StringManager& StringManagerRef;
    char pad_18[0x90];
    bool HandleException;

    bool IsException() const {
        return HandleException;
    }

    StringManager& GetStringManager() {
        return StringManagerRef;
    }
};

template <typename T>
struct Clean {
    typedef T type;
};

template <typename T>
struct Clean<const T&> {
    typedef T type;
};

namespace Impl {
    template <class C, int M, int N, typename T>
    inline typename Clean<T>::type GetMethodDefArg(StringManager& sm);
}

template <typename A0>
struct DefArgs1 {
    inline DefArgs1(A0 a0) : _0(a0) {}
    typename Clean<A0>::type _0;
};

template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0> {
    inline DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) {}
    typename Clean<A1>::type _1;
};

template <typename R>
class UnboxArgV0 {
public:
    inline UnboxArgV0(VM& vm, Value& result) : Vm(vm), r(result) {}
    VM& Vm;
    Value& r;
};

template <typename R, typename A0>
class UnboxArgV1 : public UnboxArgV0<R> {
public:
    inline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(vm, result), a0(argc > 0 ? argv[0] : da._0) {}
    const Value& a0;
};

template <typename R, typename A0, typename A1>
class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    inline UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, da), a1(argc > 1 ? argv[1] : da._1) {}
    const Value& a1;
};

struct ThunkInfo;

namespace Instances {
    namespace fl_display {
        class MovieClip;
    }
}

namespace Impl {
    template <>
    inline Value GetMethodDefArg<Instances::fl_display::MovieClip, 14, 0, const Value&>(StringManager&) {
        return Value::GetUndefined();
    }

    template <>
    inline Value GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value&>(StringManager&) {
        return Value::GetNull();
    }
}

template <typename T, int N, typename R, typename A0, typename A1>
struct ThunkFunc2 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_display::MovieClip, 14, const Value, const Value&, const Value&>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    void* _this = obj.GetObject();
    StringManager& sm = vm.GetStringManager();
    DefArgs2<const Value&, const Value&> def_ags(
        Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 0, const Value&>(sm),
        Impl::GetMethodDefArg<Instances::fl_display::MovieClip, 14, 1, const Value&>(sm)
    );
    UnboxArgV2<const Value, const Value&, const Value&> args(vm, result, argc, argv, def_ags);

    if (vm.IsException())
        return;

    char* target = (char*)_this + (intptr_t)(int)DAT_1465805c8;
    DAT_1465805c0(target, &args.r, &args.a0, &args.a1);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14223ae50
