// src/f4staging/f4blk_1423b0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x1423be100
namespace f4m_1423be100 {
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

namespace Instances { namespace fl_geom { 
class Vector3D : public AS3::Object
{
};
}}

}}}

extern const Scaleform::GFx::AS3::TypeInfo DAT_142f08db8;

namespace Scaleform { namespace GFx { namespace AS3 {

template <>
struct ClassTypeInfo<Instances::fl_geom::Vector3D>
{
    static const TypeInfo& Get() { return DAT_142f08db8; }
};

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_geom::Vector3D::*DAT_1465927c0)(bool& result, Instances::fl_geom::Vector3D* a0, bool a1);

// src: PC_PDB_2019 0x1423be100
template <>
void ThunkFunc2<Instances::fl_geom::Vector3D, 15, bool, Instances::fl_geom::Vector3D*, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
    unsigned argc, const Value* argv)
{
    Instances::fl_geom::Vector3D* obj = static_cast<Instances::fl_geom::Vector3D*>(_this.GetObject());
    UnboxArgR2<bool, Instances::fl_geom::Vector3D*, bool> args(vm, result, argc, argv);
    if (vm.IsException())
        return;
    (obj->*DAT_1465927c0)(args.r, args.a0, args.a1);
}
}   // namespace f4m_1423be100

// @f4 0x1423be220
namespace f4m_1423be220 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f09120;
extern void (*DAT_146592c70)(int64_t key, void* argument, void* value);
extern int DAT_146592c78;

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
void FUN_1423be220(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f09120, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592c70(DAT_146592c78 + base, argument, value);
    }
}
}   // namespace f4m_1423be220

// @f4 0x1423be350
namespace f4m_1423be350 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f08db8;
extern void (*DAT_1465927d0)(int64_t key, void* argument, void* value);
extern int DAT_1465927d8;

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
void FUN_1423be350(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f08db8, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_1465927d0(DAT_1465927d8 + base, argument, value);
    }
}
}   // namespace f4m_1423be350

// @f4 0x1423be490
namespace f4m_1423be490 {
extern double FUN_1421ae900();
struct CheckResult_1423be490 { bool result; };
struct Value_1423be490;
struct VM_1423be490;
extern CheckResult_1423be490* FUN_1420872e0(const Value_1423be490* val, CheckResult_1423be490* cr, double& out);
extern bool FUN_142086f10(const Value_1423be490* val);
extern void FUN_1420852c0(VM_1423be490* vm, const void* ti, Value_1423be490* dst, const Value_1423be490* src);
extern uint8_t DAT_142f08db8[];
extern void FUN_1420c6b30(Value_1423be490* val);
extern void FUN_1420c6890(Value_1423be490* val);

struct VU_1423be490 {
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
    __forceinline VU_1423be490() {}
__forceinline VU_1423be490(bool v) : vbool(v) {}
};

struct Value_1423be490 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423be490 value;
    __forceinline Value_1423be490() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1423be490() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    __forceinline void AssignUnsafe(bool v) {
        flags = (flags & ~0x1Fu) | 1u;
        value = VU_1423be490(v);
    }
};

struct VM_1423be490 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423be490 { uint64_t a; };
struct BaseB_1423be490 { uint64_t b; };
struct Target_1423be490 : BaseA_1423be490, BaseB_1423be490 {};

typedef void (Target_1423be490::*MethodPtr_1423be490)(bool&, void*, double, bool);
extern MethodPtr_1423be490 DAT_1465927e0;

