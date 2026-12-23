// src/f4staging/f4blk_142290000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14229d120
namespace f4m_14229d120 {
// Scaleform GFx AS3 method thunk: converts the arguments to the native method's parameter types, stopping at
// the first exception, and unless one was raised calls the native method, which writes the result value itself.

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

class CheckResult
{
public:
    CheckResult(bool result) : Result(result) {}

    bool Result;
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
        kNamespace = 9,
        kKindMask = 0x1f
    };

    union VU
    {
        bool VBool;
        long VInt;
        unsigned long VUInt;
        double VNumber;
        void* VObj;
        struct
        {
            void* first;
            void* second;
        } VPair;

        VU() {}
        explicit VU(bool v) { VBool = v; }
        explicit VU(long v) { VInt = v; }
        explicit VU(unsigned long v) { VUInt = v; }
        explicit VU(double v) { VNumber = v; }
    };

    void SetKind(KindType kind) { Flags = (Flags & ~kKindMask) | kind; }
    void SetBool(bool v) { SetKind(kBoolean); value2 = VU(v); }
    void SetInt32(long v) { SetKind(kInt); value2 = VU(v); }
    void SetUInt32(unsigned long v) { SetKind(kUInt); value2 = VU(v); }
    void SetNumber(double v) { SetKind(kNumber); value2 = VU(v); }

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
    void* GetObject() const { return value2.VObj; }

    bool Convert2Boolean() const;
    CheckResult Convert2Int32(long& result) const;
    CheckResult Convert2UInt32(unsigned long& result) const;
    CheckResult Convert2Number(double& result) const;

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
    VU value2;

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

// The type information of an AS3 class, for coercing values to it.
template <class T>
struct ClassTypeInfo;

inline void Coerce(VM& vm, const Value& v, long& result) { v.Convert2Int32(result); }
inline void Coerce(VM& vm, const Value& v, unsigned long& result) { v.Convert2UInt32(result); }
inline void Coerce(VM& vm, const Value& v, double& result) { v.Convert2Number(result); }
inline void Coerce(VM& vm, const Value& v, bool& result) { result = v.Convert2Boolean(); }

template <class T>
inline void Coerce(VM& vm, const Value& v, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ClassTypeInfo<T>::Get(), coerced, v);
    result = static_cast<T*>(coerced.GetObject());
}

template <class T>
inline T DefaultArg() { return T(); }

// Converted arguments of a native method that writes its result value directly.
template <class A0>
struct UnboxArgV1
{
    UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv) : _vm(vm), Result(result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    VM& _vm;
    Value& Result;
    A0 a0;
};

template <class A0, class A1>
struct UnboxArgV2 : UnboxArgV1<A0>
{
    UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV1<A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class A0, class A1, class A2>
struct UnboxArgV3 : UnboxArgV2<A0, A1>
{
    UnboxArgV3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV2<A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

template <class A0, class A1, class A2, class A3>
struct UnboxArgV4 : UnboxArgV3<A0, A1, A2>
{
    UnboxArgV4(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgV3<A0, A1, A2>(vm, result, argc, argv), a3(DefaultArg<A3>())
    {
        if (!vm.IsException() && argc > 3)
            Coerce(vm, argv[3], a3);
    }

    A3 a3;
};

template <class T, size_t N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2>
struct ThunkFunc3
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

template <class T, size_t N, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
};

double FUN_1421ae900();

inline void ReturnValue(Value& result, bool v) { result.SetBool(v); }
inline void ReturnValue(Value& result, long v) { result.SetInt32(v); }
inline void ReturnValue(Value& result, unsigned long v) { result.SetUInt32(v); }
inline void ReturnValue(Value& result, double v) { result.SetNumber(v); }

template <class R>
inline R DefaultResult() { return R(); }
template <>
inline double DefaultResult<double>() { return FUN_1421ae900(); }

// Holds a native method's return slot; on scope exit, the value goes to the AS3 result unless the call
// raised an exception.
template <class R>
struct UnboxArgR0
{
    UnboxArgR0(VM& vm, Value& result) : _vm(vm), Result(result), r(DefaultResult<R>()) {}
    ~UnboxArgR0()
    {
        if (!_vm.IsException())
            ReturnValue(Result, r);
    }

