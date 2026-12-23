// src/f4staging/f4blk_1422a0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <stddef.h>

// @f4 0x1422a2130
namespace f4m_1422a2130 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422a2130 {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422a2130() {}
    explicit VU_1422a2130(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422a2130 value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422a2130(b);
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

struct ThunkInfo_1422a2130 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422a2130 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422a2130 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422a2130 DAT_146580ec0;

static inline Scaleform::GFx::AS3::Value GetDef_1422a2130() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422a2130(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422a2130 {
    VM_1422a2130* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422a2130(VM_1422a2130& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422a2130() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1_1422a2130 : public UnboxArgV0_1422a2130 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422a2130(VM_1422a2130& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422a2130(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a2130
void FUN_1422a2130(
    const void*,
    VM_1422a2130& vm,
    const ThunkInfo_1422a2130& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422a2130(GetDef_1422a2130()));
    UnboxArgV1_1422a2130 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580ec0.adj;
        DAT_146580ec0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422a2130

// @f4 0x1422a22b0
namespace f4m_1422a22b0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

struct VU_1422a22b0 {
    union {
        bool VBool;
        uint64_t raw;
    };
    uint64_t hi;
    VU_1422a22b0() {}
    explicit VU_1422a22b0(bool b) : VBool(b) {}
};

class Value {
public:
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    VU_1422a22b0 value;

    static const Value& GetUndefined();
private:
    void AddRefWeakRef() const;
    void AddRefInternal() const;
    void ReleaseWeakRef();

public:
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }

    void SetBool(bool b) {
        Flags = (Flags & 0xffffffe1U) | 1U;
        value = VU_1422a22b0(b);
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

struct ThunkInfo_1422a22b0 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_1422a22b0 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_1422a22b0 {
    void (*fn)(void*, bool&, const Scaleform::GFx::AS3::Value&);
    int32_t adj;
};

extern "C" MemberFnPtr_1422a22b0 DAT_146580ed0;

static inline Scaleform::GFx::AS3::Value GetDef_1422a22b0() {
    return Scaleform::GFx::AS3::Value::GetUndefined();
}
static inline const Scaleform::GFx::AS3::Value& PassRef_1422a22b0(const Scaleform::GFx::AS3::Value& v) {
    return v;
}

struct UnboxArgV0_1422a22b0 {
    VM_1422a22b0* vm;
    Scaleform::GFx::AS3::Value* result;
    bool arg;

    UnboxArgV0_1422a22b0(VM_1422a22b0& v, Scaleform::GFx::AS3::Value& r) : vm(&v), result(&r), arg(false) {}
    ~UnboxArgV0_1422a22b0() {
        if (!vm->ExceptionThrown) {
            result->SetBool(arg);
        }
    }
};

struct UnboxArgV1_1422a22b0 : public UnboxArgV0_1422a22b0 {
    const Scaleform::GFx::AS3::Value* v1;

    UnboxArgV1_1422a22b0(VM_1422a22b0& vm, Scaleform::GFx::AS3::Value& r, uint32_t argc, const Scaleform::GFx::AS3::Value* argv, const Scaleform::GFx::AS3::Value& def)
        : UnboxArgV0_1422a22b0(vm, r), v1(argc > 0 ? &argv[0] : &def) {}
};

// src: PC_PDB_2019 0x1422a22b0
void FUN_1422a22b0(
    const void*,
    VM_1422a22b0& vm,
    const ThunkInfo_1422a22b0& ti,
    Scaleform::GFx::AS3::Value& result,
    uint32_t argc,
    const Scaleform::GFx::AS3::Value* argv
) {
    void* obj = ti.obj;
    Scaleform::GFx::AS3::Value defVal(PassRef_1422a22b0(GetDef_1422a22b0()));
    UnboxArgV1_1422a22b0 args(vm, result, argc, argv, defVal);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580ed0.adj;
        DAT_146580ed0.fn(self, args.arg, *args.v1);
    }
}
}   // namespace f4m_1422a22b0

// @f4 0x1422a2430
namespace f4m_1422a2430 {
// src: PC_PDB_2019 0x1422a2430
// Scaleform AS3 thunk for Proxy method 6 (a int argument, returning a String): the result starts as the empty
// string and the argument as 0 (converted when given); unless the VM is handling an exception the method is called
// through the thunk's member-function pointer and, again unless it is, the string is assigned to the result value.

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
    Object* GetObject() const { return pObj; }
    void AssignUnsafe(const ASString& v);
    CheckResult Convert2Int32(long& result) const;

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    Object* pObj;
    void* pV2;
};

namespace Instances
{
namespace fl_utils
{
class __multiple_inheritance Proxy;
}
}

typedef void (Instances::fl_utils::Proxy::*ProxyMethod1422a2430)(ASString& result, long a0);
extern ProxyMethod1422a2430 DAT_146580ee0;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

inline void BoxArgV(Value& arResult, const ASString& arValue)
{
    arResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(vm.GetStringManager().CreateEmptyString()) {}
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
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_utils::Proxy, 6, ASString, long>::Func(const ThunkInfo& ti, VM& vm,
                                                                             const Value& obj, Value& result,
                                                                             unsigned int argc, const Value* argv)
{
    Instances::fl_utils::Proxy* self = reinterpret_cast<Instances::fl_utils::Proxy*>(obj.GetObject());
    UnboxArgV1<ASString, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*DAT_146580ee0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1422a2430

// @f4 0x1422a24e0
namespace f4m_1422a24e0 {
// src: PC_PDB_2019 0x1422a24e0
// Scaleform AS3 thunk for Proxy method 7 (one int argument, returns a int): unboxes the argument (0
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_utils
{
class __multiple_inheritance Proxy;
}
}

typedef void (Instances::fl_utils::Proxy::*ProxyMethod1422a24e0)(long& result, long a0);
extern ProxyMethod1422a24e0 DAT_146580ef0;   // the thunk's method pointer (code, this adjustment)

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
        kThisKind = 2,
        kKindMask = 0x1f
    };

    struct VU
    {
        long V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }
    CheckResult Convert2Int32(long& result) const;

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(long v)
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
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), result(aresult), r(0) {}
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

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            argv[0].Convert2Int32(a0);
    }

    A0 a0;
};

struct ThunkInfo;

template <class T, int N, class R, class A0>
struct ThunkFunc1
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                     const Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_utils::Proxy, 7, long, long>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                            Value& result, unsigned int argc, const Value* argv)
{
    Instances::fl_utils::Proxy* self = reinterpret_cast<Instances::fl_utils::Proxy*>(obj.GetObject());
    UnboxArgV1<long, long> args(vm, result, argc, argv, DefArgs1<long>(0));
    if (!vm.IsException())
        (self->*DAT_146580ef0)(args.r, args.a0);
}
}
}
}
}   // namespace f4m_1422a24e0

// @f4 0x1422a2610
namespace f4m_1422a2610 {
// src: PC_PDB_2019 0x1422a2610

extern "C" {
    void FUN_14207dae0(void const*);
    void FUN_14207db50(void const*);
    void FUN_1420c6890(void*);
    void FUN_1420c6b30(void*);
}

namespace Scaleform {
namespace GFx {
namespace AS3 {



class Value {
public:
    enum KindType {
        kNotANumber = 0
    };

    unsigned long Flags;
    uint64_t Bonus;
    struct VU {
        uint64_t v[2];
    } value;

    Value() : Flags(0), Bonus(0) {
        value.v[0] = 0;
        value.v[1] = 0;
    }

    KindType GetKind() const {
        return static_cast<KindType>(Flags & 0x1f);
    }

    bool IsWeakRef() const {
        return (Flags >> 9) & 1;
    }

    __forceinline void AddRef() const {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_14207db50(this);
            else
                FUN_14207dae0(this);
        }
    }

    __forceinline void Release() {
        if (GetKind() > 9) {
            if (IsWeakRef())
                FUN_1420c6b30(this);
            else
                FUN_1420c6890(this);
        }
    }

