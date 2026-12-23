// src/f4staging/f4blk_142230000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14223b110
namespace f4m_14223b110 {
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
class Stage : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Instances::fl_display::Stage::*DAT_146580a90)(double& result);

// src: PC_PDB_2019 0x14223b110
template <>
void ThunkFunc0<Instances::fl_display::Stage, 36, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::Stage* obj = static_cast<Instances::fl_display::Stage*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_146580a90)(args.r);
}
}   // namespace f4m_14223b110

// @f4 0x14223b270
namespace f4m_14223b270 {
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

namespace Classes { namespace fl_display { 
class Stage : public Object
{
};
}}

}}}

using namespace Scaleform::GFx::AS3;

extern void (Classes::fl_display::Stage::*DAT_146580b90)(bool& result);

// src: PC_PDB_2019 0x14223b270
template <>
void ThunkFunc0<Classes::fl_display::Stage, 0, bool>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                    unsigned argc, const Value* argv)
{
    UnboxArgV0Bool args(vm, result);
    (static_cast<Classes::fl_display::Stage*>(_this.GetObject())->*DAT_146580b90)(args.r);
}
}   // namespace f4m_14223b270

// @f4 0x14223b320
namespace f4m_14223b320 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fd90)(double& result);

// src: PC_PDB_2019 0x14223b320
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 35, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fd90)(args.r);
}
}   // namespace f4m_14223b320

// @f4 0x14223b720
namespace f4m_14223b720 {
struct AS3Value_14223b720;
struct AS3Obj_14223b720;

extern "C" {
void FUN_1420c6b30(AS3Value_14223b720* v);
void FUN_1420c6890(AS3Value_14223b720* v);
void FUN_1420852c0(void* vm, const void* typeInfo, AS3Value_14223b720* outVal, const AS3Value_14223b720* srcVal);
void FUN_142081560(AS3Value_14223b720* val, AS3Obj_14223b720* obj);
void FUN_1420c6790(const AS3Obj_14223b720* obj);
extern uint8_t DAT_142ed8680;
}

struct AS3Obj_14223b720 {
    uint8_t unk00[0x20];
    mutable uint32_t RefCount;

    void AddRef() const {
        ++RefCount;
        RefCount &= 0x8fbfffffU;
    }

    void Release() const {
        if ((RefCount & 0x3fffffU) != 0) {
            --RefCount;
            FUN_1420c6790(this);
        }
    }
};

struct SPtr_14223b720 {
    AS3Obj_14223b720* pObject;

    SPtr_14223b720() : pObject(0) {}
    SPtr_14223b720(const SPtr_14223b720& other) : pObject(other.pObject) {
        if (pObject) {
            pObject->AddRef();
        }
    }
    ~SPtr_14223b720() {
        if (pObject) {
            uintptr_t raw = reinterpret_cast<uintptr_t>(pObject);
            if ((raw & 1) != 0) {
                pObject = reinterpret_cast<AS3Obj_14223b720*>(raw - 1);
            } else {
                pObject->Release();
            }
        }
    }
};

struct AS3Value_14223b720 {
    enum KindType { kVTableIndClosure = 9 };
    uint32_t Flags;
    uint32_t unk04;
    uint64_t Bonus;
    uint64_t ValLo;
    uint64_t ValHi;

    AS3Value_14223b720() : Flags(0), Bonus(0) {}
    KindType GetKind() const { return static_cast<KindType>(Flags & 0x1f); }
    bool IsWeakRef() const { return ((Flags >> 9) & 1) != 0; }
    ~AS3Value_14223b720();
};

AS3Value_14223b720::~AS3Value_14223b720() {
    if (GetKind() > kVTableIndClosure) {
        if (IsWeakRef()) {
            FUN_1420c6b30(this);
        } else {
            FUN_1420c6890(this);
        }
    }
}

struct ThunkInfo_14223b720 {
    uint8_t unk00[0x10];
    void* obj;
};

struct VM_14223b720 {
    uint8_t unk00[0xa8];
    bool ExceptionThrown;
};

struct MemberFnPtr_14223b720 {
    void (*fn)(void*, SPtr_14223b720&, AS3Obj_14223b720*);
    int32_t adj;
};

extern "C" MemberFnPtr_14223b720 DAT_146580ab0;

static inline void AssignSPtr_14223b720(AS3Value_14223b720* result, SPtr_14223b720 p) {
    FUN_142081560(result, p.pObject);
}

struct UnboxArgV0_14223b720 {
    VM_14223b720* vm;
    AS3Value_14223b720* result;
    SPtr_14223b720 arg;