    VM& _vm;
    Value& Result;
    R r;
};

template <class R, class A0>
struct UnboxArgR1 : UnboxArgR0<R>
{
    UnboxArgR1(VM& vm, Value& result, unsigned argc, const Value* argv) : UnboxArgR0<R>(vm, result), a0(DefaultArg<A0>())
    {
        if (argc > 0)
            Coerce(vm, argv[0], a0);
    }

    A0 a0;
};

template <class R, class A0, class A1>
struct UnboxArgR2 : UnboxArgR1<R, A0>
{
    UnboxArgR2(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR1<R, A0>(vm, result, argc, argv), a1(DefaultArg<A1>())
    {
        if (!vm.IsException() && argc > 1)
            Coerce(vm, argv[1], a1);
    }

    A1 a1;
};

template <class R, class A0, class A1, class A2>
struct UnboxArgR3 : UnboxArgR2<R, A0, A1>
{
    UnboxArgR3(VM& vm, Value& result, unsigned argc, const Value* argv)
        : UnboxArgR2<R, A0, A1>(vm, result, argc, argv), a2(DefaultArg<A2>())
    {
        if (!vm.IsException() && argc > 2)
            Coerce(vm, argv[2], a2);
    }

    A2 a2;
};

namespace Instances { namespace fl_utils { 
class ByteArray : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142ee1c10;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_utils::ByteArray>
{
    static const TypeInfo& Get() { return DAT_142ee1c10; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_utils::ByteArray::*DAT_146580da0)(Value& result, Instances::fl_utils::ByteArray* a0, unsigned long a1, unsigned long a2);

// src: PC_PDB_2019 0x14229d120
template <>
void ThunkFunc3<Instances::fl_utils::ByteArray, 31, const Value, Instances::fl_utils::ByteArray*, unsigned long, unsigned long>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_utils::ByteArray* obj = static_cast<Instances::fl_utils::ByteArray*>(_this.GetObject());
    UnboxArgV3<Instances::fl_utils::ByteArray*, unsigned long, unsigned long> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_146580da0)(args.Result, args.a0, args.a1, args.a2);
}
}   // namespace f4m_14229d120

// @f4 0x14229d250
namespace f4m_14229d250 {
struct VU_14229d250 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229d250(uint32_t u) : VUInt(u) {}
};

struct Value_14229d250 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229d250 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229d250(u);
    }
};

struct VM_14229d250 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229d250 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229d250 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229d250 DAT_146580e60;

struct UnboxResult_14229d250 {
    VM_14229d250* vm;
    Value_14229d250* result;
    uint32_t val;
    UnboxResult_14229d250(VM_14229d250& v, Value_14229d250& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229d250() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229d250
void FUN_14229d250(
    const void*,
    VM_14229d250& vm,
    const ThunkInfo_14229d250& ti,
    Value_14229d250& result
) {
    UnboxResult_14229d250 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580e60.adj;
    DAT_146580e60.fn(self, ur.val);
}
}   // namespace f4m_14229d250

// @f4 0x14229d350
namespace f4m_14229d350 {
struct ASStringNode_14229d350;
extern void FUN_1421aca00(ASStringNode_14229d350* node);
struct CheckResult_14229d350 { bool result; };
struct Value_14229d350;
struct ASString_14229d350;
extern CheckResult_14229d350* FUN_142087920(const Value_14229d350* val, CheckResult_14229d350* cr, ASString_14229d350& out);
extern void FUN_14229f850(void* unbox);

struct ASStringManager_14229d350;
struct ASStringNode_14229d350 {
    uint64_t unk00;
    ASStringManager_14229d350* pManager;
    uint64_t unk10;
    uint32_t refCount;
};

struct ASStringManager_14229d350 {
    uint8_t unk00[0x40];
    ASStringNode_14229d350 emptyNode;
    uint8_t unk60[0x08];
    ASStringNode_14229d350 nullNode;
};

struct ASString_14229d350 {
    ASStringNode_14229d350* pNode;