    __forceinline Value(const Value& other) {
        Flags = other.Flags;
        Bonus = other.Bonus;
        value = other.value;
        other.AddRef();
    }

    __forceinline ~Value() {
        Release();
    }

    static const Value& GetUndefined();
};

class StringManager {};

class VM {
public:
    char pad_00[0x10];
    StringManager stringManager;
    char pad_sm[0x97];
    bool HandleException;

    __forceinline bool IsException() const {
        return HandleException;
    }

    __forceinline StringManager& GetStringManager() {
        return stringManager;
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
    __forceinline Value GetMethodDefArg(StringManager&) {
        return Value::GetUndefined();
    }
}

template <typename A0>
struct DefArgs1 {
    __forceinline DefArgs1(A0 a0) : _0(a0) {}
    typename Clean<A0>::type _0;
};

template <typename A0, typename A1>
struct DefArgs2 : public DefArgs1<A0> {
    __forceinline DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) {}
    typename Clean<A1>::type _1;
};

template <typename R>
class UnboxArgV0 {
public:
    __forceinline UnboxArgV0(VM& vm, Value& result) : Vm(vm), r(result) {}
    VM& Vm;
    Value& r;
};

template <typename R, typename A0>
class UnboxArgV1 : public UnboxArgV0<R> {
public:
    __forceinline UnboxArgV1(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(vm, result), a0(argc > 0 ? argv[0] : da._0) {}
    const Value& a0;
};

template <typename R, typename A0, typename A1>
class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    __forceinline UnboxArgV2(VM& vm, Value& result, unsigned argc, const Value* argv, const DefArgs2<A0, A1>& da)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, da), a1(argc > 1 ? argv[1] : da._1) {}
    const Value& a1;
};

namespace Instances {
    namespace fl {
        class Object {
            int a;
        };
    }
    namespace fl_utils {
        class AdditionalBase {
            int b;
        };
        class Proxy : public Instances::fl::Object, public AdditionalBase {
        public:
            void flash_proxysetProperty(const Value&, const Value&, const Value&);
        };
    }
}

}
}
}

typedef void (Scaleform::GFx::AS3::Instances::fl_utils::Proxy::*TMethod_Proxy_setProperty)(
    const Scaleform::GFx::AS3::Value&,
    const Scaleform::GFx::AS3::Value&,
    const Scaleform::GFx::AS3::Value&
);
extern "C" const TMethod_Proxy_setProperty DAT_146580f10;

namespace Scaleform {
namespace GFx {
namespace AS3 {

struct ThunkInfo;

template <typename T, int N, typename R, typename A0, typename A1>
struct ThunkFunc2 {
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv);
};

template <>
void ThunkFunc2<Instances::fl_utils::Proxy, 9, const Value, const Value&, const Value&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned argc, const Value* argv)
{
    Instances::fl_utils::Proxy& _this = static_cast<Instances::fl_utils::Proxy&>(*(Instances::fl_utils::Proxy*)obj.value.v[0]);
    StringManager& sm = vm.GetStringManager();
    DefArgs2<const Value&, const Value&> def_ags(
        Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 0, const Value&>(sm),
        Impl::GetMethodDefArg<Instances::fl_utils::Proxy, 9, 1, const Value&>(sm)
    );
    UnboxArgV2<const Value, const Value&, const Value&> args(vm, result, argc, argv, def_ags);

    if (vm.IsException())
        return;

    (_this.*DAT_146580f10)(args.r, args.a0, args.a1);
}

}
}
}
}   // namespace f4m_1422a2610

// @f4 0x1422a2950
namespace f4m_1422a2950 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_All.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422a2950
typedef __int64 ptrdiff_t;
namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    const MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class   ASStringManager;
struct ASStringNode
{
    const char*         pData;
    ASStringManager*    pManager;
    union {
        ASStringNode*   pLower;
        ASStringNode*   pNextAlloc;
    };
    UInt32              RefCount;
    void    Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
    void    ReleaseNode();
};
struct ASStringNodeHolder
{
    ASStringNode*  pNode;
};
class ASConstString : protected ASStringNodeHolder
{
};
class ASString : public ASConstString
{
public:
    ~ASString()
    {
        pNode->Release();
    }
};
template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};
class StringManager
    : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    SPtr(ObjType* v = 0)
        : pObject(v)
    {
        AddRef();
    }
    ~SPtr()
    {
        Release();
    }
public:
    operator ObjType*() const
    {
        return pObject;
    }
private:
    void AddRef() const
    {
        if (pObject)
            pObject->AddRef();
    }
    void Release()
    {
        if (pObject)
        {
            if ((Scaleform::UPInt)pObject & 1)
                pObject = (ObjType*)((Scaleform::UPInt)pObject - 1);
            else
            {
                pObject->Release();
            }
        }
    }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    typedef Double Number;
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(Object* v);
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(bool v) { VS._1.VBool = v; }
        VU(SInt32 v) { VS._1.VInt = v; }
        VU(UInt32 v) { VS._1.VUInt = v; }
        VU(float v) { VNumber = v; }
        VU(Number v) { VNumber = v; }
        VU(ASStringNode* v) { VS._1.VStr = v; }
        VU(Object* v) { VS._1.VObj = v; }
        VU(Class* v) { VS._1.VClass = v; }
        VU(Instances::Function* v) { VS._1.VFunct = v; }
        VU(const ThunkInfo& v) { VS._1.VThunk = &v; }
        VU(Instances::ThunkFunction* v) { VS._1.VThunkFunct = v; }
        VU(Instances::fl::Namespace* v) { VS._1.VNs = v; }
        VU(InstanceTraits::Traits& tr) { VS._1.ITr = &tr; }
        VU(ClassTraits::Traits& tr) { VS._1.CTr = &tr; }
        VU(Object* p, const ThunkInfo& f)
        {
            VS._2.VObj = p;
            VS._1.VThunk = &f;
        }
        VU(Object* p, SInt32 v)
        {
            VS._2.VObj = p;
            VS._1.VInt = v;
        }
        VU(SInt32 v, const Traits& tr)
        {
            VS._2.pTraits = &tr;
            VS._1.VInt = v;
        }
    public:
        operator bool&() { return VS._1.VBool; }
        operator bool() const { return VS._1.VBool; }
        operator SInt32&() { return VS._1.VInt; }
        operator SInt32() const { return VS._1.VInt; }
        operator UInt32&() { return VS._1.VUInt; }
        operator UInt32() const { return VS._1.VUInt; }
        operator UPInt() const { return VS._1.VUInt; }
        operator Number&() { return reinterpret_cast<Number&>(VNumber); }
        operator Number() const { return VNumber; }
        operator ASStringNode*() const { return VS._1.VStr; }
        operator Object*() const { return VS._1.VObj; }
        operator Class*() const { return VS._1.VClass; }
        operator Instances::Function*() const { return VS._1.VFunct; }
        operator const ThunkInfo&() const { return *VS._1.VThunk; }
        operator Instances::ThunkFunction*() const { return VS._1.VThunkFunct; }
        operator Instances::fl::Namespace*() const { return VS._1.VNs; }
        Instances::Function* GetFunct() const { return VS._1.VFunct; }
        const ThunkInfo& GetThunkFunct() const { return *VS._1.VThunk; }
        const Traits& GetTraits() const { return *VS._2.pTraits; }
    public:
        double  VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: Value::Value(Object*) (0x142065d50) is called by address; it returns the new Value through the hidden result pointer, as the constructor does
Value FUN_142065d50(Object* v);

template <int Stat> class RefCountCollector;
typedef ArrayDH<Value>  ValueArrayDH;
typedef ValueArrayDH    ScopeStackType;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
protected:
    SPInt Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
    template <typename T> friend class SPtr;
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    enum
    {
        Flag_InRootList     = 0x80000000u,
        Mask_State          = 0x7,
        Shift_State         = 28,
        Flag_DeleteLast     = 0x8000000,
        Flag_HasWeakRef     = 0x4000000,
        Flag_HasFinalize    = 0x2000000,
        Flag_InList         = 0x1000000,
        Flag_DelayedRelease = 0x0800000,
        Flag_ToBeFinalized  = 0x0400000,
        Mask_RefCount       = 0x03FFFFF
    };
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
    unsigned Decrement() const
    {;
        return ((--RefCount) & Mask_RefCount);
    }
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
    bool IsRefCntZero() const { return (RefCount & Mask_RefCount) == 0; }
    void ReleaseInternal() const;
