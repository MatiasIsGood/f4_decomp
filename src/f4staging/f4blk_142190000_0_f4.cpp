// src/f4staging/f4blk_142190000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142190210
namespace f4m_142190210 {
struct Value_142190210;
struct CheckResult_142190210 { bool result; };

extern const Value_142190210& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_142190210* v);
extern void FUN_14207dae0(const Value_142190210* v);
extern void FUN_1420c6b30(Value_142190210* v);
extern void FUN_1420c6890(Value_142190210* v);
extern CheckResult_142190210* FUN_142087060(const Value_142190210* val, CheckResult_142190210* cr, int32_t& out);

struct VU_142190210 {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU_142190210() {}
    __forceinline VU_142190210(int32_t v) : vint(v) {}
};

struct Value_142190210 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142190210 value;

    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_142190210(const Value_142190210& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_142190210() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_142190210(v);
    }
};

struct DefArgs_142190210 {
    Value_142190210 d1;
    int32_t d2;
    __forceinline DefArgs_142190210(const Value_142190210& a, int32_t b) : d1(a), d2(b) {}
};

struct VM_142190210 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_142190210 { uint64_t a; };
struct BaseB_142190210 { uint64_t b; };
struct Target_142190210 : BaseA_142190210, BaseB_142190210 {};
typedef void (Target_142190210::*MethodPtr_142190210)(int32_t&, const Value_142190210&, int32_t);
extern MethodPtr_142190210 DAT_14657db50;