    __forceinline ASString_14229d350(ASStringNode_14229d350* n) : pNode(n) {
        if (++pNode->refCount == 0) {
            FUN_1421aca00(pNode);
        }
    }
    __forceinline ASString_14229d350(const ASString_14229d350& o) : pNode(o.pNode) {
        ++pNode->refCount;
    }
    __forceinline ~ASString_14229d350() {
        ASStringNode_14229d350* n = pNode;
        if (--n->refCount == 0) {
            FUN_1421aca00(n);
        }
    }
    __forceinline void SetNull() {
        ASStringNode_14229d350* nn = &pNode->pManager->nullNode;
        ++nn->refCount;
        ASStringNode_14229d350* old = pNode;
        if (--old->refCount == 0) {
            FUN_1421aca00(old);
        }
        pNode = nn;
    }
};

struct RefObj_14229d350 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14229d350 {
    RefObj_14229d350* pObject;

    __forceinline SPtr_14229d350(RefObj_14229d350* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14229d350(const SPtr_14229d350& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14229d350() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14229d350* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                
            }
        }
    }
};

struct VU_14229d350 {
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
    
};

struct Value_14229d350 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14229d350 value;

};

struct StringMgrHolder_14229d350 {
    uint8_t unk00[0x208];
    ASStringManager_14229d350* stringMgr;
};
struct VM_14229d350 {
    uint8_t unk00[0x10];
    struct StringMgrHolder_14229d350* strHolder;
    uint8_t unk18[0x90];
    bool handleException;
};

struct BaseA_14229d350 { uint64_t a; };
struct BaseB_14229d350 { uint64_t b; };
struct Target_14229d350 : BaseA_14229d350, BaseB_14229d350 {};

typedef void (Target_14229d350::*MethodPtr_14229d350)(SPtr_14229d350&, const ASString_14229d350&);
extern MethodPtr_14229d350 DAT_146580e70;

struct UnboxBase_14229d350 {
    VM_14229d350* vm;
    Value_14229d350* result;
    void* r;

    __forceinline UnboxBase_14229d350(VM_14229d350& v, Value_14229d350& res)
        : vm(&v), result(&res), r(0) {}
};
struct UnboxArgV1_14229d350 : UnboxBase_14229d350 {
    ASStringNode_14229d350* a1Node;

    __forceinline UnboxArgV1_14229d350(VM_14229d350& v, Value_14229d350& res, uint32_t argc, const Value_14229d350* argv, const ASString_14229d350& d1)
        : UnboxBase_14229d350(v, res), a1Node(d1.pNode) {
        ++a1Node->refCount;
        if (argc > 0) {
            uint32_t kind = argv[0].flags & 0x1Fu;
            if ((((kind - 0xCu) <= 3u) || kind == 0xAu) && argv[0].value.vptr.p1 == 0) {
                ASStringNode_14229d350* nn = &a1Node->pManager->nullNode;
                ++nn->refCount;
                ASStringNode_14229d350* old = a1Node;
                if (--old->refCount == 0) {
                    FUN_1421aca00(old);
                }
                a1Node = nn;
            } else {
                CheckResult_14229d350 cr;
                FUN_142087920(&argv[0], &cr, *(ASString_14229d350*)&a1Node);
            }
        }
    }
    __forceinline ~UnboxArgV1_14229d350() {
        FUN_14229f850(this);
    }
};

struct ThunkInfo_14229d350 {};

struct ThunkFunc1_14229d350 {
    static void Func(const ThunkInfo_14229d350& ti, VM_14229d350& vm, const Value_14229d350& _this, Value_14229d350& result, uint32_t argc, const Value_14229d350* argv);
};

// src: PC_PDB_2019 0x14229d350
void ThunkFunc1_14229d350::Func(const ThunkInfo_14229d350& ti, VM_14229d350& vm, const Value_14229d350& _this, Value_14229d350& result, uint32_t argc, const Value_14229d350* argv) {
    Target_14229d350* obj = (Target_14229d350*)_this.value.vptr.p1;
    ASString_14229d350 def1(&vm.strHolder->stringMgr->emptyNode);
    UnboxArgV1_14229d350 args(vm, result, argc, argv, def1);
    if (!vm.handleException) {
        (obj->*DAT_146580e70)(*(SPtr_14229d350*)&args.r, *(const ASString_14229d350*)&args.a1Node);
    }
}
}   // namespace f4m_14229d350