private:
    void AddRef() const;
private:
    void Release() const;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
template <int Stat>
inline
void RefCountBaseGC<Stat>::Release() const
{
    if (IsRefCntZero())
        return;
    Decrement();
    ReleaseInternal();
}
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class SlotInfo
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList;
}}
class Multiname
{
};
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
    VTable& GetVT();
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;
private:
    struct Pair
    {
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
    VTable& GetVT() const;
protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VTable& Object::GetVT()
{
    return GetTraits().GetVT();
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
    class CTraits : public Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VSBase
{
public:
    typedef Value ValueType;
protected:
    ValueType*  pCurrent;
    ValueType*  pStack;
};
class ValueStack : public VSBase
{
public:
    struct Page
    {
    };
private:
    Page*   pCurrentPage;
    Page*   pReserved;
};
class VRFBase
{
public:
    typedef Value ValueType;
protected:
    UInt16      ReservedNum;
    ValueType*  pRF;
};
class ValueRegisterFile : public VRFBase
{
public:
    struct Page
    {
    };
private:
    UInt16      MaxReservedPageSize;
    Page*       pCurrentPage;
    Page*       pReserved;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
typedef ValueRegisterFile RegistersType;
class XMLSupport : public GASRefCountBase
{
public:
    bool IsEnabled() const { return Enabled; }
private:
    bool Enabled;
};
class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();
public:
    enum ErrorID
    {
        eOutOfMemoryError                               = 1000,
        eNotImplementedError                            = 1001,
        eInvalidPrecisionError                          = 1002,
        eInvalidRadixError                              = 1003,
        eInvokeOnIncompatibleObjectError                = 1004,
        eArrayIndexNotIntegerError                      = 1005,
        eCallOfNonFunctionError                         = 1006,
        eConstructOfNonFunctionError                    = 1007,
        eAmbiguousBindingError                          = 1008,
        eConvertNullToObjectError                       = 1009,
        eConvertUndefinedToObjectError                  = 1010,
        eIllegalOpcodeError                             = 1011,
        eLastInstExceedsCodeSizeError                   = 1012,
        eFindVarWithNoScopeError                        = 1013,
        eClassNotFoundError                             = 1014,
        eIllegalSetDxns                                 = 1015,
        eDescendentsError                               = 1016,
        eScopeStackOverflowError                        = 1017,
        eScopeStackUnderflowError                       = 1018,
        eGetScopeObjectBoundsError                      = 1019,
        eCannotFallOffMethodError                       = 1020,
        eInvalidBranchTargetError                       = 1021,
        eIllegalVoidError                               = 1022,
        eStackOverflowError                             = 1023,
        eStackUnderflowError                            = 1024,
        eInvalidRegisterError                           = 1025,
        eSlotExceedsCountError                          = 1026,
        eMethodInfoExceedsCountError                    = 1027,
        eDispIdExceedsCountError                        = 1028,
        eDispIdUndefinedError                           = 1029,
        eStackDepthUnbalancedError                      = 1030,
        eScopeDepthUnbalancedError                      = 1031,
        eCpoolIndexRangeError                           = 1032,
        eCpoolEntryWrongTypeError                       = 1033,
        eCheckTypeFailedError                           = 1034,
        eIllegalSuperCallError                          = 1035,
        eCannotAssignToMethodError                      = 1037,
        eRedefinedError                                 = 1038,
        eCannotVerifyUntilReferencedError               = 1039,
        eCantUseInstanceofOnNonObjectError              = 1040,
        eIsTypeMustBeClassError                         = 1041,
        eInvalidMagicError                              = 1042,
        eInvalidCodeLengthError                         = 1043,
        eInvalidMethodInfoFlagsError                    = 1044,
        eUnsupportedTraitsKindError                     = 1045,
        eMethodInfoOrderError                           = 1046,
        eMissingEntryPointError                         = 1047,
        ePrototypeTypeError                             = 1049,
        eConvertToPrimitiveError                        = 1050,
        eIllegalEarlyBindingError                       = 1051,
        eInvalidURIError                                = 1052,
        eIllegalOverrideError                           = 1053,
        eIllegalExceptionHandlerError                   = 1054,
        eWriteSealedError                               = 1056,
        eIllegalSlotError                               = 1057,
        eIllegalOperandTypeError                        = 1058,
        eClassInfoOrderError                            = 1059,
        eClassInfoExceedsCountError                     = 1060,
        eNumberOutOfRangeError                          = 1061,
        eWrongArgumentCountError                        = 1063,
        eCannotCallMethodAsConstructor                  = 1064,
        eUndefinedVarError                              = 1065,
        eFunctionConstructorError                       = 1066,
        eIllegalNativeMethodBodyError                   = 1067,
        eCannotMergeTypesError                          = 1068,
        eReadSealedError                                = 1069,
        ePropertyNotFoundError                          = 1069,
        eCallNotFoundError                              = 1070,
        eAlreadyBoundError                              = 1071,
        eZeroDispIdError                                = 1072,
        eDuplicateDispIdError                           = 1073,
        eConstWriteError                                = 1074,
        eMathNotFunctionError                           = 1075,
        eMathNotConstructorError                        = 1076,
        eWriteOnlyError                                 = 1077,
        eIllegalOpMultinameError                        = 1078,
        eIllegalNativeMethodError                       = 1079,
        eIllegalNamespaceError                          = 1080,
        eReadSealedErrorNs                              = 1081,
        eNoDefaultNamespaceError                        = 1082,
        eXMLPrefixNotBound                              = 1083,
        eXMLBadQName                                    = 1084,
        eXMLUnterminatedElementTag                      = 1085,
        eXMLOnlyWorksWithOneItemLists                   = 1086,
        eXMLAssignmentToIndexedXMLNotAllowed            = 1087,
        eXMLMarkupMustBeWellFormed                      = 1088,
        eXMLAssigmentOneItemLists                       = 1089,
        eXMLMalformedElement                            = 1090,
        eXMLUnterminatedCData                           = 1091,
        eXMLUnterminatedXMLDecl                         = 1092,
        eXMLUnterminatedDocTypeDecl                     = 1093,
        eXMLUnterminatedComment                         = 1094,
        eXMLUnterminatedAttribute                       = 1095,
        eXMLUnterminatedElement                         = 1096,
        eXMLUnterminatedProcessingInstruction           = 1097,
        eXMLNamespaceWithPrefixAndNoURI                 = 1098,
        eRegExpFlagsArgumentError                       = 1100,
        eNoScopeError                                   = 1101,
        eIllegalDefaultValue                            = 1102,
        eCannotExtendFinalClass                         = 1103,
        eXMLDuplicateAttribute                          = 1104,
        eCorruptABCError                                = 1107,
        eInvalidBaseClassError                          = 1108,
        eDanglingFunctionError                          = 1109,
        eCannotExtendError                              = 1110,
        eCannotImplementError                           = 1111,
        eCoerceArgumentCountError                       = 1112,
        eInvalidNewActivationError                      = 1113,
        eNoGlobalScopeError                             = 1114,
        eNotConstructorError                            = 1115,
        eApplyError                                     = 1116,
        eXMLInvalidName                                 = 1117,
        eXMLIllegalCyclicalLoop                         = 1118,
        eDeleteTypeError                                = 1119,
        eDeleteSealedError                              = 1120,
        eDuplicateMethodBodyError                       = 1121,
        eIllegalInterfaceMethodBodyError                = 1122,
        eFilterError                                    = 1123,
        eInvalidHasNextError                            = 1124,
        eOutOfRangeError                                = 1125,
        eVectorFixedError                               = 1126,
        eTypeAppOfNonParamType                          = 1127,
        eWrongTypeArgCountError                         = 1128,
        eFileOpenError                                  = 1500,
        eFileWriteError                                 = 1501,
        eScriptTimeoutError                             = 1502,
        eScriptTerminatedError                          = 1503,
        eEndOfFileError                                 = 1504,
        eStringIndexOutOfBoundsError                    = 1505,
        eInvalidRangeError                              = 1506,
        eNullArgumentError                              = 1507,
        eInvalidArgumentError                           = 1508,
        eShellCompressedDataError                       = 1509,
        eArrayFilterNonNullObjectError                  = 1510,
        eParamRangeError                                = 2006,
        eNullPointerError                               = 2007,
        eInvalidEnumError                               = 2008,
        eCannotInstantiateError                         = 2012,
        eArgumentError                                  = 2015,
        eAddObjectItselfError                           = 2024,
        eMustBeChildError                               = 2025,
        eMustBeNonNegative                              = 2027,
        eEOFError                                       = 2030,
        eCompressedDataError                            = 2058,
        eIllegalOperationError                          = 2077,
        eProxyGetPropertyError                          = 2088,
        eProxySetPropertyError                          = 2089,
        eProxyCallPropertyError                         = 2090,
        eProxyHasPropertyError                          = 2091,
        eProxyDeletePropertyError                       = 2092,
        eProxyGetDescendantsError                       = 2093,
        eProxyNextNameIndexError                        = 2105,
        eProxyNextNameError                             = 2106,
        eProxyNextValueError                            = 2107,
        eSceneNotFound                                  = 2108,
        eFrameLabelNotFoundInScene                      = 2109,
        eSWFHasInvalidData                              = 2136,
    };
public:
    class Error
    {
    public:
        Error(VM::ErrorID id, VM& vm);
    private:
        VM::ErrorID ID;
        ASString Message;
    };
public:
    typedef ValueStack OpStackType;
public:
    void FUN_1420d8830(const Error& e);
    bool IsException() const
    {
        return HandleException;
    }
public:
    template<class C>
    CheckResult ConstructBuiltinObject(SPtr<C> &pobj, const char* gname,
                                       unsigned argc = 0, const Value* argv = 0)
    {
        return constructBuiltinObject(
            reinterpret_cast<SPtr<Object>&>(pobj), gname, argc, argv);
    }
private:
    CheckResult constructBuiltinObject(SPtr<Object> &pobj, const char* gname,
                                       unsigned argc, const Value* argv);
private:
	void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result, unsigned argc, const Value* argv, bool result_on_stack = false);
public:
    inline
    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }
private:
    class GCGuard
    {
    };
public:
    const XMLSupport& GetXMLSupport() const { return *XMLSupport_; }
private:
    bool                Initialized;
    AS3::StringManager& StringManagerRef;
    GCGuard             GC;
    FlashUI&            UI;
    int                 InInitializer;
    MemoryHeap* const   MHeap;
    SPtr<XMLSupport>    XMLSupport_;
    OpStackType         OpStack;
    RegistersType       RegisterFile;
    ScopeStackType      ScopeStack;
    bool                HandleException;
};
}}}
namespace Scaleform {
struct MemPoolImmediateFree
{
};
template <UPInt N = 512, UPInt A = sizeof(void*), class AFP = MemPoolImmediateFree>
class StackMemPool : AFP
{
};
}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        CheckResult MakeName(const Multiname& prop_name, Value& name) const;
        SInt32 GetMethodInd(const char* name) const;
        virtual void GetDescendants(fl::XMLList& list, const Multiname& prop_name);
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class XMLList : public Instances::fl::Object
    {
    public:
        void Apppend(XMLList& v);
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    void Proxy::GetDescendants(fl::XMLList& list, const Multiname& prop_name)
    {
        VM& vm = GetVM();
        const XMLSupport& xmls = vm.GetXMLSupport();
        if (!xmls.IsEnabled())
            return vm.FUN_1420d8830(VM::Error(VM::eNotImplementedError, vm ));
        if (getDescendantsInd < 0)
            getDescendantsInd = GetMethodInd("getDescendants");
        const Value funct = GetVT().GetValue(AbsoluteIndex(getDescendantsInd));
        Value result;
        Value name;
        if (!MakeName(prop_name, name))
            return;
        vm.Execute(
            funct,
            FUN_142065d50(this),
            result,
            1,
            &name
            );
        if (vm.IsException())
            return;
        SPtr<fl::XMLList> new_list;
        if (!vm.ConstructBuiltinObject(new_list, "XMLList", 1, &result))
            return;
        list.Apppend(*new_list);
    }
}}
}}}
}   // namespace f4m_1422a2950

