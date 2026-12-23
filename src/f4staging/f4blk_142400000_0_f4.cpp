// src/f4staging/f4blk_142400000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424007c0
namespace f4m_1424007c0 {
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
extern void (Instances::fl_text::TextFormat::*DAT_1465934d0)(Value& result, Value& a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void FUN_1424007c0(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_text::TextFormat, 17, Value, Value&>::FUN_1424007c0(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_text::TextFormat* object = static_cast<Instances::fl_text::TextFormat*>(thisValue.GetObject());
    UnboxArgV1<Value, Value&> args;
    Value& a0 = args.Get(argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465934d0)(result, a0);
    }
}

}
}
}
}   // namespace f4m_1424007c0

// @f4 0x142400940
namespace f4m_142400940 {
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

            template <typename T0, typename T1>
            struct DefArgs2
            {
                DefArgs2(T0 a0, T1 a1) : _0(a0), _1(a1) {}

                ASString _0;
                ASString _1;
            };

            __forceinline void ReadArg(VM& vm, const Value& v, ASString& to)
            {
                if (v.IsNull())
                    to.SetNull();
                else
                    v.Convert2String(to);
            }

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

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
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

            template <class T>
            class SPtr
            {
            public:
                SPtr() : pObject(0) {}

                T* pObject;
            };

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

                namespace fl_external
                {
                    class ExtensionContext;
                }
            }

            // stand-in for the class object base
            class Class
            {
            public:
                void* unk00;
            };

            namespace Classes
            {
                namespace fl_external
                {
                    // stand-in for the second base
                    class ExtensionContextBase2
                    {
                    public:
                        void* unk00;
                    };

                    class ExtensionContext : public Class, public ExtensionContextBase2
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

// ExtensionContext class method 0 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Classes::fl_external::ExtensionContext, 0, Scaleform::GFx::AS3::SPtr<Scaleform::GFx::AS3::Instances::fl_external::ExtensionContext>, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod DAT_146593500;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::TMethod& ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::GetMethod()
            {
                return DAT_146593500;
            }

            // src: PC_PDB_2019 0x142400940
            template <typename T, int N, typename R, typename A0, typename A1>
            void ThunkFunc2<T, N, R, A0, A1>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                T* obj = static_cast<T*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs2<A0, A1> da(sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.r, args._0, args._1);
            }

            template void ThunkFunc2<Classes::fl_external::ExtensionContext, 0, SPtr<Instances::fl_external::ExtensionContext>, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
        }
    }
}
}   // namespace f4m_142400940

