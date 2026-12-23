// src/f4staging/f4blk_142230000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x142239090
namespace f4m_142239090 {
struct VU_142239090 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142239090(uint32_t u) : VUInt(u) {}
};

struct Value_142239090 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142239090 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142239090(u);
    }
};

struct VM_142239090 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142239090 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142239090 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142239090 DAT_146580570;

struct UnboxResult_142239090 {
    VM_142239090* vm;
    Value_142239090* result;
    uint32_t val;
    UnboxResult_142239090(VM_142239090& v, Value_142239090& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142239090() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142239090
void FUN_142239090(
    const void*,
    VM_142239090& vm,
    const ThunkInfo_142239090& ti,
    Value_142239090& result
) {
    UnboxResult_142239090 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580570.adj;
    DAT_146580570.fn(self, ur.val);
}
}   // namespace f4m_142239090

// @f4 0x142239100
namespace f4m_142239100 {
struct VU_142239100 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142239100(uint32_t u) : VUInt(u) {}
};

struct Value_142239100 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142239100 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142239100(u);
    }
};

struct VM_142239100 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142239100 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142239100 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142239100 DAT_1465804c0;

struct UnboxResult_142239100 {
    VM_142239100* vm;
    Value_142239100* result;
    uint32_t val;
    UnboxResult_142239100(VM_142239100& v, Value_142239100& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142239100() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142239100
void FUN_142239100(
    const void*,
    VM_142239100& vm,
    const ThunkInfo_142239100& ti,
    Value_142239100& result
) {
    UnboxResult_142239100 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_1465804c0.adj;
    DAT_1465804c0.fn(self, ur.val);
}
}   // namespace f4m_142239100

// @f4 0x142239170
namespace f4m_142239170 {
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
class DisplayObject : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Loader : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Loader::*DAT_1465802f0)(SPtr<Instances::fl_display::DisplayObject>& result);

// src: PC_PDB_2019 0x142239170
template <>
void ThunkFunc0<Instances::fl_display::Loader, 0, SPtr<Instances::fl_display::DisplayObject> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Loader* obj = static_cast<Instances::fl_display::Loader*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::DisplayObject> args(vm, result);
    (obj->*DAT_1465802f0)(args.r);
}
}   // namespace f4m_142239170

// @f4 0x142239220
namespace f4m_142239220 {
// src: PC_PDB_2019 0x142239220

double FUN_1421ae900();

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;

class VM {
public:
    uint8_t pad00[0xa8];
    bool HandleException;

    bool IsException() const { return HandleException; }
};

class Value {
public:
    struct VUType {
        union {
            double VNumber;
            struct {
                void* _1;
                void* _2;
            } VS;
        };

        VUType(double v) : VNumber(v) {}
    };

    enum KindType {
        kUndefined = 0,
        kBoolean = 1,
        kInt = 2,
        kUInt = 3,
        kNumber = 4
    };

    enum {
        kKindMask = 0x1f
    };

    unsigned long Flags;
    void* Bonus;
    VUType value;

    void* GetObject() const { return value.VS._1; }

    void SetKind(KindType k) {
        Flags = (Flags & ~kKindMask) | k;
    }

    void SetNumber(double v) {
        SetKind(kNumber);
        value = VUType(v);
    }
};

namespace Instances {
namespace fl_display {

struct DisplayObjectBaseA {
    virtual ~DisplayObjectBaseA();
};

struct DisplayObjectBaseB {
    virtual ~DisplayObjectBaseB();
};

class DisplayObject : public DisplayObjectBaseA, public DisplayObjectBaseB {
public:
};

} // namespace fl_display
} // namespace Instances

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern void (Scaleform::GFx::AS3::Instances::fl_display::DisplayObject::*const DAT_14657fd30)(double&);

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ResultProxy {
    VM& vm;
    Value& result;
    double value;

    ResultProxy(VM& v, Value& r) : vm(v), result(r), value(FUN_1421ae900()) {}
    ~ResultProxy() {
        if (!vm.IsException()) {
            result.SetNumber(value);
        }
    }
};

template <class T, int N, class R>
struct ThunkFunc0 {
    typedef void (T::*TMethod)(R&);

    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int, const Value*);
};