struct UnboxBase_1423be490 {
    VM_1423be490* vm; Value_1423be490* result; bool r;
    __forceinline UnboxBase_1423be490(VM_1423be490& v, Value_1423be490& res) : vm(&v), result(&res), r(false) {}
    __forceinline ~UnboxBase_1423be490() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_1423be490 : UnboxBase_1423be490 {
    void* a1;

    __forceinline UnboxArgV1_1423be490(VM_1423be490& v, Value_1423be490& res, uint32_t argc, const Value_1423be490* argv, void* d1)
        : UnboxBase_1423be490(v, res), a1(d1) {
        if (argc > 0) {
            Value_1423be490 tmp;
            FUN_1420852c0(&v, DAT_142f08db8, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_1423be490 : UnboxArgV1_1423be490 {
    double a2;

    __forceinline UnboxArgV2_1423be490(VM_1423be490& v, Value_1423be490& res, uint32_t argc, const Value_1423be490* argv, void* d1, double d2)
        : UnboxArgV1_1423be490(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1423be490 cr; FUN_1420872e0(&argv[1], &cr, a2);
        }
    }
};
struct UnboxArgV3_1423be490 : UnboxArgV2_1423be490 {
    bool a3;

    __forceinline UnboxArgV3_1423be490(VM_1423be490& v, Value_1423be490& res, uint32_t argc, const Value_1423be490* argv, void* d1, double d2, bool d3)
        : UnboxArgV2_1423be490(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            a3 = FUN_142086f10(&argv[2]);
        }
    }
};

struct ThunkInfo_1423be490 {};

struct ThunkFunc3_1423be490 {
    static void Func(const ThunkInfo_1423be490& ti, VM_1423be490& vm, const Value_1423be490& _this, Value_1423be490& result, uint32_t argc, const Value_1423be490* argv);
};

// src: PC_PDB_2019 0x1423be490
void ThunkFunc3_1423be490::Func(const ThunkInfo_1423be490& ti, VM_1423be490& vm, const Value_1423be490& _this, Value_1423be490& result, uint32_t argc, const Value_1423be490* argv) {
    Target_1423be490* obj = (Target_1423be490*)_this.value.vptr.p1;
    UnboxArgV3_1423be490 args(vm, result, argc, argv, 0, FUN_1421ae900(), false);
    if (!vm.handleException) {
        (obj->*DAT_1465927e0)(args.r, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_1423be490

// @f4 0x1423be7c0
namespace f4m_1423be7c0 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f09120;
extern void (*DAT_146592cb0)(int64_t key, void* argument, void* value);
extern int DAT_146592cb8;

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
void FUN_1423be7c0(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f09120, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_146592cb0(DAT_146592cb8 + base, argument, value);
    }
}
}   // namespace f4m_1423be7c0

// @f4 0x1423be870
namespace f4m_1423be870 {
// src: PC_PDB_2019 0x1423be870
// Scaleform AS3 thunk for Point class method 0 (two Point arguments, returning a Number): unboxes both arguments
// (null when missing); unless the VM is handling an exception the method is called through the thunk's
// member-function pointer and, again unless it is, the number is boxed into the result value.

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Object;

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kNumber = 4,
        kKindMask = 0x1f
    };

    struct VU
    {
        double V1;
        void* V2;
    };

    Object* GetObject() const { return static_cast<Object*>(value.V2Obj); }

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(double v)
    {
        SetKind(kNumber);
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

namespace Classes
{
namespace fl_geom
{
class __multiple_inheritance Point;
}
}
namespace Instances
{
namespace fl_geom
{
class Point;
}
}

typedef void (Classes::fl_geom::Point::*PointMethod1423be870)(double& result, Instances::fl_geom::Point* a0,
                                                               Instances::fl_geom::Point* a1);
extern PointMethod1423be870 DAT_146592bb0;   // the thunk's method pointer (code, this adjustment)

template <class A0>
struct DefArgs1
{
    DefArgs1(const A0& ad0) : d0(ad0) {}

    A0 d0;
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0>
{
    DefArgs2(const A0& ad0, const A1& ad1) : DefArgs1<A0>(ad0), d1(ad1) {}

    A1 d1;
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
    ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0, class A1>
struct UnboxArgV2 : public UnboxArgV0<R>
{
    UnboxArgV2(VM& avm, Value& aresult, unsigned argc, Value* argv, const DefArgs2<A0, A1>& da);

    A0 a0;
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
void ThunkFunc2<Classes::fl_geom::Point, 0, double, Instances::fl_geom::Point*, Instances::fl_geom::Point*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Point* self = reinterpret_cast<Classes::fl_geom::Point*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Point*, Instances::fl_geom::Point*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Point*, Instances::fl_geom::Point*>(0, 0));
    if (!vm.IsException())
        (self->*DAT_146592bb0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423be870

// @f4 0x1423bea00
namespace f4m_1423bea00 {
namespace Scaleform {
namespace GFx {

namespace NumberUtil {
    double POSITIVE_INFINITY();
}

namespace AS3 {

struct ThunkInfo { uint64_t qUnused; };

class CheckResult {
public:
    bool bResult;
};

template <int Stat>
class RefCountBaseGC {
private:
    void ReleaseInternal() const;

public:
    uint64_t qHeader[4];
    mutable uint32_t RefCount;
    uint32_t Reserved;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffu;
    }
    void Release() const {
        if ((reinterpret_cast<uintptr_t>(this) & 1u) == 0u) {
            uint32_t c = RefCount;
            if ((c & 0x3fffffu) != 0u) {
                RefCount = c - 1u;
                ReleaseInternal();
            }
        }
    }
};

class Object : public RefCountBaseGC<328> {};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr(const SPtr& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr() {
        if (pObject) {
            pObject->Release();
        }
    }
};

class Value {
public:
    uint32_t Flags;
    uint32_t Reserved;
    uint64_t qFields;
    void* pObj;
    uint64_t qExtra;

    CheckResult Convert2Number(double& result) const;
    void AssignUnsafe(Object* v);

    template <class T>
    void AssignUnsafeSPtr(const SPtr<T>& v) {
        SPtr<T> tmp(v);
        AssignUnsafe(tmp.pObject);
    }
};

class VM {
public:
    uint64_t qState[21];
    uint8_t bException;

    bool IsException() const { return bException != 0; }
};

namespace Instances {
namespace fl_geom {
    class Point : public Object {};
}
}

namespace Classes {
namespace fl_geom {
    class BaseA { uint64_t qA; };
    class BaseB { uint64_t qB; };
    class Point : public BaseA, public BaseB {};
}
}

typedef void (Classes::fl_geom::Point::*PtMethod)(
    SPtr<Instances::fl_geom::Point>&,
    Instances::fl_geom::Point*,
    Instances::fl_geom::Point*,
    double);

extern "C" {
    extern PtMethod DAT_146592bc0;
}

template <class A1, class A2>
struct DefArgs2 {
    A1 a1;
    A2 a2;

    DefArgs2() : a1(0), a2(0) {}
};

template <class A1, class A2, class A3>
struct DefArgs3 : public DefArgs2<A1, A2> {
    A3 a3;

    DefArgs3() : DefArgs2<A1, A2>(), a3(NumberUtil::POSITIVE_INFINITY()) {}
};

template <class R>
struct UnboxResult {
    VM& vm;
    Value& result;
    R res;

    ~UnboxResult() {
        if (!vm.IsException()) {
            result.AssignUnsafeSPtr(res);
        }
    }
};

template <class R, class A1>
struct UnboxArgV1 : public UnboxResult<R> {
    A1 a1;
};

template <class R, class A1, class A2>
struct UnboxArgV2 : public UnboxArgV1<R, A1> {
    A2 a2;

    UnboxArgV2(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs2<A1, A2>& def);
};

template <class R, class A1, class A2, class A3>
struct UnboxArgV3 : public UnboxArgV2<R, A1, A2> {
    double a3;

    UnboxArgV3(VM& v, Value& r, unsigned int argc, const Value* argv, const DefArgs3<A1, A2, A3>& def, double def3)
        : UnboxArgV2<R, A1, A2>(v, r, argc, argv, def), a3(def3) {
        if (!v.IsException() && argc > 2) {
            argv[2].Convert2Number(a3);
        }
    }
};

template <class T, int N, class R, class A1, class A2, class A3>
struct ThunkFunc3 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423bea00
template <class T, int N, class R, class A1, class A2, class A3>
void ThunkFunc3<T, N, R, A1, A2, A3>::Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv) {
    T* pThis = static_cast<T*>(obj.pObj);
    DefArgs3<A1, A2, A3> def;
    UnboxArgV3<R, A1, A2, A3> args(vm, result, argc, argv, def, def.a3);
    if (!vm.IsException()) {
        (pThis->*DAT_146592bc0)(args.res, args.a1, args.a2, args.a3);
    }
}

template void ThunkFunc3<
    Classes::fl_geom::Point,
    1,
    SPtr<Instances::fl_geom::Point>,
    Instances::fl_geom::Point*,
    Instances::fl_geom::Point*,
    double>::Func(const ThunkInfo&, VM&, const Value&, Value&, unsigned int, const Value*);

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423bea00

// @f4 0x1423bec00
namespace f4m_1423bec00 {
// src: PC_PDB_2019 0x1423bec00
// Scaleform AS3 thunk for Rectangle method 15 (Number and Number arguments, returns a Boolean): unboxes the arguments (defaults
// when missing), calls the method through the thunk's member-function pointer unless the VM is handling an
// exception, then boxes the returned number into the result value.

namespace Scaleform
{
namespace GFx
{
namespace NumberUtil
{
double POSITIVE_INFINITY();
}

namespace AS3
{
namespace Instances
{
namespace fl_geom
{
class __multiple_inheritance Rectangle;
}
}

typedef void (Instances::fl_geom::Rectangle::*RectangleMethod1423bec00)(bool& result, double a0, double a1);
extern RectangleMethod1423bec00 DAT_146592cd0;   // the thunk's method pointer (code, this adjustment)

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
    CheckResult Convert2Number(double& result) const;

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
            argv[0].Convert2Number(a0);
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
            argv[1].Convert2Number(a1);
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
void ThunkFunc2<Instances::fl_geom::Rectangle, 15, bool, double, double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj,
                                                                    Value& result, unsigned int argc,
                                                                    const Value* argv)
{
    Instances::fl_geom::Rectangle* self = reinterpret_cast<Instances::fl_geom::Rectangle*>(obj.GetObject());
    UnboxArgV2<bool, double, double> args(
        vm, result, argc, argv,
        DefArgs2<double, double>(NumberUtil::POSITIVE_INFINITY(), NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_146592cd0)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423bec00

// @f4 0x1423bed30
namespace f4m_1423bed30 {
extern double FUN_1421ae900();
struct RefObj_1423bed30;
extern void FUN_1420c6790(RefObj_1423bed30* obj);
struct CheckResult_1423bed30 { bool result; };
struct Value_1423bed30;
extern CheckResult_1423bed30* FUN_1420872e0(const Value_1423bed30* val, CheckResult_1423bed30* cr, double& out);
extern void FUN_142081560(Value_1423bed30* val, RefObj_1423bed30* obj);

struct RefObj_1423bed30 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_1423bed30 {
    RefObj_1423bed30* pObject;

    __forceinline SPtr_1423bed30(RefObj_1423bed30* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_1423bed30(const SPtr_1423bed30& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_1423bed30() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_1423bed30* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

struct VU_1423bed30 {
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

struct Value_1423bed30 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423bed30 value;
    __forceinline void AssignUnsafe(const SPtr_1423bed30& v) {
        SPtr_1423bed30 tmp(v);
        FUN_142081560(this, tmp.pObject);
    }
};

struct VM_1423bed30 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423bed30 { uint64_t a; };
struct BaseB_1423bed30 { uint64_t b; };
struct Target_1423bed30 : BaseA_1423bed30, BaseB_1423bed30 {};

typedef void (Target_1423bed30::*MethodPtr_1423bed30)(SPtr_1423bed30&, double, double);
extern MethodPtr_1423bed30 DAT_146592bd0;

struct UnboxBase_1423bed30 {
    VM_1423bed30* vm;
    Value_1423bed30* result;
    SPtr_1423bed30 r;

    __forceinline UnboxBase_1423bed30(VM_1423bed30& v, Value_1423bed30& res)
        : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_1423bed30() {
        if (!vm->handleException) {
            result->AssignUnsafe(r);
        }
    }
};
struct UnboxArgV1_1423bed30 : UnboxBase_1423bed30 {
    double a1;

    __forceinline UnboxArgV1_1423bed30(VM_1423bed30& v, Value_1423bed30& res, uint32_t argc, const Value_1423bed30* argv, double d1)
        : UnboxBase_1423bed30(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1423bed30 cr; FUN_1420872e0(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_1423bed30 : UnboxArgV1_1423bed30 {
    double a2;

    __forceinline UnboxArgV2_1423bed30(VM_1423bed30& v, Value_1423bed30& res, uint32_t argc, const Value_1423bed30* argv, double d1, double d2)
        : UnboxArgV1_1423bed30(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_1423bed30 cr; FUN_1420872e0(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_1423bed30 {};

struct ThunkFunc2_1423bed30 {
    static void Func(const ThunkInfo_1423bed30& ti, VM_1423bed30& vm, const Value_1423bed30& _this, Value_1423bed30& result, uint32_t argc, const Value_1423bed30* argv);
};

// src: PC_PDB_2019 0x1423bed30
void ThunkFunc2_1423bed30::Func(const ThunkInfo_1423bed30& ti, VM_1423bed30& vm, const Value_1423bed30& _this, Value_1423bed30& result, uint32_t argc, const Value_1423bed30* argv) {
    Target_1423bed30* obj = (Target_1423bed30*)_this.value.vptr.p1;
    UnboxArgV2_1423bed30 args(vm, result, argc, argv, FUN_1421ae900(), FUN_1421ae900());
    if (!vm.handleException) {
        (obj->*DAT_146592bd0)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_1423bed30

// @f4 0x1423beea0
namespace f4m_1423beea0 {
struct Var_1423beea0;
struct Arr_1423beea0;

extern "C" {
void FUN_1420c6b30(Var_1423beea0* v);
void FUN_1420c6890(Var_1423beea0* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423beea0* out, void* arg);
void FUN_142081560(void* stack, Arr_1423beea0* arr);
void FUN_1420c6790(Arr_1423beea0* arr);
extern uint8_t DAT_142f08db8;
extern int32_t DAT_146592838;
extern void (*DAT_146592830)(void* self, Arr_1423beea0** out, void* arg);
}

struct VarType_1423beea0 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423beea0() : raw(0), complex(0) {}
};

struct Var_1423beea0 {
    VarType_1423beea0 type;
    void* val10;
    uint64_t val18;
    Var_1423beea0() {}
    ~Var_1423beea0() {
        uint32_t t = type.raw;
        if ((int32_t)(t & 0x1f) > 9) {
            if ((uint8_t)(t >> 9) & 1) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct Arr_1423beea0 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423beea0 {
    Arr_1423beea0* ptr;
    ArrPtr_1423beea0() : ptr(0) {}
    ~ArrPtr_1423beea0() {
        Arr_1423beea0* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423beea0(const ArrPtr_1423beea0& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423beea0 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423beea0 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423beea0 {
    void Set_1423beea0(const ArrPtr_1423beea0& a) {
        ArrPtr_1423beea0 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423beea0 {
    VM_1423beea0* vm;
    Stack_1423beea0* stack;
    ArrPtr_1423beea0 res;
    void* val;
    ~Ctx_1423beea0() {
        if (!vm->flag) {
            stack->Set_1423beea0(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423beea0(void* self, VM_1423beea0* vm, Handler_1423beea0* handler, Stack_1423beea0* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423beea0 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423beea0 v;
        FUN_1420852c0(vm, &DAT_142f08db8, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592830(obj + DAT_146592838, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423beea0