// @f4 0x1422a2d30
namespace f4m_1422a2d30 {
// src: PC_PDB_2019 0x1422a2d30 (function name, parameter name)
// src: PDB 1.10.155 (class, struct, enumeration, member and method names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, member Capacity; the array of the slot records)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Tag, class PolicyType>
    class ArrayLH
    {
    public:
        unsigned __int64 GetSize() const { return Size; }
        T& operator[](unsigned __int64 index) { return Data[index]; }
        const T& operator[](unsigned __int64 index) const { return Data[index]; }

        T* Data;
        unsigned __int64 Size;
        PolicyType Policy;
    };

    namespace GFx
    {
        class ASStringManager;

        // src: PDB 1.10.155 (struct, members, AddRef, Release); the node's release is called out of line
        struct ASStringNode
        {
            void AddRef() { RefCount++; }

            void Release()
            {
                if (--RefCount == 0)
                    ReleaseNode();
            }

            void ReleaseNode();

            const char* pData;
            ASStringManager* pManager;
            ASStringNode* pLower;
            unsigned long RefCount;
            unsigned long HashFlags;
            unsigned int Size;
        };

        // src: PDB 1.10.155 (struct, member pNode)
        struct ASStringNodeHolder
        {
            ASStringNode* pNode;
        };

        // src: PDB 1.10.155 (class, base)
        class ASConstString : protected ASStringNodeHolder
        {
        public:
            explicit ASConstString(ASStringNode* pnode)
            {
                pNode = pnode;
            }
        };

        // src: PDB 1.10.155 (class, base, the constructor from a node, the destructor)
        class ASString : public ASConstString
        {
        public:
            explicit ASString(ASStringNode* pnode) : ASConstString(pnode)
            {
                pNode->AddRef();
            }

            ~ASString() { pNode->Release(); }

            bool operator==(const ASString& other) const { return pNode == other.pNode; }
        };

        // src: PDB 1.10.155 (class, CreateConstString, CreateConstStringNode)
        class ASStringManager
        {
        public:
            ASString CreateConstString(const char* pstr) { return ASString(CreateConstStringNode(pstr, strlen(pstr), 0)); }

            ASStringNode* CreateConstStringNode(const char* pstr, unsigned __int64 length, unsigned long stringFlags);
        };

        // src: PDB 1.10.155 (class template, members Builtins, pStringManager and pStaticStrings, CreateConstString)
        template <class Kind, unsigned Count>
        class ASStringBuiltinManagerT
        {
        public:
            ASString CreateConstString(const char* pstr) const { return pStringManager->CreateConstString(pstr); }

        private:
            ASStringNodeHolder Builtins[Count];
            ASStringManager* pStringManager;
            const char** pStaticStrings;
        };

        namespace AS3
        {
            class Object;
            class Traits;
            class Value;
            class VMAbcFile;

            // src: PDB 1.10.155 (enumeration)
            enum BuiltinType
            {
                BuiltinType_Unused
            };

            // src: PDB 1.10.155 (class, base)
            class StringManager : public ASStringBuiltinManagerT<BuiltinType, 65>
            {
            };

            namespace Abc
            {
                struct TraitInfo;
            }

            namespace ClassTraits
            {
                class Traits;
            }

