// src/f4staging/f4blk_1423c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1423c1010
namespace f4m_1423c1010 {
struct Var_1423c1010;
struct Arr_1423c1010;

extern "C" {
void FUN_1420c6b30(Var_1423c1010* v);
void FUN_1420c6890(Var_1423c1010* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423c1010* out, void* arg);
void FUN_142081560(void* stack, Arr_1423c1010* arr);
void FUN_1420c6790(Arr_1423c1010* arr);
extern uint8_t DAT_142f09120;
extern int32_t DAT_146592a48;
extern void (*DAT_146592a40)(void* self, Arr_1423c1010** out, void* arg);
}

struct VarType_1423c1010 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423c1010() : raw(0), complex(0) {}
};

struct Var_1423c1010 {
    VarType_1423c1010 type;
    void* val10;
    uint64_t val18;
    Var_1423c1010() {}
    ~Var_1423c1010() {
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

struct Arr_1423c1010 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423c1010 {
    Arr_1423c1010* ptr;
    ArrPtr_1423c1010() : ptr(0) {}
    ~ArrPtr_1423c1010() {
        Arr_1423c1010* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423c1010(const ArrPtr_1423c1010& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423c1010 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423c1010 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423c1010 {
    void Set_1423c1010(const ArrPtr_1423c1010& a) {
        ArrPtr_1423c1010 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423c1010 {
    VM_1423c1010* vm;
    Stack_1423c1010* stack;
    ArrPtr_1423c1010 res;
    void* val;
    ~Ctx_1423c1010() {
        if (!vm->flag) {
            stack->Set_1423c1010(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423c1010(void* self, VM_1423c1010* vm, Handler_1423c1010* handler, Stack_1423c1010* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423c1010 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423c1010 v;
        FUN_1420852c0(vm, &DAT_142f09120, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592a40(obj + DAT_146592a48, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423c1010

// @f4 0x1423c1150
namespace f4m_1423c1150 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142ee5380;
extern void (*DAT_1465928b0)(int64_t key, void* argument, void* value);
extern int DAT_1465928b8;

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
void FUN_1423c1150(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142ee5380, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_1465928b0(DAT_1465928b8 + base, argument, value);
    }
}
}   // namespace f4m_1423c1150

// @f4 0x1423c12b0
namespace f4m_1423c12b0 {
// src: PC_PDB_2019 0x1423c12b0
// Scaleform AS3 thunk for Vector3D class method 0 (two Vector3D arguments, returning a Number): unboxes both arguments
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
class __multiple_inheritance Vector3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Vector3D;
}
}

typedef void (Classes::fl_geom::Vector3D::*Vector3DMethod1423c12b0)(double& result, Instances::fl_geom::Vector3D* a0,
                                                               Instances::fl_geom::Vector3D* a1);
extern Vector3DMethod1423c12b0 DAT_146592850;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Classes::fl_geom::Vector3D, 0, double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Vector3D* self = reinterpret_cast<Classes::fl_geom::Vector3D*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>(0, 0));
    if (!vm.IsException())
        (self->*DAT_146592850)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423c12b0

// @f4 0x1423c1390
namespace f4m_1423c1390 {
struct Source {
    char field_00[0x10];
    int64_t base;
};

struct Subject {
    char field_00[0xa8];
    char skip;
};

extern char DAT_142f0a700;
extern void (*DAT_1465928c0)(int64_t key, void* argument, void* value);
extern int DAT_1465928c8;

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
void FUN_1423c1390(void* unused, Subject* subject, Source* source, void* argument, uint32_t count, void* extra)
{
    int64_t base = source->base;
    void* value = 0;
    if (count > 0) {
        Variant result;
        FUN_1420852c0(subject, &DAT_142f0a700, &result, extra);
        value = result.value;
    }
    if (!subject->skip) {
        DAT_1465928c0(DAT_1465928c8 + base, argument, value);
    }
}
}   // namespace f4m_1423c1390

// @f4 0x1423c1440
namespace f4m_1423c1440 {
struct Var_1423c1440;
struct Arr_1423c1440;

extern "C" {
void FUN_1420c6b30(Var_1423c1440* v);
void FUN_1420c6890(Var_1423c1440* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423c1440* out, void* arg);
void FUN_142081560(void* stack, Arr_1423c1440* arr);
void FUN_1420c6790(Arr_1423c1440* arr);
extern uint8_t DAT_142ed8680;
extern int32_t DAT_146592e68;
extern void (*DAT_146592e60)(void* self, Arr_1423c1440** out, void* arg);
}

struct VarType_1423c1440 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423c1440() : raw(0), complex(0) {}
};

struct Var_1423c1440 {
    VarType_1423c1440 type;
    void* val10;
    uint64_t val18;
    Var_1423c1440() {}
    ~Var_1423c1440() {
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

struct Arr_1423c1440 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423c1440 {
    Arr_1423c1440* ptr;
    ArrPtr_1423c1440() : ptr(0) {}
    ~ArrPtr_1423c1440() {
        Arr_1423c1440* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423c1440(const ArrPtr_1423c1440& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423c1440 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423c1440 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423c1440 {
    void Set_1423c1440(const ArrPtr_1423c1440& a) {
        ArrPtr_1423c1440 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423c1440 {
    VM_1423c1440* vm;
    Stack_1423c1440* stack;
    ArrPtr_1423c1440 res;
    void* val;
    ~Ctx_1423c1440() {
        if (!vm->flag) {
            stack->Set_1423c1440(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423c1440(void* self, VM_1423c1440* vm, Handler_1423c1440* handler, Stack_1423c1440* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423c1440 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423c1440 v;
        FUN_1420852c0(vm, &DAT_142ed8680, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592e60(obj + DAT_146592e68, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423c1440

// @f4 0x1423c1580
namespace f4m_1423c1580 {
// src: PC_PDB_2019 0x1423c1580
// Scaleform AS3 thunk for Vector3D class method 1 (two Vector3D arguments, returning a Number): unboxes both arguments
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
class __multiple_inheritance Vector3D;
}
}
namespace Instances
{
namespace fl_geom
{
class Vector3D;
}
}

typedef void (Classes::fl_geom::Vector3D::*Vector3DMethod1423c1580)(double& result, Instances::fl_geom::Vector3D* a0,
                                                               Instances::fl_geom::Vector3D* a1);
extern Vector3DMethod1423c1580 DAT_146592860;   // the thunk's method pointer (code, this adjustment)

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
void ThunkFunc2<Classes::fl_geom::Vector3D, 1, double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>::Func(
    const ThunkInfo& ti, VM& vm, const Value& obj, Value& result, unsigned int argc, const Value* argv)
{
    Classes::fl_geom::Vector3D* self = reinterpret_cast<Classes::fl_geom::Vector3D*>(obj.GetObject());
    UnboxArgV2<double, Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*> args(
        vm, result, argc, const_cast<Value*>(argv),
        DefArgs2<Instances::fl_geom::Vector3D*, Instances::fl_geom::Vector3D*>(0, 0));
    if (!vm.IsException())
        (self->*DAT_146592860)(args.r, args.a0, args.a1);
}
}
}
}
}   // namespace f4m_1423c1580

// @f4 0x1423c1660
namespace f4m_1423c1660 {
extern double FUN_1421ae900();
struct CheckResult_1423c1660 { bool result; };
struct Value_1423c1660;
struct VM_1423c1660;
extern CheckResult_1423c1660* FUN_1420872e0(const Value_1423c1660* val, CheckResult_1423c1660* cr, double& out);
extern void FUN_1420852c0(VM_1423c1660* vm, const void* ti, Value_1423c1660* dst, const Value_1423c1660* src);
extern uint8_t DAT_142f08db8[];
extern void FUN_1420c6b30(Value_1423c1660* val);
extern void FUN_1420c6890(Value_1423c1660* val);

struct VU_1423c1660 {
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
    __forceinline VU_1423c1660() {}
};

struct Value_1423c1660 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_1423c1660 value;
    __forceinline Value_1423c1660() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_1423c1660() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
};

struct VM_1423c1660 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_1423c1660 { uint64_t a; };
struct BaseB_1423c1660 { uint64_t b; };
struct Target_1423c1660 : BaseA_1423c1660, BaseB_1423c1660 {};

typedef void (Target_1423c1660::*MethodPtr_1423c1660)(Value_1423c1660&, double, void*, void*);
extern MethodPtr_1423c1660 DAT_1465928d0;

struct UnboxBase_1423c1660 {
    VM_1423c1660* vm;
    Value_1423c1660* result;
    __forceinline UnboxBase_1423c1660(VM_1423c1660& v, Value_1423c1660& res) : vm(&v), result(&res) {}
};
struct UnboxArgV1_1423c1660 : UnboxBase_1423c1660 {
    double a1;

    __forceinline UnboxArgV1_1423c1660(VM_1423c1660& v, Value_1423c1660& res, uint32_t argc, const Value_1423c1660* argv, double d1)
        : UnboxBase_1423c1660(v, res), a1(d1) {
        if (argc > 0) {
            CheckResult_1423c1660 cr; FUN_1420872e0(&argv[0], &cr, a1);
        }
    }
};
struct UnboxArgV2_1423c1660 : UnboxArgV1_1423c1660 {
    void* a2;

    __forceinline UnboxArgV2_1423c1660(VM_1423c1660& v, Value_1423c1660& res, uint32_t argc, const Value_1423c1660* argv, double d1, void* d2)
        : UnboxArgV1_1423c1660(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            Value_1423c1660 tmp;
            FUN_1420852c0(&v, DAT_142f08db8, &tmp, &argv[1]);
            a2 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV3_1423c1660 : UnboxArgV2_1423c1660 {
    void* a3;

    __forceinline UnboxArgV3_1423c1660(VM_1423c1660& v, Value_1423c1660& res, uint32_t argc, const Value_1423c1660* argv, double d1, void* d2, void* d3)
        : UnboxArgV2_1423c1660(v, res, argc, argv, d1, d2), a3(d3) {
        if (!v.handleException && argc > 2) {
            Value_1423c1660 tmp;
            FUN_1420852c0(&v, DAT_142f08db8, &tmp, &argv[2]);
            a3 = tmp.value.vptr.p1;
        }
    }
};

struct ThunkInfo_1423c1660 {};

struct ThunkFunc3_1423c1660 {
    static void Func(const ThunkInfo_1423c1660& ti, VM_1423c1660& vm, const Value_1423c1660& _this, Value_1423c1660& result, uint32_t argc, const Value_1423c1660* argv);
};

// src: PC_PDB_2019 0x1423c1660
void ThunkFunc3_1423c1660::Func(const ThunkInfo_1423c1660& ti, VM_1423c1660& vm, const Value_1423c1660& _this, Value_1423c1660& result, uint32_t argc, const Value_1423c1660* argv) {
    Target_1423c1660* obj = (Target_1423c1660*)_this.value.vptr.p1;
    UnboxArgV3_1423c1660 args(vm, result, argc, argv, FUN_1421ae900(), 0, 0);
    if (!vm.handleException) {
        (obj->*DAT_1465928d0)(*args.result, args.a1, args.a2, args.a3);
    }
}
}   // namespace f4m_1423c1660

// @f4 0x1423c1e60
namespace f4m_1423c1e60 {
struct Var_1423c1e60;
struct Arr_1423c1e60;

extern "C" {
void FUN_1420c6b30(Var_1423c1e60* v);
void FUN_1420c6890(Var_1423c1e60* v);
void FUN_1420852c0(void* vm, const void* name, Var_1423c1e60* out, void* arg);
void FUN_142081560(void* stack, Arr_1423c1e60* arr);
void FUN_1420c6790(Arr_1423c1e60* arr);
extern uint8_t DAT_142f09120;
extern int32_t DAT_146592aa8;
extern void (*DAT_146592aa0)(void* self, Arr_1423c1e60** out, void* arg);
}

struct VarType_1423c1e60 {
    uint32_t raw;
    uint64_t complex;
    VarType_1423c1e60() : raw(0), complex(0) {}
};

struct Var_1423c1e60 {
    VarType_1423c1e60 type;
    void* val10;
    uint64_t val18;
    Var_1423c1e60() {}
    ~Var_1423c1e60() {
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

struct Arr_1423c1e60 {
    uint64_t f00;
    uint64_t f08;
    uint64_t f10;
    uint64_t f18;
    uint32_t flags;
};

struct ArrPtr_1423c1e60 {
    Arr_1423c1e60* ptr;
    ArrPtr_1423c1e60() : ptr(0) {}
    ~ArrPtr_1423c1e60() {
        Arr_1423c1e60* p = ptr;
        if (p && !((uintptr_t)p & 1)) {
            uint32_t f = p->flags;
            if (f & 0x3fffff) {
                p->flags = f - 1;
                FUN_1420c6790(p);
            }
        }
    }
    ArrPtr_1423c1e60(const ArrPtr_1423c1e60& o) : ptr(o.ptr) {
        if (ptr) {
            ++ptr->flags;
            ptr->flags &= 0x8fbfffff;
        }
    }
};

struct VM_1423c1e60 {
    uint8_t pad[0xa8];
    uint8_t flag;
};

struct Handler_1423c1e60 {
    uint8_t pad[0x10];
    uint8_t* obj;
};

struct Stack_1423c1e60 {
    void Set_1423c1e60(const ArrPtr_1423c1e60& a) {
        ArrPtr_1423c1e60 tmp(a);
        FUN_142081560(this, tmp.ptr);
    }
};

struct Ctx_1423c1e60 {
    VM_1423c1e60* vm;
    Stack_1423c1e60* stack;
    ArrPtr_1423c1e60 res;
    void* val;
    ~Ctx_1423c1e60() {
        if (!vm->flag) {
            stack->Set_1423c1e60(res);
        }
    }
};

// Dispatches an optional script parameter call and writes the resulting array to the stack.
// src: reasoned name
void InvokeScriptArrayMethod_1423c1e60(void* self, VM_1423c1e60* vm, Handler_1423c1e60* handler, Stack_1423c1e60* stack, uint32_t count, void* args) {
    uint8_t* obj = handler->obj;
    Ctx_1423c1e60 ctx;
    ctx.vm = vm;
    ctx.stack = stack;
    ctx.val = 0;
    if (count > 0) {
        Var_1423c1e60 v;
        FUN_1420852c0(vm, &DAT_142f09120, &v, args);
        ctx.val = v.val10;
    }
    if (!vm->flag) {
        DAT_146592aa0(obj + DAT_146592aa8, &ctx.res.ptr, ctx.val);
    }
}
}   // namespace f4m_1423c1e60