template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 29, double>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int,
    const Value*) {
    Instances::fl_display::DisplayObject* pThis = static_cast<Instances::fl_display::DisplayObject*>(obj.GetObject());
    ResultProxy r(vm, result);
    (pThis->*DAT_14657fd30)(r.value);
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142239220

// @f4 0x142239290
namespace f4m_142239290 {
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
            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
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
                ASString CreateConstString(const char* pstr) { return ASString(GetStringManager()->CreateConstStringNode(pstr, strlen(pstr), 0)); }
                ASStringManager* GetStringManager() const { return pStringManager; }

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
                namespace fl_vec
                {
                    class Vector_int;
                    class Vector_double;
                }
            }
        }
    }
}

// the argument classes' type descriptions
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee5440;
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ee5380;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <class T>
            struct TypeInfoOf;

            template <>
            struct TypeInfoOf<Instances::fl_vec::Vector_int>
            {
                static const TypeInfo& Get() { return DAT_142ee5440; }
            };

            template <>
            struct TypeInfoOf<Instances::fl_vec::Vector_double>
            {
                static const TypeInfo& Get() { return DAT_142ee5380; }
            };

            template <class T>
            __forceinline void ReadArg(VM& vm, const Value& v, T*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, TypeInfoOf<T>::Get(), r, v);
                to = static_cast<T*>(r.GetObject());
            }

            template <typename R>
            struct UnboxArgV0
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
                UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs3<T0, T1, T2>& da)
                    : UnboxArgV2<R, T0, T1>(vm, result, argc, argv, da)
                    , _2(da._2)
                {
                    if (!vm.IsException() && argc > 2)
                        ReadArg(vm, argv[2], _2);
                }

                typename Clean<T2>::type _2;
            };

            struct ThunkInfo;

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            // stand-in for the object base
            class Object
            {
            public:
                void* unk00;
            };

            namespace Instances
            {
                namespace fl_display
                {
                    // stand-in for the second base
                    class GraphicsBase2
                    {
                    public:
                        void* unk00;
                    };

                    class Graphics : public AS3::Object, public GraphicsBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1, typename A2>
            struct ThunkFunc3
            {
                typedef void (T::*TMethod)(R&, A0, A1, A2);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };
        }
    }
}

// Graphics method 7
extern "C" const Scaleform::GFx::AS3::ThunkFunc3<Scaleform::GFx::AS3::Instances::fl_display::Graphics, 7, const Scaleform::GFx::AS3::Value, Scaleform::GFx::AS3::Instances::fl_vec::Vector_int*, Scaleform::GFx::AS3::Instances::fl_vec::Vector_double*, const Scaleform::GFx::ASString&>::TMethod DAT_146580120;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc3<Instances::fl_display::Graphics, 7, const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*, const ASString&>::TMethod& ThunkFunc3<Instances::fl_display::Graphics, 7, const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*, const ASString&>::GetMethod()
            {
                return DAT_146580120;
            }

            // src: PC_PDB_2019 0x142239290
            template <>
            void ThunkFunc3<Instances::fl_display::Graphics, 7, const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                Instances::fl_display::Graphics* obj = static_cast<Instances::fl_display::Graphics*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs3<Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*, const ASString&> da(0, 0, sm.CreateConstString("evenOdd"));
                UnboxArgV3<const Value, Instances::fl_vec::Vector_int*, Instances::fl_vec::Vector_double*, const ASString&> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1, args._2);
            }
        }
    }
}
}   // namespace f4m_142239290

// @f4 0x142239400
namespace f4m_142239400 {
struct VU_142239400 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_142239400(uint32_t u) : VUInt(u) {}
};

struct Value_142239400 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_142239400 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe2U) | 2U;
        value = VU_142239400(u);
    }
};

struct VM_142239400 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_142239400 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_142239400 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_142239400 DAT_146580a40;