struct UnboxBase_142190210 {
    VM_142190210* vm; Value_142190210* result; int32_t r;
    __forceinline UnboxBase_142190210(VM_142190210& v, Value_142190210& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_142190210() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1_142190210 : UnboxBase_142190210 {
    const Value_142190210* a1;
    __forceinline UnboxArgV1_142190210(VM_142190210& v, Value_142190210& res, uint32_t argc, const Value_142190210* argv, const Value_142190210& d1)
        : UnboxBase_142190210(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2_142190210 : UnboxArgV1_142190210 {
    int32_t a2;
    __forceinline UnboxArgV2_142190210(VM_142190210& v, Value_142190210& res, uint32_t argc, const Value_142190210* argv, const DefArgs_142190210& defs)
        : UnboxArgV1_142190210(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_142190210 cr;
            FUN_142087060(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo_142190210 {};
struct ThunkFunc2_142190210 {
    static void FUN_142190210(const ThunkInfo_142190210& ti, VM_142190210& vm, const Value_142190210& _this, Value_142190210& result, uint32_t argc, const Value_142190210* argv);
};
// src: PC_PDB_2019 0x142190210
void ThunkFunc2_142190210::FUN_142190210(const ThunkInfo_142190210& ti, VM_142190210& vm, const Value_142190210& _this, Value_142190210& result, uint32_t argc, const Value_142190210* argv) {
    Target_142190210* obj = (Target_142190210*)_this.value.vptr.p1;
    DefArgs_142190210 defs(Value_142190210(FUN_1420ae1d0()), 0);
    UnboxArgV2_142190210 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_14657db50)(args.r, *args.a1, args.a2);
    }
}
}   // namespace f4m_142190210

// @f4 0x1421903e0
namespace f4m_1421903e0 {
struct Value_1421903e0;
struct CheckResult_1421903e0 { bool result; };

extern const Value_1421903e0& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_1421903e0* v);
extern void FUN_14207dae0(const Value_1421903e0* v);
extern void FUN_1420c6b30(Value_1421903e0* v);
extern void FUN_1420c6890(Value_1421903e0* v);
extern CheckResult_1421903e0* FUN_142087060(const Value_1421903e0* val, CheckResult_1421903e0* cr, int32_t& out);

struct VU_1421903e0 {
    union {
        int32_t vint;
        struct { void* p1; void* p2; } vptr;
    };
    __forceinline VU_1421903e0() {}
    __forceinline VU_1421903e0(int32_t v) : vint(v) {}
};

struct Value_1421903e0 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1421903e0 value;

    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_1421903e0(const Value_1421903e0& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_1421903e0() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    __forceinline void AssignUnsafe(int32_t v) {
        flags = (flags & ~0x1Fu) | 2u;
        value = VU_1421903e0(v);
    }
};

struct DefArgs_1421903e0 {
    Value_1421903e0 d1;
    int32_t d2;
    __forceinline DefArgs_1421903e0(const Value_1421903e0& a, int32_t b) : d1(a), d2(b) {}
};

struct VM_1421903e0 { uint8_t unk00[0xA8]; bool handleException; };
struct BaseA_1421903e0 { uint64_t a; };
struct BaseB_1421903e0 { uint64_t b; };
struct Target_1421903e0 : BaseA_1421903e0, BaseB_1421903e0 {};
typedef void (Target_1421903e0::*MethodPtr_1421903e0)(int32_t&, const Value_1421903e0&, int32_t);
extern MethodPtr_1421903e0 DAT_14657db60;

struct UnboxBase_1421903e0 {
    VM_1421903e0* vm; Value_1421903e0* result; int32_t r;
    __forceinline UnboxBase_1421903e0(VM_1421903e0& v, Value_1421903e0& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1421903e0() {
        if (!vm->handleException) { result->AssignUnsafe(r); }
    }
};
struct UnboxArgV1_1421903e0 : UnboxBase_1421903e0 {
    const Value_1421903e0* a1;
    __forceinline UnboxArgV1_1421903e0(VM_1421903e0& v, Value_1421903e0& res, uint32_t argc, const Value_1421903e0* argv, const Value_1421903e0& d1)
        : UnboxBase_1421903e0(v, res), a1(argc > 0 ? &argv[0] : &d1) {}
};
struct UnboxArgV2_1421903e0 : UnboxArgV1_1421903e0 {
    int32_t a2;
    __forceinline UnboxArgV2_1421903e0(VM_1421903e0& v, Value_1421903e0& res, uint32_t argc, const Value_1421903e0* argv, const DefArgs_1421903e0& defs)
        : UnboxArgV1_1421903e0(v, res, argc, argv, defs.d1), a2(defs.d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1421903e0 cr;
            FUN_142087060(&argv[1], &cr, a2);
        }
    }
};
struct ThunkInfo_1421903e0 {};
struct ThunkFunc2_1421903e0 {
    static void FUN_1421903e0(const ThunkInfo_1421903e0& ti, VM_1421903e0& vm, const Value_1421903e0& _this, Value_1421903e0& result, uint32_t argc, const Value_1421903e0* argv);
};
// src: PC_PDB_2019 0x1421903e0
void ThunkFunc2_1421903e0::FUN_1421903e0(const ThunkInfo_1421903e0& ti, VM_1421903e0& vm, const Value_1421903e0& _this, Value_1421903e0& result, uint32_t argc, const Value_1421903e0* argv) {
    Target_1421903e0* obj = (Target_1421903e0*)_this.value.vptr.p1;
    DefArgs_1421903e0 defs(Value_1421903e0(FUN_1420ae1d0()), 0x7FFFFFFF);
    UnboxArgV2_1421903e0 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_14657db60)(args.r, *args.a1, args.a2);
    }
}
}   // namespace f4m_1421903e0

// @f4 0x1421905b0
namespace f4m_1421905b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1421905b0 {
    union {
        bool VVal;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1421905b0() {}
    explicit VU_1421905b0(bool v) : VVal(v) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1421905b0 value;

    static const Value& GetNull();
    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetRet(bool v) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1421905b0(v);
    }

    Value(const Value& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                other.AddRefWeakRef();
            } else {
                other.AddRefInternal();
            }
        }
    }

    ~Value();
};

}
}
}

extern "C" void FUN_1420c6890(Scaleform::GFx::AS3::Value* self);

Scaleform::GFx::AS3::Value::~Value() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            ReleaseWeakRef();
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_1421905b0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1421905b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1421905b0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1421905b0 DAT_14657db70;

