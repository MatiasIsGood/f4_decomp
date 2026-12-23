// src/f4staging/f4blk_1423b0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423bd350
namespace f4m_1423bd350 {
extern double FUN_1421ae900();
struct CheckResult_1423bd350 { bool result; };
struct Value_1423bd350;
struct VM_1423bd350;
extern CheckResult_1423bd350* FUN_1420872e0(const Value_1423bd350* val, CheckResult_1423bd350* cr, double& out);
extern void FUN_1420852c0(VM_1423bd350* vm, const void* ti, Value_1423bd350* dst, const Value_1423bd350* src);
extern uint8_t DAT_142f08db8[];
extern void FUN_1420c6b30(Value_1423bd350* val);
extern void FUN_1420c6890(Value_1423bd350* val);

struct VU_1423bd350 {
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
    __forceinline VU_1423bd350() {}
};

struct Value_1423bd350 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423bd350 value;
    __forceinline Value_1423bd350() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1423bd350() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct VM_1423bd350 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423bd350 { uint64_t a; };
struct BaseB_1423bd350 { uint64_t b; };
struct Target_1423bd350 : BaseA_1423bd350, BaseB_1423bd350 {};

typedef void (Target_1423bd350::*MethodPtr_1423bd350)(Value_1423bd350&, double, void*, void*);
extern MethodPtr_1423bd350 DAT_146592990;

struct UnboxBase_1423bd350 {
    VM_1423bd350* vm;
    Value_1423bd350* result;
    __forceinline UnboxBase_1423bd350(VM_1423bd350& v, Value_1423bd350& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_1423bd350 : UnboxBase_1423bd350 {
    double a1;

    __forceinline UnboxArgV1_1423bd350(VM_1423bd350& v, Value_1423bd350& res, uint32_t argc, const Value_1423bd350* argv, double d1)
        : UnboxBase_1423bd350(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1423bd350 cr; FUN_1420872e0(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_1423bd350 : UnboxArgV1_1423bd350 {
    void* a2;

    __forceinline UnboxArgV2_1423bd350(VM_1423bd350& v, Value_1423bd350& res, uint32_t argc, const Value_1423bd350* argv, double d1, void* d2)
        : UnboxArgV1_1423bd350(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            Value_1423bd350 tmp;
            FUN_1420852c0(&v, DAT_142f08db8, &tmp, &argv[1]);
            a2 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV3_1423bd350 : UnboxArgV2_1423bd350 {
    void* a3;

    __forceinline UnboxArgV3_1423bd350(VM_1423bd350& v, Value_1423bd350& res, uint32_t argc, const Value_1423bd350* argv, double d1, void* d2, void* d3)
        : UnboxArgV2_1423bd350(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            Value_1423bd350 tmp;
            FUN_1420852c0(&v, DAT_142f08db8, &tmp, &argv[2]);
            a3 = tmp.value.vptr.p1;
        }
    }
};

struct ThunkInfo_1423bd350 {};

struct ThunkFunc3_1423bd350 {
    static void Func(const ThunkInfo_1423bd350& ti, VM_1423bd350& vm, const Value_1423bd350& _this, Value_1423bd350& result, uint32_t argc, const Value_1423bd350* argv);
};

// src: PC_PDB_2019 0x1423bd350
void ThunkFunc3_1423bd350::Func(const ThunkInfo_1423bd350& ti, VM_1423bd350& vm, const Value_1423bd350& _this, Value_1423bd350& result, uint32_t argc, const Value_1423bd350* argv) {
    Target_1423bd350* obj = (Target_1423bd350*)_this.value.vptr.p1;
    UnboxArgV3_1423bd350 args(vm, result, argc, argv, FUN_1421ae900(), 0, 0);
    if (!vm.handleException) {
        (obj->*DAT_146592990)(*args.result, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_1423bd350

// @f4 0x1423bd770
namespace f4m_1423bd770 {
struct Var_1423bd770;
struct Arr_1423bd770;

extern "C" {
void FUN_1420c6b30(Var_1423bd770* v);
void FUN_1420c6890(Var_1423bd770* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423bd770* out, void* arg);
void FUN_142081560(void* stack, Arr_1423bd770* arr);
void FUN_1420c6790(Arr_1423bd770* arr);
extern uint8_t DAT_142f08db8;
extern int32_t DAT_146592798;
extern void (*DAT_146592790)(void* self, Arr_1423bd770** out, void* arg);
}

struct VarType_1423bd770 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423bd770() : raw(0), complex(0) {}
};

struct Var_1423bd770 {
    VarType_1423bd770 type;
    void* val10;
    uint64_t val18;
    Var_1423bd770() {}
    ~Var_1423bd770() {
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

struct Arr_1423bd770 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423bd770 {
    Arr_1423bd770* ptr;
    ArrPtr_1423bd770() : ptr(0) {}
    ~ArrPtr_1423bd770() {
        Arr_1423bd770* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423bd770(const ArrPtr_1423bd770& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423bd770 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423bd770 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423bd770 {
    void Set_1423bd770(const ArrPtr_1423bd770& a) {
        ArrPtr_1423bd770 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423bd770 {
    VM_1423bd770* vm;
    Stack_1423bd770* stack;
    ArrPtr_1423bd770 res;
    void* val;
    ~Ctx_1423bd770() {
        if (!vm->flag) {
            stack->Set_1423bd770(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423bd770(void* self, VM_1423bd770* vm, Handler_1423bd770* handler, Stack_1423bd770* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423bd770 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423bd770 v;
        FUN_1420852c0(vm, &DAT_142f08db8, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592790(obj + DAT_146592798, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423bd770

// @f4 0x1423bdbc0
namespace f4m_1423bdbc0 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f08db8;
extern void (*DAT_1465927a0)(int64_t key, void* argument, void* value);
extern int DAT_1465927a8;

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
void FUN_1423bdbc0(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f08db8, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_1465927a0(DAT_1465927a8 + base, argument, value);
    }
}
}   // namespace f4m_1423bdbc0

// @f4 0x1423bdd00
namespace f4m_1423bdd00 {
namespace Scaleform
{
namespace GFx
{

struct ASStringNode
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    int32_t RefCount;

    void ReleaseNode();

    void Release()
    {
        if (--RefCount == 0)
            ReleaseNode();
    }
};

class ASStringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, uint64_t length, unsigned long hashFlags);
};

class ASString
{
public:
    ASString(ASStringNode* pnode) : pNode(pnode)
    {
        if (++pNode->RefCount == 0)
            pNode->ReleaseNode();
    }

    ~ASString()
    {
        pNode->Release();
    }

    ASStringNode* pNode;
};

namespace AS3
{

namespace Instances
{
namespace fl_vec
{
class Vector_object;
}
namespace fl_geom
{
struct Matrix3DBase1 { uint64_t b1; };
struct Matrix3DBase2 { uint64_t b2; };
class Matrix3D : public Matrix3DBase1, public Matrix3DBase2 {};
}
}

class Value
{
public:
    struct VU
    {
        union
        {
            bool VBool;
            void* VObj;
        };
        uint64_t VHi;
    };

    void SetBool(bool b)
    {
        Flags = (Flags & 0xffffffe1u) | 1u;
        VU v;
        v.VBool = b;
        value = v;
    }

    uint32_t Flags;
    uint32_t pad04;
    uint64_t Bonus;
    VU value;
};

class StringManager
{
public:
    ASStringNode* CreateConstStringNode(const char* pstr, uint64_t length)
    {
        ASStringManager* pMgr = pASStringManager;
        return pMgr->CreateConstStringNode(pstr, length, 0);
    }

    uint8_t pad000[0x208];
    ASStringManager* pASStringManager;
};

class VM
{
public:
    StringManager& GetStringManager() { return StringManagerRef; }

    uint64_t unk00;
    uint64_t unk08;
    StringManager& StringManagerRef;
    uint8_t pad18[0x90];
    bool HandleException;
};

struct ThunkInfo
{
    uint64_t data[6];
};

template <class A1, class A2>
struct DefArgs2
{
    DefArgs2(A1 a1, ASStringNode* a2) : Arg1(a1)
    {
        Arg2 = a2;
        if (++a2->RefCount == 0)
            a2->ReleaseNode();
    }

    A1 Arg1;
    ASStringNode* Arg2;
};

template <class R>
class UnboxArgVBase
{
public:
    ~UnboxArgVBase()
    {
        if (!vm.HandleException)
            result.SetBool(ret);
    }

    VM& vm;
    Value& result;
    R ret;
};

template <class R, class A1, class A2>
class UnboxArgV2 : public UnboxArgVBase<R>
{
public:
    UnboxArgV2(VM& vm, Value& result, unsigned int argc, const Value* argv, const DefArgs2<A1, A2>& defs);

    A1 a1;
    ASString a2;
};

typedef void (Instances::fl_geom::Matrix3D::*Matrix3DMethod)(bool&, Instances::fl_vec::Vector_object*, const ASString&);

}
}
}

extern Scaleform::GFx::AS3::Matrix3DMethod DAT_1465929c0;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{

template <class T, int Id, class R, class A1, class A2>
struct ThunkFunc2
{
    static void Func(const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv);
};

// src: PC_PDB_2019 0x1423bdd00
template <>
void ThunkFunc2<Instances::fl_geom::Matrix3D, 21, bool, Instances::fl_vec::Vector_object*, const ASString&>::Func(
    const ThunkInfo&, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    void* self = obj.value.VObj;
    struct Guard { ASStringNode* p; ~Guard() { p->Release(); } } guard = {
        vm.GetStringManager().CreateConstStringNode("eulerAngles", 11)
    };
    UnboxArgV2<bool, Instances::fl_vec::Vector_object*, const ASString&> args(
        vm, result, argc, argv, DefArgs2<Instances::fl_vec::Vector_object*, const ASString&>(0, guard.p));
    if (!vm.HandleException)
    {
        (static_cast<Instances::fl_geom::Matrix3D*>(self)->*DAT_1465929c0)(args.ret, args.a1, args.a2);
    }
}

}
}
}
}   // namespace f4m_1423bdd00

// @f4 0x1423bde20
namespace f4m_1423bde20 {
namespace Scaleform {
namespace GFx {
namespace NumberUtil {
// Scaleform::GFx::NumberUtil::NaN  // src: modding community (Buffout 4 PDB)
double FUN_1421ae900();
}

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
class __multiple_inheritance Vector3D;
}
}

// The script result of a native method and the native value it is set from when the holder goes away.
// src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV0 {
    UnboxArgV0(VM& vm, Value& result) : vm(vm), result(result), r(NumberUtil::FUN_1421ae900()) {}

    ~UnboxArgV0()
    {
        if (!vm.IsException()) {
            result.SetNumber(r);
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

// Vector3D's type.  src: reasoned (the type CoerceInternal is given for the argument)
extern TypeInfo DAT_142f08db8;

namespace Impl {
// Scaleform::GFx::AS3::Impl::CoerceInternal  // src: modding community (Buffout 4 PDB)
void FUN_1420852c0(VM& vm, TypeInfo& type, Value& result, Value& value);
}

// A Vector3D argument: argv[0] coerced to a Vector3D when there is one, else null.  src: modding community (Buffout 4 PDB)
template <class R>
struct UnboxArgV1<R, Instances::fl_geom::Vector3D*> : UnboxArgV0<R> {
    UnboxArgV1(VM& vm, Value& result, uint32_t argc, Value* argv) : UnboxArgV0<R>(vm, result), a0()
    {
        if (argc > 0) {
            Value value;
            Impl::FUN_1420852c0(vm, DAT_142f08db8, value, argv[0]);
            a0 = static_cast<Instances::fl_geom::Vector3D*>(value.GetObject());
        }
    }

    Instances::fl_geom::Vector3D* a0;
};


// The method this thunk calls.  src: reasoned (a member function pointer: the function, then the this adjustment)
extern void (Instances::fl_geom::Vector3D::*DAT_1465927b0)(double& result, Instances::fl_geom::Vector3D* a0);

// Calls a native method with one argument from ActionScript.  src: modding community (Buffout 4 PDB)
template <class T, int N, class R, class A0>
struct ThunkFunc1 {
    static void Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv);
};

template <>
void ThunkFunc1<Instances::fl_geom::Vector3D, 14, double, Instances::fl_geom::Vector3D*>::Func(ThunkInfo& info, VM& vm, Value& thisValue, Value& result, uint32_t argc, Value* argv)
{
    Instances::fl_geom::Vector3D* object = static_cast<Instances::fl_geom::Vector3D*>(thisValue.GetObject());
    UnboxArgV1<double, Instances::fl_geom::Vector3D*> args(vm, result, argc, argv);
    if (!vm.IsException()) {
        (object->*DAT_1465927b0)(args.r, args.a0);
    }
}

}
}
}
}   // namespace f4m_1423bde20

// @f4 0x1423bdfc0
namespace f4m_1423bdfc0 {
struct Var_1423bdfc0;
struct Arr_1423bdfc0;

extern "C" {
void FUN_1420c6b30(Var_1423bdfc0* v);
void FUN_1420c6890(Var_1423bdfc0* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423bdfc0* out, void* arg);
void FUN_142081560(void* stack, Arr_1423bdfc0* arr);
void FUN_1420c6790(Arr_1423bdfc0* arr);
extern uint8_t DAT_142f08db8;
extern int32_t DAT_1465929d8;
extern void (*DAT_1465929d0)(void* self, Arr_1423bdfc0** out, void* arg);
}

struct VarType_1423bdfc0 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423bdfc0() : raw(0), complex(0) {}
};

struct Var_1423bdfc0 {
    VarType_1423bdfc0 type;
    void* val10;
    uint64_t val18;
    Var_1423bdfc0() {}
    ~Var_1423bdfc0() {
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

struct Arr_1423bdfc0 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423bdfc0 {
    Arr_1423bdfc0* ptr;
    ArrPtr_1423bdfc0() : ptr(0) {}
    ~ArrPtr_1423bdfc0() {
        Arr_1423bdfc0* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423bdfc0(const ArrPtr_1423bdfc0& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423bdfc0 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423bdfc0 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423bdfc0 {
    void Set_1423bdfc0(const ArrPtr_1423bdfc0& a) {
        ArrPtr_1423bdfc0 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423bdfc0 {
    VM_1423bdfc0* vm;
    Stack_1423bdfc0* stack;
    ArrPtr_1423bdfc0 res;
    void* val;
    ~Ctx_1423bdfc0() {
        if (!vm->flag) {
            stack->Set_1423bdfc0(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423bdfc0(void* self, VM_1423bdfc0* vm, Handler_1423bdfc0* handler, Stack_1423bdfc0* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423bdfc0 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423bdfc0 v;
        FUN_1420852c0(vm, &DAT_142f08db8, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_1465929d0(obj + DAT_1465929d8, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423bdfc0