struct UnboxResult_142239400 {
    VM_142239400* vm;
    Value_142239400* result;
    uint32_t val;
    UnboxResult_142239400(VM_142239400& v, Value_142239400& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_142239400() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x142239400
void FUN_142239400(
    const void*,
    VM_142239400& vm,
    const ThunkInfo_142239400& ti,
    Value_142239400& result
) {
    UnboxResult_142239400 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580a40.adj;
    DAT_146580a40.fn(self, ur.val);
}
}   // namespace f4m_142239400

// @f4 0x142239470
namespace f4m_142239470 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a string through its out-parameter
// and, unless the call raised an exception, stores the string in the result value.

namespace Scaleform { namespace GFx {

class ASStringNode
{
public:
    void AddRef() { ++RefCount; }
    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void ReleaseNode();

    const char* pData;
    void* pManager;
    ASStringNode* pNextAlloc;
    unsigned RefCount;
};

class ASStringManager
{
public:
    void* vtable;
    unsigned char unk008[0x38];
    ASStringNode EmptyStringNode;
};

class ASString
{
public:
    explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
    ASString(const ASString& other) : pNode(other.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }

    ASStringNode* pNode;
};

namespace AS3 {

struct ThunkInfo;

class StringManager
{
public:
    ASString CreateEmptyString() { return ASString(&pStringManager->EmptyStringNode); }

    unsigned char unk000[0x208];
    ASStringManager* pStringManager;
};

class VM
{
public:
    bool IsException() const { return exceptionRaised; }
    StringManager& GetStringManager() const { return *pStringManager; }

    void* vtable;
    void* unk008;
    StringManager* pStringManager;
    unsigned char unk018[0x90];
    bool exceptionRaised;
};

class Value
{
public:
    void* GetObject() const { return value; }
    void AssignUnsafe(const ASString& v);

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

// Holds the native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
struct UnboxArgV0String
{
    UnboxArgV0String(VM& vm, Value& result) : _vm(vm), Result(result), r(_vm.GetStringManager().CreateEmptyString()) {}
    ~UnboxArgV0String()
    {
        if (!_vm.IsException())
            Result.AssignUnsafe(r);
    }

    VM& _vm;
    Value& Result;
    ASString r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Bitmap : public Object
{
};
}}

}}}

using namespace Scaleform::GFx;
using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Bitmap::*DAT_14657f8f0)(ASString& result);

// src: PC_PDB_2019 0x142239470
template <>
void ThunkFunc0<Instances::fl_display::Bitmap, 2, ASString>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                       unsigned argc, const Value* argv)
{
    Instances::fl_display::Bitmap* obj = static_cast<Instances::fl_display::Bitmap*>(_this.GetObject());
    UnboxArgV0String args(vm, result);
    (obj->*DAT_14657f8f0)(args.r);
}
}   // namespace f4m_142239470

// @f4 0x1422394e0
namespace f4m_1422394e0 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_display {
class Stage;
} // namespace fl_display
} // namespace ClassTraits

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed87d0;
extern void* DAT_142edc2b0[];
extern void* DAT_142edc230[];
extern void* DAT_142edc310[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of Stage.
class Stage : public InstanceTraits::fl_events::EventDispatcher {
public:
    Stage(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edc230;
        traitsType = 27;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of Stage.
class Stage : public Class {
public:
    Stage(ClassTraits::Traits& traits) : Class(traits)
    {
        vtable = DAT_142edc310;
    }
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of Stage.
class Stage : public ClassTraits::fl_events::EventDispatcher {
public:
    Stage(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142edc2b0;
        traitsType = 27;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Stage.  src: PC_PDB_2019 0x1422394e0
Pickable<Traits> Stage::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Stage(vm, DAT_142ed87d0));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::Stage(vm, DAT_142ed87d0));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::Stage(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1422394e0

// @f4 0x142239600
namespace f4m_142239600 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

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
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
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
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class MovieClip : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::MovieClip::*DAT_146580580)(bool& result);

// src: PC_PDB_2019 0x142239600
template <>
void ThunkFunc0<Instances::fl_display::MovieClip, 10, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::MovieClip*>(_this.GetObject())->*DAT_146580580)(args.r);
}
}   // namespace f4m_142239600

// @f4 0x142239740
namespace f4m_142239740 {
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
class LoaderInfo : public AS3::Instances::fl::Object
{
};
}}