static inline Scaleform::GFx::AS3::Value GetDef1_1421905b0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline Scaleform::GFx::AS3::Value GetDef2_1421905b0() {
    return Scaleform::GFx::AS3::Value::GetNull();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1421905b0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1421905b0 {
    VM_1421905b0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1421905b0(VM_1421905b0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1421905b0() {
        if (!vm->ExceptionThrown) {
            result->SetRet(arg);
        }
    }
};

struct UnboxArgV2_1421905b0 : public UnboxArgV0_1421905b0 {
    const Scaleform::GFx::AS3::Value* v1;
    const Scaleform::GFx::AS3::Value* v2;

    UnboxArgV2_1421905b0(VM_1421905b0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& d1, const Scaleform::GFx::AS3::Value& d2)
        : UnboxArgV0_1421905b0(vm, r), v1(argc > 0 ? &argv[0] : &d1), v2(argc > 1 ? &argv[1] : &d2) {}
};

struct DefPair_1421905b0 {
    Scaleform::GFx::AS3::Value d1;
    Scaleform::GFx::AS3::Value d2;
    DefPair_1421905b0(const Scaleform::GFx::AS3::Value& a1, const Scaleform::GFx::AS3::Value& a2) : d1(a1), d2(a2) {}
};

// src: PC_PDB_2019 0x1421905b0
void FUN_1421905b0(
    const void*,
    VM_1421905b0& vm,
    const ThunkInfo_1421905b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    DefPair_1421905b0 defs(PassRef_1421905b0(GetDef1_1421905b0()), PassRef_1421905b0(GetDef2_1421905b0()));
    UnboxArgV2_1421905b0 args(vm, result, argc, argv, defs.d1, defs.d2);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_14657db70.adj;
        DAT_14657db70.fn(self, args.arg, *args.v1, *args.v2);
    }
}
}   // namespace f4m_1421905b0

// @f4 0x142190b40
namespace f4m_142190b40 {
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

            class Class;
        }
    }
}

// Class's type description
extern "C" const Scaleform::GFx::AS3::TypeInfo DAT_142ebcd38;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            __forceinline void ReadArg(VM& vm, const Value& v, Class*& to)
            {
                Value r;
                Impl::CoerceInternal(vm, DAT_142ebcd38, r, v);
                to = static_cast<Class*>(r.GetObject());
            }

            template <typename T>
            inline typename Clean<T>::type DefaultValue(StringManager& sm);

            template <>
            inline ASString DefaultValue<const ASString&>(StringManager& sm)
            {
                return sm.CreateEmptyString();
            }

            template <>
            inline Class* DefaultValue<Class*>(StringManager&)
            {
                return 0;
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

            struct ThunkInfo;

            namespace Instances
            {
                namespace fl_events
                {
                    // stand-in for the dispatcher base
                    class EventDispatcher
                    {
                    public:
                        void* unk00;
                    };
                }

                namespace fl
                {
                    // stand-in for the second base
                    class GlobalObjectBase2
                    {
                    public:
                        void* unk00;
                    };

                    class GlobalObjectCPP : public fl_events::EventDispatcher, public GlobalObjectBase2
                    {
                    };
                }
            }

            template <typename T, int N, typename R, typename A0, typename A1>
            struct ThunkFunc2
            {
                typedef void (T::*TMethod)(R&, A0, A1);

                static const TMethod& GetMethod();
                static void Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
            };

        }
    }
}

// GlobalObjectCPP's method 75 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl::GlobalObjectCPP, 75, const Scaleform::GFx::AS3::Value, const Scaleform::GFx::ASString&, Scaleform::GFx::AS3::Class*>::TMethod DAT_14657e350;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Instances::fl::GlobalObjectCPP, 75, const Value, const ASString&, Class*>::TMethod& ThunkFunc2<Instances::fl::GlobalObjectCPP, 75, const Value, const ASString&, Class*>::GetMethod()
            {
                return DAT_14657e350;
            }

            // src: PC_PDB_2019 0x142190b40
            template <typename T, int N, typename R, typename A0, typename A1>
            void ThunkFunc2<T, N, R, A0, A1>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                T* obj = static_cast<T*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs2<A0, A1> da(DefaultValue<A0>(sm), DefaultValue<A1>(sm));
                UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1);
            }

            template void ThunkFunc2<Instances::fl::GlobalObjectCPP, 75, const Value, const ASString&, Class*>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
        }
    }
}
}   // namespace f4m_142190b40

