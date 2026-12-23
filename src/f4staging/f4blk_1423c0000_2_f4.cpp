// src/f4staging/f4blk_1423c0000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423c2010
namespace f4m_1423c2010 {
// src: PC_PDB_2019 0x1423c2010

namespace Scaleform {
namespace GFx {

class ASStringManager;

struct ASStringNode {
    const char* pData;          // 00
    ASStringManager* pManager;  // 08
    ASStringNode* pLower;       // 10
    uint32_t RefCount;          // 18

    void AddRef() { ++RefCount; }
    void Release() {
        if (--RefCount == 0) {
            ReleaseNode();
        }
    }
    void ReleaseNode();
};

class ASString {
public:
    ASStringNode* pNode;

    ASString(ASStringNode* pnode) : pNode(pnode) {
        pNode->AddRef();
    }
    ASString(const ASString& src) : pNode(src.pNode) {
        pNode->AddRef();
    }
    ~ASString() {
        pNode->Release();
    }

    void SetNull();
};

class ASStringManager {
public:
    uint8_t pad00[0x68];
    ASStringNode NullStringNode; // 68

    ASStringNode* CreateConstStringNode(const char* pstr, size_t len, unsigned long strFlags);

    ASString CreateConstString(const char* pstr, size_t len) {
        ASString res(CreateConstStringNode(pstr, len, 0));
        return ASString(res);
    }
};

inline void ASString::SetNull() {
    ASStringNode* pnull = &pNode->pManager->NullStringNode;
    pnull->AddRef();
    pNode->Release();
    pNode = pnull;
}

namespace AS3 {

struct ThunkInfo;

class CheckResult {
public:
    bool Result;
    explicit CheckResult(bool r) : Result(r) {}
    operator bool() const { return Result; }
};

class Value {
public:
    uint32_t Flags;    // 00
    uint32_t pad04;    // 04
    uint64_t pad08;    // 08
    void* VObj;        // 10

    uint32_t GetKind() const { return Flags & 0x1F; }
    bool IsNull() const {
        uint32_t k = GetKind();
        return ((k >= 0xC && k <= 0xF) || k == 0xA) && VObj == 0;
    }

    CheckResult Convert2String(ASString& result) const;
};

struct StringManagerWrapper {
    uint8_t pad00[0x208];
    ASStringManager* pStringManager; // 208
};

class VM {
public:
    uint8_t pad00[0x10];
    StringManagerWrapper* pStringManagerRef; // 10
    uint8_t pad18[0x90];
    bool HandleException;                    // A8

    ASStringManager& GetStringManager() const {
        return *pStringManagerRef->pStringManager;
    }
    bool IsException() const { return HandleException; }
};

template <class T>
class SPtr {
public:
    T* pObject;

    SPtr() : pObject(0) {}
};

namespace Instances {
namespace fl {
class Object {
public:
    uint8_t pad00[8];
};
} // namespace fl
namespace fl_vec {
class Vector_object;
} // namespace fl_vec
namespace fl_geom {
class Matrix3DBase {
public:
    uint8_t pad00[8];
};
class Matrix3D : public fl::Object, public Matrix3DBase {
};
} // namespace fl_geom
} // namespace Instances

template <class R, class A1>
struct UnboxArgV1 {
    VM* pVm;
    Value* pResult;
    R RetVal;
    ASString Arg1;