namespace Instances { namespace fl_display { 
class Loader : public AS3::Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Loader::*DAT_146580300)(SPtr<Instances::fl_display::LoaderInfo>& result);

// src: PC_PDB_2019 0x142239740
template <>
void ThunkFunc0<Instances::fl_display::Loader, 1, SPtr<Instances::fl_display::LoaderInfo> >::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                        unsigned argc, const Value* argv)
{
    Instances::fl_display::Loader* obj = static_cast<Instances::fl_display::Loader*>(_this.GetObject());
    UnboxArgV0Object<Instances::fl_display::LoaderInfo> args(vm, result);
    (obj->*DAT_146580300)(args.r);
}
}   // namespace f4m_142239740

// @f4 0x142239a60
namespace f4m_142239a60 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x142239a60)

namespace Scaleform {
namespace GFx {
struct ASStringNode {
    uint64_t f0;
    uint8_t* pManager;
    uint64_t f10;
    uint32_t RefCount;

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

    explicit ASString(ASStringNode* n) : pNode(n) { pNode->AddRef(); }
    ASString(const ASString& o) : pNode(o.pNode) { pNode->AddRef(); }
    ~ASString() { pNode->Release(); }
    void AssignNode(ASStringNode* n) {
        n->AddRef();
        pNode->Release();
        pNode = n;
    }
};

namespace AS3 {
class CheckResult {
public:
    bool Result;
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;
    uint32_t FlagsHi;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
};
}
}
}

struct StringManager_142239a60 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_142239a60 {
    uint64_t f0[65];
    StringManager_142239a60* StringMgr;
};
struct VM_142239a60 {
    uint64_t f0[2];
    VMInner_142239a60* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_142239a60 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_142239a60 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142239a60 DAT_14657f900;

struct UnboxArg_142239a60 {
    VM_142239a60* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_142239a60(VM_142239a60& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
        : vm(&v), result(&r), arg(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1f;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(arg.pNode->pManager + 0x68);
                arg.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(arg);
            }
        }
    }
};

struct ASStringEmpty_142239a60 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142239a60(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142239a60() { pNode->Release(); }
};

void FUN_142239a60(
    const void*,
    VM_142239a60& vm,
    const ThunkInfo_142239a60& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_142239a60 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_142239a60 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657f900.adj;
        DAT_14657f900.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_142239a60

// @f4 0x142239cd0
namespace f4m_142239cd0 {
extern void (*DAT_14657fd50)(void* self, void* out);
extern int DAT_14657fd58;

namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int N>
class RefCountBaseGC
{
    template <class T> friend class SPtr;
    void ReleaseInternal() const throw();
    char pad[0x20];
public:
    uint32_t RefCount;
};

template <class T>
class SPtr
{
public:
    SPtr() throw() : pObject(0) {}
    SPtr(const SPtr& o) throw() : pObject(o.pObject)
    {
        if (pObject)
        {
            pObject->RefCount = pObject->RefCount + 1;
            pObject->RefCount &= 0x8FBFFFFF;
        }
    }
    ~SPtr() throw()
    {
        T* p = pObject;
        if (p && !((uintptr_t)p & 1) && (p->RefCount & 0x3FFFFF))
        {
            p->RefCount = p->RefCount - 1;
            p->ReleaseInternal();
        }
    }
    T* pObject;
};

namespace Instances {
namespace fl_geom {
class Rectangle : public RefCountBaseGC<328>
{
};
}
namespace fl_display {
class DisplayObject
{
};
}
}

struct ThunkInfo
{
    char data[0x30];
};

class VM
{
public:
    char pad[0xa8];
    bool HandleException;
};

class Value
{
public:
    void FUN_142081560(Instances::fl_geom::Rectangle* apObj) throw();
    uint32_t Flags;
    char pad[4];
    void* Bonus;
    void* object;
    char pad2[8];
};

template <class Obj, int N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args);
};

}
}
}