// @f4 0x142190ef0
namespace f4m_142190ef0 {
extern "C" {
    void FUN_14207dae0(const void* self);
    void FUN_14207db50(const void* self);
    const void* FUN_1420ae1d0() throw();
    void FUN_1420c6890(void* self);
    void FUN_1420c6b30(void* self);
    extern int DAT_14657ddb8;
    typedef void (*MethodFunc)(void* self, void* result, const void* a0, const void* a1) throw();
    extern MethodFunc DAT_14657ddb0;
}

namespace Scaleform {
    namespace GFx {
        namespace AS3 {
            struct ThunkInfo;
            class StringManager;
            class VM {
            public:
                char pad[16];
                StringManager& StringManagerRef;
                char pad2[144];
                bool HandleException;
                StringManager& GetStringManager() throw() { return StringManagerRef; }
            };

            class Value {
            public:
                unsigned int Flags;
                void* Bonus;
                struct VU {
                    void* v[2];
                } value;

                bool IsWeakRef() const throw() {
                    return (Flags >> 9) & 1;
                }

                void AddRef() const throw() {
                    if ((int)(Flags & 0x1F) > 9) {
                        if (IsWeakRef())
                            FUN_14207db50(this);
                        else
                            FUN_14207dae0(this);
                    }
                }

                void Release() throw() {
                    if ((int)(Flags & 0x1F) > 9) {
                        if (IsWeakRef())
                            FUN_1420c6b30(this);
                        else
                            FUN_1420c6890(this);
                    }
                }

                Value(const Value& other) throw() {
                    Flags = other.Flags;
                    Bonus = other.Bonus;
                    value = other.value;
                    other.AddRef();
                }

                ~Value() throw() {
                    Release();
                }
            };

            namespace Instances {
                namespace fl {
                    class XML;
                }
            }

            template <class A1, class A2>
            struct DefArgs2 {
                Value a0;
                Value a1;

                DefArgs2(const Value& first, const Value& second) throw()
                    : a0(first), a1(second) {}
                ~DefArgs2() throw() {}
            };

            namespace Impl {
                template <class T, int N, int ArgNum, class ArgType>
                __forceinline Value GetMethodDefArg(StringManager&) throw() {
                    return *(const Value*)FUN_1420ae1d0();
                }
            }

            template <class T, int N, class R, class A1, class A2>
            struct ThunkFunc2 {
                static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
            };
        }
    }
}

// src: PC_PDB_2019 0x142190ef0
template <>
void Scaleform::GFx::AS3::ThunkFunc2<
    Scaleform::GFx::AS3::Instances::fl::XML,
    21,
    Scaleform::GFx::AS3::Value,
    const Scaleform::GFx::AS3::Value&,
    const Scaleform::GFx::AS3::Value&
>::Func(
    const Scaleform::GFx::AS3::ThunkInfo&,
    Scaleform::GFx::AS3::VM& vm,
    const Scaleform::GFx::AS3::Value& obj,
    Scaleform::GFx::AS3::Value& result,
    unsigned int argc,
    const Scaleform::GFx::AS3::Value* argv)
{
    char* const pThis = (char*)obj.value.v[0];
    const Scaleform::GFx::AS3::DefArgs2<const Scaleform::GFx::AS3::Value&, const Scaleform::GFx::AS3::Value&> def_ags(
        Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl::XML, 21, 0, const Scaleform::GFx::AS3::Value&>(vm.GetStringManager()),
        Scaleform::GFx::AS3::Impl::GetMethodDefArg<Scaleform::GFx::AS3::Instances::fl::XML, 21, 1, const Scaleform::GFx::AS3::Value&>(vm.GetStringManager())
    );

    const Scaleform::GFx::AS3::Value& a0 = (argc > 0) ? argv[0] : def_ags.a0;
    const Scaleform::GFx::AS3::Value& a1 = (argc > 1) ? argv[1] : def_ags.a1;

    if (!vm.HandleException) {
        DAT_14657ddb0(pThis + DAT_14657ddb8, &result, &a0, &a1);
    }
}
}   // namespace f4m_142190ef0