    UnboxArgV0_14223b720(VM_14223b720& v, AS3Value_14223b720& r) : vm(&v), result(&r) {}
    ~UnboxArgV0_14223b720() {
        if (!vm->ExceptionThrown) {
            AS3Value_14223b720* r = result;
            AssignSPtr_14223b720(r, arg);
        }
    }
};

struct UnboxArgV1_14223b720 : public UnboxArgV0_14223b720 {
    AS3Obj_14223b720* v1;

    UnboxArgV1_14223b720(VM_14223b720& vm, AS3Value_14223b720& r, uint32_t argc, const AS3Value_14223b720* argv)
        : UnboxArgV0_14223b720(vm, r), v1(0) {
        if (argc > 0) {
            AS3Value_14223b720 conv;
            FUN_1420852c0(&vm, &DAT_142ed8680, &conv, &argv[0]);
            v1 = reinterpret_cast<AS3Obj_14223b720*>(conv.ValLo);
        }
    }
};

// src: PC_PDB_2019 0x14223b720
void FUN_14223b720(
    const void*,
    VM_14223b720& vm,
    const ThunkInfo_14223b720& ti,
    AS3Value_14223b720& result,
    uint32_t argc,
    const AS3Value_14223b720* argv
) {
    void* obj = ti.obj;
    UnboxArgV1_14223b720 args(vm, result, argc, argv);
    if (!vm.ExceptionThrown) {
        uint8_t* self = static_cast<uint8_t*>(obj) + DAT_146580ab0.adj;
        DAT_146580ab0.fn(self, args.arg, args.v1);
    }
}
}   // namespace f4m_14223b720

// @f4 0x14223b9d0
namespace f4m_14223b9d0 {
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

extern void (Instances::fl_display::DisplayObject::*DAT_14657fdb0)(double& result);

// src: PC_PDB_2019 0x14223b9d0
template <>
void ThunkFunc0<Instances::fl_display::DisplayObject, 37, double>::Func(const ThunkInfo& ti, VM& vm, const Value& _this, Value& result,
                                                    unsigned argc, const Value* argv)
{
    Instances::fl_display::DisplayObject* obj = static_cast<Instances::fl_display::DisplayObject*>(_this.GetObject());
    UnboxArgV0Number args(vm, result);
    (obj->*DAT_14657fdb0)(args.r);
}
}   // namespace f4m_14223b9d0

// @f4 0x14223bb20
namespace f4m_14223bb20 {
struct RefObj_14223bb20;
extern void FUN_1420c6790(RefObj_14223bb20* obj);
struct CheckResult_14223bb20 { bool result; };
struct Value_14223bb20;
struct VM_14223bb20;
extern CheckResult_14223bb20* FUN_142087060(const Value_14223bb20* val, CheckResult_14223bb20* cr, int32_t& out);
extern void FUN_1420852c0(VM_14223bb20* vm, const void* ti, Value_14223bb20* dst, const Value_14223bb20* src);
extern uint8_t DAT_142ed8680[];
extern void FUN_1420c6b30(Value_14223bb20* val);
extern void FUN_1420c6890(Value_14223bb20* val);
extern void FUN_142081560(Value_14223bb20* val, RefObj_14223bb20* obj);

struct RefObj_14223bb20 {
    uint8_t unk00[0x20];
    uint32_t refCount;
};

struct SPtr_14223bb20 {
    RefObj_14223bb20* pObject;