using namespace Scaleform::GFx::AS3;

struct UnboxArgV0_Rect
{
    UnboxArgV0_Rect(VM& v, Value& res) throw() : vm(&v), result(&res) {}
    VM* vm;
    Value* result;
    SPtr<Instances::fl_geom::Rectangle> r;
};

// src: PC_PDB_2019 0x142239cd0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 31, SPtr<Instances::fl_geom::Rectangle> >::Func(const ThunkInfo& unused, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* args)
{
    UnboxArgV0_Rect a(vm, result);
    DAT_14657fd50((char*)obj.object + DAT_14657fd58, &a.r);
    if (!a.vm->HandleException)
    {
        Value* res = a.result;
        SPtr<Instances::fl_geom::Rectangle> tmp(a.r);
        res->FUN_142081560(tmp.pObject);
    }
}
}   // namespace f4m_142239cd0

// @f4 0x142239d80
namespace f4m_142239d80 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_display {
class Shape;
} // namespace fl_display
} // namespace ClassTraits

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed8aa0;
extern void* DAT_142ede320[];
extern void* DAT_142ede2a0[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of Shape.
class Shape : public InstanceTraits::fl_events::EventDispatcher {
public:
    Shape(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ede2a0;
        traitsType = 17;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of Shape.
class Shape : public Class {
public:
    Shape(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of Shape.
class Shape : public ClassTraits::fl_events::EventDispatcher {
public:
    Shape(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142ede320;
        traitsType = 17;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Shape.  src: PC_PDB_2019 0x142239d80
Pickable<Traits> Shape::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Shape(vm, DAT_142ed8aa0));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::Shape(vm, DAT_142ed8aa0));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::Shape(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142239d80

// @f4 0x142239e70
namespace f4m_142239e70 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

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
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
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
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Stage : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580a60)(bool& result);

// src: PC_PDB_2019 0x142239e70
template <>
void ThunkFunc0<Instances::fl_display::Stage, 33, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::Stage*>(_this.GetObject())->*DAT_146580a60)(args.r);
}
}   // namespace f4m_142239e70

// @f4 0x142239ee0
namespace f4m_142239ee0 {
// Scaleform GFx AS3 method thunk: calls a native method that returns a bool through its out-parameter
// and, unless the call raised an exception, stores the bool in the result value.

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
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
    };

    void* GetObject() const { return value.VObj; }

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }

    void SetBool(bool v)
    {
        SetKind(kBoolean);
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
struct UnboxArgV0Bool
{
    UnboxArgV0Bool(VM& vm, Value& result) : _vm(vm), Result(result), r(false) {}
    ~UnboxArgV0Bool()
    {
        if (!_vm.IsException())
            Result.SetBool(r);
    }

    VM& _vm;
    Value& Result;
    bool r;
};

// The native-method thunk for method N of T, returning R.
template <class T, size_t N, class R>
struct ThunkFunc0
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

namespace Instances { namespace fl_display { 
class Bitmap : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Bitmap::*DAT_14657f910)(bool& result);

// src: PC_PDB_2019 0x142239ee0
template <>
void ThunkFunc0<Instances::fl_display::Bitmap, 4, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Instances::fl_display::Bitmap*>(_this.GetObject())->*DAT_14657f910)(args.r);
}
}   // namespace f4m_142239ee0

// @f4 0x142239f70
namespace f4m_142239f70 {
namespace Scaleform {

struct AllocInfo;

// The engine's memory heap interface (only the slots this function reaches are named).
class MemoryHeap {
public:
    virtual ~MemoryHeap();
    virtual void CreateArena(size_t arena, void* sysAlloc);
    virtual void DestroyArena(size_t arena);
    virtual bool ArenaIsEmpty(size_t arena);
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc);
    virtual void SetLimitHandler(void* handler);
    virtual void SetLimit(size_t newLimit);
    virtual void AddRef();
    virtual void Release();
    virtual void* Alloc(size_t size, const AllocInfo* info);
    virtual void* Alloc(size_t size, size_t align, const AllocInfo* info);
};

// Holds a newly created object until something takes ownership of it.
template <class T>
class Pickable {
public:
    explicit Pickable(T* p) : pV(p) {}
    T* operator->() const { return pV; }