// @f4 0x142400a60
namespace f4m_142400a60 {
namespace Scaleform {
namespace GFx {

struct ASStringNode {
    uint8_t unk00[8];
    uint8_t* pManager;
    uint8_t unk10[8];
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
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    CheckResult Convert2String(ASString& result) const;
    void AssignUnsafe(const ASString& v);
};

struct StringManager_142400a60 {
    uint8_t unk00[0x40];
    ASStringNode EmptyNode;
};

struct VMInner_142400a60 {
    uint8_t unk00[0x208];
    StringManager_142400a60* StringMgr;
};

class VM {
public:
    uint8_t unk00[0x10];
    VMInner_142400a60* Inner;
    uint8_t unk18[0x90];
    bool ExceptionThrown;
};

struct ThunkInfo {};

namespace Classes {
namespace fl_external {
class ExtensionContext;
}
}

template <class C, unsigned int Idx, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform

struct MemberFnPtr_142400a60 {
    void (*fn)(void*, Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_142400a60 DAT_146593510;

struct ASStringEmpty_142400a60 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_142400a60(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_142400a60() { pNode->Release(); }
};

struct BoxArgRetStr_142400a60 {
    Scaleform::GFx::AS3::VM* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString r;

    BoxArgRetStr_142400a60(Scaleform::GFx::AS3::VM& v, Scaleform::GFx::AS3::Value& res)
        : vm(&v), result(&res), r(&vm->Inner->StringMgr->EmptyNode) {}
    ~BoxArgRetStr_142400a60() {
        if (!vm->ExceptionThrown) {
            result->AssignUnsafe(r);
        }
    }
};

struct UnboxArgStr_142400a60 : BoxArgRetStr_142400a60 {
    Scaleform::GFx::ASString a1;

    UnboxArgStr_142400a60(
        Scaleform::GFx::AS3::VM& v,
        Scaleform::GFx::AS3::Value& res,
        const Scaleform::GFx::ASString& def,
        unsigned int argc,
        const Scaleform::GFx::AS3::Value* argv)
        : BoxArgRetStr_142400a60(v, res), a1(def) {
        if (argc > 0) {
            uint32_t k = argv[0].Flags & 0x1fU;
            if (((k - 12U) <= 3U || k == 10U) && argv[0].ValLo == 0) {
                Scaleform::GFx::ASStringNode* nullNode = reinterpret_cast<Scaleform::GFx::ASStringNode*>(a1.pNode->pManager + 0x68);
                a1.AssignNode(nullNode);
            } else {
                argv[0].Convert2String(a1);
            }
        }
    }
};

namespace Scaleform {
namespace GFx {
namespace AS3 {

// src: PC_PDB_2019 0x142400a60
template <>
void ThunkFunc1<Classes::fl_external::ExtensionContext, 1, ASString, const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    void* pObj = reinterpret_cast<void*>(obj.ValLo);
    ASStringEmpty_142400a60 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArgStr_142400a60 args(vm, result, *reinterpret_cast<const ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(pObj) + DAT_146593510.adj;
        DAT_146593510.fn(self, args.r, args.a1);
    }
}

}  // namespace AS3
}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_142400a60

// @f4 0x142400e50
namespace f4m_142400e50 {
struct ASStringNode_142400e50;
extern void FUN_1421aca00(ASStringNode_142400e50* node);
struct CheckResult_142400e50 { bool result; };
struct Value_142400e50;
struct VM_142400e50;
struct ASString_142400e50;
extern CheckResult_142400e50* FUN_142087920(const Value_142400e50* val, CheckResult_142400e50* cr, ASString_142400e50& out);
extern const Value_142400e50& FUN_1420ae1d0();
extern void FUN_14207db50(const Value_142400e50* v);
extern void FUN_14207dae0(const Value_142400e50* v);
extern void FUN_1420c6b30(Value_142400e50* val);
extern void FUN_1420c6890(Value_142400e50* val);

struct ASStringManager_142400e50;
struct ASStringNode_142400e50 {
    uint64_t unk00;
    ASStringManager_142400e50* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_142400e50 {
    uint8_t unk00[0x40];
    ASStringNode_142400e50 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_142400e50 nullNode;
};

struct ASString_142400e50 {
    ASStringNode_142400e50* pNode;

    __forceinline ASString_142400e50(ASStringNode_142400e50* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_142400e50(ASStringNode_142400e50* n, int) : pNode(n) {
        ++pNode->refCount;
    }
    __forceinline ASString_142400e50(const ASString_142400e50& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_142400e50() {
        ASStringNode_142400e50* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_142400e50* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_142400e50* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct VU_142400e50 {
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
    __forceinline VU_142400e50() {}
};

struct Value_142400e50 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_142400e50 value;
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline Value_142400e50(const Value_142400e50& o)
        : flags(o.flags), bonus(o.bonus), value(o.value) {
        if ((int)(o.flags & 0x1Fu) > 9) {
            if (o.IsWeakRef()) {
                FUN_14207db50(&o);
            } else {
                FUN_14207dae0(&o);
            }
        }
    }
    __forceinline ~Value_142400e50() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct StringMgrHolder_142400e50 {
    uint8_t unk00[0x208];
    ASStringManager_142400e50* stringMgr;
};
struct VM_142400e50 {
    uint8_t unk00[0x10];
    StringMgrHolder_142400e50* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};
struct DefArgs_142400e50 {
    ASString_142400e50 d1;
    Value_142400e50 d2;
    __forceinline DefArgs_142400e50(const ASString_142400e50& p1, const Value_142400e50& p2) : d1(p1), d2(p2) {}
};

struct BaseA_142400e50 { uint64_t a; };
struct BaseB_142400e50 { uint64_t b; };
struct Target_142400e50 : BaseA_142400e50, BaseB_142400e50 {};

typedef void (Target_142400e50::*MethodPtr_142400e50)(Value_142400e50&, const ASString_142400e50&, const Value_142400e50&);
extern MethodPtr_142400e50 DAT_1465934a0;

struct UnboxBase_142400e50 {
    VM_142400e50* vm;
    Value_142400e50* result;
    __forceinline UnboxBase_142400e50(VM_142400e50& v, Value_142400e50& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_142400e50 : UnboxBase_142400e50 {
    ASString_142400e50 a1;

    __forceinline UnboxArgV1_142400e50(VM_142400e50& v, Value_142400e50& res, uint32_t argc, const Value_142400e50* argv, const DefArgs_142400e50& defs)
        : UnboxBase_142400e50(v, res), a1(defs.d1) {
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                a1.SetNull();
            } else {
                CheckResult_142400e50 cr;
                FUN_142087920(&argv[0], &cr, a1);
            }
        }
    }
};
struct UnboxArgV2_142400e50 : UnboxArgV1_142400e50 {
    const Value_142400e50* a2;

    __forceinline UnboxArgV2_142400e50(VM_142400e50& v, Value_142400e50& res, uint32_t argc, const Value_142400e50* argv, const DefArgs_142400e50& defs)
        : UnboxArgV1_142400e50(v, res, argc, argv, defs), a2(argc > 1 ? &argv[1] : &defs.d2) {
    }
};

struct ThunkInfo_142400e50 {};

struct ThunkFunc2_142400e50 {
    static void Func(const ThunkInfo_142400e50& ti, VM_142400e50& vm, const Value_142400e50& _this, Value_142400e50& result, uint32_t argc, const Value_142400e50* argv);
};

// src: PC_PDB_2019 0x142400e50
void ThunkFunc2_142400e50::Func(const ThunkInfo_142400e50& ti, VM_142400e50& vm, const Value_142400e50& _this, Value_142400e50& result, uint32_t argc, const Value_142400e50* argv) {
    Target_142400e50* obj = (Target_142400e50*)_this.value.vptr.p1;
    StringMgrHolder_142400e50& sm = *vm.strHolder;
    DefArgs_142400e50 defs(ASString_142400e50(&sm.stringMgr->emptyNode, 0), Value_142400e50(FUN_1420ae1d0()));
    UnboxArgV2_142400e50 args(vm, result, argc, argv, defs);
    if (!vm.handleException) {
        (obj->*DAT_1465934a0)(*args.result, args.a1, *args.a2);
    }
}
}   // namespace f4m_142400e50