    __forceinline SPtr_14223bb20(RefObj_14223bb20* p = 0) : pObject(p) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline SPtr_14223bb20(const SPtr_14223bb20& o) : pObject(o.pObject) {
        if (pObject) {
            ++pObject->refCount;
            pObject->refCount &= 0x8FBFFFFFu;
        }
    }
    __forceinline ~SPtr_14223bb20() {
        if (pObject && !(((uintptr_t)pObject) & 1u)) {
            RefObj_14223bb20* p = pObject;
            uint32_t rc = p->refCount;
            if (rc & 0x3FFFFFu) {
                p->refCount = rc - 1;
                FUN_1420c6790(p);
            }
        }
    }
};

struct VU_14223bb20 {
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
    __forceinline VU_14223bb20() {}
};

struct Value_14223bb20 {
    uint32_t flags;
    uint32_t unk04;
    void* bonus;
    VU_14223bb20 value;
    __forceinline Value_14223bb20() : flags(0), bonus(0) {}
    __forceinline bool IsWeakRef() const { return (flags & 0x200u) == 0x200u; }
    __forceinline ~Value_14223bb20() {
        if ((int)(flags & 0x1Fu) > 9) {
            if (IsWeakRef()) {
                FUN_1420c6b30(this);
            } else {
                FUN_1420c6890(this);
            }
        }
    }
    __forceinline void AssignUnsafe(const SPtr_14223bb20& v) {
        SPtr_14223bb20 tmp(v);
        FUN_142081560(this, tmp.pObject);
    }
};

struct VM_14223bb20 {
    uint8_t unk00[0xA8];
    bool handleException;
};

struct BaseA_14223bb20 { uint64_t a; };
struct BaseB_14223bb20 { uint64_t b; };
struct Target_14223bb20 : BaseA_14223bb20, BaseB_14223bb20 {};

typedef void (Target_14223bb20::*MethodPtr_14223bb20)(SPtr_14223bb20&, void*, int32_t);
extern MethodPtr_14223bb20 DAT_146580ac0;

struct UnboxBase_14223bb20 {
    VM_14223bb20* vm; Value_14223bb20* result; SPtr_14223bb20 r;
    __forceinline UnboxBase_14223bb20(VM_14223bb20& v, Value_14223bb20& res) : vm(&v), result(&res), r(0) {}
    __forceinline ~UnboxBase_14223bb20() { if (!vm->handleException) { result->AssignUnsafe(r); } }
};
struct UnboxArgV1_14223bb20 : UnboxBase_14223bb20 {
    void* a1;

    __forceinline UnboxArgV1_14223bb20(VM_14223bb20& v, Value_14223bb20& res, uint32_t argc, const Value_14223bb20* argv, void* d1)
        : UnboxBase_14223bb20(v, res), a1(d1) {
        if (argc > 0) {
            Value_14223bb20 tmp;
            FUN_1420852c0(&v, DAT_142ed8680, &tmp, &argv[0]);
            a1 = tmp.value.vptr.p1;
        }
    }
};
struct UnboxArgV2_14223bb20 : UnboxArgV1_14223bb20 {
    int32_t a2;

    __forceinline UnboxArgV2_14223bb20(VM_14223bb20& v, Value_14223bb20& res, uint32_t argc, const Value_14223bb20* argv, void* d1, int32_t d2)
        : UnboxArgV1_14223bb20(v, res, argc, argv, d1), a2(d2) {
        if (!v.handleException && argc > 1) {
            CheckResult_14223bb20 cr; FUN_142087060(&argv[1], &cr, a2);
        }
    }
};

struct ThunkInfo_14223bb20 {};

struct ThunkFunc2_14223bb20 {
    static void Func(const ThunkInfo_14223bb20& ti, VM_14223bb20& vm, const Value_14223bb20& _this, Value_14223bb20& result, uint32_t argc, const Value_14223bb20* argv);
};

// src: PC_PDB_2019 0x14223bb20
void ThunkFunc2_14223bb20::Func(const ThunkInfo_14223bb20& ti, VM_14223bb20& vm, const Value_14223bb20& _this, Value_14223bb20& result, uint32_t argc, const Value_14223bb20* argv) {
    Target_14223bb20* obj = (Target_14223bb20*)_this.value.vptr.p1;
    UnboxArgV2_14223bb20 args(vm, result, argc, argv, 0, 0);
    if (!vm.handleException) {
        (obj->*DAT_146580ac0)(args.r, args.a1, args.a2);
    }
}
}   // namespace f4m_14223bb20