    T* pV;
};

namespace GFx {
namespace AS3 {

struct ClassInfo;
class StringManager;
class FlashUI;

class VM {
public:
    virtual ~VM();
    MemoryHeap* GetMemoryHeap() const { return MHeap; }

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    StringManager* StringManagerRef;
    void* GC;
    FlashUI* UI;
    int InInitializer;
    MemoryHeap* MHeap;
};

// Objects allocated in the virtual machine's heap.
struct HeapObject {
    static void* operator new(size_t size, MemoryHeap* heap) { return heap->Alloc(size, static_cast<const AllocInfo*>(0)); }
    static void operator delete(void*, MemoryHeap*) {}
};

// Common part of class and instance traits.
class Traits : public HeapObject {
public:
    void** vtable;
    uint8_t traitsData[0x68];
    uint64_t traitsFlags;
    int traitsType;
};

namespace InstanceTraits {
class Traits : public AS3::Traits {};
} // namespace InstanceTraits

namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    Traits(VM& vm, const ClassInfo& ci);
    void SetInstanceTraits(Pickable<InstanceTraits::Traits> itr);
};
} // namespace ClassTraits

class Class : public HeapObject {
public:
    Class(ClassTraits::Traits& traits);

    void** vtable;
    uint8_t classData[0x48];
};

namespace ClassTraits {
namespace fl_display {
class Sprite;
} // namespace fl_display
} // namespace ClassTraits

namespace ClassTraits {
namespace fl_events {
class EventDispatcher : public ClassTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace ClassTraits

namespace InstanceTraits {
namespace fl_events {
class EventDispatcher : public InstanceTraits::Traits {
public:
    EventDispatcher(VM& vm, const ClassInfo& ci);
};
} // namespace fl_events
} // namespace InstanceTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform

extern const Scaleform::GFx::AS3::ClassInfo DAT_142ed8020;
extern void* DAT_142eddd00[];
extern void* DAT_142eddc80[];

namespace Scaleform {
namespace GFx {
namespace AS3 {

namespace InstanceTraits {
namespace fl_display {
// The instance traits of Sprite.
class Sprite : public InstanceTraits::fl_events::EventDispatcher {
public:
    Sprite(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142eddc80;
        traitsType = 25;
    }

    uint8_t instanceData[0x70];
};
} // namespace fl_display
} // namespace InstanceTraits

namespace Classes {
namespace fl_display {
// The class object of Sprite.
class Sprite : public Class {
public:
    Sprite(ClassTraits::Traits& traits) : Class(traits) {}
};
} // namespace fl_display
} // namespace Classes

namespace ClassTraits {
namespace fl_display {
// The class traits of Sprite.
class Sprite : public ClassTraits::fl_events::EventDispatcher {
public:
    Sprite(VM& vm, const ClassInfo& ci) : EventDispatcher(vm, ci)
    {
        vtable = DAT_142eddd00;
        traitsType = 25;
    }
    static Pickable<Traits> MakeClassTraits(VM& vm);

    uint8_t classTraitsData[0x50];
};

// Creates the class traits, instance traits and class object of Sprite.  src: PC_PDB_2019 0x142239f70
Pickable<Traits> Sprite::MakeClassTraits(VM& vm)
{
    MemoryHeap* mh = vm.GetMemoryHeap();
    Pickable<Traits> ctr(new (mh) Sprite(vm, DAT_142ed8020));
    Pickable<InstanceTraits::Traits> itr(new (mh) InstanceTraits::fl_display::Sprite(vm, DAT_142ed8020));
    ctr->SetInstanceTraits(itr);
    new (mh) Classes::fl_display::Sprite(*ctr.pV);
    return ctr;
}
} // namespace fl_display
} // namespace ClassTraits

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_142239f70