            namespace Abc
            {
                // src: PDB 1.10.155 (enumeration and enumerators)
                enum NamespaceKind
                {
                    NS_Undefined = -1,
                    NS_Public,
                    NS_Protected,
                    NS_StaticProtected,
                    NS_Private,
                    NS_Explicit,
                    NS_PackageInternal
                };
            }

            // src: PDB 1.10.155 (class, base, member RefCount; the gap holds the state word)
            class GASRefCountBase
            {
            public:
                virtual ~GASRefCountBase();

                unsigned char unknown008[0x18];
                mutable unsigned long RefCount;
            };

            class VM;

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base, members Kind, IsInterface, VMRef and Uri, GetKind, GetUri); the members after Uri are one gap
                    class Namespace : public GASRefCountBase
                    {
                    public:
                        Abc::NamespaceKind GetKind() const { return static_cast<Abc::NamespaceKind>(Kind); }
                        const ASString& GetUri() const { return Uri; }

                    private:
                        __int64 Kind : 4;
                        unsigned __int64 IsInterface : 1;
                        VM& VMRef;
                        ASString Uri;
                        unsigned char unknown048[0x30];
                    };
                }
            }

            // src: PDB 1.10.155 (class template, member pObject)
            template <class T>
            class SPtr
            {
            public:
                T* GetPtr() const { return pObject; }
                T& operator*() const { return *pObject; }

                T* pObject;
            };

            // src: PDB 1.10.155 (class, members StringManagerRef and ProxyNamespace, GetStringManager, GetProxyNamespace); the rest is gaps
            class VM
            {
            public:
                StringManager& GetStringManager() const { return StringManagerRef; }
                Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }

            private:
                unsigned char unknown000[0x10];
                StringManager& StringManagerRef;
                unsigned char unknown018[0x1a8];
                SPtr<Instances::fl::Namespace> ProxyNamespace;
                unsigned char unknown1c8[0x108];
            };

            // src: PDB 1.10.155 (class, member Result, the constructors, the destructor)
            class CheckResult
            {
            public:
                CheckResult(bool result) : Result(result) {}
                CheckResult(const CheckResult& other) : Result(other.Result) {}
                ~CheckResult() {}

            private:
                bool Result;
            };

            // src: PDB 1.10.155 (class, member Index, the constructor, operator<, Get, IsValid)
            class AbsoluteIndex
            {
            public:
                explicit AbsoluteIndex(__int64 ind) : Index(ind) {}

                AbsoluteIndex& operator=(const AbsoluteIndex& other)
                {
                    Index = other.Index;
                    return *this;
                }
                bool operator<(unsigned __int64 other)
                {
                    return Index < 0 ? true : static_cast<unsigned __int64>(Index) < other;
                }
                unsigned long Get() const { return static_cast<unsigned long>(Index); }
                bool IsValid() const { return Index >= 0; }

            protected:
                __int64 Index;
            };

            // src: PDB 1.10.155 (class, the bit fields and members, GetValueInd)
            class SlotInfo
            {
            public:
                long GetValueInd() const { return ValueInd; }
                const Instances::fl::Namespace& GetNamespace() const { return *pNs; }

                long ReadOnly : 2;
                long DontEnum : 2;
                long DontDelete : 2;
                long Internal : 2;
                long CppBinding : 2;
                long BindType : 5;
                long ValueInd : 17;
                long Padding01;
                SPtr<const Instances::fl::Namespace> pNs;
                SPtr<const ClassTraits::Traits> CTraits;
                SPtr<VMAbcFile> File;
                const Abc::TraitInfo* TI;
            };

            // src: PDB 1.10.155 (class, members FirstOwnSlotNum, Parent, VArray and Set, the nested Pair, GetSlotInfo,
            // FindSlotInfoIndex, FindSlotInfo)
            class Slots
            {
            public:
                const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
                {
                    if (ind < FirstOwnSlotNum)
                        return Parent->GetSlotInfo(ind);

                    return VArray[ind.Get() - FirstOwnSlotNum].Value;
                }

                const unsigned long* FindSlotValues(const ASString& name) const;

                __int64 GetPrevSlotIndex(__int64 ind) const
                {
                    if (static_cast<unsigned __int64>(ind) < FirstOwnSlotNum)
                        return Parent->GetPrevSlotIndex(ind);

                    return VArray[ind - FirstOwnSlotNum].Prev;
                }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    AbsoluteIndex ind = FindSlotInfoIndex(name, ns);

                    return (ind.IsValid() ? &GetSlotInfo(ind) : 0);
                }

            protected:
                AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

            private:
                struct Pair
                {
                    SPtr<ASStringNode> Key;
                    __int64 Prev;
                    SlotInfo Value;
                };

                unsigned __int64 FirstOwnSlotNum;
                const Slots* Parent;
                ArrayLH<Pair, 332, ArrayDefaultPolicy> VArray;
                void* Set;
            };

            // src: PDB 1.10.155 (class, bases, GetVM, FindSlotInfo)
            class Traits : public GASRefCountBase, public Slots
            {
            public:
                VM& GetVM() const { return *pVM; }

                const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
                {
                    return Slots::FindSlotInfo(name, ns);
                }

                AbsoluteIndex FirstOwnSlotInd;
                unsigned char unknown060[0x20];
                VM* pVM;
                unsigned char unknown088[0x40];
            };

            // src: PDB 1.10.155 (class, base, member pTraits, GetTraits, GetVM, GetStringManager); the members after it are gaps
            class Object : public GASRefCountBase
            {
            public:
                const Traits& GetTraits() const { return *pTraits; }
                VM& GetVM() const { return GetTraits().GetVM(); }
                StringManager& GetStringManager() const { return GetVM().GetStringManager(); }

                SPtr<Traits> pTraits;
                unsigned char unknown030[0x10];
            };

            // src: PC_PDB_2019 0x14209c580 (function name, parameter names)
            // @f4-second-body 0x14209c580
            // written after the Scaleform GFx 4.3 source
            AbsoluteIndex Slots::FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const
            {
                // The namespace must match as well: one object can hold equally named slots of different namespaces
                const unsigned long* found = FindSlotValues(name);

                if (found)
                {
                    for (__int64 cursor = *found; cursor >= 0; cursor = GetPrevSlotIndex(cursor))
                    {
                        const AbsoluteIndex slot(cursor);
                        const SlotInfo& record = GetSlotInfo(slot);
                        const Instances::fl::Namespace& recordNs = record.GetNamespace();

                        if (recordNs.GetKind() == ns.GetKind())
                        {
                            switch (ns.GetKind())
                            {
                            case Abc::NS_Protected:
                                return slot;
                            case Abc::NS_Private:
                                if (&ns == &recordNs)
                                    return slot;
                                break;
                            default:
                                if (recordNs.GetUri() == ns.GetUri())
                                    return slot;
                                break;
                            }
                        }
                    }
                }

                return AbsoluteIndex(-1);
            }

            // src: PDB 1.10.155 (class, base)
            class Instance : public Object
            {
            };

            namespace Instances
            {
                namespace fl
                {
                    // src: PDB 1.10.155 (class, base)
                    class Object : public Instance
                    {
                    };
                }

                namespace fl_utils
                {
                    // src: PDB 1.10.155 (class, base, the cached method slot numbers, GetMethodInd)
                    class Proxy : public fl::Object
                    {
                    protected:
                        long GetMethodInd(const char* name) const;

                    private:
                        long callPropertyInd;
                        long deletePropertyInd;
                        long getDescendantsInd;
                        long getPropertyInd;
                        long hasPropertyInd;
                        long isAttributeInd;
                        long nextNameInd;
                        long nextNameIndexInd;
                        long nextValueInd;
                        long setPropertyInd;
                    };

                    // The slot number of one of the proxy's methods: its name is looked up in the object's traits, under the proxy namespace
                    // src: PC_PDB_2019 0x1422a2d30 (function name, parameter name)
                    // written after the Scaleform GFx 4.3 source
                    long Proxy::GetMethodInd(const char* name) const
                    {
                        VM& machine = GetVM();
                        StringManager& strings = GetStringManager();
                        Instances::fl::Namespace& proxyNs = machine.GetProxyNamespace();
                        const Traits& traits = GetTraits();
                        const SlotInfo* slot = traits.FindSlotInfo(strings.CreateConstString(name), proxyNs);
                        return slot->GetValueInd();
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1422a2d30

// @f4 0x1422a2f30
namespace f4m_1422a2f30 {
// src: PC_PDB_2019 0x1422a2f30
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Obj/Utils/AS3_Obj_Utils_Proxy.cpp:183,410
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/AS3_Index.h, AS3_Slot.h, AS3_Traits.h, AS3_VM.h, AS3_Value.h
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASString.h, Src/Kernel/SF_Array.h, Src/Kernel/SF_ArrayPaged.h

namespace Scaleform {
typedef size_t              UPInt;
typedef ptrdiff_t           SPInt;
}
namespace Scaleform {
typedef unsigned short      UInt16;
typedef long                SInt32;
typedef unsigned long       UInt32;
}
namespace Scaleform {
    typedef double  Double;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
class MemoryHeap;
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataDH :
ArrayDataBase<T, Allocator, SizePolicy>
{
    MemoryHeap* pHeap;
};
template<class ArrayData> class ArrayBase
{
public:
    const typename ArrayData::ValueType& operator[](UPInt index) const
    {
        return Data.Data[index];
    }

protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID = Stat_Default_Mem, class SizePolicy = ArrayDefaultPolicy>
class ArrayDH : public ArrayBase<ArrayDataDH<T, AllocatorDH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<typename T>
class ConstructorPagedMovCC : public ConstructorMov<T>
{
};
template<typename T, int SID> struct AllocatorPagedCC : AllocatorBaseLH<SID>, ConstructorPagedMovCC<T> {};
template<class T, int PageSh, int PtrPoolInc, class Allocator>
class ArrayPagedBase : public Allocator
{
    UPInt Size;
    UPInt NumPages;
    UPInt MaxPages;
    T** Pages;
};
template<typename T, int PageSh=6, int PtrPoolInc=64, int SID=Stat_Default_Mem>
class ArrayPagedCC :
    public ArrayPagedBase<T, PageSh, PtrPoolInc, AllocatorPagedCC<T, SID> >
{
    T DefaultValue;
};
}
namespace Scaleform { namespace Alg {
template <typename T> inline void Swap(T &a, T &b);
}}
namespace Scaleform {
template<class C, class HashF>
class HashsetEntry
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
template<class C, class U, class HashF>
struct HashNode
{
    struct NodeHashF
    {
    };
    struct NodeAltHashF
    {
    };
};
template<class C, class HashF>
class HashsetNodeEntry
{
};
template<class C, class HashF>
class HashsetCachedNodeEntry
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         class Allocator = AllocatorGH<C>,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF>,
         class Container =  HashSet<HashNode, typename HashNode::NodeHashF,
             typename HashNode::NodeAltHashF, Allocator,
             Entry> >
class Hash
{
};
template<class C, class U,
         class HashF = FixedSizeHash<C>,
         int SID = Stat_Default_Mem,
         class HashNode = Scaleform::HashNode<C,U,HashF>,
         class Entry = HashsetCachedNodeEntry<HashNode, typename HashNode::NodeHashF> >
class HashLH
    : public Hash<C, U, HashF, AllocatorLH<C, SID>, HashNode, Entry>
{
};
template<class C, class U, class HashF = FixedSizeHash<C>, int StatId = Stat_Default_Mem>
class HashUncachedLH
    : public HashLH<C, U, HashF, StatId, HashNode<C,U,HashF>,
                   HashsetNodeEntry<HashNode<C,U,HashF>, typename HashNode<C,U,HashF>::NodeHashF> >
{
};
}
namespace Scaleform {
class RefCountImplCore
{
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C>
class Ptr
{
    C* pObject;
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx {
class ASStringManager;
struct ASStringNode
{
    const char* pData;
    ASStringManager* pManager;
    union
    {
        ASStringNode* pLower;
        ASStringNode* pNextAlloc;
    };
    UInt32 RefCount;
    UInt32 HashFlags;
    unsigned Size;

    void AddRef() { ++RefCount; }

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }

    void ReleaseNode();
};

struct ASStringNodeHolder
{
    explicit ASStringNodeHolder(ASStringNode* node) : pNode(node) {}
    ASStringNode* pNode;
};

class ASConstString : protected ASStringNodeHolder
{
public:
    explicit ASConstString(ASStringNode* node) : ASStringNodeHolder(node) {}
};

class ASString : public ASConstString
{
public:
    explicit ASString(ASStringNode* node) : ASConstString(node)
    {
        pNode->AddRef();
    }

    ASString(const ASString& other) : ASConstString(other)
    {
        pNode->AddRef();
    }

    ~ASString()
    {
        pNode->Release();
    }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* str, UPInt length, UInt32 flags);

    ASString CreateConstString(const char* str)
    {
        return ASString(CreateConstStringNode(str, strlen(str), 0));
    }
};

template<class Builtin_Type, unsigned Builtin_Count>
class ASStringBuiltinManagerT
{
    ASStringNodeHolder Builtins[Builtin_Count];
    ASStringManager* pStringManager;
    const char** pStaticStrings;

public:
    ASString CreateConstString(const char* str) const
    {
        return pStringManager->CreateConstString(str);
    }
};
}}
namespace Scaleform { namespace GFx { namespace AS3 {
enum BuiltinType
{
    AS3Builtin_empty_,
    AS3Builtin_undefined,
    AS3Builtin_null,
    AS3Builtin_void,
    AS3Builtin_true,
    AS3Builtin_false,
    AS3Builtin_boolean,
    AS3Builtin_number,
    AS3Builtin_string,
    AS3Builtin_function,
    AS3Builtin_object,
    AS3Builtin_xml,
    AS3Builtin_unknown,
    AS3Builtin_hitArea,
    AS3Builtin_comma,
    AS3Builtin_zero,
    AS3Builtin_NaN,
    AS3Builtin_Infinity,
    AS3Builtin_minusInfinity_,
    AS3Builtin_objPrefix,
    AS3Builtin_squareBracketClose,
    AS3Builtin_namespace,
    AS3Builtin_global,
    AS3Builtin_length,
    AS3Builtin_toString,
    AS3Builtin_valueOf,
    AS3Builtin_Class,
    AS3Builtin_Date,
    AS3Builtin_activate,
    AS3Builtin_added,
    AS3Builtin_addedToStage,
    AS3Builtin_removed,
    AS3Builtin_removedFromStage,
    AS3Builtin_deactivate,
    AS3Builtin_enterFrame,
    AS3Builtin_frameConstructed,
    AS3Builtin_exitFrame,
    AS3Builtin_timer,
    AS3Builtin_timerComplete,
    AS3Builtin_complete,
    AS3Builtin_progress,
    AS3Builtin_socketData,
    AS3Builtin_open,
    AS3Builtin_init,
    AS3Builtin_render,
	AS3Builtin_resize,
    AS3Builtin_mouseCursorChange,
    AS3Builtin_click,
    AS3Builtin_doubleClick,
    AS3Builtin_mouseDown,
    AS3Builtin_mouseMove,
    AS3Builtin_mouseOut,
    AS3Builtin_mouseOver,
    AS3Builtin_mouseUp,
    AS3Builtin_mouseWheel,
    AS3Builtin_rollOut,
    AS3Builtin_rollOver,
    AS3Builtin_keyDown,
    AS3Builtin_keyUp,
    AS3Builtin_gamePadAnalogChange,
    AS3Builtin_update,
	AS3Builtin_status,
    AS3Builtin_textInput,
    AS3Builtin_change,
    AS3Builtin_scroll,
    AS3BuiltinConst_Count_
};

class StringManager : public ASStringBuiltinManagerT<BuiltinType, AS3BuiltinConst_Count_>
{
};
}}}
namespace Scaleform
{
enum { Mem_Stat = GFx::StatMV_VM };
}
namespace Scaleform { namespace GFx { namespace AS3
{
class Object;
class Class;
class VM;
template <typename T>
class SPtr
{
public:
    typedef T       ObjType;
public:
    operator ObjType*() const
    {
        return pObject;
    }

    ObjType& operator*() const { return *pObject; }
private:
    mutable ObjType* pObject;
};
namespace ClassTraits
{
    class Traits;
}
struct ThunkInfo;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class Traits;
class WeakProxy;
namespace Instances
{
    class Function;
    class ThunkFunction;
}
namespace Instances {
    namespace fl
    {
        class Namespace;
    }
}
namespace InstanceTraits
{
    class Traits;
}
class CheckResult
{
public:
    operator bool() const
    {
        return Result;
    }
private:
    bool Result;
};
class Value
{
public:
    enum KindType
    {
        kUndefined = 0,
        kBoolean,
        kInt,
        kUInt,
        kNumber,
        kThunk,
        kMethodInd,
        kVTableInd,
        kInstanceTraits,
        kClassTraits,
        kString,
        kNamespace,
        kObject,
        kClass,
        kFunction,
        kThunkFunction,
        kThunkClosure,
        kVTableIndClosure,
    };
public:
    inline
    Value() : Flags(kUndefined)
    {
    }
    explicit Value(UInt32 v) : Flags(kUInt), value(v) {}
    ~Value()
    {
        Release();
    }
public:
    void Swap(Value& other);
public:
    bool IsWeakRef() const { return (Flags & weakRefMask) != 0; }
public:
    enum { kindMask = 0x1F, valueTypeMask = 0x60, valueTypeOffset = 5, withMask = 0x100, weakRefMask = 0x200, artClassMask = 0x400, superCallMask = 0x800 };
    inline
    KindType GetKind() const
    {
        return static_cast<KindType>(Flags & kindMask);
    }
public:
    CheckResult Convert2UInt32(UInt32& result) const;
public:
    static bool IsRefCounted(const KindType k) { return k > kClassTraits; }
    bool IsRefCounted() const { return IsRefCounted(GetKind()); }
private:
    void ReleaseInternal();
    void ReleaseWeakRef();
    inline
    void Release()
    {
        if (IsRefCounted())
        {
            if (IsWeakRef())
                ReleaseWeakRef();
            else
                ReleaseInternal();
        }
    }
private:
    union Extra
    {
        Extra() : pWeakProxy(0) {}
        Extra(WeakProxy* v) : pWeakProxy(v) {}
        WeakProxy* pWeakProxy;
    };
    union V1U
    {
        bool VBool;
        SInt32 VInt;
        UInt32 VUInt;
        ASStringNode* VStr;
        Object* VObj;
        Class* VClass;
        Instances::Function* VFunct;
        const ThunkInfo* VThunk;
        Instances::ThunkFunction* VThunkFunct;
        Instances::fl::Namespace* VNs;
        InstanceTraits::Traits* ITr;
        ClassTraits::Traits* CTr;
    };
    union V2U
    {
        Object* VObj;
        const Traits* pTraits;
    };
    struct VStruct
    {
        V1U _1;
        V2U _2;
    };
    union VU
    {
    public:
        VU() {}
        VU(UInt32 v) { VS._1.VUInt = v; }

        double VNumber;
        VStruct VS;
    };
private:
    UInt32  Flags;
    Extra   Bonus;
    VU      value;
};
// Q14: The constructor's kit symbol is missing. The hidden result pointer and Object* argument match Value::Value(Object*).
Value FUN_142065d50(Object* v);

template <int Stat> class RefCountCollector;
}}}
namespace Scaleform { namespace Alg {
template <>
inline
void Swap<GFx::AS3::Value>(GFx::AS3::Value& l, GFx::AS3::Value& r)
{
    l.Swap(r);
}
}}
namespace Scaleform { namespace GFx { namespace AS3
{
class AbsoluteIndex
{
public:
    explicit AbsoluteIndex(SPInt ind)
    : Index(ind)
    {
    }
    bool operator<(UPInt other) const
    {
        return Index < 0 ? true : static_cast<UPInt>(Index) < other;
    }

    UInt32 Get() const { return static_cast<UInt32>(Index); }
    bool IsValid() const { return Index >= 0; }

protected:
    SPInt Index;
};

class GlobalSlotIndex
{
public:
    explicit GlobalSlotIndex(UInt32 ind) : Index(ind) {}

    GlobalSlotIndex& operator=(const GlobalSlotIndex& other)
    {
        Index = other.Index;
        return *this;
    }

    UInt32 Get() const { return Index; }

protected:
    UInt32 Index;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3 {
template <int Stat = Stat_Default_Mem>
class RefCountBaseGC : public NewOverrideBase<Stat>
{
public:
    typedef class RefCountCollector<Stat> Collector;
    typedef void (*GcOp)(Collector* prcc, const RefCountBaseGC<Stat>** pchild );
private:
    union
    {
        mutable Collector*            _pRCC;
        mutable UPInt                 pRCCRaw;
    };
    union
    {
        mutable const RefCountBaseGC* pNext;
        mutable const RefCountBaseGC* pNextRoot;
    };
    union
    {
        mutable const RefCountBaseGC* pPrev;
        mutable const RefCountBaseGC* pPrevRoot;
    };
    mutable UInt32                    RefCount;
private:
    virtual void ForEachChild_GC(Collector* prcc, GcOp op) const = 0;
};
template <int Stat = Stat_Default_Mem>
class RefCountCollector : public RefCountBase<RefCountCollector<Stat>, Stat>
{
};
typedef RefCountBaseGC<Mem_Stat> GASRefCountBaseType;
class GASRefCountBase : public GASRefCountBaseType
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
    class CallFrame;
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable;
class VMAbcFile;
namespace Abc { class TraitInfo; }

class SlotInfo
{
public:
    SInt32 GetValueInd() const { return static_cast<SInt32>(ValueInd); }

private:
    SInt32 ReadOnly : 2;
    SInt32 DontEnum : 2;
    SInt32 DontDelete : 2;
    SInt32 Internal : 2;
    SInt32 CppBinding : 2;
    SInt32 BindType : 5;
    SInt32 ValueInd : 17;
    SInt32 Padding01;
    SPtr<const Instances::fl::Namespace> pNs;
    mutable SPtr<const ClassTraits::Traits> CTraits;
    SPtr<VMAbcFile> File;
    const Abc::TraitInfo* TI;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
enum BuiltinTraitsType
{
    Traits_Unknown,
    Traits_Boolean,
    Traits_SInt,
    Traits_UInt,
    Traits_Number,
    Traits_String,
    Traits_Namespace,
    Traits_Array,
    Traits_ByteArray,
    Traits_Date,
    Traits_Function,
    Traits_Dictionary,
    Traits_Vector_int,
    Traits_Vector_uint,
    Traits_Vector_double,
    Traits_Vector_String,
    Traits_Vector_object,
    Traits_QName,
    Traits_XML,
    Traits_XMLList,
    Traits_Activation,
    Traits_Catch,
    Traits_DisplayObject_Begin,
    Traits_DisplayObject = Traits_DisplayObject_Begin,
    Traits_InteractiveObject,
    Traits_Shape,
    Traits_MorphShape,
    Traits_AVM1Movie,
    Traits_Bitmap,
    Traits_SimpleButton,
    Traits_DisplayObjectContainer,
    Traits_Sprite,
    Traits_MovieClip,
    Traits_Stage,
    Traits_Loader,
    Traits_DisplayObject_End
};
class Object : public GASRefCountBase
{
public:
    struct DynAttrsKey
    {
        struct HashFunctor
        {
        };
    };
    typedef HashLH<DynAttrsKey, Value, DynAttrsKey::HashFunctor> DynAttrsType;
public:
    const Traits& GetTraits() const
    {
        return *pTraits;
    }
    VM& GetVM() const;
    VTable& GetVT() const;
protected:
    struct UserDataHolder : public NewOverrideBase<StatMV_VM_Instance_Mem>
    {
    };
private:
    SPtr<Traits>    pTraits;
    DynAttrsType    DynAttrs;
    UserDataHolder* pUserDataHolder;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class ASStringNodePtrHashFunc
{
};
class Slots
{
public:
    typedef HashUncachedLH<Ptr<ASStringNode>, UInt32, ASStringNodePtrHashFunc, StatMV_VM_SlotInfoHash_Mem> SetType;

    const SlotInfo& GetSlotInfo(AbsoluteIndex ind) const
    {
        if (ind < FirstOwnSlotNum)
            return Parent->GetSlotInfo(ind);
        return VArray[ind.Get() - FirstOwnSlotNum].Value;
    }

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        AbsoluteIndex ind = FindSlotInfoIndex(name, ns);
        return ind.IsValid() ? &GetSlotInfo(ind) : 0;
    }

protected:
    AbsoluteIndex FindSlotInfoIndex(const ASString& name, const Instances::fl::Namespace& ns) const;

private:
    struct Pair
    {
        Ptr<ASStringNode> Key;
        SPInt Prev;
        SlotInfo Value;
    };
    typedef ArrayLH<Pair, StatMV_VM_SlotInfo_Mem> VArrayType;
    UPInt           FirstOwnSlotNum;
    const Slots*    Parent;
    VArrayType      VArray;
    SetType         Set;
};
class Traits : public GASRefCountBase, public Slots
{
public:
    VM& GetVM() const
    {
        return *pVM;
    }
    VTable& GetVT() const;

    const SlotInfo* FindSlotInfo(const ASString& name, const Instances::fl::Namespace& ns) const
    {
        return Slots::FindSlotInfo(name, ns);
    }

protected:
    AbsoluteIndex       FirstOwnSlotInd;
    UPInt               FixedValueSlotNumber;
private:
    unsigned            MemSize;
    mutable SPInt       Flags;
    BuiltinTraitsType   TraitsType;
    VM*                 pVM;
};
inline
VTable& Object::GetVT() const
{
    return GetTraits().GetVT();
}
inline
VM& Object::GetVM() const
{
    return GetTraits().GetVM();
}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace InstanceTraits
{
    class Traits : public AS3::Traits
    {
    };
}
class Instance : public AS3::Object
{
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl
{
    class Object : public Instance
    {
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class FlashUI;
class XMLSupport;
class ASRefCountCollector;
class VMAppDomain;
namespace Instances { namespace fl { class GlobalObject; } }

class VSBase
{
protected:
    Value* pCurrent;
    Value* pStack;
};

class ValueStack : public VSBase
{
    struct Page;
    Page* pCurrentPage;
    Page* pReserved;
};

class VRFBase
{
protected:
    UInt16 ReservedNum;
    Value* pRF;
};

class ValueRegisterFile : public VRFBase
{
    struct Page;
    UInt16 MaxReservedPageSize;
    UInt16 MaxAllocatedPageSize;
    Page* pCurrentPage;
    Page* pReserved;
};

typedef ValueStack OpStackType;
typedef ValueRegisterFile RegistersType;
typedef ArrayDH<Value> ScopeStackType;
typedef ArrayLH<Instances::fl::GlobalObject*> TGlobalObjects;

namespace Abc
{
    class MbiInd
    {
        UPInt Index;
    };
}

class CallFrame : public NewOverrideBase<StatMV_VM_CallFrame_Mem>
{
    bool DiscardResult;
    bool ACopy;
    UPInt ScopeStackBaseInd;
    const UPInt* CP;
    ValueRegisterFile* pRegisterFile;
    MemoryHeap* pHeap;
    VMAbcFile* pFile;
    Abc::MbiInd MBIIndex;
    const ScopeStackType* pSavedScope;
    const Traits* OriginationTraits;
    ScopeStackType* pScopeStack;
    Value* PrevInitialStackPos;
    SPtr<Instances::fl::Namespace> DefXMLNamespace;
    Value* PrevFirstStackPos;
    Value Invoker;
};

class VM : public NewOverrideBase<StatMV_VM_VM_Mem>
{
public:
    virtual ~VM();

    StringManager& GetStringManager() const { return StringManagerRef; }
    Instances::fl::Namespace& GetProxyNamespace() const { return *ProxyNamespace; }
    bool IsException() const { return HandleException; }

    void Execute(const Value& func, const Value& _this,
                 Value& result, unsigned argc, const Value* argv)
    {
        Value _result;
        ExecuteInternalUnsafe(func, _this, _result, argc, argv);
        Alg::Swap(_result, result);
    }

private:
    void ExecuteInternalUnsafe(const Value& func, const Value& _this, Value& result,
                               unsigned argc, const Value* argv, bool result_on_stack = false);

    class GCGuard
    {
        ASRefCountCollector& GC;
    };

    typedef ArrayPagedCC<CallFrame, 6, 64, StatMV_VM_VM_Mem> CallStackType;

    bool Initialized;
    bool InDestructor;
    bool LoadingAbcFile;
    AS3::StringManager& StringManagerRef;
    GCGuard GC;
    FlashUI& UI;
    int InInitializer;
    MemoryHeap* const MHeap;
    SPtr<XMLSupport> XMLSupport_;
    OpStackType OpStack;
    RegistersType RegisterFile;
    ScopeStackType ScopeStack;
    bool HandleException;
    Value ExceptionObj;
    TGlobalObjects GlobalObjects;
    CallStackType CallStack;
    SPtr<VMAppDomain> SystemDomain;
    SPtr<VMAppDomain> CurrentDomain;
    SPtr<Instances::fl::Namespace> PublicNamespace;
    SPtr<Instances::fl::Namespace> AS3Namespace;
    SPtr<Instances::fl::Namespace> VectorNamespace;
    SPtr<Instances::fl::Namespace> ProxyNamespace;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    class Proxy : public Instances::fl::Object
    {
    protected:
        virtual GlobalSlotIndex GetNextDynPropIndex(GlobalSlotIndex ind) const;
    public:
        mutable SInt32  callPropertyInd;
        mutable SInt32  deletePropertyInd;
        mutable SInt32  getDescendantsInd;
        mutable SInt32  getPropertyInd;
        mutable SInt32  hasPropertyInd;
        mutable SInt32  isAttributeInd;
        mutable SInt32  nextNameInd;
        mutable SInt32  nextNameIndexInd;
        mutable SInt32  nextValueInd;
        mutable SInt32  setPropertyInd;
    };
}}
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
class VTable : public NewOverrideBase<StatMV_VM_VTable_Mem>
{
public:
    Value GetValue(AbsoluteIndex ind) const;
};
}}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Instances { namespace fl_utils
{
    GlobalSlotIndex Proxy::GetNextDynPropIndex(GlobalSlotIndex ind) const
    {
        GlobalSlotIndex gind(0);
        VM& vm = GetVM();

        // Q14: The original unity build inlines Proxy::GetMethodInd for this literal.
        if (nextNameIndexInd < 0)
        {
            StringManager& sm = vm.GetStringManager();
            Instances::fl::Namespace& ns = vm.GetProxyNamespace();
            const Traits& tr = GetTraits();
            const SlotInfo* si = tr.FindSlotInfo(sm.CreateConstString("nextNameIndex"), ns);
            nextNameIndexInd = si->GetValueInd();
        }

        const Value funct = GetVT().GetValue(AbsoluteIndex(nextNameIndexInd));
        Value next;
        const Value args[1] = {Value(ind.Get())};

        vm.Execute(funct, FUN_142065d50(const_cast<Proxy*>(this)), next, 1, args);

        if (!vm.IsException())
        {
            UInt32 next_ind;
            if (next.Convert2UInt32(next_ind))
                gind = GlobalSlotIndex(next_ind);
        }

        return gind;
    }
}}
}}}
}   // namespace f4m_1422a2f30