    UnboxArgV1(VM& vm, Value& result, unsigned int argc, const Value* argv, const ASString& def1)
        : pVm(&vm), pResult(&result), RetVal(), Arg1(def1) {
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

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DDecomposeMethod)(
    SPtr<Instances::fl_vec::Vector_object>&, const ASString&);

extern Matrix3DDecomposeMethod DAT_146592910;

template <class T, int N, class R, class A1>
struct ThunkFunc1 {
    static void Func(const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

template <>
void ThunkFunc1<
    Instances::fl_geom::Matrix3D,
    10,
    SPtr<Instances::fl_vec::Vector_object>,
    const ASString&>::Func(
    const ThunkInfo&,
    VM& vm,
    const Value& obj,
    Value& result,
    unsigned int argc,
    const Value* argv) {
    Instances::fl_geom::Matrix3D* pThis = static_cast<Instances::fl_geom::Matrix3D*>(obj.VObj);
    ASString def = vm.GetStringManager().CreateConstString("eulerAngles", 11);
    UnboxArgV1<SPtr<Instances::fl_vec::Vector_object>, const ASString&> args(vm, result, argc, argv, def);
    if (!vm.IsException()) {
        (pThis->*DAT_146592910)(args.RetVal, args.Arg1);
    }
}

} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423c2010

// @f4 0x1423c2300
namespace f4m_1423c2300 {
struct Var_1423c2300;
struct Arr_1423c2300;

extern "C" {
void FUN_1420c6b30(Var_1423c2300* v);
void FUN_1420c6890(Var_1423c2300* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423c2300* out, void* arg);
void FUN_142081560(void* stack, Arr_1423c2300* arr);
void FUN_1420c6790(Arr_1423c2300* arr);
extern uint8_t DAT_142f08db8;
extern int32_t DAT_146592928;
extern void (*DAT_146592920)(void* self, Arr_1423c2300** out, void* arg);
}

struct VarType_1423c2300 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423c2300() : raw(0), complex(0) {}
};

struct Var_1423c2300 {
    VarType_1423c2300 type;
    void* val10;
    uint64_t val18;
    Var_1423c2300() {}
    ~Var_1423c2300() {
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

struct Arr_1423c2300 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423c2300 {
    Arr_1423c2300* ptr;
    ArrPtr_1423c2300() : ptr(0) {}
    ~ArrPtr_1423c2300() {
        Arr_1423c2300* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423c2300(const ArrPtr_1423c2300& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423c2300 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423c2300 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423c2300 {
    void Set_1423c2300(const ArrPtr_1423c2300& a) {
        ArrPtr_1423c2300 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423c2300 {
    VM_1423c2300* vm;
    Stack_1423c2300* stack;
    ArrPtr_1423c2300 res;
    void* val;
    ~Ctx_1423c2300() {
        if (!vm->flag) {
            stack->Set_1423c2300(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423c2300(void* self, VM_1423c2300* vm, Handler_1423c2300* handler, Stack_1423c2300* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423c2300 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423c2300 v;
        FUN_1420852c0(vm, &DAT_142f08db8, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592920(obj + DAT_146592928, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423c2300

// @f4 0x1423c24b0
namespace f4m_1423c24b0 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f0a070;
extern void (*DAT_1465926b0)(int64_t key, void* argument, void* value);
extern int DAT_1465926b8;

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
void FUN_1423c24b0(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f0a070, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_1465926b0(DAT_1465926b8 + base, argument, value);
    }
}
}   // namespace f4m_1423c24b0

// @f4 0x1423c27d0
namespace f4m_1423c27d0 {
struct Var_1423c27d0;
struct Arr_1423c27d0;

extern "C" {
void FUN_1420c6b30(Var_1423c27d0* v);
void FUN_1420c6890(Var_1423c27d0* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423c27d0* out, void* arg);
void FUN_142081560(void* stack, Arr_1423c27d0* arr);
void FUN_1420c6790(Arr_1423c27d0* arr);
extern uint8_t DAT_142f09120;
extern int32_t DAT_146592b48;
extern void (*DAT_146592b40)(void* self, Arr_1423c27d0** out, void* arg);
}

struct VarType_1423c27d0 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423c27d0() : raw(0), complex(0) {}
};

struct Var_1423c27d0 {
    VarType_1423c27d0 type;
    void* val10;
    uint64_t val18;
    Var_1423c27d0() {}
    ~Var_1423c27d0() {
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

struct Arr_1423c27d0 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423c27d0 {
    Arr_1423c27d0* ptr;
    ArrPtr_1423c27d0() : ptr(0) {}
    ~ArrPtr_1423c27d0() {
        Arr_1423c27d0* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423c27d0(const ArrPtr_1423c27d0& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423c27d0 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423c27d0 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423c27d0 {
    void Set_1423c27d0(const ArrPtr_1423c27d0& a) {
        ArrPtr_1423c27d0 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423c27d0 {
    VM_1423c27d0* vm;
    Stack_1423c27d0* stack;
    ArrPtr_1423c27d0 res;
    void* val;
    ~Ctx_1423c27d0() {
        if (!vm->flag) {
            stack->Set_1423c27d0(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423c27d0(void* self, VM_1423c27d0* vm, Handler_1423c27d0* handler, Stack_1423c27d0* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423c27d0 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423c27d0 v;
        FUN_1420852c0(vm, &DAT_142f09120, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592b40(obj + DAT_146592b48, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423c27d0

// @f4 0x1423c2c30
namespace f4m_1423c2c30 {
// src: PC_PDB_2019 0x1423c2c30
// Scaleform AS3 thunk for Matrix3D method 14 (a Matrix3D and a Number argument, result written straight into the
// result value): coerces the first argument to a Matrix3D (null when missing), converts the second (0 when
// missing, skipped after an exception), then, unless the VM is handling an exception, calls the method through the
// thunk's member-function pointer.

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
class Object;
class VM;
struct TypeInfo;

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
        kKindMask = 0x1f
    };

    enum KindType
    {
        kUndefined = 0
    };

    Value() : Flags(0), pBonus(0) {}
    ~Value()
    {
        if (IsRefCounted())
            Release();
    }

    KindType GetKind() const { return static_cast<KindType>(Flags & kKindMask); }
    bool IsRefCounted() const { return GetKind() > 9; }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    Object* GetObject() const { return pObj; }
    CheckResult Convert2Number(double& result) const;

private:
    void Release()
    {
        if (IsWeakRef())
            ReleaseWeakRef();
        else
            FUN_1420c6890();
    }
    void ReleaseWeakRef();
    void FUN_1420c6890();   // drops the reference of a counted value

public:
    uint32_t Flags;
    uint32_t pad04;
    void* pBonus;
    Object* pObj;
    void* pV2;
};

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

namespace Impl
{
void CoerceInternal(VM& vm, const TypeInfo& ti, Value& result, const Value& value);
}

namespace Instances
{
namespace fl_geom
{
class __multiple_inheritance Matrix3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Matrix3D;
}
}

extern const TypeInfo DAT_142f0a700;   // the Matrix3D class's type info

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DMethod1423c2c30)(const Value& result,
                                                                             Instances::fl_geom::Matrix3D* a0,
                                                                             double a1);
extern Matrix3DMethod1423c2c30 DAT_146592950;   // the thunk's method pointer (code, this adjustment)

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

template <class R>
struct UnboxArgV0;

template <>
struct UnboxArgV0<const Value>
{
    UnboxArgV0(VM& avm, Value& aresult) : vm(avm), r(aresult) {}

    VM& vm;
    Value& r;
};

template <class T>
inline void ReadArgObject(VM& vm, const TypeInfo& ti, const Value& arg, T*& result)
{
    Value coerced;
    Impl::CoerceInternal(vm, ti, coerced, arg);
    result = reinterpret_cast<T*>(coerced.GetObject());
}

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    UnboxArgV1(VM& avm, Value& aresult, unsigned argc, const Value* argv, const DefArgs1<A0>& da)
        : UnboxArgV0<R>(avm, aresult), a0(da.d0)
    {
        if (argc > 0)
            ReadArgObject(avm, DAT_142f0a700, argv[0], a0);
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
void ThunkFunc2<Instances::fl_geom::Matrix3D, 14, const Value, Instances::fl_geom::Matrix3D*,
                double>::Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc,
                                     const Value* argv)
{
    Instances::fl_geom::Matrix3D* self = reinterpret_cast<Instances::fl_geom::Matrix3D*>(obj.GetObject());
    UnboxArgV2<const Value, Instances::fl_geom::Matrix3D*, double> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_geom::Matrix3D*, double>(0, NumberUtil::POSITIVE_INFINITY()));
    if (!vm.IsException())
        (self->*DAT_146592950)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423c2c30

// @f4 0x1423c2d40
namespace f4m_1423c2d40 {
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
extern TypeInfo DAT_142f09120;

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
            Impl::FUN_1420852c0(vm, DAT_142f09120, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Rectangle*>(value.GetObject());
        }
    }

    Instances::fl_geom::Rectangle* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Rectangle::*DAT_146592b60)(bool& result, Instances::fl_geom::Rectangle* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void FUN_1423c2d40(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Rectangle, 18, bool, Instances::fl_geom::Rectangle*>::FUN_1423c2d40(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Rectangle* object = static_cast<Instances::fl_geom::Rectangle*>(thisValue.GetObject());
    UnboxArgV1<bool, Instances::fl_geom::Rectangle*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_146592b60)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423c2d40