// @f4 0x14229d560
namespace f4m_14229d560 {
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

                ASString _0;
            };

            template <typename R, typename T0, typename T1>
            struct UnboxArgV2 : public UnboxArgV1<R, T0>
            {
                UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<T0, T1>& da);

                ASString _1;
            };

            // the AS3 argument unboxing (out of line at 0x1421c1f90)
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

                namespace fl_utils
                {
                    // stand-in for the second base (the data input/output interface)
                    class DataIOBase
                    {
                    public:
                        void* unk00;
                    };

                    class ByteArray : public fl_events::EventDispatcher, public DataIOBase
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

// ByteArray's method 35 (bound by the thunk table)
extern "C" const Scaleform::GFx::AS3::ThunkFunc2<Scaleform::GFx::AS3::Instances::fl_utils::ByteArray, 35, const Scaleform::GFx::AS3::Value, const Scaleform::GFx::ASString&, const Scaleform::GFx::ASString&>::TMethod DAT_146580de0;

namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            template <>
            inline const ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::TMethod& ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::GetMethod()
            {
                return DAT_146580de0;
            }

            // src: PC_PDB_2019 0x14229d560
            template <typename T, int N, typename R, typename A0, typename A1>
            void ThunkFunc2<T, N, R, A0, A1>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv)
            {
                T* obj = static_cast<T*>(_this.GetObject());
                StringManager& sm = vm.GetStringManager();
                DefArgs2<A0, A1> da(sm.CreateEmptyString(), sm.CreateEmptyString());
                UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, da);
                if (!vm.IsException())
                    (obj->*GetMethod())(args.Result, args._0, args._1);
            }

            template void ThunkFunc2<Instances::fl_utils::ByteArray, 35, const Value, const ASString&, const ASString&>::Func(const ThunkInfo&, VM& vm, const Value& _this, Value& result, unsigned argc, const Value* argv);
        }
    }
}
}   // namespace f4m_14229d560

// @f4 0x14229d760
namespace f4m_14229d760 {
struct AS3Value_14229d760;

extern "C" {
void FUN_14207db50(const AS3Value_14229d760* v);
void FUN_14207dae0(const AS3Value_14229d760* v);
void FUN_1420c6b30(AS3Value_14229d760* v);
void FUN_1420c6890(AS3Value_14229d760* v);
const AS3Value_14229d760& FUN_1420ae1d0();
}

struct VU_14229d760 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14229d760 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229d760 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14229d760(const AS3Value_14229d760& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14229d760();
};

AS3Value_14229d760::~AS3Value_14229d760() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14229d760 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14229d760 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14229d760 {
    void (*fn)(void*, AS3Value_14229d760&, const AS3Value_14229d760&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229d760 DAT_146580df0;

static inline AS3Value_14229d760 GetDef_14229d760() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14229d760& PassRef_14229d760(const AS3Value_14229d760& v) {
    return v;
}

struct UnboxArgV0_14229d760 {
    VM_14229d760* vm;
    AS3Value_14229d760* result;

    UnboxArgV0_14229d760(VM_14229d760& v, AS3Value_14229d760& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14229d760 : public UnboxArgV0_14229d760 {
    const AS3Value_14229d760* v1;

    UnboxArgV1_14229d760(VM_14229d760& vm, AS3Value_14229d760& r, uint32_t argc, const AS3Value_14229d760* argv, const AS3Value_14229d760& def)
        : UnboxArgV0_14229d760(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14229d760
void FUN_14229d760(
    const void*,
    VM_14229d760& vm,
    const ThunkInfo_14229d760& ti,
    AS3Value_14229d760& result,
    uint32_t argc,
    const AS3Value_14229d760* argv
) {
    void* obj = ti.obj;
    AS3Value_14229d760 defVal(PassRef_14229d760(GetDef_14229d760()));
    UnboxArgV1_14229d760 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580df0.adj;
        DAT_146580df0.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14229d760

// @f4 0x14229d980
namespace f4m_14229d980 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14229d980)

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

struct StringManager_14229d980 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14229d980 {
    uint64_t f0[65];
    StringManager_14229d980* StringMgr;
};
struct VM_14229d980 {
    uint64_t f0[2];
    VMInner_14229d980* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14229d980 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14229d980 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14229d980 DAT_146580e20;

struct UnboxArg_14229d980 {
    VM_14229d980* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14229d980(VM_14229d980& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_14229d980 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14229d980(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14229d980() { pNode->Release(); }
};

void FUN_14229d980(
    const void*,
    VM_14229d980& vm,
    const ThunkInfo_14229d980& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14229d980 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14229d980 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580e20.adj;
        DAT_146580e20.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_14229d980

// @f4 0x14229da80
namespace f4m_14229da80 {
struct VU_14229da80 {
    union {
        uint32_t VUInt;
        uint64_t raw;
    };
    uint64_t hi;
    explicit VU_14229da80(uint32_t u) : VUInt(u) {}
};

struct Value_14229da80 {
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229da80 value;

    void SetVal(uint32_t u) {
        Flags = (Flags & 0xffffffe3U) | 3U;
        value = VU_14229da80(u);
    }
};

struct VM_14229da80 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct ThunkInfo_14229da80 {
    uint8_t unk00[0x10];
    void* obj;
};

struct MemberFnPtr_14229da80 {
    void (*fn)(void*, uint32_t&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229da80 DAT_146580bb0;

struct UnboxResult_14229da80 {
    VM_14229da80* vm;
    Value_14229da80* result;
    uint32_t val;
    UnboxResult_14229da80(VM_14229da80& v, Value_14229da80& r) : vm(&v), result(&r), val(0) {}
    ~UnboxResult_14229da80() {
        if (!vm->ExceptionThrown) {
            result->SetVal(val);
        }
    }
};

// src: PC_PDB_2019 0x14229da80
void FUN_14229da80(
    const void*,
    VM_14229da80& vm,
    const ThunkInfo_14229da80& ti,
    Value_14229da80& result
) {
    UnboxResult_14229da80 ur(vm, result);
    uint8_t* self = static_cast<uint8_t*>(ti.obj) + DAT_146580bb0.adj;
    DAT_146580bb0.fn(self, ur.val);
}
}   // namespace f4m_14229da80

// @f4 0x14229daf0
namespace f4m_14229daf0 {
struct AS3Value_14229daf0;

extern "C" {
void FUN_14207db50(const AS3Value_14229daf0* v);
void FUN_14207dae0(const AS3Value_14229daf0* v);
void FUN_1420c6b30(AS3Value_14229daf0* v);
void FUN_1420c6890(AS3Value_14229daf0* v);
const AS3Value_14229daf0& FUN_1420ae1d0();
}

struct VU_14229daf0 {
    uint64_t lo;
    uint64_t hi;
};

struct AS3Value_14229daf0 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_14229daf0 value;

    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    AS3Value_14229daf0(const AS3Value_14229daf0& other)
        : Flags(other.Flags), Bonus(other.Bonus), value(other.value) {
        if (other.GetKind() > kVTableIndClosure) {
            if (other.IsWeakRef()) {
                FUN_14207db50(&other);
            } else {
                FUN_14207dae0(&other);
            }
        }
    }
    ~AS3Value_14229daf0();
};

AS3Value_14229daf0::~AS3Value_14229daf0() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14229daf0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14229daf0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14229daf0 {
    void (*fn)(void*, AS3Value_14229daf0&, const AS3Value_14229daf0&);
    int32_t adj;
};

extern "C" MemberFnPtr_14229daf0 DAT_146580e30;

static inline AS3Value_14229daf0 GetDef_14229daf0() {
    return FUN_1420ae1d0();
}

static inline const AS3Value_14229daf0& PassRef_14229daf0(const AS3Value_14229daf0& v) {
    return v;
}

struct UnboxArgV0_14229daf0 {
    VM_14229daf0* vm;
    AS3Value_14229daf0* result;

    UnboxArgV0_14229daf0(VM_14229daf0& v, AS3Value_14229daf0& r) : vm(&v), result(&r) {}
};

struct UnboxArgV1_14229daf0 : public UnboxArgV0_14229daf0 {
    const AS3Value_14229daf0* v1;

    UnboxArgV1_14229daf0(VM_14229daf0& vm, AS3Value_14229daf0& r, uint32_t argc, const AS3Value_14229daf0* argv, const AS3Value_14229daf0& def)
        : UnboxArgV0_14229daf0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x14229daf0
void FUN_14229daf0(
    const void*,
    VM_14229daf0& vm,
    const ThunkInfo_14229daf0& ti,
    AS3Value_14229daf0& result,
    uint32_t argc,
    const AS3Value_14229daf0* argv
) {
    void* obj = ti.obj;
    AS3Value_14229daf0 defVal(PassRef_14229daf0(GetDef_14229daf0()));
    UnboxArgV1_14229daf0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580e30.adj;
        DAT_146580e30.fn(self, *args.result, *args.v1);
    }
}
}   // namespace f4m_14229daf0

// @f4 0x14229dc30
namespace f4m_14229dc30 {
// src: PC_PDB_2019 0x14218c4b0 (twin 0x14229dc30)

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

struct StringManager_14229dc30 {
    uint64_t f0[8];
    Scaleform::GFx::ASStringNode EmptyNode;
};
struct VMInner_14229dc30 {
    uint64_t f0[65];
    StringManager_14229dc30* StringMgr;
};
struct VM_14229dc30 {
    uint64_t f0[2];
    VMInner_14229dc30* Inner;
    uint64_t f18[18];
    bool ExceptionThrown;
};
struct ThunkInfo_14229dc30 {
    uint64_t f0[2];
    void* obj;
};
struct MemberFnPtr_14229dc30 {
    void (*fn)(void*, Scaleform::GFx::AS3::Value&, const Scaleform::GFx::ASString&);
    int32_t adj;
};
extern "C" MemberFnPtr_14229dc30 DAT_146580e40;

struct UnboxArg_14229dc30 {
    VM_14229dc30* vm;
    Scaleform::GFx::AS3::Value* result;
    Scaleform::GFx::ASString arg;

    UnboxArg_14229dc30(VM_14229dc30& v, Scaleform::GFx::AS3::Value& r, const Scaleform::GFx::ASString& def, uint32_t argc, const Scaleform::GFx::AS3::Value* argv)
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

struct ASStringEmpty_14229dc30 {
    Scaleform::GFx::ASStringNode* pNode;
    explicit ASStringEmpty_14229dc30(Scaleform::GFx::ASStringNode* n) : pNode(n) {
        if (++pNode->RefCount == 0) {
            pNode->ReleaseNode();
        }
    }
    ~ASStringEmpty_14229dc30() { pNode->Release(); }
};

void FUN_14229dc30(
    const void*,
    VM_14229dc30& vm,
    const ThunkInfo_14229dc30& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    ASStringEmpty_14229dc30 def(&vm.Inner->StringMgr->EmptyNode);
    UnboxArg_14229dc30 args(vm, result, *reinterpret_cast<const Scaleform::GFx::ASString*>(&def), argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580e40.adj;
        DAT_146580e40.fn(self, *args.result, args.arg);
    }
}
}   // namespace f4m_14229dc30
